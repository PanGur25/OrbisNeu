// Small polygons in the light maps
//
// The engine lights a surface at points of a grid with a step of 50 cm or more. A polygon smaller than that may lie
// between the points: nobody lights it, and it stays black among lit neighbours. Such a polygon gets a point of its
// own in the middle, if its cell of the light map is free.

#include <vector>

namespace GOTHIC_ENGINE {

	// The engine deletes these objects, so they must come from its own memory
	static void* EngineNew(unsigned int size)
	{
		typedef void* (__cdecl* Function)(unsigned int);
		const DWORD address = ZenDef<DWORD>(0x0054EBA0, 0x005670A0, 0, 0x00565F50);
		return ((Function)address)(size);
	}

	static void AddLightPoint(zCPatchMap* map, zCPatch* point)
	{
		typedef void(__thiscall* Function)(zCArray<zCPatch*>*, zCPatch* const&);
		const DWORD address = ZenDef<DWORD>(0x006010C0, 0x00622DE0, 0, 0x006302D0);
		((Function)address)(&map->patchList, point);
	}

	static zVEC3 MiddleOf(zCPolygon* poly)
	{
		zVEC3 sum(0.0f, 0.0f, 0.0f);
		for (int i = 0; i < poly->polyNumVert; i++) sum += poly->vertex[i]->position;
		return sum * (1.0f / poly->polyNumVert);
	}

	// The cell of the light map which shows this place
	static bool FindCell(const zCPatchMap* map, const zVEC3& place, int& x, int& y)
	{
		const zVEC3 offset = place - map->lightmapOrigin;
		x = (int)floorf(offset.Dot(map->lightmapRight) / map->lightmapRight.Length_Sqr() * map->xdim);
		y = (int)floorf(offset.Dot(map->lightmapUp) / map->lightmapUp.Length_Sqr() * map->ydim);
		return x >= 0 && y >= 0 && x < map->xdim && y < map->ydim;
	}

	static zCPatch* CreateLightPoint(zCPolygon* poly, const zVEC3& place, int x, int y)
	{
		zCPatch* point = (zCPatch*)EngineNew(sizeof(zCPatch));
		memset(point, 0, sizeof(zCPatch)); // an empty list and black light
		point->center = point->centerLight = place;
		point->normal = poly->GetNormal();
		point->reflectivity = zVEC3(1.0f, 1.0f, 1.0f);
		point->xpos = (short)x;
		point->ypos = (short)y;
		return point;
	}

	// The surface which is being lit now: the points of the engine are the first ones of its list
	static zCPatchMap* litMap = NULL;
	static int enginePoints = 0;

	zCPatchMap* __fastcall GeneratePatchMap_Union(zCWorld*, void*, zCArray<zCPolygon*>&);
	CInvoke <zCPatchMap*(__thiscall*) (zCWorld*, zCArray<zCPolygon*>&)> Ivk_GeneratePatchMap(MultiZenDef(0x005FC710, 0x0061DFA0, 0, 0x0062B350), GeneratePatchMap_Union, IVK_AUTO);
	zCPatchMap* __fastcall GeneratePatchMap_Union(zCWorld* world, void* vt, zCArray<zCPolygon*>& surface)
	{
		zCPatchMap* map = Ivk_GeneratePatchMap(world, surface);

		// no points at all: the surface gets no light map, its light is in the corners
		if (!map->patchList.GetNum()) return map;

		litMap = map;
		enginePoints = map->patchList.GetNum();

		std::vector<bool> used(map->xdim * map->ydim);

		for (int i = 0; i < map->patchList.GetNum(); i++)
		{
			const zCPatch* point = map->patchList[i];
			const int cell = point->ypos * map->xdim + point->xpos;
			if (cell >= 0 && cell < (int)used.size()) used[cell] = true;
		}

		for (int i = 0; i < surface.GetNum(); i++)
		{
			const zVEC3 middle = MiddleOf(surface[i]);
			int x, y;

			if (!FindCell(map, middle, x, y) || used[y * map->xdim + x]) continue;

			used[y * map->xdim + x] = true;
			AddLightPoint(map, CreateLightPoint(surface[i], middle, x, y));
		}

		return map;
	}

	// Light only in the new points: without them the surface would have no light map, and it does not need one
	void __fastcall LightPatchMap_Small(zCWorld*, void*, zCPatchMap*);
	CInvoke <void(__thiscall*) (zCWorld*, zCPatchMap*)> Ivk_LightPatchMap_Small(MultiZenDef(0x005FE870, 0x00620320, 0, 0x0062D4C0), LightPatchMap_Small, IVK_AUTO);
	void __fastcall LightPatchMap_Small(zCWorld* world, void* vt, zCPatchMap* map)
	{
		Ivk_LightPatchMap_Small(world, map);

		if (map != litMap || !map->hit) return;

		litMap = NULL;

		for (int i = 0; i < enginePoints; i++)
			if (map->patchList[i]->radiosity.Length_Sqr() > 0.0f) return;

		map->hit = FALSE;
	}
}
