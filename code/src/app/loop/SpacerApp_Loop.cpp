// Work of the editor in every frame

namespace GOTHIC_ENGINE {

	void SpacerApp::SpecialWindowsKeys()
	{
		if (!spacerWasInit || g_bIsPlayingGame)
		{
			return;
		}

		//cmd << inputKey << endl;

		if (keys.KeyPressed("FASTKEY_OPEN_ZEN", true))
		{
			CallUIAction(SPACER_UI_ACTION_OPEN_ZEN);
		}

		if (keys.KeyPressed("FASTKEY_OPEN_MESH", true))
		{
			CallUIAction(SPACER_UI_ACTION_OPEN_MESH);
		}
	}
	void SpacerApp::Loop()
	{

		if (ogame && ogame->GetWorld() && ogame->GetCamera() && !isExit && !g_bIsPlayingGame)
		{
			

            if (GetPickMode() == SWM_MULTISELECT) {
                if (GetSelectedVob()) SetSelectedVob(NULL);
                if (GameFocused() && !Selector.InputBlocked()) CameraMoving();
                Selector.ManageKeys();
                return;
            }
            Selector.InvalidateUndo(); // Other editing modes must not undo stale group snapshots.
			if (GameFocused())
			{
				{
					if (zinput->GetMouseButtonPressedLeft())
					{
						auto pickMode = theApp.GetPickMode();

						if (pickMode == SWM_VOBS)
						{
							if (mm.IsMaterialSelected())
							{
								//print.PrintRed("CLEAN");
								mm.CleanSelection();
								//(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
							}

							theApp.PickVob();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
						else if (pickMode == SWM_MATERIALS)
						{
							theApp.PickMaterial();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
					}


					CameraMoving();

				
					
					BoxMoving();
	
					
					if (!AreMoveKeysBlocked()) VobMoving();
					
				}

			}

			VobKeys();
			

		}
	}

	void SpacerApp::PreRender()
	{

		if (mainTimer[TIMER_ID_CHECK_NOSAVE_TIME].Await(1000))
		{
			if (options.GetIntVal("warnLastSaveMsg") && GetChangesWereMade())
			{


				timeNotSaved += 1;

				int INTERVAL_MINUTES = options.GetIntVal("remindSaveTime");
				zClamp(INTERVAL_MINUTES, 1, 60);

				const int TICKS_PER_MINUTE = 60;

				if (timeNotSaved % (INTERVAL_MINUTES * TICKS_PER_MINUTE) == 0)
				{

					//cmd << "###############" << endl;

					auto textOriginal = GetLang("MSG_NOT_SAVED_WARN");
					int minutes = timeNotSaved / TICKS_PER_MINUTE;

					std::string textInsert = textOriginal.ToChar();

					size_t pos = textInsert.find("{0}");
					if (pos != std::string::npos) {
						textInsert.replace(pos, 3, std::to_string(minutes));
					}

					CString textFinal = textInsert.c_str();

					print.PrintRed(textFinal, 10);
					PrintInfoWinMessage(textFinal);
				}
			}
		}


		if (g_bIsPlayingGame)
		{
			return;
		}


		if (pickedWaypoint2nd && !IsDx11Active())
		{
			//print.PrintRed("pickedWaypoint2nd");
			static bool		blinkDrawIt = true;
			static zDWORD	lastBlinkToggle = 0;
			zREAL	timeValue = ztimer->totalTimeFloat;
			zDWORD	now = int(timeValue / 250);
			if (now != lastBlinkToggle)
			{
				blinkDrawIt = !blinkDrawIt;
				lastBlinkToggle = now;
			}

			pickedWaypoint2nd->SetDrawBBox3D(blinkDrawIt);
		}


		pickedVobBBoxMode = pickedVob && pickedVob->drawBBox3D;

		if (pickedVob)
		{
			if (!pickedVob->GetEM(0)->GetCutsceneMode())
			{
				pickedVob->SetDrawBBox3D(TRUE);
			}

			if (mainTimer[TIMER_ID_PFX_UPDATE_BBOX].Await(300))
			{
				UpdatePfxBbox(pickedVob);
			}
		}

		

		ClearBboxDecal();
		BBoxDecal_Render();

		if (IsDx11Active())
		{
			VobTypeHighLight_Loop();
		}

		
		RenderSelectedVobBbox();



	}

	void SpacerApp::AfterRender()
	{
		if (g_bIsPlayingGame)
		{
			return;
		}

		if (pickedVob) pickedVob->SetDrawBBox3D(pickedVobBBoxMode);
		if (pickedWaypoint2nd) pickedWaypoint2nd->SetDrawBBox3D(FALSE);


		zCVob*			refVob = 0;
		zCList<zCVob>*	vobList = 0;
		// Targets
		vobList = &targetVobList;
		refVob = pickedVob;
		if (vobList && refVob)
		{
			for (int i = 0; i < vobList->GetNumInList(); i++)
			{
				//DrawLine(ogame->GetCamera(), refVob, vobList->Get(i), GFX_BLUE);
				zlineCache->Line3D(refVob->GetPositionWorld(), vobList->Get(i)->GetPositionWorld(), GFX_BLUE, FALSE);
			}
		}
		// Sources
		vobList = &sourceVobList;
		refVob = pickedVob;
		if (vobList && refVob)
		{
			for (int i = 0; i < vobList->GetNumInList(); i++)
			{
				//DrawLine(ogame->GetCamera(), refVob, vobList->Get(i), GFX_RED);
				zlineCache->Line3D(refVob->GetPositionWorld(), vobList->Get(i)->GetPositionWorld(), GFX_RED, FALSE);
			}
		}

	}
}
