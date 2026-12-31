// The size of the vob: the farther the mouse goes from it on the screen, the bigger it becomes

namespace GOTHIC_ENGINE {

	float GrabMode::MouseFactor() const
	{
		const float NEAR_CENTER = 10.0f; // pixels: from there a small movement would make the vob huge
		winzigizmo_vec2 center;

		if (!WorldToPixel(grip, center.x, center.y)) return 1.0f;

		const float start = sqrtf((startMouse[0] - center.x) * (startMouse[0] - center.x) + (startMouse[1] - center.y) * (startMouse[1] - center.y));
		const float now = sqrtf((mouse.x - center.x) * (mouse.x - center.x) + (mouse.y - center.y) * (mouse.y - center.y));

		// the mouse was over the vob itself: its way counts, not the ratio
		if (start < NEAR_CENTER) return 1.0f + (now - start) * 0.01f;

		return now / start;
	}

	// In a group everything grows in its own place, and what has no size of its own stays as it is
	bool GrabMode::ReadSizes()
	{
		std::vector<zCVob*> vobs = vobGroup.GetMembers();

		vobs.insert(vobs.begin(), theApp.GetSelectedVob());
		sizes.clear();

		for (size_t i = 0; i < vobs.size(); i++)
		{
			VobSize one;

			if ((!i || vobs[i] != vobs[0]) && one.Read(vobs[i])) sizes.push_back(std::make_pair(KeptVob(vobs[i]), one));
		}

		if (sizes.empty()) return false;

		size = sizes[0].second;
		return true;
	}

	void GrabMode::RestoreSizes() const
	{
		for (const auto& one : sizes) one.second.Restore(one.first.Get());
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
			if (limit == GRAB_FREE || (limit == GRAB_AXIS) == (i == axis)) now[i] = value;
		}

		for (int i = 0; each && i < NumberCount(); i++) now[NumberAxis(i)] = max(fabsf(number.Get(i, 1.0f)), SMALLEST);

		if (now[0] == factor[0] && now[1] == factor[1] && now[2] == factor[2]) return;

		factor = now;

		for (const auto& one : sizes) one.second.Apply(one.first.Get(), factor);
	}
}
