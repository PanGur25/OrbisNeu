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

		if (mainTimer[TIMER_ID_AUTOSAVE].Await(1000))
		{ 
			int timeAutoSaveWhen = options.GetIntVal("autoSaveZenTime") * 60;
			bool save = options.GetIntVal("checkBoxAutoSave");

			// 1-60 minutes range
			zClamp(timeAutoSaveWhen, 1 * 60, 60 * 60);


			if (save && !theApp.g_bIsPlayingGame)
			{
				timerAutoSave += 1;

				//print.PrintGreen(Z timerAutoSave + "/" + Z timeAutoSaveWhen, 1);

				// showing the saving message beforehand (3 seconds)

				if (timerAutoSave == timeAutoSaveWhen - 3 && CanDoAutoSaveWorld())
				{
					if (changesAfterAutoSaveWereMade)
					{
						print.PrintGreen(GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD"), 7);
						PrintInfoWinMessage("[>>] " + GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD"));
					}
					else
					{
						PrintInfoWinMessage("[>>] " + GetLang("WIN_INFO_SHOW_ACTION_AUTOSAVE_WORLD_REJECT"));
						timerAutoSave = 0;
					}
					
				}

				if (timerAutoSave >= timeAutoSaveWhen)
				{
					timerAutoSave = 0;

					theApp.DoAutoSave();
				}
			}
		}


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


		if (theApp.g_bIsPlayingGame)
		{

			Play.Loop();
			return;
		}


		

		const bool grabbing = Grab.Loop(); // owns the keys and the mouse while it is on

		UpdateGizmo();

		if (!grabbing && (GetForegroundWindow() == hWndApp || GetForegroundWindow() == theApp.mainWin || GetForegroundWindow() == theApp.vobsWin))
		{
			theApp.Loop();

		}


		
		debug.Loop();
		RenderVobsLoop();

		theApp.updateMatrix.UpdateTimers();
		theApp.OnLevelReady();

		nograss.Loop();

		mm.Loop();
		mf.Loop();
		if (!grabbing) theApp.KeysLoop();
		theApp.TriggerLoop();
		theApp.camMan.Loop();
		
		pfxManager.Loop();

		itemsLocator.Loop();
		Loop_PFXEditor();
		DrawLightSphere_Loop();
		RenderGizmo();
		Grab.Render();


		if (screen && ogame->GetCamera() && ogame->GetWorld())
		{
			screen->SetFont("FONT_OLD_10_WHITE_HI.TGA");

			if (theApp.showAfterWorldCompileMessage)
			{
				screen->SetFontColor(zCOLOR(255, 0, 0));
				screen->PrintCX(3000, zSTRING(GetLang("WORLD_COMPILED_PRE_WORK_WARN")));
				screen->SetFontColor(zCOLOR(255, 255, 255));
			}

			if (theApp.showScreenInfo)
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


				if (theApp.pickedWaypoint && theApp.pickedWaypoint2nd)
				{
					PrintDebug(ToStr "WP 1: " + GetVobNameSafe(theApp.pickedWaypoint));
					PrintDebug(ToStr "WP 2: " + GetVobNameSafe(theApp.pickedWaypoint2nd));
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
					RenderPortals();
				}


				RenderAxis();

				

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



				if (theApp.showRespawnOnVobs)
				{

					zTBBox3D bbox;
					zCArray<zCVob*> found;
					zREAL distance = theApp.showRespawnOnVobsRadius;

					bbox.maxs = bbox.mins = ogame->GetCamera()->GetVob()->GetPositionWorld();
					bbox.maxs[0] += distance; bbox.maxs[1] += distance; bbox.maxs[2] += distance;
					bbox.mins[0] -= distance; bbox.mins[1] -= distance; bbox.mins[2] -= distance;
					ogame->GetWorld()->CollectVobsInBBox3D(found, bbox);


					zCVobSpot* spot = NULL;
					zCVobWaypoint* wp = NULL;
					zCOLOR color;
					zPOINT3 wsPoint1, csPoint1;
					zPOINT2 ssPoint1;
					color = GFX_RED;

					screen->SetFontColor(zCOLOR(255, 255, 255));

					int distDraw = distance - 500;
					for (int i = 0; i < found.GetNumInList(); i++)
					{
						auto vob = found.GetSafe(i);

						if (vob)
						{
							spot = dynamic_cast<zCVobSpot*>(found[i]);
							wp = dynamic_cast<zCVobWaypoint*>(found[i]);


							if (spot || wp)
							{
								auto& foundPair = theApp.respawnShowList[vob->GetVobName()];

								if (!foundPair.IsNull())
								{
									CString info = "";

									for (int j = 0; j < foundPair.GetValue()->monsters.GetNumInList(); j++)
									{
										info += foundPair.GetValue()->monsters.GetSafe(j) + " | ";
									}

									info = info.Cut(info.Length() - 3, 3);

									if (spot)
									{

										wsPoint1 = spot->GetPositionWorld() + zVEC3(0, 350, 0);
										csPoint1 = ogame->GetCamera()->Transform(wsPoint1);
										if (csPoint1[VZ] >= 0)	ogame->GetCamera()->Project(&csPoint1, ssPoint1[VX], ssPoint1[VY]);
										if ((csPoint1[VZ] < distDraw) && (csPoint1[VZ] > 0))
											screen->Print(screen->anx(ssPoint1[VX]), screen->any(ssPoint1[VY]), info);
									};

									if (wp)
									{

										wsPoint1 = wp->GetPositionWorld() + zVEC3(0, 150, 0);
										csPoint1 = ogame->GetCamera()->Transform(wsPoint1);
										if (csPoint1[VZ] >= 0)	ogame->GetCamera()->Project(&csPoint1, ssPoint1[VX], ssPoint1[VY]);
										if ((csPoint1[VZ] < distDraw) && (csPoint1[VZ] > 0))
											screen->Print(screen->anx(ssPoint1[VX]), screen->any(ssPoint1[VY]), info);
									};
								}
							}


						}


					}

				}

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
				/*

				if (leakPolyList)
				{
					for (int i = 0; i < leakPolyList->GetNumInList(); i++)
					{
						auto poly = leakPolyList->GetSafe(i);

						if (poly)
						{
							poly->DrawWire(zCOLOR(255, 0, 0));
						}
					}
				}
				*/
			}
		}



		ShowVobInfo();


		if (mobInterSlotsVobs.GetNumInList() == 0)
		{
			for (int i = 0; i < 10; i++)
			{
				auto pVobNew = new zCVob();
				pVobNew->SetVobName("SPACER_VOB_MOBINTER_SLOT_" + Z i);
				pVobNew->dontWriteIntoArchive = true;
				pVobNew->SetCollDet(FALSE);
				pVobNew->ignoredByTraceRay = true;

				pVobNew->SetVisual("SPACERNET_MODEL_SLOT_ANI.3DS");

				theApp.nextInsertBlocked = true;
				ogame->GetWorld()->AddVob(pVobNew);
				theApp.nextInsertBlocked = false;

				pVobNew->SetShowVisual(FALSE);
				pVobNew->SetPositionWorld(zVEC3(0, 0, 0));

				mobInterSlotsVobs.InsertEnd(pVobNew);
			}
		}


		


		auto vob = GetSelectedVob();


		if (vob)
		{
			if (theApp.options.GetIntVal("bShowMobInterSlots"))
			{

				HideMobInterHelpVobs();

				if (mobInterSlotsVobs.GetNumInList() == 0) return;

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

							auto pVob = mobInterSlotsVobs.GetSafe(counter);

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
