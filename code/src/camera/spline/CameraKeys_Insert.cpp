// Keys of a camera flight: insert

namespace GOTHIC_ENGINE {

	//Extern_InsertNewTargetKey

	void CameraManager::InsertNewTargetKey()
	{
		//cmd << "InsertNewTargetKey" << endl;
		int foundPos = -1;


		blockUpdateCamWindow = true;
		if (cur_cam)
		{
			zCVob* v = NULL;// ogame->GetWorld()->SearchVobByName(cur_cam->autoCamFocusVobName);

			if (cur_cam->targetKeysFOR == zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_OBJECT && !v)
			{

				print.PrintRed(GetLang("CANT_APPLY_CAMERA_NEWKEY"));
				return;
			}
			zCCamTrj_KeyFrame*	parentKeyframe = dynamic_cast<zCCamTrj_KeyFrame*>(cur_cam);

			parentKeyframe = NULL;

			if (parentKeyframe)
			{
				if (parentKeyframe->type == KF_TARGET)
				{
					foundPos = cur_cam->SearchTargetKey(parentKeyframe);
				}
				else if (parentKeyframe->type == KF_CAM)
				{
					foundPos = cur_cam->SearchCamKey(parentKeyframe);
				}
				else
				{
					return;
				}

			}


			zCCamTrj_KeyFrame* newkey = new zCCamTrj_KeyFrame();

			newkey->SetCollDetStat(FALSE);
			newkey->SetCollDetDyn(FALSE);
			newkey->type = KF_TARGET;
			zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
			zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

			newkey->SetPositionWorld(pos + dir * 200);

			newkey->SetVobName("KEY_TARGET_" + Z(cur_cam->GetNumTargetKeys() + 1));

			//cmd << "Set new target key: " << newkey->GetVobName() << endl;
			cur_cam->Refresh();
			InsertIntoWorld(newkey, cur_cam);
			cur_cam->Refresh();

			if (!cur_cam)
			{
				cmd << "NO CAM!!!!!!!!!! " << endl;
			}
			//cmd << "InsertIntoWorld target ok " << endl;

			if (cur_cam->GetNumTargetKeys() == 0)
			{
				//cmd << "InsertTargetKey " << endl;
				cur_cam->InsertTargetKey(newkey);
			}
			else
			{
				if (parentKeyframe) {
					cur_cam->InsertTargetKeyAtPos(newkey, foundPos + 1);
				}
				else
				{
					//cmd << "InsertTargetKeyAtPos " << cur_cam->GetNumTargetKeys() << endl;
					cur_cam->InsertTargetKeyAtPos(newkey, cur_cam->GetNumTargetKeys()); // Mitten drin einfuegen
				}
			}

			newkey->SetShowVisual(TRUE);
			newkey->Release();

			cur_cam->Refresh();
			//cmd << "Insert target ok.. .try to add into c# list" << endl;

			Stack_PushString(newkey->GetVobName());
			(callVoidFunc)GetProcAddress(theApp.module, "OnInsertTargetKey_Interface")();
		}

		blockUpdateCamWindow = false;
	}
	void CameraManager::InsertNewSplineKey()
	{
		//cmd << "InsertNewSplineKey" << endl;
		int foundPos = -1;
		

		blockUpdateCamWindow = true;
		if (cur_cam)
		{

			zCVob* v = NULL; // ogame->GetWorld()->SearchVobByName(cur_cam->autoCamFocusVobName);

			if (cur_cam->camKeysFOR == zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_OBJECT && !v)
			{

				print.PrintRed(GetLang("CANT_APPLY_CAMERA_NEWKEY"));
				return;
			}
			

			zCCamTrj_KeyFrame*	parentKeyframe = dynamic_cast<zCCamTrj_KeyFrame*>(cur_cam);

			parentKeyframe = NULL;

			if (parentKeyframe)
			{
				if (parentKeyframe->type == KF_TARGET)
				{
					foundPos = cur_cam->SearchTargetKey(parentKeyframe);
				}
				else if (parentKeyframe->type == KF_CAM)
				{
					foundPos = cur_cam->SearchCamKey(parentKeyframe);
				}
				else
				{
					return;
				}

			}

			
			zCCamTrj_KeyFrame* newkey = new zCCamTrj_KeyFrame();

			newkey->SetCollDetStat(FALSE);
			newkey->SetCollDetDyn(FALSE);

			zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
			zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

			newkey->SetPositionWorld(pos + dir * 200);

			newkey->SetVobName("KEY_POS_" + Z (cur_cam->GetNumCamKeys() + 1));

			//cmd << "Set new key: " << newkey->GetVobName() << endl;
			cur_cam->Refresh();
			InsertIntoWorld(newkey, cur_cam);
			cur_cam->Refresh();

			//cmd << "InsertIntoWorld ok " << endl;
			//newkey->type = KF_CAM;
			if (cur_cam->GetNumCamKeys() == 0)
			{
				//cmd << "InsertCamKey " << endl;
				cur_cam->InsertCamKey(newkey);
			}
			else
			{
				if (parentKeyframe) {
					cur_cam->InsertCamKeyAtPos(newkey, foundPos + 1);
				}
				else 
				{
					//cmd << "InsertCamKeyAtPos " << cur_cam->GetNumCamKeys()  << endl;
					cur_cam->InsertCamKeyAtPos(newkey, cur_cam->GetNumCamKeys()); // Mitten drin einfuegen
				}
			}

			//cmd << "keys insert ok.. " << endl;

			newkey->SetShowVisual(TRUE);
			newkey->Release();

			cur_cam->Refresh();
			//cmd << "Insert ok.. .try to add into c# list" << endl;

			Stack_PushString(newkey->GetVobName());
			(callVoidFunc)GetProcAddress(theApp.module, "OnInsertSplineKey_Interface")();
		}

		blockUpdateCamWindow = false;
	}
	
