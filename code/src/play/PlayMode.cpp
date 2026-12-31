// Start, end and keys of the game inside the editor

namespace GOTHIC_ENGINE {

	void CreateHeroForPlugins()
	{
		if (player || !theApp.options.GetIntVal("bAddPlayerForPlugins")) return;

		cmd << "Player pointer init" << endl;

		oCNpc::player = (oCNpc*)ogame->GetGameWorld()->CreateVob(zVOB_TYPE_NSC, parser->GetIndex("PC_HERO"));
		player->dontWriteIntoArchive = true;
		player->SetSleeping(TRUE);
		player->SetPhysicsEnabled(FALSE);
		player->SetMovLock(TRUE);
		player->ai_disabled = true;
		player->GetModel();
		player->RemoveVobFromWorld();
		player->Disable();
	}

	static void ShowMainMenu(bool show)
	{
		static auto call = (callIntFunc)GetProcAddress(theApp.module, "ToggleMainMenuInterface");
		call(show);
	}

	// Nothing of the last game stays in the scripts and in the managers of the engine
	void PlayMode::ResetScripts()
	{
		parser->ResetGlobalVars();
		parser->SetInstance("SELF", NULL);
		parser->SetInstance("OTHER", NULL);
		parser->SetInstance("VICTIM", NULL);
		parser->SetInstance("ITEM", NULL);

		ogame->spawnman->ClearList();

		delete ogame->infoman;
		ogame->infoman = zNEW(oCInfoManager)(parser);

		oCLogManager::GetLogManager().Clear();

		delete ogame->newsman;
		ogame->newsman = zNEW(oCNewsManager());

		if (zsound) zsound->StopAllSounds();

		oCVisualFX::PreSaveGameProcessing(TRUE);
		oCVisualFX::PostSaveGameProcessing();
		oCVob::ClearDebugList();

		if (ogame->portalman) ogame->portalman->CleanUp();

		ogame->ClearObjectRoutineList();

		// mods can ask whether they run in the editor
		if (parser->GetSymbol("RX_IsSpacetNet")) parser->SetScriptInt("RX_IsSpacetNet", 1);
	}

	static bool HasStartupScript(const CString& world)
	{
		return parser->GetIndex(zSTRING("STARTUP_" + world)) != -1;
	}

	// The scripts know a world by the name of its file. A copy often has an addition: WORLD_01, WORLD_CRITICALSAVE_00.
	// Then the parts after "_" are dropped until the scripts know the name
	static CString FindScriptName(CString world)
	{
		std::string name = world.ToChar();

		while (!HasStartupScript(name.c_str()))
		{
			const size_t end = name.find_last_of('_');

			if (end == std::string::npos) return "";

			name.erase(end);
		}

		return name.c_str();
	}

	void PlayMode::RunScripts()
	{
		oCWorld* world = ogame->GetGameWorld();
		CString name = A world->worldName;

		oldWorldName = world->worldName;
		name = FindScriptName(name.Upper());

		if (name.IsEmpty()) print.PrintRed(GetLang("PLAY_NO_SCRIPT"), 8);
		else world->worldName = zSTRING(name);

		starting = true;
		ogame->CallScriptStartup();
		ogame->CallScriptInit();
		starting = false;

		ogame->InitNpcAttitudes();

		// they did not work while the world was loading, see zCTriggerWorldStart::PostLoad_Hook
		zCArray<zCVob*> starts;
		world->SearchVobListByClass(zCTriggerWorldStart::classDef, starts, NULL);

		for (int i = 0; i < starts.GetNumInList(); i++) starts[i]->OnTrigger(starts[i], starts[i]);
	}

	void PlayMode::CreateHero()
	{
		// the hero for plugins is asleep and stands outside the world, the game needs its own one
		oCNpc::player = (oCNpc*)ogame->GetGameWorld()->CreateVob(zVOB_TYPE_NSC, parser->GetIndex("PC_HERO"));

		player->showVisual = TRUE;
		player->dontWriteIntoArchive = TRUE;
		player->CompleteHeal();
	}

