// Selection of a vob with the mouse

namespace GOTHIC_ENGINE {

	Picking picking;

	bool Picking::IsInputBlocked()
	{
		// the main window has the focus also while its fields are being typed in, so the interface is asked
		static auto blocked = (intFuncPointer)GetProcAddress(theApp.module, "IsSceneInputBlocked");
		return !blocked || blocked() != 0;
	}

	SpacerWorkMode Picking::GetPickMode()
	{
		return (SpacerWorkMode)theApp.options.GetIntVal("bToggleWorkMode");
	}

	void Picking::PickMaterial()
	{
		if (!TryPickMouse() || theApp.camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT)
		{
			return;
		}

		mm.OnPick(pickTryEntry.ax, pickTryEntry.ay);
	}

	zVEC2 Picking::GetMousePosVirt()
	{
		POINT  cur;
		_GetCursorPos(&cur);

		RECT rect;
		GetWindowRect(hWndApp, &rect);

		float rw = rect.right - rect.left;
		float rh = rect.bottom - rect.top;


		float ax = (float)cur.x / rw * (float)zrenderer->vid_xdim;
		float ay = (float)cur.y / rh * (float)zrenderer->vid_ydim;


		ax = screen->anx(ax);
		ay = screen->any(ay);

		zVEC2 result;


		result.n[0] = ax;
		result.n[1] = ay;

		//print.PrintRed(Z ax + " " + Z ay);

		return result;
	}

	// Mouse try pick on scene
	bool Picking::TryPickMouse()
	{
		POINT  cur;
		_GetCursorPos(&cur);

		RECT rect;
		GetWindowRect(hWndApp, &rect);

		float rw = rect.right - rect.left;
		float rh = rect.bottom - rect.top;


		float ax = (float)cur.x / rw * (float)zrenderer->vid_xdim;
		float ay = (float)cur.y / rh * (float)zrenderer->vid_ydim;

		pickTryEntry.allowed = true;
		pickTryEntry.ax = ax;
		pickTryEntry.ay = ay;

		if (pickTryEntry.ay <= 0) pickTryEntry.allowed = false;

		static auto checkInterfaceBlock = (intFuncPointer)GetProcAddress(theApp.module, "IsClickBlocked");


		if (checkInterfaceBlock() || rendererMenu.BlocksInput())
		{
			pickTryEntry.allowed = false;
		}

		//cmd << "Allowed: " << pickTryEntry.allowed  << endl;

		//print.PrintRed(Z ax + " " + Z ay + " " + Z pickTryEntry.allowed);

		return pickTryEntry.allowed;
	}

	struct PickVobStruct
	{
		zCVob* vob;
		zVEC3 interPos;
	};

	zBOOL Picking::PickSceneNew(zCCamera& cam, int xscr, int yscr, zREAL rayLength)
	{
		zCWorld* wld = ogame->GetWorld();

		if (!wld) return FALSE;

		const zVALUE RAY_DIST = 600000.0F;

		cam.Activate();	

		zPOINT3 ray00, ray, p;

		cam.camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam.BackProject(xscr, yscr, p);				
		p = cam.camMatrixInv * p;					
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		wld->traceRayReport.Clear();
		wld->traceRayIgnoreVobFlag = TRUE;

		int	traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		zBOOL hit = wld->TraceRayNearestHit(ray00, ray, (zCVob*)0, traceFlags);
		wld->traceRayIgnoreVobFlag = FALSE;




		zCArray <PickVobStruct*> searchList;

		int bBoxSize = 3000;
		int radius_sp = 700;
		zCArray<zCVob*> baseVobList;
		zTBBox3D box;
		zVEC3 posToPlace = ogame->GetCameraVob()->GetPositionWorld();
		auto camVob = ogame->GetCamera()->GetVob();

		box.maxs = posToPlace + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = posToPlace - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);

		int showHelpVobs = theApp.options.GetIntVal("showHelpVobs");


		for (int i = 0; i < baseVobList.GetNumInList(); i++) {

			zCVob* vob = baseVobList[i];

			if (vob &&
				(		vob != ogame->GetCameraVob()
					&& !dynamic_cast<zCVobLight*>(vob)
					&& ! dynamic_cast<zCVobLevelCompo*>(vob)
					&& ! dynamic_cast<zCZone*>(vob)
					&& ! (vob->GetVisual() && (vob->GetVisual()->GetVisualName().Contains(".pfx") || vob->GetVisual()->GetVisualName().Contains(".PFX")))
					&& vob != helperVobs.currentVobRender
					&& vob != pfxManager.testVob
				)
			)
			{

				if (!showHelpVobs && (dynamic_cast<zCVobSpot*>(vob) || dynamic_cast<zCVobWaypoint*>(vob)))
				{
					continue;
				}

				zVEC3 sphInt = IsSphIntersect(camVob->GetPositionWorld(), vob->GetPositionWorld(), ray, radius_sp);

				//if (sphInt != NULL)
				{
					auto entry = new PickVobStruct();

					entry->vob = vob;
					entry->interPos = sphInt;

					searchList.InsertEnd(entry);
				}

				
			}
		}



		
		if (hit)
		{
			cmd << "Inter point found" << endl;
		}
		else
		{
			cmd << "Inter point NOT FOUND" << endl;
		}

