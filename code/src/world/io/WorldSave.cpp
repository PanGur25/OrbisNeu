// Saving of the world and of its mesh

namespace GOTHIC_ENGINE {

	void SpacerApp::SaveFile(zSTRING worldName, int type)
	{
		timeNotSaved = 0;
		SetChangesWereMade(false);

		nograss.PrepareObjectsSaveGame();

		switch (type)
		{
		case SAVE_ZEN:
			ogame->OpenSavescreen(FALSE);
			ogame->SaveWorld(worldName, zCWorld::zWLD_SAVE_EDITOR_COMPILED, false, false); // mesh, ascii

			break;
		case SAVE_ZEN_UC:
			ogame->OpenSavescreen(FALSE);
			ogame->SaveWorld(worldName, zCWorld::zWLD_SAVE_EDITOR_UNCOMPILED, false, false); // mesh, ascii

			break;
		case SAVE_ZEN_BIN:
			ogame->OpenSavescreen(FALSE);
			ogame->SaveWorld(worldName, zCWorld::zWLD_SAVE_EDITOR_COMPILED, false, true); // noMesh, Binary
			break;
		}

		nograss.RestoreObjectsSaveGame();
	}

	// fixed visuals of certain vobs while saving zen
	void callBackVob(zCVob* vob)
	{
		static const zSTRING INVISIBLE_FILEPREFIX = "INVISIBLE_";

		if (vob && vob->GetVisual())
		{
			zSTRING visualName = vob->GetVisual()->GetVisualName();
			visualName.Upper();
			if (
				dynamic_cast< zCVobLight*		>	(vob) ||
				dynamic_cast< zCZone*			>	(vob) ||
				dynamic_cast< zCVobSpot*		>	(vob) ||
				dynamic_cast< zCVobStartpoint*	>	(vob) ||
				dynamic_cast< zCVobWaypoint*	>	(vob) ||
				dynamic_cast< zCCSCamera*		>	(vob) ||
				dynamic_cast< zCCamTrj_KeyFrame*>	(vob) ||
				//dynamic_cast< zCVobScreenFX*	>	(vob) ||
				//dynamic_cast< zCPFXControler*	>	(vob) ||
				(visualName.Search(INVISIBLE_FILEPREFIX, 1) >= 0) ||
				(visualName.Search("VOBBOX", 1) >= 0)
				)
			{
				cmd << Col16(CMD_RED) << "Fix visual for: " << GetVobName(vob) << endl;
				vob->SetVisual(0);
				vob->SetShowVisual(FALSE);
			};

		}
	}

	void GetTreeChild(zCTree<zCVob>* node, void(*callBackVob)(zCVob*))
	{
		zCVob* vob = node->GetData();

		callBackVob(vob);

		node = node->GetFirstChild();

		while (node != NULL)
		{
			GetTreeChild(node, callBackVob);
			node = node->GetNextChild();
		}
	}


	void SpacerApp::HandleUpperCase()
	{
		cmd << "Handle vobs UPPER case..." << endl;

		// UPPER CASE for some fields
		zCArray<zCVob*> activeVobList;

		ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, activeVobList, 0);

		int count = activeVobList.GetNumInList();

		for (int i = 0; i < count; i++)
		{
			zCVob* vob = activeVobList.GetSafe(i);

			if (vob)
			{
				if (IsSpacerVob(vob))
				{
					continue;
				}

				if (auto pBadVob = vob->CastTo<zCVobLevelCompo>())
				{
					continue;
				}

				vob->objectName = vob->objectName.Upper();

				if (auto pMobInter = vob->CastTo<oCMobInter>())
				{
					pMobInter->useWithItem = pMobInter->useWithItem.Upper();
					pMobInter->onStateFuncName = pMobInter->onStateFuncName.Upper();
					pMobInter->conditionFunc = pMobInter->conditionFunc.Upper();
					pMobInter->triggerTarget = pMobInter->triggerTarget.Upper();
				}

				if (auto pMobContainer = vob->CastTo<oCMobContainer>())
				{
					pMobContainer->contains = pMobContainer->contains.Upper();
					pMobContainer->pickLockStr = pMobContainer->pickLockStr.Upper();
					pMobContainer->keyInstance = pMobContainer->keyInstance.Upper();
				}

				if (auto pTrigger = vob->CastTo<zCTrigger>())
				{
					pTrigger->triggerTarget = pTrigger->triggerTarget.Upper();
				}


				if (auto pTriggerScript = vob->CastTo<oCTriggerScript>())
				{
					pTriggerScript->scriptFunc = pTriggerScript->scriptFunc.Upper();
				}
			}
		}

