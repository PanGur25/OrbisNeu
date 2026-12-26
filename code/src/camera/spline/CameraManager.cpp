// Camera flights: start, stop, keys, main loop

namespace GOTHIC_ENGINE {

	void CameraManager::Init()
	{
		cur_cam = NULL;
		tempCam = NULL;
		cur_vob = NULL;
		blockUpdateCamWindow = false;
		blockRename = false;
		cameraRun = false;

		hideVisualWhileActive = true;
		timeDurationOnSpacer = 5;


		textView = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
		textView->SetFont("FONT_OLD_10_WHITE.TGA");
		textView->SetFontColor(zCOLOR(255, 255, 255, 255));
		screen->InsertItem(textView);
	}


	void CameraManager::Reset()
	{
		cameraRun = false;
		blockUpdateCamWindow = false;
		blockRename = false;
		cur_cam = NULL;
		tempCam = NULL;
		cur_vob = NULL;
		hideVisualWhileActive = false;

		GetProcAddress(theApp.module, "OnCameraClear_Interface")();
	}

	void CameraManager::OnChangeKey(int key)
	{
		//cmd << "CameraManager::OnChangeKey: " << key << endl;

		if (key > 0)
		{
			if (!cur_cam)
			{
				cur_cam = tempCam;
			}
			
			if (!cur_cam)
			{
				return;
			}

			zCVob* v = NULL;

			if(cur_cam->camKeysFOR == zCCSCamera::zCAMTRJ_KEY_FOR_OBJECT) {
#if ENGINE >= Engine_G2
				zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE);
#else

				zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate();

				msg_c->referenceName = "";
				msg_c->referenceVob = NULL;
				msg_c->isDeleted = FALSE;
				msg_c->subType = zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE;

#endif
				if (!v) msg_c->MD_SetVobParam(cur_cam);
				else	msg_c->MD_SetVobParam(v);

				cur_cam->OnMessage(msg_c, NULL);
			}

			if (cur_cam->targetKeysFOR == zCCSCamera::zCAMTRJ_KEY_FOR_OBJECT) {


#if ENGINE >= Engine_G2
				zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE);
#else

				zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate();

				msg_t->referenceName = "";
				msg_t->referenceVob = NULL;
				msg_t->isDeleted = FALSE;
				msg_t->subType = zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE;

#endif



				if (!v) msg_t->MD_SetVobParam(cur_cam);
				else	msg_t->MD_SetVobParam(v);

				if (cur_cam->GetNumTargetKeys() == 0) lastPresetAutoAddKF = TRUE;
				else								  lastPresetAutoAddKF = FALSE;

				cur_cam->OnMessage(msg_t, NULL);

			}

			zCCSCamera_EventMsg* msg = new zCCSCamera_EventMsg(zCCSCamera_EventMsg::EV_GOTO_KEY);
			msg->time = timeDurationOnSpacer;
			msg->key = key;
			msg->kfType = KF_CAM;
			cur_cam->OnMessage(msg, NULL);
			cur_cam->SetShowVisual(FALSE);

			cur_cam = NULL;
		}
	}

	void CameraManager::OnRun()
	{
		if (!cur_cam || cameraRun) return;

		zCVob* v = 0;


		if (cur_cam->autoCamFocusVobName.Length() > 0)
		{

			v = ogame->GetWorld()->SearchVobByName(cur_cam->autoCamFocusVobName);	
			//cmd << "vob found!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
			//print.PrintRed("Vob found: " + v->GetVobName());
		}
		else
		{
			//print.PrintRed("NO VOB!");
		}


		cur_cam->GetEM()->Clear();

		if (cur_cam->camKeysFOR == zCCSCamera::zCAMTRJ_KEY_FOR_OBJECT)
		{

#if ENGINE >= Engine_G2
			zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE);
#else

			zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate();

			msg_c->referenceName = "";
			msg_c->referenceVob = NULL;
			msg_c->isDeleted = FALSE;
			msg_c->subType = zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE;

#endif

			

			if (!v) msg_c->MD_SetVobParam(cur_cam);
			else	msg_c->MD_SetVobParam(v);

			cur_cam->OnMessage(msg_c, NULL);
		}

		if (cur_cam->targetKeysFOR == zCCSCamera::zCAMTRJ_KEY_FOR_OBJECT)
		{
			

#if ENGINE >= Engine_G2
			zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE);
#else

			zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate();

			msg_t->referenceName = "";
			msg_t->referenceVob = NULL;
			msg_t->isDeleted = FALSE;
			msg_t->subType = zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE;

