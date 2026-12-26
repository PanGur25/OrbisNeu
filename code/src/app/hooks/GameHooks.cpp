// Engine hooks: game manager, menus, keys, scripts, errors

namespace GOTHIC_ENGINE {

	// no hero effect while game mod, so empty hook function
	HOOK ivk_zCAIPlayer_UpdateEffects AS(&zCAIPlayer::UpdateEffects, &zCAIPlayer::UpdateEffects_Union);
	void zCAIPlayer::UpdateEffects_Union()
	{

	}


	// ESC key crashfix
	HOOK Ivk_CGameManager_HandleEvent AS(&CGameManager::HandleEvent, &CGameManager::HandleEvent_Hook);
	int CGameManager::HandleEvent_Hook(int key)
	{
		static auto keySender = (sendKey)GetProcAddress(theApp.module, "AcceptKey");

		//cmd << key << endl;

		keySender(key);

// Mouse wheel on G1...
#if engine == ENGINE_G1
		if (key == zMOUSE_SCROLL_UP || key == zMOUSE_SCROLL_DOWN)
		{
			theApp.mouseWheelKeyCodeG1 = key;
		}

#endif

		if (key == KEY_ESCAPE)
			return FALSE;

		return FALSE;

		//return THISCALL(Ivk_CGameManager_HandleEvent)(key);

	}

	HOOK Ivk_oCGame_UpdatePlayerStatus AS(&oCGame::UpdatePlayerStatus, &oCGame::UpdatePlayerStatus_Hook);
	void oCGame::UpdatePlayerStatus_Hook()
	{
		if (theApp.g_bIsPlayingGame) THISCALL(Ivk_oCGame_UpdatePlayerStatus)();
	}

	HOOK Ivk_oCGame_HandleEvent AS(&oCGame::HandleEvent, &oCGame::HandleEvent_Hook);
	int oCGame::HandleEvent_Hook(int key)
	{
		if (!theApp.g_bIsPlayingGame) return FALSE;

		// the statistics and the log stay open during this call, with a loop of their own
		Play.KeyBegins();
		const int used = THISCALL(Ivk_oCGame_HandleEvent)(key);
		Play.KeyEnds(key);

		return used;
	}

	// There are no saved games in the editor. The keys and the menu for them do not work, see CGameManager::HandleEvent_Hook,
	// and this is for everything else: scripts and plugins can't save or load a game either
	HOOK Ivk_oCGame_WriteSavegame AS(&oCGame::WriteSavegame, &oCGame::WriteSavegame_Hook);
	void oCGame::WriteSavegame_Hook(int slot, int saveGlobals)
	{
	}

	HOOK Ivk_oCGame_LoadSavegame AS(&oCGame::LoadSavegame, &oCGame::LoadSavegame_Hook);
	void oCGame::LoadSavegame_Hook(int slot, int loadGlobals)
	{
	}

	// The editor works with one world, so the hero can't go to another one
	HOOK Ivk_oCGame_TriggerChangeLevel AS(&oCGame::TriggerChangeLevel, &oCGame::TriggerChangeLevel_Hook);
	void oCGame::TriggerChangeLevel_Hook(zSTRING const& levelName, zSTRING const& startName)
	{
		print.PrintRed(GetLang("PLAY_NO_LEVEL_CHANGE") + (A levelName), 5);
	}

	// Start screen fix
	HOOK Invk_InitScreen_Open   AS(&CGameManager::InitScreen_Open, &CGameManager::InitScreen_Open_Hook);
	void CGameManager::InitScreen_Open_Hook()
	{
		
	}


	// Start screen fix
	HOOK Invk_InitScreen_Close AS(&CGameManager::InitScreen_Close, &CGameManager::InitScreen_Close_Hook);
	void CGameManager::InitScreen_Close_Hook()
	{
		
	}

	HOOK ivk_oCGame_CloseSavescreen AS(&oCGame::CloseSavescreen, &oCGame::CloseSavescreen_Hook);
	//void CloseSavescreen_Hook();
	void oCGame::CloseSavescreen_Hook()
	{
		//THISCALL(ivk_oCGame_CloseSavescreen)();
	}

	HOOK ivk_oCGame_OpenSavescreen AS(&oCGame::OpenSavescreen, &oCGame::OpenSavescreen_Hook);
	//void OpenSavescreen_Hook(bool);
	void oCGame::OpenSavescreen_Hook(bool a)
	{
		//THISCALL(ivk_oCGame_OpenSavescreen)(a);
	}

