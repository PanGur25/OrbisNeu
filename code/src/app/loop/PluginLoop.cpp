// Main loop of the editor

namespace GOTHIC_ENGINE {

	void SpacerApp::PluginLoop()
	{
		if (theApp.isExit )
		{
			return;
		}
		// MessageBox(0, "Game_Loop", 0, 0);
		
		
		ResetPrintDebug();
		print.Loop();

		if (mainTimer[TIMER_ID_SHUTDOWN_SOUNDS].Await(150))
		{
			if (options.GetIntVal("alwaysShutSounds"))
			{
				if (zsound) zsound->StopAllSounds();
			}
		}

		if (mainTimer[TIMER_ID_CHECK_RAM].Await(5000))
		{
			CheckRamUsage();
		}

		worldChanges.AutoSaveLoop();


		//print.PrintRed(Z(int)player);

		/*if (ogame->GetCamera())
		{
			cmd << "\n==================\nCam: " << (int)ogame->GetCamera()
				<< " | CamVob: " << (int)ogame->GetCamera()->GetVob()
				<< endl;
		}

		if (ogame->GetCameraAI())
		{
			cmd << "CamAI: " << (int)ogame->GetCameraAI()
				<< " | CamAIVob: " << (int)ogame->GetCameraAI()->camVob
				<< endl;
		}*/


		const VobHiding::Pause showHidden;

		CheckCameraGap(); // in every frame, also without the focus

		if (theApp.g_bIsPlayingGame)
		{

			Play.Loop();
			return;
		}


		

		ForgetIdleWheel();
		liveFiles.Loop();
		rendererMenu.Loop();
		vobGroup.Loop();
		vobHiding.Loop();
		history.Loop();
		groupProperties.Loop();

		const bool grabbing = Grab.Loop(); // owns the keys and the mouse while it is on

		gizmo.Update();
		selectBox.Loop();

		if (!grabbing && (GetForegroundWindow() == hWndApp || GetForegroundWindow() == theApp.mainWin || GetForegroundWindow() == theApp.vobsWin))
		{
			theApp.Loop();

		}


		
		debug.Loop();
		RenderVobsLoop();

		matrixUpdate.UpdateTimers();
		worldFiles.OnLevelReady();

		nograss.Loop();

		mm.Loop();
		mf.Loop();
		if (!grabbing && !selectBox.IsDrawn()) theApp.KeysLoop();
		history.ReadKeys();
		triggerEditor.TriggerLoop();
		theApp.camMan.Loop();
		
		pfxManager.Loop();

		itemsLocator.Loop();
		Loop_PFXEditor();
		DrawLightSphere_Loop();
		gizmo.Render();
		Grab.Render();
		selectBox.Render();


		if (screen && ogame->GetCamera() && ogame->GetWorld())
		{
			screen->SetFont("FONT_OLD_10_WHITE_HI.TGA");

			if (worldFiles.showAfterWorldCompileMessage)
			{
				screen->SetFontColor(zCOLOR(255, 0, 0));
				screen->PrintCX(3000, zSTRING(GetLang("WORLD_COMPILED_PRE_WORK_WARN")));
				screen->SetFontColor(zCOLOR(255, 255, 255));
			}

			if (overlay.showScreenInfo)
			{
				zVEC3 pos = ogame->GetCamera()->activeCamPos;
				zVEC3 rot = ogame->GetCamera()->camMatrix.zMAT4::GetEulerAngles() * DEGREE;


				// Fixing float output for Roll angle
				if (rot[2] < 0.00001 && rot[2] > 0)
				{
					rot[2] = 0;
				}

				screen->SetFont("FONT_OLD_10_WHITE_HI.TGA");




				screen->SetFontColor(zCOLOR(0, 255, 0));


				//GetVobInfo();
				//screen->Print(0, 0, "TEST");
				//PrintDebug(zSTRING("ForeWindow: ") + zSTRING((int)GetForegroundWindow()));

				if (theApp.options.GetIntVal("showFps"))
				{
					PrintDebug(zSTRING("FPS: ") + zSTRING(GetFPS()));
				}

				if (theApp.options.GetIntVal("showTris"))
				{
					zTRnd_Stats stat;
					zrenderer->GetStatistics(stat);
					PrintDebug(zSTRING(GetLang("UNION_SHOW_TRIS")) + zSTRING(int(stat.numTrisRendered)));
				}


				if (theApp.options.GetIntVal("showCamCoords"))
				{
					PrintDebug((zSTRING(GetLang("UNION_CAM_POS")) + "(" + zSTRING(pos.n[0], 6) + zSTRING(", ") + zSTRING(pos.n[1], 6)

						+ zSTRING(", ") + zSTRING(pos.n[2], 6) + zSTRING(")")));

					PrintDebug((zSTRING(GetLang("UNION_CAM_ROT")) + "(" + zSTRING(rot.n[0], 6) + zSTRING(", ") + zSTRING(rot.n[1], 6)

						+ zSTRING(", ") + zSTRING(rot.n[2], 6) + zSTRING(")"))); // Z-axis obviously could remain zSTRING("0.0") because it's unnecessary.


					if (theApp.pickedVob)
					{
						auto pos = theApp.pickedVob->GetPositionWorld();

						PrintDebug((zSTRING(GetLang("UNION_VOB_POS")) + "(" + zSTRING(pos.n[0], 6) + zSTRING(", ") + zSTRING(pos.n[1], 6)

							+ zSTRING(", ") + zSTRING(pos.n[2], 6) + zSTRING(")")));
					}

				}

				if (theApp.options.GetIntVal("showVobsCount"))
				{
					PrintDebug(zSTRING(GetLang("UNION_VOB_COUNT")) + zSTRING(ogame->GetWorld()->globalVobTree.CountNodes() - 1));
				}

				if (theApp.options.GetIntVal("showWaypointsCount"))
				{
					PrintDebug(zSTRING(GetLang("UNION_WP_COUNT")) + zSTRING(ogame->GetWorld()->wayNet->wplist.GetNumInList()));
				}

				screen->SetFontColor(zCOLOR(240, 123, 14));


				if (waynetEditor.pickedWaypoint && waynetEditor.pickedWaypoint2nd)
				{
					PrintDebug(ToStr "WP 1: " + GetVobNameSafe(waynetEditor.pickedWaypoint));
					PrintDebug(ToStr "WP 2: " + GetVobNameSafe(waynetEditor.pickedWaypoint2nd));
				}
				else if (theApp.pickedVob)
				{
					PrintDebug(ToStr GetVobNameSafe(theApp.pickedVob) + " Ref: " + ToStr theApp.pickedVob->refCtr);

					if (theApp.options.GetIntVal("showVobDist"))
					{
						PrintDebug(ToStr GetLang("UNION_DIST") + ToStr(int)Dist(ogame->GetCamera()->connectedVob, theApp.pickedVob));
					}

				}

				if (theApp.options.GetIntVal("showPortalsInfo"))
				{
					overlay.RenderPortals();
				}


				overlay.RenderAxis();

				

				if (GetSelectedTool() == TM_BBOXEDIT)
				{
					screen->SetFontColor(zCOLOR(255, 0, 0));

					PrintDebug(zSTRING(GetLang("TOOL_BBOX_EDIT_MODE_SELECTED")));
					screen->SetFontColor(zCOLOR(255, 255, 255));

					if (pickedVob)
					{
						auto box = pickedVob->GetBBox3DWorld();

						screen->SetFontColor(zCOLOR(240, 123, 14));

						PrintDebug("mins: " + box.mins.ToString());
						PrintDebug("maxs: " + box.maxs.ToString());
					}
					
				}


				/*
				if (zmusic)
				{
					auto theme = zmusic->GetActiveTheme();

					if (theme)
					{
						PrintDebug("Theme: " + theme->fileName + " " + theme->name);

					}




				}
				*/


				/*
				int day, hour, min, nFont;
				ogame->GetTime(day, hour, min);

				if (min >= 10)
				{
					PrintDebug(zSTRING(day + 1) + " " + zSTRING(hour) + ":" + zSTRING(min));
				}
				else
				{
					PrintDebug(zSTRING(day + 1) + " " + +zSTRING(hour) + ":0" + zSTRING(min));

				}
				*/



				//PrintDebug(ToStr zCWorld::s_bWaveAnisEnabled);
				screen->SetFontColor(zCOLOR(255, 255, 255));



				respawnView.Render();

				screen->SetFontColor(zCOLOR(255, 255, 255));

				if (theApp.pickedVob)
				{
					if (auto pMob = theApp.pickedVob->CastTo<oCMOB>())
					{
						screen->SetFontColor(zCOLOR(229, 182, 52));

						PrintMobName(pMob);

						screen->SetFontColor(zCOLOR(255, 255, 255));
					}
				}
			}
		}



		overlay.ShowVobInfo();


		if (mobSlots.mobInterSlotsVobs.GetNumInList() == 0)
		{
			for (int i = 0; i < 10; i++)
			{
				auto pVobNew = new zCVob();
				pVobNew->SetVobName("SPACER_VOB_MOBINTER_SLOT_" + Z i);
				pVobNew->dontWriteIntoArchive = true;
				pVobNew->SetCollDet(FALSE);
				pVobNew->ignoredByTraceRay = true;

				pVobNew->SetVisual("SPACERNET_MODEL_SLOT_ANI.3DS");

				vobCreator.nextInsertBlocked = true;
				ogame->GetWorld()->AddVob(pVobNew);
				vobCreator.nextInsertBlocked = false;

				pVobNew->SetShowVisual(FALSE);
				pVobNew->SetPositionWorld(zVEC3(0, 0, 0));

				mobSlots.mobInterSlotsVobs.InsertEnd(pVobNew);
			}
		}


		


		auto vob = GetSelectedVob();


		if (vob)
		{
			if (theApp.options.GetIntVal("bShowMobInterSlots"))
			{

				mobSlots.Hide();

				if (mobSlots.mobInterSlotsVobs.GetNumInList() == 0) return;

				if (auto mob = vob->CastTo<oCMobInter>())
				{
					auto savePos = mob->GetPositionWorld();

					//reset startpos for ScanIdealPositions
					mob->startPos = zVEC3(0, 0, 0);
					mob->ScanIdealPositions();


					zCList<TMobOptPos>* data = mob->optimalPosList.GetNextInList();

					int counter = 0;

					while (data)
					{
						if (auto entry = data->GetData())
						{

							auto startPos = entry->trafo.GetTranslation();

							auto pVob = mobSlots.mobInterSlotsVobs.GetSafe(counter);

							if (pVob)
							{
								//print.PrintRed(entry->trafo.GetAtVector().ToString());
								pVob->SetPositionWorld(startPos);
								pVob->SetHeadingAtWorld(entry->trafo.GetAtVector());
								pVob->SetShowVisual(TRUE);
							}
						}

						counter += 1;
						data = data->GetNextInList();
					}

				}
			}
		}
	}
}
