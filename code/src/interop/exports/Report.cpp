// Functions for the interface. Report about errors, comparison of worlds

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_ReportCreateAll(int autoFix)
		{
			report.SearchAll(autoFix);
		}

		__declspec(dllexport) void Extern_CompareVobsPrepare()
		{
			visualCatalog.compareDynList.DeleteList();
			visualCatalog.compareVobsAll.DeleteList();
			visualCatalog.compareCatalogVisualsMap.clear();

			theApp.debug.CleanLines();

			ogame->GetWorld()->SearchVobListByBaseClass(zCVob::classDef, visualCatalog.compareVobsAll, NULL);

			cmd << "<==== COMMON REPORT ====>" << endl;
			cmd << "\nAllVobs in ZEN: " << visualCatalog.compareVobsAll.GetNum() << endl;


			for (int i = visualCatalog.compareVobsAll.GetNum() - 1; i >= 0; i--)
			{
				if (auto pVob = visualCatalog.compareVobsAll.GetSafe(i))
				{
					if (!pVob->GetVisual() || !pVob->showVisual || pVob->CastTo<oCItem>() || pVob->CastTo<zCMover>() || IsSpacerVob(pVob))
					{
						visualCatalog.compareVobsAll.RemoveOrderIndex(i);
					}
				}
			}

			cmd << "Filtered vobs for compare: " << visualCatalog.compareVobsAll.GetNum() << endl;

		}

		__declspec(dllexport) void Extern_CompareVobsAfter()
		{
			std::unordered_set<std::string> uniqVobNames;
			uniqVobNames.reserve(100);
			

			cmd << "\n<REPORT Bad Coll> Count: " << endl;

			// looking for vobs with bad collision
			for (int i = 0; i < visualCatalog.compareVobsAll.GetNumInList(); i++)
			{
				if (auto pVob = visualCatalog.compareVobsAll.GetSafe(i))
				{
					if (auto pVisual = pVob->GetVisual())
					{
						auto vobVisual = pVisual->GetVisualName();
						auto vobVisualChar = vobVisual.ToChar();

						auto it = visualCatalog.compareCatalogVisualsMap.find(vobVisualChar);

						// Check if the key was found
						if (it != visualCatalog.compareCatalogVisualsMap.end()) 
						{
							if (pVob->GetCollDetDyn() != it->second)
							{
								// fixme?
								if (vobVisual.Contains(".3DS") && !vobVisual.Contains("INVISIBLE_"))
								{
									visualCatalog.compareDynList.InsertEnd(pVob);
									theApp.debug.AddLine(pVob->GetPositionWorld(), pVob->GetPositionWorld() + zVEC3(0, 3000, 0), GFX_RED, 100e3);
									

									if (uniqVobNames.find(vobVisualChar) == uniqVobNames.end())
									{
										uniqVobNames.insert(vobVisualChar);
										
									}
								}
							}
						}

					}
				}
			}


			

			std::vector<std::string> sortedVobNames(uniqVobNames.begin(), uniqVobNames.end());

			// Step 2: Sort the vector
			std::sort(sortedVobNames.begin(), sortedVobNames.end());

			// Step 3: Output the sorted elements
			for (const auto& name : sortedVobNames) 
			{
				cmd << "BadColl: " << name.c_str() << endl;
			}

			cmd << "\n<REPORT No Catalog>" << endl;

			// looking for vobs which are not in Vob Catalog

			std::unordered_set<zCVob*> noCatalogVobs;
			std::unordered_set<std::string> noCatalogVobsNames;

			noCatalogVobs.reserve(100);

			for (int i = 0; i < visualCatalog.compareVobsAll.GetNumInList(); i++)
			{
				if (auto pVob = visualCatalog.compareVobsAll.GetSafe(i))
				{
					if (auto pVisual = pVob->GetVisual())
					{
						auto vobVisual = pVisual->GetVisualName().Upper();
						auto vobVisualChar = vobVisual.ToChar();

						if (vobVisual.Contains(".3DS"))
						{
							if (visualCatalog.compareCatalogVisualsMap.find(vobVisualChar) == visualCatalog.compareCatalogVisualsMap.end())
							{
								if (noCatalogVobsNames.find(vobVisualChar) == noCatalogVobsNames.end())
								{
									noCatalogVobs.insert(pVob);
									noCatalogVobsNames.insert(vobVisualChar);
								}
							}
						}
					}
				}
			}


			for (const auto& item : noCatalogVobs) 
			{
				theApp.debug.AddLine(item->GetPositionWorld(), item->GetPositionWorld() + zVEC3(0, 3000, 0), GFX_GREEN, 100e3);
				cmd << item->visual->GetVisualName() << endl;
			}

			cmd << endl;
			cmd << GetLang("COLL_REPORT_ALL_BAD_COLL").ToChar() << visualCatalog.compareDynList.GetNumInList() << endl;
			cmd << GetLang("COLL_REPORT_ALL_NOT_CATALOG").ToChar() << noCatalogVobs.size() << endl;

			print.PrintRed(GetLang("COLL_REPORT_ALL_BAD_COLL").ToChar() + Z visualCatalog.compareDynList.GetNumInList());
			print.PrintRed(GetLang("COLL_REPORT_ALL_NOT_CATALOG").ToChar() + Z (int)noCatalogVobs.size());
			print.PrintRed(GetLang("REPORT_ALL_CONSOLE").ToChar());
		}

		__declspec(dllexport) void Extern_AddVobsDynCollListCompare()
		{
			int dyncoll = Stack_PeekInt();
			CString visual = Stack_PeekString();
			

			std::string visualCheck = visual.Upper().ToChar();

			if (visualCatalog.compareCatalogVisualsMap.find(visualCheck) == visualCatalog.compareCatalogVisualsMap.end())
			{
				visualCatalog.compareCatalogVisualsMap[visualCheck] = dyncoll;
			}

		}

		__declspec(dllexport) int Extern_CheckBadVisuals()
		{
			return (int)theApp.foundBadVisualNoExist;
		}
	}
}
