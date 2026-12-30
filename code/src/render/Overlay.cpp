// Text over the picture: the start screen, the selected vob and its visual, portals

namespace GOTHIC_ENGINE {

	Overlay overlay;

	void GetVobInfo() {

		zTBBox3D bbox;
		zCArray<zCVob*> found;
		zREAL distance = 2000;

		bbox.maxs = bbox.mins = ogame->GetCamera()->GetVob()->GetPositionWorld();
		bbox.maxs[0] += distance; bbox.maxs[1] += distance; bbox.maxs[2] += distance;
		bbox.mins[0] -= distance; bbox.mins[1] -= distance; bbox.mins[2] -= distance;
		ogame->GetWorld()->CollectVobsInBBox3D(found, bbox);


		zCVobSpot* spot = NULL;
		zCVobWaypoint* wp = NULL;
		zCOLOR color;
		zPOINT3 wsPoint1, csPoint1;
		zPOINT2 ssPoint1;
		color = GFX_RED;

		screen->SetFontColor(zCOLOR(255, 255, 255));

		int distDraw = 4000;

		for (int i = 0; i<found.GetNumInList(); i++)
		{
			auto vob = found.GetSafe(i);

			if (vob && vob->GetVobName() == "VOB_TEST_NAME" && vob->GetVisual())
			{
				zCProgMeshProto* progMesh = static_cast<zCProgMeshProto*>(vob->GetVisual());
				for (int i = 0; i<progMesh->numSubMeshes; i++)
				{
					if (auto mat = progMesh->subMeshList[i].material)
					{
						//mat->noCollDet = 1;
						PrintDebug(mat->GetName() + " " + Z mat->GetNoCollDet() + ", NoDet: " + Z mat->noCollDet);
					}
				}
			}
		}
	}

	void Overlay::RenderPortals()
	{
		static zCOLOR PORTALINFO_PC_COLOR = zCOLOR(128, 128, 128);	
		static zCOLOR PORTALINFO_CAM_COLOR = zCOLOR(0, 255, 0);
		static int PORTALINFO_TEXT_POS[2] = { 10, 10 };



		if (ogame->GetGameWorld() && ogame->GetGameWorld()->GetBspTree() && ogame->GetCamera() && ogame->GetCamera()->connectedVob)
		{
			zSTRING* name = (zSTRING*)ogame->GetGameWorld()->GetBspTree()->GetSectorNameVobIsIn(ogame->GetCamera()->connectedVob);


			if (name)
			{
				PrintDebug("Portal: " + *name);
			}
			else
			{
				//PrintDebug("No portal");
			}

		}


		zSTRING* camPortalName = NULL;
		zSTRING* playerPortalName = NULL;

		if (ogame->camVob)
			// getting portal name for camera object
			camPortalName = (zSTRING*)ogame->camVob->GetSectorNameVobIsIn();

		if (player)
			// getting portal name for player object
			playerPortalName = (zSTRING*)player->GetSectorNameVobIsIn();

		zCOLOR fontColor_old = screen->fontColor;

		/*
		// output info-text about camera vob
		screen->fontColor = PORTALINFO_CAM_COLOR;
		screen->Print(zPixelX(PORTALINFO_TEXT_POS[0]), zPixelY(PORTALINFO_TEXT_POS[1]), Z "Cam portal: " + (camPortalName ? *camPortalName : ""));

		// output info-text about player vob
		screen->fontColor = PORTALINFO_PC_COLOR;
		screen->Print(zPixelX(PORTALINFO_TEXT_POS[0]), zPixelY(PORTALINFO_TEXT_POS[1]) + screen->FontY(), Z "PC  portal: " + (playerPortalName ? *playerPortalName : ""));
		
		// restore screen font color
		screen->fontColor = fontColor_old;
		*/
		//----------------------------------------------------------------



		zCBspSector* sector = NULL;


		if (playerPortalName)
		{

			sector = player->groundPoly->material->bspSectorFront;

			for (int i = 0; i < sector->sectorPortals.GetNum(); i++)
			{

				zCPolygon* poly = sector->sectorPortals[i];

				DrawPolygon(poly, PORTALINFO_PC_COLOR);
			}
		}


		// protect ptr's
		if (camPortalName)
		{
			// getting sector ptr for camera object
			sector = ogame->camVob->groundPoly->material->bspSectorFront;

			// run through for all polygons of the portal
			for (int i = 0; i < sector->sectorPortals.GetNum(); i++)
			{
				// drawing polygon wire
				zCPolygon* poly = sector->sectorPortals[i];
				DrawPolygon(poly, PORTALINFO_CAM_COLOR);

			}
		}
	}

	zCArray<zSTRING> visualNotFound;

