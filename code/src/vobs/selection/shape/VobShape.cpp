// See VobShape.h

namespace GOTHIC_ENGINE {

	bool VobShape::IsPoint(zCVob* vob)
	{
		zCVisual* const visual = vob->GetVisual();

		// the boxes of zones, lights and sounds are their range, the box of an effect is around all its particles
		return !visual || visual->CastTo<zCParticleFX>() || vob->CastTo<zCVobLight>() || vob->CastTo<zCVobSound>()
			|| vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>();
	}

	// The field of the engine has a sign, so a comparison of it with FULL is never true
	static int GetCameraAlign(zCVob* vob)
	{
		return vob->visualCamAlign & 3;
	}

	// Turned around the upright axis to the camera when it is drawn, the vob itself stays as it is
	static zMAT4 GetTurnedPlace(zCVob* vob)
	{
		zMAT4 place = vob->trafoObjToWorld;
		zVEC3 at = vob->GetPositionWorld() - ogame->GetCameraVob()->GetPositionWorld();
		at[VY] = 0.0f;

		if (at.Length() < 0.001f) return place;

		at.Normalize();
		place.SetRightVector(zVEC3(at[VZ], 0.0f, -at[VX]));
		place.SetUpVector(zVEC3(0.0f, 1.0f, 0.0f));
		place.SetAtVector(at);

		return place;
	}

	// The same as the camera
	static zMAT4 GetFacingPlace(zCVob* vob)
	{
		zMAT4 place = vob->trafoObjToWorld;
		const zMAT4& camera = ogame->GetCameraVob()->trafoObjToWorld;

		place.SetRightVector(camera.GetRightVector());
		place.SetUpVector(camera.GetUpVector());
		place.SetAtVector(camera.GetAtVector());

		return place;
	}

	void VobShape::AddTriangle(const Corner& a, const Corner& b, const Corner& c, zCTexture* texture)
	{
		corners.push_back(a);
		corners.push_back(b);
		corners.push_back(c);
		textures.push_back(texture);
	}

	void VobShape::AddTriangles(zCProgMeshProto* mesh, int first)
	{
		for (int i = 0; i < mesh->numSubMeshes; i++)
		{
			zCProgMeshProto::zCSubMesh& part = mesh->subMeshList[i];
			const zTPMTriangle* const triangles = part.triList.GetArray();
			const zTPMWedge* const wedges = part.wedgeList.GetArray();

			for (int k = 0; k < part.triList.GetNum(); k++)
			{
				Corner corner[3];

				for (int n = 0; n < 3; n++)
				{
					const zTPMWedge& wedge = wedges[triangles[k].wedge[n]];
					corner[n].point = first + wedge.position;
					corner[n].texture = wedge.texUV;
				}

				AddTriangle(corner[0], corner[1], corner[2], part.material ? part.material->texture : NULL);
			}
		}
	}

	void VobShape::AddModelMesh(zCProgMeshProto* mesh, const zMAT4& place)
	{
		const int first = (int)points.size();
		const zVEC3* const list = mesh->posList.GetArray();

		for (int i = 0; i < mesh->posList.GetNum(); i++) points.push_back(place * list[i]);

		AddTriangles(mesh, first);
	}

	void VobShape::AddMesh(zCMesh* mesh, const zMAT4& place)
	{
		for (int i = 0; i < mesh->numPoly; i++)
		{
			zCPolygon* const polygon = mesh->polyList[i];
			const int first = (int)points.size();

			for (int k = 0; k < polygon->polyNumVert; k++)
			{
				points.push_back(place * polygon->vertex[k]->position);

				if (k > 1) AddTriangle({ first }, { first + k - 1 }, { first + k }, NULL);
			}
		}
	}

	void VobShape::AddSprite(zCDecal* decal, const zMAT4& place)
	{
		const int first = (int)points.size();
		Corner corner[4];
		sprite = true;

		for (int i = 0; i < 4; i++)
		{
			const float x = i == 0 || i == 3 ? -decal->xdim : decal->xdim;
			const float y = i < 2 ? decal->ydim : -decal->ydim;

			points.push_back(place * zVEC3(decal->xoffset + x, decal->yoffset + y, 0.0f));
			corner[i].point = first + i;
			corner[i].texture = zVEC2(i == 0 || i == 3 ? 0.0f : 1.0f, i < 2 ? 0.0f : 1.0f);
		}

		zCTexture* const texture = decal->decalMaterial ? decal->decalMaterial->texture : NULL;

		AddTriangle(corner[0], corner[2], corner[1], texture);
		AddTriangle(corner[0], corner[3], corner[2], texture);

		if (!decal->decal2Sided) return;

		AddTriangle(corner[0], corner[1], corner[2], texture);
		AddTriangle(corner[0], corner[2], corner[3], texture);
	}

	// Each point of the skin hangs on several bones: the stream has their number, then a weight, a place and a bone for each
	void VobShape::AddSoftSkin(zCMeshSoftSkin* skin, float fatness, const std::vector<zMAT4>& nodes)
	{
		const int first = (int)points.size();
		const zVEC3* const normals = skin->posNormalList.GetArray();
		const unsigned char* stream = skin->vertWeightStream;

		if (!stream) return;

		for (int i = 0; i < skin->posList.GetNum(); i++)
		{
			const int count = *(const int*)stream;
			stream += sizeof(int);
			zVEC3 sum(0.0f, 0.0f, 0.0f);

			for (int k = 0; k < count; k++, stream += sizeof(zCMeshSoftSkin::zTWeightEntry))
			{
				const zCMeshSoftSkin::zTWeightEntry& entry = *(const zCMeshSoftSkin::zTWeightEntry*)stream;
				zVEC3 point = entry.vertPosOS;

				if (fatness != 0.0f && i < skin->posNormalList.GetNum()) point += normals[i] * fatness;
				if (entry.nodeIndex < nodes.size()) sum += (nodes[entry.nodeIndex] * point) * entry.weight;
			}

			points.push_back(sum);
		}

		AddTriangles(skin, first);
	}

