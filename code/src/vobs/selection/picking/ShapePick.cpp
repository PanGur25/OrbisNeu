// See ShapePick.h

namespace GOTHIC_ENGINE {

	ShapePick::ShapePick(const zVEC3& origin, const zVEC3& ray) : origin(origin), ray(ray), nearest(NULL), nearestPart(0.0f)
	{
		remembered.Clear();
	}

	bool ShapePick::IsMine(zCVob* vob)
	{
		return !VobShape::IsPoint(vob);
	}

	bool ShapePick::IsLoose(zCVob* vob)
	{
		zCVisual* const visual = vob->GetVisual();

		if (!visual) return false;
		if (visual->CastTo<zCDecal>()) return true;

		zCModel* const model = visual->CastTo<zCModel>();
		return model && model->meshSoftSkinList.GetNum() > 0;
	}

	bool ShapePick::Meets(zCVob* vob, float& part) const
	{
		VobShape shape;
		return shape.Read(vob) && shape.Meets(origin, ray, part);
	}

	void ShapePick::Find()
	{
		const float farthest = ogame->GetWorld()->GetBspTree()->vobFarClipZ; // no vobs are drawn behind it
		zCArray<zCVob*> all;
		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, all, NULL);

		for (int i = 0; i < all.GetNumInList(); i++)
		{
			zCVob* const vob = all[i];
			float part, first, last;

			if (!IsMine(vob) || vob->CastTo<zCVobLevelCompo>() || !vob->GetShowVisual() || (vob->GetPositionWorld() - origin).Length() > farthest) continue;
			if (IsSpacerVob(vob) || IsTemporaryVob(vob) || vob == ogame->GetCameraVob() || !picking.MatchesFilter(vob)) continue;

			// the box of a sprite is not turned to the camera with it
			if (!vob->GetVisual()->CastTo<zCDecal>() && !vob->bbox3D.IsIntersecting(origin, ray, first, last)) continue;
			if (!Meets(vob, part) || nearest && part >= nearestPart) continue;

			nearest = vob;
			nearestPart = part;
		}
	}

	void ShapePick::Remember(const zTTraceRayReport& hit)
	{
		if (remembered.foundVob) return; // the nearest one comes first

		remembered = hit;
		remembered.foundHit = TRUE;
	}

	float ShapePick::GetDistance(const zTTraceRayReport& hit) const
	{
		return (hit.foundIntersection - origin).Length();
	}

	bool ShapePick::IsBackground(const zTTraceRayReport& hit) const
	{
		const float FARTHER = 2.0f, LARGER = 3.0f;
		const zTBBox3D& box = hit.foundVob->bbox3D;
		const zTBBox3D& front = remembered.foundVob->bbox3D;

		return GetDistance(hit) > GetDistance(remembered) * FARTHER
			|| !VobShape::IsPoint(hit.foundVob) && (box.maxs - box.mins).Length() > (front.maxs - front.mins).Length() * LARGER;
	}

	bool ShapePick::IsAround(zCVob* vob) const
	{
		struct Ring { float pixels; int enough; }; // so many of the sides

		const int SIDES = 8;
		const Ring RINGS[] = { { 6.0f, 1 }, { 16.0f, 3 } };

		const zMAT4& camera = ogame->GetCameraVob()->trafoObjToWorld;
		const float step = ray.Length() * 2.0f * tanf(ogame->GetCamera()->fovH * 0.5f) / zrenderer->vid_xdim;
		VobShape shape;

		if (!shape.Read(vob)) return false;

		for (const Ring& ring : RINGS)
		{
			int sides = 0;

			for (int i = 0; i < SIDES; i++)
			{
				const float angle = 2.0f * PI * i / SIDES;
				const zVEC3 aside = camera.GetRightVector() * (cosf(angle) * step * ring.pixels) + camera.GetUpVector() * (sinf(angle) * step * ring.pixels);
				float part;

				if (shape.Meets(origin, ray + aside, part)) sides++;
			}

			if (sides >= ring.enough) return true;
		}

		return false;
	}

	void ShapePick::PutInFront(zTTraceRayReport& found) const
	{
		if (nearest && (!found.foundHit || GetDistance(found) >= nearestPart * ray.Length()))
		{
			found.foundHit = TRUE;
			found.foundVob = nearest;
			found.foundPoly = NULL;
			found.foundIntersection = origin + ray * nearestPart;
		}

		if (!remembered.foundVob || remembered.foundVob == found.foundVob) return;
		if (found.foundHit && GetDistance(found) <= GetDistance(remembered)) return;
		if (!found.foundVob || IsBackground(found) || IsAround(remembered.foundVob)) found = remembered;
	}
}
