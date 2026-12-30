// Search for vobs around the camera and the range of view

namespace GOTHIC_ENGINE {

	void SetRangeVobs()
	{
		float drawDist = ((float)theApp.options.GetIntVal("rangeVobs") / 1000);

		ogame->GetWorld()->SetVobFarClipZScalability(drawDist);
	}

	void SetRangeWorld()
	{
		float drawDist = ((float)theApp.options.GetIntVal("rangeWorld") / 1000);

		if (zCSkyControler::s_activeSkyControler)
		{
			zCSkyControler::s_activeSkyControler->SetFarZ(drawDist * 10000);
			zCSkyControler::s_activeSkyControler->SetFarZScalability(drawDist);
		}

	}

	void FindNearestVobs()
	{
		zCWorld* world = ogame->GetWorld();
		zCVob* pickedVob = theApp.GetSelectedVob();


		zTBBox3D box;

		zCVob* camVob = ogame->GetCamera()->connectedVob;

		zVEC3 normCamera = camVob->GetAtVectorWorld().Normalize();

		int type = vobTypeHighlight.vobListSelectedIndex;
		zCArray<zCVob*>resVobList;
		zCArray<zCVob*>finalResultList;


		theApp.exports.toggleUIElement(UIElementType::UI_WIN_VOBLIST, FALSE);
		(callVoidFunc)GetProcAddress(theApp.module, "ClearVobList")();

		static auto GetSearchRadius = (voidFuncPointer)GetProcAddress(theApp.module, "GetSearchRadius");


		int radius = GetSearchRadius();

		box.maxs = camVob->GetPositionWorld() + zVEC3(radius, radius, radius);
		box.mins = camVob->GetPositionWorld() - zVEC3(radius, radius, radius);

		

		ogame->GetWorld()->CollectVobsInBBox3D(resVobList, box);


		
		//cmd << "SearchType: " << type << endl;

		for (int i = 0; i < resVobList.GetNumInList(); i++)
		{
			auto pVob = resVobList.GetSafe(i);

			if (
				!pVob 
				|| pVob == helperVobs.currentVobRender 
				|| pVob == helperVobs.currenItemRender 
				|| pVob == helperVobs.floorVob 
				|| pVob == bboxEditor.bboxMaxsVob
				|| pVob == bboxEditor.bboxMinsVob
				|| IsSpacerVob(pVob)
				)
			{
				continue;
			}

			if (type == 0)
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 1 && pVob->_GetClassDef()->GetClassName_() == "zCVob")
			{
				if (pVob->GetVisual())
				{
					if (pVob->GetVisual()->GetVisualName().Upper().Search(".TGA", 1) == -1)
					{
						finalResultList.Insert(pVob);
					}
				}
				else
				{
					finalResultList.Insert(pVob);
				}
					
					
				
			}
			else if (type == 2 && dynamic_cast<oCItem*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 3 && dynamic_cast<zCVobSpot*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 4 && dynamic_cast<zCVobWaypoint*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 5 && dynamic_cast<zCVobSound*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 6 && pVob->GetVisual())
			{
				if (pVob->GetVisual()->GetVisualName().Upper().Search(".TGA", 1) != -1 )
				{
					finalResultList.Insert(pVob);
				}
				
			}
			else if (type == 7 && dynamic_cast<zCTrigger*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 8 && dynamic_cast<oCMOB*>(pVob))
			{
				finalResultList.Insert(pVob);
			}
			else if (type == 9 && !pVob->GetShowVisual() && pVob->GetVisual())
			{
				finalResultList.Insert(pVob);
			}
			// PFX
			else if (type == 11 && pVob->GetVisual() && (pVob->GetVisual()->GetVisualName().EndWith(".pfx") || pVob->GetVisual()->GetVisualName().EndWith(".PFX")))
			{
				finalResultList.Insert(pVob);

				//cmd << "GetVobName: " << GetVobName(resVobList.GetSafe(i)) << endl;
			}
			// zones
			else if (type == 12 && pVob->CastTo<zCZone>())
			{
				finalResultList.Insert(pVob);

				//cmd << "GetVobName: " << GetVobName(resVobList.GetSafe(i)) << endl;
			}
			else if (type == 13)
			{
				if (pVob->CastTo<oCZoneMusic>())
				{
					finalResultList.Insert(pVob);
				}

			}
		}

		//zCVobLight
		if (type == 0 || type == 10)
		{
			auto pos = camVob->GetPositionWorld();
			zCArray<zCVob*> lightList;

			ogame->GetWorld()->SearchVobListByClass(zCVobLight::classDef, lightList, 0);

			for (int i = 0; i < lightList.GetNumInList(); i++)
			{
				if (auto pLight = lightList.GetSafe(i))
				{
					if (pLight->GetPositionWorld().Distance(pos) <= radius)
					{
						finalResultList.Insert(pLight);
					}
				}
			}
		}


		//ogame->GetWorld()->SearchVobListByBaseClass(lightClassdef, resVobList, 0);

		// sorting by names
		std::vector<std::pair<std::string, zCVob*>> vobsWithNames;
		vobsWithNames.reserve(finalResultList.GetNumInList());

		for (int i = 0; i < finalResultList.GetNumInList(); i++)
		{
			if (auto pVob = finalResultList.GetSafe(i))
			{
				zSTRING name = GetVobName(pVob);
				vobsWithNames.emplace_back(name, pVob);
			}

		}

		finalResultList.DeleteList();

		std::sort(vobsWithNames.begin(), vobsWithNames.end(),
			[](const auto& a, const auto& b) { return a.first < b.first; });


		for (size_t i = 0; i < vobsWithNames.size(); ++i) {
			finalResultList.InsertEnd(vobsWithNames[i].second);
		}

		for (int i = 0; i < finalResultList.GetNumInList(); i++)
		{
			zCVob* nextVob = finalResultList.GetSafe(i);


			if (nextVob && (nextVob->GetDistanceToVob(*ogame->GetCamera()->connectedVob) <= radius * 2) 
				&& nextVob != ogame->GetCamera()->connectedVob
				&& nextVob != helperVobs.currentVobRender 
				&& nextVob != helperVobs.currenItemRender
				&& !IsSpacerVob(nextVob)
				)
			{
				

				static addToVobList addEntry = (addToVobList)GetProcAddress(theApp.module, "AddToVobList");
				Stack_PushString(GetVobName(nextVob));
				addEntry((uint)nextVob);
				//vc->AddVob(nextVob);
			}
		}

		theApp.exports.toggleUIElement(UIElementType::UI_WIN_VOBLIST, TRUE);
	}
}
