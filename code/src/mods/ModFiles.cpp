// The files of the mods for everybody who asks the library of the archives (vdfs32g.dll): the engine, Union, the plugins
// and the editor itself. They call the library through the import table of their module, there the functions are replaced.
// Files which are not in a mod still go to the library.

namespace GOTHIC_ENGINE {

	// The functions of the library itself: the calls of the editor are replaced too
	static struct
	{
		long(__cdecl* fopen)(const char*, long);
		long(__cdecl* fclose)(long);
		long(__cdecl* fread)(long, void*, long);
		long(__cdecl* fseek)(long, long);
		long(__cdecl* ftell)(long);
		long(__cdecl* ffilesize)(long);
		long(__cdecl* fexists)(const char*, long);
		long(__cdecl* searchfile)(const char*, char*);
		long(__cdecl* getvolumename)(char*, char*&);
	} library;

	static CRITICAL_SECTION streamsLock; // textures and sounds are loaded by other threads
	static std::map<long, ModStream*> streams;
	static long lastStream = 0x6D000000; // far away from the numbers of the library

	static ModStream* GetStream(long handle)
	{
		LockGuard guard(streamsLock);
		const auto it = streams.find(handle);
		return it != streams.end() ? it->second : NULL;
	}

	// Would the library take this file from an archive, if the mod was there
	static bool IsTakenFromMod(const char* path, long flags, ModPlace& place)
	{
		if (!(flags & (VDF_VIRTUAL | VDF_PHYSICAL))) flags |= VDF_VIRTUAL | VDF_PHYSICAL;

		if (!(flags & VDF_VIRTUAL) || !mods.Find(path, place)) return false;

		return place.IsLocal() || !(flags & VDF_PHYSICALFIRST) || !(library.fexists(path, VDF_PHYSICAL) & VDF_PHYSICAL);
	}

	// A compiled file which is older than its source, see CompiledFiles.h
	static bool IsNotValid(const char* path)
	{
		if (!path || !*path) return false;
		if (mods.Hides(path)) return true;

		ModPlace place;
		const bool found = mods.Find(path, place);

		if (found && !place.IsLocal()) return false; // the author of the mod has compiled it

		const std::string key = ToKey(path);

		return compiledFiles.IsOutdated(key, found ? place.file.disk : mods.ToDisk(key));
	}

	static long __cdecl Open_Mod(const char* path, long flags)
	{
		ModPlace place;

		if (IsNotValid(path)) return -1;
		if (!IsTakenFromMod(path, flags, place)) return library.fopen(path, flags);

		ModStream* stream = new ModStream(place);

		if (!stream->IsOpen())
		{
			delete stream;
			return library.fopen(path, flags);
		}

		LockGuard guard(streamsLock);
		streams[++lastStream] = stream;
		return lastStream;
	}

	static long __cdecl Close_Mod(long handle)
	{
		ModStream* stream = GetStream(handle);

		if (!stream) return library.fclose(handle);

		LockGuard guard(streamsLock);
		streams.erase(handle);
		delete stream;
		return 0;
	}

	static long __cdecl Read_Mod(long handle, void* buffer, long size)
	{
		ModStream* stream = GetStream(handle);
		return stream ? stream->Read((char*)buffer, size) : library.fread(handle, buffer, size);
	}

	static long __cdecl Seek_Mod(long handle, long position)
	{
		ModStream* stream = GetStream(handle);
		return stream ? stream->Seek(position) : library.fseek(handle, position);
	}

	static long __cdecl Tell_Mod(long handle)
	{
		ModStream* stream = GetStream(handle);
		return stream ? stream->Tell() : library.ftell(handle);
	}

	static long __cdecl Size_Mod(long handle)
	{
		ModStream* stream = GetStream(handle);
		return stream ? stream->Size() : library.ffilesize(handle);
	}

	static long __cdecl Exists_Mod(const char* path, long flags)
	{
		ModPlace place;

		if (IsNotValid(path)) return 0;

		return IsTakenFromMod(path, flags, place) ? VDF_VIRTUAL : library.fexists(path, flags);
	}

