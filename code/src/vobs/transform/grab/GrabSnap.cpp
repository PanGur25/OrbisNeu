// Sticking to the surface: the vob stands on it with its bottom, whatever way the surface is turned

namespace GOTHIC_ENGINE {

	// From the lowest point of the vob to its position. Boxes of lights and sounds are their range, not a body
	static float BottomOffset(zCVob* vob)
	{
		if (vob->CastTo<zCVobLight>() || vob->CastTo<zCVobSound>()) return 0.0f;

		return vob->GetPositionWorld()[VY] - vob->GetBBox3DWorld().mins[VY];
	}

	static bool IsPartOf(zCVob* child, zCVob* parent)
	{
		for (; child; child = child->GetParentVob())
		{
			if (child == parent) return true;
		}

		return false;
	}

	bool GrabMode::TraceSurface(const GrabRay& ray, zVEC3& point, zVEC3& normal) const
	{
		const float REACH = 60000.0f;
		const int flags = zTRACERAY_STAT_POLY | zTRACERAY_VOB_IGNORE_NO_CD_DYN | zTRACERAY_POLY_TEST_WATER | zTRACERAY_POLY_NORMAL;

		zCWorld* world = ogame->GetWorld();
		zCArray<zCVob*> ignored;

		while (world->TraceRayNearestHit(ray.origin, ray.dir * REACH, &ignored, flags))
		{
			const zTTraceRayReport& report = world->traceRayReport;

			if (report.foundVob && (IsPartOf(report.foundVob, vob) || IsSpacerVob(report.foundVob)))
			{
				ignored.InsertEnd(report.foundVob);
				continue;
			}

			if (!report.foundPoly && !report.foundVob) return false;

			point = report.foundIntersection;
			normal = report.foundPolyNormal;

			if (normal.Length() < 0.5f) normal = zVEC3(0.0f, 1.0f, 0.0f);

			normal.Normalize();

			// the side which the ray has come from
			if (normal.Dot(ray.dir) > 0.0f) normal = normal * -1.0f;

			return true;
		}

		return false;
	}

	// Waypoints and freepoints show a direction, lights and sounds have no bottom: they keep their rotation
	bool GrabMode::CanTurn() const
	{
		return vob->GetVisual() && !vob->CastTo<zCVobWaypoint>() && !vob->CastTo<zCVobSpot>()
			&& !vob->CastTo<zCVobLight>() && !vob->CastTo<zCVobSound>();
	}

	zMAT4 GrabMode::PlaceOnSurface(const zVEC3& point, const zVEC3& normal) const
	{
		zMAT4 trafo = startTrafo;

		if (!CanTurn())
		{
			trafo.SetTranslation(point + zVEC3(0.0f, startBottom, 0.0f));
			return trafo;
		}

		// the old direction of the vob, laid on the surface
		zVEC3 at = startTrafo.GetAtVector();
		at = at - normal * at.Dot(normal);

		if (at.Length() < 0.01f)
		{
			at = startTrafo.GetUpVector();
			at = at - normal * at.Dot(normal);
		}

		at.Normalize();

		trafo.SetUpVector(normal);
		trafo.SetAtVector(at);
		trafo.SetRightVector(normal.Cross(at).Normalize());

		// the bottom of the model itself, as if the vob has just been created
		trafo.SetTranslation(point - normal * vob->GetVisual()->GetBBox3D().mins[VY]);

		return trafo;
	}

	bool GrabMode::Snap(const GrabRay& now, zMAT4& trafo) const
	{
		zVEC3 point, normal;

		if (!TraceSurface(now, point, normal)) return false;

		trafo = PlaceOnSurface(point, normal);
		return true;
	}
}
