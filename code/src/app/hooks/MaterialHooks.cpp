// Engine hooks: materials of the world

namespace GOTHIC_ENGINE {

	// A compiled world has its own mesh with textures. After it the engine loads the vobs, and the level vobs load
	// the *.3DS files which the world was once made of. Materials are shared by name, so an old file changes the
	// textures of the world: a material OW_PALISSADE_2 gets the texture from BERGFESTUNG.3DS. The wrong textures
	// are then saved into the ZEN. So while such a world is loading, a *.3DS does not change a material which
	// already has a texture. A *.3DS opened by hand and worlds which are not compiled work as before.
	// The same as "keep world materials" of the patch spacer_general for the Spacer of Gothic Sequel.
	static zCWorld* s_loadingWorld = NULL;
	static bool s_reading3DS = false;

	void KeepColorsOfWorld(); // WorldMaterialHooks.cpp

	void __fastcall World_Unarchive_Union(zCWorld* world, void* vt, zCArchiver& arc);
	CInvoke <void(__thiscall*) (zCWorld*, zCArchiver&)> Ivk_World_Unarchive(MultiZenDef(0x005F8300, 0x00619770, 0, 0x006269D0), World_Unarchive_Union, IVK_AUTO);

	void __fastcall World_Unarchive_Union(zCWorld* world, void* vt, zCArchiver& arc)
	{
		zCWorld* const outer = s_loadingWorld;

		if (!outer)
		{
			// the materials of the library outlive the world which was open before
			materialsForCompiling.Clear();
			materialsOfLibrary.PutBack();
		}

		s_loadingWorld = world;
		Progress::ReadingWorld(&arc);
		Ivk_World_Unarchive(world, arc);
		Progress::ReadingWorld(NULL);
		s_loadingWorld = outer;

		if (!outer)
		{
			KeepColorsOfWorld();
			materialsForCompiling.WorldIsLoaded();
			materialsOfLibrary.WorldIsLoaded();
		}
	}

	// The loading of a *.3DS is in Load3DS_FastBbox.cpp. In Gothic 2 it replaces the function of the engine, a second hook
	// on that function would not be called
	class Reading3DS
	{
	public:
		Reading3DS() { s_reading3DS = true; }
		~Reading3DS() { s_reading3DS = false; }
	};

	void __fastcall Material_SetTexture_Union(zCMaterial* material, void* vt, zSTRING& name);
	CInvoke <void(__thiscall*) (zCMaterial*, zSTRING&)> Ivk_Material_SetTexture(MultiZenDef(0x0054DAC0, 0x00565EF0, 0, 0x005649E0), Material_SetTexture_Union, IVK_AUTO);

	void __fastcall Material_SetTexture_Union(zCMaterial* material, void* vt, zSTRING& name)
	{
		Progress::Step();

		const bool compiledWorld = s_loadingWorld && s_loadingWorld->bspTree.bspRoot;

		if (s_reading3DS && compiledWorld && material->texture)
		{
			materialsForCompiling.Remembered(material).texture = name.ToChar();
			return;
		}

		materialsForCompiling.Forget(material); // a newer choice
		Ivk_Material_SetTexture(material, name);
	}

	void Material_SetTexture_Engine(zCMaterial* material, zSTRING& name)
	{
		Ivk_Material_SetTexture(material, name);
	}
}