	// Instead of ogame->EnterWorld(oCNpc::player, TRUE, "EDITOR_CAMERA_VOB"), because of a hook of the DX11 renderer
	void PlayMode::EnterWorld()
	{
		ogame->SetupPlayers(player, "EDITOR_CAMERA_VOB");
		ogame->CamInit();
		ogame->GetCamera()->Activate(); // a plugin can draw rain or snow before the engine does it
		player->SetAsPlayer();

		if (player->GetAnictrl()) player->GetAnictrl()->SetFightAnis(player->GetWeaponMode());

		ogame->EnvironmentInit();
		ogame->UpdateScreenResolution(); // the places of subtitles and messages, the editor starts without this step
		ogame->NpcInit();

		player->GetModel()->SetRandAnisEnabled(FALSE);
		player->ai_disabled = FALSE;
		player->human_ai->PC_Turnings(1);
		player->human_ai->StopTurnAnis();
	}

	// Returns false if the world has no start point: then the hero stands at the camera
	bool PlayMode::PlaceHero(PlayFrom from, const zVEC3& cameraPos, const zVEC3& cameraDir)
	{
		zVEC3 pos = cameraPos;
		zVEC3 dir = cameraDir;
		zCArray<zCVob*> starts;

		if (from == PLAY_FROM_START)
		{
			ogame->GetGameWorld()->SearchVobListByClass(zCVobStartpoint::classDef, starts, NULL);

			if (starts.GetNumInList())
			{
				pos = starts[0]->GetPositionWorld();
				dir = starts[0]->GetAtVectorWorld();
			}
		}

		player->SetCollDet(FALSE);
		player->SetPositionWorld(pos);
		player->SetHeadingAtWorld(dir);
		player->SetCollDet(TRUE);
		ogame->GetCamera()->GetVob()->SetPositionWorld(pos);

		return from == PLAY_FROM_CAMERA || starts.GetNumInList() > 0;
	}

	void PlayMode::PutSelectionAway()
	{
		selected = theApp.GetSelectedVob();
		members = vobGroup.GetMembers();

		// this tool holds its vob, nothing else can be selected
		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			SetSelectedTool(TM_TRANSLATE);
			bboxEditor.isBboxChangeMod = 0;
			bboxEditor.PrepareBboxVobs(NULL);
		}

