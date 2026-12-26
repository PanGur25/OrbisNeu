// The mode itself: start, keys, end

namespace GOTHIC_ENGINE {

	GrabMode::GrabMode()
	{
		vob = NULL;
		action = GRAB_MOVE;
		limit = GRAB_FREE;
		axis = 0;
		localAxes = false;
		snap = false;
		waitRelease = false;
		angle = 0.0f;
		lastDirection = 0.0f;
		directionKnown = false;
	}

	bool GrabMode::Loop()
	{
		if (waitRelease)
		{
			// the click which has ended the mode must not select a vob or turn the camera
			zinput->ClearKey(MOUSE_LEFT);
			ClearLMB();
			waitRelease = LeftButtonHeld() || RightButtonHeld();
			return true;
		}

		if (!vob)
		{
			TryStart();
			return vob != NULL;
		}

		// another world, another vob or the vob is deleted: it must not be touched any more
		if (GetTransformTarget() != vob)
		{
			vob = NULL;
			return false;
		}

		if (theApp.GameFocused())
		{
			ReadKeys();

			if (vob) action == GRAB_MOVE ? Move() : Turn();
		}
		else mouse.Pause();

		return true;
	}

	void GrabMode::TryStart()
	{
		if (!theApp.GameFocused() || theApp.IsGizmoCaptured() || RightButtonHeld()) return;

		const bool turn = keys.KeyPressed("VOB_TURN", true);

		if (!turn && !keys.KeyPressed("VOB_GRAB", true) || Selector.InputBlocked()) return;

		zCVob* target = GetTransformTarget();

		if (!target || CheckIfVobBlocked(target)) return;

		vob = target;
		startTrafo = lastTrafo = vob->trafoObjToWorld;
		startBottom = BottomOffset(vob);
		Begin(turn ? GRAB_TURN : GRAB_MOVE);
	}

	void GrabMode::Begin(GrabAction newAction)
	{
		action = newAction;
		limit = GRAB_FREE;
		localAxes = false;
		snap = false;
		angle = 0.0f;
		directionKnown = false;

		mouse.Start();
		startMouse = zVEC2(mouse.x, mouse.y);
	}

	void GrabMode::Finish(bool keep)
	{
		if (!keep) Apply(startTrafo);

		vob = NULL;
		waitRelease = true;
	}

	void GrabMode::ReadKeys()
	{
		static const char* axisKeys[3] = { "VOB_GRAB_X", "VOB_GRAB_Y", "VOB_GRAB_Z" };

		if (KeyClick(KEY_ESCAPE) || RightButtonHeld())
		{
			Finish(false);
			return;
		}

		if (KeyClick(KEY_RETURN) || KeyClick(KEY_NUMPADENTER) || LeftButtonHeld())
		{
			Finish(true);
			return;
		}

		// the other key: the vob returns and the other action begins
		if (keys.KeyPressed(action == GRAB_MOVE ? "VOB_TURN" : "VOB_GRAB", true))
		{
			Apply(startTrafo);
			Begin(action == GRAB_MOVE ? GRAB_TURN : GRAB_MOVE);
			return;
		}

		if (action == GRAB_MOVE && keys.KeyPressed("VOB_GRAB_SNAP", true))
		{
			// the surface decides where the vob stands, so the axes don't work with it
			snap = !snap;
			limit = GRAB_FREE;
			localAxes = false;
			snap ? print.PrintGreen(GetLang("VOB_GRAB_SNAP_ON")) : print.PrintRed(GetLang("VOB_GRAB_SNAP_OFF"));
		}

		for (int i = 0; i < 3; i++)
		{
			if (keys.KeyPressed(axisKeys[i], true, true)) SetLimit(SlowKeyHeld() ? GRAB_PLANE : GRAB_AXIS, i);
		}
	}

	void GrabMode::SetLimit(GrabLimit newLimit, int newAxis)
	{
		if (snap)
		{
			snap = false;
			print.PrintRed(GetLang("VOB_GRAB_SNAP_OFF"));
		}

		if (limit != newLimit || axis != newAxis)
		{
			limit = newLimit;
			axis = newAxis;
			localAxes = false;
		}
		else if (!localAxes)
		{
			localAxes = true;
		}
		else
		{
			limit = GRAB_FREE;
			localAxes = false;
		}
	}

	void GrabMode::Move()
	{
		mouse.Update(SlowKeyHeld() ? SLOW_MOVE : 1.0f);

		const GrabRay now = MouseRay(mouse.x, mouse.y);
		zVEC3 offset;

		// the mouse points at the sky or along the axis: the vob waits where it is
		if (!Offset(now, offset)) return;

		const zVEC3 pos = startTrafo.GetTranslation() + offset;
		zMAT4 trafo = startTrafo;

		if (!snap || !Snap(now, trafo)) trafo.SetTranslation(pos);

		Apply(trafo);
	}

	void GrabMode::Apply(const zMAT4& trafo)
	{
		if (!memcmp(&trafo, &lastTrafo, sizeof trafo)) return;

		HandleVobTrafo(vob, trafo);
		lastTrafo = trafo;
	}
}
