// See BoxCovers.h

namespace GOTHIC_ENGINE {

	bool BoxCovers::IsKnown(zCVob* vob)
	{
		zCVisual* const visual = vob->GetVisual();

		if (ShapePick::IsLoose(vob)) return visual->CastTo<zCDecal>() != NULL; // sprites hide nothing

		zCProgMeshProto* const mesh = visual->CastTo<zCProgMeshProto>();

		for (int i = 0; mesh && i < mesh->numSubMeshes; i++)
		{
			if (mesh->subMeshList[i].material && mesh->subMeshList[i].material->noCollDet) return false;
		}

		return true;
	}

	BoxCovers::BoxCovers(const BoxView& view, zCArray<zCVob*>& vobs)
	{
		const zMAT4 toCamera = ogame->GetCamera()->camMatrix;

		for (int i = 0; i < vobs.GetNumInList(); i++)
		{
			zCVob* const vob = vobs[i];

			if (VobShape::IsPoint(vob) || !vob->GetShowVisual() || vobHiding.IsHidden(vob) || IsSpacerVob(vob) || IsKnown(vob)) continue;

			const zTBBox3D box = vob->GetBBox3DWorld();
			zVEC3 corners[8];

			for (int k = 0; k < 8; k++)
			{
				corners[k] = toCamera * zVEC3(k & 1 ? box.maxs[VX] : box.mins[VX], k & 2 ? box.maxs[VY] : box.mins[VY], k & 4 ? box.maxs[VZ] : box.mins[VZ]);
			}

			if (view.IsBeside(corners, 8)) continue;

			covers.push_back(Cover());
			covers.back().vob = vob;
			if (!covers.back().shape.Read(vob)) covers.pop_back();
		}
	}

	bool BoxCovers::Meets(zCVob* except, const zVEC3& from, const zVEC3& ray) const
	{
		for (const Cover& cover : covers)
		{
			float first, last, part;

			if (cover.vob == except || !cover.vob->bbox3D.IsIntersecting(from, ray, first, last)) continue;

			// a copy at the same place hides the original no more than the original hides the copy
			if ((cover.vob->GetPositionWorld() - except->GetPositionWorld()).Length() < 1.0f) continue;
			if (cover.shape.Meets(from, ray, part)) return true;
		}

		return false;
	}
}
