// Error report, vobs: default zones, start point, lights

namespace GOTHIC_ENGINE {

	// the world may have only one vob of this class
	void ErrorReport::CheckSingleVob(zCClassDef* classDef, ErrorReportProblemType problem, bool required)
	{
		zCArray<zCVob*> resultList;

		ogame->GetWorld()->SearchVobListByClass(classDef, resultList, 0);

		int count = resultList.GetNumInList();

		if (count > 1 || (required && count == 0))
		{
			AddVobEntry(ERROR_REPORT_TYPE_CRITICAL, problem, count > 0 ? resultList.GetSafe(0) : NULL, "");
		}
	}

	void ErrorReport::CheckZones()
	{
		CheckSingleVob(zCZoneZFogDefault::classDef, ERROR_REPORT_PROBLEM_TYPE_FOG_ZONES, true);
		CheckSingleVob(zCZoneVobFarPlaneDefault::classDef, ERROR_REPORT_PROBLEM_TYPE_VOB_ZONES, true);
		CheckSingleVob(oCZoneMusicDefault::classDef, ERROR_REPORT_PROBLEM_TYPE_MUSIC_ZONES, true);
		CheckSingleVob(zCVobStartpoint::classDef, ERROR_REPORT_PROBLEM_TYPE_STARTPOINT, false);
	}

	void ErrorReport::CheckLights(int autoFix)
	{
		zCArray<zCVob*> resultList;

		ogame->GetWorld()->SearchVobListByClass(zCVobLight::classDef, resultList, 0);

		// find close light sources (double)
		float threshHoldDouble = 8.5f;
		std::unordered_set<int> setFoundIndexes;

		setFoundIndexes.reserve(100);

		//cmd << "zCVobLight: " << resultList.GetNumInList() << endl;

		if (resultList.GetNumInList() > 1)
		{
			for (int i = 0; i < resultList.GetNumInList(); i++)
			{
				if (auto pVob = resultList.GetSafe(i))
				{
					for (int j = 0; j < resultList.GetNumInList(); j++)
					{
						if (auto pVob2 = resultList.GetSafe(j))
						{
							if (i != j)
							{
								if (setFoundIndexes.find(j) == setFoundIndexes.end())
								{
									//cmd << "setFoundIndexes: " << j << endl;

									if (pVob->GetPositionWorld().Distance(pVob2->GetPositionWorld()) <= threshHoldDouble)
									{
										//cmd << "Insert: " << j << endl;
										setFoundIndexes.insert(j);

										AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_LIGHT_CLOSE_TOGETHER, pVob2, "");
									}
								}
							}
						}
					}
				}
			}
		}

		auto bsp = ogame->GetGameWorld()->GetBspTree();
		bool searchBadLightNoPortals = bsp && bsp->bspTreeMode == zBSP_MODE_OUTDOOR;

		for (int i = 0; i < resultList.GetNumInList(); i++)
		{
			if (auto pVob = resultList.GetSafe(i))
			{
				if (auto pLight = pVob->CastTo<zCVobLight>())
				{
					if (pLight->GetCollDetDyn())
					{
						if (autoFix)
						{
							pLight->SetCollDetDyn(FALSE);
							cmd << "Fixing DynColl for zCVobLight: " << WHEX32((int)pLight) << " " << pLight->GetVobName() << endl;
						}
						else
						{
							AddVobEntry(ERROR_REPORT_TYPE_WARNING, ERROR_REPORT_PROBLEM_TYPE_LIGHT_DYNCOLL, pLight, "");
						}
					}

					if (searchBadLightNoPortals && pLight->lightData.isStatic)
					{
						zSTRING* name = (zSTRING*)bsp->GetSectorNameVobIsIn(pLight);

						if (!name)
						{
							AddVobEntry(ERROR_REPORT_TYPE_INFO, ERROR_REPORT_PROBLEM_TYPE_STATIC_LIGHT_NO_PORTAL, pLight, "");
						}
					}
				}
			}
		}
	}
}
