// See LiveFiles.h

namespace GOTHIC_ENGINE {

	void LiveFiles::Loop()
	{
		if (theApp.g_bIsPlayingGame || theApp.isExit || !theApp.dataFilled || Grab.IsActive()) return;

		Collect();
		TakeNews();
		OfferScene();
		FollowMods();
		FollowArchives();
	}

	void LiveFiles::WorldIsOpened()
	{
		game.Start(mods.GetGameFolder() + "_work\\Data");
		local.Start(mods.GetLocalPlace(), true);
		waiting = SceneFiles();
		nextWorld = false;
		refusedSetting.clear();
	}

	bool LiveFiles::AreUnread()
	{
		Collect();
		TakeNews(true);
		return nextWorld || !waiting.IsEmpty();
	}

	void LiveFiles::Collect()
	{
		FolderWatch* const watches[] = { &game, &local };

		for (int i = 0; i < 2; i++)
		{
			const std::vector<std::string> files = watches[i]->Take(newFolders);

			if (files.empty()) continue;

			news.insert(files.begin(), files.end());
			lastNews = GetTickCount();
		}
	}

	static bool IsStillWritten(const std::string& file)
	{
		const HANDLE handle = CreateFileA(file.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

		if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle);

		return handle == INVALID_HANDLE_VALUE && GetLastError() == ERROR_SHARING_VIOLATION;
	}

	void LiveFiles::AddFilesOf(const std::string& folder, std::set<std::string>& files)
	{
		WIN32_FIND_DATAA found;
		const HANDLE search = FindFirstFileA((folder + "\\*").c_str(), &found);

		if (search == INVALID_HANDLE_VALUE) return;

		do
		{
			const std::string name = found.cFileName, path = folder + "\\" + name;

			if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) files.insert(path);
			else if (name != "." && name != ".." && !(found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) AddFilesOf(path, files);
		}
		while (FindNextFileA(search, &found));

		FindClose(search);
	}

	void LiveFiles::TakeNews(bool atOnce)
	{
		const DWORD QUIET = 1000; // several files are usually copied together
		const DWORD TOO_LONG = 15000; // somebody keeps a file open, the others should not wait for it

		const DWORD waited = GetTickCount() - lastNews;

		if (news.empty() || (waited < QUIET && !atOnce)) return;

		if (waited < TOO_LONG && !atOnce)
		{
			for (auto it = news.begin(); it != news.end(); ++it)
				if (IsStillWritten(*it)) return;
		}

		std::set<std::string> files, folders, moved;
		files.swap(news);
		folders.swap(newFolders);

		for (auto it = folders.begin(); it != folders.end(); ++it) AddFilesOf(*it, moved);

		bool localChanged = false, listsChanged = false, scriptsChanged = false;

		for (auto it = files.begin(); it != files.end(); ++it) localChanged = localChanged || (!compiledFiles.IsOwn(*it) && local.Contains(*it));

		if (localChanged)
		{
			const std::vector<std::string> changed = mods.ReadLocalAgain();

			scriptsChanged = HasScripts(changed);

			for (size_t i = 0; i < changed.size(); i++) waiting.Add(changed[i]);
		}

		// what is compiled there already is as good as in a folder which was there from the beginning
		for (auto it = moved.begin(); it != moved.end(); ++it)
		{
			files.erase(*it);
			if (!compiledFiles.IsOwn(*it)) waiting.Add(*it); // only the name counts there
		}

		for (auto it = files.begin(); it != files.end(); ++it)
		{
			if (compiledFiles.IsOwn(*it)) continue;

			const std::string path = mods.ToGamePath(*it);
			const DWORD attributes = GetFileAttributesA(it->c_str());

			if (path.empty() || (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY))) continue;

			if (attributes != INVALID_FILE_ATTRIBUTES)
			{
				compiledFiles.SourceChanged(path);
				ShowInLists(path);
				listsChanged = true;
			}

			waiting.Add(path);
			scriptsChanged = scriptsChanged || path.find("\\SCRIPTS\\") != std::string::npos;
		}

		nextWorld = nextWorld || scriptsChanged;

