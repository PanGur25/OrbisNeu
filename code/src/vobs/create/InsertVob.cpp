// Puts a new vob into the world

namespace GOTHIC_ENGINE {

	extern SpacerToolMode GetSelectedTool();

	void InsertIntoWorld(zCVob* newVob, zCVob* parentVobBase, bool selectVob)
	{
		//OutFile("\n================\nInsertIntoWorld: NodesCount (pre-insert): " + A(ogame->GetWorld()->globalVobTree.CountNodes() - 1), false);

		worldChanges.Set(true);

		if (dynamic_cast<zCVobWaypoint*>(newVob))
		{
			ogame->GetGameWorld()->AddVob(newVob);

			zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

			if (waynet)
			{
				zCWaypoint* wp = zfactory->CreateWaypoint();
				wp->Init(dynamic_cast<zCVobWaypoint*>(newVob));
				waynet->InsertWaypoint(wp);
				wp->CorrectHeight(ogame->GetWorld()); // only this one: the others stay where they were put

				//OutFile("Add new waypoint: " + AHEX32((uint)newVob), true);
			}


		}
		else if (dynamic_cast<zCVobLevelCompo*>(newVob))
		{
			newVob->SetCollDetDyn(FALSE);
			newVob->SetCollDetStat(FALSE);

			if (newVob->GetVobName().IsEmpty())
			{ 
				int num = GetZenLevelCompoCount();

				newVob->SetVobName("LEVEL-VOB-" + ToStr num);
			}
			ogame->GetGameWorld()->AddVob(newVob);
		}
		else
		{

			zCVobWaypoint* pickedVobWaypoint = dynamic_cast<zCVobWaypoint*>(parentVobBase);
			zCVobSpot* pickedVobFreepoint = dynamic_cast<zCVobSpot*>(parentVobBase);
			oCItem* pItemParent = dynamic_cast<oCItem*>(parentVobBase);


			// We insert it into the parent only if it is not a Waypoint, Freepoint or an item,
			// otherwise we look for compoLevel and it will be the parent of the new vob
			if (parentVobBase && !pickedVobWaypoint && !pickedVobFreepoint && !pItemParent)
			{
				ogame->GetGameWorld()->AddVobAsChild(newVob, parentVobBase->globalVobTreeNode);
				//std::cout << "Union: Add new vob INTO parent: " << (uint)pickedVob << " Name: " << GetVobName(pickedVob) << std::endl;
				//std::cout << "OnCopy insert in vob: " << newVob->GetVobName() << " from " << (int)pickedVob << std::endl;

				//OutFile("InsertIntoWorld: newVob: " + AHEX32((uint)newVob) + " parent: " + A GetVobName(parentVobBase), true);
			}
			else
			{
				zCArray<zCVob*> resultList;
				zCWorld* world = ogame->GetWorld();

				world->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

				zCVob* parentVob = NULL;

				if (resultList.GetNumInList() > 0)
				{
					parentVob = resultList.GetSafe(rand() % resultList.GetNumInList());
				}
				else
				{
					parentVob = dynamic_cast<zCVob*>(zCObject::CreateNewInstance("zCVobLevelCompo"));
					parentVob->SetCollDetDyn(FALSE);
					parentVob->SetCollDetStat(FALSE);
					parentVob->SetVobName("LEVEL-VOB-0");
					ogame->GetGameWorld()->AddVob(parentVob);
					zRELEASE(parentVob);
				}

				if (parentVob)
				{
					OutFile("InsertIntoWorld: newVob: " + AHEX32((uint)newVob) + " parent zCVobLevelCompo: " + A GetVobName(parentVob), true);

					ogame->GetGameWorld()->AddVobAsChild(newVob, parentVob->globalVobTreeNode);
					//std::cout << "Union: Add new vob with parent compo: " << (uint)parentVob << std::endl;

					/*
					auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
					Stack_PushString(GetVobName(parentVob));
					updateName((uint)parentVob);
					*/
				}
				else
				{
					std::cout << "Union: no compo parent found: " << std::endl;

					WriteLine("Union: No compoLevel parent was found!");
				}



			}
		}

		if (auto vobLight = newVob->CastTo<zCVobLight>())
		{
			vobLight->SetCollDet(FALSE);
			vobLight->SetSleeping(TRUE);
			vobLight->SetPhysicsEnabled(FALSE);
#if ENGINE >= Engine_G2
			vobLight->lightData.m_bCanMove = true;
#endif
			vobLight->SetPositionWorld(vobLight->GetPositionWorld());
		}

		OutFile("InsertIntoWorld: NodesCount (after-insert): " + A(ogame->GetWorld()->globalVobTree.CountNodes() - 1) + "\n================", false);
		vobCreator.selectNextVob = selectVob;


		// remove preview model from screen
		AddVobToRender("", false);


	}
}
