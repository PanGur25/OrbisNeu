// The selected vob

namespace GOTHIC_ENGINE {

	zCVob* SpacerApp::GetSelectedVob()
	{
		return this->pickedVob;
	}


	void VobCreator::ToggleInsertBlocked(bool toggle)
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
		vobGroup.OnSelect(vob);

		

		if (vob == NULL)
		{
			mobSlots.Hide();
		}


		if (overlay.viewInfo) overlay.viewInfo->ClrPrintwin();

		
		if (!dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			if (waynetEditor.pickedWaypoint) waynetEditor.pickedWaypoint->SetDrawBBox3D(FALSE);
			if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);


			waynetEditor.pickedWaypoint = NULL;
			waynetEditor.pickedWaypoint2nd = NULL;
		}

		if (!waynetEditor.selectedWpForCreateIsBlocked)
		{
			waynetEditor.selectedWaypointForNet = dynamic_cast<zCVobWaypoint*>(vob);
		}

		// The Sequel has no such model
#if ENGINE != Engine_G1A
		if (!lightEditor.s_pLightSphereMesh)
		{
#if ENGINE >= Engine_G2
			lightEditor.s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS", TRUE);
#else
			lightEditor.s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS");
#endif
		}
#endif
				

		bool wasVobLightSelected = lightEditor.vobLightSelected != nullptr;
		lightEditor.vobLightSelected = dynamic_cast<zCVobLight*>(pickedVob);

		if (lightEditor.vobLightSelected)
		{
			lightEditor.UpdateLightPresetView(lightEditor.vobLightSelected->lightData);

			Stack_PushString(lightEditor.vobLightSelected->lightPresetInUse.ToChar());
			Stack_PushString(lightEditor.vobLightSelected->objectName.ToChar());
			(callVoidFunc)GetProcAddress(theApp.module, "OnSelectLightVob")();

			(selectMoversTab)GetProcAddress(theApp.module, "SelectLightTab")();

			if (worldCompiler.dynLightCompile)
			{
				int light = theApp.options.GetIntVal("lightCompileType");

				worldCompiler.DoCompileLight(light, 15);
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

		waynetEditor.pickedWaypoint = dynamic_cast<zCVobWaypoint*>(pickedVob);

		triggerEditor.moverVob = dynamic_cast<zCMover*>(vob);
		triggerEditor.triggerVob = dynamic_cast<zCTrigger*>(vob);
		triggerEditor.triggerBaseVob = dynamic_cast<zCTriggerBase*>(vob);


		if (options.GetIntVal("selectVobTab") && (dynamic_cast<zCVobWaypoint*>(pickedVob) || dynamic_cast<zCWaypoint*>(pickedVob) || dynamic_cast<zCVobSpot*>(pickedVob)))
		{
			//cmd << "Select ok " << endl;

			(selectMoversTab)GetProcAddress(theApp.module, "SelectWPTab")();
		}

		triggerEditor.SetMover();


		CALL_OnSelectVob(vob);


	}

	MatrixUpdate matrixUpdate;

	// update matrix after we change vob matrix via controls
	void MatrixUpdate::UpdateTimers()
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

	void MatrixUpdate::CallUpdate()
	{

		auto pVob = theApp.GetSelectedVob();

		if (pVob != lastSelectedVob || !lastSelectedVob || !theApp.GetSelectedVob())
		{
			//print.PrintRed("BAD VOB!!!");
			return;
		}

		vobProperties.SelectObject(pVob, true, true);
		
	}
}
