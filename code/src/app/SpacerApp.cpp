// The editor: start values, common state

namespace GOTHIC_ENGINE {

	SpacerApp::SpacerApp()
	{
		
		this->pickedVob = NULL;
		this->dataFilled = false;
		this->mouseClicksBlockedTime = 0;
		this->hideWindows = false;
		this->hideWindowsForce = false;
		this->isExit = false;
		this->g_bIsPlayingGame = false;
		this->pluginsChecked = false;
		this->foundBadVisualNoExist = false;

		this->zSpyActive = false;
		this->zSpyLevel = 5;
		this->spacerWasInit = false;
		this->filterMatWindowActive = false;
		this->cameraMoveWithVobActive = false;
		this->holdTime = false;

		this->rotMod = zMH_VIEW;

		this->spcOpt.Init("orbisneu.ini", true);
		
		this->restorator.Init();

#if ENGINE == Engine_G1
		this->mouseWheelKeyCodeG1 = 0;
#endif

		this->isNewBalanceMod = false;
	}


	bool SpacerApp::GameFocused()
	{
		if (rendererMenu.BlocksInput()) return false;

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
		vobGroup.Clear();
		vobHiding.Clear();
		groupEdit.Forget();
		selectBox.Cancel();
		bboxDecals.sidesInit = false;

		if (g_bIsPlayingGame)
		{
			Play.Stop();
		}
		
		matrixUpdate.ResetMatrixUpdate();

		dx11View.RemoveAmbientLight();

		debug.CleanLines();

		worldChanges.ResetReminder();

		worldChanges.Set(false);

		visualCatalog.Reset();
		vobHierarchy.Reset();

		pickedVob = NULL;
		waynetEditor.pickedWaypoint2nd = NULL;
		foundBadVisualNoExist = false;

		waynetEditor.pickedWaypoint = NULL;
		waynetEditor.selectedWaypointForNet = NULL;
		vobProperties.current_object = NULL;
		
		mobSlots.Remove();
		bboxDecals.Reset();

		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			SetSelectedTool(TM_TRANSLATE);
		}

		helperVobs.Reset();
		bboxEditor.Reset();

		AddVobToRender("", false);


		if (IsAWorldLoaded())
		{
			pfxManager.RemovePFX();
			if (ogame->GetWorld()) ogame->GetWorld()->DisposeWorld();
		}


		if (overlay.viewInfo)
		{
			overlay.viewInfo->ClrPrintwin();
		}

		if (zmusic) zmusic->Stop();
		if (zsound) zsound->StopAllSounds();
		zinput->ClearKeyBuffer();
		mm.CleanSelection();
		mm.pMaterialsMap.Clear();
		mm.UV_FindErrors_ClearAll();

		worldFiles.Reset();
		respawnView.Clear();
		camMan.Reset();
		itemsLocator.Reset();
		restorator.Reset();
		history.Clear();
		nograss.Clear();

		mf.Reset();

		//autosave timer reset
		mainTimer[TIMER_ID_AUTOSAVE].ResetTime();
		worldChanges.ResetAutoSave();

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

	void SpacerApp::ToggleNoGrass()
	{
		nograss.hideActive = !nograss.hideActive;
		nograss.SetPercentFromSettings(true);
	}
}
