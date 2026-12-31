// See SelectBox.h

namespace GOTHIC_ENGINE {

	SelectBox selectBox;

	static const float CLICK_SIZE = 6.0f; // pixels: a hand is never quite still

	void SelectBox::ReadMouse()
	{
		picking.TryPickMouse();

		now.x = min(max(picking.pickTryEntry.ax, 0.0f), (float)zrenderer->vid_xdim);
		now.y = min(max(picking.pickTryEntry.ay, 0.0f), (float)zrenderer->vid_ydim);
	}

	void SelectBox::Press()
	{
		if (state != BOX_OFF) return;

		ReadMouse();

		if (!picking.pickTryEntry.allowed || !zCVob::s_renderVobs || theApp.camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT) return;

		start = now;
		state = BOX_PRESSED;
	}

	void SelectBox::Cancel()
	{
		if (state != BOX_OFF) state = BOX_REFUSED;
	}

	void SelectBox::Loop()
	{
		if (state == BOX_OFF) return;

		const bool held = LeftButtonHeld();

		if (state != BOX_REFUSED && (!theApp.GameFocused() || picking.GetPickMode() != SWM_VOBS || theApp.camMan.cameraRun
			|| state == BOX_DRAWN && (RightButtonHeld() || KeyClick(KEY_ESCAPE)))) Cancel();

		if (state == BOX_REFUSED)
		{
			if (!held) state = BOX_OFF;
			return;
		}

		ReadMouse();

		if (max(fabsf(now.x - start.x), fabsf(now.y - start.y)) > CLICK_SIZE) state = BOX_DRAWN;

		if (held) return;

		const bool drawn = state == BOX_DRAWN;
		state = BOX_OFF;

		if (drawn) Take();
		else picking.PickVob();
	}

	BoxArea SelectBox::GetArea() const
	{
		return { { min(start.x, now.x), min(start.y, now.y) }, { max(start.x, now.x), max(start.y, now.y) } };
	}

	void SelectBox::Take() const
	{
		const bool add = zinput->KeyPressed(KEY_LSHIFT) || zinput->KeyPressed(KEY_RSHIFT);
		const bool takeOut = zinput->KeyPressed(KEY_LALT) || zinput->KeyPressed(KEY_RALT);
		const bool through = theApp.options.GetIntVal("boxThroughWalls") || zinput->KeyPressed(KEY_LCONTROL) || zinput->KeyPressed(KEY_RCONTROL);
		const BoxRule rule = (BoxRule)theApp.options.GetIntVal("boxRule");
		const float farthest = ogame->GetWorld()->GetBspTree()->vobFarClipZ; // no vobs are drawn behind it
		const zVEC3 camera = ogame->GetCameraVob()->GetPositionWorld();
		const BoxFilter filter;

		zCVob* const active = theApp.GetSelectedVob();
		std::vector<zCVob*> before = vobGroup.GetMembers();
		if (before.empty() && active) before.push_back(active);

		std::unordered_set<zCVob*> known(before.begin(), before.end());
		std::vector<zCVob*> caught;
		zCVob* nearest = NULL;
		float distance = FLT_MAX;

		zCArray<zCVob*> all;
		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, all, NULL);
		ogame->GetCamera()->Activate();

		const BoxView view(GetArea());
		const BoxCovers covers(view, all);
		BoxShape shape(view, covers);

		for (int i = 0; i < all.GetNumInList(); i++)
		{
			zCVob* const vob = all[i];

			// what is selected can always be taken out, whatever the filter says
			if (takeOut ? !known.count(vob) : !filter.Matches(vob)) continue;
			if (!takeOut && (vob->GetPositionWorld() - camera).Length() > farthest) continue;
			if (!shape.Catches(vob, rule) || !takeOut && !through && shape.IsHiddenByOthers()) continue;

			caught.push_back(vob);

			if (shape.GetDistance() < distance)
			{
				distance = shape.GetDistance();
				nearest = vob;
			}
		}

		if (!add && !takeOut)
		{
			vobGroup.Select(caught, nearest);
			return;
		}

		if (caught.empty()) return;

		std::vector<zCVob*> after;
		const std::unordered_set<zCVob*> out(caught.begin(), caught.end());

		for (zCVob* vob : before)
		{
			if (!takeOut || !out.count(vob)) after.push_back(vob);
		}

		for (zCVob* vob : caught)
		{
			if (!takeOut && !known.count(vob)) after.push_back(vob);
		}

		const bool activeStays = active && std::find(after.begin(), after.end(), active) != after.end();

		vobGroup.Select(after, activeStays ? active : takeOut ? NULL : nearest);
	}

	void SelectBox::Render() const
	{
		if (state != BOX_DRAWN || !LoadOverlayTexture()) return;

		const winzigizmo_color inside = { 0.35f, 0.6f, 1.0f, 0.15f };
		const winzigizmo_color border = { 0.55f, 0.75f, 1.0f, 0.9f };
		const BoxArea area = GetArea();
		const winzigizmo_vec2 p[4] = { area.mins, { area.maxs.x, area.mins.y }, area.maxs, { area.mins.x, area.maxs.y } };
		const OverlayState overlayState;

		ogame->GetCamera()->Activate();
		DrawOverlayPolygon(p, 4, false, inside);
		DrawOverlayLine(p, 4, true, border, 1.0f);
	}
}
