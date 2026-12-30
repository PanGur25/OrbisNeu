// Loading and merging of worlds and meshes

namespace GOTHIC_ENGINE {

	WorldFiles worldFiles;

	void WorldFiles::MergeMesh(CString worldName)
	{
		Progress progress("PROGRESS_LOAD_MESH");

		isMergingMeshNow = true;
		zoptions->ChangeDir(DIR_MESHES);
		ogame->GetWorld()->LoadWorld(worldName, zCWorld::zWLD_LOAD_EDITOR_UNCOMPILED);
		isMergingMeshNow = false;

		oCNpc::SetNpcAIDisabled(TRUE);
		dynamic_cast<oCGame*>(gameMan->gameSession)->GetSpawnManager()->SetSpawningEnabled(FALSE);
	}
	


	void WorldFiles::LoadMesh(zSTRING worldName)
	{
		Progress progress("PROGRESS_LOAD_MESH");

		worldChanges.ResetReminder();
		worldChanges.Set(false);

		mm.CleanSelection();

		theApp.Reset();
		ModSwitch::Apply();
		openedWorld = "";

		isMesh = true;
		bDebugSpacerLoadMesh = true;
		isLoadingMeshNow = true;

		zoptions->ChangeDir(DIR_MESHES);

		globalTimeDebug.Start();

		ogame->GetGameWorld()->LoadWorld(worldName, zCWorld::zWLD_LOAD_EDITOR_UNCOMPILED);

		globalTimeDebug.Stop();

		isLoadingMeshNow = false;
		oCNpc::SetNpcAIDisabled(TRUE);
		dynamic_cast<oCGame*>(gameMan->gameSession)->GetSpawnManager()->SetSpawningEnabled(FALSE);

		if (theApp.options.GetIntVal("autoCompileWorldAfterLoad"))
		{
			int worldCompileType = 1;
			CompileLightMod lightCompileType = CompileLightMod::Mid;
			GetThisLocationTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), worldCompileType);
			GetLightTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), lightCompileType);

			PrintInfoWinMessage(GetLang("compileZen"));
			worldCompiler.DoCompileWorld(worldCompileType);

			PrintInfoWinMessage(GetLang("compileLight"));
			worldCompiler.DoCompileLight(lightCompileType, 0);
		}

		mf.worldWasLoadedOnce = true; 
		mf.FillInterfaceData();
	}


	void WorldFiles::MergeZen(zSTRING worldName, bool isMacro)
	{
		Progress progress("PROGRESS_MERGE_WORLD");

		isMesh = false;
		isMerged = true;
		treeIsReady = false;

		zoptions->ChangeDir(DIR_WORLD);

		cmd << "MergeZen: " << worldName << endl;
		ogame->GetGameWorld()->MergeVobSubtree(worldName, 0, zCWorld::zWLD_LOAD_MERGE_ADD);


		showAfterWorldCompileMessage = true;

		if (ogame->GetWorld())
		{
			zCWayNet* waynet = ogame->GetWorld()->GetWayNet();
			if (waynet)	
			{
				zSTRING result = waynet->MergeWaypoints();
				if (!result.IsEmpty())
				{
					//AfxMessageBox(zSTRING(zSTRING("Merged the following waypoints: \r\n") + result).ToChar(), MB_OK | MB_TOPMOST);
				};
			};
		}

		WorldAfterLoad();

		if (theApp.options.GetIntVal("autoCompileWorldLight") && !isMacro)
		{
			//int light = theApp.options.GetIntVal("lightCompileType");
			//int world = theApp.options.GetIntVal("worldCompileType");

			int worldCompileType = 1;
			CompileLightMod lightCompileType = CompileLightMod::Mid;


			GetThisLocationTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), worldCompileType);
			GetLightTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), lightCompileType);

			PrintInfoWinMessage(GetLang("compileZen"));
			worldCompiler.DoCompileWorld(worldCompileType);

			PlaySoundGame(ToStr "CS_IAI_ME_ME");


			PrintInfoWinMessage(GetLang("compileLight"));
			worldCompiler.DoCompileLight(lightCompileType, 0);



			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		/*
		if (theApp.options.GetIntVal("autoRemoveLevelCompo"))
		{
			zCVob* foundVob = NULL;

			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();

			world->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

			int countResult = resultList.GetNumInList();

			for (int i = 0; i < countResult; i++)
			{
				auto vob = resultList.GetSafe(i);

				if (vob && vob->visual && (vob->visual->GetVisualName().Contains(".3ds") 
					|| vob->visual->GetVisualName().Contains(".3DS")))
				{

					if (countResult > 1)
					{
						foundVob = vob;
						break;
					}
					else
					{
						vob->SetVisual(NULL);
					}
					
				}
			}


			if (foundVob)
			{

				theApp.RemoveVob(foundVob);
			}
			
		}
		*/
	}

	

	

	// Without the file of the lines (OU.BIN or OU.CSL) the engine skips every line of a talk. It marks the library as loaded
	// even when there is no file, so only an empty list tells that
	static void ReportMissingDialogueLines()
	{
		const int BINARY_OR_TEXT = 3;

		zCCSManager* cutscenes = ogame->GetCutsceneManager();

		// each time anew while it is empty: the file may have been added since the last world
		if (!cutscenes->library || cutscenes->library->ouList.GetNumInList() <= 0) cutscenes->LibLoad(BINARY_OR_TEXT);

		if (cutscenes->library && cutscenes->library->ouList.GetNumInList() > 0) return;

		print.PrintRed(GetLang("NO_DIALOGUE_LINES"), 8);
		PrintInfoWinMessage(GetLang("NO_DIALOGUE_LINES"), "#FF0000");
	}

	void WorldFiles::LoadWorld(zSTRING worldName, int type, bool useMacros)
	{

		Progress progress("PROGRESS_LOAD_WORLD");

		if (IsVirtualFile(worldName))
		{
			(callVoidFunc)GetProcAddress(theApp.module, "ShowVdfWarning")();
		}

		globalTimeDebug.Start();
		isMesh = false;
		isMerged = false;
		WorldPreLoad();
		if (mods.SetWorld(worldName.ToChar())) ModSwitch::Force();
		ModSwitch::Apply();

		openedWorld = worldName.ToChar();
		openedType = type;

		zoptions->ChangeDir(DIR_WORLD);

		globalWorldLoadType = type;

		zBOOL oldRemoveAllLevelCompos = zCVobLevelCompo::unarcIgnoreVisuals;

		zCVobLevelCompo::unarcIgnoreVisuals = false; // theApp.options.GetIntVal("removeAllLevelCompos");
		ogame->LoadGame(-2, worldName);
		zCVobLevelCompo::unarcIgnoreVisuals = oldRemoveAllLevelCompos;
		
		zCWorld* world = ogame->GetWorld();

		if (world && !world->IsCompiled())
		{
			if (theApp.options.GetIntVal("autoCompileWorldLightForUnc") && !useMacros)
			{

				int worldCompileType = 1;
				CompileLightMod lightCompileType = CompileLightMod::Mid;

				GetThisLocationTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), worldCompileType);
				GetLightTypeByCustomFile(ogame->GetGameWorld()->GetWorldName(), lightCompileType);


				PrintInfoWinMessage(GetLang("compileZen"));
				worldCompiler.DoCompileWorld(worldCompileType);

				PlaySoundGame(ToStr "CS_IAI_ME_ME");


				PrintInfoWinMessage(GetLang("compileLight"));
				worldCompiler.DoCompileLight(lightCompileType, 0);


				showAfterWorldCompileMessage = true;

				PlaySoundGame(ToStr "CS_IAI_ME_ME");
			}
		}
		else
		{
			WorldAfterLoad();
		}


		ReportMissingDialogueLines();
		ReportForeignScripts();

		globalTimeDebug.Stop();
	}

	bool WorldFiles::ReloadWorld()
	{
		if (!theApp.IsAWorldLoaded() || openedWorld.IsEmpty()) return false;

		if (theApp.g_bIsPlayingGame) Play.Stop();

		const zMAT4 camera = ogame->GetCameraVob()->trafoObjToWorld;

		ModSwitch::Force();
		LoadWorld(zSTRING(openedWorld.ToChar()), openedType);
		ogame->GetCameraVob()->SetTrafoObjToWorld(camera);
		return true;
	}

	void WorldFiles::WorldPreLoad()
	{
		theApp.SetSelectedVob(NULL, "WorldPreLoad");
		missingVisuals.Clear();

		if (theApp.pickedVob) theApp.pickedVob->SetDrawBBox3D(FALSE);
		if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);

		waynetEditor.pickedWaypoint2nd = NULL;
		mm.CleanSelection();

		Clear_PFXEditor();

		theApp.Reset();

		if (ogame->GetWorld())
		{
			ogame->GetWorld()->addZonesToWorld = TRUE;
		}


	}

	void WorldFiles::WorldAfterLoad()
	{
		if (!overlay.viewInfo)
		{
			overlay.viewInfo = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
			overlay.viewInfo->SetFont("FONT_OLD_10_WHITE.TGA");
			overlay.viewInfo->SetFontColor(zCOLOR(15, 255, 15));
			overlay.viewInfo->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
		}

		overlay.viewInfo->ClrPrintwin();

		picking.pickUnshareShow = false;

		oCNpc::SetNpcAIDisabled(TRUE);
		dynamic_cast<oCGame*>(gameMan->gameSession)->GetSpawnManager()->SetSpawningEnabled(FALSE);
#if ENGINE >= Engine_G2
		zCWorld::s_bAlternateRenderOrder = false;
#endif
		ogame->CamInit();
		//ogame->EnvironmentInit();
		ogame->GetCamera()->connectedVob->SetVobName("EDITOR_CAMERA_VOB");
		ogame->GetCamera()->connectedVob->SetAI(0);
		//ogame->GetCamera()->connectedVob->bbox3D.mins = zVEC3(5, 5, 5);
		//ogame->GetCamera()->connectedVob->bbox3D.maxs = zVEC3(5, 5, 5);
		ogame->GetGameWorld()->AddVob(ogame->GetCamera()->connectedVob);
		ogame->GetCamera()->connectedVob->dontWriteIntoArchive = true;


		if (auto sym = parser->GetSymbol("RX_IsSpacetNet"))
		{
			parser->SetScriptInt("RX_IsSpacetNet", 1);
		}
		/*
		oCNpc::player = (oCNpc*)ogame->GetGameWorld()->CreateVob(zVOB_TYPE_NSC, parser->GetIndex("PC_HERO"));
		player->dontWriteIntoArchive = true;
		player->SetSleeping(TRUE);
		player->SetPhysicsEnabled(FALSE);
		*/

		//ogame->InsertObjectRoutine(0, "FIREPLACE", 0, 0, 1);
		//ogame->InsertObjectRoutine(0, "FIREPLACE", 7, 0, 0);

		levelReady = false;

		// kill gLogStatistics
#if ENGINE == Engine_G1
		*(bool*)0x0085EB00 = false;
#elif ENGINE == Engine_G1A
		*(bool*)0x008A3454 = false;
#elif ENGINE == Engine_G2
		*(bool*)0x008B4590 = false;
#elif ENGINE == Engine_G2A
		*(bool*)0x008C2B50 = false;
#endif


		InitMusicSystem();

		if (theApp.options.GetIntVal("musicZenOff"))
		{
			ToggleMusic(false);
		}

		

		// creates a list of items, pfx: at the first world and after every change of the mods, see ModSwitch.cpp
		if (!theApp.dataFilled)
		{
			theApp.dataFilled = true;


			cmd << "Union: Creating PFX/Items/Sounds/Visuals lists..." << endl;

			static bool classesFilled = false; // the engine always has the same classes

			if (!classesFilled) BuildClassHierarchy();
			classesFilled = true;

			liveFiles.WorldIsOpened();
			(callVoidFunc)GetProcAddress(theApp.module, "ClearResourceLists")(); // they are filled anew after a change of the mods
			objectLists.CreatePFXList();
			objectLists.CreateItemsList();
			objectLists.CreateSoundList();
			objectLists.CreateVisualsList();
			objectLists.CreateMobNameList();
			objectLists.CreateCameraPresetsList();

		}

		RX_Begin(7);
		vobHierarchy.BuildTree();
		RX_End(7);

		worldChanges.ResetReminder();
		worldChanges.Set(false);
		theApp.restorator.GenerateVobsPos();
		//mm.CreateMatTree();
		mf.FillInterfaceData();


		if (theApp.options.GetIntVal("soundZenOff"))
		{
			if (zsound) zsound->StopAllSounds();
		}

		if (theApp.options.GetIntVal("checkBoxSetNearestVobCam"))
		{
			auto pVob = ogame->GetWorld()->SearchVobByName("VOB_SPACER_CAMERA_START");

			if (pVob)
			{
				ogame->GetCameraVob()->SetPositionWorld(pVob->GetPositionWorld() + zVEC3(0, 100, 0));
				//ogame->GetCameraVob()->ResetRotationsWorld();
				//ogame->GetCameraVob()->SetHeadingAtWorld(pVob->GetAtVectorWorld());

				//zVEC3 rot = pVob->trafoObjToWorld.GetEulerAngles() * DEGREE;

				
				//ogame->GetCameraVob()->RotateLocalY(pVob->GetAtVectorWorld());

				/*auto angle0 = Alg_Rad2Deg(pVob->GetAtVectorWorld().GetAngleXZ());
				auto angle1 = pVob->GetAtVectorWorld().GetAngleXY();
				auto angle2 = pVob->GetAtVectorWorld().GetAngleYZ();*/


				//ogame->GetCameraVob()->RotateLocalY(angle0);

				//cmd << "=============" << endl;
				//cmd << angle0 << "/" << angle1 << "/" << angle2 << endl;
				//cmd << pVob->GetAtVectorWorld().ToString() << endl;

				/*cmd << rot.ToString() << endl;

				camMov.yaw = - rot[1] - 90.0f;
				camMov.pitch = 0;
				camMov.lastFrameTime = 0;*/
			}
			else
			{
				zCArray<zCVob*> resultList;
				zCWorld* world = ogame->GetWorld();

				world->SearchVobListByClass(zCVobStartpoint::classDef, resultList, 0);

				if (resultList.GetNumInList() > 0)
				{
					auto pVob = resultList.GetSafe(0);


					ogame->GetCameraVob()->SetPositionWorld(pVob->GetPositionWorld() + zVEC3(0, 100, 0));
					//ogame->GetCameraVob()->SetHeadingAtWorld(pVob->GetAtVectorWorld());

				}
			}
		}

		//autosave timer reset
		mainTimer[TIMER_ID_AUTOSAVE].ResetTime();
		worldChanges.ResetAutoSave();

		

		theApp.nograss.SetPercentFromSettings(true);
		mf.worldWasLoadedOnce = true;
		
		//zerr->SetFilterLevel(10);

		if (theApp.options.GetIntVal("safeOneMode") && theApp.options.GetIntVal("oneModeToggle"))
		{
			SetSelectedTool(TM_ONEMODE);
		}

		
		theApp.rotMod = (zEVobMotionHeading)theApp.options.GetIntVal("rotModStart");


		
	}

	// applied on the first frame when the level is loaded
	void WorldFiles::OnLevelReady()
	{
		if (!levelReady)
		{

			if (ogame->GetCamera() && zCSkyControler::s_activeSkyControler)
			{
				SetTime(12, 0);
				zCTexture::RefreshTexMaxSize(16384);
#if ENGINE >= Engine_G2
				zCSkyControler::s_activeSkyControler->m_fRelightTime = 0;
#endif
				SetRangeVobs();
				SetRangeWorld();
			}

			//zCBspTree::s_renderAllPortals = TRUE;
			//zCBspTree::s_showPortals = TRUE;
#if ENGINE >= Engine_G2
			ogame->GetWorld()->SetWaveAnisEnabled(FALSE);



			zCWorld::s_bAlternateRenderOrder = FALSE;
#endif

			theApp.options.Apply();

			levelReady = true;

			std::cout << "Union: Apply settings for World after loading..." << std::endl;

			PlaySoundGame(ToStr "CS_IAI_ME_ME");


			bboxDecals.OnLevelLoaded();

			// This fixes rendering of zCVobLights help vobs on DX11 after level loading
			if (dx11View.IsActive())
			{
				zCArray<zCVob*> resultList;
				zCWorld* world = ogame->GetWorld();

				world->SearchVobListByClass(zCVobLight::classDef, resultList, 0);

				for (int i = 0; i < resultList.GetNumInList(); i++)
				{
					if (auto pLight = resultList.GetSafe(i))
					{
						//cmd << pLight->GetVobName() << endl;

						pLight->SetVisual(NULL);
					}
				}
			}
		}
	}
}
