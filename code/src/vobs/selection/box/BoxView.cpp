// See BoxView.h

namespace GOTHIC_ENGINE {

	BoxView::BoxView(const BoxArea& area)
	{
		zCCamera* const cam = ogame->GetCamera();
		const zVEC3 middle(0.0f, 0.0f, 1.0f), step(1.0f, 1.0f, 1.0f);
		winzigizmo_vec2 zero, one;

		cam->Project(&middle, zero.x, zero.y);
		cam->Project(&step, one.x, one.y);

		const float x1 = (area.mins.x - zero.x) / (one.x - zero.x), x2 = (area.maxs.x - zero.x) / (one.x - zero.x);
		const float y1 = (area.mins.y - zero.y) / (one.y - zero.y), y2 = (area.maxs.y - zero.y) / (one.y - zero.y);

		left = min(x1, x2);
		right = max(x1, x2);
		low = min(y1, y2);
		high = max(y1, y2);
		nearest = max(cam->nearClipZ, 1.0f);
	}

	float BoxView::GetSide(int wall, const zVEC3& point) const
	{
		switch (wall)
		{
		case 0: return point[VZ] - nearest;
		case 1: return point[VX] - left * point[VZ];
		case 2: return right * point[VZ] - point[VX];
		case 3: return point[VY] - low * point[VZ];
		default: return high * point[VZ] - point[VY];
		}
	}

	bool BoxView::Has(const zVEC3& point) const
	{
		for (int wall = 0; wall < WALLS; wall++)
		{
			if (GetSide(wall, point) < 0.0f) return false;
		}

		return true;
	}

	bool BoxView::IsBeside(const zVEC3* points, int count) const
	{
		for (int wall = 0; wall < WALLS; wall++)
		{
			int outside = 0;
			while (outside < count && GetSide(wall, points[outside]) < 0.0f) outside++;

			if (outside == count) return true;
		}

		return false;
	}

	int BoxView::Cut(const zVEC3 (&triangle)[3], zVEC3 (&inside)[MOST_CORNERS]) const
	{
		if (IsBeside(triangle, 3)) return 0;

		zVEC3 before[MOST_CORNERS];
		int count = 3;

		for (int i = 0; i < 3; i++) inside[i] = triangle[i];

		// one wall after the other cuts off what is behind it; each one adds one corner at most
		for (int wall = 0; wall < WALLS && count; wall++)
		{
			const int all = count;
			for (int i = 0; i < all; i++) before[i] = inside[i];
			count = 0;

			for (int i = 0; i < all; i++)
			{
				const zVEC3& a = before[i];
				const zVEC3& b = before[(i + 1) % all];
				const float sideA = GetSide(wall, a), sideB = GetSide(wall, b);

				if (sideA >= 0.0f) inside[count++] = a;
				if ((sideA >= 0.0f) != (sideB >= 0.0f)) inside[count++] = a + (b - a) * (sideA / (sideA - sideB));
			}
		}

		return count;
	}

	winzigizmo_vec2 BoxView::GetPlace(const zVEC3& point) const
	{
		return { (point[VX] / point[VZ] - left) / (right - left), (point[VY] / point[VZ] - low) / (high - low) };
	}
}
