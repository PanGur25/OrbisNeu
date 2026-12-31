// Work of the editor in every frame

namespace GOTHIC_ENGINE {

	void SpacerApp::SpecialWindowsKeys()
	{
		if (!spacerWasInit || g_bIsPlayingGame)
		{
			return;
		}

		//cmd << inputKey << endl;

		heldKeys.ReadModifiers();
		keys.ReadWindowCommands();

		if (keys.KeyPressed("FASTKEY_OPEN_ZEN", true))
		{
			CallUIAction(SPACER_UI_ACTION_OPEN_ZEN);
		}

		if (keys.KeyPressed("FASTKEY_SAVE_ZEN", true))
		{
			worldFiles.QuickSave();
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
			if (GameFocused())
			{
				{
					if (zinput->GetMouseButtonPressedLeft())
					{
						auto pickMode = picking.GetPickMode();

						if (pickMode == SWM_VOBS)
						{
							if (mm.IsMaterialSelected())
							{
								//print.PrintRed("CLEAN");
								mm.CleanSelection();
								//(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
							}

							selectBox.Press();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
						else if (pickMode == SWM_MATERIALS)
						{
							picking.PickMaterial();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
					}


					if (!selectBox.IsDrawn()) GroupKeys(); // first, or their letters would move something

					CameraMoving();

				
					
					BoxMoving();
	
					
					if (!gizmo.AreMoveKeysBlocked() && !selectBox.IsDrawn()) MoveWithKeys();
					
				}

			}

			if (!selectBox.IsDrawn()) VobKeys();
			

		}
	}

	void SpacerApp::PreRender()
	{

		worldChanges.RemindLoop();


		if (g_bIsPlayingGame)
		{
			return;
		}


		if (waynetEditor.pickedWaypoint2nd && !dx11View.IsActive())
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

			waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(blinkDrawIt);
		}


		dx11View.pickedVobBBoxMode = pickedVob && pickedVob->drawBBox3D;

		if (pickedVob)
		{
			if (!pickedVob->GetEM(0)->GetCutsceneMode())
			{
				pickedVob->SetDrawBBox3D(TRUE);
			}

			if (mainTimer[TIMER_ID_PFX_UPDATE_BBOX].Await(300))
			{
				UpdatePfxBbox(pickedVob);

				for (zCVob* member : vobGroup.GetMembers()) UpdatePfxBbox(member);
			}

			vobGroup.ShowBoxes(true);
		}

		

		bboxDecals.Clear();
		bboxDecals.Render();

		if (dx11View.IsActive())
		{
			vobTypeHighlight.Loop();
		}

		
		dx11View.RenderSelectedVobBbox();
		vobHiding.Apply(true);



	}

	void SpacerApp::AfterRender()
	{
		vobHiding.Apply(false);

		if (g_bIsPlayingGame)
		{
			return;
		}

		if (pickedVob) pickedVob->SetDrawBBox3D(dx11View.pickedVobBBoxMode);
		vobGroup.ShowBoxes(false);
		if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);


		zCVob*			refVob = 0;
		zCList<zCVob>*	vobList = 0;
		// Targets
		vobList = &triggerEditor.targetVobList;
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
		vobList = &triggerEditor.sourceVobList;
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
