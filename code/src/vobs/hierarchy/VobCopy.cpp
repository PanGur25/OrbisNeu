// Copies of vobs together with their children, the change of the parent

namespace GOTHIC_ENGINE {

	zCVob* baseSelectVob = NULL;

	void Tranverse_OnCopyInsert(zCTree<zCVob>* node, zCVob* parent, bool rootVob = false, bool useHierarchy = false, bool parentRootHasChildren = false)
	{
		zCVob* farVobCurrent = node->GetData();
		zCVob* newVob = NULL;
		zCVob* farParent = NULL;

		cmd << Col16(CMD_YELLOW) << "Copy vob: " << GetVobName(farVobCurrent) << " parent: " << GetVobName(parent) << endl;

		if (farVobCurrent)
		{
			newVob = dynamic_cast<zCVob*>(farVobCurrent->CreateCopy());


			if (!newVob)
			{
				cmd << "CreateCopy failed for: " << GetVobName(farVobCurrent) << endl;
				return;
			}

			if (newVob)
			{
				zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
				zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

				farParent = farVobCurrent->GetParentVob();


				if (rootVob) baseSelectVob = newVob;

				if (vobHierarchy.copyInPlace)
				{
					newVob->SetTrafoObjToWorld(zMAT4(farVobCurrent->trafoObjToWorld));
				}
				else if (rootVob)
				{
					if (theApp.options.GetIntVal("vobInsertItemLevel") && vobHierarchy.vobToCopy)
					{
						zVEC3 levelVec = pos + dir * 250;
						levelVec.n[1] = vobHierarchy.vobToCopy->GetPositionWorld().n[1];

						if (vobCreator.isNextCopyVobInsertNear)
						{
							levelVec = vobHierarchy.vobToCopy->GetPositionWorld();
						}

						HandleVobTranslation(newVob, levelVec);
					}
					else
					{
						if (vobCreator.isNextCopyVobInsertNear && vobHierarchy.vobToCopy)
						{
							HandleVobTranslation(newVob, vobHierarchy.vobToCopy->GetPositionWorld());
						}
						else
						{
							HandleVobTranslation(newVob, pos + dir * 250);
						}
						
					}
				}
				else if (farParent && parent)
				{
					HandleVobTranslation(newVob, parent->GetPositionWorld() + (farVobCurrent->GetPositionWorld() - farParent->GetPositionWorld()));
				}




				zCVobSpot* freePoint = dynamic_cast<zCVobSpot*>(newVob);
				zCVobWaypoint* waypoint = dynamic_cast<zCVobWaypoint*>(newVob);


				if (vobHierarchy.copyInPlace) {}
				else if (freePoint || waypoint)
				{
					//cmd << "========================RESET====================" << endl;
					
					if (vobCreator.turnWpMode == TurnWpMode::RANDOM)
					{
						newVob->RotateLocalY(GetRandVal(0, 360));
					}
					else if (vobCreator.turnWpMode == TurnWpMode::AGAINST_CAMERA)
					{
						newVob->SetHeadingWorld(pos);
						newVob->RotateLocalY(180);
						newVob->ResetXZRotationsWorld();
					}
					else if (vobCreator.turnWpMode == TurnWpMode::ON_CAMERA)
					{
						newVob->SetHeadingWorld(pos);
						newVob->ResetXZRotationsWorld();
					}

					
				}
				else if (theApp.options.GetIntVal("vobInsertVobRotRand") && !parentRootHasChildren)
				{
					newVob->RotateLocalY(GetRandVal(0, 360));
				}
			
				//newVob->ResetXZRotationsWorld();

				if (waypoint)
				{
					newVob->SetVobName(GetNextWayPointName(newVob->GetVobName()));
					RecalcWPBBox(newVob);
				}


				if (freePoint)
				{
					newVob->SetVobName(GetNextFreePointName(newVob->GetVobName()));
				}



				InsertIntoWorld(newVob, parent, false);

				newVob->Release();


				if (freePoint && !vobHierarchy.copyInPlace)
				{
					SetOnFloor(newVob);
				}

				if (waypoint && !vobHierarchy.copyInGroup)
				{
					if (newVob)
					{
						zCWayNet* waynet = ogame->GetWorld()->GetWayNet();
						if (waynet)
						{
							zCWaypoint* wp1 = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(theApp.GetSelectedVob()));
							zCWaypoint* wp2 = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(newVob));

							if (wp1 && wp2 && wp1 != wp2)
							{
								if (!waynet->HasWay(wp1, wp2))
								{
									waynet->CreateWay(wp1, wp2);
								}
							}

						}
					}
				}




			}

		}

		if (!useHierarchy)
		{
			return;
		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			if (newVob)
			{
				Tranverse_OnCopyInsert(node, newVob, false, useHierarchy, parentRootHasChildren);
			}
			node = node->GetNextChild();
		}
	}

	bool checkCopyVobSelf = false;

	void CheckVobs(zCTree<zCVob>* node)
	{
		zCVob* vob = node->GetData();

		if (vob)
		{
			if (vob == theApp.pickedVob)
			{
				checkCopyVobSelf = true;
				return;
			}
		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			CheckVobs(node);
			node = node->GetNextChild();
		}
	}

	void HandleInsertVobCopy(zCVob* pickedVob)
	{
		if (vobHierarchy.vobToCopy)
		{
			zCWorld* pWorld = ogame->GetWorld();

			auto parent = theApp.GetSelectedVob();

			if (vobHierarchy.globalParent)
			{
				parent = vobHierarchy.globalParent;
			}

			// dont' insert global parent inside itself
			if (vobHierarchy.vobToCopy == vobHierarchy.globalParent)
			{
				parent = NULL;
			}

			if (parent && parent->IsPFX())
			{
				print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

				return;
			};

			



			bool useHierarchy = theApp.options.GetIntVal("vobInsertHierarchy");

			zCVobWaypoint* pickedVobWaypont = dynamic_cast<zCVobWaypoint*>(vobHierarchy.vobToCopy);
			zCVobSpot* pickedFreePoint = dynamic_cast<zCVobSpot*>(vobHierarchy.vobToCopy);
			oCItem* pItem = dynamic_cast<oCItem*>(vobHierarchy.vobToCopy);

			checkCopyVobSelf = false;

			worldChanges.Set(true);

			CheckVobs(vobHierarchy.vobToCopy->globalVobTreeNode);

			if (useHierarchy && (vobHierarchy.vobToCopy == theApp.pickedVob || checkCopyVobSelf) && !pItem && !pickedVobWaypont)
			{
				useHierarchy = false;
			}

			bool parentHasChildren = vobHierarchy.vobToCopy->HasChildren();

			vobHierarchy.vobToCopy->SetDrawBBox3D(FALSE);

			if (theApp.pickedVob)
			{
				theApp.pickedVob->SetDrawBBox3D(FALSE);
			}


			zCTree<zCVob>* tree = vobHierarchy.vobToCopy->globalVobTreeNode;

			

			Tranverse_OnCopyInsert(tree, parent, true, useHierarchy, parentHasChildren);


			theApp.SetSelectedVob(baseSelectVob, "Control+V");
			//theApp.SelectObject(baseSelectVob);
			auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "SelectNode");
			onSelect((uint32)theApp.pickedVob);
			print.PrintGreen(GetLang("UNION_VOB_INSERTED"));

			if (pickedFreePoint)
			{
				theApp.SetSelectedVob(NULL);
			}
		}
	}

	// A copy at the same place. NULL: it can't be copied
	zCVob* CopyVobInPlace(zCVob* vob, zCVob* parent)
	{
		baseSelectVob = NULL;
		vobHierarchy.copyInPlace = true;
		Tranverse_OnCopyInsert(vob->globalVobTreeNode, parent, true, theApp.options.GetIntVal("vobInsertHierarchy") != 0, vob->HasChildren() != 0);
		vobHierarchy.copyInPlace = false;

		return baseSelectVob;
	}

	// A copy at the same place and under the same parent, which becomes the selected vob
	bool DuplicateVob(zCVob* vob)
	{
		if (dynamic_cast<zCVobLevelCompo*>(vob) || dynamic_cast<zCCSCamera*>(vob) || dynamic_cast<zCCamTrj_KeyFrame*>(vob))
		{
			print.PrintRed(GetLang("MSG_VOB_CANT_BE_COPIED"));
			return false;
		}

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
		vob->SetDrawBBox3D(FALSE);
		zCVob* const copy = CopyVobInPlace(vob, vob->GetParentVob());
		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

		if (!copy) return false;

		worldChanges.Set(true);
		theApp.SetSelectedVob(copy, "Duplicate");
		((onSelectNode)GetProcAddress(theApp.module, "SelectNode"))((uint32)copy);
		history.JoinNextEdit({ copy }); // the copy and its first move are one step
		print.PrintGreen(GetLang("VOB_DUPLICATED"));

		return true;
	}

	void GetChildrenUpdateParent(zCTree<zCVob>* node)
	{
		static updateParentAddNode addNode = NULL;
		
		if (!addNode)
		{
			addNode = (updateParentAddNode)GetProcAddress(theApp.module, "updateParentAddNode");
		}
		
		if (!node)
		{
			return;
		}

		zCVob* vob = node->GetData();

		// NULL check: GetParentVob dereferences vob, so it must stay inside
		// the vob test (a tree node can carry no data)
		if (vob)
		{
			zCVob* parentVob = vob->GetParentVob();

			addNode((uint)vob, (uint)parentVob);
		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			GetChildrenUpdateParent(node);
			node = node->GetNextChild();
		}
	}

	bool CanChangeVobParent(zCVob* vob, zCVob* newParent)
	{
		if (vob == NULL)
		{
			print.PrintRed(GetLang("CANT_INSERT_EMPTY_VOB"));
			return false;
		}

		if (vob == newParent)
		{
			print.PrintRed(GetLang("CANT_CHANGE_PARENT_INTO_ITSELF"));
			return false;
		}

		//print.PrintRed(Z(int)newParent);

		if (newParent && vob->HasChildrenRec(newParent))
		{
			print.PrintRed(GetLang("CANT_CHANGE_PARENT_INTO_ITSELF"));
			return false;
		}


		if (newParent && newParent->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return false;

		};

		if (dynamic_cast<zCVobWaypoint*>(vob) 
			|| dynamic_cast<zCVobLevelCompo*>(vob) 
			|| dynamic_cast<oCZoneMusicDefault*>(vob) 
			|| dynamic_cast<zCZoneZFogDefault*>(vob)
			|| dynamic_cast<zCZoneReverbDefault*>(vob)
			|| dynamic_cast<zCZoneVobFarPlaneDefault*>(vob)
			)
		{

			print.PrintRed(GetLang("CANT_APPLY_PARENT"));

			return false;
		}

		if (dynamic_cast<oCItem*>(newParent))
		{
			print.PrintRed(GetLang("PARENT_ERROR_OCITEM"));
			return false;
		}

		return true;
	}

	//vob - The vob whose parent we are changing; newParent - new parent
	//uiToggle - when false, the caller handles BeginUpdate/EndUpdate itself
	//(batch moves: one tree repaint for the whole batch instead of per vob)
	void HandleParentChange(zCVob* vob, zCVob* newParent, bool selectVob, bool uiToggle)
	{
		if (!ogame || !ogame->GetWorld() || !CanChangeVobParent(vob, newParent))
			return;

		zCWorld* pWorld = ogame->GetWorld();

		//cmd << "HandleParentChange: " << " vob: " << (int)vob << " newParent: " << (int)newParent << endl;

		if (uiToggle)
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

		if (vob && vob != newParent && pWorld)
		{
			zCVob* const oldParent = vob->GetParentVob();
			
			// if there is a new parent
			if (newParent)
			{
				pWorld->MoveVobSubtreeTo(vob, newParent->globalVobTreeNode);

				vob->drawBBox3D = false;
				newParent->drawBBox3D = false;
			}
			else
			{
				// otherwise we insert it into a random zCVobLevelCompo
				zCArray<zCVob*> resultList;
				pWorld->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

				if (resultList.GetNumInList() > 0)
				{
					zCVob* parentVob = resultList.GetSafe(rand() % resultList.GetNumInList());

					if (parentVob)
					{
						pWorld->MoveVobSubtreeTo(vob, parentVob->globalVobTreeNode);
					}
				}
				else
				{
					if (uiToggle)
						theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
					return;
				}


			}

			worldChanges.Set(true);
			history.OnParentChange(vob, oldParent);
			updateParentVobRemoveNode removeNode = (updateParentVobRemoveNode)GetProcAddress(theApp.module, "UpdateParentRemoveNode");
			removeNode((uint)vob);
			GetChildrenUpdateParent(vob->globalVobTreeNode);


			if (selectVob)
			{
				theApp.SetSelectedVob(vob, "Control+V");
				auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "SelectNode");
				onSelect((uint32)theApp.pickedVob);
				vobHierarchy.vobToCopy = NULL;
				print.PrintRed(GetLang("PARENT_CHANGE_OK"));
			}


			
		}

		if (uiToggle)
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
	}
}
