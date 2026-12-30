// Engine hooks: files which the engine writes itself, above all the compiled models and textures

namespace GOTHIC_ENGINE {

	int __fastcall CreateFile_Union(zFILE_FILE* file, void* vt);
	CInvoke <int(__thiscall*) (zFILE_FILE*)> Ivk_CreateFile(MultiZenDef(0x0043FAE0, 0x00444FC0, 0, 0x004439F0), CreateFile_Union, IVK_AUTO);

	int __fastcall CreateFile_Union(zFILE_FILE* file, void* vt)
	{
		std::string disk = file->zFILE_FILE::GetFullPath().ToChar();
		const std::string own = mods.PlaceCompiled(disk); // compiled out of a file of the folder of the world

		if (!own.empty())
		{
			file->zFILE_FILE::SetPath(own.c_str());
			disk = own;
		}

		const int result = Ivk_CreateFile(file);

		compiledFiles.Written(mods.ToDisk(disk));
		return result;
	}
}