	void VobShape::AddAnimated(zCModel* model, const zMAT4& place)
	{
		zMAT4 root = place;
		std::vector<zMAT4> nodes;

		if (model->modelScaleOn)
		{
			for (int row = 0; row < 3; row++)
			{
				for (int axis = 0; axis < 3; axis++) root.v[row][axis] *= model->modelScale[axis];
			}
		}

		for (int i = 0; i < model->nodeList.GetNum(); i++)
		{
			zCModelNodeInst* const node = model->nodeList[i];
			zMAT4 toModel = node->trafo;

			for (zCModelNodeInst* parent = node->parentNode; parent; parent = parent->parentNode) toModel = parent->trafo * toModel;

			nodes.push_back(root * toModel);
			if (node->nodeVisual) AddVisual(node->nodeVisual, nodes.back());
		}

		for (int i = 0; i < model->meshSoftSkinList.GetNum(); i++) AddSoftSkin(model->meshSoftSkinList[i], model->fatness, nodes);
	}

	void VobShape::AddVisual(zCVisual* visual, const zMAT4& place)
	{
		if (zCModel* const model = visual->CastTo<zCModel>()) AddAnimated(model, place);
		else if (zCMorphMesh* const morph = visual->CastTo<zCMorphMesh>())
		{
			if (morph->morphMesh) AddModelMesh(morph->morphMesh, place);
		}
		else if (zCProgMeshProto* const mesh = visual->CastTo<zCProgMeshProto>()) AddModelMesh(mesh, place);
		else if (zCMesh* const simple = visual->CastTo<zCMesh>()) AddMesh(simple, place);
		else if (zCDecal* const decal = visual->CastTo<zCDecal>()) AddSprite(decal, place);
	}

	bool VobShape::Read(zCVob* vob)
	{
		points.clear();
		corners.clear();
		textures.clear();
		sprite = false;

		if (IsPoint(vob)) return false;

		const int align = GetCameraAlign(vob);
		AddVisual(vob->GetVisual(), align == zVISUAL_CAMALIGN_YAW ? GetTurnedPlace(vob) : vob->trafoObjToWorld);

		// the renderer of the engine leaves such ones as they stand, another one may turn them: both places count
		if (align == zVISUAL_CAMALIGN_FULL) AddVisual(vob->GetVisual(), GetFacingPlace(vob));

		return !corners.empty();
	}

	bool VobShape::IsTurnedTo(const zVEC3& camera, int triangle) const
	{
		const zVEC3& a = GetPoint(triangle, 0);
		return (GetPoint(triangle, 1) - a).Cross(GetPoint(triangle, 2) - a).Dot(a - camera) > 0.0f;
	}

	bool VobShape::HasHoles(int triangle) const
	{
		return textures[triangle] && textureHoles.HasAny(textures[triangle]);
	}

	bool VobShape::IsHoleAt(int triangle, float u, float v) const
	{
		const float NEAR_SPRITE = 1.0f / 64.0f; // the threads of a web are too thin to hit them exactly

		if (!textures[triangle]) return false;

		const Corner* const corner = &corners[triangle * 3];
		const zVEC2 place = corner[0].texture + (corner[1].texture - corner[0].texture) * u + (corner[2].texture - corner[0].texture) * v;

		return textureHoles.IsHole(textures[triangle], place, sprite ? NEAR_SPRITE : 0.0f);
	}

	bool VobShape::IsHole(int triangle, const zVEC3& point) const
	{
		const zVEC3& a = GetPoint(triangle, 0);
		const zVEC3 ab = GetPoint(triangle, 1) - a, ac = GetPoint(triangle, 2) - a, way = point - a;
		const float bb = ab.Dot(ab), bc = ab.Dot(ac), cc = ac.Dot(ac), wb = way.Dot(ab), wc = way.Dot(ac);
		const float size = bb * cc - bc * bc;

		return size > 0.0f && IsHoleAt(triangle, (wb * cc - wc * bc) / size, (wc * bb - wb * bc) / size);
	}

	bool VobShape::Meets(const zVEC3& origin, const zVEC3& ray, float& part) const
	{
		bool met = false;

		for (int i = 0; i < GetNumTriangles(); i++)
		{
			const zVEC3& a = GetPoint(i, 0);
			const zVEC3 ab = GetPoint(i, 1) - a;
			const zVEC3 ac = GetPoint(i, 2) - a;
			const zVEC3 p = ray.Cross(ac);
			const float size = ab.Dot(p);

			if (size >= 0.0f) continue; // seen from behind or from its edge

			const zVEC3 way = origin - a;
			const float u = way.Dot(p) / size;
			if (u < 0.0f || u > 1.0f) continue;

			const zVEC3 q = way.Cross(ab);
			const float v = ray.Dot(q) / size;
			const float now = ac.Dot(q) / size;

			if (v < 0.0f || u + v > 1.0f || now <= 0.0f || now > 1.0f || met && now >= part) continue;
			if (IsHoleAt(i, u, v)) continue;

			part = now;
			met = true;
		}

		return met;
	}
}
