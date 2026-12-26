// How far the compiling of the light is. It has two parts: the lightmaps (surface by surface) and the light of the
// vertices (vertex by vertex). With the quality "vertices only" there is just the second one

namespace GOTHIC_ENGINE {

	static const float SHARE_OF_LIGHTMAPS = 85.0f;

	static struct
	{
		int done;
		int all;
		float begin; // percent at which this part begins

		void Start(float begin, int all)
		{
			this->begin = begin;
			this->all = all;
			done = 0;
		}

		void Show(float end) const
		{
			if (all > 0) Progress::Percent((int)(begin + (end - begin) * min(done, all) / all));
		}
	}
	s_light;

	static bool s_lightingVertices = false;

	// The engine marks the polygons which have a surface already and those which get no lightmap at all.
	// The first polygon of a surface stays without the mark
	static bool HasMark(const zCPolygon* polygon)
	{
#if ENGINE == Engine_G2A
		return polygon->flags.mustRelight; // the same bit under another name
#else
		return polygon->flags.lodFlag;
#endif
	}

	static int CountPolygonsToLight(zCMesh* mesh, int inFirstSurface)
	{
		int left = 0;

		for (int i = 0; i < mesh->numPoly; i++)
			if (!HasMark(mesh->polyList[i])) left++;

		return left + inFirstSurface - 1;
	}

	HOOK Ivk_zCWorld_LightPatchMap AS(&zCWorld::LightPatchMap, &zCWorld::LightPatchMap_Progress);
	void zCWorld::LightPatchMap_Progress(zCPatchMap* patchMap)
	{
		THISCALL(Ivk_zCWorld_LightPatchMap)(patchMap);

		const int polygons = patchMap->surface.GetNumInList();

		if (s_light.all == 0 && bspTree.mesh) s_light.all = CountPolygonsToLight(bspTree.mesh, polygons);

		s_light.done += polygons;
		s_light.Show(SHARE_OF_LIGHTMAPS);
	}

	HOOK Ivk_zCWorld_GenerateLightmaps AS(&zCWorld::GenerateLightmaps, &zCWorld::GenerateLightmaps_Progress);
	void zCWorld::GenerateLightmaps_Progress(const zTStaticWorldLightMode& mode, zTBBox3D* box)
	{
		s_light.Start(0.0f, 0); // the number of the polygons is known with the first surface
		THISCALL(Ivk_zCWorld_GenerateLightmaps)(mode, box);
		s_light.begin = SHARE_OF_LIGHTMAPS;
	}

	HOOK Ivk_zCWorld_GenerateStaticVertexLighting AS(&zCWorld::GenerateStaticVertexLighting, &zCWorld::GenerateStaticVertexLighting_Progress);
	void zCWorld::GenerateStaticVertexLighting_Progress()
	{
		s_light.Start(s_light.begin, bspTree.mesh ? bspTree.mesh->numVert : 0);
		s_lightingVertices = true;
		THISCALL(Ivk_zCWorld_GenerateStaticVertexLighting)();
		s_lightingVertices = false;
		s_light.begin = 0.0f;
	}

	// A large surface has 256 x 256 points, and the engine looks for the polygon of each: this can take many seconds
	HOOK Ivk_zCPatchMap_CheckRaySurfaceIntersection AS(&zCPatchMap::CheckRaySurfaceIntersection, &zCPatchMap::CheckRaySurfaceIntersection_Progress);
	int zCPatchMap::CheckRaySurfaceIntersection_Progress(zVEC3& start, zVEC3& ray, zVEC3& hit, zCPolygon*& polygon)
	{
		Progress::Step();
		return THISCALL(Ivk_zCPatchMap_CheckRaySurfaceIntersection)(start, ray, hit, polygon);
	}

	// The sun sends one ray to every vertex
	int __fastcall World_TraceRayFirstHit_Progress(zCWorld* world, const zVEC3& start, const zVEC3& ray, zCVob* ignored, int flags);
	CInvoke <int(__fastcall*) (zCWorld*, const zVEC3&, const zVEC3&, zCVob*, int)> Ivk_World_TraceRayFirstHit(MultiZenDef(0x005F4590, 0x006154C0, 0, 0x00621E70), World_TraceRayFirstHit_Progress, IVK_AUTO);

	int __fastcall World_TraceRayFirstHit_Progress(zCWorld* world, const zVEC3& start, const zVEC3& ray, zCVob* ignored, int flags)
	{
		if (s_lightingVertices)
		{
			s_light.done++;
			if ((s_light.done & 63) == 0) s_light.Show(100.0f);
		}

		return Ivk_World_TraceRayFirstHit(world, start, ray, ignored, flags);
	}
}