		activeVobList.DeleteList();
		//// UPPER CASE END
	}


	void SpacerApp::HandleWorldBeforeSave()
	{
		mm.CleanSelection();
		if (ogame->GetCamera()->connectedVob && ogame->GetCamera()->connectedVob->GetHomeWorld())
			ogame->GetCamera()->connectedVob->GetHomeWorld()->RemoveVob(ogame->GetCamera()->connectedVob);

		
		if (theApp.options.GetIntVal("bHandleNamesUpperCase") && !theApp.options.GetIntVal("checkBoxDisableUpper"))
		{
			this->HandleUpperCase();
		}

		if (theApp.options.GetIntVal("checkBoxAutoRemoveAllVisuals"))
		{
			this->RemoveBadLevelCompoVisual();
		}

		
		treeIsReady = false;

		
	}

	void SpacerApp::HandleWorldAfterSave()
	{
		ogame->CloseSavescreen();
		ogame->GetWorld()->AddVob(ogame->GetCamera()->connectedVob);



		if (auto pVob = GetSelectedVob())
		{
			SelectObject(pVob);
			
			auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "SelectNode");
			onSelect((uint32)pVob);
			
		}
		/*
		zCListSort<zCVob>* mobNode = ogame->GetGameWorld()->GetVobList()->GetNextInList();
		oCMobFire* mob = NULL;
		while (mobNode) {
		mob = zDYNAMIC_CAST<oCMobFire>(mobNode->GetData());
		mobNode = mobNode->GetNextInList();
		if (mob) mob->PostSave();
		}
		*/

		//std::cout << "Union: BuildTree..." << std::endl;
		RebuiltWaypoints();


		//entry
		treeIsReady = true;
	}

	void SpacerApp::SaveWorld(zSTRING worldName, int type, int polysSort)
	{
		if (!ogame->GetWorld() || !ogame->world->globalVobTree.GetFirstChild())
		{
			return;
		}

		Progress progress("PROGRESS_SAVE_WORLD");
		Progress::ExpectObjects(ogame->GetWorld()->globalVobTree.CountNodes());

		useSortPolys = polysSort;
		//cmd << "Polys: " << useSortPolys << endl;

		//std::cout << "S1: " << zSTRING(ogame->GetWorld()->globalVobTree.CountNodes() - 1) << std::endl;

		HandleWorldBeforeSave();


		zCWorld* world = ogame->GetWorld();

		if (world && !world->IsCompiled())
		{
			Message::Box("no compiled!");
			return;
		}
		else
		{
			//WorldAfterLoad();
		}


		if (ogame->GetWorld() && ogame->GetWorld()->compiled)
		{
			//ogame->GetWorld()->bspTree.mesh->ArraysToLists();
			//ogame->GetWorld()->bspTree.mesh->UnshareFeatures();
		}

		globalTimeDebug.Start();

		zoptions->ChangeDir(DIR_WORLD);

		//std::cout << "S2: " << zSTRING(ogame->GetWorld()->globalVobTree.CountNodes() - 1) << std::endl;
		SaveFile(worldName, type);
		openedWorld = worldName.ToChar();
		openedType = type == SAVE_ZEN_UC ? 2 : 1; // see LoadGame_Patch
		//std::cout << "S3: " << zSTRING(ogame->GetWorld()->globalVobTree.CountNodes() - 1) << std::endl;

		HandleWorldAfterSave();

		//std::cout << "S4: " << zSTRING(ogame->GetWorld()->globalVobTree.CountNodes() - 1) << std::endl;
		globalTimeDebug.Stop();
	}

	void SpacerApp::ExportWorldMesh(zSTRING worldNameFile) {


		zoptions->ChangeDir(DIR_MESHES);
		//cmd << "Try save mesh: " << worldNameFile << endl;

		oCWorld* world = ogame->GetGameWorld();
		zCBspTree& bspTree = world->bspTree;
		zCMesh* mesh = bspTree.mesh;
		zSTRING worldName = world->GetWorldFilename().GetWord("\\", -1);
		worldName.Replace(".ZEN", ".MSH");
		
		//cmd << "Try save mesh (2): " << worldNameFile << endl;

		zCFileBIN file;
		file.BinCreate(worldNameFile);
		bspTree.mesh->CreateListsFromArrays(); // !
		mesh->SaveMSH(file);
		file.BinClose();

	}

	void SpacerApp::DoAutoSave()
	{
		oCWorld* world = ogame->GetGameWorld();
		
		if (!CanDoAutoSaveWorld())
		{
			return;
		}

		Progress progress("PROGRESS_SAVE_WORLD");
		Progress::ExpectObjects(world->globalVobTree.CountNodes());

		changesAfterAutoSaveWereMade = false;

		// Next slot (0-indexed, wrap 0..9)
		int slot    = options.GetIntVal("autoSaveSlot");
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
		HandleWorldBeforeSave();

		// Temporarily save — reuse the engine's proven save path
		nograss.PrepareObjectsSaveGame();
		ogame->SaveWorld(zSTRING(tempName), zCWorld::zWLD_SAVE_EDITOR_COMPILED, false, false);
		nograss.RestoreObjectsSaveGame();

		HandleWorldAfterSave();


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
		options.SetIntVal("autoSaveSlot", newSlot);
		options.Save();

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
