// Keys in every frame

namespace GOTHIC_ENGINE {

	void SpacerApp::KeysLoop()
	{

		/*
		if (zinput->KeyPressed(KEY_Z))
		{
			visualEditorActive = !visualEditorActive;
		}

		if (visualEditorActive)
		{
			return;
		}
		*/

		if (keys.KeyPressed("TOGGLE_SCREENINFO", true))
		{
			overlay.showScreenInfo = !overlay.showScreenInfo;
		}


		// a letter without Ctrl or Shift: it must not work while the user types in a window of the editor
		if (IsAWorldLoaded() && !gizmo.IsCaptured() && !picking.IsInputBlocked() && keys.KeyPressed("TOGGLE_GIZMO", true))
		{
			gizmo.Toggle();
		}

		if (keys.KeyPressed("VOBLIST_COLLECT", true))
		{
			
			FindNearestVobs();
		}


		

		if (keys.KeyPressed("WP_CREATEFAST", true))
		{
			waynetEditor.CreateNewWaypointFromButtonClick();
		}

		


		if (keys.KeyPressed("WIN_HIDEALL", true))
		{
			ToggleWindowsVisible();
		}

		if (keys.KeyPressed("GAME_MODE", true))
		{
			Play.Start(PLAY_FROM_START);
		}

		if (keys.KeyPressed("GAME_MODE_CAMERA", true))
		{
			Play.Start(PLAY_FROM_CAMERA);
		}


		if (GetSelectedVob() && keys.KeyPressed("OPEN_CONTAINER", true))
		{
			(voidFuncPointer)GetProcAddress(theApp.module, "PropsOpenContainer")();
		}


		if (keys.KeyPressed("TOGGLE_VOBS", true))
		{
			auto call = (callIntFunc)GetProcAddress(theApp.module, "Menu_Toggle");
			call(ToggleMenuType::ToggleVobs);
		}

		if (keys.KeyPressed("TOGGLE_WAYNET", true))
		{
			auto call = (callIntFunc)GetProcAddress(theApp.module, "Menu_Toggle");
			call(ToggleMenuType::ToggleWaynet);
		}

		if (keys.KeyPressed("TOGGLE_HELPERS", true))
		{
			auto call = (callIntFunc)GetProcAddress(theApp.module, "Menu_Toggle");
			call(ToggleMenuType::ToggleHelpers);
		}

		if (keys.KeyPressed("TOGGLE_BBOX", true))
		{
			auto call = (callIntFunc)GetProcAddress(theApp.module, "Menu_Toggle");
			call(ToggleMenuType::ToggleBbox);
		}

		if (keys.KeyPressed("TOGGLE_INVIS", true))
		{
			auto call = (callIntFunc)GetProcAddress(theApp.module, "Menu_Toggle");
			call(ToggleMenuType::ToggleInvis);
		}


		if (keys.KeyPressed("TOGGLE_MUSIC", true))
		{
			int opt = zoptions->ReadInt("SOUND", "musicEnabled", 0);

			opt = !opt;

			ToggleMusic(opt);


		}

		if (keys.KeyPressed("LIGHT_RAD_INC", true))
		{
			if (playerLightInt <= 20000)
			{
				playerLightInt = playerLightInt + 500;
			}

			print.PrintRed(ToStr GetLang("UNION_LIGHT_RAD_INC") + " " + ToStr playerLightInt);
		}

		if(keys.KeyPressed("LIGHT_RAD_DEC", true))
		{
			if (playerLightInt >= 500)
			{
				playerLightInt = playerLightInt - 500;
			}

			print.PrintRed(ToStr GetLang("UNION_LIGHT_RAD_DEC") + " "+ ToStr playerLightInt);
		}

		if (keys.KeyPressed("LIGHT_RAD_ZERO", true))
		{
			playerLightInt = 0;

			print.PrintRed(ToStr GetLang("UNION_LIGHT_RAD_ZERO"));

#if ENGINE >= Engine_G2
			if (zCSkyControler::GetActiveSkyControler())
			{
				zCSkyControler::GetActiveSkyControler()->SetLightDirty();
			}
#endif
			playerLightInt = 500;
#if ENGINE >= Engine_G2
			if (zCSkyControler::GetActiveSkyControler())
			{
				zCSkyControler::GetActiveSkyControler()->SetLightDirty();
			}
#endif
			playerLightInt = 0;
		}

	}
}
