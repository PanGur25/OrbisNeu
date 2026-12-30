// Functions for the interface. Materials, their filters and texture coordinates

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_FillMatListByFilterName() {

			CString name = Stack_PeekString();
			mf.FillMatListByFilterName(name);
		}

		__declspec(dllexport) int Extern_FillMat_GetCurrentMat_FilterIndex() {
			
			if (mm.matSelectedInTree)
			{
				return mm.matSelectedInTree->libFlag;
			}
			return 0;
		}

		__declspec(dllexport) int Extern_FillMat_GetCurrentMat_GroupIndex() {

			if (mm.matSelectedInTree)
			{
				return mm.matSelectedInTree->matGroup;
			}
			return 0;
		}

		__declspec(dllexport) void Extern_FillMat_ApplyFilterAndGroup(int filter, int gr, int followFilter, int changeFilter) {

			if (mm.matSelectedInTree)
			{
				auto mat = mm.matSelectedInTree;

				mat->SetMatGroup((zTMat_Group)gr);
				mat->libFlag = filter;

				auto AddProps = (callVoidFunc)GetProcAddress(theApp.module, "AddProps");

				Stack_PushString("");
				Stack_PushString("");

				AddProps();


				if (followFilter || !changeFilter)
				{
					zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

					arch->SetStringEOL(zSTRING("\n"));
					arch->WriteObject(mat);
					zSTRING arcString;
					arch->GetBufferString(arcString);

					vobProperties.SetProperties(arcString, "zCMaterial");
					arch->Close();
					zRELEASE(arch);

					mm.OnSelectMaterial(mat);
				}

				
			}
			else
			{
				print.PrintRed("No selected mat");
			}
			
		}

		__declspec(dllexport) void Extern_SelectMat(void* ptr) {

			zCMaterial* pMat = (zCMaterial*)ptr;


			if (!IsValidZObject(ptr))
			{
				MessageBox(0, "Bad material pointer in Extern_SelectMat!", 0, 0);
				OutFile("Bad material pointer in Extern_SelectMat: " + AHEX32((int)ptr), false);
				return;
			}


			OutFile("Extern_SelectMat: " + AHEX32((int)pMat), false);

			if (pMat)
			{
				theApp.SetSelectedVob(NULL);

				auto pickMode = picking.GetPickMode();

				if (pickMode != SWM_MATERIALS)
				{
					pickMode = SWM_MATERIALS;

					theApp.options.SetIntVal("bToggleWorkMode", TRUE);
					theApp.options.Apply();

					auto func = (callIntFunc)GetProcAddress(theApp.module, "TogglePickMaterialIcon");

					func(TRUE);
				}

				//print.PrintRed(Z pickMode);

				auto sel = mm.GetCurrentSelection();

				if (sel && sel->mat && sel->mat != pMat)
				{
					if (sel->mat->GetName() != pMat->GetName())
					{
						//cmd << "cur: " << sel->mat->GetName() << " new: " << pMat->GetName() << endl;
						//mm.CleanSelection();
					}
					
				}
				mm.SelectMaterial(pMat);
			}
		}

		__declspec(dllexport) void Extern_FilterMat_SaveFilters()
		{
			if (mf.init)
			{
				mf.SaveFilterList();
			}
		}

		__declspec(dllexport) void Extern_FillMat_AddNewFilter()
		{
			CString name = Stack_PeekString();
			mf.AddNewFilter(name);
		}

		__declspec(dllexport) void Extern_MatFilter_SaveCurrentFilter()
		{
			int index = Stack_PeekInt();
			mf.SaveCurrentFilter(index);
		}

		__declspec(dllexport) void Extern_MatFilter_RenameFilter()
		{
			int index = Stack_PeekInt();
			CString name = Stack_PeekString();
			mf.OnRenameFilter(index, name);
		}

		__declspec(dllexport) void Extern_MatFilter_UpdateTextureShowSettings()
		{
			mf.bResizeSmallTextures = Stack_PeekInt();
			mf.bUseCenterAligment = Stack_PeekInt();
			mf.bUseAlphaChannels = Stack_PeekInt();

			mf.removeTextureCacheNext = true;


			if (mm.matSelectedInTree)
			{
				mm.ExtractTexture(mm.matSelectedInTree);
			}
			

		}

		__declspec(dllexport) void Extern_Filter_CreateNewMaterial()
		{
			CString name = Stack_PeekString();
			int index = Stack_PeekInt();
			mf.CreateNewMat(name, index);
		}

		__declspec(dllexport) void Exter_MatFilter_SearchMatByName()
		{
			CString name = Stack_PeekString();
			mf.SearchMaterialByName(name);
		}

		__declspec(dllexport) void Extern_MatFilter_RemoveFilterByIndex()
		{
			int index = Stack_PeekInt();
			mf.RemoveFilterByIndex(index);
		}

		__declspec(dllexport) void Extern_SetFilterMatActive(bool toggle) {

			theApp.filterMatWindowActive = toggle;

			//print.PrintRed("filterMatWindowActive: " + Z(int)toggle);

			if (theApp.filterMatWindowActive)
			{
				if (theApp.pickedVob) theApp.pickedVob->SetDrawBBox3D(FALSE);
				if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);

				theApp.SetSelectedVob(NULL);
				waynetEditor.pickedWaypoint2nd = NULL;

				mm.CleanSelection();
				(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();

				theApp.options.SetIntVal("bToggleWorkMode", TRUE);
				theApp.options.Apply();

				auto func = (callIntFunc)GetProcAddress(theApp.module, "TogglePickMaterialIcon");

				func(TRUE);
			}
		}

		__declspec(dllexport) void Extern_OnExitPolySelectMod()
		{
			if (theApp.pickedVob) theApp.pickedVob->SetDrawBBox3D(FALSE);
			if (waynetEditor.pickedWaypoint2nd) waynetEditor.pickedWaypoint2nd->SetDrawBBox3D(FALSE);

			theApp.SetSelectedVob(NULL);
			waynetEditor.pickedWaypoint2nd = NULL;

			vobProperties.current_object = NULL;

			mm.CleanSelection();
			(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
		}

		__declspec(dllexport) void Extern_SetUV_Settings(float minA, float maxA, float distAngle, int ignoreNoColl)
		{
			mm.uvStruct.minArea = minA;
			mm.uvStruct.maxArea = maxA;
			mm.uvStruct.distAngle = distAngle;
			mm.uvStruct.ignoreNoColl = ignoreNoColl;
		}

		__declspec(dllexport) void Extern_UV_FindErrors()
		{
			mm.UV_FindErrors();
		}

		__declspec(dllexport) void Extern_UV_SetPolyRadius(int radius)
		{
			mm.uvStruct.radiusShowPolys = radius;
		}
	}
}
