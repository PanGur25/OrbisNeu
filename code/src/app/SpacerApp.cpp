// The editor: start values, common state

namespace GOTHIC_ENGINE {

	SpacerApp::SpacerApp()
	{
		
		this->pickedVob = NULL;
		this->pickedVobBBoxMode = false;
		this->pickMenuHoverVob = NULL;
		this->dynLightCompile = false;
		this->levelReady = false;
		this->dataFilled = false;
		this->pickedWaypoint = NULL;
		this->pickedWaypoint2nd = NULL;
		this->current_object = NULL;
		this->selectedWaypointForNet = NULL;
		this->mouseClicksBlockedTime = 0;
		this->isMerged = false;
		this->isMergingMeshNow = false;
		this->isLoadingMeshNow = false;
		this->isMesh = false;
		this->hideWindows = false;
		this->hideWindowsForce = false;
		this->treeToCopy = NULL;
		this->moverVob = NULL;
		this->triggerVob = NULL;
		this->triggerBaseVob = NULL;
		this->m_kf_pos = 0;
		this->event_sourcevob = NULL;
		this->isExit = false;
		this->selectedWpForCreateIsBlocked = false;
		this->g_bIsPlayingGame = false;
		this->g_bInsertNPCs = false;
		this->nextInsertBlocked = false;
		this->currentVobRender = NULL;
		this->selectNextVob = true;
		this->turnWpMode = TurnWpMode::NONE;
		this->isVobParentChange = false;
		this->firstZenLoad = false;
		this->currenItemRender = NULL;
		this->search.cur_vob = NULL;
		this->search.cur_vob_convert = NULL;
		this->search.lastFoundCount = 0;
		this->vobListSelectedIndex = 0;
		this->firstTimeZenSaved = false;
		this->pluginsChecked = false;
		this->isNextCopyVobInsertNear = false;
		this->showRespawnOnVobs = false;
		this->showRespawnOnVobsRadius = 7500;
		this->nextInsertionIsTempPfx = false;
		this->bDebugSpacerLoadMesh = false;
		this->globalParent = NULL;
		this->isBboxChangeMod = false;
		this->foundBadVisualNoExist = false;

		this->floorVob = NULL;
		this->s_pLightSphereMesh = NULL;
		this->vobLightSelected = NULL;

		this->bboxMinsVob = NULL;
		this->bboxMaxsVob = NULL;

		this->zSpyActive = false;
		this->zSpyLevel = 5;
		this->spacerWasInit = false;
		this->filterMatWindowActive = false;
		this->showScreenInfo = true;
		this->cameraMoveWithVobActive = false;
		this->wasCopiedPressed = false;
		this->showVobVisualInfo = false;
		this->holdTime = false;
		this->showAfterWorldCompileMessage = false;
		this->vobListVisualActive = false;

		this->rotMod = zMH_VIEW;

		this->spcOpt.Init("orbisneu.ini", true);
		
		this->restorator.Init();



		
		this->renameOptions.startNumber = 0;
		this->renameOptions.type = 1;
		this->mouseWheelKeyCodeG1 = 0;

		//help vobs
		for (int i = 0; i < 6; i++)
		{
			sides[i] = NULL;
		}

		this->isNewBalanceMod = false;

		this->pLightDx11 = NULL;

		this->timeNotSaved = 0;
		this->timerAutoSave = 0;
		this->changesWereMade = false;
		this->changesAfterAutoSaveWereMade = false;
		this->groupVobRemoval = false;
		this->groupVobRemovalCount = 0;

		updateMatrix.ResetMatrixUpdate();
		

		this->spawnHour = this->spawnMinute = 0;
	}


