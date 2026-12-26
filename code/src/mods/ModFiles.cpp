// Files which are both in a mod and in an archive of the game. The library of the archives (vdfs32g.dll) would give the
// one of the game, so the editor opens them itself. The engine calls the library through the import table of its exe:
// there the functions are replaced. All other files still go to the library.

namespace GOTHIC_ENGINE {

	struct ModStream
	{
		HANDLE file; // of its own, so that threads do not move the position of each other
		DWORD begin, size, position;
	};

	static CRITICAL_SECTION streamsLock; // textures and sounds are loaded by other threads
	static std::map<long, ModStream> streams;
	static long lastStream = 0x6D000000; // far away from the numbers of the library

	static bool GetStream(long handle, ModStream& stream)
	{
		EnterCriticalSection(&streamsLock);
		const auto it = streams.find(handle);
		const bool found = it != streams.end();
		if (found) stream = it->second;
		LeaveCriticalSection(&streamsLock);
		return found;
	}

	static void SetPosition(long handle, DWORD position)
	{
		EnterCriticalSection(&streamsLock);
		streams[handle].position = position;
		LeaveCriticalSection(&streamsLock);
	}

	static long __cdecl Open_Mod(char* path, long flags)
	{
		ModFile place;
		const ModArchive* archive = (flags & VDF_VIRTUAL) ? mods.FindHidden(path, place) : NULL;

		if (!archive) return vdf_fopen(path, flags);

		if ((flags & VDF_PHYSICALFIRST) && vdf_fexists(path, VDF_PHYSICAL)) return vdf_fopen(path, flags);

		ModStream stream = { INVALID_HANDLE_VALUE, place.offset, place.size, 0 };
		stream.file = CreateFileA((mods.gameFolder + archive->path).c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

		if (stream.file == INVALID_HANDLE_VALUE) return vdf_fopen(path, flags);

		EnterCriticalSection(&streamsLock);
		const long handle = ++lastStream;
		streams[handle] = stream;
		LeaveCriticalSection(&streamsLock);
		return handle;
	}

	static long __cdecl Close_Mod(long handle)
	{
		ModStream stream;

		if (!GetStream(handle, stream)) return vdf_fclose(handle);

		EnterCriticalSection(&streamsLock);
		streams.erase(handle);
		LeaveCriticalSection(&streamsLock);
		CloseHandle(stream.file);
		return 0;
	}

	static long __cdecl Read_Mod(long handle, HBuffer buffer, long size)
	{
		ModStream stream;

		if (!GetStream(handle, stream)) return vdf_fread(handle, buffer, size);

		const DWORD left = stream.position < stream.size ? stream.size - stream.position : 0;
		const DWORD wanted = size < 0 ? 0 : min((DWORD)size, left);
		DWORD done = 0;

		SetFilePointer(stream.file, stream.begin + stream.position, NULL, FILE_BEGIN);
		ReadFile(stream.file, buffer, wanted, &done, NULL);
		SetPosition(handle, stream.position + done);
		return done;
	}

	static long __cdecl Seek_Mod(long handle, long position)
	{
		ModStream stream;

		if (!GetStream(handle, stream)) return vdf_fseek(handle, position);
		if (position < 0) return -1;

		SetPosition(handle, position);
		return (DWORD)position < stream.size ? position : -1; // the answers of the library
	}

	static long __cdecl Tell_Mod(long handle)
	{
		ModStream stream;
		return GetStream(handle, stream) ? (long)stream.position : vdf_ftell(handle);
	}

	static long __cdecl Size_Mod(long handle)
	{
		ModStream stream;
		return GetStream(handle, stream) ? (long)stream.size : vdf_ffilesize(handle);
	}

	// Replaces a function of the library in the import table of the exe
	static bool ReplaceImport(const char* function, void* replacement)
	{
		const HMODULE library = GetModuleHandleA("vdfs32g.dll");
		const DWORD original = (DWORD)GetProcAddress(library, function);

		BYTE* exe = (BYTE*)GetModuleHandleA(NULL);
		const IMAGE_NT_HEADERS* head = (IMAGE_NT_HEADERS*)(exe + ((IMAGE_DOS_HEADER*)exe)->e_lfanew);
		const DWORD imports = head->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;

		if (!original || !imports) return false;

		for (IMAGE_IMPORT_DESCRIPTOR* from = (IMAGE_IMPORT_DESCRIPTOR*)(exe + imports); from->Name; from++)
		{
			if (_stricmp((char*)exe + from->Name, "vdfs32g.dll")) continue;

			for (DWORD* slot = (DWORD*)(exe + from->FirstThunk); *slot; slot++)
			{
				DWORD protect;

				if (*slot != original || !VirtualProtect(slot, sizeof(DWORD), PAGE_READWRITE, &protect)) continue;

				*slot = (DWORD)replacement;
				VirtualProtect(slot, sizeof(DWORD), protect, &protect);
				return true;
			}
		}

		return false;
	}

	static bool ReadHiddenFiles()
	{
		InitializeCriticalSection(&streamsLock);

		// opening is the last one: without the others nobody could read what it gives
		return ReplaceImport("vdf_fclose", &Close_Mod) && ReplaceImport("vdf_fread", &Read_Mod)
			&& ReplaceImport("vdf_fseek", &Seek_Mod) && ReplaceImport("vdf_ftell", &Tell_Mod)
			&& ReplaceImport("vdf_ffilesize", &Size_Mod) && ReplaceImport("vdf_fopen", &Open_Mod);
	}
}
