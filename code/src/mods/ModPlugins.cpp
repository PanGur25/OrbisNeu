// Plugins which a mod brings along: \SYSTEM\AUTORUN\*.DLL in its archive
//
// Union loads the plugins of the archives before the editor connects the mods, so these ones are loaded here.
// Windows can load a library only from the disk, so they are unpacked into the temporary folder first.

namespace GOTHIC_ENGINE {

	static const std::string PLUGIN_FOLDER = "\\SYSTEM\\AUTORUN\\";

	static bool IsPlugin(const std::string& path)
	{
		return path.compare(0, PLUGIN_FOLDER.length(), PLUGIN_FOLDER) == 0
			&& path.find('\\', PLUGIN_FOLDER.length()) == std::string::npos
			&& path.length() > 4 && path.compare(path.length() - 4, 4, ".DLL") == 0;
	}

	static bool HasPlugins(const ModArchive& archive)
	{
		for (auto it = archive.files.begin(); it != archive.files.end(); ++it)
			if (IsPlugin(it->first)) return true;

		return false;
	}

	static std::string MakeUnpackFolder(const ModArchive& archive)
	{
		char temp[MAX_PATH] = { 0 };
		GetTempPathA(MAX_PATH, temp);

		const std::string common = std::string(temp) + "OrbisNeu\\";
		const std::string folder = common + archive.name + "\\";

		CreateDirectoryA(common.c_str(), NULL);
		CreateDirectoryA(folder.c_str(), NULL);
		return folder;
	}

	// A second editor may hold the file of the first one. Then it is the same file and can be used as it is
	static void Unpack(std::ifstream& archive, const ModFile& place, const std::string& path)
	{
		std::vector<char> data(place.size);

		archive.clear();
		archive.seekg(place.offset);
		if (data.empty() || !archive.read(&data[0], data.size())) return;

		std::ofstream(path.c_str(), std::ios::binary).write(&data[0], data.size());
	}

	// Returns the names of the plugins which could not be loaded
	static std::vector<std::string> LoadModPlugins(const std::string& gameFolder, const ModArchive& archive)
	{
		std::vector<std::string> names;
		std::vector<std::string> failed;

		for (auto it = archive.files.begin(); it != archive.files.end(); ++it)
			if (IsPlugin(it->first)) names.push_back(it->first.substr(PLUGIN_FOLDER.length()));

		if (names.empty()) return failed;
		if (archive.packed) return names;

		const std::string folder = MakeUnpackFolder(archive);
		std::ifstream file((gameFolder + archive.path).c_str(), std::ios::binary);

		// all of them at first: they need each other
		for (size_t i = 0; i < names.size(); i++)
			Unpack(file, archive.files.find(PLUGIN_FOLDER + names[i])->second, folder + names[i]);

		for (size_t i = 0; i < names.size(); i++)
		{
			if (GetModuleHandleA(names[i].c_str())) continue; // Union or another mod has it already

			if (!LoadLibraryExA((folder + names[i]).c_str(), NULL, LOAD_WITH_ALTERED_SEARCH_PATH)) failed.push_back(names[i]);
		}

		return failed;
	}
}
