// Ctrl+S: the world goes into the file which is open, in the format this file has. No windows and no questions

namespace GOTHIC_ENGINE {

	// The file itself says how it was saved
	static int GetFormat(const char* path)
	{
		FILE* file = NULL;

		if (fopen_s(&file, path, "rb")) return SAVE_ZEN;

		std::string start(4096, '\0');
		start.resize(fread(&start[0], 1, start.size(), file));
		fclose(file);

		const std::string header = start.substr(0, 128);

		if (header.find("BINARY") != std::string::npos || header.find("BIN_SAFE") != std::string::npos) return SAVE_ZEN_BIN;

		// a compiled world begins with its geometry
		return start.find("[MeshAndBsp") != std::string::npos ? SAVE_ZEN : SAVE_ZEN_UC;
	}

	static bool CanWrite(const char* path)
	{
		const DWORD flags = GetFileAttributesA(path);

		return flags == INVALID_FILE_ATTRIBUTES || !(flags & (FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_DIRECTORY));
	}

	static bool GetWriteTime(const char* path, FILETIME& time)
	{
		WIN32_FILE_ATTRIBUTE_DATA data;

		if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data)) return false;

		time = data.ftLastWriteTime;
		return data.nFileSizeLow || data.nFileSizeHigh;
	}

	void WorldFiles::QuickSave()
	{
		if (!ogame || !ogame->GetWorld() || !theApp.IsAWorldLoaded() || Grab.IsActive()) return;

		const CString path = openedWorld;

		if (path.IsEmpty() || !ogame->GetWorld()->IsCompiled())
		{
			print.PrintRed(GetLang("QUICK_SAVE_NO_FILE"));
			return;
		}

		FILETIME before = { 0 }, after = { 0 };
		GetWriteTime(path, before);

		if (CanWrite(path))
		{
			SaveWorld(zSTRING(path), GetFormat(path), true, true);

			if (GetWriteTime(path, after) && CompareFileTime(&before, &after))
			{
				print.PrintGreen(GetLang("QUICK_SAVE_DONE"));
				PrintInfoWinMessage(GetLang("QUICK_SAVE_DONE"));
				return;
			}
		}

		worldChanges.Set(true);
		print.PrintRed(GetLang("QUICK_SAVE_FAILED"));
	}
}