	//Kills the in-game menu
	HOOK ivk_CGameManager_InitScreen_Menu AS(&CGameManager::InitScreen_Menu, &CGameManager::InitScreen_Menu_Hook);
	//void InitScreen_Menu_Hook();
	void CGameManager::InitScreen_Menu_Hook()
	{
		//THISCALL(ivk_CGameManager_InitScreen_Menu)();
	}

	HOOK ivk_oCNpc_DoTakeVob AS(&oCNpc::DoTakeVob, &oCNpc::DoTakeVob_Union);
	int oCNpc::DoTakeVob_Union(zCVob* vob) {

		return theApp.g_bIsPlayingGame ? THISCALL(ivk_oCNpc_DoTakeVob)(vob) : FALSE;
	}

	HOOK ivk_zERROR_Report AS(&zERROR::Report, &zERROR::Report_Union);
	int zERROR::Report_Union(zERROR_TYPE type, int id, zSTRING const& str_text, signed char levelPrio, unsigned int flag, int line, char* file, char* function) {

		
		if (theApp.zSpyActive && theApp.spacerWasInit)
		{
			static auto pointer = (callVoidFunc)GetProcAddress(theApp.module, "InfoWin_AddTextZSPY");

			zSTRING newInfo = str_text;

			if (globalTimeDebug.started)
			{
				newInfo += globalTimeDebug.GetDelta();
			}

			Stack_PushString(newInfo + "\n");

			if (type == zERR_TYPE_OK)
			{
				Stack_PushString("#000000");
			}
			else if (type == zERR_TYPE_INFO)
			{
				Stack_PushString("#000000");
			}
			else if (type == zERR_TYPE_WARN)
			{
				Stack_PushString("#009600");
			}
			else if (type == zERR_TYPE_FAULT)
			{
				Stack_PushString("#960000");
			}
			else if (type == zERR_TYPE_FATAL)
			{
				Stack_PushString("#C80000");
			}


			pointer();
		}

		return THISCALL(ivk_zERROR_Report)(type, id, str_text, levelPrio, flag, line, file, function);
	}

	HOOK ivk_oCWorldTimer_Timer AS(&oCWorldTimer::Timer, &oCWorldTimer::Timer_Hook);
	void oCWorldTimer::Timer_Hook()
	{
		if (!theApp.holdTime || theApp.g_bIsPlayingGame)
			THISCALL(ivk_oCWorldTimer_Timer)();
	}

	int __cdecl Wld_InsertNpc_Hook();
#if ENGINE == Engine_G1
	CInvoke <int(__cdecl*) (void)> Wld_InsertNpc_Hooked(0x00650980, Wld_InsertNpc_Hook, IVK_AUTO);
#elif ENGINE == Engine_G1A
	CInvoke <int(__cdecl*) (void)> Wld_InsertNpc_Hooked(0x00679400, Wld_InsertNpc_Hook, IVK_AUTO);
#elif ENGINE == Engine_G2
	CInvoke <int(__cdecl*) (void)> Wld_InsertNpc_Hooked(0x006822E0, Wld_InsertNpc_Hook, IVK_AUTO);
#elif ENGINE == Engine_G2A
	CInvoke <int(__cdecl*) (void)> Wld_InsertNpc_Hooked(0x006DF1F0, Wld_InsertNpc_Hook, IVK_AUTO);
#endif
	int __cdecl Wld_InsertNpc_Hook() {
		if (theApp.g_bIsPlayingGame) return Wld_InsertNpc_Hooked();

		int index;
		zSTRING posPoint;

		zCParser* p = zCParser::GetParser();
		p->GetParameter(posPoint);
		p->GetParameter(index);

		posPoint = posPoint.Upper();


		auto& foundPair = theApp.respawnShowList[posPoint];

		auto sym = parser->GetSymbol(index);

		if (!sym) { cmd << "not found: " << posPoint << endl;  return 0; }

		CString monsterName = sym->name;

		// found
		if (!foundPair.IsNull())
		{
			foundPair.GetValue()->monsters.Insert(monsterName);
		}
		else
		{
			auto entry = new RespawnEntry();
			entry->monsters.Insert(monsterName);
			theApp.respawnShowList.Insert(posPoint, entry);
		}
		return FALSE;

	}
}
