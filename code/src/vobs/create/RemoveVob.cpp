// Removes vobs

namespace GOTHIC_ENGINE {

	//rx_remove rx_onremove
	void SpacerApp::OnRemoveVob(zCVob* vob)
	{
        Selector.ForgetVob(vob);

		

		if (vob)
		{
			theApp.SetChangesWereMade(true);

			// Detailed per-vob line: single deletions and groups under 10 vobs; big group
			// batches stay quiet, C# prints one summary line for them instead.
			if (!theApp.groupVobRemoval || theApp.groupVobRemovalCount < 10)
			{
				zSTRING info = "-> OnRemoveVob: " + Z AHEX32((uint)vob) + " Name: " + vob->GetVobName();

				info += " (";
				info = info + vob->_GetClassDef()->GetClassName_();
				info += ")";

				info += " Visual: ";

				if (auto pVisual = vob->GetVisual())
				{
					info += pVisual->GetVisualName();
				}

				info += " ChildrenVobs: ";

				if (vob->HasChildren())
				{
					info += " YES";
				}
				else
				{
					info += " NO";
				}

				cmd << info << endl;
			}

			CALL_OnDeleteVob(vob);

			//OutFile("OnRemoveVob: vob: " + AHEX32((uint)vob), true);
			static auto onRemove = (onVobRemove)GetProcAddress(theApp.module, "OnVobRemove");
			onRemove((uint)vob);

			

			if (auto pCam = dynamic_cast<zCCSCamera*>(vob))
			{
				//cmd << "onRemove zCCSCamera clear" << endl;
				(callVoidFunc)GetProcAddress(theApp.module, "OnCameraClear_Interface")();
			}
			else if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(vob))
			{
				if (pKey->cscam)
				{
					int index = -1;
					
					if (pKey->type == KF_CAM)
					{
						index = pKey->cscam->SearchCamKey(pKey);

						camMan.blockUpdateCamWindow = true;
						Stack_PushInt(index);
						(callVoidFunc)GetProcAddress(theApp.module, "OnRemoveSplineKey_Interface")();

						camMan.blockUpdateCamWindow = false;
					}
					else
					{
						index = pKey->cscam->SearchTargetKey(pKey);
						//cmd << "OnRemove key index: " << index << endl;
						camMan.blockUpdateCamWindow = true;
						Stack_PushInt(index);
						(callVoidFunc)GetProcAddress(theApp.module, "OnRemoveTargetKey_Interface")();

						camMan.blockUpdateCamWindow = false;
					}
					

					pKey->cscam->Refresh();


					
				}
				
			}

			if (globalParent == vob)
			{
				static auto onRemoveGlobalPar = (callVoidFunc)GetProcAddress(theApp.module, "OnRemoveGlobalParent");
				onRemoveGlobalPar();
			}

			
		}

	}

	void SpacerApp::RemoveAllChilds(zCVob* root)
	{
		//GetChildrenFromParent_RemoveChildren(pVob->globalVobTreeNode, pVob);

		zCVob* pVob = NULL;
		zCTree<zCVob>* pTree = root->globalVobTreeNode->GetFirstChild();
		while (pTree)
		{
			pVob = pTree->GetData();
			pTree = pTree->GetNextChild();

			if (pVob)
				RemoveVob(pVob, false);
		}
	}

	void SpacerApp::RemoveVob(zCVob* pVob, bool useSelect)
	{
		bool debug = false; // debug output to console

		if (debug)
			cmd << "[REMOVE] RemoveVob enter vob=" << (int)pVob << endl;

		if (!pVob)
		{
			return;
		}

		if (zCVobLevelCompo* level = dynamic_cast<zCVobLevelCompo*>(pVob))
		{
			if (level->globalVobTreeNode && level->globalVobTreeNode->GetFirstChild() != NULL)
			{
				print.PrintRed(GetLang("CANT_DELETE_LEVELCOMPO"));
				return;
			}
		}

		if (pVob == ogame->GetCamera()->connectedVob)
		{
			print.PrintRed(GetLang("CANT_DELETE_CAM"));
			return;
		}

		if (pVob == theApp.vobToCopy)
		{
			theApp.vobToCopy = NULL;
			theApp.treeToCopy = NULL;
		}

		if (useSelect)
		{
			theApp.SetSelectedVob(NULL, "DELETE VOB");
		}
		


		if (pVob)
		{
			pVob->AddRef();
		}

		theApp.pickedWaypoint = NULL;
		theApp.pickedWaypoint2nd = NULL;


		//OutFile("RemoveVob: vob: " + AHEX32((uint)pVob), true);



		oCItem* isItem = dynamic_cast<oCItem*>(pVob);
	
		// remove oCVisualFX from the item list
#if ENGINE == Engine_G2A
		if (isItem && isItem->effectVob)
			theApp.OnRemoveVob(isItem->effectVob);
#endif
		itemsLocator.RemoveByItem(pVob);
		theApp.restorator.RemoveByVob(pVob);
		theApp.OnRemoveVob(pVob);


		zCVobWaypoint* wpvob = dynamic_cast<zCVobWaypoint*>(pVob);
		if (wpvob)
		{
			zCWayNet* waynet = ogame->GetWorld()->wayNet;
			zCWaypoint* wp = waynet->SearchWaypoint(wpvob);
			if (wp)
			{
				//OutFile("RemoveVob: waypoint " + A wp->name + " " + AHEX32((uint)pVob), true);
				waynet->DeleteWaypoint(wp);
			}
		}
		else
		{


			//OutFile("RemoveVob: vob " + A GetVobName(pVob) + " " + AHEX32((uint)pVob), true);

			if (debug)
				cmd << "[REMOVE] RemoveVob -> RemoveVobSubtree vob=" << (int)pVob << endl;

			ogame->GetWorld()->RemoveVobSubtree(pVob);

			if (debug)
				cmd << "[REMOVE] RemoveVob -> RemoveVobSubtree done vob=" << (int)pVob << endl;
		}

		//print.PrintWin(ToStr "Remove vob refCount: " + ToStr pVob->refCtr, GFX_RED);

		zRELEASE(pVob);

	}
}
