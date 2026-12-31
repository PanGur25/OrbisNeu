// How far the vob is turned, on a ring around it, and the line to the cursor which leads it

namespace GOTHIC_ENGINE {

	static const float RING_RADIUS = 90.0f; // pixels on a screen with 1080 lines

	// A circle around the axis which begins under the mouse of the start
	struct TurnRing
	{
		zVEC3 center;
		zVEC3 begin; // from the center, as long as the radius
		zVEC3 side;  // a quarter of a turn further

		bool Point(float angle, winzigizmo_vec2& point) const
		{
			return WorldToPixel(center + begin * cosf(angle) + side * sinf(angle), point.x, point.y);
		}
	};

	static winzigizmo_color Faded(winzigizmo_color color, float alpha)
	{
		color.a = alpha;
		return color;
	}

	static bool MakeTurnRing(TurnRing& ring, const zVEC3& center, const zVEC3& axis, const GrabRay& startRay)
	{
		zCCamera* cam = ogame->GetCamera();
		const float depth = (cam->camMatrix * center)[VZ];

		if (depth <= max(cam->nearClipZ, 1.0f)) return false;

		const float radius = RING_RADIUS * zrenderer->vid_ydim / 1080.0f * depth / cam->viewDistanceY;
		zVEC3 under;
		zVEC3 begin = RayMeetsPlane(startRay, center, axis, under) ? under - center : cam->GetVob()->GetRightVectorWorld();

		begin = begin - axis * begin.Dot(axis);

		if (begin.Length() < 0.001f * radius) begin = axis.Cross(cam->GetVob()->GetUpVectorWorld());
		if (begin.Length() < 0.0001f) return false;

		ring.center = center;
		ring.begin = begin.Normalize() * radius;
		ring.side = axis.Cross(ring.begin);

		return true;
	}

	static void DrawSector(const TurnRing& ring, const winzigizmo_vec2& center, float angle, const winzigizmo_color& color)
	{
		const float STEP = PI / 32.0f;
		const int count = (int)(fabsf(angle) / STEP) + 1;
		winzigizmo_vec2 p[3] = { center };

		if (!ring.Point(0.0f, p[1])) return;

		for (int i = 1; i <= count; i++)
		{
			if (!ring.Point(angle * i / count, p[2])) return;

			DrawOverlayPolygon(p, 3, false, color);
			p[1] = p[2];
		}
	}

	static void DrawRing(const TurnRing& ring, const winzigizmo_color& color)
	{
		const int COUNT = 64;
		winzigizmo_vec2 p[COUNT];

		for (int i = 0; i < COUNT; i++)
		{
			if (!ring.Point(2.0f * PI * i / COUNT, p[i])) return;
		}

		DrawOverlayLine(p, COUNT, true, color, 1.5f);
	}

	static void DrawDashes(const winzigizmo_vec2& from, const winzigizmo_vec2& to, const winzigizmo_color& color)
	{
		const float DASH = 7.0f, GAP = 5.0f;
		const float dx = to.x - from.x, dy = to.y - from.y;
		const float length = sqrtf(dx * dx + dy * dy);

		for (float at = 0.0f; at < length; at += DASH + GAP)
		{
			const float a = at / length, b = min(at + DASH, length) / length;
			const winzigizmo_vec2 line[2] = { { from.x + dx * a, from.y + dy * a }, { from.x + dx * b, from.y + dy * b } };

			DrawOverlayLine(line, 2, false, color, 1.2f);
		}
	}

	void GrabMode::DrawTurn() const
	{
		const float FULL = 2.0f * PI;
		const winzigizmo_color color = limit == GRAB_AXIS ? s_gizmo.style.axis[axis] : s_gizmo.style.neutral;
		const float turned = byQuarters ? quarters * PI * 0.5f : TurnAngle();
		TurnRing ring;
		winzigizmo_vec2 center, end;

		if (!MakeTurnRing(ring, grip, TurnAround(), MouseRay(startMouse[0], startMouse[1]))
			|| !WorldToPixel(ring.center, center.x, center.y)) return;

		if (fabsf(turned) >= FULL) DrawSector(ring, center, FULL, Faded(color, 0.15f));

		DrawSector(ring, center, fmodf(turned, FULL), Faded(color, 0.3f));
		DrawRing(ring, Faded(color, 0.6f));

		if (ring.Point(0.0f, end))
		{
			const winzigizmo_vec2 line[2] = { center, end };
			DrawOverlayLine(line, 2, false, Faded(color, 0.5f), 1.2f);
		}

		if (ring.Point(turned, end))
		{
			const winzigizmo_vec2 line[2] = { center, end };
			DrawOverlayLine(line, 2, false, Faded(color, 1.0f), 2.2f);
		}

		if (number.IsActive()) return; // the cursor does not lead now

		const winzigizmo_vec2 cursor = { mouse.seenX, mouse.seenY };

		DrawDashes(center, cursor, Faded(s_gizmo.style.neutral, 0.75f));
	}
}
