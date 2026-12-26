// Focus of the window, cursor, check of the plugins

namespace GOTHIC_ENGINE {

	zCArray<HWND> childWindows;
	Timer mainTimer;



	bool SetForegroundWindowEx(HWND Wnd)
	{
		BOOL Success = FALSE;

		if ((Wnd == NULL))
			return FALSE;

		DWORD	OwnProcessId = GetCurrentProcessId();
		UINT	OwnThreadId = GetCurrentThreadId();
		HWND	TargetWndHandle = GetForegroundWindow();
		DWORD	TargetProcessId = GetCurrentProcessId();
		UINT	TargetThreadId = GetWindowThreadProcessId(TargetWndHandle, &TargetProcessId);


		if ((Wnd == TargetWndHandle))
			return TRUE;

		if (OwnProcessId == TargetProcessId)
		{
			SetForegroundWindow(Wnd);
			return TRUE;
		}

		// Attach to input queue of the thread of the window which has the focus
		// (if not our won thread, and so on)
		if ((TargetWndHandle != NULL) && (TargetThreadId != 0))
		{
			if ((OwnThreadId == TargetThreadId))
			{
				Success = (SetFocus(Wnd) != NULL);
			}
			else if (AttachThreadInput(OwnThreadId, TargetThreadId, TRUE))
			{
				Success = (SetFocus(Wnd) != NULL);

				AttachThreadInput(OwnThreadId, TargetThreadId, FALSE);
			}
		}

		if (!Success)
			Success = SetForegroundWindow(Wnd);

		return (Success != 0);
	}

	bool IsAppForeground()
	{
		static auto call = (appActivePointer)GetProcAddress(theApp.module, "IsAppActive");

		bool result = call((uint)hWndApp);
		return result;
	}

	void sysSetFocus()
	{
		SetWindowPos(hWndApp, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOREDRAW | SWP_NOSENDCHANGING | SWP_NOSIZE);
		SetForegroundWindowEx(hWndApp);
		SetFocus(hWndApp);

		ShowWindow(hWndApp, SW_RESTORE);							
		ShowWindow(hWndApp, SW_SHOWNORMAL);							
	}

	// Union's mouse plugin locks the cursor inside the game window on start (MOUSE.ForceMouseControl = false),
	// so the editor windows and menus can't be reached. Play mode locks the cursor itself, leave it alone there.
	static void ReleaseCursorLock()
	{
		RECT clip, wnd;
		if (theApp.g_bIsPlayingGame || !GetClipCursor(&clip) || !GetWindowRect(hWndApp, &wnd)) return;

		// Windows cuts the lock area to the desktop
		int x = GetSystemMetrics(SM_XVIRTUALSCREEN), y = GetSystemMetrics(SM_YVIRTUALSCREEN);
		RECT desktop = { x, y, x + GetSystemMetrics(SM_CXVIRTUALSCREEN), y + GetSystemMetrics(SM_CYVIRTUALSCREEN) };
		IntersectRect(&wnd, &wnd, &desktop);

		if (EqualRect(&clip, &wnd) && !EqualRect(&clip, &desktop))
			ClipCursor(NULL);
	}

	void SpacerApp::CheckForBadPlugins()
	{
		return;

		if (pluginsChecked || theApp.options.GetIntVal("showBadPluginsMsg") == 0) return;

		pluginsChecked = true;

		
		whiteArrayPlugins.Insert("ORBISNEU_UNION.DLL");
		whiteArrayPlugins.Insert("ORBISNEU_INTERFACE.DLL");
		whiteArrayPlugins.Insert("ZMOUSEFIX.DLL");
		whiteArrayPlugins.Insert("ZBINKFIX.DLL");
		whiteArrayPlugins.Insert("ZACTIVATECTRL.DLL");


		const CList<CPlugin>* pluginList = CPlugin::GetPluginList().GetNext();
		while (pluginList) {
			const CPlugin* plug = pluginList->GetData();
			if (plug) {
				zSTRING name = plug->GetName();
				if (!whiteArrayPlugins.IsInList(name)) {
					blackArrayPlugins.Insert(name);
				}
			}

			pluginList = pluginList->GetNext();
		}

		if (blackArrayPlugins.GetNumInList() > 0) {
			zSTRING message = GetLang("CHECK_BADPLUGINS_MSG");
			

			zSTRING mess2 = "\n\n";
			for (int i = 0; i < blackArrayPlugins.GetNumInList(); i++) {
				if (i > 0) {
					mess2 += ", ";
				}
				mess2 += blackArrayPlugins.GetSafe(i);
			}
			mess2 += ".";
			message += mess2;

			MessageBox(0, message, 0, 0);
		}

	}
}
