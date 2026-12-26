// Vdfs.h of the SDK declares it without "const", but the library exports it with "const"
namespace Vdfs32 {
	__declspec(dllimport) long __cdecl vdf_import(const char* volume);
}

namespace GOTHIC_ENGINE {

	ModList mods;

	static std::string GetGameFolder()
	{
		char path[MAX_PATH] = { 0 };
		GetModuleFileNameA(NULL, path, MAX_PATH);

		std::string folder = path; // the exe lies in "system"
		folder.erase(folder.find_last_of('\\'));
		return folder.substr(0, folder.find_last_of('\\') + 1);
	}

	static std::string ToKey(const char* path)
	{
		std::string key = path;

		std::replace(key.begin(), key.end(), '/', '\\');
		if (key.empty() || key[0] != '\\') key.insert(0, "\\");
		CharUpperBuffA(&key[0], key.length());
		return key;
	}

	// The list in orbisneu.ini, the settings of the interface write it:
	//
	//     [MODS]
	//     modList=+Data\ModVDF\First.mod|-Data\ModVDF\Second.mod
	//
	// "+" is a mod which is on, "-" one which is off. The path begins in the folder of the game.
	// It is read here without theApp.options, because they are loaded after the scripts
	std::vector<std::string> ModList::ReadSwitchedOn() const
	{
		static char text[0x7FFF];
		std::vector<std::string> list;

		GetPrivateProfileStringA("MODS", "modList", "", text, sizeof(text), (gameFolder + "system\\orbisneu.ini").c_str());

		std::istringstream stream(text);
		std::string item;

		while (std::getline(stream, item, '|'))
			if (item.length() > 1 && item[0] == '+') list.push_back(item.substr(1));

		return list;
	}

	void ModList::Connect()
	{
		gameFolder = GetGameFolder();

		const std::vector<std::string> list = ReadSwitchedOn();

		for (size_t i = 0; i < list.size(); i++)
		{
			ModArchive archive;

			if (archive.Read(gameFolder, list[i])) archives.push_back(archive);
			else failed.push_back(list[i]);
		}

		if (archives.empty()) return;

		// as in the game: a file is taken from the newer archive
		std::stable_sort(archives.begin(), archives.end(),
			[](const ModArchive& a, const ModArchive& b) { return a.time > b.time; });

		FindHiddenFiles();

		// the library prefers the archive which was connected first
		for (size_t i = 0; i < archives.size(); i++) vdf_import(archives[i].path.c_str());

		if (!hidden.empty()) ReadHiddenFiles();

		for (size_t i = 0; i < archives.size(); i++)
		{
			const std::vector<std::string> plugins = LoadModPlugins(gameFolder, archives[i]);
			failed.insert(failed.end(), plugins.begin(), plugins.end());
		}
	}

	// The library never replaces a file it already knows, so these ones are read by the editor, see ModFiles.cpp
	void ModList::FindHiddenFiles()
	{
		for (size_t i = 0; i < archives.size(); i++)
		{
			for (auto it = archives[i].files.begin(); it != archives[i].files.end(); ++it)
			{
				if (vdf_fexists((char*)it->first.c_str(), VDF_VIRTUAL) & VDF_VIRTUAL) hidden.insert(std::make_pair(it->first, i));
			}
		}
	}

	const ModArchive* ModList::FindHidden(const char* path, ModFile& file) const
	{
		const auto it = hidden.find(ToKey(path));

		if (it == hidden.end()) return NULL;

		const ModArchive& archive = archives[it->second];

		if (archive.packed) return NULL;

		file = archive.files.find(it->first)->second;
		return &archive;
	}

	bool ModList::Has(const char* path) const
	{
		if (archives.empty()) return false;

		const std::string key = ToKey(path);

		for (size_t i = 0; i < archives.size(); i++)
			if (archives[i].files.count(key)) return true;

		return false;
	}

	std::vector<std::string> ModList::GetNames() const
	{
		std::vector<std::string> names;

		for (size_t i = 0; i < archives.size(); i++) names.push_back(archives[i].name);

		return names;
	}

	void ModList::Report()
	{
		for (size_t i = 0; i < archives.size(); i++)
		{
			PrintInfoWinMessage(zSTRING(GetLang("MODS_CONNECTED")) + ": " + archives[i].name.c_str());
			if (archives[i].packed) PrintInfoWinMessage(zSTRING(GetLang("MODS_PACKED")) + ": " + archives[i].name.c_str(), "#FF0000");
		}

		if (archives.size() > 1) PrintInfoWinMessage(GetLang("MODS_CONFLICT"), "#FF0000");

		for (size_t i = 0; i < failed.size(); i++)
			PrintInfoWinMessage(zSTRING(GetLang("MODS_FAILED")) + ": " + failed[i].c_str(), "#FF0000");

		if (!s_missingFunctions.empty()) PrintInfoWinMessage(zSTRING(GetLang("MODS_NO_PLUGIN")) + ": " + NamesInLine(s_missingFunctions).c_str(), "#FF0000");
	}
}
