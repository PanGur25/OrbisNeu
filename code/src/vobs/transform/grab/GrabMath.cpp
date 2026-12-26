// From the mouse on the screen to the offset of the vob in the world

namespace GOTHIC_ENGINE {

	static GrabRay MouseRay(float x, float y)
	{
		zCCamera* cam = ogame->GetCamera();
		cam->Activate();

		GrabRay ray;
		// zCCamera::BackProject takes only whole pixels, slow movement needs their parts
		const float DEPTH = 1000.0f;
		const zVEC3 far_((x - cam->vpData.xcenter) * DEPTH / cam->viewDistanceX,
			(cam->vpData.ycenter - y) * DEPTH / cam->viewDistanceY, DEPTH);

		cam->camMatrixInv.GetTranslation(ray.origin);
		ray.dir = (cam->camMatrixInv * far_ - ray.origin).Normalize();

		return ray;
	}

	// Direction of X, Y or Z: of the world or of the vob
	zVEC3 GrabMode::Axis(int index) const
	{
		if (localAxes)
		{
			return zVEC3(startTrafo.v[0][index], startTrafo.v[1][index], startTrafo.v[2][index]).Normalize();
		}

		return zVEC3(index == 0 ? 1.0f : 0.0f, index == 1 ? 1.0f : 0.0f, index == 2 ? 1.0f : 0.0f);
	}

	static bool RayMeetsPlane(const GrabRay& ray, const zVEC3& onPlane, const zVEC3& normal, zVEC3& point)
	{
		const float MAX_DISTANCE = 200000.0f; // near the horizon a pixel is worth kilometres
		const float slope = ray.dir.Dot(normal);

		if (fabsf(slope) < 0.0001f) return false;

		const float distance = (onPlane - ray.origin).Dot(normal) / slope;

		if (distance <= 0.0f || distance > MAX_DISTANCE) return false;

		point = ray.origin + ray.dir * distance;
		return true;
	}

	// The point of the axis which is the closest to the ray
	static bool RayNearAxis(const GrabRay& ray, const zVEC3& onAxis, const zVEC3& axisDir, zVEC3& point)
	{
		const zVEC3 toRay = ray.origin - onAxis;
		const float cosine = ray.dir.Dot(axisDir);
		const float apart = 1.0f - cosine * cosine;

		if (apart < 0.0005f) return false; // the axis goes straight away from the camera

		const float alongRay = (cosine * toRay.Dot(axisDir) - toRay.Dot(ray.dir)) / apart;

		if (alongRay <= 0.0f) return false;

		point = onAxis + axisDir * (toRay.Dot(axisDir) + cosine * alongRay);
		return true;
	}

	bool GrabMode::PointUnderMouse(const GrabRay& ray, zVEC3& point) const
	{
		const zVEC3 center = startTrafo.GetTranslation();

		if (limit == GRAB_AXIS) return RayNearAxis(ray, center, Axis(axis), point);
		if (limit == GRAB_PLANE) return RayMeetsPlane(ray, center, Axis(axis), point);

		return RayMeetsPlane(ray, center, ogame->GetCamera()->GetVob()->GetAtVectorWorld(), point);
	}

	// How far the mouse has carried the vob from the start
	bool GrabMode::Offset(const GrabRay& now, zVEC3& offset) const
	{
		const GrabRay start = MouseRay(startMouse[0], startMouse[1]);

		if (limit == GRAB_PLANE)
		{
			// A plane seen from its edge: the vob would fly away from a small movement of the mouse,
			// so it is moved parallel to the screen and put back on the plane
			const zVEC3 normal = Axis(axis);
			const zVEC3 look = (startTrafo.GetTranslation() - start.origin).Normalize();

			if (fabsf(look.Dot(normal)) < 0.1f)
			{
				const zVEC3 screenNormal = ogame->GetCamera()->GetVob()->GetAtVectorWorld();
				zVEC3 from, to;

				if (!RayMeetsPlane(start, startTrafo.GetTranslation(), screenNormal, from)
					|| !RayMeetsPlane(now, startTrafo.GetTranslation(), screenNormal, to)) return false;

				offset = to - from;
				offset = offset - normal * offset.Dot(normal);
				return true;
			}
		}

		zVEC3 from, to;

		if (!PointUnderMouse(now, to)) return false;

		// the mouse was over the sky when the mode was started
		if (!PointUnderMouse(start, from)) from = startTrafo.GetTranslation();

		offset = to - from;
		return true;
	}
}