#endif

			if (!v) msg_t->MD_SetVobParam(cur_cam);
			else	msg_t->MD_SetVobParam(v);

			if (cur_cam->GetNumTargetKeys() == 0) lastPresetAutoAddKF = TRUE;
			else								  lastPresetAutoAddKF = FALSE;

			cur_cam->OnMessage(msg_t, NULL);

		}

		cur_cam->Refresh();

		zCCSCamera_EventMsg* msg = new zCCSCamera_EventMsg(zCCSCamera_EventMsg::EV_PLAY);
		lastPresetTime = cur_cam->totalTime;

		//cmd << "Run: time " << timeDurationOnSpacer << " Hide: " << hideVisualWhileActive << endl;
		msg->time = timeDurationOnSpacer;


		/*
		cmd << "ignoreFORVobRotTarget: " << cur_cam->ignoreFORVobRotTarget << endl;
		cmd << "ignoreFORVobRotCam: " << cur_cam->ignoreFORVobRotCam << endl;
		cmd << "queuedVob: " << (int)cur_cam->queuedVob << endl;
		cmd << "actTargetFocus: " << cur_cam->actTargetFocus.ToString() << endl;
		cmd << "triggerQueued: " << cur_cam->triggerQueued << endl;
		cmd << "targetKeysRefVob: " << (int)cur_cam->targetKeysRefVob << endl;
		cmd << "camKeysRefVob: " << (int)cur_cam->camKeysRefVob << endl;
		*/

		if (cur_cam->targetKeys.GetNumInList() > 0)
		{
			//print.PrintGreen("Target: " + Z cur_cam->targetKeys.GetNumInList());

		}
		if (v)
		{
			cur_cam->triggerQueued = true;
			cur_cam->queuedVob = v;
		}
		else
		{
			
			/*
			cur_cam->triggerQueued = false;
			cur_cam->queuedVob = NULL;
			cur_cam->targetKeysRefVob = NULL;
			cur_cam->camKeysRefVob = NULL;
			cur_cam->actTargetFocus = zVEC3(0, 0, 0);
			cur_cam->hasBeenTriggered = FALSE;
			cur_cam->hasBeenUntriggered = FALSE;
			cur_cam->actTimeCam = 0;
			cur_cam->initialPoseCamRefVob = Alg_Identity3D();
			cur_cam->initialPoseTargetRefVob = Alg_Identity3D();

			cur_cam->csTime = 0;
			cur_cam->started = FALSE;
			cur_cam->paused = FALSE;

			print.PrintRed("reset");

			cur_cam->camRefVobPose.SetInertiaPos(0.2F);
			cur_cam->targetRefVobPose.SetInertiaPos(0.2F);

			cur_cam->Reset();
			*/
		}


		
		
		cur_cam->OnMessage(msg, NULL);
		

	

		if (hideVisualWhileActive)
		{
			cur_cam->SetShowVisual(FALSE);

			hideHelpVisualsTemp = zCVob::s_showHelperVisuals;
			zCVob::s_showHelperVisuals = FALSE;
		}


		tempCam = cur_cam;

		blockUpdateCamWindow = true;
		theApp.SetSelectedVob(NULL, "Cam OnRun");
		blockUpdateCamWindow = false;
		cameraRun = true;
	}

	void CameraManager::OnStop()
	{

		cur_cam = tempCam;

		if (cur_cam == 0) return;


#if ENGINE >= Engine_G2
		zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE);
		zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate(zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE);
#else

		zCCSCamera_EventMsgActivate* msg_t = new zCCSCamera_EventMsgActivate();

		msg_t->referenceName = "";
		msg_t->referenceVob = NULL;
		msg_t->isDeleted = FALSE;
		msg_t->subType = zCCSCamera_EventMsgActivate::EV_SETTARGETREFERENCE;


		zCCSCamera_EventMsgActivate* msg_c = new zCCSCamera_EventMsgActivate();

		msg_c->referenceName = "";
		msg_c->referenceVob = NULL;
		msg_c->isDeleted = FALSE;
		msg_c->subType = zCCSCamera_EventMsgActivate::EV_SETCAMREFERENCE;

