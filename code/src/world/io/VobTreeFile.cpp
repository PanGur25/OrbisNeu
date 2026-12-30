// A vob with its children as a separate file

namespace GOTHIC_ENGINE {

	void WorldFiles::SaveVobTree(zSTRING path)
	{
		if (!theApp.pickedVob)
		{
			return;
		}
		zoptions->ChangeDir(DIR_WORLD);

		HandleWorldBeforeSave();
		ogame->GetWorld()->SaveVobSubtree(path, theApp.pickedVob, 0, 0);
		HandleWorldAfterSave();
	}

	void WorldFiles::OpenVobTree(zSTRING path, bool globalInsert, bool insertNearCamera)
	{

		zoptions->ChangeDir(DIR_WORLD);

		zCVob* baseVob = theApp.pickedVob;
		zCVob* vobWaypoint = dynamic_cast<zCVobWaypoint*>(theApp.pickedVob);
		oCItem* pItem = dynamic_cast<oCItem*>(theApp.pickedVob);

		if (!baseVob || vobWaypoint || pItem || globalInsert)
		{
			zCArray<zCVob*> resultList;
			zCWorld* world = ogame->GetWorld();

			world->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

			if (resultList.GetNumInList() > 0)
			{
				baseVob = resultList.GetSafe(rand() % resultList.GetNumInList());

				if (!baseVob)
				{
					std::cout << "Can't find a levelCompo to insert a vobtree!" << std::endl;
					return;
				}
			}
		}



		zCVob* parentVob = vobHierarchy.GetParentVob(baseVob);

		if (parentVob && parentVob->IsPFX())
		{
			print.PrintRed(GetLang("CANT_APPLY_PARENT_VOB"));

			return;

		};


		parentVob->AddRef();


		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
		zCVob* vob = ogame->GetWorld()->MergeVobSubtree(path, parentVob, zCWorld::zWLD_LOAD_MERGE_ADD);


		if (insertNearCamera)
		{
			zVEC3	pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
			zVEC3	dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld();

			HandleVobTranslation(vob, pos + dir * 150);
		}
		


		zRELEASE(parentVob);

		AddChildsToList(vob->globalVobTreeNode);

		worldChanges.Set(true);
		

		theApp.SetSelectedVob(vob, "OpenVobTree");

		if (theApp.pickedVob)
		{
			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((uint)theApp.pickedVob);
		}

		vobProperties.SelectObject(theApp.pickedVob);


		if (vobWaypoint || pItem)
		{
			
		}
		else
		{

		}
		print.PrintRed(GetLang("UNION_VOBTREE_INSERT"));


		zinput->ClearKey(MOUSE_LEFT);
		ClearLMB();

		theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);


		if (auto selVob = theApp.GetSelectedVob())
		{

			auto onSelect = (onSelectNode)GetProcAddress(theApp.module, "Export_SelectNodeByPtr");
			onSelect((uint32)selVob);

		}
	}
}