	void Overlay::ExtractVisualInfoShow(zCVisual* visual, int& start, int startX, int& longestLine, zSTRING& textToCopy)
	{
		if (!visual)
		{
			return;
		}


		// 3DS
		if (auto pProgMesh = visual->CastTo<zCProgMeshProto>())
		{
			auto trisCount = pProgMesh->GetNumTri();

			zSTRING text = "TrisCount: ";
			int lenOffset = pViewVobInfo->FontSize(text);

			pViewVobInfo->SetFontColor(zCOLOR(0, 255, 0));
			pViewVobInfo->Print(startX, start, text);

			pViewVobInfo->SetFontColor(zCOLOR(255, 255, 255, 255));
			pViewVobInfo->Print(startX + lenOffset, start, Z trisCount);
			start += 220;

			text = "\n" + text + Z trisCount;

			textToCopy += text;

			for (int i = 0; i < pProgMesh->numSubMeshes; i++)
			{

				auto mat = pProgMesh->subMeshList[i].material;

				

				if (mat && mat->texture)
				{
					zSTRING text = GetMaterialInfoAsString(mat);

					auto textureName = mat->texture->GetObjectName();

					auto checkName = textureName;

					checkName.Replace(".TGA", "-C.TEX");

					if (!Union_FileExists(checkName))
					{
						if (!visualNotFound.IsInList(textureName))
						{
							visualNotFound.InsertEnd(textureName);

							//cmd << "NoTexture: " << textureName << endl;
						}
					}
					

					int curLineSize = pViewVobInfo->FontSize(text);

					if (curLineSize > longestLine)
					{
						longestLine = curLineSize;
					}

					pViewVobInfo->Print(startX, start, text);

					textToCopy += "\n" + text;

					start += 220;
				}
			}

			//cmd << "===========" << endl;
		}

		// MMS
		if (auto pMorph = visual->CastTo<zCMorphMesh>())
		{




			if (pMorph->morphMesh)
			{
				for (int i = 0; i < pMorph->morphMesh->numSubMeshes; i++)
				{


					auto mat = pMorph->morphMesh->subMeshList[i].material;

					if (mat && mat->texture)
					{
						zSTRING text = GetMaterialInfoAsString(mat);

						int curLineSize = pViewVobInfo->FontSize(text);

						if (curLineSize > longestLine)
						{
							longestLine = curLineSize;
						}

						pViewVobInfo->Print(startX, start, text);

						textToCopy += "\n" + text;

						start += 220;
					}
				}
			}

		}

		// ASC/MDS
		if (auto pModel = visual->CastTo<zCModel>())
		{
			for (int i = 0; i < pModel->meshSoftSkinList.GetNum(); i++)
			{
				for (int n = 0; n < pModel->meshSoftSkinList[i]->numSubMeshes; n++)
				{
					if (!pModel->meshSoftSkinList[i])
					{
						continue;
					}

					auto mat = pModel->meshSoftSkinList[i]->subMeshList[n].material;

					if (mat && mat->texture)
					{
						zSTRING text = GetMaterialInfoAsString(mat);

						int curLineSize = pViewVobInfo->FontSize(text);

						if (curLineSize > longestLine)
						{
							longestLine = curLineSize;
						}

						pViewVobInfo->Print(startX, start, text);

						textToCopy += "\n" + text;

						start += 220;
					}
					//cmd << pModel->meshSoftSkinList[i]->subMeshList[n].material->GetObjectName() << endl;
				}
			}

			// search in all the nodes
			for (int i = 0; i < pModel->nodeList.GetNum(); i++)
			{
				if (!pModel->nodeList[i])
				{
					continue;
				}

				// если нет визуала узла
				if (!pModel->nodeList[i]->nodeVisual)
					continue;

				ExtractVisualInfoShow(pModel->nodeList[i]->nodeVisual, start, startX, longestLine, textToCopy);

			}
		}
	}

