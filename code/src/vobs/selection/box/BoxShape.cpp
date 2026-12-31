// See BoxShape.h

namespace GOTHIC_ENGINE {

	BoxShape::BoxShape(const BoxView& view, const BoxCovers& covers) : view(view), covers(covers), vob(NULL)
	{
		toCamera = ogame->GetCamera()->camMatrix;
		toWorld = ogame->GetCamera()->camMatrixInv;
	}

	// The box around the model and where it stands. The one along the axes of the world is much bigger for a turned model
	zMAT4 BoxShape::GetBox(zTBBox3D& box) const
	{
		zCVisual* const visual = vob->GetVisual();

		if (!visual->CastTo<zCModel>() && !visual->CastTo<zCDecal>())
		{
			box = visual->GetBBox3D();
			return vob->trafoObjToWorld;
		}

		zMAT4 none;
		none.MakeIdentity();
		box = vob->GetBBox3DWorld();
		return none;
	}

	// A quick look at the box around the model: most vobs of a world are far from the selection box
	bool BoxShape::IsFarBeside(bool& cameraInside)
	{
		zTBBox3D box;
		const zMAT4 place = toCamera * GetBox(box);
		zVEC3 corners[8];

		for (int i = 0; i < 8; i++)
		{
			corners[i] = place * zVEC3(i & 1 ? box.maxs[VX] : box.mins[VX], i & 2 ? box.maxs[VY] : box.mins[VY], i & 4 ? box.maxs[VZ] : box.mins[VZ]);
		}

		middle = (corners[0] + corners[7]) * 0.5f;
		cameraInside = true;

		for (int axis = 0; axis < 3; axis++)
		{
			const zVEC3 side = corners[1 << axis] - corners[0];
			const float camera = -corners[0].Dot(side);

			cameraInside = cameraInside && camera >= 0.0f && camera <= side.Dot(side);
		}

		// the box of a sprite is not turned to the camera with it
		return !vob->GetVisual()->CastTo<zCDecal>() && view.IsBeside(corners, 8);
	}

	void BoxShape::See(const zVEC3& point)
	{
		const winzigizmo_vec2 place = view.GetPlace(point);
		const int x = min(max((int)(place.x * PARTS), 0), PARTS - 1);
		const int y = min(max((int)(place.y * PARTS), 0), PARTS - 1);
		Seen& part = seen[y * PARTS + x];

		if (part.used && part.point[VZ] <= point[VZ]) return;

		part.used = true;
		part.point = point;
	}

	bool BoxShape::CatchesPoint()
	{
		if (!view.Has(middle)) return false;

		See(middle);
		return true;
	}

	bool BoxShape::CatchesWhole() const
	{
		for (const zVEC3& point : shape.GetPoints())
		{
			if (!view.Has(toCamera * point)) return false;
		}

		return true;
	}

	// A part of a triangle whose texture has holes: is anything drawn in it? Corners are the ones of the part
	bool BoxShape::SeeSolid(int triangle, const zVEC3* corners, int count)
	{
		const int STEPS = 8;
		bool found = false;

		for (int i = 2; i < count; i++)
		{
			for (int a = 0; a < STEPS; a++)
			{
				for (int b = 0; a + b < STEPS; b++)
				{
					const zVEC3 point = corners[0] + (corners[i - 1] - corners[0]) * ((a + 0.3f) / STEPS) + (corners[i] - corners[0]) * ((b + 0.3f) / STEPS);
					if (shape.IsHole(triangle, toWorld * point)) continue;

					See(point);
					found = true;
				}
			}
		}

		return found;
	}

	bool BoxShape::CatchesTouched()
	{
		const float INNER = 0.9f; // the corners themselves often touch a wall or the floor
		const zVEC3 camera = ogame->GetCameraVob()->GetPositionWorld();
		bool caught = false;

		for (int i = 0; i < shape.GetNumTriangles(); i++)
		{
			if (!shape.IsTurnedTo(camera, i)) continue;

			const zVEC3 triangle[3] = { toCamera * shape.GetPoint(i, 0), toCamera * shape.GetPoint(i, 1), toCamera * shape.GetPoint(i, 2) };
			zVEC3 inside[BoxView::MOST_CORNERS];
			const int count = view.Cut(triangle, inside);

			if (!count) continue;

			if (shape.HasHoles(i))
			{
				caught = SeeSolid(i, inside, count) || caught;
				continue;
			}

			zVEC3 center(0.0f, 0.0f, 0.0f);
			for (int k = 0; k < count; k++) center += inside[k];
			center /= (float)count;

			See(center);
			for (int k = 0; k < count; k++) See(center + (inside[k] - center) * INNER);

			caught = true;
		}

		return caught;
	}

	bool BoxShape::Catches(zCVob* newVob, BoxRule rule)
	{
		vob = newVob;
		seen.assign(PARTS * PARTS, Seen());

		if (VobShape::IsPoint(vob))
		{
			middle = toCamera * vob->GetPositionWorld();
			return CatchesPoint();
		}

		bool cameraInside;
		if (IsFarBeside(cameraInside)) return false;

		if (!shape.Read(vob)) // the model is not loaded
		{
			middle = toCamera * vob->GetPositionWorld();
			return CatchesPoint();
		}

		// one stands in it: a house would be caught by every box which is drawn in its rooms
		const bool byMiddle = rule == BOX_TAKES_MIDDLE || rule == BOX_TAKES_TOUCHED && cameraInside;

		if (byMiddle && !view.Has(middle)) return false;
		if (rule == BOX_TAKES_WHOLE && !CatchesWhole()) return false;

		const bool touched = CatchesTouched();
		if (byMiddle && !touched) See(middle); // a ring: nothing of it is in its middle

		return byMiddle || touched;
	}

	// Is there a wall or another vob on the way? Leaves and glass hide nothing
	static bool IsCovered(zCVob* vob, const zVEC3& from, const zVEC3& ray)
	{
		zCWorld* const world = ogame->GetWorld();
		zCArray<zCVob*> ignored;
		ignored.InsertEnd(vob);
		vobHiding.AddTo(ignored);

		// what is not drawn itself does not count, then the way behind it is looked at
		for (int tries = 0; tries < 16; tries++)
		{
			if (!world->TraceRayNearestHit(from, ray, &ignored, zTRACERAY_STAT_POLY | zTRACERAY_POLY_IGNORE_TRANSP)) return false;

			zCVob* const found = world->traceRayReport.foundVob;

			// a copy at the same place hides the original no more than the original hides the copy
			const bool samePlace = found && (found->GetPositionWorld() - vob->GetPositionWorld()).Length() < 1.0f;

			if (!found) return true;
			if (found->GetShowVisual() && !IsSpacerVob(found) && !samePlace && !ShapePick::IsLoose(found)) return true;

			ignored.InsertEnd(found);
		}

		return false;
	}

	bool BoxShape::IsHiddenByOthers() const
	{
		const zVEC3 camera = ogame->GetCameraVob()->GetPositionWorld();

		for (const Seen& part : seen)
		{
			if (!part.used) continue;

			const zVEC3 ray = (toWorld * part.point - camera) * 0.99f;
			if (!IsCovered(vob, camera, ray) && !covers.Meets(vob, camera, ray)) return false;
		}

		return true;
	}

	float BoxShape::GetDistance() const
	{
		if (middle[VZ] <= 0.0f) return FLT_MAX;

		const winzigizmo_vec2 place = view.GetPlace(middle);
		return (place.x - 0.5f) * (place.x - 0.5f) + (place.y - 0.5f) * (place.y - 0.5f);
	}
}
