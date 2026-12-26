// The list of vobs under the cursor, when there are several of them

namespace GOTHIC_ENGINE {

	// '|' is the row column separator, so it must not appear inside names
	static void SanitizePickRow(const zSTRING& src, char* dst, int dstSize)
	{
		int i = 0;
		const char* s = src.ToChar();

		if (s)
			for (; s[i] && i < dstSize - 1; i++)
				dst[i] = (s[i] == '|') ? '/' : s[i];

		dst[i] = 0;
	}

	// Vob Selection filter (VobList window) predicate — the same semantics
	// as the PickVobFilter chain; the pick menu reuses it for candidates
	static bool MatchesPickFilter(zCVob* vob, int filterIndex)
	{
		if (filterIndex == 1)
			return (bool)vob->CastTo<oCItem>();

		if (filterIndex == 2)
			return (bool)vob->CastTo<zCVobSpot>() || (bool)vob->CastTo<zCVobWaypoint>();

		if (filterIndex == 3)
			return (bool)vob->CastTo<zCVobWaypoint>();

		if (filterIndex == 4)
			return (bool)vob->CastTo<zCVobSpot>();

		if (filterIndex == 5)
			return (bool)vob->CastTo<oCMOB>();

		if (filterIndex == 6)
			return (bool)vob->GetCollDetDyn();

		if (filterIndex == 7)
			return (bool)vob->CastTo<oCMobInter>();

		if (filterIndex == 8)
			return (bool)vob->CastTo<zCVobLight>();

		if (filterIndex == 9)
			return (bool)vob->CastTo<zCVobSound>();

		if (filterIndex == 10)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1));
		}

		// invisible only: same definition as PickVobInvisible
		if (filterIndex == 11)
			return vob->GetVisual() && !vob->GetShowVisual();

		if (filterIndex == 12)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && visual->CastTo<zCDecal>());
		}

		if (filterIndex == 13)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && (visual->CastTo<zCDecal>() || visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1));
		}

		return true; // 0 (none) and any other index
	}

	// Overlap pick menu. Two sources share the click:
	//  1) vobs with real hittable geometry - the mesh chain (nearest-hit
	//     traces with an ever growing ignoreList); they never enter the menu
	//     via bbox, the ray must actually hit them. A mesh hit ends the pick
	//     directly: the nearest hit is selected, no menu;
	//  2) vobs without hittable geometry (hidden visuals, animated vobs,
	//     pfx, ...) - the last trace's loose traceRayVobList collection,
	//     filtered by a real bbox-ray intersection test. The menu only
	//     appears for such non-geometry overlaps.
	// Exceptions in case 2: vobs behind the camera are dropped,
	// zCVobLevelCompo is dropped, lights are collected by radius (50 sphere
	// around the center - no visual, huge radius bbox), pfx needs its center
	// within 50 of the ray, vobs without a visual are editor junk (the zones
	// land here) and skipped.
	// When several candidates share the click, hand the list to the UI instead
	// of auto-selecting the nearest hit. Returns false when the normal
	// selection should proceed; normalHit is restored into the trace report in
	// that case (the chain traces overwrite it).
	bool SpacerApp::TryShowPickMenu(zCVob* normalHit)
	{
		bool debug = false; // TEMP: trace until the menu is verified in game

		zCWorld* wld = ogame->GetWorld();

		if (!wld)
			return false;

		zCVob* camVob = ogame->GetCameraVob();
		zVEC3 camPos = camVob->GetPositionWorld();

		// the same ray as PickVobNew builds for the pick
		auto cam = ogame->GetCamera();

		cam->Activate();

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = 60000.0f;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		int traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		zCArray<zCVob*> ignoreList;
		std::vector<zCVob*> candidates;
		zVEC3 rayV(ray.n[0], ray.n[1], ray.n[2]);

		// fx visuals: particles and sprite effects (.PFX/.TGA - fire,
		// flares, ...) have no collision mesh, the chain can never hit
		// them; they are collected by radius like pfx everywhere below
		auto isFxVisual = [](zCVob* vob) -> bool
		{
			zCVisual* vis = vob->GetVisual();

			return vis
				&& (vis->GetVisualName().Search(".PFX", 1) != -1
					|| vis->GetVisualName().Search(".pfx", 1) != -1
					|| vis->GetVisualName().Search(".TGA", 1) != -1
					|| vis->GetVisualName().Search(".tga", 1) != -1);
		};

		// case 1: mesh chain - vobs with real hittable geometry, near to far
		while (true)
		{
			wld->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);

			zCVob* vob = wld->traceRayReport.foundVob;

			if (!vob)
				break;

			if (debug)
				cmd << "[PICK] chain hit: " << GetVobNameSafe(vob) << endl;

			// same ignores as the nearest-hit loop of PickVobNew, plus the
			// non-scene classes (lights/sounds are helpers collected by
			// radius; waypoints/spots are pickable point vobs now)
			bool candidate = !(vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| vob->CastTo<zCVobSound>()
				|| vob->CastTo<zCVobLight>()
				|| vob->CastTo<zCVobLevelCompo>()
				|| !MatchesPickFilter(vob, filterPickVobIndex));

			// this vob is covered by the ray now: ignore it and trace further
			ignoreList.InsertEnd(vob);

			if (candidate)
			{
				bool dup = false;

				for (size_t k = 0; k < candidates.size(); k++)
					if (candidates[k] == vob)
					{
						dup = true;
						break;
					}

				if (!dup)
					candidates.push_back(vob);
			}
		}

		// static geometry (wall/floor) blocks the view: the ray's hit point
		// with it is the distance limit - nothing behind becomes a candidate
		// (the mesh chain above cannot pass the wall either: the engine
		// compares vob hits with the static hit distance)
		zVALUE wallDist = -1;

		if (wld->traceRayReport.foundHit && wld->traceRayReport.foundPoly)
			wallDist = (wld->traceRayReport.foundIntersection - ray00).Length();

		if (debug)
			cmd << "[PICK] wallDist=" << wallDist << " chainCandidates=" << candidates.size() << endl;

		// mesh hit rule: if the ray hit real geometry the aim is
		// unambiguous - take the nearest mesh hit, select it directly, no
		// menu - unless hidden (showVisual=0) real-mesh vobs share the ray:
		// they join the candidates and the menu lets the user choose.
		// Exception: WP/FP point vobs in the candidates - the user picks
		// among the overlapping points via the menu, no direct pick
		bool meshHit = !candidates.empty();
		bool hasWpFp = false;

		for (size_t i = 0; i < candidates.size(); i++)
			if (candidates[i]->CastTo<zCVobWaypoint>()
				|| candidates[i]->CastTo<zCVobSpot>())
			{
				hasWpFp = true;
				break;
			}

		if (debug)
			cmd << "[PICK] meshHit=" << meshHit << " hasWpFp=" << hasWpFp << endl;

		if (meshHit && !hasWpFp)
		{
			std::vector<zCVob*> hiddenMesh;

			for (int i = 0; i < wld->traceRayVobList.GetNum(); i++)
			{
				zCVob* vob = wld->traceRayVobList.GetSafe(i);

				if (!vob)
					continue;

				if (vob == ogame->GetCamera()->connectedVob
					|| vob == camVob
					|| vob == pfxManager.testVob
					|| vob == currentVobRender
					|| vob == currenItemRender
					|| vob == bboxMaxsVob
					|| vob == bboxMinsVob
					|| vob == floorVob
					|| vob == GetSelectedVob()
					|| IsSpacerVob(vob)
					|| vob->CastTo<zCVobLevelCompo>()
					|| !MatchesPickFilter(vob, filterPickVobIndex))
					continue;

				if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
					continue;

				if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
					continue;

				// only the hidden real mesh: visual present, showVisual=0
				zCVisual* vis = vob->GetVisual();

				if (!vis || vob->GetShowVisual())
					continue;

				float scaleMin, scaleMax;

				if (vob->bbox3D.IsIntersecting(ray00, ray, scaleMin, scaleMax)
					&& scaleMax >= 0.0f && scaleMin <= 1.0f)
				{
					bool dup = false;

					for (size_t k = 0; k < candidates.size(); k++)
						if (candidates[k] == vob)
						{
							dup = true;
							break;
						}

					for (size_t k = 0; k < hiddenMesh.size(); k++)
						if (hiddenMesh[k] == vob)
						{
							dup = true;
							break;
						}

					if (!dup)
						hiddenMesh.push_back(vob);
				}
			}

			if (hiddenMesh.empty())
			{
				if (debug)
					cmd << "[PICK] mesh direct pick, hiddenMesh empty" << endl;

				wld->traceRayReport.foundVob = candidates[0];
				return false;
			}

			if (debug)
				cmd << "[PICK] mesh + hiddenMesh=" << hiddenMesh.size() << " -> menu" << endl;

			// nearest mesh hit + the hidden mesh vobs: the menu shows
			zCVob* nearest = candidates[0];
			candidates.clear();
			candidates.push_back(nearest);

			for (size_t k = 0; k < hiddenMesh.size(); k++)
				candidates.push_back(hiddenMesh[k]);
		}

		// case 2: the last trace's traceRayVobList (loose ray-bbox collection)
		// holds the vobs the mesh chain cannot hit - hidden visuals, animated
		// vobs, pfx and the like. Real-geometry vobs are skipped here: they
		// only qualify via the chain above (the ray must hit them).
		const float LIGHT_RAY_SIZE = 50.0f;
		const float PFX_RAY_SIZE = 50.0f;
		const float WP_FP_RAY_SIZE = 30.0f;

		for (int i = 0; i < wld->traceRayVobList.GetNum(); i++)
		{
			zCVob* vob = wld->traceRayVobList.GetSafe(i);

			if (!vob)
				continue;

			if (debug)
			{
				zCVisual* vdbg = vob->GetVisual();

				cmd << "[PICK] list " << i << ": " << GetVobNameSafe(vob)
					<< " vis=" << (vdbg ? vdbg->GetVisualName().ToChar() : "-")
					<< " show=" << (vob->GetShowVisual() ? 1 : 0)
					<< " dCam=" << (vob->GetPositionWorld() - camPos).Length()
					<< endl;
			}

			// standard ignores: editor helpers, camera, current selection
			if (vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| vob->CastTo<zCVobLevelCompo>()
				|| !MatchesPickFilter(vob, filterPickVobIndex))
				continue;

			// behind the camera: the loose collection and the line-sphere
			// tests can still catch it (huge light radius bbox, pfx volume,
			// infinite ray line) - the vob center must be in the ray half-space
			if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
				continue;

			// behind the static wall hit
			if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
				continue;

			// dup check for every branch below: the engine collection can
			// hold the same vob more than once (bbox spans BSP leaves)
			bool dup = false;

			for (size_t k = 0; k < candidates.size(); k++)
				if (candidates[k] == vob)
				{
					dup = true;
					break;
				}

			if (dup)
				continue;

			// light: collected by radius (small sphere around the center) -
			// lights have no visual and their bbox is the huge light radius
			if (vob->CastTo<zCVobLight>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// waypoint / freepoint (WP/FP): point vobs that can nearly
			// coincide - collect every one within 30 of the ray so the menu
			// lets the user pick among the overlapping points (they have no
			// visual, so the no-visual skip below would drop them)
			if (vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, WP_FP_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// no visual: editor junk (waypoints, sounds, ...) - skip; a
			// visual present (even hidden, showVisual=false) stays in play
			zCVisual* visual = vob->GetVisual();

			if (!visual)
				continue;

			// pfx / fx sprites: center within 50 of the ray
			if (isFxVisual(vob))
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, PFX_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// real hittable geometry: case 1 territory (the chain above) -
			// never via bbox; animated vobs are case 2 (the tracer skips
			// their mesh)
			if (vob->GetShowVisual() && !vob->CastTo<zCVobAnimate>())
				continue;

			// everything else: real bbox-ray intersection test (the engine
			// collection is loose - vobs beside the ray can be in the list);
			// the interval must fall inside the ray segment (t in [0..1])
			float scaleMin, scaleMax;

			if (vob->bbox3D.IsIntersecting(ray00, ray, scaleMin, scaleMax)
				&& scaleMax >= 0.0f && scaleMin <= 1.0f)
			{
				candidates.push_back(vob);
			}
		}

		// animate vobs, lights, sounds and WP/FP point vobs: the tracer's
		// leaf collection can miss them (animate vobs move, lights live in a
		// separate leaf list, sounds are zone subclasses dropped by the zone
		// check, WP/FP can sit beside an axis-aligned ray's thin bbox) -
		// collect them from the global class lists and run the same rules
		zCArray<zCVob*> classList;
		wld->SearchVobListByBaseClass(zCVobAnimate::classDef, classList, 0);
		wld->SearchVobListByClass(zCVobLight::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobSound::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobWaypoint::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobSpot::classDef, classList, 0);

		if (debug)
			cmd << "[PICK] classdef collect: " << classList.GetNumInList() << endl;

		for (int i = 0; i < classList.GetNumInList(); i++)
		{
			zCVob* vob = classList.GetSafe(i);

			if (!vob)
				continue;

			// same ignores as the trace list loop
			if (vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| !MatchesPickFilter(vob, filterPickVobIndex))
				continue;

			// behind the camera
			if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
				continue;

			// behind the static wall hit
			if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
				continue;

			bool dup = false;

			for (size_t k = 0; k < candidates.size(); k++)
				if (candidates[k] == vob)
				{
					dup = true;
					break;
				}

			if (dup)
				continue;

			// light: collected by radius (small sphere around the center)
			if (vob->CastTo<zCVobLight>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// sound: zone subclass, no visual, huge radius bbox (default
			// 1500) - same rule as light (small sphere around the center)
			if (vob->CastTo<zCVobSound>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// waypoint / freepoint (WP/FP): point vobs that can nearly
			// coincide - collect every one within 30 of the ray (the global
			// class list catches them even when the ray's thin bbox misses)
			if (vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, WP_FP_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// animate: the engine's own test, exactly like the ctrl pick
			// mode (zTRACERAY_VOB_BBOX stops zCVob::TraceRay at the bbox
			// stage, the mesh test never runs)
			zTTraceRayReport report;

			if (vob->TraceRay(ray00, ray, zTRACERAY_VOB_BBOX, report))
				candidates.push_back(vob);
		}

		// pfx near geometry rule: if a real-geometry body shares the click,
		// a pfx candidate farther than 50 from the nearest geometry vob is
		// rejected (a distant pfx clipping the ray is not part of the body)
		{
			std::vector<zCVob*> geoVobs;

			for (size_t i = 0; i < candidates.size(); i++)
			{
				zCVob* vob = candidates[i];
				zCVisual* vis = vob->GetVisual();

				if (vis
					&& vob->GetShowVisual()
					&& !vob->CastTo<zCVobAnimate>()
					&& !isFxVisual(vob))
					geoVobs.push_back(vob);
			}

			if (!geoVobs.empty())
			{
				for (size_t i = candidates.size(); i > 0; i--)
				{
					zCVob* vob = candidates[i - 1];
					bool isPfx = isFxVisual(vob);

					if (!isPfx)
						continue;

					// distance to the nearest geometry vob
					float minDist = 1000000.0f;
					zVEC3 pos = vob->GetPositionWorld();

					for (size_t k = 0; k < geoVobs.size(); k++)
					{
						float d = pos.Distance(geoVobs[k]->GetPositionWorld());

						if (d < minDist)
							minDist = d;
					}

					if (minDist > 50.0f)
						candidates.erase(candidates.begin() + (i - 1));
				}
			}
		}

		// sort by vob type: real geometry bodies first, then pfx, then
		// lights, everything else (animate, hidden visuals, ...) last;
		// inside a group by distance from the camera (ascending)
		auto pickRank = [&](zCVob* vob) -> int
		{
			if (vob->CastTo<zCVobLight>())
				return 2;

			if (isFxVisual(vob))
				return 1;

			zCVisual* vis = vob->GetVisual();

			if (vis && vob->GetShowVisual() && !vob->CastTo<zCVobAnimate>())
				return 0;

			return 3;
		};

		for (size_t i = 1; i < candidates.size(); i++)
		{
			zCVob* cur = candidates[i];
			int curRank = pickRank(cur);
			float curDist = cur->GetPositionWorld().Distance(camPos);
			size_t j = i;

			while (j > 0)
			{
				zCVob* prev = candidates[j - 1];
				int prevRank = pickRank(prev);

				if (prevRank > curRank
					|| (prevRank == curRank
						&& prev->GetPositionWorld().Distance(camPos) > curDist))
				{
					candidates[j] = prev;
					j--;
				}
				else
					break;
			}

			candidates[j] = cur;
		}

		if (debug)
		{
			cmd << "[PICK] candidates=" << candidates.size();

			for (size_t i = 0; i < candidates.size(); i++)
				cmd << " | " << GetVobName(candidates[i]).ToChar();

			cmd << endl;
		}

		if (candidates.size() < 2)
		{
			// the chain traces overwrote the report: put the normal pick
			// result back so PickVob selects as before. Exception: the mesh
			// hit nothing but a single bbox-only vob (animate, hidden
			// visual, ...) stands on the ray - select it like the ctrl
			// pick mode does
			if (!normalHit && candidates.size() == 1)
				wld->traceRayReport.foundVob = candidates[0];
			else
				wld->traceRayReport.foundVob = normalHit;

			return false;
		}

		// stack protocol (LIFO): rows pushed last-to-first, count pushed on top;
		// one row = "addr|name|visual|distance in meters"
		for (size_t i = candidates.size(); i > 0; i--)
		{
			zCVob* vob = candidates[i - 1];
			float distM = vob->GetPositionWorld().Distance(camPos) / 100.0f;

			char nameBuf[128];
			char visualBuf[128];
			char rowBuf[320];

			zSTRING name = GetVobName(vob);
			zSTRING visual = vob->GetVisual() ? vob->GetVisual()->GetVisualName() : zSTRING("");

			SanitizePickRow(name, nameBuf, sizeof(nameBuf));
			SanitizePickRow(visual, visualBuf, sizeof(visualBuf));

			sprintf_s(rowBuf, sizeof(rowBuf), "%u|%s|%s|%.1f", (uint)vob, nameBuf, visualBuf, distM);

			Stack_PushString(rowBuf);
		}

		Stack_PushInt((int)candidates.size());

		static auto showMenu = (callVoidFunc)GetProcAddress(theApp.module, "ShowPickMenu");

		if (!showMenu)
		{
			if (debug)
				cmd << "[PICK] ShowPickMenu export not found, fallback to normal pick" << endl;

			// no UI export: drop what was pushed, restore the normal pick
			Stack_Pop();
			for (size_t i = 0; i < candidates.size(); i++)
				Stack_Pop();

			wld->traceRayReport.foundVob = normalHit;
			return false;
		}

		if (debug)
			cmd << "[PICK] menu: candidates=" << candidates.size() << endl;

		showMenu();
		return true;
	}
}
