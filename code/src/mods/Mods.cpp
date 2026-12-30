// The list of the mods which are on

// Vdfs.h of the SDK declares it without "const", but the library exports it with "const"
namespace Vdfs32 {
	__declspec(dllimport) long __cdecl vdf_import(const char* volume);
}

namespace GOTHIC_ENGINE {

	ModList mods;

	static void ReplaceLibraryCalls(); // ModFiles.cpp

	static std::string FindGameFolder()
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
	// "+" is a mod which is on, "-" one which is off, "*" one which is on in a folder which is off. ">" and "<" are the
	// begin and the end of a folder. The path begins in the folder of the game.
	static std::vector<std::string> GetSwitchedOn(const std::string& setting)
	{
		std::vector<std::string> list;

#if ENGINE == Engine_G1A
		return list; // no mods in the Sequel
#endif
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
		static char setting[0x7FFF];

		gameFolder = FindGameFolder();

		// theApp.options are loaded after the scripts, that is too late
		GetPrivateProfileStringA("MODS", "modList", "", setting, sizeof(setting), (gameFolder + "system\\orbisneu.ini").c_str());

		Read(setting);
		ReplaceLibraryCalls();
		ImportPacked();

		for (size_t i = 0; i < now.archives.size(); i++)
		{
			if (!HasPlugins(now.archives[i])) continue;

			const std::vector<std::string> plugins = LoadModPlugins(gameFolder, now.archives[i]);
			now.failed.insert(now.failed.end(), plugins.begin(), plugins.end());
			withPlugins.insert(now.archives[i].path);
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
		LockGuard guard(lock);
		return GetSwitchedOn(setting) != now.switchedOn;
	}

	void ModList::Read(const std::string& setting)
	{
		ModIndex index;

		Build(setting, index);

		LockGuard guard(lock);
		std::swap(now, index);
	}

	void ModList::Build(const std::string& setting, ModIndex& index) const
	{
		index.switchedOn = GetSwitchedOn(setting);

		for (size_t i = 0; i < index.switchedOn.size(); i++)
		{
			ModArchive archive;

			index.stamps[index.switchedOn[i]] = ModArchive::GetStamp(gameFolder + index.switchedOn[i]);

			if (archive.Read(gameFolder, index.switchedOn[i])) index.archives.push_back(archive);
			else index.failed.push_back(index.switchedOn[i]);
		}

		// as in the game: a file is taken from the newer archive
		std::stable_sort(index.archives.begin(), index.archives.end(),
			[](const ModArchive& a, const ModArchive& b) { return a.time > b.time; });

		if (!localFolder.empty())
		{
			ModArchive folder;
			LocalFolder local;

			if (local.Read(localFolder, folder)) index.archives.insert(index.archives.begin(), folder);
			index.misspelled = local.misspelled;
			index.folders = local.folders;
		}

		for (size_t i = 0; i < index.archives.size(); i++)
		{
			const ModArchive& archive = index.archives[i];

			if (archive.packed) continue;

			for (auto it = archive.files.begin(); it != archive.files.end(); ++it)
			{
				if (index.files.insert(std::make_pair(it->first, i)).second) index.byName[GetFileName(it->first)].push_back(it->first);

				if (!archive.folder) continue;

				// the source is here, so what the game has compiled before out of another one does not count
				const std::vector<std::string> made = CompiledFiles::MadeFrom(it->first);

				for (size_t k = 0; k < made.size(); k++)
					if (!archive.files.count(made[k])) index.hidden.insert(made[k]);
			}
		}
	}

	std::vector<std::string> ModList::Compare(const std::string& setting) const
	{
		ModIndex next;
		std::vector<std::string> changed;

		Build(setting, next);

		LockGuard guard(lock);
		const ModIndex* const both[2] = { &now, &next };

		for (int i = 0; i < 2; i++)
		{
			const ModIndex& one = *both[i];
			const ModIndex& other = *both[1 - i];

			for (auto it = one.files.begin(); it != one.files.end(); ++it)
			{
				const auto same = other.files.find(it->first);

				if (same == other.files.end()) changed.push_back(it->first);
				else if (i)
				{
					const ModArchive& before = other.archives[same->second];
					const ModArchive& after = one.archives[it->second];

					// what is inside of a replaced archive is not compared, all of it counts as new
					if (after.path != before.path || (!after.folder && after.stamp != before.stamp)) changed.push_back(it->first);
				}
			}
		}

		// the library connects these ones, and then all of their files are new
		for (size_t i = 0; i < next.archives.size(); i++)
		{
			if (!next.archives[i].packed || imported.count(next.archives[i].path)) continue;

			for (auto it = next.archives[i].files.begin(); it != next.archives[i].files.end(); ++it) changed.push_back(it->first);
		}

		return changed;
	}

	bool ModList::SetWorld(const std::string& newWorld)
	{
		world = newWorld;

		const std::string folder = LocalFolder::FindFor(world, gameFolder);

		if (folder == localFolder) return false;

		LockGuard guard(lock);
		localFolder = folder;
		return true;
	}

	std::string ModList::GetSetting() const
	{
		std::string setting;
		LockGuard guard(lock);

		for (size_t i = 0; i < now.switchedOn.size(); i++) setting += "+" + now.switchedOn[i] + "|";

		return setting;
	}

	// The archives stay the same, whatever is in the settings now
	std::vector<std::string> ModList::ReadLocalAgain()
	{
		const std::set<std::string> before = GetLocalFiles();

		SetWorld(std::string(world));
		Read(GetSetting());

		const std::set<std::string> after = GetLocalFiles();
		std::vector<std::string> changed;

		std::set_symmetric_difference(before.begin(), before.end(), after.begin(), after.end(), std::back_inserter(changed));
		return changed;
	}

	std::set<std::string> ModList::GetLocalFiles() const
	{
		std::set<std::string> files;
		LockGuard guard(lock);

		if (now.archives.empty() || !now.archives[0].folder) return files;

		for (auto it = now.archives[0].files.begin(); it != now.archives[0].files.end(); ++it) files.insert(it->first);

		return files;
	}

	std::map<std::string, ULONGLONG> ModList::GetReplaced() const
	{
		std::map<std::string, ULONGLONG> replaced;
		LockGuard guard(lock);

		for (auto it = now.stamps.begin(); it != now.stamps.end(); ++it)
		{
			const ULONGLONG stamp = ModArchive::GetStamp(gameFolder + it->first);
			if (stamp != it->second) replaced[it->first] = stamp;
		}

		return replaced;
	}

	bool ModList::IsLocal(const std::string& disk) const
	{
		const std::string folder = ToCapitals(localFolder) + "\\";

		return !localFolder.empty() && !ToCapitals(disk).compare(0, folder.length(), folder);
	}

	std::string ModList::ToGamePath(const std::string& disk) const
	{
		const std::string path = ToCapitals(disk), game = ToCapitals(gameFolder);

		if (IsLocal(disk))
		{
			LockGuard guard(lock);

			// a folder with a mistake in the name has another path in the game
			if (!now.archives.empty() && now.archives[0].folder)
			{
				const auto& files = now.archives[0].files;

				for (auto it = files.begin(); it != files.end(); ++it)
					if (ToCapitals(it->second.disk) == path) return it->first;
			}

			// it has just been deleted
			for (auto it = now.folders.begin(); it != now.folders.end(); ++it)
				if (ToCapitals(it->second) == ParentFolder(path)) return "\\_WORK\\DATA\\" + it->first + "\\" + GetFileName(path);

			return "\\_WORK\\DATA" + path.substr(localFolder.length());
		}

		return path.compare(0, game.length(), game) ? "" : path.substr(game.length() - 1);
	}

	std::string ModList::ToDisk(const std::string& path) const
	{
		return !path.empty() && path[0] == '\\' && path.compare(0, 2, "\\\\") ? gameFolder + path.substr(1) : path;
	}

	bool ModList::Hides(const char* path) const
	{
		LockGuard guard(lock);

		return !now.hidden.empty() && now.hidden.count(ToKey(path)) != 0;
	}

	// The file goes to the folder of the world: the one of the game with the same name must not be lost
	std::string ModList::PlaceCompiled(const std::string& disk)
	{
		LockGuard guard(lock);

		if (localFolder.empty()) return "";

		const std::string path = ToCapitals(disk), game = ToCapitals(gameFolder);
		const std::string key = path.compare(0, game.length(), game) ? path : path.substr(game.length() - 1);
		const std::string data = "\\_WORK\\DATA";

		if (now.archives.empty() || !now.archives[0].folder) return "";

		ModArchive& folder = now.archives[0];

		if (key.find("\\_COMPILED\\") == std::string::npos) return ""; // a world which is saved goes where the user wants

		const auto known = folder.files.find(key);

		if (known != folder.files.end()) return known->second.disk; // compiled once more

		if (!now.hidden.count(key)) return "";

		// next to the source: a second folder with the right name would hide a misspelled one
		const std::string made = ParentFolder(key.substr(data.length() + 1));
		const auto ready = now.folders.find(made), above = now.folders.find(ParentFolder(made));

		if (ready == now.folders.end() && above == now.folders.end()) return "";

		const std::string target = ready != now.folders.end() ? ready->second : above->second + "\\_compiled";
		const std::string place = target + "\\" + GetFileName(key);
		const ModFile file = { 0, 0, place };

		CreateDirectoryA(target.c_str(), NULL);
		now.folders[made] = target;

		folder.files[key] = file;
		now.files[key] = 0;
		now.byName[GetFileName(key)].push_back(key);
		now.hidden.erase(key);
		return place;
	}

	void ModList::ImportPacked()
	{
		// the library prefers the archive which was connected first
		for (size_t i = 0; i < now.archives.size(); i++)
			if (now.archives[i].packed && imported.insert(now.archives[i].path).second) vdf_import(now.archives[i].path.c_str());
	}

	bool ModList::Find(const char* path, ModPlace& place) const
	{
		if (!path || !*path) return false;

		LockGuard guard(lock);

		if (now.files.empty()) return false;

		auto found = now.files.find(ToKey(path));

		if (found == now.files.end() && !strpbrk(path, "\\/"))
		{
			const auto named = now.byName.find(ToKey(path).substr(1));

			if (named != now.byName.end()) found = now.files.find(named->second[0]);
		}

		if (found == now.files.end()) return false;

		const ModArchive& archive = now.archives[found->second];

		place.name = archive.name;
		place.file = archive.files.find(found->first)->second;
		place.archive = archive.folder ? place.file.disk : gameFolder + archive.path;
		return true;
	}

	std::vector<std::string> ModList::FindByName(const char* name) const
	{
		const std::string end = ToKey(name); // it can have a part of the path too
		std::vector<std::string> paths;
		LockGuard guard(lock);
		const auto named = now.byName.find(GetFileName(end));

		if (named == now.byName.end()) return paths;

		for (size_t i = 0; i < named->second.size(); i++)
		{
			const std::string& path = named->second[i];

			if (path.length() >= end.length() && !path.compare(path.length() - end.length(), end.length(), end)) paths.push_back(path.substr(1));
		}

		return paths;
	}

	bool ModList::Has(const char* path) const
	{
		LockGuard guard(lock);

		if (now.archives.empty()) return false;

		const std::string key = ToKey(path);

		for (size_t i = 0; i < now.archives.size(); i++)
			if (now.archives[i].files.count(key)) return true;

		return false;
	}

	std::vector<std::string> ModList::GetFiles() const
	{
		std::vector<std::string> list;
		LockGuard guard(lock);

		for (auto it = now.files.begin(); it != now.files.end(); ++it) list.push_back(it->first);

		return list;
	}

	std::vector<std::string> ModList::GetNames() const
	{
		std::vector<std::string> names;
		LockGuard guard(lock);

		for (size_t i = 0; i < now.archives.size(); i++) names.push_back(now.archives[i].name);

		return names;
	}

	// Compressed archives cannot be disconnected. Plugins cannot be unloaded, and they have to be loaded with the game
	bool ModList::NeedsRestart() const
	{
		std::set<std::string> packedNow, pluginsNow;
		LockGuard guard(lock);

		for (size_t i = 0; i < now.archives.size(); i++)
		{
			if (now.archives[i].packed) packedNow.insert(now.archives[i].path);
			if (HasPlugins(now.archives[i])) pluginsNow.insert(now.archives[i].path);
		}

		return packedNow != imported || pluginsNow != withPlugins;
	}

	void ModList::Report() const
	{
		struct Lines
		{
			std::vector<std::pair<zSTRING, bool>> list;

			void Add(const zSTRING& text) { list.push_back(std::make_pair(text, false)); }
			void Warn(const zSTRING& text) { list.push_back(std::make_pair(text, true)); }
		} lines;

		// the lines are printed after the lock: the interface can ask for files meanwhile
		{
			LockGuard guard(lock);
			size_t number = 0; // of the archives

			for (size_t i = 0; i < now.misspelled.size(); i++)
				lines.Warn(zSTRING(GetLang("FOLDER_MISSPELLED")) + ": " + now.misspelled[i].first.c_str() + " -> " + now.misspelled[i].second.c_str());

			for (size_t i = 0; i < now.archives.size(); i++)
			{
				if (now.archives[i].folder)
				{
					lines.Add(zSTRING(GetLang("FOLDER_CONNECTED")) + ": " + now.archives[i].name.c_str());
					continue;
				}

				number++;
				lines.Add(zSTRING(GetLang("MODS_CONNECTED")) + ": " + now.archives[i].name.c_str());
				if (now.archives[i].packed) lines.Warn(zSTRING(GetLang("MODS_PACKED")) + ": " + now.archives[i].name.c_str());
			}

			if (number > 1) lines.Warn(GetLang("MODS_CONFLICT"));

			for (size_t i = 0; i < now.failed.size(); i++)
				lines.Warn(zSTRING(GetLang("MODS_FAILED")) + ": " + now.failed[i].c_str());
		}

		for (size_t i = 0; i < lines.list.size(); i++)
		{
			if (lines.list[i].second) PrintInfoWinMessage(lines.list[i].first, "#FF0000");
			else PrintInfoWinMessage(lines.list[i].first);
		}

		if (NeedsRestart()) PrintInfoWinMessage(GetLang("MODS_NEEDS_RESTART"), "#FF0000");

		if (!s_missingFunctions.empty()) PrintInfoWinMessage(zSTRING(GetLang("MODS_NO_PLUGIN")) + ": " + NamesInLine(s_missingFunctions).c_str(), "#FF0000");
	}
}
