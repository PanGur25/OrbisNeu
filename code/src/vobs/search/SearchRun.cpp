// Search for vobs: the search and the action with the found vobs

namespace GOTHIC_ENGINE {

	static int Compare_VobNames(const void *arg1, const void *arg2)
	{
		zCVob* pVob1 = *((zCVob**)arg1);
		zCVob* pVob2 = *((zCVob**)arg2);

		//cmd << "Compare try: ";

		zSTRING name1 = pVob1->GetVobName();
		zSTRING name2 = pVob2->GetVobName();

		

		int result = strcmp(name1, name2);

		//cmd << name1 << ";" << name2 << " Result: " << result << endl;

		return result;

	}

	int SpacerApp::SearchFillVobClass(bool derived, bool hasChildren, int type, int selectedCount, int fastSearchTypeMask, int matchNames, int searchOCItem, int radius)
	{
		static auto callFuncOnEnd = (callVoidFunc)GetProcAddress(theApp.module, "OnSearchResultEnd");

		
		int resultCount = 0;


		//cmd << "SearchFillVobClass: derived " << derived << " hasChildren " << hasChildren << " type: " << type 
			//<< " sel: " << selectedCount << " onlyVisOrName: " << onlyVisualOrName << endl;

		SearchVobType searchType = (SearchVobType)type;

		zCArray<zCVob*> result;
		resultFound.DeleteList();


		zCVob* curTempVob = NULL;

		curTempVob = search.cur_vob;

		if (!curTempVob)
		{
			bool debug = false; // debug output to console

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass(search): EXIT - search.cur_vob == NULL (no source class)" << endl;
			return 0;
		}


		exports.toggleUIElement(UIElementType::UI_LIST_SEARCH_RESULT, FALSE);

		//cmd << "Search: " << curTempVob->GetClassDef()->className << endl;

		ogame->GetWorld()->SearchVobListByClass(curTempVob->GetClassDef(), result, 0);

		if (derived)
		{
			ogame->GetWorld()->SearchVobListByBaseClass(curTempVob->GetClassDef(), result, 0);
		}

		std::unordered_set<zCVob*> pHashVobs;
		int dub = 0;


		for (int i = 0; i < result.GetNumInList(); i++)
		{
			auto pVob = result.GetSafe(i);

			// don't add OrbisNeu vobs in search result
			if (IsSpacerVob(pVob))
			{
				continue;
			}

			auto it = pHashVobs.find(pVob);

			if (it == pHashVobs.end())
			{
				pHashVobs.insert(pVob);
			}
			else
			{
				//cmd << "Found dublicate: " << (dub++) << endl;
			}
		}

		result.DeleteList();

		for (auto& entry : pHashVobs)
		{
			result.InsertEnd(entry);
		}


		//cmd << "result: " << result.GetNum() << endl;

		//result.RemoveDoubles();
		int num = result.GetNumInList();


		//cmd << "SearchWithRadius: " << radius << endl;
		
		Common::Map<CString, zCVob*> vobsNamesMap;
		zCArraySort<zCVob*> resultSorted;

		for (int i = 0; i < num; i++)
		{
			auto pVobCur = result[i];

			if (!pVobCur)continue;

			if (dynamic_cast<zCVobLevelCompo*>(pVobCur))	continue;
			if (pVobCur == ogame->GetCamera()->GetVob())	continue;

			

			// search for duplicate names
			if (matchNames)
			{
				

				auto name = pVobCur->GetVobName();

				if (name.Length() > 0)
				{
					auto& foundPair = vobsNamesMap[name];

					if (!foundPair.IsNull())
					{
						resultSorted.Insert(pVobCur);
						resultSorted.Insert(foundPair.GetValue());
					}
					else
					{
						vobsNamesMap.Insert(name, pVobCur);
					}

					
				}
				continue;
			}
		

			if (selectedCount > 0)
			{
				if (hasChildren)
				{
					if (result[i]->HasChildren())
					{
						SearchHandleVob(result[i], selectedCount, fastSearchTypeMask);
						
					}
				}
				else
				{
					SearchHandleVob(result[i], selectedCount, fastSearchTypeMask);
				}
				
			}
			else
			{
				if (hasChildren)
				{
					if (result[i]->HasChildren())
					{
						
						resultFound.Insert(result[i]);
						
					}
				}
				else
				{
					
					resultFound.Insert(result[i]);
					
					
				}
				
			}

		}

		//search by name of vob (item) in chests
		if (searchOCItem)
		{
			zCArray<zCVob*> pListMobCont;

			ogame->GetWorld()->SearchVobListByClass(oCMobContainer::classDef, pListMobCont, 0);

			zSTRING itemNameSearch = theApp.search.searchVobNameGlobal.Upper();

			if (itemNameSearch.Length() > 0)
			{
				for (int i = 0; i < pListMobCont.GetNumInList(); i++)
				{
					auto pVob = pListMobCont.GetSafe(i);

					if (pVob)
					{
						if (auto pCont = pVob->CastTo<oCMobContainer>())
						{
							if (pCont && pCont->contains.Upper().Contains(itemNameSearch))
							{
								resultFound.Insert(pVob);

							}
						}
					}


				}
			}

			
		}

		// look for duplicate vob names on the map
		if (matchNames && resultSorted.GetNumInList() > 0)
		{

			resultSorted.RemoveDoubles();

			//cmd << "found names: " << resultSorted.GetNumInList() << endl;

			

			if (resultSorted.GetNumInList() >= 2)
			{
				resultSorted.SetCompare(Compare_VobNames);

				resultSorted.BestSort();


				//cmd << "Sorting..." << endl;
			}
			
			resultFound.DeleteList();

			for (int i = 0; i < resultSorted.GetNumInList(); i++)
			{
				resultFound.InsertEnd(resultSorted[i]);

				//cmd << resultSorted[i]->GetVobName() << endl;
			}
		}

		// final found count (for the "vobs to process" report in the UI)
		theApp.search.lastFoundCount = resultFound.GetNum();

		switch (searchType)
		{
		case SearchVobType::Search: resultCount = SearchShowFound(radius, searchOCItem); break;
		case SearchVobType::SearchSingleWP: resultCount = SearchShowSingleWaypoints(radius); break;
		case SearchVobType::Convert: resultCount = SearchConvertFound(radius, selectedCount); break;
		case SearchVobType::ReplaceVobTree: resultCount = SearchReplaceFound(radius); break;
		case SearchVobType::Remove: resultCount = SearchRemoveFound(radius); break;
		case SearchVobType::DynColl: resultCount = SearchToggleDynColl(radius); break;
		case SearchVobType::Rename: resultCount = SearchRenameFound(radius); break;
		}



		bool debug = false; // debug output to console

		if (debug)
			cmd << "[REMOVE] pre callFuncOnEnd" << endl;

		callFuncOnEnd();

		if (debug)
			cmd << "[REMOVE] post callFuncOnEnd" << endl;

		exports.toggleUIElement(UIElementType::UI_LIST_SEARCH_RESULT, TRUE);

		if (debug)
			cmd << "[REMOVE] SearchFillVobClass end, resultCount=" << resultCount << endl;

		//cmd << A resultCount << endl;
		return resultCount;
	}
}