		theApp.SetSelectedVob(NULL);
		bboxDecals.Clear(); // the frames of the editor do it, and they stand still during the game
	}

	// The snapshot has brought all vobs of the editor back, so this one is there again
	void PlayMode::ReturnSelection()
	{
		if (selected && selected->GetHomeWorld() == ogame->GetWorld())
		{
			theApp.SetSelectedVob(selected, "PlayMode");
			if (!members.empty()) vobGroup.Select(members, selected);
		}

		selected = NULL;
		members.clear();
	}

	void PlayMode::Start(PlayFrom from)
	{
		if (theApp.g_bIsPlayingGame || !theApp.IsAWorldLoaded() || !ogame->GetWorld()->compiled) return;

		// the percents are the shares of the time in NewWorld
		Progress progress("PROGRESS_START_GAME");

		cmd << "*** ENTERING GAME MODE ***" << endl;

		editorCamera = ogame->GetCamera()->connectedVob;
		const zVEC3 cameraPos = editorCamera->GetPositionWorld();
		const zVEC3 cameraDir = editorCamera->GetAtVectorWorld();

		PutSelectionAway();
		dx11View.RemoveAmbientLight();

		snapshot.Take(ogame->GetGameWorld());
		snapshot.HideHelpers();
		Progress::Percent(45);
		worldWasChanged = worldChanges.AreMade();
		oldLight = playerLightInt;
		oldTestMode = ogame->game_testmode;
		ogame->GetTime(oldDay, oldHour, oldMinute);
		GetClipCursor(&oldClip);

		SetCollisionsFixForRayCast(false);
		ShowMainMenu(false);

		theApp.g_bIsPlayingGame = true;
		escapeHeld = true;
		heroWasBusy = false;
		ShowHelpers(false);
		ogame->game_testmode = FALSE;

		ResetScripts();
		oCNpc::SetNpcAIDisabled(FALSE);
		ogame->GetSpawnManager()->SetSpawningEnabled(TRUE);
		ogame->SetTime(0, 8, 0); // the morning when a new game begins

		CreateHero();
		EnterWorld();
		Progress::Percent(60);

		const bool placed = PlaceHero(from, cameraPos, cameraDir);

		RunScripts();
		Progress::Percent(95);
		rtnMan->RestartRoutines(); // people begin their day
		ogame->SetShowPlayerStatus(TRUE);

		windowsHidden = !theApp.hideWindows;
		if (windowsHidden) ShowWindows(false);

		while (ShowCursor(FALSE) >= 0);

		if (!placed) print.PrintRed(GetLang("PLAY_NO_START_POINT"), 8);

		print.PrintGreen(GetLang("PLAY_HOW_TO_LEAVE"), 5);
	}

	// The same as the buttons of the toolbar: the waynet, waypoints, freepoints and other helpers of the editor
	void PlayMode::ShowHelpers(bool show)
	{
		static const char* const names[] = { "showWaynet", "showHelpVobs" };

		for (int i = 0; i < 2; i++)
		{
			if (!show) oldHelpers[i] = theApp.options.GetIntVal(names[i]);

			theApp.options.SetIntVal(names[i], show ? oldHelpers[i] : FALSE);
		}

		theApp.options.Apply();
	}

	void PlayMode::RemovePeople()
	{
		oCWorld* world = ogame->GetGameWorld();
		std::vector<oCNpc*> people;

		for (auto node = world->voblist_npcs->GetNextInList(); node; node = node->GetNextInList())
		{
			if (node->GetData() && node->GetData() != player) people.push_back(node->GetData());
		}

		for (size_t i = 0; i < people.size(); i++)
		{
			people[i]->ClearPerceptionLists();
			people[i]->SetInteractMob(NULL);
			world->RemoveVob(people[i]);
		}
	}

	// The game made a camera of its own, the one of the editor waited in the world
	void PlayMode::ReturnCamera() const
	{
		// the AI of the camera must not keep the hero and the camera of the game: the next game would look through them
		if (zCAICamera* ai = ogame->GetCameraAI())
		{
			ai->SetVob(editorCamera); // looks at the hero once more, so the hero is taken away after it
			ai->ClearTargetList();
		}

		editorCamera->AddRef(); // CamInit takes the vob as its own one
		ogame->CamInit(editorCamera, ogame->GetCamera());
		editorCamera->SetAI(0);
		editorCamera->dontWriteIntoArchive = true;
		ogame->GetCamera()->Activate();
	}

	// Exit() only asks the dialogue to end: the engine would go on with it in the next frame, when its people are gone
	void PlayMode::EndDialogue()
	{
		oCInformationManager& info = oCInformationManager::GetInformationManager();

		if (info.HasFinished()) return;

		info.Exit();
		info.CameraStop();
		info.IsDone = TRUE;
		info.IsWaitingForEnd = FALSE;
		info.IsWaitingForScript = FALSE;
		info.IsWaitingForOpen = FALSE;
		info.IsWaitingForClose = FALSE;
		info.IsWaitingForSelection = FALSE;
		info.Npc = NULL;
		info.Player = NULL;
		info.Info = NULL;
	}

	// The bag, a chest, a trade. The list of the engine has the bags of all people, and most of them are closed
	std::vector<oCItemContainer*> PlayMode::OpenBags()
	{
		std::vector<oCItemContainer*> open;

		for (auto node = oCItemContainer::contList.GetNextInList(); node; node = node->GetNextInList())
		{
			if (node->GetData() && node->GetData()->IsOpen()) open.push_back(node->GetData());
		}

		return open;
	}

	// An open bag draws its items on, also when the hero is gone
	void PlayMode::CloseBags()
	{
		const std::vector<oCItemContainer*> open = OpenBags();

		for (size_t i = 0; i < open.size(); i++) open[i]->Close();

		if (player->inventory2.IsOpen()) player->CloseInventory();
	}

	void PlayMode::Stop()
	{
		if (!theApp.g_bIsPlayingGame) return;

		cmd << "*** LEAVING GAME MODE ***" << endl;

		if (Fly.IsActive()) Fly.Switch(false);

		const zMAT4 cameraTrafo = ogame->GetCamera()->connectedVob->trafoObjToWorld;

#if ENGINE >= Engine_G2
		ogame->m_bWorldEntered = false;
#endif
		EndDialogue();
		CloseBags();
		ogame->SetShowPlayerStatus(FALSE);

		ReturnCamera();
		RemovePeople();
		ResetScripts();

		player->SetInteractMob(NULL);
		player->showVisual = FALSE;
		ogame->RemovePlayerFromWorld();
		oCNpc::player = NULL; // the next game begins with a new hero
		CreateHeroForPlugins();

		oCNpc::SetNpcAIDisabled(TRUE);
		ogame->GetSpawnManager()->SetSpawningEnabled(FALSE);

		snapshot.Restore(ogame->GetGameWorld());
		editorCamera->SetTrafoObjToWorld(cameraTrafo); // the user goes on from the place where the game has ended

		ogame->GetGameWorld()->worldName = oldWorldName;
		ogame->SetTime(oldDay, oldHour, oldMinute);
		ogame->game_testmode = oldTestMode;
		ShowHelpers(true);
		SetCollisionsFixForRayCast(true);

		theApp.g_bIsPlayingGame = false;
		ReturnSelection();
		worldChanges.Set(worldWasChanged);

		playerLightInt = oldLight; // the game sets its own one, in caves it is not zero
#if ENGINE >= Engine_G2
		if (zCSkyControler::GetActiveSkyControler()) zCSkyControler::GetActiveSkyControler()->SetLightDirty();
#endif

		ShowCursor(TRUE);

		if (windowsHidden && theApp.hideWindows) ShowWindows(true);

		ClipCursor(&oldClip);
		ShowMainMenu(true);
	}

	void PlayMode::ShowWindows(bool show)
	{
		theApp.hideWindows = !show;
		(voidFuncPointer)GetProcAddress(theApp.module, show ? "ShowWindows" : "HideWindows")();
	}

	// A book, a letter or a map
	bool PlayMode::DocumentIsOpen()
	{
		oCDocumentManager& documents = oCDocumentManager::GetDocumentManager();

		return documents.ListDocuments && documents.ListDocuments->GetNextInList();
	}

	// Escape belongs to the game while the hero talks, reads or looks into a bag
	bool PlayMode::HeroIsBusy()
	{
		return !oCInformationManager::GetInformationManager().HasFinished() || !OpenBags().empty() || DocumentIsOpen();
	}

	// Escape goes to what is on the screen first: a scene or a line of a dialogue is skipped, a book, a map or a bag is closed.
	// The engine skips lines in CGameManager::HandleEvent, which is empty in the editor, and does not close books on Escape at all
	bool PlayMode::EscapeIsUsed()
	{
		if (gameMan->HandleCancelKey(KEY_ESCAPE)) return true;

		if (DocumentIsOpen())
		{
			oCDocumentManager::GetDocumentManager().HandleEvent(KEY_RETURN); // the key which closes them in the game
			return true;
		}

		// a trade is a part of a dialogue and closes its bags itself
		if (oCInformationManager::GetInformationManager().HasFinished() && !OpenBags().empty())
		{
			CloseBags();
			return true;
		}

		return false;
	}

	void PlayMode::KeyEnds(int key)
	{
		insideKey = false;

		// this press of Escape has closed the screen, it must not end the game as well
		if (key != KEY_ESCAPE) escapeHeld = true;
	}

	void PlayMode::Loop()
	{
		// the frames of the statistics and of the log come here too, and they need the hero
		if (insideKey) return;

		const HWND active = GetForegroundWindow();

		if (active != hWndApp && active != theApp.mainWin)
		{
			zinput->ClearKeyBuffer();
			zinput->ClearLeftMouse();
			return;
		}

		if (keys.KeyPressed("GAME_MODE", true) || keys.KeyPressed("GAME_MODE_CAMERA", true))
		{
			Stop();
			return;
		}

		// the press which has closed a dialogue must not end the game as well
		const bool escape = KeyPress(KEY_ESCAPE) != 0;
		const bool pressed = escape && !escapeHeld;
		escapeHeld = escape;

		// the engine reads the keys first, so by now this press has already closed the bag
		const bool busy = HeroIsBusy();
		const bool free = !busy && !heroWasBusy;
		heroWasBusy = busy;

		if (pressed && Fly.IsActive())
		{
			Fly.Switch(false);
			zinput->ClearKeyBuffer();
			return;
		}

		if (pressed && EscapeIsUsed())
		{
			zinput->ClearKeyBuffer();
			return;
		}

		if (pressed && free)
		{
			Stop();
			zinput->ClearKeyBuffer();
			return;
		}

		if (KeyClick(KEY_F1))
		{
			Fly.Switch(!Fly.IsActive());
			zinput->ClearKeyBuffer();
		}

		Fly.Loop();

		RECT client;
		GetClientRect(theApp.mainWin, &client);
		ClipCursor(&client);
	}
}
