// The camera vob: create and select

namespace GOTHIC_ENGINE {

	void CameraManager::OnSelectCameraVob()
	{
		
		cmd << "OnSelectCameraVob" << endl;


		if (blockRename)
		{
			cmd << "block rename" << endl;
			return;
		}
		if (blockUpdateCamWindow)
		{
			cmd << "blockUpdateCamWindow" << endl;
			return;
		}

		if (!cur_cam) return;

		cur_cam->SetDrawEnabled(TRUE);
		cur_cam->Refresh();

		auto tempCam = cur_cam;

		GetProcAddress(theApp.module, "OnCameraClear_Interface")();

		bool autoRename = theApp.options.GetIntVal("bCameraAutoRenameKeys");

		bool renameFound = false;

		for (int i = 0; i < cur_cam->GetNumCamKeys(); i++)
		{
			auto key = cur_cam->posKeys.GetSafe(i);

			if (key)
			{
				zSTRING name = key->GetVobName();

				if (name.Length() == 0 && autoRename)
				{
					//cmd << "Found bad name POS: " + i << endl;

					name = "KEY_POS_" + Z(i + 1);
					key->SetVobName(name);

					renameFound = true;
					blockRename = true;
					auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
					Stack_PushString(name);
					updateName((uint)key);
					
				}

				if (name.Length() == 0)
				{
					name = "KEY_POS_" + Z(i + 1);
				}

				Stack_PushString(name);
				GetProcAddress(theApp.module, "OnInsertSplineKey_Interface")();

				
			}
		}

		for (int i = 0; i < cur_cam->GetNumTargetKeys(); i++)
		{
			auto key = cur_cam->targetKeys.GetSafe(i);

			if (key)
			{
				zSTRING name = key->GetVobName();

				if (name.Length() == 0 && autoRename)
				{
					//cmd << "Found bad name TARGET: " + i << endl;

					name = "KEY_TARGET_" + Z(i + 1);
					key->SetVobName(name);
					auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
					Stack_PushString(name);
					updateName((uint)key);
					renameFound = true;
					blockRename = true;
				}

				if (name.Length() == 0)
				{
					name = "KEY_TARGET_" + Z(i + 1);
				}

				Stack_PushString(name);
				GetProcAddress(theApp.module, "OnInsertTargetKey_Interface")();


			}
		}

		blockRename = false;

		if (renameFound)
		{
			theApp.SetSelectedVob(NULL, "CameraRenameforce");
			GetProcAddress(theApp.module, "OnCameraClear_Interface")();
			print.PrintRed(GetLang("CAMERA_ITEMS_FORCE_RENAME"));

			theApp.SetSelectedVob(tempCam, "RenameSetCamAfter");

			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)tempCam);

			vobProperties.SelectObject(tempCam);
		}

		

		//Stack_PushInt(cur_cam->GetNumCamKeys);
		//GetProcAddress(theApp.module, "OnUpdateMaxKey_Interface")();
	}

	void CameraManager::InsertCam(CString name)
	{
		//cmd << "try to create a new camera: " << name << endl;


		auto parent = theApp.GetSelectedVob();

		if (vobHierarchy.globalParent) parent = vobHierarchy.globalParent;

		if (parent && parent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;
		};

		if (parent && parent->CastTo<zCCSCamera>())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_CAMERA"));

			return;
		};


		zCCSCamera* newcam = new zCCSCamera();
		newcam->SetVobName(name);

		newcam->SetPhysicsEnabled(FALSE);
		newcam->SetSleepingMode(zVOB_AWAKE_DOAI_ONLY);
		newcam->SetDrawEnabled(true);
		newcam->SetCollDetStat(FALSE);
		newcam->SetCollDetDyn(FALSE);
		newcam->adaptToSurroundings = FALSE;
		newcam->targetKeysFOR = zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_WORLD;
		newcam->camKeysFOR = zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_WORLD;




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


		msg_c->referenceVob = newcam;
		msg_t->referenceVob = newcam;

		newcam->OnMessage(msg_c, NULL);
		newcam->OnMessage(msg_t, NULL);

		zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
		zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();


		newcam->SetPositionWorld(pos + dir * 200);
		InsertIntoWorld(newcam, parent);

		newcam->Refresh();

		newcam->SetDrawEnabled(TRUE);
		newcam->Release();


		theApp.SetSelectedVob(newcam, "InsertCam");
		cur_cam = newcam;

	}
}