	void SpacerApp::SetExportsFuncs()
	{
		this->exports.toggleUIElement = (callInt2Func)GetProcAddress(module, "Export_ToggleUIElement");
		this->exports.getShaString = (callVoidFunc)GetProcAddress(module, "Export_GetSha256");
		this->exports.Fill_MatFilter_Filters = (callVoidFunc)GetProcAddress(module, "Fill_MatFilter_Filters");
		this->exports.Clear_MatFilter_Filters = (callVoidFunc)GetProcAddress(module, "Clear_MatFilter_Filters");
		this->exports.AddMatByMatFilterName = (callVoidFunc)GetProcAddress(module, "AddMatByMatFilterName");
		this->exports.MatFilter_SelectFilterByIndex = (callVoidFunc)GetProcAddress(module, "MatFilter_SelectFilterByIndex");
		this->exports.MatFilter_SelectMaterialByAddr = (callVoidFunc)GetProcAddress(module, "MatFilter_SelectMaterialByAddr");
		this->exports.MatFilter_ToggleWindow = (callVoidFunc)GetProcAddress(module, "MatFilter_ToggleWindow");
		this->exports.MatFilter_SetTextureColor = (callVoidFunc)GetProcAddress(module, "MatFilter_SetTextureColor");
		this->exports.MatFilter_SendTexture = (callVoidFunc)GetProcAddress(module, "MatFilter_SendTexture");
		this->exports.MatFilter_UpdateTextureSize = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureSize");
		this->exports.MatFilter_Clear = (callVoidFunc)GetProcAddress(module, "MatFilter_Clear");
		this->exports.MatFilter_UpdateTextureBit = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureBit");
		this->exports.MatFilter_UpdateTextureAlphaInfo = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureAlphaInfo");
		this->exports.MatFilter_OnCreateNewMat = (callVoidFunc)GetProcAddress(module, "MatFilter_OnCreateNewMat");
		this->exports.MatFilter_AddMatInSearchByName = (callVoidFunc)GetProcAddress(module, "MatFilter_AddMatInSearchByName");
		this->exports.MatFilter_AddCurrentFilterIndexToSave = (callVoidFunc)GetProcAddress(module, "MatFilter_AddCurrentFilterIndexToSave");
		this->exports.MatFilter_SetEmptyTexture = (callVoidFunc)GetProcAddress(module, "MatFilter_SetEmptyTexture");
		this->exports.MatFilter_SetTextureBigDontRender = (callVoidFunc)GetProcAddress(module, "MatFilter_SetTextureBigDontRender");

		
		
	}

	bool SpacerApp::GameFocused()
	{
		if (GetForegroundWindow() == hWndApp || GetForegroundWindow() == theApp.mainWin)
		{
			return true;
		}

		return false;
	}

	void SpacerApp::ToggleWindowsVisible()
	{
		hideWindows = !hideWindows;
		hideWindowsForce = hideWindows;
		hideWindows ? (voidFuncPointer)GetProcAddress(theApp.module, "HideWindows")() : (voidFuncPointer)GetProcAddress(theApp.module, "ShowWindows")();
	}

	void SpacerApp::SetHoldTime(int enabled)
	{
		holdTime = enabled;
	}

	zCWorld* SpacerApp::GetWorld(zBOOL getEmptyWorldToo)
	{
		if (!ogame)				return 0;

		zCWorld* world = (zCWorld*)(ogame->GetWorld());

		if (getEmptyWorldToo || world->globalVobTree.GetFirstChild() != 0) return world;

		return 0;
	}

	bool SpacerApp::IsAWorldLoaded()
	{
		zCWorld* world = GetWorld(TRUE);
		return (world && world->globalVobTree.GetFirstChild() != 0);
	}

	void SpacerApp::Reset()
	{
		Selector.Reset();
		sidesInit = false;

		if (g_bIsPlayingGame)
		{
			Play.Stop();
		}
		
		updateMatrix.ResetMatrixUpdate();

		RenderDX11_RemoveAmbientLight();

		debug.CleanLines();

		timeNotSaved = 0;

		SetChangesWereMade(false);

		compareDynList.DeleteList();
		compareVobsAll.DeleteList();
		theApp.compareCatalogVisualsMap.clear();


		pickedVob = NULL;
		vobToCopy = NULL;
		globalParent = NULL;
		pickedWaypoint2nd = NULL;
		foundBadVisualNoExist = false;

		pickedWaypoint = NULL;
		selectedWaypointForNet = NULL;
		currentVobRender = NULL;
		currenItemRender = NULL;

		current_object = NULL;
		treeToCopy = NULL;
		
		RemoveMobInterHelpVobs();
		ClearBboxDecalReset();

		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			SetSelectedTool(TM_TRANSLATE);
		}

		
		if (theApp.floorVob)
		{
			ogame->GetWorld()->RemoveVob(theApp.floorVob);
			zRELEASE(theApp.floorVob);
			theApp.floorVob = NULL;
		}

