// Lines of the axes which the vob moves along or turns around, and the distance or the angle

namespace GOTHIC_ENGINE {

	// Leaves the part of the line inside the screen. A line far behind the edges would lose precision
	static bool ClipToScreen(winzigizmo_vec2* p, float w, float h)
	{
		const float dx = p[1].x - p[0].x;
		const float dy = p[1].y - p[0].y;
		const float dir[4] = { -dx, dx, -dy, dy };
		const float dist[4] = { p[0].x, w - p[0].x, p[0].y, h - p[0].y };
		float enter = 0.0f, leave = 1.0f;

		for (int i = 0; i < 4; i++)
		{
			if (dir[i] == 0.0f)
			{
				if (dist[i] < 0.0f) return false;
				continue;
			}

			const float t = dist[i] / dir[i];

			if (dir[i] < 0.0f) enter = max(enter, t);
			else leave = min(leave, t);
		}

		if (enter >= leave) return false;

		const winzigizmo_vec2 first = p[0];

		p[0].x = first.x + dx * enter;
		p[0].y = first.y + dy * enter;
		p[1].x = first.x + dx * leave;
		p[1].y = first.y + dy * leave;

		return true;
	}

	void GrabMode::DrawAxis(int index) const
	{
		const float LENGTH = 100000.0f;
		zCCamera* cam = ogame->GetCamera();
		const zVEC3 center = grip;
		const zVEC3 dir = Axis(index);

		zVEC3 a = cam->camMatrix * (center - dir * LENGTH);
		zVEC3 b = cam->camMatrix * (center + dir * LENGTH);
		const float nearZ = max(cam->nearClipZ, 1.0f);

		if (a[VZ] < nearZ && b[VZ] < nearZ) return;

		if (a[VZ] < nearZ) a = a + (b - a) * ((nearZ - a[VZ]) / (b[VZ] - a[VZ]));
		else if (b[VZ] < nearZ) b = b + (a - b) * ((nearZ - b[VZ]) / (a[VZ] - b[VZ]));

		winzigizmo_vec2 line[2];
		cam->Project(&a, line[0].x, line[0].y);
		cam->Project(&b, line[1].x, line[1].y);

		if (!ClipToScreen(line, (float)zrenderer->vid_xdim, (float)zrenderer->vid_ydim)) return;

		DrawOverlayLine(line, 2, false, s_gizmo.style.axis[index], 1.5f);
	}

	void GrabMode::DrawOffset() const
	{
		const zVEC3 moved = lastTrafo.GetTranslation() - startTrafo.GetTranslation();
		char text[48] = "";

		for (int human = 0; human < 3; human++)
		{
			const int i = HumanAxes::ToEngine(human);

			if (limit == GRAB_AXIS && i != axis || limit == GRAB_PLANE && i == axis) continue;

			const size_t used = strlen(text);
			_snprintf_s(text + used, sizeof text - used, _TRUNCATE, "%c %.1f  ", 'X' + human, moved.Dot(Axis(i)));
		}

		DrawLabel(text);
	}

	void GrabMode::DrawAngle() const
	{
		char text[48];

		if (byQuarters) _snprintf_s(text, sizeof text, _TRUNCATE, "%c %d\xB0", HumanAxes::Letter(axis), (int)HumanAxes::Turn(quarters * 90.0f));
		else if (limit == GRAB_PLANE)
		{
			int sideAxis, tiltAxis;
			float side, tilt;

			RollAngles(sideAxis, tiltAxis, side, tilt);
			_snprintf_s(text, sizeof text, _TRUNCATE, "%c %.1f\xB0  %c %.1f\xB0",
				HumanAxes::Letter(sideAxis), HumanAxes::Turn(side) * DEGREE, HumanAxes::Letter(tiltAxis), HumanAxes::Turn(tilt) * DEGREE);
		}
		else if (limit == GRAB_AXIS) _snprintf_s(text, sizeof text, _TRUNCATE, "%c %.1f\xB0", HumanAxes::Letter(axis), HumanAxes::Turn(TurnAngle()) * DEGREE);
		else _snprintf_s(text, sizeof text, _TRUNCATE, "%.1f\xB0", angle * DEGREE);

		DrawLabel(text);
	}

	void GrabMode::DrawSize() const
	{
		const zVEC3 now = size.Get(factor);
		char text[80];

		_snprintf_s(text, sizeof text, _TRUNCATE, "x %.3f", factor[limit == GRAB_AXIS ? axis : limit == GRAB_PLANE ? (axis + 1) % 3 : 0]);

		for (int human = 0; human < 3; human++)
		{
			const int i = HumanAxes::ToEngine(human);

			if (now[i] == 0.0f) continue;

			const size_t used = strlen(text);
			_snprintf_s(text + used, sizeof text - used, _TRUNCATE, "  %.1f", now[i]);
		}

		DrawLabel(text);
	}

	void GrabMode::DrawNumbers() const
	{
		std::string text;

		for (int i = 0; i < NumberCount(); i++)
		{
			const bool named = action != GRAB_SCALE && (action == GRAB_MOVE || limit != GRAB_FREE) || limit == GRAB_AXIS;

			if (named) text += std::string(1, HumanAxes::Letter(NumberAxis(i))) + " ";
			else if (action == GRAB_SCALE) text += "x ";

			text += number.GetText(i);
			if (action == GRAB_TURN) text += "\xB0";
			text += "  ";
		}

		DrawLabel(&text[0]);
	}

	void GrabMode::DrawLabel(char* text) const
	{
		winzigizmo_vec2 place;

		if (!WorldToPixel(grip + lastTrafo.GetTranslation() - startTrafo.GetTranslation(), place.x, place.y)) return;

		place.x += 16.0f;
		place.y += 16.0f;

		GizmoDrawText(place, text, limit == GRAB_AXIS ? s_gizmo.style.axis[axis] : s_gizmo.style.neutral);
	}

	void GrabMode::Render()
	{
		if (!vob || !screen || !LoadOverlayTexture()) return;

		const OverlayState state;

		ogame->GetCamera()->Activate();

		for (int i = 0; i < 3; i++)
		{
			if (limit == GRAB_AXIS && i == axis || limit == GRAB_PLANE && i != axis) DrawAxis(i);
		}

		if (action == GRAB_TURN && limit != GRAB_PLANE) DrawTurn();

		if (number.IsActive()) DrawNumbers();
		else if (action == GRAB_MOVE) DrawOffset();
		else if (action == GRAB_TURN) DrawAngle();
		else DrawSize();
	}
}
