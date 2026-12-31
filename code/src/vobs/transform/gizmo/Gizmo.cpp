// Transform gizmo for the selected vob (libs/winzigizmo does the math and the hit tests).
// Off by default, toggled by the toolbar button or the key through the "showGizmo" setting.
// The handles follow the current tool: VOB_TRANSLATE, VOB_ROTATE, VOB_ONEMODE (both).

namespace GOTHIC_ENGINE {

	Gizmo gizmo;

	static winzigizmo s_gizmo;
	static zCVob* s_gizmoVob = NULL;         // vob under the gizmo
	static zMAT4 s_gizmoTrafo;               // its matrix; kept between frames during a drag
	static GroupMove s_gizmoMove;            // the group during a drag
	static bool s_gizmoCaptured = false;     // the left button went down on the gizmo

	static void GizmoApplyTranslation(zCVob* vob)
	{
		HandleVobTranslation(vob, s_gizmoTrafo.GetTranslation());
	}

	static void GizmoApplyRotation(zCVob* vob)
	{
		zMAT4 trafo = s_gizmoTrafo;
		trafo.SetTranslation(vob->GetPositionWorld());

		matrixUpdate.OnUpdateMatrix(vob);
		worldChanges.Set(true);

		if (IsVobMover(vob))
		{
			vob->SetTrafoObjToWorld(trafo);
			return;
		}

		HandleVobRotationMatrix(vob, trafo);

		if (dynamic_cast<zCVobWaypoint*>(vob))
		{
			WayMovePoint(vob);
		}
	}

	// Vob the gizmo has to be shown for, or NULL
	static zCVob* GizmoGetTarget()
	{
		return theApp.options.GetIntVal("showGizmo") && !Grab.IsActive() ? GetTransformTarget() : NULL;
	}

	bool Gizmo::IsCaptured()
	{
		return s_gizmoCaptured;
	}

	// The keys which move and rotate the vob: never during a drag, and by the setting not at all while the gizmo is on
	bool Gizmo::AreMoveKeysBlocked()
	{
		return s_gizmoCaptured || (theApp.options.GetIntVal("showGizmo") && theApp.options.GetIntVal("blockKeysWithGizmo"));
	}

	void Gizmo::Toggle()
	{
		const int show = !theApp.options.GetIntVal("showGizmo");

		theApp.options.SetIntVal("showGizmo", show);

		auto setButton = (callIntFunc)GetProcAddress(theApp.module, "SetGizmoButton");
		setButton(show);
	}

	// A ring which is not seen from its edge is turned by going around the vob
	static bool GoesAround()
	{
		return (s_gizmo.drag.handle & (WINZIGIZMO_ROTATE | WINZIGIZMO_ROTATE_VIEW)) && !s_gizmo.drag.edge_on;
	}

	// Shift slows the rings down too, but not the mouse on them: it has to go around the vob, and a slow
	// mouse could not do it. The angle itself is made smaller, and the ring is asked once more to use it.
	// When the cursor has come out on the other side of the scene, this jump does not turn at all.
	static void ManipulateRings(uint32_t id, int rings, int mode, bool jumped, float* matrix)
	{
		const bool around = winzigizmo_is_using_id(&s_gizmo, id) && GoesAround();
		const float speed = !around ? 1.0f : jumped ? 0.0f : SlowKeyHeld() ? SLOW_TURN : 1.0f;
		const float before = s_gizmo.drag.angle;
		const int commands = s_gizmo.cmd_count;
		const int points = s_gizmo.point_count;

		winzigizmo_manipulate_matrix(&s_gizmo, id, rings, mode, matrix);

		if (speed == 1.0f || !winzigizmo_is_using_id(&s_gizmo, id)) return;

		s_gizmo.drag.angle = before + (s_gizmo.drag.angle - before) * speed;
		s_gizmo.cmd_count = commands;
		s_gizmo.point_count = points;

		winzigizmo_manipulate_matrix(&s_gizmo, id, rings, mode, matrix);
	}

	// Where the mouse is for the gizmo: during a drag it may leave the screen, see DragMouse.h
	static const DragMouse& GizmoMouse()
	{
		static DragMouse mouse;
		const winzigizmo_drag& drag = s_gizmo.drag;

		if (!drag.id) mouse.Start();
		else if (!theApp.GameFocused()) mouse.Pause();
		else if (!SlowKeyHeld()) mouse.Update(1.0f);
		else mouse.Update(!(drag.handle & (WINZIGIZMO_ROTATE | WINZIGIZMO_ROTATE_VIEW)) ? SLOW_MOVE : drag.edge_on ? SLOW_TURN : 1.0f);

		return mouse;
	}

