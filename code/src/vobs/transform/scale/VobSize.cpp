// See VobSize.h

namespace GOTHIC_ENGINE {

	VobSize::Kind VobSize::GetKind(zCVob* vob)
	{
		const int ELLIPSOID = 1; // its box is the size, not the radius

		if (vob->CastTo<zCVobLight>()) return SIZE_LIGHT;
		if (zCVobSound* sound = vob->CastTo<zCVobSound>()) return sound->soundVolType == ELLIPSOID ? SIZE_BOX : SIZE_SOUND;
		if (vob->GetVisual()) return vob->GetVisual()->CastTo<zCDecal>() ? SIZE_DECAL : SIZE_NONE;

		// people, items, points of the ways: their boxes are not made by hand
		if (vob->CastTo<oCVob>() || vob->CastTo<zCVobSpot>() || vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobStartpoint>()) return SIZE_NONE;

		return SIZE_BOX;
	}

	static const float NEW_BOX = 100.0f; // a metre

	bool VobSize::Read(zCVob* vob)
	{
		kind = GetKind(vob);
		empty = false;

		if (kind == SIZE_LIGHT) radius = vob->CastTo<zCVobLight>()->lightData.range;
		if (kind == SIZE_SOUND) radius = vob->CastTo<zCVobSound>()->soundRadius;

		if (kind == SIZE_DECAL)
		{
			zCDecal* decal = vob->GetVisual()->CastTo<zCDecal>();
			sides = zVEC3(decal->xdim, decal->ydim, 0.0f);
		}

		if (kind == SIZE_BOX)
		{
			zTBBox3D box = vob->GetBBox3DWorld();
			sides = box.maxs - box.mins;
			center = box.GetCenter();

			// a new zone or trigger is only a point, a multiple of that would be a point again
			empty = sides[0] <= 0.0f && sides[1] <= 0.0f && sides[2] <= 0.0f;
			if (empty) sides = zVEC3(NEW_BOX, NEW_BOX, NEW_BOX);
		}

		return kind != SIZE_NONE;
	}

	zVEC3 VobSize::Get(const zVEC3& factor) const
	{
		if (kind == SIZE_LIGHT || kind == SIZE_SOUND) return zVEC3(radius * factor[0], 0.0f, 0.0f);

		return zVEC3(sides[0] * factor[0], sides[1] * factor[1], sides[2] * factor[2]);
	}

	void VobSize::Restore(zCVob* vob) const
	{
		const float all = empty ? 0.0f : 1.0f;

		Apply(vob, zVEC3(all, all, all));
	}

	void VobSize::Apply(zCVob* vob, const zVEC3& factor) const
	{
		const zVEC3 now = Get(factor);

		if (kind == SIZE_LIGHT) vob->CastTo<zCVobLight>()->SetRange(now[0], TRUE);
		if (kind == SIZE_SOUND) vob->CastTo<zCVobSound>()->SetSoundRadius(now[0]);
		if (kind == SIZE_DECAL) vob->GetVisual()->CastTo<zCDecal>()->SetDecalDim(now[0], now[1]);

		if (kind == SIZE_BOX)
		{
			zTBBox3D box;
			box.mins = center - now * 0.5f;
			box.maxs = center + now * 0.5f;
			vob->SetBBox3DWorld(box);
		}

		// the world finds the vob by its box
		vob->SetTrafoObjToWorld(zMAT4(vob->trafoObjToWorld));
		worldChanges.Set(true);
	}
}
