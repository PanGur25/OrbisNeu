// The selected vob

namespace GOTHIC_ENGINE {

	zCVob* SpacerApp::GetSelectedVob()
	{
		return this->pickedVob;
	}


	void SpacerApp::ToggleInsertBlocked(bool toggle)
	{
		
		
	}

	void SpacerApp::OnVobMovement(zCVob* vob)
	{
		if (vob)
		{
			
		}
	}
	

	void SpacerApp::SetSelectedVob(zCVob* vob, zSTRING funcName)
	{

		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			return;
		}
		
		// if we deselect vob and we have selected one, remove bbox drawing
		if (pickedVob && !vob)
		{
			pickedVob->SetDrawBBox3D(FALSE);
		}

		pickedVob = vob;

		

		if (vob == NULL)
		{
			HideMobInterHelpVobs();
		}


		if (viewInfo) viewInfo->ClrPrintwin();

		
		if (!dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			if (theApp.pickedWaypoint) theApp.pickedWaypoint->SetDrawBBox3D(FALSE);
			if (theApp.pickedWaypoint2nd) theApp.pickedWaypoint2nd->SetDrawBBox3D(FALSE);


			pickedWaypoint = NULL;
			pickedWaypoint2nd = NULL;
		}

		if (!selectedWpForCreateIsBlocked)
		{
			selectedWaypointForNet = dynamic_cast<zCVobWaypoint*>(vob);
		}

		if (!s_pLightSphereMesh)
		{
#if ENGINE >= Engine_G2
			s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS", TRUE);
#else
			s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS");
#endif
		}
				

		bool wasVobLightSelected = vobLightSelected != nullptr;
		vobLightSelected = dynamic_cast<zCVobLight*>(pickedVob);

		if (vobLightSelected)
		{
			theApp.UpdateLightPresetView(vobLightSelected->lightData);

			Stack_PushString(vobLightSelected->lightPresetInUse.ToChar());
			Stack_PushString(vobLightSelected->objectName.ToChar());
			(callVoidFunc)GetProcAddress(theApp.module, "OnSelectLightVob")();

			(selectMoversTab)GetProcAddress(theApp.module, "SelectLightTab")();

			if (dynLightCompile)
			{
				int light = theApp.options.GetIntVal("lightCompileType");

				theApp.DoCompileLight(light, 15);
				PlaySoundGame(ToStr "CS_IAI_ME_ME");
			}
		}
		else if (wasVobLightSelected)
		{
			(callVoidFunc)GetProcAddress(theApp.module, "OnDeselectLightVob")();
		}

		if (auto pCam = dynamic_cast<zCCSCamera*>(pickedVob))
		{
			camMan.cur_cam = pCam;
			GetProcAddress(theApp.module, "SelectCameraTab")();

			camMan.OnSelectCameraVob();

			Stack_PushInt(1);
			GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
		}
		else if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(pickedVob))
		{
			if (pKey->cscam)
			{
				camMan.cur_cam = pKey->cscam;
				GetProcAddress(theApp.module, "SelectCameraTab")();

				camMan.OnSelectCameraVob();

				Stack_PushInt(1);
				GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
			}
			
		}
		else if (pickedVob == NULL)
		{
			if (camMan.cur_cam)
			{
				camMan.cur_cam->SetDrawEnabled(FALSE);
				camMan.cur_cam = NULL;
			}
			else
			{
				//cmd << "================ NO CAM 1" << endl;
			}
			
			//cmd << "no pick camera, clear" << endl;

			if (!camMan.blockUpdateCamWindow)
			{
				GetProcAddress(theApp.module, "OnCameraClear_Interface")();
			}
			
		}
		else
		{
			if (camMan.cur_cam)
			{
				camMan.cur_cam->SetDrawEnabled(FALSE);
				camMan.cur_cam = NULL;
			}
			else
			{
				//cmd << "================ NO CAM  2" << endl;
			}
			
			GetProcAddress(theApp.module, "OnCameraClear_Interface")();

			Stack_PushInt(0);
			GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
			
		}

		pickedWaypoint = dynamic_cast<zCVobWaypoint*>(pickedVob);

		moverVob = dynamic_cast<zCMover*>(vob);
		triggerVob = dynamic_cast<zCTrigger*>(vob);
		triggerBaseVob = dynamic_cast<zCTriggerBase*>(vob);


		if (options.GetIntVal("selectVobTab") && (dynamic_cast<zCVobWaypoint*>(pickedVob) || dynamic_cast<zCWaypoint*>(pickedVob) || dynamic_cast<zCVobSpot*>(pickedVob)))
		{
			//cmd << "Select ok " << endl;

			(selectMoversTab)GetProcAddress(theApp.module, "SelectWPTab")();
		}

		SetMover();


		CALL_OnSelectVob(vob);


	}

	// update matrix after we change vob matrix via controls
	void SpacerApp::UpdateMatrix::UpdateTimers()
	{
		if (!active)
		{
			return;
		}

		if (!theApp.GetSelectedVob())
		{
			//print.PrintRed("NULL VOB");
			ResetMatrixUpdate();
			return;
		}

		timeSince -= ztimer->frameTimeFloat;

		if (timeSince < 0) timeSince = 0;

		if (timeSince == 0)
		{
			CallUpdate();
			ResetMatrixUpdate();
		}
	}

	void SpacerApp::UpdateMatrix::CallUpdate()
	{

		auto pVob = theApp.GetSelectedVob();

		if (pVob != lastSelectedVob || !lastSelectedVob || !theApp.GetSelectedVob())
		{
			//print.PrintRed("BAD VOB!!!");
			return;
		}

		theApp.SelectObject(pVob, true, true);
		
	}
}
