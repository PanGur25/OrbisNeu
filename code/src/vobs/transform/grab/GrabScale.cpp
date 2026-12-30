// The size of the vob: the farther the mouse goes from it on the screen, the bigger it becomes

namespace GOTHIC_ENGINE {

	float GrabMode::MouseFactor() const
	{
		const float NEAR_CENTER = 10.0f; // pixels: from there a small movement would make the vob huge
		winzigizmo_vec2 center;

		if (!WorldToPixel(startTrafo.GetTranslation(), center.x, center.y)) return 1.0f;

		const float start = sqrtf((startMouse[0] - center.x) * (startMouse[0] - center.x) + (startMouse[1] - center.y) * (startMouse[1] - center.y));
		const float now = sqrtf((mouse.x - center.x) * (mouse.x - center.x) + (mouse.y - center.y) * (mouse.y - center.y));

		// the mouse was over the vob itself: its way counts, not the ratio
		if (start < NEAR_CENTER) return 1.0f + (now - start) * 0.01f;

		return now / start;
	}

	void GrabMode::Scale()
	{
		const float SMALLEST = 0.001f;

		mouse.Update(SlowKeyHeld() ? SLOW_MOVE : 1.0f);

		const bool typed = number.IsActive();
		const bool each = typed && NumberCount() > 1 && number.IsTyped(1); // its own number for every axis, otherwise one for all
		const float value = max(fabsf(typed ? number.Get(0, 1.0f) : MouseFactor()), SMALLEST);
		zVEC3 now(1.0f, 1.0f, 1.0f);

		for (int i = 0; i < 3; i++)
		{
			if (limit == GRAB_FREE || (limit == GRAB_AXIS) == (i == axis)) now[i] = each && i < NumberCount() ? max(fabsf(number.Get(i, 1.0f)), SMALLEST) : value;
		}

		if (now[0] == factor[0] && now[1] == factor[1] && now[2] == factor[2]) return;

		factor = now;
		size.Apply(vob, factor);
	}
}
