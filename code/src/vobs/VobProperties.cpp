// Shows the properties of the selected object and applies the changed ones

namespace GOTHIC_ENGINE {

	VobProperties vobProperties;

	void VobProperties::SetProperties(zSTRING& propString, zSTRING classNameVob)
	{
		char* str = propString.ToChar();
		char* className = classNameVob.ToChar();



		OutFile("SetProperties: " + A classNameVob, false);

		static auto AddProps = (callVoidFunc)GetProcAddress(theApp.module, "AddProps");

		Stack_PushString(className);
		Stack_PushString(str);

		AddProps();


	}

	void VobProperties::SelectObject(zCObject* object, bool clearInput, bool isMatrixUpdate)
	{
		OutFile("SelectObject: object " + AHEX32((uint)object), true);

		if (!isMatrixUpdate)
		{
			triggerEditor.CollectTargetListTrigger();
		}


		if (object)
		{
			if (current_object)
			{
				zRELEASE(current_object);
			}


			current_object = object;
			if (current_object) current_object->AddRef();


			OutFile("SelectObject: current_object " + AHEX32((uint)current_object), true);

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(object);
			zSTRING arcString;
			arch->GetBufferString(arcString);

			zCVob* vob = (zCVob*)(object);
			zSTRING className = vob->_GetClassDef()->className;


			//cmd << "Get Props: " << arcString << endl;

			if (isMatrixUpdate)
			{
				char* str = arcString.ToChar();

				Stack_PushString(str);

				static auto updateMatrixVob = (callVoidFunc)GetProcAddress(theApp.module, "UpdateMatrixVob");
				updateMatrixVob();
			}
			else
			{
				SetProperties(arcString, className);
			}
			



			arch->Close();
			zRELEASE(arch);

			/*
			vob->BeginMovement();
			vob->SetPositionWorld(vob->GetPositionWorld());
			vob->EndMovement(1);
			*/
			
		}
		else
		{
			static auto AddProps = (callVoidFunc)GetProcAddress(theApp.module, "AddProps");

			Stack_PushString("");
			Stack_PushString("");

			AddProps();

			//(callVoidFunc)GetProcAddress(theApp.module, "ClearSelectedObjectInObjTree")();
		}

		zinput->ClearLeftMouse();

		if (clearInput && !isMatrixUpdate)
		{
			//cmd << "clear" << endl;
			zinput->ClearKeyBuffer();
		}
		
	}