	// The answer is "path|path". The engine has 1024 bytes for it
	static long __cdecl Search_Mod(const char* name, char* answer)
	{
		static const size_t MAX_ANSWER = 1000;

		const std::vector<std::string> paths = mods.FindByName(name);

		if (paths.empty()) return library.searchfile(name, answer);

		std::vector<char> rest(0x10000);
		std::string line = paths[0];

		if (library.searchfile(name, &rest[0]) <= 0) rest[0] = 0;

		std::istringstream stream(&rest[0]);
		std::vector<std::string> all(paths.begin() + 1, paths.end());

		for (std::string path; std::getline(stream, path, '|');)
			if (!path.empty() && std::find(paths.begin(), paths.end(), ToKey(path.c_str()).substr(1)) == paths.end()) all.push_back(path);

		for (size_t i = 0; i < all.size() && line.length() + all[i].length() < MAX_ANSWER; i++) line += "|" + all[i];

		strcpy(answer, line.c_str());
		return 1;
	}

	static long __cdecl VolumeName_Mod(char* path, char*& name)
	{
		ModPlace place;

		if (!mods.Find(path, place)) return library.getvolumename(path, name);

		name = new char[place.name.length() + 1]; // the caller deletes it
		strcpy(name, place.name.c_str());
		return place.name.length();
	}

	static void ReplaceImport(HMODULE module, DWORD original, DWORD replacement)
	{
		BYTE* const image = (BYTE*)module;
		const IMAGE_NT_HEADERS* head = (IMAGE_NT_HEADERS*)(image + ((IMAGE_DOS_HEADER*)image)->e_lfanew);
		const DWORD imports = head->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;

		if (!imports) return;

		for (IMAGE_IMPORT_DESCRIPTOR* from = (IMAGE_IMPORT_DESCRIPTOR*)(image + imports); from->Name; from++)
		{
			if (_stricmp((char*)image + from->Name, "vdfs32g.dll")) continue;

			for (DWORD* slot = (DWORD*)(image + from->FirstThunk); *slot; slot++)
			{
				DWORD protect;

				if (*slot != original || !VirtualProtect(slot, sizeof(DWORD), PAGE_READWRITE, &protect)) continue;

				*slot = replacement;
				VirtualProtect(slot, sizeof(DWORD), protect, &protect);
			}
		}
	}

	// Can be called again when new modules are loaded: what is replaced already stays so
	static void ReplaceLibraryCalls()
	{
		const HMODULE vdfs = GetModuleHandleA("vdfs32g.dll");

		// opening is the last one: without the others nobody could read what it gives
		const struct { const char* name; void** original; void* replacement; } functions[] =
		{
			{ "vdf_fclose",        (void**)&library.fclose,        &Close_Mod },
			{ "vdf_fread",         (void**)&library.fread,         &Read_Mod },
			{ "vdf_fseek",         (void**)&library.fseek,         &Seek_Mod },
			{ "vdf_ftell",         (void**)&library.ftell,         &Tell_Mod },
			{ "vdf_ffilesize",     (void**)&library.ffilesize,     &Size_Mod },
			{ "vdf_fexists",       (void**)&library.fexists,       &Exists_Mod },
			{ "vdf_searchfile",    (void**)&library.searchfile,    &Search_Mod },
			{ "vdf_getvolumename", (void**)&library.getvolumename, &VolumeName_Mod },
			{ "vdf_fopen",         (void**)&library.fopen,         &Open_Mod }
		};
		const int count = sizeof(functions) / sizeof(functions[0]);

		if (!library.fopen) InitializeCriticalSection(&streamsLock);

		for (int i = 0; i < count; i++)
		{
			*functions[i].original = (void*)GetProcAddress(vdfs, functions[i].name);
			if (!*functions[i].original) return;
		}

		HMODULE modules[1024];
		DWORD size = 0;

		if (!EnumProcessModules(GetCurrentProcess(), modules, sizeof(modules), &size)) return;

		const DWORD number = min(size, (DWORD)sizeof(modules)) / sizeof(HMODULE);

		for (int i = 0; i < count; i++)
			for (DWORD k = 0; k < number; k++)
				if (modules[k] != vdfs) ReplaceImport(modules[k], (DWORD)*functions[i].original, (DWORD)functions[i].replacement);
	}
}