		int i_num = 0;
		int dist = 10e9;

		if (hit)
		{
			for (int i = 0; i < searchList.GetNumInList(); i++)
			{
				auto entry = searchList[i];
				auto vob = entry->vob;

				/*
				if (vob->GetVisual())
				{
				cmd << vob->GetVobName() << " Visual: " << vob->GetVisual()->GetVisualName() << endl;
				}
				else
				{
				cmd << vob->GetVobName() << " No visual:" << endl;
				}
				*/

				int cur_dist = vob->GetPositionWorld().Distance(wld->traceRayReport.foundIntersection);

				if (cur_dist < dist)
				{
					dist = cur_dist;
					i_num = i;
				}


			}
		}

		cmd << "Distance: " << dist << endl;

		wld->traceRayReport.Clear();

		if (searchList.GetNumInList() > 0)
		{
			wld->traceRayReport.foundVob = searchList[i_num]->vob;
		}

		
		searchList.DeleteListDatas();

		return true;
	}

	void Picking::PickVobNew(bool ctrlUsed)
	{
		auto cam = ogame->GetCamera();
		float rayLength = -1;
		auto world = ogame->GetWorld();

		const zVALUE RAY_DIST = 60000.0f;

		cam->Activate();

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		world->traceRayReport.Clear();
		world->traceRayIgnoreVobFlag = TRUE;
		int	traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		if (ctrlUsed)
		{
			traceFlags |= zTRACERAY_VOB_BBOX;
			//traceFlags |= zTRACERAY_VOB_OBB;
		}
		
		//traceFlags |= zTRACERAY_VOB_OBB;
		//const 
		//world->traceRayIgnoreVobFlag = FALSE;

		zCArray<zCVob*> ignoreList;
		vobHiding.AddTo(ignoreList);
		EffectPick effects(ray00, ray);
		ShapePick shapes(ray00, ray);
		if (!ctrlUsed) shapes.Find(); // with Ctrl the boxes count, there everything near is wanted

		//cmd << "KeyCtrl: " << ctrlUsed << endl;
		
		zCVob* pFoundVob = NULL;

		while (true)
		{
			zBOOL hit = world->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);


			pFoundVob = world->traceRayReport.foundVob;

			if (!pFoundVob)
			{
				break;
			}


			if (pFoundVob)
			{

				zCVisual* visual = pFoundVob->GetVisual();

				if (visual)
				{
					//cmd << "Try Visual: " + visual->GetVisualName() << endl;
				}

				auto wp = pFoundVob->CastTo<zCVobWaypoint>();
				auto fp = pFoundVob->CastTo<zCVobSpot>();

				// ignore there vobs
				if (pFoundVob == pfxManager.testVob 
					|| pFoundVob == helperVobs.currentVobRender 
					|| pFoundVob == helperVobs.currenItemRender
					|| pFoundVob == bboxEditor.bboxMaxsVob || pFoundVob == bboxEditor.bboxMinsVob || pFoundVob == helperVobs.floorVob || pFoundVob == ogame->GetCameraVob() || IsSpacerVob(pFoundVob))
				{
					/*
					cmd << "protect vob" << endl;

					cmd << "pFoundVob" << Z (int)pFoundVob  << endl;
					cmd << "pfxManager.testVob" << Z(int)pfxManager.testVob << endl;
					cmd << "currentVobRender" << Z(int)currentVobRender << endl;
					cmd << "currenItemRender" << Z(int)currenItemRender << endl;
					cmd << "bboxMaxsVob" << Z(int)bboxMaxsVob << endl;
					cmd << "bboxMinsVob" << Z(int)bboxMinsVob << endl;
					cmd << "floorVob" << Z(int)floorVob << endl;
					cmd << "ogame->GetCameraVob()" << Z(int)ogame->GetCameraVob() << endl;

					*/
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				if (visual && ctrlUsed && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1))
				{
					ignoreList.InsertEnd(pFoundVob);
					//cmd << "ignore pfx" << endl;
					continue;
						
				}

				if (effects.Take(pFoundVob))
				{
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				if (!ctrlUsed && ShapePick::IsMine(pFoundVob))
				{
					shapes.Remember(world->traceRayReport);
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}
				
				
				if (ctrlUsed)
				{
					float angle = GetAngleBetweenVectors(ogame->GetCameraVob()->GetAtVectorWorld(), (pFoundVob->GetPositionWorld() - ogame->GetCameraVob()->GetPositionWorld()).Normalize());
					float fovH = ogame->GetCamera()->fovH * 180 / PI;

					//print.PrintRed(Z angle + "/" + Z fovH + "/" + Z (fovH / 2 + 10));

					if (angle >= fovH / 2 + 10)
					{
						ignoreList.InsertEnd(pFoundVob);
						continue;
					}
				}

				//cmd << "Vob found: " << endl;
				break;
				
			}

		}


		shapes.PutInFront(world->traceRayReport);
		pFoundVob = world->traceRayReport.foundVob;

		if (zCVob* effect = effects.GetInFront(world->traceRayReport))
		{
			pFoundVob = effect;
			world->traceRayReport.foundVob = effect;
		}

		if (!pFoundVob && ctrlUsed)
		{
			//cmd << "try new selection" << endl;
			ogame->GetWorld()->traceRayReport.foundVob = TrySpherePick();
		}
		/*
		cmd << "traceRayVobList: " <<  world->traceRayVobList.GetNum() << endl;


		for (int i = 0; i < world->traceRayVobList.GetNum(); i++)
		{
			zCVisual* visual = world->traceRayVobList.GetSafe(i)->GetVisual();

			if (visual)
			{
				cmd << "List Visual: " << visual->GetVisualName() << endl;
			}
		}
		*/

		
		world->traceRayIgnoreVobFlag = false;

		
		//cmd << "========" << endl;
	}

	void Picking::PickVob()
	{

		//cmd << "Error 0" << endl;

		if (!TryPickMouse() || !zCVob::s_renderVobs || theApp.camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT)
		{
			//print.PrintRed("Error: 1");
			return;
		}

		bool ctrlKeyPressed = zinput->KeyPressed(KEY_LCONTROL);
		const bool shift = zinput->KeyPressed(KEY_LSHIFT) || zinput->KeyPressed(KEY_RSHIFT);

		if (filterPickVobIndex != 0)
		{
			PickVobFilter();
		}
		else
		{

			//cmd << "Error 1: " << ctrlKeyPressed << endl;
			PickVobNew(ctrlKeyPressed);
		}

		// optional overlap menu: several vobs share the pick ray, let the
		// user choose instead of auto-selecting the nearest hit; the active
		// Vob Selection filter is applied to the menu candidates
		bool pickMenuDebug = false; // TEMP: trace showPickMenu until verified in game

		if (!ctrlKeyPressed && !shift) // with Shift the vob goes into the group at once
		{
			int pickMenu = theApp.options.GetIntVal("showPickMenu");

			if (pickMenuDebug)
				cmd << "[PICK] click: showPickMenu=" << pickMenu << " filter=" << filterPickVobIndex << endl;

			if (pickMenu)
			{
				zCVob* normalHit = ogame->GetWorld()->traceRayReport.foundVob;

				if (TryShowPickMenu(normalHit))
					return;
			}
		}

		//ogame->GetWorld()->PickScene(*ogame->GetCamera(), pickTryEntry.ax, pickTryEntry.ay, -1);		


		zCVob* foundVob = ogame->GetWorld()->traceRayReport.foundVob;

		ogame->GetWorld()->traceRayReport.Clear();

		if (!shift && theApp.pickedVob == foundVob && theApp.pickedVob != NULL)
		{
			vobGroup.Clear(); // a click on the active vob leaves only this one
			return;
		}



		oCVisualFX* pVisualVob = dynamic_cast<oCVisualFX*>(foundVob);
		

		if (pVisualVob)
		{
			
			oCItem* pItem = dynamic_cast<oCItem*>(pVisualVob->origin);

			if (pItem)
			{
				foundVob = pVisualVob->origin;
			}

		}



		/*
		if (foundVob && zinput->KeyPressed(KEY_LCONTROL))
		{
			zCVisual* visual = foundVob->GetVisual();

			if (visual && (visual->GetVisualName().Search(".PFX", 1) == -1 || visual->GetVisualName().Search(".pfx", 1) == -1))
			{
				foundVob = NULL;
			}
		}
		*/

		


		if (shift)
		{
			zCVobWaypoint* const waypoint = dynamic_cast<zCVobWaypoint*>(foundVob);

			// two points which are to be connected
			if (waypoint && !vobGroup.IsActive() && dynamic_cast<zCVobWaypoint*>(theApp.pickedVob) && waypoint != theApp.pickedVob)
			{
				waynetEditor.pickedWaypoint2nd = waypoint;
			}
			else if (IsForGroup(foundVob)) vobGroup.Toggle(foundVob);
		}
		else
		{

			ApplyPickSelection(foundVob);

		}


		if (!theApp.pickedVob)
		{
			//(callVoidFunc)GetProcAddress(theApp.module, "ClearSelectedObjectInObjTree")();
		}



	}

	// Selection part of a completed pick; also used by the overlap menu
	// (Extern_SelectVobFromMenu) when the user chooses a candidate vob
	void Picking::ApplyPickSelection(zCVob* foundVob)
	{
		if ((theApp.pickedVob != foundVob && theApp.pickedVob != NULL))
		{
			theApp.pickedVob->drawBBox3D = false;
		}

		theApp.SetSelectedVob(foundVob, "PickSingle");

		if (theApp.pickedVob)
		{
			std::cout << "Union: OnSelectVob " << GetVobName(theApp.pickedVob) << " Parent: " << theApp.pickedVob->GetParent() << std::endl;

			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)theApp.pickedVob);
		}
		vobProperties.SelectObject(theApp.pickedVob, false);
	}
}