	void CameraManager::InsertPosKeyAtIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->posKeys[index];

		//cmd << "InsertPosKeyAtIndex: " << index << endl;
		if (pKey)
		{
			int foundPos = -1;


		
			if (cur_cam)
			{
				
				if (cur_cam->camKeysFOR == zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_OBJECT && !cur_vob)
				{

					print.PrintRed(GetLang("CANT_APPLY_CAMERA_NEWKEY"));
					return;
				}

				zCCamTrj_KeyFrame*	parentKeyframe = dynamic_cast<zCCamTrj_KeyFrame*>(cur_cam);

				parentKeyframe = NULL;

				if (parentKeyframe)
				{
					if (parentKeyframe->type == KF_TARGET)
					{
						foundPos = cur_cam->SearchTargetKey(parentKeyframe);
					}
					else if (parentKeyframe->type == KF_CAM)
					{
						foundPos = cur_cam->SearchCamKey(parentKeyframe);
					}
					else
					{
						return;
					}

				}

				blockUpdateCamWindow = true;

				zCCamTrj_KeyFrame* newkey = new zCCamTrj_KeyFrame();

				newkey->SetCollDetStat(FALSE);
				newkey->SetCollDetDyn(FALSE);

				zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
				zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

				newkey->SetPositionWorld(pos + dir * 200);


				if (cur_cam->GetNumCamKeys() == 0 || index + 1 == cur_cam->GetNumCamKeys())
				{
					newkey->SetVobName("KEY_POS_" + Z(cur_cam->GetNumCamKeys() + 1));
				}
				else
				{
					//zSTRING name1 = cur_cam->posKeys[index]->GetVobName();
					//zSTRING name2 = cur_cam->posKeys[index+1]->GetVobName();
					//newkey->SetVobName("KEY_POS_" + name1 + "_" + Z name2);
					zSTRING name = cur_cam->posKeys[index]->GetVobName() + "_A";

					newkey->SetVobName(name);
				}

				//cmd << "Set new key: " << newkey->GetVobName() << endl;
				cur_cam->Refresh();
				InsertIntoWorld(newkey, cur_cam);
				cur_cam->Refresh();

				//cmd << "InsertIntoWorld ok " << endl;
				//newkey->type = KF_CAM;
				if (cur_cam->GetNumCamKeys() == 0)
				{
					//cmd << "InsertCamKey " << endl;
					cur_cam->InsertCamKey(newkey);
				}
				else
				{
					if (parentKeyframe) {
						cur_cam->InsertCamKeyAtPos(newkey, foundPos + 1);
					}
					else
					{
						//cmd << "InsertCamKeyAtPos " << cur_cam->GetNumCamKeys() << endl;
						cur_cam->InsertCamKeyAtPos(newkey, index+1); // Mitten drin einfuegen
					}
				}

				//cmd << "keys insert ok.. " << endl;

				newkey->SetShowVisual(TRUE);
				newkey->Release();

				cur_cam->Refresh();
				//cmd << "Insert ok.. .try to add into c# list" << endl;

				blockUpdateCamWindow = false;
				auto tempVob = cur_cam;

				theApp.SetSelectedVob(NULL, "InsertPosKeyAtIndex");
				GetProcAddress(theApp.module, "OnCameraClear_Interface")();

				theApp.SetSelectedVob(tempVob, "InsertPosKeyAtIndex");

				auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
				onSelect((int)tempVob);

				vobProperties.SelectObject(tempVob);


				cur_cam = tempVob;
				//Stack_PushString(newkey->GetVobName());
				//(callVoidFunc)GetProcAddress(theApp.module, "OnInsertSplineKey_Interface")();
			}

			
		}
	}
	void CameraManager::InsertTargetKeyAtIndex(int index)
	{
		if (!cur_cam) return;

		auto pKey = cur_cam->targetKeys[index];

		//cmd << "InsertTargetKeyAtIndex: " << index << endl;

		if (pKey)
		{
			int foundPos = -1;



			if (cur_cam)
			{

				if (cur_cam->targetKeysFOR == zCCSCamera::zTCamTrj_FOR::zCAMTRJ_KEY_FOR_OBJECT && !cur_vob)
				{

					print.PrintRed(GetLang("CANT_APPLY_CAMERA_NEWKEY"));
					return;
				}

				zCCamTrj_KeyFrame*	parentKeyframe = dynamic_cast<zCCamTrj_KeyFrame*>(cur_cam);

				parentKeyframe = NULL;

				if (parentKeyframe)
				{
					if (parentKeyframe->type == KF_TARGET)
					{
						foundPos = cur_cam->SearchTargetKey(parentKeyframe);
					}
					else if (parentKeyframe->type == KF_CAM)
					{
						foundPos = cur_cam->SearchCamKey(parentKeyframe);
					}
					else
					{
						return;
					}

				}

				blockUpdateCamWindow = true;

				zCCamTrj_KeyFrame* newkey = new zCCamTrj_KeyFrame();

				newkey->SetCollDetStat(FALSE);
				newkey->SetCollDetDyn(FALSE);

				zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
				zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

				newkey->SetPositionWorld(pos + dir * 200);


				if (cur_cam->GetNumTargetKeys() == 0 || index + 1 == cur_cam->GetNumTargetKeys())
				{
					newkey->SetVobName("KEY_TARGET_" + Z(cur_cam->GetNumTargetKeys() + 1));
				}
				else
				{
					//zSTRING name1 = cur_cam->posKeys[index]->GetVobName();
					//zSTRING name2 = cur_cam->posKeys[index+1]->GetVobName();
					//newkey->SetVobName("KEY_TARGET_" + name1 + "_" + Z name2);
					//newkey->SetVobName("KEY_TARGET_" + Z(index+1) + "_" + Z(index + 2));

					zSTRING name = cur_cam->targetKeys[index]->GetVobName() + "_A";
					newkey->SetVobName(name);
				}

				//cmd << "Set new key: " << newkey->GetVobName() << endl;
				cur_cam->Refresh();
				InsertIntoWorld(newkey, cur_cam);
				cur_cam->Refresh();

				//cmd << "InsertIntoWorld ok " << endl;
				//newkey->type = KF_CAM;
				if (cur_cam->GetNumTargetKeys() == 0)
				{
					//cmd << "InsertTargetKey " << endl;
					cur_cam->InsertTargetKey(newkey);
				}
				else
				{
					if (parentKeyframe) {
						cur_cam->InsertTargetKeyAtPos(newkey, foundPos + 1);
					}
					else
					{
						//cmd << "InsertCamKeyAtPos " << cur_cam->GetNumTargetKeys() << endl;
						cur_cam->InsertTargetKeyAtPos(newkey, index + 1); // Mitten drin einfuegen
					}
				}

				//cmd << "keys insert ok.. " << endl;

				newkey->SetShowVisual(TRUE);
				newkey->Release();

				cur_cam->Refresh();
				//cmd << "Insert ok.. .try to add into c# list" << endl;

				blockUpdateCamWindow = false;
				auto tempVob = cur_cam;

				theApp.SetSelectedVob(NULL, "InsertTargetKeyAtIndex");
				GetProcAddress(theApp.module, "OnCameraClear_Interface")();

				theApp.SetSelectedVob(tempVob, "InsertTargetKeyAtIndex");

				auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
				onSelect((int)tempVob);

				vobProperties.SelectObject(tempVob);


				cur_cam = tempVob;
			}
		}
	}
}
