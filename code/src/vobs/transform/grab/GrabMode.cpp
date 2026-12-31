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
		byQuarters = false;
		quarters = 0;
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

			if (!vob) return true;

			if (action == GRAB_MOVE) Move();
			else if (action == GRAB_TURN) Turn();
			else Scale();
		}
		else mouse.Pause();

		return true;
	}

	void GrabMode::TryStart()
	{
		if (!theApp.GameFocused() || gizmo.IsCaptured() || selectBox.IsDrawn() || RightButtonHeld()) return;

		GrabAction newAction;

		if (ReadAction(newAction) && !picking.IsInputBlocked()) Start(newAction);
	}

	void GrabMode::Start(GrabAction newAction)
	{
		zCVob* target = GetTransformTarget();

		if (!target || CheckIfVobBlocked(target)) return;

		if (newAction == GRAB_SCALE && !ReadSizes())
		{
			print.PrintRed(GetLang("VOB_SCALE_NO_SIZE"));
			return;
		}

		vob = target;
		move.Begin();
		startTrafo = lastTrafo = move.GetStart();
		startBottom = move.GetBottom();
		grip = FindGrip();
		Begin(newAction);
	}

	bool GrabMode::ReadAction(GrabAction& newAction) const
	{
		if (keys.KeyPressed("VOB_GRAB", true)) newAction = GRAB_MOVE;
		else if (keys.KeyPressed("VOB_TURN", true)) newAction = GRAB_TURN;
		else if (keys.KeyPressed("VOB_SCALE", true)) newAction = GRAB_SCALE;
		else return false;

		return true;
	}

	void GrabMode::Begin(GrabAction newAction)
	{
		action = newAction;
		limit = GRAB_FREE;
		localAxes = false;
		snap = false;
		angle = 0.0f;
		directionKnown = false;
		factor = zVEC3(1.0f, 1.0f, 1.0f);
		number.Clear();
		quarters = 0;
		byQuarters = action == GRAB_TURN && !vobGroup.IsActive() && size.Read(vob) && size.TurnsByQuarters(vob);

		if (byQuarters)
		{
			limit = GRAB_AXIS; // as one turns a thing which stands on the floor
			axis = VY;
		}

		zinput->ClearKeyBuffer(); // digits pressed before belong to other tools

		mouse.Start();
		startMouse = zVEC2(mouse.x, mouse.y);
	}

	void GrabMode::Finish(bool keep)
	{
		zCVob* const scaled = action == GRAB_SCALE || byQuarters ? vob : NULL;

		if (!keep)
		{
			Return();
			history.JoinNextEdit({});
		}

		vob = NULL;
		move.End();
		sizes.clear();
		waitRelease = true;

		if (scaled) vobProperties.SelectObject(scaled); // the window of the properties shows the size
	}

	// Everything as it was before the key
	void GrabMode::Return()
	{
		if (action == GRAB_SCALE) RestoreSizes();
		else if (byQuarters) size.Restore(vob);
		else Apply(startTrafo);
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
		GrabAction newAction;

		if (ReadAction(newAction) && newAction != action)
		{
			Return();

			if (newAction == GRAB_SCALE && !ReadSizes())
			{
				print.PrintRed(GetLang("VOB_SCALE_NO_SIZE"));
				newAction = action;
			}

			Begin(newAction);
			return;
		}

		if (action == GRAB_MOVE && keys.KeyPressed("VOB_GRAB_SNAP", true))
		{
			// the surface decides where the vob stands, so the axes don't work with it
			snap = !snap;
			limit = GRAB_FREE;
			localAxes = false;
			number.Clear();
			snap ? print.PrintGreen(GetLang("VOB_GRAB_SNAP_ON")) : print.PrintRed(GetLang("VOB_GRAB_SNAP_OFF"));
		}

		for (int i = 0; i < 3; i++)
		{
			if (keys.KeyPressed(axisKeys[i], true, true)) SetLimit(SlowKeyHeld() ? GRAB_PLANE : GRAB_AXIS, HumanAxes::ToEngine(i));
		}

		if (!snap) number.ReadKeys(NumberCount()); // there the surface decides
	}

	int GrabMode::NumberCount() const
	{
		if (limit == GRAB_AXIS) return 1;
		if (action == GRAB_SCALE) return limit == GRAB_FREE ? size.GetCount() : 1;
		if (limit == GRAB_PLANE) return 2;

		return action == GRAB_MOVE ? 3 : 1; // a free turn goes around the look of the camera
	}

	// The axis which this number belongs to: they are typed in the order X, Y, Z of a person
	int GrabMode::NumberAxis(int index) const
	{
		for (int human = 0; human < 3; human++)
		{
			const int i = HumanAxes::ToEngine(human);

			if (limit == GRAB_AXIS && i != axis || limit == GRAB_PLANE && i == axis) continue;
			if (action == GRAB_SCALE && !size.HasAxis(i)) continue;
			if (index-- == 0) return i;
		}

		return axis; // a light has one size and no axes
	}

	void GrabMode::SetLimit(GrabLimit newLimit, int newAxis)
	{
		if (snap)
		{
			snap = false;
			print.PrintRed(GetLang("VOB_GRAB_SNAP_OFF"));
		}

		if (byQuarters)
		{
			if (newLimit != GRAB_AXIS || newAxis == axis) return;

			Return();
			quarters = 0;
			axis = newAxis;
			angle = 0.0f;
			directionKnown = false;
			return;
		}

		if (action == GRAB_SCALE)
		{
			if (!size.HasAxis(newAxis)) return;

			limit = limit == newLimit && axis == newAxis ? GRAB_FREE : newLimit;
			axis = newAxis;
			localAxes = size.IsLocal();
			return;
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
		zVEC3 offset(0.0f, 0.0f, 0.0f);

		if (number.IsActive())
		{
			for (int i = 0; i < NumberCount(); i++) offset = offset + Axis(NumberAxis(i)) * number.Get(i, 0.0f);
		}
		// the mouse points at the sky or along the axis: the vob waits where it is
		else if (!Offset(now, offset)) return;

		const zVEC3 pos = startTrafo.GetTranslation() + offset;
		zMAT4 trafo = startTrafo;

		if (!snap || !Snap(now, trafo)) trafo.SetTranslation(pos);

		Apply(trafo);
	}

	void GrabMode::Apply(const zMAT4& trafo)
	{
		if (!memcmp(&trafo, &lastTrafo, sizeof trafo)) return;

		move.Apply(trafo);
		lastTrafo = trafo;
	}
}
