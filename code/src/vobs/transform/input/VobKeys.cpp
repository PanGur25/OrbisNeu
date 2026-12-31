// Keys which move and rotate the selected vob

namespace GOTHIC_ENGINE {

	bool CheckIfVobBlocked(zCVob* pVob)
	{
	
		if (pVob && theApp.options.GetIntVal("checkBoxBlockComplexVob"))
		{
			bool hasChildren = pVob->HasChildren() != 0;

			// the group moves with its active vob
			if (pVob == theApp.GetSelectedVob())
			{
				for (zCVob* member : vobGroup.GetMembers()) hasChildren = hasChildren || member->HasChildren();
			}

			if (hasChildren)
			{
				print.PrintRed(GetLang("VOB_CHANGE_POS_BLOCKED"));
				return true;
			}
		}

		return false;
	}

	void VobKeys()
	{
		
		if (theApp.camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT) return;

		overlay.wasCopiedPressed = false;

		theApp.TestLoop();

		auto pickMode = picking.GetPickMode();


		if (pickMode == SWM_GRASS)
		{
			if (theApp.GetSelectedVob())
			{
				theApp.SetSelectedVob(NULL);
			}

			theApp.gp.DoPlace();

			return;
		}

		if (GetSelectedTool() == TM_NONE)
		{
			SetSelectedTool(TM_TRANSLATE);

			if (theApp.options.GetIntVal("safeOneMode") && theApp.options.GetIntVal("oneModeToggle"))
			{
				SetSelectedTool(TM_ONEMODE);
			}
		}

		zCVob* pickedVob = theApp.GetSelectedVob();

		if (theApp.filterMatWindowActive) 
		{
			return;
		}

		if (keys.KeyPressed("CHANGE_VOB_COMPLEX_MOVE", true))
		{
			

			int value = theApp.options.GetIntVal("checkBoxBlockComplexVob");
			
			value = !value;

			if (value)
			{
				print.PrintRed(GetLang("CHANGE_VOB_COMPLEX_MOVE") + ": " + GetLang("COMMON_TURN_ON"));
			}
			else
			{
				print.PrintGreen(GetLang("CHANGE_VOB_COMPLEX_MOVE") + ": " + GetLang("COMMON_TURN_OFF"));
			}

			theApp.options.SetIntVal("checkBoxBlockComplexVob", value);
			theApp.options.Apply();

		}


		if (keys.KeyPressed("VOB_TRANSLATE", true))
		{
			print.PrintRed(GetLang("TOOL_TRANS"));
			SetSelectedTool(TM_TRANSLATE);
		}

		if (keys.KeyPressed("VOB_ROTATE", true))
		{
			print.PrintRed(GetLang("TOOL_ROT"));
			SetSelectedTool(TM_ROTATE);
		}

		if (keys.KeyPressed("VOB_ONEMODE", true))
		{
			if (selectedTool != TM_ONEMODE)
			{
				print.PrintRed(GetLang("VOB_ONEMODE"));
				SetSelectedTool(TM_ONEMODE);
				theApp.options.SetIntVal("oneModeToggle", TRUE);
			}
			else
			{
				print.PrintRed(GetLang("VOB_ONEMODE_OFF"));
				SetSelectedTool(TM_TRANSLATE);
				theApp.options.SetIntVal("oneModeToggle", FALSE);
			}
			
		}


		if (keys.KeyPressed("CAMERA_SYNC_VOB_MOD", true))
		{

			theApp.cameraMoveWithVobActive = !theApp.cameraMoveWithVobActive;

			if (theApp.cameraMoveWithVobActive)
			{
				print.PrintGreen(GetLang("MOD_CAMERA_SYNC_ON"));
			}
			else
			{
				print.PrintRed(GetLang("MOD_CAMERA_SYNC_OFF"));
			}
			
			
		}

		if (keys.KeyPressed("FAST_FILTER_IGNOREPFX", true))
		{

			if (picking.filterPickVobIndex == 0)
			{
				picking.filterPickVobIndex = 13;
			}
			else
			{
				picking.filterPickVobIndex = 0;
			}

			auto func = (callIntFunc)GetProcAddress(theApp.module, "SetSelectioFilterByIndex");

			func(picking.filterPickVobIndex);
	
		}
		
		if (keys.KeyPressed("ROT_MOD_CHANGE", true))
		{
			int motion = (int)theApp.rotMod + 1;

			if (motion > 2)
			{
				motion = 0;
			}

			switch (motion)
			{
			case 0: print.PrintRed("WORLD"); break;
			case 1: print.PrintRed("LOCAL"); break;
			case 2: print.PrintRed("CAMERA"); break;
			}

			theApp.rotMod = (zEVobMotionHeading)motion;
		}

		if (pickMode == SWM_MATERIALS)
		{
			if (!picking.pickUnshareShow)
			{
				picking.pickUnshareShow = true;

				//print.PrintRed("Unshare features of polygons");

				//ogame->GetWorld()->bspTree.mesh->ArraysToLists();
				//ogame->GetWorld()->bspTree.mesh->UnshareFeatures();


			}
		}
		



		if (keys.KeyPressed("VOB_COPY", true))
		{
			overlay.wasCopiedPressed = true;

			groupEdit.Forget();

			if (pickMode == SWM_VOBS && vobGroup.IsActive()) groupEdit.Copy(false);
			else if (pickMode == SWM_VOBS)
			{
				if (!dynamic_cast<zCVobLevelCompo*>(theApp.pickedVob))
				{
					if (dynamic_cast<zCCSCamera*>(theApp.pickedVob) || dynamic_cast<zCCamTrj_KeyFrame*>(theApp.pickedVob))
					{
						print.PrintRed(GetLang("MSG_VOB_CANT_BE_COPIED"));
						return;
					}
					else
					{
						print.PrintRed(GetLang("VOB_COPY_OK"));
						vobHierarchy.vobToCopy = theApp.pickedVob;
						vobHierarchy.isVobParentChange = false;
						
						//cmd << "COPY: " << (int)theApp.vobToCopy << endl;
					}
					
				}
			}
			/*
			else if (pickMode == SWM_MATERIALS)
			{
				if (mm.selPolyList && mm.selPolyList->GetNumInList() > 0)
				{
					mm.CopyTextureName();
					//mm.copyMat = mm.selPolyList->Get(0)->GetPolygon()->material;
					//print.PrintRed("Ěŕňĺđčŕë ńęîďčđîâŕí");
				}

			}
			*/

		}

		if (keys.KeyPressed("VOB_RESTORE_POS", true))
		{
			theApp.restorator.RestoreVobPos(theApp.pickedVob);
		}

		if (keys.KeyPressed("VOB_ADD_FAV", true))
		{
			print.PrintRed(GetLang("MSG_VOB_FAV_ADD"));
			theApp.AddVobToFavorite(theApp.pickedVob);
		}



		if (keys.KeyPressed("VOB_SET_ZERO_PARENT", true))
		{
			if (pickedVob)
			{
				if (auto parentVob = pickedVob->GetParentVob())
				{
					if (!parentVob->CastTo<zCVobLevelCompo>())
					{
						print.PrintRed(GetLang("SET_VOB_SET_ZERO_PARENT"));

						auto pos = parentVob->GetPositionWorld();

						HandleVobTranslation(pickedVob, pos);
					}
					else
					{
						print.PrintRed(GetLang("SET_VOB_SET_ZERO_PARENT_CANT"));
					}
					
				}
			}

		}

		if (keys.KeyPressed("VOB_CUT", true))
		{
			groupEdit.Forget();

			if (vobGroup.IsActive()) groupEdit.Copy(true);
			else
			{
				print.PrintRed(GetLang("VOB_CUT_OK"));
				vobHierarchy.vobToCopy = theApp.pickedVob;
				vobHierarchy.isVobParentChange = true;
			}
			//cmd << "CUT: " << (int)theApp.vobToCopy << endl;

		}

		if (keys.KeyPressed("VOB_INSERT", true))
		{
			if (!vobHierarchy.vobToCopy)
			{
				print.PrintRed(GetLang("CANT_INSERT_EMPTY_VOB"));
				return;
			}
			if (pickMode == SWM_VOBS && groupEdit.HasCopied()) groupEdit.Paste();
			else if (pickMode == SWM_VOBS)
			{
				
				theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

				//cmd << "VOB_INSERT: isVobParentChange: " << (int)theApp.isVobParentChange << " | PICKED: " << (int)pickedVob << " | globalParent: " << (int)theApp.globalParent << endl;

				if (vobHierarchy.isVobParentChange)
				{
					HandleParentChange(vobHierarchy.vobToCopy, pickedVob);
				}
				else
				{


					if (vobHierarchy.vobToCopy == vobHierarchy.globalParent && vobHierarchy.globalParent != NULL && pickedVob == vobHierarchy.globalParent)
					{
						print.PrintRed(GetLang("CANT_COPY_INITSELF"));
						theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
						return;
					}

					if (vobHierarchy.vobToCopy && pickedVob && vobHierarchy.vobToCopy != pickedVob && vobHierarchy.vobToCopy->HasChildrenRec(pickedVob))
					{
						print.PrintRed(GetLang("CANT_COPY_INITSELF_USUAL_VOB"));
						theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
						return;
					};

					if (theApp.options.GetIntVal("selectMoveWhenVobInsert"))
					{
						if (GetSelectedTool() != TM_ONEMODE)
							SetSelectedTool(TM_TRANSLATE);
					}

					HandleInsertVobCopy(pickedVob);
				}

				theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

				if (auto selVob = theApp.GetSelectedVob())
				{

					auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "Export_SelectNodeByPtr");
					onSelect((uint32)selVob);
					
				}
			}

		}


