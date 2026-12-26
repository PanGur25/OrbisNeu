// Names of vobs for the lists and messages, search for equal names

namespace GOTHIC_ENGINE {

	zSTRING GetVobNameSafe(zCVob* vob)
	{
		zSTRING result = "";

		if (vob)
		{
			if (!vob->GetVobName().IsEmpty())
			{
				result = vob->GetVobName();
			}
			else if (vob->GetVisual())
			{
				result = vob->GetVisual()->GetVisualName();
			}
			else
			{
				result = "vob1";
			}

			result = result + " (" + vob->_GetClassDef()->GetClassName_() + ")";
		}

		return result;
	}

	zSTRING GetVobClassName(zCVob* vob)
	{
		zSTRING str = "";

		if (vob && vob->_GetClassDef())
		{
			str = "(" + vob->_GetClassDef()->className + ")";
		}

		return str;
	}

	zSTRING GetCleanVobName(zCVob* vob)
	{
		zSTRING str = "";

		if (vob)
		{
			str = vob->GetVobName();
		}

		return str;
	}

	zSTRING GetVobName(zCVob* vob)
	{
		zSTRING str = "";

		if (vob)
		{
			
			if (dynamic_cast<zCVobLevelCompo*>(vob))
			{
				if (vob->GetVisual())
				{

					str = vob->GetVisual()->GetVisualName().ToChar();
				}
				else
				{
					str = vob->GetVobName().ToChar();
				}

				/*str = str + " [Children Count: ";

				childrenCountVob = 0;
				GetChildrenCount(vob->globalVobTreeNode);

				str = str + ToStr(childrenCountVob - 1);
				str = str + "]";
				*/
			}
			else
			
			{
				// generate the name of the item	
				if (!vob->GetVobName().IsEmpty())
				{
					str = vob->GetVobName();
				}
				else if (vob->GetVisual())
				{
					str = vob->GetVisual()->GetVisualName();
				}
				else
				{
					str = "vob1";
				}

				str = str + " (";
				str = str + vob->_GetClassDef()->GetClassName_();
				str = str + ")";
			}




		}

		return str;
	}

	int CheckUniqNameExistResult(CString name)
	{
		int result = 0;

		zSTRING vobName = zSTRING(name).Upper();

		if (theApp.pickedVob)
		{
			if (/*dynamic_cast<zCMover*>(theApp.pickedVob)*/
				dynamic_cast<zCVobSpot*>(theApp.pickedVob)
				|| dynamic_cast<zCVobWaypoint*>(theApp.pickedVob))
			{


				if (vobName.Length() == 0)
				{
					result = 2;
				}

				if (vobName.Length() > 0)
				{

					zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

					if (waynet)
					{
						zCWaypoint* found = waynet->GetWaypoint(vobName);

						if (found)
						{
							result = 1;
						}
					}

					zCArray<zCVob*> resultSearch;

					ogame->GetWorld()->SearchVobListByName(vobName, resultSearch);

					if (resultSearch.GetNumInList() > 0)
					{
						for (int i = 0; i < resultSearch.GetNumInList(); i++)
						{
							if (resultSearch.GetSafe(i) != theApp.pickedVob)
							{
								result = 1;
								break;
							}
						}
					}
				}
				
				
			}
		}
		else if (mm.matSelectedInTree)
		{
			zSTRING matName = vobName.Upper();

			zCClassDef* classDef = zCMaterial::classDef;

			zCMaterial*	mat = 0;
			int numOfMats = classDef->objectList.GetNum();


			for (int i = 0; i < numOfMats; i++)
			{
				mat = dynamic_cast<zCMaterial*>(classDef->objectList[i]);

				if (mat && mat->GetName() == matName && mm.matSelectedInTree != mat)
				{
					result = 1;
					break;
				}

			}
		}


		return result;
	}

	bool CheckVobNameExist(CString name, bool isWaypoint)
	{
		bool result = false;


		//std::cout << "CheckVobNameExist: looking for " << name << std::endl;


		zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

		if (waynet)
		{
			zCWaypoint* found = waynet->GetWaypoint(zSTRING(name).Upper());

			if (found)
			{
				//std::cout << "CheckVobNameExist: found waypoint " << name << std::endl;
				result = true;
			}
		}


		zCVob* vob = ogame->GetWorld()->SearchVobByName(zSTRING(name).Upper());

		if (vob)
		{
			//std::cout << "CheckVobNameExist: found vob " << name << std::endl;
			result = true;
		}

		return result;
	}

