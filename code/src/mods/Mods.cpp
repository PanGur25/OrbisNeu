// The list of the mods which are on

// Vdfs.h of the SDK declares it without "const", but the library exports it with "const"
namespace Vdfs32 {
	__declspec(dllimport) long __cdecl vdf_import(const char* volume);
}

namespace GOTHIC_ENGINE {

	ModList mods;

	static void ReplaceLibraryCalls(); // ModFiles.cpp

	class ModLock
	{
	public:
		explicit ModLock(CRITICAL_SECTION& section) : section(section) { EnterCriticalSection(&section); }
		~ModLock() { LeaveCriticalSection(&section); }

	private:
		CRITICAL_SECTION& section;

		ModLock(const ModLock&);
		ModLock& operator=(const ModLock&);
	};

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

	static std::string GetFileName(const std::string& path)
	{
		return path.substr(path.find_last_of('\\') + 1);
	}

	// The list in orbisneu.ini, the settings of the interface write it:
	//
	//     [MODS]
	//     modList=+Data\ModVDF\First.mod|-Data\ModVDF\Second.mod
	//
	// "+" is a mod which is on, "-" one which is off. The path begins in the folder of the game.
	static std::vector<std::string> GetSwitchedOn(const std::string& setting)
	{
		std::vector<std::string> list;
		std::istringstream stream(setting);
		std::string item;

		while (std::getline(stream, item, '|'))
			if (item.length() > 1 && item[0] == '+') list.push_back(item.substr(1));

		return list;
	}

	ModList::ModList()
	{
		InitializeCriticalSection(&lock);
	}

	void ModList::Connect()
	{
#if ENGINE == Engine_G1A
		return; // no mods in the Sequel
#endif
		static char setting[0x7FFF];

		gameFolder = GetGameFolder();

		// theApp.options are loaded after the scripts, that is too late
		GetPrivateProfileStringA("MODS", "modList", "", setting, sizeof(setting), (gameFolder + "system\\orbisneu.ini").c_str());

		Read(setting);
		ReplaceLibraryCalls();
		ImportPacked();

		for (size_t i = 0; i < archives.size(); i++)
		{
			if (!HasPlugins(archives[i])) continue;

			const std::vector<std::string> plugins = LoadModPlugins(gameFolder, archives[i]);
			failed.insert(failed.end(), plugins.begin(), plugins.end());
			withPlugins.insert(archives[i].path);
		}

		// the plugins of the mods ask the library too
		if (!withPlugins.empty()) ReplaceLibraryCalls();
	}

	void ModList::Switch(const std::string& setting)
	{
		Read(setting);
		ImportPacked();
	}

	bool ModList::IsChanged(const std::string& setting) const
	{
		return GetSwitchedOn(setting) != switchedOn;
	}

	void ModList::Read(const std::string& setting)
	{
		const std::vector<std::string> list = GetSwitchedOn(setting);
		std::vector<ModArchive> newArchives;
		std::vector<std::string> newFailed;

		for (size_t i = 0; i < list.size(); i++)
		{
			ModArchive archive;

			if (archive.Read(gameFolder, list[i])) newArchives.push_back(archive);
			else newFailed.push_back(list[i]);
		}

		// as in the game: a file is taken from the newer archive
		std::stable_sort(newArchives.begin(), newArchives.end(),
			[](const ModArchive& a, const ModArchive& b) { return a.time > b.time; });

		ModLock guard(lock);

		switchedOn = list;
		archives.swap(newArchives);
		failed.swap(newFailed);
		files.clear();
		byName.clear();

		for (size_t i = 0; i < archives.size(); i++)
		{
			if (archives[i].packed) continue;

			for (auto it = archives[i].files.begin(); it != archives[i].files.end(); ++it)
				if (files.insert(std::make_pair(it->first, i)).second) byName[GetFileName(it->first)].push_back(it->first);
		}
	}

	void ModList::ImportPacked()
	{
		// the library prefers the archive which was connected first
		for (size_t i = 0; i < archives.size(); i++)
			if (archives[i].packed && imported.insert(archives[i].path).second) vdf_import(archives[i].path.c_str());
	}

	bool ModList::Find(const char* path, ModPlace& place) const
	{
		if (!path || !*path) return false;

		ModLock guard(lock);

		if (files.empty()) return false;

		auto found = files.find(ToKey(path));

		if (found == files.end() && !strpbrk(path, "\\/"))
		{
			const auto named = byName.find(ToKey(path).substr(1));

			if (named != byName.end()) found = files.find(named->second[0]);
		}

		if (found == files.end()) return false;

		const ModArchive& archive = archives[found->second];

		place.archive = gameFolder + archive.path;
		place.name = archive.name;
		place.file = archive.files.find(found->first)->second;
		return true;
	}

	std::vector<std::string> ModList::FindByName(const char* name) const
	{
		const std::string end = ToKey(name); // it can have a part of the path too
		std::vector<std::string> paths;
		ModLock guard(lock);
		const auto named = byName.find(GetFileName(end));

		if (named == byName.end()) return paths;

		for (size_t i = 0; i < named->second.size(); i++)
		{
			const std::string& path = named->second[i];

			if (path.length() >= end.length() && !path.compare(path.length() - end.length(), end.length(), end)) paths.push_back(path.substr(1));
		}

		return paths;
	}

	bool ModList::Has(const char* path) const
	{
		ModLock guard(lock);

		if (archives.empty()) return false;

		const std::string key = ToKey(path);

		for (size_t i = 0; i < archives.size(); i++)
			if (archives[i].files.count(key)) return true;

		return false;
	}

	std::vector<std::string> ModList::GetFiles() const
	{
		std::vector<std::string> list;
		ModLock guard(lock);

		for (auto it = files.begin(); it != files.end(); ++it) list.push_back(it->first);

		return list;
	}

	std::vector<std::string> ModList::GetNames() const
	{
		std::vector<std::string> names;

		for (size_t i = 0; i < archives.size(); i++) names.push_back(archives[i].name);

		return names;
	}

	// Compressed archives cannot be disconnected. Plugins cannot be unloaded, and they have to be loaded with the game
	bool ModList::NeedsRestart() const
	{
		std::set<std::string> packedNow, pluginsNow;

		for (size_t i = 0; i < archives.size(); i++)
		{
			if (archives[i].packed) packedNow.insert(archives[i].path);
			if (HasPlugins(archives[i])) pluginsNow.insert(archives[i].path);
		}

		return packedNow != imported || pluginsNow != withPlugins;
	}

	void ModList::Report() const
	{
		for (size_t i = 0; i < archives.size(); i++)
		{
			PrintInfoWinMessage(zSTRING(GetLang("MODS_CONNECTED")) + ": " + archives[i].name.c_str());
			if (archives[i].packed) PrintInfoWinMessage(zSTRING(GetLang("MODS_PACKED")) + ": " + archives[i].name.c_str(), "#FF0000");
		}

		if (archives.size() > 1) PrintInfoWinMessage(GetLang("MODS_CONFLICT"), "#FF0000");

		for (size_t i = 0; i < failed.size(); i++)
			PrintInfoWinMessage(zSTRING(GetLang("MODS_FAILED")) + ": " + failed[i].c_str(), "#FF0000");

		if (NeedsRestart()) PrintInfoWinMessage(GetLang("MODS_NEEDS_RESTART"), "#FF0000");

		if (!s_missingFunctions.empty()) PrintInfoWinMessage(zSTRING(GetLang("MODS_NO_PLUGIN")) + ": " + NamesInLine(s_missingFunctions).c_str(), "#FF0000");
	}
}
