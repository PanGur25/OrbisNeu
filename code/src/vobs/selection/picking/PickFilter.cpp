// Selection with the mouse: filter by the kind of the vob

namespace GOTHIC_ENGINE {

	// Vob Selection filter (VobList window) predicate — the same semantics
	// as the PickVobFilter chain; the pick menu reuses it for candidates
	static bool MatchesPickFilter(zCVob* vob, int filterIndex)
	{
		if (vobHiding.IsHidden(vob)) return false;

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

	bool Picking::MatchesFilter(zCVob* vob) const
	{
		return MatchesPickFilter(vob, filterPickVobIndex);
	}

	void Picking::PickVobFilter()
	{
		auto cam = ogame->GetCamera();
		float rayLength = -1;
		auto world = ogame->GetWorld();

		const zVALUE RAY_DIST = 60000.0f;

		cam->Activate();						

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		world->traceRayReport.Clear();
		world->traceRayIgnoreVobFlag = TRUE;
		int	traceFlags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		//const 
		//world->traceRayIgnoreVobFlag = FALSE;

		zCArray<zCVob*> ignoreList;
		vobHiding.AddTo(ignoreList);
		EffectPick effects(ray00, ray);
		ShapePick shapes(ray00, ray);
		shapes.Find();

		while (true)
		{
			zBOOL hit = world->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);


			auto pFoundVob = world->traceRayReport.foundVob;

			//only invisible vobs
			if (filterPickVobIndex == 11)
			{
				PickVobInvisible(ray00, ray);
				break;
			}

			if (!pFoundVob)
			{
				break;
			}

		
			if (pFoundVob)
			{
				if (IsSpacerVob(pFoundVob))
				{
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				// the filter lets effects through: only a hit of the effect itself counts
				if (EffectPick::IsEffect(pFoundVob) && MatchesPickFilter(pFoundVob, filterPickVobIndex))
				{
					effects.Take(pFoundVob);
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				if (ShapePick::IsMine(pFoundVob))
				{
					if (MatchesPickFilter(pFoundVob, filterPickVobIndex)) shapes.Remember(world->traceRayReport);
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				//oCItem
				if (filterPickVobIndex == 1)
				{
					if (auto pItem = pFoundVob->CastTo<oCItem>())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp & fp
				else if (filterPickVobIndex == 2)
				{
					auto pTryVob = pFoundVob->CastTo<zCVobSpot>();
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob || pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp
				else if (filterPickVobIndex == 3)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//fp
				else if (filterPickVobIndex == 4)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSpot>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//oCMob
				else if (filterPickVobIndex == 5)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMOB>();

					if (pTryVob2)
					{
						//print.PrintRed("oCMOb found");
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//ignore no coll
				else if (filterPickVobIndex == 6)
				{

					if (pFoundVob->GetCollDetDyn())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//trigger
				else if (filterPickVobIndex == 7)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMobInter>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//light
				else if (filterPickVobIndex == 8)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobLight>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// zCVobSound
				else if (filterPickVobIndex == 9)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSound>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				else if (filterPickVobIndex == 10)
				{
					zCVisual* visual = pFoundVob->GetVisual();

					if (visual && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1))
					{
						ignoreList.InsertEnd(pFoundVob);
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 12)
				{
					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>())
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 13)
				{

					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>() || visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1)
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
			}

		}


		if (filterPickVobIndex != 11) shapes.PutInFront(world->traceRayReport);
		if (zCVob* effect = effects.GetInFront(world->traceRayReport)) world->traceRayReport.foundVob = effect;
	}
}