		if (keys.KeyPressed("VOB_NEAR_CAM", true))
		{
			if (CheckIfVobBlocked(theApp.pickedVob))
			{
				return;
			}

			// Set vob to camera is blocked while bbox mod
			if (GetSelectedTool() == TM_BBOXEDIT)
			{
				return;
			}

			if (vobGroup.IsActive()) groupEdit.PutNearCamera();
			else if (theApp.pickedVob)
			{
				if (ogame->GetCamera() && ogame->GetCamera()->connectedVob)
				{
					HandleVobTranslation(pickedVob, ogame->GetCamera()->connectedVob->GetPositionWorld() +

						ogame->GetCamera()->connectedVob->GetAtVectorWorld() * 200);

					print.PrintRed(GetLang("VOB_NEAR_CAMERA"));
				}
			}
			if (GetSelectedTool() != TM_ONEMODE)
				SetSelectedTool(TM_TRANSLATE);

		}



		if (keys.KeyPressed("VOB_DISABLE_SELECT", true))
		{

			if (theApp.pickedVob) theApp.pickedVob->SetDrawBBox3D(FALSE);
			if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);

			theApp.SetSelectedVob(NULL);
			waynetEditor.pickedWaypoint2nd = NULL;

			auto pickMode = picking.GetPickMode();