#endif

		

		if (lastPresetAutoAddKF) msg_t->MD_SetVobParam(0);
		else					 msg_t->MD_SetVobParam(cur_cam);

		msg_c->MD_SetVobParam(cur_cam);

		if (cur_cam->GetNumTargetKeys()>0) cur_cam->OnMessage(msg_t, NULL);

		cur_cam->OnMessage(msg_c, NULL);
		cur_cam->OnMessage(msg_t, NULL);

		zCCSCamera_EventMsg* msg = new zCCSCamera_EventMsg(zCCSCamera_EventMsg::EV_STOP);
		cur_cam->OnMessage(msg, NULL);

		cur_cam->totalTime = lastPresetTime;

		cur_cam->SetShowVisual(TRUE);

		cameraRun = false;

		if (hideVisualWhileActive && hideHelpVisualsTemp)
		{
			zCVob::s_showHelperVisuals = TRUE;
		}

		theApp.SetSelectedVob(cur_cam, "CamStop");
	}

	void CameraManager::Loop()
	{


		if (!cur_cam && textView)
		{
			textView->ClrPrintwin();
		}
		else if (cur_cam && textView)
		{
			auto pCamera = ogame->GetCamera();

			if (!pCamera) return;


			textView->ClrPrintwin();

			if (cameraRun) return;
			/*
			for (int i = 0; i < cur_cam->GetNumCamKeys() - 1; i++)
			{
				auto key1 = cur_cam->posKeys.GetSafe(i);
				auto key2 = cur_cam->posKeys.GetSafe(i+1);

				if (key1 && key2)
				{
					auto start = key1->GetPositionWorld();
					auto end = key2->GetPositionWorld();

					zlineCache->Line3D(start, end, GFX_RED, TRUE);
				}
			}
			*/

			bool endOrStartIndex = false;

			for (int i = 0; i < cur_cam->GetNumCamKeys(); i++)
			{
				auto key = cur_cam->posKeys.GetSafe(i);
				
				if (key)
				{
					auto start = key->GetPositionWorld();
					auto end = start + zVEC3(0, 50, 0);
					auto text = key->GetVobName();

					if (text.Length() == 0)
					{
						text = "KEY_POS_" + Z (i+1);
					}

					endOrStartIndex = false;

					if (i == 0)
					{
						text += " (START)";
						endOrStartIndex = true;
					}
					else if (i == cur_cam->GetNumCamKeys() - 1)
					{
						text += " (END)";
						endOrStartIndex = true;
					}

					zlineCache->Line3D(start, end, GFX_RED, TRUE);


					zVEC3 vWorldPos = end + zVEC3(0, 10, 0);

					// transform the world position to pixels on screen
					float fPixelPosX = FLT_MAX, fPixelPosY = FLT_MAX;
					if (vWorldPos[0] != FLT_MAX) {
						pCamera->Activate();
						zVEC3 vec = pCamera->camMatrix * vWorldPos;
						if (vec[2] > 0)
							pCamera->Project(&vec, fPixelPosX, fPixelPosY);
					}

					if (fPixelPosX != FLT_MAX) {
						fPixelPosX -= screen->nax(screen->FontSize(text) / 2);
						int x = screen->anx(fPixelPosX);
						int y = screen->any(fPixelPosY);

						zClamp(y, screen->FontY(), 8191 - screen->FontY());
						zClamp(x, 0, 8191 - screen->FontSize(text));

						if (endOrStartIndex)
						{
							textView->SetFontColor(GFX_YELLOW);
						}
						else
						{
							textView->SetFontColor(GFX_WHITE);
						}

						textView->Print(x, y, text);
					}

				}
			}

			for (int i = 0; i < cur_cam->GetNumTargetKeys(); i++)
			{
				auto key = cur_cam->targetKeys.GetSafe(i);

				if (key)
				{
					auto start = key->GetPositionWorld();
					auto end = start + zVEC3(0, 50, 0);
					auto text = key->GetVobName();


					endOrStartIndex = false;

					if (text.Length() == 0)
					{
						text = "KEY_TARGET_" + Z (i+1);
					}

					if (i == 0)
					{
						text += " (START)";
						endOrStartIndex = true;
					}
					else if (i == cur_cam->GetNumTargetKeys() - 1)
					{
						text += " (END)";
						endOrStartIndex = true;
					}

					zlineCache->Line3D(start, end, GFX_GREEN, TRUE);


					zVEC3 vWorldPos = end + zVEC3(0, 10, 0);

					// transform the world position to pixels on screen
					float fPixelPosX = FLT_MAX, fPixelPosY = FLT_MAX;
					if (vWorldPos[0] != FLT_MAX) {
						pCamera->Activate();
						zVEC3 vec = pCamera->camMatrix * vWorldPos;
						if (vec[2] > 0)
							pCamera->Project(&vec, fPixelPosX, fPixelPosY);
					}

					if (fPixelPosX != FLT_MAX) {
						fPixelPosX -= screen->nax(screen->FontSize(text) / 2);
						int x = screen->anx(fPixelPosX);
						int y = screen->any(fPixelPosY);

						zClamp(y, screen->FontY(), 8191 - screen->FontY());
						zClamp(x, 0, 8191 - screen->FontSize(text));

						if (endOrStartIndex)
						{
							textView->SetFontColor(GFX_GREEN);
						}
						else
						{
							textView->SetFontColor(GFX_WHITE);
						}
						textView->Print(x, y, text);
					}

				}
			}
		}
	}
}
