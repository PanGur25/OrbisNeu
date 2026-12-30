// See LocalFolder.h

namespace GOTHIC_ENGINE {

	static std::string ToCapitals(std::string text)
	{
		if (!text.empty()) CharUpperBuffA(&text[0], text.length());
		return text;
	}

	static std::string ParentFolder(const std::string& path)
	{
		const size_t slash = path.find_last_of('\\');
		return slash == std::string::npos ? "" : path.substr(0, slash);
	}

	std::vector<LocalFolder::Child> LocalFolder::List(const std::string& folder)
	{
		std::vector<Child> children;
		WIN32_FIND_DATAA found;
		const HANDLE search = FindFirstFileA((folder + "\\*").c_str(), &found);

		if (search == INVALID_HANDLE_VALUE) return children;

		do
		{
			const Child child = { found.cFileName, (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 };

			if (child.name != "." && child.name != "..") children.push_back(child);
		}
		while (FindNextFileA(search, &found));

		FindClose(search);
		return children;
	}

	bool LocalFolder::HasResources(const std::string& folder)
	{
		static const char* const resources[] = { "ANIMS", "MESHES", "TEXTURES", "SOUND", "SCRIPTS" };
		const std::vector<std::string> names(resources, resources + sizeof(resources) / sizeof(resources[0]));
		const std::vector<Child> children = List(folder);

		for (size_t i = 0; i < children.size(); i++)
			if (children[i].folder && !FolderNames::Guess(ToCapitals(children[i].name), names).empty()) return true;

		return false;
	}

	std::string LocalFolder::FindFor(const std::string& world, const std::string& gameFolder)
	{
		const int LEVELS = 5; // Worlds can have folders inside
		const std::vector<std::string> worlds(1, "WORLDS");
		const std::string game = ToCapitals(gameFolder + "_work\\Data");

		char full[MAX_PATH] = { 0 };
		if (!GetFullPathNameA(world.c_str(), MAX_PATH, full, NULL)) return "";

		// only inside the folder of the game, the engine opens nothing else
		const std::string root = ToCapitals(gameFolder);
		if (root.empty() || ToCapitals(full).compare(0, root.length(), root)) return "";

		std::string folder = ParentFolder(full);
		bool insideWorlds = false;

		for (int level = 0; level < LEVELS && folder.length() >= gameFolder.length(); level++) // not the folder of the game itself
		{
			if (ToCapitals(folder) == game) return "";
			if ((level < 2 || insideWorlds) && HasResources(folder)) return folder;

			const std::string name = ToCapitals(folder.substr(folder.find_last_of('\\') + 1));

			insideWorlds = !FolderNames::Guess(name, worlds).empty();
			folder = ParentFolder(folder);
		}

		return "";
	}

	bool LocalFolder::Read(const std::string& folder, ModArchive& archive)
	{
		archive.path = folder;
		archive.name = folder;
		archive.time = 0;
		archive.packed = false;
		archive.folder = true;
		archive.files.clear();
		misspelled.clear();
		folders.clear();

		AddFolder(folder, "", archive, 0);
		return !archive.files.empty();
	}

	// "known" is the right path of the folder from _WORK\DATA
	void LocalFolder::AddFolder(const std::string& folder, const std::string& known, ModArchive& archive, int depth)
	{
		if (depth > MAX_DEPTH) return;
		if (!known.empty()) folders[known] = folder;

		const std::vector<Child> children = List(folder);
		std::vector<std::string> expected = FolderNames::ExpectedIn(known);
		std::set<std::string> right;

		// a folder with the right name leaves no place for a misspelled one
		for (size_t i = 0; i < children.size(); i++)
		{
			const auto place = std::find(expected.begin(), expected.end(), ToCapitals(children[i].name));

			if (!children[i].folder || place == expected.end()) continue;

			right.insert(*place);
			expected.erase(place);
		}

		for (size_t i = 0; i < children.size(); i++)
		{
			const std::string path = folder + "\\" + children[i].name;
			std::string name = ToCapitals(children[i].name);

			if (!children[i].folder)
			{
				if (known.empty()) continue;

				const ModFile file = { 0, 0, path };
				archive.files.insert(std::make_pair("\\_WORK\\DATA\\" + known + "\\" + name, file));
				continue;
			}

			if (!right.count(name))
			{
				const std::string guess = FolderNames::Guess(name, expected);

				if (!guess.empty())
				{
					misspelled.push_back(std::make_pair(path, guess));
					name = guess;
				}
				else if (known.empty()) continue; // something else which lies next to the resources
			}

			AddFolder(path, known.empty() ? name : known + "\\" + name, archive, depth + 1);
		}
	}
}
