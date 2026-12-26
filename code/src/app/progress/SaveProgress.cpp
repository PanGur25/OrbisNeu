// How far the saving of a compiled world is. Its mesh takes the most time: for every corner of a polygon the engine looks
// through the whole list of the features (texture coordinates, normal, light) it has already. The objects are counted
// in Progress::ObjectWritten

namespace GOTHIC_ENGINE {

	static const float SHARE_OF_MESH = 80.0f;

	static struct
	{
		int done;
		int all; // 0: no mesh is being saved
	}
	s_features;

	void __cdecl Mesh_SaveMSH_Progress(zCFileBIN& file, zCPolygon** polygons, int count, zCMesh* mesh);
	CInvoke <void(__cdecl*) (zCFileBIN&, zCPolygon**, int, zCMesh*)> Ivk_Mesh_SaveMSH(MultiZenDef(0x005557E0, 0x0056DF70, 0, 0x0056D940), Mesh_SaveMSH_Progress, IVK_AUTO);

	void __cdecl Mesh_SaveMSH_Progress(zCFileBIN& file, zCPolygon** polygons, int count, zCMesh* mesh)
	{
		s_features.done = 0;
		s_features.all = mesh ? mesh->numFeat : 0;
		Ivk_Mesh_SaveMSH(file, polygons, count, mesh);
		s_features.all = 0;
	}

	void __fastcall FeatureArray_InsertEnd_Progress(zCArray<zCVertFeature*>* list, void*, zCVertFeature* const& feature);
	CInvoke <void(__thiscall*) (zCArray<zCVertFeature*>*, zCVertFeature* const&)> Ivk_FeatureArray_InsertEnd(MultiZenDef(0x0055C6F0, 0x005747D0, 0, 0x00575B30), FeatureArray_InsertEnd_Progress, IVK_AUTO);

	void __fastcall FeatureArray_InsertEnd_Progress(zCArray<zCVertFeature*>* list, void*, zCVertFeature* const& feature)
	{
		Ivk_FeatureArray_InsertEnd(list, feature);

		if (s_features.all == 0 || (++s_features.done & 63) != 0) return;

		// the longer the list, the longer the search
		const float part = min((float)s_features.done / s_features.all, 1.0f);

		Progress::Percent((int)(SHARE_OF_MESH * part * part));
	}
}
