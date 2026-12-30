// Main loop of the game

namespace GOTHIC_ENGINE {

	HOOK Ivk_CGameManager_Run AS(&CGameManager::Run, &CGameManager::Run_Spacer);

	void CGameManager::Run_Spacer()
	{
		//Message::Box("Run_AST which is Loop");

		if (dontStartGame) return;

		gameSession->game_testmode = TRUE;

		exitGame = FALSE;
		zSTRING inivalue = zoptions->ParmValue("ini");
		if (inivalue.IsEmpty())
			inivalue = "Gothic.ini";
		zoptions->Save(inivalue);

		//gameSession->LoadGame(SAVEGAME_SLOT_NEW, "");

		InitScreen_Close();



		if (!exitGame)
		{
			do
			{
				const DWORD frameStart = GetTickCount();
				sysEvent();
				ReleaseCursorLock();

				POINT   mPos;
				GetCursorPos(&mPos);
				zCView::GetInput();

				theApp.SpecialWindowsKeys();

				if (GetGame() && gameSession && ogame->GetWorld() && ogame->GetCamera() && theApp.IsAWorldLoaded() && ogame->GetWorld()->compiled)
				{

					theApp.PreRender();

					gameSession->Render();

					theApp.AfterRender();

					

					gameSession->RenderBlit();

				
					mainTimer.ClearUnused();


					if ((GetForegroundWindow() != hWndApp && GetForegroundWindow() != theApp.mainWin))
					{

						//ogame->game_drawall = false;
						//zrenderer->SetSurfaceLost(TRUE);
						//zrenderer->Vid_SetScreenMode(zRND_SCRMODE_WINDOWED);
					}
					
					

					

				}
				else if (ogame->singleStep)
				{
					if ((GetForegroundWindow() == hWndApp || GetForegroundWindow() == theApp.mainWin))
					{
						//ogame->game_drawall = true;
						//ogame->Unpause();
						//sysSetFocus();
						//zrenderer->Vid_SetScreenMode(zRND_SCRMODE_HIDE);
						//zrenderer->SetSurfaceLost(FALSE);
					}
					
				}
				else
				{

					overlay.RenderStartScreen();
				}

				const int maxFps = theApp.options.GetIntVal("maxFPS");
				if (maxFps > 0)
				{
					const DWORD frameBudget = (DWORD)(1000.0 / maxFps + 0.999999);
					const DWORD elapsed = GetTickCount() - frameStart;
					if (elapsed < frameBudget)
						Sleep(frameBudget - elapsed);
				}
			} while (!exitGame);
		}
	}
}