	// Runs before the rest of the input: a click that lands on the gizmo must not pick a vob
	void Gizmo::Update()
	{
		static bool init = false;

		if (!init)
		{
			init = true;
			winzigizmo_init(&s_gizmo);
			s_gizmo.convention = WINZIGIZMO_ROW_MAJOR; // the layout of zMAT4
			HumanAxes::PaintGizmo(s_gizmo.style);
		}

		s_gizmo.cmd_count = 0;

		const bool focused = theApp.GameFocused();
		const bool down = focused && LeftButtonHeld();

		zCVob* vob = GizmoGetTarget();

		if (!vob)
		{
			s_gizmo.drag.id = 0;
			s_gizmo.candidate.id = 0;
			s_gizmoVob = NULL;
		}
		else
		{
			zCCamera* cam = ogame->GetCamera();
			const float w = (float)zrenderer->vid_xdim;
			const float h = (float)zrenderer->vid_ydim;
			const bool rmb = RightButtonHeld(); // camera control

			cam->Activate();

			// The same projection as zCCamera::Project
			zMAT4 proj;
			memset(&proj, 0, sizeof proj);

			proj.v[0][0] = 2.0f * cam->viewDistanceX / w;
			proj.v[0][2] = 2.0f * cam->vpData.xcenter / w - 1.0f;
			proj.v[1][1] = 2.0f * cam->viewDistanceY / h;
			proj.v[1][2] = 1.0f - 2.0f * cam->vpData.ycenter / h;
			proj.v[2][2] = 1.0f;
			proj.v[2][3] = -cam->nearClipZ;
			proj.v[3][2] = 1.0f;

			winzigizmo_frame frame;
			memset(&frame, 0, sizeof frame);

			const bool allowed = picking.TryPickMouse();
			const DragMouse& mouse = GizmoMouse();

			frame.view = &cam->camMatrix.v[0][0];
			frame.proj = &proj.v[0][0];
			frame.w = w;
			frame.h = h;
			const bool around = s_gizmo.drag.id && GoesAround();

			frame.mouse_x = around ? mouse.seenX : mouse.x;
			frame.mouse_y = around ? mouse.seenY : mouse.y;
			frame.mouse_down = down;
			frame.mouse_over = focused && allowed && !rmb
				&& frame.mouse_x >= 0 && frame.mouse_x < w && frame.mouse_y < h;
			frame.cancel = rmb;

			winzigizmo_begin(&s_gizmo, &frame);

			const SpacerToolMode tool = GetSelectedTool();

			// Two gizmos in one place, because their axes differ: the arrows follow the vob only
			// in the LOCAL mode, the rings turn together with the vob in every mode but WORLD.
			// Vobs are aligned in memory, so id + 1 is free.
			const uint32_t moveId = (uint32_t)vob;
			const uint32_t rotateId = moveId + 1;
			const bool wasUsing = winzigizmo_is_using_id(&s_gizmo, moveId) || winzigizmo_is_using_id(&s_gizmo, rotateId);

			if (!wasUsing || s_gizmoVob != vob)
			{
				s_gizmoTrafo = GroupMove::GetPivot();
				s_gizmoVob = vob;
			}

			const zMAT4 before = s_gizmoTrafo;
			float* matrix = &s_gizmoTrafo.v[0][0];

			if (tool == TM_ROTATE || tool == TM_ONEMODE)
			{
				ManipulateRings(rotateId, tool == TM_ROTATE ? WINZIGIZMO_ROTATE | WINZIGIZMO_ROTATE_VIEW : WINZIGIZMO_ROTATE,
					theApp.rotMod == zMH_WORLD ? WINZIGIZMO_WORLD : WINZIGIZMO_LOCAL, mouse.HasJumped(), matrix);
			}

			if (tool != TM_ROTATE)
			{
				winzigizmo_manipulate_matrix(&s_gizmo, moveId, WINZIGIZMO_TRANSLATE,
					theApp.rotMod == zMH_LOCALE ? WINZIGIZMO_LOCAL : WINZIGIZMO_WORLD, matrix);
			}

			if (!wasUsing && winzigizmo_is_using(&s_gizmo) && CheckIfVobBlocked(vob))
			{
				s_gizmo.drag.id = 0;
				s_gizmoTrafo = before;
			}

			if (!wasUsing && winzigizmo_is_using(&s_gizmo)) s_gizmoMove.Begin();

			bool moved = false, turned = false;

			for (int r = 0; r < 3; r++)
			{
				moved = moved || before.v[r][3] != s_gizmoTrafo.v[r][3];
				turned = turned || memcmp(&before.v[r][0], &s_gizmoTrafo.v[r][0], 3 * sizeof(float));
			}

			if (vobGroup.IsActive())
			{
				if (moved || turned) s_gizmoMove.Apply(s_gizmoTrafo);
			}
			else
			{
				if (moved) GizmoApplyTranslation(vob);
				if (turned) GizmoApplyRotation(vob);
			}

			if (s_gizmo.pressed && winzigizmo_is_over(&s_gizmo))
			{
				s_gizmoCaptured = true;
			}
		}

		if (!down)
		{
			s_gizmoCaptured = false;
		}

		if (s_gizmoCaptured)
		{
			zinput->ClearKey(MOUSE_LEFT);
			ClearLMB();
		}
	}
}