		if (bboxMaxsVob)
		{
			ogame->GetWorld()->RemoveVob(bboxMaxsVob);
			zRELEASE(bboxMaxsVob);
			bboxMaxsVob = NULL;
		}
		
		if (bboxMinsVob)
		{
			ogame->GetWorld()->RemoveVob(bboxMinsVob);
			zRELEASE(bboxMinsVob);
			bboxMinsVob = NULL;
		}

		useSortPolys = true;

		AddVobToRender("", false);


		//ClearLeakPolys();

		if (IsAWorldLoaded())
		{
			pfxManager.RemovePFX();
			if (ogame->GetWorld()) ogame->GetWorld()->DisposeWorld();
		}


		if (viewInfo)
		{
			viewInfo->ClrPrintwin();
		}

		if (zmusic) zmusic->Stop();
		if (zsound) zsound->StopAllSounds();
		zinput->ClearKeyBuffer();
		mm.CleanSelection();
		mm.pMaterialsMap.Clear();
		mm.UV_FindErrors_ClearAll();

		isMerged = false;
		isMesh = false;
		levelReady = false;
		treeIsReady = false;
		firstTimeZenSaved = false;
		showAfterWorldCompileMessage = false;
		theApp.ClearRespList();
		globalParent = NULL;
		camMan.Reset();
		itemsLocator.Reset();
		restorator.Reset();
		nograss.Clear();

		mf.Reset();

		//autosave timer reset
		mainTimer[TIMER_ID_AUTOSAVE].ResetTime();
		timerAutoSave = 0;

		(callVoidFunc)GetProcAddress(theApp.module, "ClearAllEntries")();

		if (ogame->GetWorld() && ogame->GetWorld()->GetBspTree())
		{
			//ogame->GetWorld()->GetBspTree()->m_bRenderedFirstTime = TRUE;
			//MessageBox(0, "First", 0, 0);
		}

		if (auto sym = parser->GetSymbol("RX_IsSpacetNet"))
		{
			parser->SetScriptInt("RX_IsSpacetNet", 1);
		}
	}

	void SpacerApp::CallUIAction(OrbisNeuInterfaceAction action)
	{
		static auto callUIFunc = (callIntFunc)GetProcAddress(theApp.module, "CallUIAction");

		callUIFunc((int)action);
	}

	void SpacerApp::BlockMouseClick(int time)
	{
		mouseClicksBlockedTime = time;
	}

	bool SpacerApp::IsClicksBlocked()
	{
		return mouseClicksBlockedTime > 0;
	}

	void SpacerApp::PlayMusic(CString name)
	{
		zmusic->Stop();
		zmusic->PlayThemeByScript(name, 0, NULL);
	}

	void SpacerApp::AddVobToFavorite(zCVob* pVob)
	{
		if (pVob)
		{
			Stack_PushUInt((uint)pVob);
			(callUIntFunc)GetProcAddress(theApp.module, "AddVobToFastList")();
		}
	}

	void SpacerApp::SetChangesWereMade(bool value)
	{
		changesAfterAutoSaveWereMade = value;

		if (changesWereMade == value)
		{
			return;
		}

		changesWereMade = value;

		if (value)
		{
			PrintInfoWinMessage(GetLang("COMMON_CHANGES_WERE_MADE"), "#FF0000");
		}
	}
	
	bool SpacerApp::GetChangesWereMade()
	{
		return changesWereMade;
	}

	void SpacerApp::ToggleNoGrass()
	{
		nograss.hideActive = !nograss.hideActive;
		nograss.SetPercentFromSettings(true);
	}
}