			if (pickMode == SWM_VOBS)
			{
				//print.PrintRed(GetLang("TOOL_UNSELECT"));
			}

			mm.CleanSelection();
			(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
			//(callVoidFunc)GetProcAddress(theApp.module, "ClearSelectedObjectInObjTree")();
			
		}

		if (pickedVob)
		{
			if (keys.KeyPressed("WP_TOGGLE", true))	
			{
				waynetEditor.ToggleWP();
			}

			if (keys.KeyPressed("VOB_FLOOR", true))
			{
				if (CheckIfVobBlocked(theApp.pickedVob))
				{
					return;
				}

				if (vobGroup.IsActive()) groupEdit.PutOnFloor(false);
				else
				{
					print.PrintRed(GetLang("TOOL_FLOOR"));
					SetOnFloor_impl(pickedVob, false);
				}
			}

			if (keys.KeyPressed("VOB_FLOOR_IGNORE_BBOX", true))
			{
				if (CheckIfVobBlocked(theApp.pickedVob))
				{
					return;
				}

				if (vobGroup.IsActive()) groupEdit.PutOnFloor(true);
				else
				{
					print.PrintRed(GetLang("TOOL_FLOOR_IGNORE_BBOX"));
					SetOnFloor_impl(pickedVob, true);
				}
			}
			if (keys.KeyPressed("VOB_ALIGN_TO_GROUND", true))
			{
				if (pickedVob)
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					if (vobGroup.IsActive()) groupEdit.AlignToGround();
					else if (AlignVobToGround(pickedVob))
					{
						print.PrintGreen(GetLang("VOB_ALIGNED_TO_GROUND"));
					}
					else
					{
						print.PrintRed(GetLang("VOB_ALIGN_TO_GROUND_FAILED"));
					}
				}
			}

			// letters: with the right button they belong to the camera, in a field of a window to the text
			const bool lettersAreFree = !zinput->GetMouseButtonPressedRight() && !picking.IsInputBlocked();

			if (pickMode == SWM_VOBS && lettersAreFree && keys.KeyPressed("VOB_DUPLICATE", true))
			{
				if (vobGroup.IsActive() ? groupEdit.Duplicate() : DuplicateVob(pickedVob)) Grab.Start(GRAB_MOVE);
				return;
			}

			if (lettersAreFree && keys.KeyPressed("VOB_DELETE", true))
			{
				if (vobGroup.IsActive()) groupEdit.Remove();
				else if (pickedVob->HasChildren())
				{
					Stack_PushString("WIN_MSG_CONFIRM_REMOVEVOB");

					(callVoidFunc)GetProcAddress(theApp.module, "GetConfirmWindowYesNo")();

					int yes = Stack_PeekInt();

					if (yes)
					{
						theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
						vobRemover.RemoveVob(pickedVob);
						theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
					}
				}
				else
				{
					theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
					vobRemover.RemoveVob(pickedVob);
					theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
				}
			}

		}

	}
}