	void Overlay::ShowVobInfo()
	{
		if (!pViewVobInfo)
		{
			pViewVobInfo = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
			pViewVobInfo->SetFont("FONT_OLD_10_WHITE.TGA");
			pViewVobInfo->SetFontColor(zCOLOR(255, 255, 255, 255));
			pViewVobInfoBack = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
			pViewVobInfoBack->SetAlphaBlendFunc(zTRnd_AlphaBlendFunc::zRND_ALPHA_FUNC_BLEND);
			screen->InsertItem(pViewVobInfoBack);
			screen->InsertItem(pViewVobInfo);
		}

		pViewVobInfo->ClrPrintwin();


		if (!showVobVisualInfo)
		{
			pViewVobInfoBack->InsertBack("");
			return;
		}

		auto pVob = theApp.GetSelectedVob();

		if (!pVob)
		{
			pVob = helperVobs.currentVobRender;
		}

		if (!pVob)
		{
			pVob = helperVobs.currenItemRender;
		}

		if (pVob)
		{
			

			pViewVobInfo->SetFontColor(zCOLOR(255, 255, 255, 255));

			zSTRING textToCopy;

			
			int startX = theApp.options.GetIntVal("showVisualInfoX");
			int startY = theApp.options.GetIntVal("showVisualInfoY");
			int saveStartY = startY;
			int longestLine = 0;

			if (auto visual = pVob->visual)
			{

				pViewVobInfo->SetFontColor(zCOLOR(209, 162, 32));
				zSTRING copyInfo = "(" + Z GetLang("VISUALINFO_COPY") + ")";
				pViewVobInfo->Print(startX, startY, copyInfo);
				startY += 220;

				textToCopy = "VisualName: ";

				longestLine = pViewVobInfo->FontSize(textToCopy);

				// output VisualName as diff color
				pViewVobInfo->SetFontColor(zCOLOR(0, 255, 0));
				pViewVobInfo->Print(startX, startY, textToCopy);

				// output Visual info with usual color
				pViewVobInfo->SetFontColor(zCOLOR(255, 255, 255, 255));
				pViewVobInfo->Print(startX + longestLine, startY, visual->GetVisualName());

				textToCopy += visual->GetVisualName();

				
				startY += 220;

				pViewVobInfo->SetFontColor(zCOLOR(255, 255, 255, 255));

				ExtractVisualInfoShow(visual, startY, startX, longestLine, textToCopy);

				if (auto pMob = pVob->CastTo<oCMOB>())
				{
					textToCopy += " | Scheme: " + pMob->GetScemeName();
				}
			}
			else
			{
				pViewVobInfoBack->InsertBack("");
				return;
			}

			


			int padding = 50;
			
			int posY = saveStartY - padding;
			int linesCount = textToCopy.Search('\n', 0);

			pViewVobInfoBack->InsertBack("BLACK.TGA");
			pViewVobInfoBack->SetPos(startX - padding, posY);
			pViewVobInfoBack->SetSize(longestLine + padding * 2, startY - saveStartY + padding * 3);
			pViewVobInfoBack->alpha = 165;

			if (wasCopiedPressed)
			{
				textToCopy.TrimLeft(' ');

				print.PrintRed(GetLang("VOB_INFO_VISUAL_COPIED"));

				cmd << textToCopy << endl << endl;

				const char* output = textToCopy.ToChar();

				CopyToClipboard(output);

				wasCopiedPressed = false;
			}

			if (auto pItem = pVob->CastTo <oCItem>())
			{
				PrintItemName(pItem);
			}
		}
		else
		{
			pViewVobInfoBack->InsertBack("");
		}
	}

	void Overlay::RenderStartScreen()
	{
		static zCView* view;

		if (!view)
		{
			view = new zCView(0, 0, 8192, 8192);
			view->InsertBack("BLACK.TGA");
		}

		theApp.CheckForBadPlugins();

		screen->InsertItem(view);

		view->ClrPrintwin();

		static int xRes = zoptions->ReadInt("VIDEO", "zVidResFullscreenX", 800);
		static int yRes = zoptions->ReadInt("VIDEO", "zVidResFullscreenY", 800);

		if (worldFiles.isMesh)
		{
			view->SetFontColor(GFX_RED);
			view->Print(40, 1500, GetLang("UNION_MESH_LOADED"));
		}
		else if (worldFiles.isMerged)
		{
			view->SetFontColor(GFX_RED);
			view->Print(40, 1500, GetLang("UNION_MESH_READY"));
		}
		else
		{
			auto getVersion = (callVoidFunc)GetProcAddress(theApp.module, "GetSpacerVersion");
			getVersion();

			CString version = Stack_PeekString();

			view->SetFontColor(zCOLOR(255, 255, 255, 255));
			view->Print(40, 250, "OrbisNeu " + version);
			view->Print(40, 500, GetLang("UNION_EDITOR"));
			view->SetFontColor(GFX_GREEN);
			view->Print(40, 750, GetLang("UNION_TEAM"));
			view->Print(40, 1000, ToStr GetLang("UNION_DATE_COMPILE") + ToStr __DATE__ + " " + ToStr __TIME__);
			
			CString renderStr = ToStr GetLang("UNION_RESOLUTION") + ToStr xRes + "x" + ToStr yRes;

			if (dx11View.IsActive())
			{
				renderStr += " (DX 11)";
			}
			else
			{
				renderStr += " (DX 7)";
			}

			view->Print(40, 1250, renderStr);

			view->SetFontColor(GFX_RED);
			view->Print(40, 1750, GetLang("UNION_NOWORLD"));

		}


		gameMan->gameSession->Render();
		gameMan->gameSession->RenderBlit();
		screen->RemoveItem(view);

		if (!worldFiles.firstZenLoad)
		{
			worldFiles.firstZenLoad = true;

			/*
			if (options.GetIntVal("openLastZen"))
			{
				zSTRING path = options.GetVal("openLastZenPath");

				if (path.Length() > 0)
				{
					auto loadZen = (loadZenAuto)GetProcAddress(theApp.module, "LoadZenAuto");
					Stack_PushString(path.Upper());
					loadZen();
				}
			}
			*/
		}
	}
}
