// Turning the vob around its position with the mouse

namespace GOTHIC_ENGINE {

	// The angle is counted counterclockwise for the one who looks along the axis
	static zVEC3 TurnVector(const zVEC3& v, const zVEC3& axis, float angle)
	{
		const float c = cosf(angle);

		return v * c + axis.Cross(v) * sinf(angle) + axis * (axis.Dot(v) * (1.0f - c));
	}

	static void TurnTrafo(zMAT4& trafo, const zVEC3& axis, float angle)
	{
		for (int i = 0; i < 3; i++)
		{
			const zVEC3 v = TurnVector(zVEC3(trafo.v[0][i], trafo.v[1][i], trafo.v[2][i]), axis, angle);

			for (int r = 0; r < 3; r++) trafo.v[r][i] = v[r];
		}
	}

	// How far the mouse has gone around the vob on the screen. It is added up in every frame,
	// so there can be many full turns
	void GrabMode::FollowAngle()
	{
		const float NEAR_CENTER = 4.0f; // pixels: the direction is not reliable there
		winzigizmo_vec2 center;

		if (!WorldToPixel(startTrafo.GetTranslation(), center.x, center.y)) return;

		const float dx = mouse.x - center.x;
		const float dy = center.y - mouse.y;

		if (dx * dx + dy * dy < NEAR_CENTER * NEAR_CENTER) return;

		const float direction = atan2f(dy, dx);

		if (directionKnown)
		{
			float step = direction - lastDirection;

			if (step > PI) step -= 2.0f * PI;
			if (step < -PI) step += 2.0f * PI;

			angle += step * (SlowKeyHeld() ? SLOW_TURN : 1.0f);
		}

		lastDirection = direction;
		directionKnown = true;
	}

	// Around two axes: the mouse rolls the vob like a ball. The axis that looks more upwards on the screen
	// gets the movement to the sides, the other one gets the movement up and down
	void GrabMode::RollAngles(int& sideAxis, int& tiltAxis, float& side, float& tilt) const
	{
		const float RADIANS_IN_PIXEL = 0.01f;
		zCVob* cam = ogame->GetCamera()->GetVob();
		const zVEC3 up = cam->GetUpVectorWorld();
		const zVEC3 right = cam->GetRightVectorWorld();
		const zVEC3 front = cam->GetAtVectorWorld() * -1.0f; // the side of the vob which one sees

		sideAxis = (axis + 1) % 3;
		tiltAxis = (axis + 2) % 3;

		if (fabsf(Axis(tiltAxis).Dot(up)) > fabsf(Axis(sideAxis).Dot(up)))
		{
			const int other = sideAxis;
			sideAxis = tiltAxis;
			tiltAxis = other;
		}

		side = (mouse.x - startMouse[0]) * RADIANS_IN_PIXEL;
		tilt = (startMouse[1] - mouse.y) * RADIANS_IN_PIXEL;

		// the side which one sees has to follow the mouse
		if (Axis(sideAxis).Cross(front).Dot(right) < 0.0f) side = -side;
		if (Axis(tiltAxis).Cross(front).Dot(up) < 0.0f) tilt = -tilt;
	}

	// The angle around the axis itself: the same whatever side the camera looks from
	float GrabMode::TurnAngle() const
	{
		if (number.IsActive()) return number.Get(0, 0.0f) / DEGREE;

		const bool fromBehind = limit == GRAB_AXIS && Axis(axis).Dot(ogame->GetCamera()->GetVob()->GetAtVectorWorld()) < 0.0f;

		return fromBehind ? -angle : angle;
	}

	void GrabMode::TurnBox()
	{
		mouse.Update(1.0f);
		FollowAngle();

		const int now = (int)floorf(TurnAngle() / (PI * 0.5f) + 0.5f);

		if (now == quarters) return;

		quarters = now;
		size.Turn(vob, axis, abs(quarters));
	}

	void GrabMode::Turn()
	{
		if (byQuarters)
		{
			TurnBox();
			return;
		}

		zMAT4 trafo = startTrafo;

		if (limit == GRAB_PLANE && number.IsActive())
		{
			mouse.Update(1.0f);

			for (int i = 0; i < NumberCount(); i++) TurnTrafo(trafo, Axis(NumberAxis(i)), number.Get(i, 0.0f) / DEGREE);
		}
		else if (limit == GRAB_PLANE)
		{
			int sideAxis, tiltAxis;
			float side, tilt;

			mouse.Update(SlowKeyHeld() ? SLOW_TURN : 1.0f);
			RollAngles(sideAxis, tiltAxis, side, tilt);
			TurnTrafo(trafo, Axis(sideAxis), side);
			TurnTrafo(trafo, Axis(tiltAxis), tilt);
		}
		else
		{
			const zVEC3 around = limit == GRAB_AXIS ? Axis(axis) : ogame->GetCamera()->GetVob()->GetAtVectorWorld();

			mouse.Update(1.0f); // the angle is slowed down, not the mouse: otherwise it could not go around
			FollowAngle();
			TurnTrafo(trafo, around, TurnAngle());
		}

		Apply(trafo);
	}
}
