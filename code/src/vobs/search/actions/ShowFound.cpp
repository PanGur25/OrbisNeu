// Actions with the found vobs: show them in the list

namespace GOTHIC_ENGINE {

	int SpacerApp::SearchShowFound(int radius, int searchOCItem)
	{
		static auto callFunc = (addToVobList)GetProcAddress(theApp.module, "AddSearchVobResult");
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;

		//RX_Begin(10);

		// sorting search result by vob names
		std::vector<std::pair<std::string, zCVob*>> vobsWithNames;
		vobsWithNames.reserve(resultFound.GetNumInList());

		for (int i = 0; i < resultFound.GetNumInList(); i++)
		{
			if (auto pVob = resultFound.GetSafe(i))
			{
				zSTRING name = GetVobName(pVob);
				vobsWithNames.emplace_back(name, pVob);
			}
		}

		resultFound.DeleteList();

		std::sort(vobsWithNames.begin(), vobsWithNames.end(),
			[](const auto& a, const auto& b) { return a.first < b.first; });

		for (size_t i = 0; i < vobsWithNames.size(); ++i) {
			resultFound.InsertEnd(vobsWithNames[i].second);
		}

		//RX_End(10);

		//cmd << "SORT: " << RX_PerfString(10) << endl;

		for (int i = 0; i < resultFound.GetNum(); i++)
		{
			zCVob* vob = resultFound[i];

			if (vob)
			{
				if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
				{
					continue;
				}

				zSTRING name = GetVobName(vob);

				if (searchOCItem)
				{
					if (auto pCont = vob->CastTo<oCMobContainer>())
					{
						std::string itemNameSearch = theApp.search.searchVobNameGlobal.Upper().ToChar();

						if (itemNameSearch.length() > 0)
						{
							std::string contains = pCont->contains.Upper().ToChar();

							name += " | [x" + Z GetAmountInContainer(contains, itemNameSearch) + "]";
						}
					}
				}

				Stack_PushString(name);

				callFunc((uint)vob);

				resultCount += 1;
			}
		}

		return resultCount;
	}

	// waypoints without connections
	int SpacerApp::SearchShowSingleWaypoints(int radius)
	{
		static auto callFunc = (addToVobList)GetProcAddress(theApp.module, "AddSearchVobResult");
		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		int resultCount = 0;
		Array<uint> arr; // already processed

		zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

		if (waynet)
		{
			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				zCVob* vob = resultFound[i];

				if (vob)
				{
					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					if (auto curWp = vob->CastTo<zCVobWaypoint>())
					{
						if (auto realWp = waynet->GetWaypoint(curWp->GetVobName()))
						{
							if (realWp->GetNumberOfWays() == 0)
							{
								if (arr.SearchEqual((uint)vob) == Invalid)
								{
									Stack_PushString(GetVobName(vob));

									arr.Insert((uint)vob);

									callFunc((uint)vob);

									resultCount += 1;
								}
							}
						}
					}
				}
			}
		}

		return resultCount;
	}
}