	void VobProperties::ApplyProps(CString str, CString nameCurrent, CString visualStr, int posChanged)
	{
		zSTRING propString = zSTRING(str);
		zSTRING name = zSTRING(nameCurrent);
		zSTRING visual = zSTRING(visualStr);

		
		//cmd << "Player: " << AHEX32((uint)player) << endl;

		if (player)
		{
			//cmd << "Player: world " << AHEX32((uint)player->homeWorld) << endl;
		}
		//Message::Box("Apply 1");
		//OutFile("ApplyProps: " + A name, true);
		
		auto pickMode = picking.GetPickMode();

		if (pickMode == SWM_MATERIALS && mm.IsMaterialSelected())
		{
			
			auto selPoly = mm.GetCurrentSelection();

			zCMaterial* currentMat = selPoly->GetMaterial();

			if (selPoly && currentMat)
			{
				cmd << "ApplyProps for material " << AHEX32((uint)currentMat) << endl;

				zCBuffer buf(propString.ToChar(), propString.Length());
				zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
				arch->SetStringEOL(zSTRING("\n"));



				arch->ReadObject(currentMat);
				arch->Close();
				zRELEASE(arch);

				Stack_PushString(currentMat->GetName());
				theApp.exports.MatFilter_AddCurrentFilterIndexToSave();
			}
		}
		else if (mm.matSelectedInTree)
		{
			zCMaterial* currentMat = mm.matSelectedInTree;

			cmd << "ApplyProps for material " << AHEX32((uint)currentMat) << endl;

			zCBuffer buf(propString.ToChar(), propString.Length());
			zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
			arch->SetStringEOL(zSTRING("\n"));



			arch->ReadObject(currentMat);
			arch->Close();
			zRELEASE(arch);

			Stack_PushString(currentMat->GetName());
			theApp.exports.MatFilter_AddCurrentFilterIndexToSave();
		}
		else if (current_object)
		{
			cmd << "ApplyProps for vob " << AHEX32((uint)current_object) << endl;
			zCVob* oldVob = dynamic_cast<zCVob*>(current_object);

			zSTRING lastName = current_object->GetObjectName();
			zSTRING lastVisual = oldVob && oldVob->GetVisual() ? oldVob->GetVisual()->GetVisualName() : "";

			zCWaypoint* wpObj = NULL;

			if (ogame->GetWorld()->wayNet) 
			{
				wpObj = ogame->GetWorld()->wayNet->GetWaypoint(lastName);
			}


			zVEC3 lastPos = oldVob->GetPositionWorld();
			auto rotRight = oldVob->trafoObjToWorld.GetRightVector();
			auto rotUp = oldVob->trafoObjToWorld.GetUpVector();
			auto rotAt = oldVob->trafoObjToWorld.GetAtVector();
			auto rotMat = oldVob->trafoObjToWorld.ExtractRotation();

			zCBuffer buf(propString.ToChar(), propString.Length());
			zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
			arch->SetStringEOL(zSTRING("\n"));



			arch->ReadObject(current_object);
			arch->Close();
			zRELEASE(arch);

			//cmd << "ApplyProps for vob 2 " << AHEX32((uint)current_object) << endl;

			//Message::Box("Apply 2");
			zCVob* vob = dynamic_cast<zCVob*>(current_object);

			if (vob)
			{
				//cmd << "Apply " << vob->GetVobName() << " posChanged: " << posChanged << endl;


				if (posChanged == 0 && lastPos != vob->GetPositionWorld())
				{
					//cmd << "lastPos: " << lastPos.ToString() << endl;
					//cmd << "archivePos: " << vob->GetPositionWorld().ToString() << endl;

					//vob->BeginMovement();
					HandleVobTranslation(vob, lastPos);
					//vob->EndMovement(1);

					//cmd << "newPos: " << vob->GetPositionWorld().ToString() << endl;

					//cmd << "Set pos: " << lastPos.ToString() << endl;

					//(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
					//SelectObject(current_object);

					(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
					SelectObject(current_object);
				}

				// fix not updating dx11 render position
				if (posChanged && dx11View.IsActive())
				{
					HandleVobTranslation(vob, vob->GetPositionWorld());
				}
				
				/*
				vob->trafoObjToWorld.SetRightVector(rotMat.GetRightVector3());
				vob->trafoObjToWorld.SetUpVector(rotMat.GetUpVector3());
				vob->trafoObjToWorld.SetAtVector(rotMat.GetAtVector3());
				*/
				
				//vob->trafoObjToWorld.ResetRotation();

				/*
				vob->ResetRotationsLocal();
				vob->ResetRotationsWorld();

				vob->trafoObjToWorld.SetRightVector(rotRight);
				vob->trafoObjToWorld.SetUpVector(rotUp);
				vob->trafoObjToWorld.SetAtVector(rotAt);
				*/
				
		

				if (vob->GetVisual())
				{

					if (GetFileExtension(visual) != GetFileExtension(lastVisual))
					{
						//print.PrintRed(GetFileExtension(visual) + "/" + GetFileExtension(vob->GetVisual()->GetVisualName()));
						//print.PrintRed("Clean wind: " + A visual + "/" + A vob->GetVisual()->GetVisualName());
						(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
						SelectObject(current_object);
					}
				}

				//Message::Box("Apply 3");

				//cmd << "ApplyProps for vob 3 " << AHEX32((uint)current_object) << endl;

				//rx_name rx_rename



				if (lastName != name || vob->GetVobName().IsEmpty())
				{
					RecalcWPBBox(vob);

					if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
					{
						cmd << "Rename WP: " << lastName << " -> " << name << endl;

						if (wpObj)
						{
							wpObj->SetName(name);
						}

					}

					if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(vob))
					{
						if (pKey->cscam)
						{
							int index = - 1;

							if (pKey->type == KF_CAM)
							{
								index = pKey->cscam->SearchCamKey(pKey);

								//cmd << "Rename: " << index << " all: " << pKey->cscam->GetNumCamKeys() << endl;
								if (index != -1)
								{
									theApp.camMan.OnRenameSplineKey(index, name);
								}
									
							}
							else
							{
								index = pKey->cscam->SearchTargetKey(pKey);

								if (index != -1)
								{
									theApp.camMan.OnRenameTargetKey(index, name);
								}
							}
								
							
						}
					}

					auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
					Stack_PushString(GetVobName(vob));
					updateName((uint)vob);
				}

				// update triggerTarget
				if (vob)
				{
					auto cleanTriggerForm = (voidFuncPointer)GetProcAddress(theApp.module, "CleanTriggerForm");
					cleanTriggerForm();

					//cmd << "Update TriggerTarget" << endl;

					triggerEditor.SetMover();
				}
				
				// forcely apply bbox size for light
				if (auto pLight = vob->CastTo<zCVobLight>())
				{
					pLight->SetRange(pLight->lightData.range, 1);
				}
				//Message::Box("Apply 4");

				//cmd << "ApplyProps for vob 4 " << AHEX32((uint)current_object) << endl;


				CALL_OnApplyDataToVob(vob);

			}

			//vob->SetPositionWorld(vob->GetPositionWorld());

		}

		worldChanges.Set(true);
		//Message::Box("Apply 5");
		//cmd << "ApplyProps for vob 5 " << AHEX32((uint)current_object) << endl;
	}
}
