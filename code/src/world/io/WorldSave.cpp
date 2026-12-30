// Saving of the world and of its mesh

namespace GOTHIC_ENGINE {

	void WorldFiles::SaveFile(zSTRING worldName, int type)
	{
		worldChanges.ResetReminder();
		worldChanges.Set(false);

		theApp.nograss.PrepareObjectsSaveGame();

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

		theApp.nograss.RestoreObjectsSaveGame();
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


	void WorldFiles::HandleUpperCase()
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


	void WorldFiles::HandleWorldBeforeSave()
	{
		mm.CleanSelection();
		if (ogame->GetCamera()->connectedVob && ogame->GetCamera()->connectedVob->GetHomeWorld())
			ogame->GetCamera()->connectedVob->GetHomeWorld()->RemoveVob(ogame->GetCamera()->connectedVob);

		
		if (theApp.options.GetIntVal("bHandleNamesUpperCase") && !theApp.options.GetIntVal("checkBoxDisableUpper"))
		{
			HandleUpperCase();
		}

		if (theApp.options.GetIntVal("checkBoxAutoRemoveAllVisuals"))
		{
			RemoveBadLevelCompoVisual();
		}

		
		treeIsReady = false;

		
	}

	void WorldFiles::HandleWorldAfterSave()
	{
		ogame->CloseSavescreen();
		ogame->GetWorld()->AddVob(ogame->GetCamera()->connectedVob);



		if (auto pVob = theApp.GetSelectedVob())
		{
			vobProperties.SelectObject(pVob);
			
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
		objectLists.RebuiltWaypoints();


		//entry
		treeIsReady = true;
	}

	void WorldFiles::SaveWorld(zSTRING worldName, int type, int polysSort)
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

	void WorldFiles::ExportWorldMesh(zSTRING worldNameFile) {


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
}
