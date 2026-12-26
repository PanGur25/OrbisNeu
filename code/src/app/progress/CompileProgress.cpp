// How far the compiling of the world is. These parts of it take long:
//  - joining the triangles of the mesh to larger polygons,
//  - marking the polygons which hide others (outdoor worlds, see World_Occluders.cpp),
//  - the levels of detail (Gothic 1, see MeshHooks.cpp),
//  - looking for the leafs of the tree in which the polygons of every sector lie (worlds with portals)

namespace GOTHIC_ENGINE {

	static const float SHARE_OF_JOINING = 40.0f;
	static const float SECTORS_BEGIN = 45.0f;

	// The engine moves every polygon to a list, and from there to a group of polygons with the same plane.
	// So every polygon is inserted twice
	static struct
	{
		bool active;
		int done;
		int all;
	}
	s_joining;

	// The places of the polygons in the order in which the engine looks for them, sector by sector
	static struct
	{
		zCArray<zCBuildPortal*>* portals; // NULL: the engine is not there
		std::unordered_map<zCPolygon*, int> order;
		int done;
		int all;

		void Add(const zCArray<zCPolygon*>& polygons)
		{
			for (int i = 0; i < polygons.GetNum(); i++)
				order.insert(std::make_pair(polygons[i], all++));
		}

		void ReadOrder()
		{
			for (int i = 0; i < portals->GetNum(); i++)
				for (int side = 0; side < 2; side++)
				{
					zCBuildPortal* portal = (*portals)[i];
					const zCArray<zCPolygon*>& polygons = portal->polyBucket[side];

					// several portals can lead to one sector, the engine looks at it once
					if (polygons.GetNum() > 0 && order.count(polygons[0])) continue;

					Add(polygons);

					for (int j = 0; j < portal->portalBucket[side].GetNum(); j++)
						Add(portal->portalBucket[side][j]->borderPolyList);

					Add(portal->borderPolyList);
				}
		}

		// The leaf was found because of one of its polygons: the first one in the order
		void LeafFound(const zCBspBase* leaf)
		{
			if (order.empty()) ReadOrder();

			int first = INT_MAX;

			for (int i = 0; i < leaf->numPolys; i++)
			{
				const auto entry = order.find(leaf->polyList[i]);
				if (entry != order.end()) first = min(first, entry->second);
			}

			if (first != INT_MAX) done = max(done, first);
			if (all > 0) Progress::Percent((int)(SECTORS_BEGIN + (100.0f - SECTORS_BEGIN) * done / all));
		}
	}
	s_sectors;

	void __cdecl ConvertTrisToNPolys_Progress(zCPolygon** polygons, int count, zCMesh* mesh, int onlySectors);
	CInvoke <void(__cdecl*) (zCPolygon**, int, zCMesh*, int)> Ivk_ConvertTrisToNPolys_Progress(MultiZenDef(0x00554B60, 0x0056D2D0, 0, 0x0056CBA0), ConvertTrisToNPolys_Progress, IVK_AUTO);

	void __cdecl ConvertTrisToNPolys_Progress(zCPolygon** polygons, int count, zCMesh* mesh, int onlySectors)
	{
#if ENGINE == Engine_G2A // the option of the editor: leave the triangles as they are
		if (theApp.options.GetIntVal("bSkipConvertToNPolys")) return;
#endif

		s_joining.active = true;
		s_joining.done = 0;
		s_joining.all = 0;

		for (int i = 0; i < count; i++)
			if (!onlySectors || polygons[i]->flags.sectorPoly) s_joining.all += 2;

		Ivk_ConvertTrisToNPolys_Progress(polygons, count, mesh, onlySectors);
		s_joining.active = false;
	}

	void __fastcall PolygonArray_InsertEnd_Progress(zCArray<zCPolygon*>* list, void*, zCPolygon* const& polygon);
	CInvoke <void(__thiscall*) (zCArray<zCPolygon*>*, zCPolygon* const&)> Ivk_PolygonArray_InsertEnd(MultiZenDef(0x00526C60, 0x0053D050, 0, 0x0053BB10), PolygonArray_InsertEnd_Progress, IVK_AUTO);

	void __fastcall PolygonArray_InsertEnd_Progress(zCArray<zCPolygon*>* list, void*, zCPolygon* const& polygon)
	{
		Ivk_PolygonArray_InsertEnd(list, polygon);

		if (s_joining.active && (++s_joining.done & 63) == 0 && s_joining.all > 0)
			Progress::Percent((int)(SHARE_OF_JOINING * min(s_joining.done, s_joining.all) / s_joining.all));
	}

	HOOK Ivk_zCBspTree_PostprocessIndoorPortals AS(&zCBspTree::PostprocessIndoorPortals, &zCBspTree::PostprocessIndoorPortals_Progress);
	void zCBspTree::PostprocessIndoorPortals_Progress(zCArray<zCBuildPortal*>& portals)
	{
		s_sectors.portals = &portals;
		s_sectors.done = 0;
		s_sectors.all = 0;
		THISCALL(Ivk_zCBspTree_PostprocessIndoorPortals)(portals);
		s_sectors.portals = NULL;
		s_sectors.order.clear();
	}

	void __fastcall NodeArray_InsertEnd_Progress(zCArray<zCBspBase*>* list, void*, zCBspBase* const& node);
	CInvoke <void(__thiscall*) (zCArray<zCBspBase*>*, zCBspBase* const&)> Ivk_NodeArray_InsertEnd(MultiZenDef(0x00526F90, 0x0053D380, 0, 0x0053C690), NodeArray_InsertEnd_Progress, IVK_AUTO);

	void __fastcall NodeArray_InsertEnd_Progress(zCArray<zCBspBase*>* list, void*, zCBspBase* const& node)
	{
		Ivk_NodeArray_InsertEnd(list, node);
		if (s_sectors.portals) s_sectors.LeafFound(node);
	}

	HOOK Ivk_zCCBspNode_BuildTree AS(&zCCBspNode::BuildTree, &zCCBspNode::BuildTree_Progress);
	void zCCBspNode::BuildTree_Progress(int depth)
	{
		Progress::Step();
		THISCALL(Ivk_zCCBspNode_BuildTree)(depth);
	}
}