		if (!moved.empty()) ShowModsInLists(scriptsChanged);
		else if (listsChanged) (callVoidFunc)GetProcAddress(theApp.module, "SortVisuals")();
	}

	void LiveFiles::ShowInLists(const std::string& path) const
	{
		static const auto add = (callVoidFunc)GetProcAddress(theApp.module, "AddVisualToListWORK");

		Stack_PushString(zSTRING(path.c_str()));
		add();
	}

	// The question must not jump out over the program where the files are made
	bool LiveFiles::EditorInFront()
	{
		DWORD process = 0;

		GetWindowThreadProcessId(GetForegroundWindow(), &process);
		return process == GetCurrentProcessId();
	}

	bool LiveFiles::AskUser()
	{
		typedef int(*AskFunc)(void);
		static const auto ask = (AskFunc)GetProcAddress(theApp.module, "AskSceneRefresh");

		zinput->ClearKeyBuffer();
		const bool yes = ask() != 0;
		zinput->ClearKeyBuffer();
		return yes;
	}

	void LiveFiles::Refresh(const SceneFiles& files)
	{
		const int count = files.Refresh();

		PrintInfoWinMessage(zSTRING(GetLang("SCENE_REFRESHED")) + ": " + zSTRING(count));
	}

	void LiveFiles::OfferScene()
	{
		if (waiting.IsEmpty() || !EditorInFront()) return;

		const SceneFiles files = waiting;
		waiting = SceneFiles();

		if (!files.AreUsed()) return;

		if (AskUser()) Refresh(files);
		else nextWorld = true;
	}

	// The settings write the list at once, and several mods can be switched one after another
	void LiveFiles::FollowMods()
	{
		const DWORD PAUSE = 250, QUIET = 1500;
		const DWORD now = GetTickCount();

		if (now - lastLook < PAUSE) return;
		lastLook = now;

		const std::string setting = theApp.options.GetVal("modList").ToChar();

		if (setting != seenSetting)
		{
			seenSetting = setting;
			stableSince = now;
		}

		if (now - stableSince < QUIET || setting == refusedSetting || !mods.IsChanged(setting) || !theApp.IsAWorldLoaded() || !EditorInFront()) return;

		SwitchMods(setting);
	}

	void LiveFiles::SwitchMods(const std::string& setting)
	{
		const std::vector<std::string> changed = mods.Compare(setting);
		SceneFiles files;

		for (size_t i = 0; i < changed.size(); i++) files.Add(changed[i]);

		const bool used = files.AreUsed();

		if (used && !AskUser())
		{
			refusedSetting = setting; // it works with the next world, as before
			return;
		}

		mods.Switch(setting);
		ModSwitch::Force(); // the next world gets the scripts too
		if (used) Refresh(files);

		ShowModsInLists(HasScripts(changed));
	}

	// An archive which works can be packed anew. Its old list of files does not fit the new file any more, so it is read
	// again at once. Only the scene waits for the answer of the user
	void LiveFiles::FollowArchives()
	{
		const DWORD PAUSE = 1000, QUIET = 1500;
		const DWORD now = GetTickCount();

		if (now - lastArchiveLook < PAUSE) return;
		lastArchiveLook = now;

		const std::map<std::string, ULONGLONG> replaced = mods.GetReplaced();

		if (replaced != seenArchives)
		{
			seenArchives = replaced;
			archivesStableSince = now;
		}

		if (replaced.empty() || now - archivesStableSince < QUIET) return;

		for (auto it = replaced.begin(); it != replaced.end(); ++it)
			if (IsStillWritten(mods.GetGameFolder() + it->first)) return;

		ReadArchivesAgain();
	}

	void LiveFiles::ReadArchivesAgain()
	{
		const std::string setting = mods.GetSetting();
		const std::vector<std::string> changed = mods.Compare(setting);

		mods.Switch(setting);
		ModSwitch::Force();

		for (size_t i = 0; i < changed.size(); i++) waiting.Add(changed[i]); // see OfferScene

		ShowModsInLists(HasScripts(changed));
	}

	bool LiveFiles::HasScripts(const std::vector<std::string>& files)
	{
		for (size_t i = 0; i < files.size(); i++)
			if (files[i].find("\\SCRIPTS\\") != std::string::npos) return true;

		return false;
	}

	void LiveFiles::ShowModsInLists(bool scriptsChanged)
	{
		(callVoidFunc)GetProcAddress(theApp.module, "ClearVisualsList")();
		objectLists.CreateVisualsList();
		mods.Report();

		if (scriptsChanged) PrintInfoWinMessage(GetLang("MODS_SCRIPTS_LATER"), "#FF0000");
	}
}
