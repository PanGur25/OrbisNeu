// Engine hooks: materials in the mesh of a compiled world

namespace GOTHIC_ENGINE {

	// The world has all its materials in the ZEN. But if there is a material with the same name already, for example from
	// the library (*.PML), the engine takes that one and skips the one of the world, so the world gets wrong textures.
	// Here the engine is told that there is no such material, so it reads the one of the world. The known material gets
	// its properties and takes its place in the polygons: there must be one material for one name. The engine gives no name to
	// the second one, so the two are put together while it is being read
	static struct
	{
		bool active;
		zCMaterial* known; // the known material with the name of the one that is read next
		std::set<std::string> names;
		std::map<zCMaterial*, zCMaterial*> replacements; // material of the world -> the known one
	}
	s_meshOfWorld;

	zCMaterial* __cdecl Material_SearchName_Union(zSTRING& name);
	CInvoke <zCMaterial*(__cdecl*) (zSTRING&)> Ivk_Material_SearchName(MultiZenDef(0x0054E050, 0x005664C0, 0, 0x00565E30), Material_SearchName_Union, IVK_AUTO);

	zCMaterial* __cdecl Material_SearchName_Union(zSTRING& name)
	{
		zCMaterial* material = Ivk_Material_SearchName(name);

		if (!s_meshOfWorld.active || !material || name.Length() == 0) return material;

		// the world has this name twice
		if (!s_meshOfWorld.names.insert(name.ToChar()).second) return material;

		s_meshOfWorld.known = material;
		return NULL;
	}

	static void TakePropertiesOfWorld(zCMaterial* known, zCMaterial* ofWorld)
	{
		const MaterialRecord before(known);
		const MaterialRecord after(ofWorld);

		if (before == after) return;

		after.WriteTo(known);

		if (known->libFlag == 0) return;

		materialsOfLibrary.Remember(known, before);
		materialsForCompiling.Remember(known, before);
	}

	void __fastcall Material_Unarchive_Union(zCMaterial* material, void* vt, zCArchiver& arc);
	CInvoke <void(__thiscall*) (zCMaterial*, zCArchiver&)> Ivk_Material_Unarchive(MultiZenDef(0x0054E640, 0x00566AF0, 0, 0x00565780), Material_Unarchive_Union, IVK_AUTO);

	void __fastcall Material_Unarchive_Union(zCMaterial* material, void* vt, zCArchiver& arc)
	{
		Ivk_Material_Unarchive(material, arc);

		zCMaterial* const known = s_meshOfWorld.known;

		if (!known) return;

		s_meshOfWorld.known = NULL;
		known->AddRef();
		s_meshOfWorld.replacements[material] = known;
		TakePropertiesOfWorld(known, material);
	}

	// The *.3DS files of the level vobs also change the color of a material. The engine writes it without a function which
	// could be replaced, so the colors are put back when everything is loaded
	static std::map<zCMaterial*, zCOLOR> s_colorsOfWorld;

	static void RememberColorsOfWorld(zCMesh* mesh)
	{
		s_colorsOfWorld.clear();

		for (int i = 0; i < mesh->numPoly; i++)
		{
			zCMaterial* material = (mesh->polyArray ? &mesh->polyArray[i] : mesh->polyList[i])->material;

			if (material) s_colorsOfWorld.insert({ material, material->color });
		}
	}

	void KeepColorsOfWorld()
	{
		for (auto& item : s_colorsOfWorld)
		{
			zCMaterial* material = item.first;

			if (memcmp(&material->color, &item.second, sizeof(zCOLOR)) == 0) continue;

			materialsForCompiling.Remembered(material).values.color = material->color;
			material->color = item.second;
		}

		s_colorsOfWorld.clear();
	}

	static void UseKnownMaterials(zCMesh* mesh)
	{
		for (int i = 0; i < mesh->numPoly; i++)
		{
			zCPolygon* polygon = mesh->polyArray ? &mesh->polyArray[i] : mesh->polyList[i];
			zCMaterial* ofWorld = polygon->material;
			auto found = s_meshOfWorld.replacements.find(ofWorld);

			if (found == s_meshOfWorld.replacements.end()) continue;

			found->second->AddRef();
			polygon->material = found->second;
			ofWorld->Release();
		}
	}

	int __fastcall Mesh_LoadMSH_Union(zCMesh* mesh, void* vt, zCFileBIN& file, int sharedFeatures);
	CInvoke <int(__thiscall*) (zCMesh*, zCFileBIN&, int)> Ivk_Mesh_LoadMSH(MultiZenDef(0x00557280, 0x0056F2E0, 0, 0x005700E0), Mesh_LoadMSH_Union, IVK_AUTO);

	int __fastcall Mesh_LoadMSH_Union(zCMesh* mesh, void* vt, zCFileBIN& file, int sharedFeatures)
	{
		// the meshes of the vobs come here too
		const bool meshOfWorld = s_loadingWorld && s_loadingWorld->bspTree.mesh == mesh;

		if (!meshOfWorld) return Ivk_Mesh_LoadMSH(mesh, file, sharedFeatures);

		s_meshOfWorld.active = true;
		const int result = Ivk_Mesh_LoadMSH(mesh, file, sharedFeatures);
		s_meshOfWorld.active = false;
		s_meshOfWorld.known = NULL;

		if (result)
		{
			UseKnownMaterials(mesh);
			RememberColorsOfWorld(mesh);
		}

		for (auto& item : s_meshOfWorld.replacements) item.second->Release();

		s_meshOfWorld.names.clear();
		s_meshOfWorld.replacements.clear();
		return result;
	}
}