	void PrintMobName(oCMOB* pMob)
	{
		if (!pMob) return;

		if (pMob->name.Length() == 0)
		{
			return;
		}

		if (auto visual = pMob->GetVisual())
		{
			zPOINT3 focusNamePosWS;

			focusNamePosWS = pMob->GetBBox3DWorld().GetCenter();
			focusNamePosWS.n[VY] += (pMob->GetBBox3DWorld().maxs.n[VY] - pMob->GetBBox3DWorld().mins.n[VY]) * 0.82F;

			zCCamera::activeCam->Activate();
			zPOINT3	  ProjPoint1 = zCCamera::activeCam->Transform(focusNamePosWS);
			if (ProjPoint1[VZ] > 0.0f)
			{
				auto symbolCheck = parser->GetSymbol(pMob->name);

				zSTRING text = "";
				bool errorFound = false;

				// if found a proper string in scripts
				if (symbolCheck)
				{
					if (symbolCheck->type == zPAR_TYPE_STRING)
					{
						text = parser->GetScriptString(pMob->name);
					}
					else
					{
						text = Z GetLang("MSG_ERR_FOCUSNAME_BAD_TYPE") + pMob->name;
						errorFound = true;
					}
					
				}
				else
				{
					text = Z GetLang("MSG_ERR_NO_SUCH_VAR_ATALL") + pMob->name;
					errorFound = true;
				}
				
				auto scene = "ScemeName: " + pMob->GetScemeName();
				

				zPOINT2	  ProjPoint2;
				zCCamera::activeCam->Project(&ProjPoint1, ProjPoint2[VX], ProjPoint2[VY]);
				ProjPoint2[VX] = ProjPoint2[VX] - screen->nax(screen->FontSize(text) / 2);

				// CLAMP
				int nX = screen->anx(ProjPoint2[VX]);
				int nY = screen->any(ProjPoint2[VY]);

				if (nY < screen->FontY()) nY = screen->FontY();
				if (nY > 8192 - screen->FontY()) nY = 8192 - screen->FontY();

				// [Ulf] Clampen auch in X-Richtung
				zClamp(nX, 0, 8191 - screen->FontSize(text));


				if (errorFound)
				{
					zCOLOR safeCol = screen->fontColor;
					screen->SetFontColor(GFX_RED);
					screen->Print(nX, nY, text);
					screen->SetFontColor(safeCol);
				}
				else
				{
					screen->Print(nX, nY, text);
				}
			
				if (theApp.options.GetIntVal("bShowMobScheme"))
				{
					screen->Print(nX, nY + 220, scene);
				}
				
			};
		}
	}

	void PrintItemName(oCItem* pItem)
	{
		if (!pItem) return;



		if (auto visual = pItem->GetVisual())
		{
			zPOINT3 focusNamePosWS;

			focusNamePosWS = pItem->GetBBox3DWorld().GetCenter();
			focusNamePosWS.n[VY] += (pItem->GetBBox3DWorld().maxs.n[VY] - pItem->GetBBox3DWorld().mins.n[VY]) * 1.75F;

			zCCamera::activeCam->Activate();
			zPOINT3	  ProjPoint1 = zCCamera::activeCam->Transform(focusNamePosWS);
			if (ProjPoint1[VZ] > 0.0f)
			{
				auto text = pItem->GetName(0);

				zPOINT2	  ProjPoint2;
				zCCamera::activeCam->Project(&ProjPoint1, ProjPoint2[VX], ProjPoint2[VY]);
				ProjPoint2[VX] = ProjPoint2[VX] - screen->nax(screen->FontSize(text) / 2);

				// CLAMP
				int nX = screen->anx(ProjPoint2[VX]);
				int nY = screen->any(ProjPoint2[VY]);

				if (nY < screen->FontY()) nY = screen->FontY();
				if (nY > 8192 - screen->FontY()) nY = 8192 - screen->FontY();

				// [Ulf] Clampen auch in X-Richtung
				zClamp(nX, 0, 8191 - screen->FontSize(text));

				screen->Print(nX, nY, text);

			};
		}
	}

	bool IsItemExistsInScript(zSTRING itemInstName)
	{
		static int oCItemIndex = parser->GetIndex(oCItem::classDef->scriptClassName);

		int itemIndex = parser->GetIndex(itemInstName);

		return parser->GetBaseClass(itemIndex) == oCItemIndex;

	}

	bool FindVobByName(zSTRING triggerName)
	{
		zCArray<zCVob*> activeVobList;

		auto pVob = ogame->GetWorld()->SearchVobByName(triggerName);

		return pVob != NULL;
	}

	bool IsVobWaypointOrFreepoint(zCVob* pVob)
	{
		if (!pVob) return false;

		auto pWP = pVob->CastTo<zCVobWaypoint>();
		auto pFP = pVob->CastTo<zCVobSpot>();

		return pWP || pFP;
	}
}
