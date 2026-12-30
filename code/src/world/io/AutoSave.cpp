// Saves the world from time to time into the folder "autosave", ten files in turn

namespace GOTHIC_ENGINE {

	void WorldChanges::AutoSaveLoop()
	{
		if (mainTimer[TIMER_ID_AUTOSAVE].Await(1000))
		{ 
			int timeAutoSaveWhen = theApp.options.GetIntVal("autoSaveZenTime") * 60;
			bool save = theApp.options.GetIntVal("checkBoxAutoSave");

			// 1-60 minutes range
			zClamp(timeAutoSaveWhen, 1 * 60, 60 * 60);


			if (save && !theApp.g_bIsPlayingGame)
			{
				autoSaveTimer += 1;

				//print.PrintGreen(Z timerAutoSave + "/" + Z timeAutoSaveWhen, 1);

				// showing the saving message beforehand (3 seconds)

				if (autoSaveTimer == timeAutoSaveWhen - 3 && CanDoAutoSaveWorld())
				{
					if (madeAfterAutoSave)
					{
						print.PrintGreen(GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD"), 7);
						PrintInfoWinMessage("[>>] " + GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD"));
					}
					else
					{
						PrintInfoWinMessage("[>>] " + GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD_REJECT"));
						autoSaveTimer = 0;
					}
					
				}

				if (autoSaveTimer >= timeAutoSaveWhen)
				{
					autoSaveTimer = 0;

					AutoSave();
				}
			}
		}
	}

	void WorldChanges::AutoSave()
	{
		oCWorld* world = ogame->GetGameWorld();
		
		if (!CanDoAutoSaveWorld())
		{
			return;
		}

		Progress progress("PROGRESS_SAVE_WORLD");
		Progress::ExpectObjects(world->globalVobTree.CountNodes());

		madeAfterAutoSave = false;

		// Next slot (0-indexed, wrap 0..9)
		int slot    = theApp.options.GetIntVal("autoSaveSlot");
		int newSlot = (slot + 1) % 10;

		// Timestamp string e.g. "2026-04-12_14-30-00"
		time_t t = time(nullptr);
		struct tm lt;
		localtime_s(&lt, &t);
		char ts[32];
		strftime(ts, sizeof(ts), "%Y-%m-%d_%H-%M-%S", &lt);

		// Base world name: "WORLD" from e.g. "WORLD.ZEN"
		zSTRING wfile = world->GetWorldName();
		wfile.Replace(".ZEN", "");

		// Save like a normal save — flat filename in DIR_WORLD, then move to autosave subdir
		char tempName[MAX_PATH];
		sprintf_s(tempName, sizeof(tempName),
			"%s_AS_%02d_%s.ZEN", wfile.ToChar(), newSlot + 1, ts);

		zoptions->ChangeDir(DIR_WORLD);
		worldFiles.HandleWorldBeforeSave();

		// Temporarily save — reuse the engine's proven save path
		theApp.nograss.PrepareObjectsSaveGame();
		ogame->SaveWorld(zSTRING(tempName), zCWorld::zWLD_SAVE_EDITOR_COMPILED, false, false);
		theApp.nograss.RestoreObjectsSaveGame();

		worldFiles.HandleWorldAfterSave();


		// =======================================================================

		// Now move the file into autosave subdir using Win32 API

		// Absolute path for Gothic root folder
		zSTRING rootDir = zoptions->GetDirString(DIR_ROOT);

		// Absolute path for Gothic worlds folder
		zSTRING worldsDirAbs = rootDir + zoptions->GetDirString(DIR_WORLD);

		// Absolute path for a new autosave folder
		zSTRING autosaveDir = rootDir + "\\autosave";

		/*
		cmd << "DIR_ROOT: " << zoptions->GetDirString(DIR_ROOT) << endl;
		cmd << "worldsDirAbs: " << worldsDirAbs << endl;
		cmd << "autosaveDir: " << autosaveDir << endl;
		*/

		CreateDirectoryA(autosaveDir.ToChar(), NULL);

		// Delete previous file in this slot
		char oldPattern[MAX_PATH];
		sprintf_s(oldPattern, sizeof(oldPattern),
			"%s\\%s_AS_%02d_*.ZEN", autosaveDir.ToChar(), wfile.ToChar(), newSlot + 1);


		WIN32_FIND_DATAA fd;
		HANDLE hFind = FindFirstFileA(oldPattern, &fd);
		if (hFind != INVALID_HANDLE_VALUE)
		{
			do {
				char oldPath[MAX_PATH];
				sprintf_s(oldPath, sizeof(oldPath), "%s\\%s", autosaveDir.ToChar(), fd.cFileName);
				DeleteFileA(oldPath);
			} while (FindNextFileA(hFind, &fd));
			FindClose(hFind);
		}

		

		// Move temp file → autosave dir
		zSTRING srcPath = worldsDirAbs + tempName; // worldsDirAbs already contains slash

		zSTRING dstPath = autosaveDir + "\\" + tempName;


		//cmd << "SRC: " << srcPath << endl;
		//cmd << "DST: " << dstPath << endl;

		MoveFileA(srcPath.ToChar(), dstPath.ToChar());

		// Persist updated slot index
		theApp.options.SetIntVal("autoSaveSlot", newSlot);
		theApp.options.Save();

		// On-screen confirmation — replace previous autosave msg, show for 30s
		static int s_lastAutoSaveMsgId = -1;
		print.RemoveById(s_lastAutoSaveMsgId);
		CString msg = CString("[AUTOSAVE]: Slot ") + CString(newSlot + 1) + CString(": ") + CString(ts);
		s_lastAutoSaveMsgId = print.PrintGreenTracked(msg, 16);

		cmd << msg << " | PATH: " << dstPath << endl;

		PrintInfoWinMessage(GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD") + " | " + dstPath.ToChar());

		// check not save time reset
		timeNotSaved = 0;
	}
}
