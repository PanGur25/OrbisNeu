// What the DirectX 11 renderer draws in another way: the pivot, the box of a vob, the ambient light

namespace GOTHIC_ENGINE {

	Dx11View dx11View;

	inline bool CheckDx11() {

		HMODULE ddraw = GetModuleHandle("ddraw.dll");
		HMODULE g2a = GetModuleHandle("g2a.dll");
		HMODULE g2a_avx2 = GetModuleHandle("g2a_avx2.dll");


		bool result =

			(ddraw != Null && GetProcAddress(ddraw, "GDX_AddPointLocator"))
			|| (g2a != Null && GetProcAddress(g2a, "GDX_AddPointLocator"))
			|| (g2a_avx2 != Null && GetProcAddress(g2a_avx2, "GDX_AddPointLocator"))

			;

		return result;

	}

	bool Dx11View::IsActive()
	{
		static bool initCheck = false;
		static bool isEnabled = false;

		if (!initCheck)
		{
			initCheck = true;
			isEnabled = CheckDx11();
		}
			
		return isEnabled;
	}

	void Dx11View::RenderPivot(zCVob* vob)
	{
		if (!vob || vob->CastTo<zCVobSpot>())
		{
			return;
		}

		zVEC3 pos = vob->GetPositionWorld() + zVEC3(0, 0, 0);
		int 	size = 50;
		const zCOLOR colUp = HumanAxes::LineColor(VY);
		const zCOLOR colAt = HumanAxes::LineColor(VZ);
		const zCOLOR colRight = HumanAxes::LineColor(VX);


		zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, FALSE);
		zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, FALSE);
		zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, FALSE);
	}

	void Dx11View::RenderBbox(zCVob* vob)
	{
		const zCOLOR colUp = HumanAxes::LineColor(VY);
		const zCOLOR colAt = HumanAxes::LineColor(VZ);
		const zCOLOR colRight = HumanAxes::LineColor(VX);
		zREAL size = 0.0f;

		if (!vob) return;

		zCOLOR color = GFX_RED;

		zPOINT3 wsPoint1, csPoint1;
		zPOINT2 ssPoint1;

		overlay.viewInfo->ClrPrintwin();

		screen->RemoveItem(overlay.viewInfo);

		if (dynamic_cast<zCVobWaypoint*>(vob) || dynamic_cast<zCWaypoint*>(vob))
		{
			/*

			zTBBox3D BBox;
			BBox.mins = zVEC3(-100, -100, -100);
			BBox.maxs = zVEC3(+100, +100, +100);
			BBox.Translate(vob->GetPositionWorld());
			vob->SetBBox3DWorld(BBox);
			*/
			size = 50;
			zVEC3 pos = vob->GetPositionWorld() + zVEC3(0, 0, 0);

			zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, 1);
			zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, 1);

			zVEC3 textPos = vob->GetPositionWorld() + vob->GetAtVectorWorld() * size + zVEC3(0, 10, 0);
			zCCamera* cam = ogame->GetCamera();
			zVEC3 viewPos = cam->GetTransform(zTCamTrafoType::zCAM_TRAFO_VIEW) * textPos;
			int x, y;
			cam->Project(&viewPos, x, y);

			if (viewPos[2] > cam->nearClipZ) {
				int px = overlay.viewInfo->anx(x);
				int py = overlay.viewInfo->any(y);

				overlay.viewInfo->SetFontColor(zCOLOR(229, 135, 27));
				overlay.viewInfo->Print(px, py, vob->GetVobName());
				overlay.viewInfo->Blit();
				screen->InsertItem(overlay.viewInfo);
			}
		}
		else if (auto spot = dynamic_cast<zCVobSpot*>(vob))
		{
			/*
			const zREAL FPBOX_DIMENSION = 50;
			zTBBox3D fpBox;

			fpBox.maxs = fpBox.mins = spot->GetPositionWorld();
			fpBox.maxs[0] += FPBOX_DIMENSION; fpBox.maxs[1] += FPBOX_DIMENSION * 2; fpBox.maxs[2] += FPBOX_DIMENSION;
			fpBox.mins[0] -= FPBOX_DIMENSION; fpBox.mins[1] -= FPBOX_DIMENSION * 2; fpBox.mins[2] -= FPBOX_DIMENSION;
			fpBox.Translate(spot->GetPositionWorld());
			spot->SetBBox3DWorld(fpBox);
			*/
			/*
			zTBBox3D BBox;
			BBox.mins = zVEC3(-100, -100, -100);
			BBox.maxs = zVEC3(+100, +100, +100);
			BBox.Translate(vob->GetPositionWorld());
			vob->SetBBox3DWorld(BBox);
			*/

			size = 70;

			zVEC3 pos = vob->GetPositionWorld() + vob->GetAtVectorWorld() * 10 + vob->GetUpVectorWorld() * 15;

			zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, 1);
			zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, 1);


			zlineCache->Line3D(pos + zVEC3(1, 0, 0), pos + vob->GetUpVectorWorld()	* size, colUp, 1);
			zlineCache->Line3D(pos + zVEC3(0, 1, 0), pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos + zVEC3(0, 1, 0), pos + vob->GetRightVectorWorld()* size, colRight, 1);



			zVEC3 textPos = spot->GetPositionWorld() + vob->GetAtVectorWorld() * size + zVEC3(0, 10, 0);
			zCCamera* cam = ogame->GetCamera();
			zVEC3 viewPos = cam->GetTransform(zTCamTrafoType::zCAM_TRAFO_VIEW) * textPos;
			int x, y;
			cam->Project(&viewPos, x, y);

			if (viewPos[2] > cam->nearClipZ) {
				int px = overlay.viewInfo->anx(x);
				int py = overlay.viewInfo->any(y);

				overlay.viewInfo->SetFontColor(zCOLOR(229, 135, 27));
				overlay.viewInfo->Print(px, py, spot->GetVobName());
				overlay.viewInfo->Blit();
				screen->InsertItem(overlay.viewInfo);
			}
		}
		
		// dx11 PFX recalc bbox
		/*static int timerVisualPfx = 0;
		timerVisualPfx += ztimer->frameTimeFloat;

		if (timerVisualPfx >= 1000)
		{
			timerVisualPfx = 0;

			if (vob->visual)
			{
				zCParticleFX* pfx = dynamic_cast<zCParticleFX*>(vob->visual);

				if (pfx)
				{
					
				}
			}
		}*/

		

		vob->bbox3D.Draw(color);
	}

	void Dx11View::AddAmbientLight()
	{
		if (theApp.g_bIsPlayingGame || !ogame || !theApp.IsAWorldLoaded() || !ogame->GetCameraVob())
		{
			return;
		}

		int range = playerLightInt;

		if ((range == 0 || !theApp.options.GetIntVal("bShowAmbientLightDx11")) && pLightDx11)
		{
			RemoveAmbientLight();
			return;
		}

		if (!pLightDx11 && range == 0)
		{
			return;
		}

		if (!theApp.options.GetIntVal("bShowAmbientLightDx11"))
		{
			return;
		}
		

		if (!pLightDx11)
		{
			pLightDx11 = new zCVobLight();
#if ENGINE >= Engine_G2
			pLightDx11->lightData.m_bCanMove = true;
#endif
			pLightDx11->SetRange(range, 1);
			pLightDx11->lightData.lightColor.SetRGB(255, 255, 255);
			pLightDx11->lightData.isStatic = FALSE;
			pLightDx11->lightData.isTurnedOn = TRUE;
			pLightDx11->dontWriteIntoArchive = TRUE;//
			pLightDx11->SetCollDet(FALSE);
			pLightDx11->ignoredByTraceRay = TRUE;
			ogame->GetWorld()->AddVob(pLightDx11);
		}



		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		auto camDir = ogame->GetCameraVob()->GetAtVectorWorld();

		if (pLightDx11->lightData.range != range)
		{
			pLightDx11->SetRange(range, 1);
			ogame->GetCameraVob()->SetPositionWorld(ogame->GetCameraVob()->GetPositionWorld());
		}
		
		pLightDx11->SetPositionWorld(camPos + ogame->GetCameraVob()->GetUpVectorWorld() * 50);

		
	}

	void Dx11View::RemoveAmbientLight()
	{
		if (pLightDx11)
		{
			pLightDx11->RemoveVobFromWorld();

			zRELEASE(pLightDx11);
		}
	}

	void Dx11View::RenderSelectedVobBbox()
	{
		if (!IsActive())
		{
			return;
		}

		
		auto vob = theApp.GetSelectedVob();

		for (zCVob* member : vobGroup.GetMembers())
		{
			if (member != vob) RenderBbox(member);
		}

		RenderBbox(vob);
		RenderPivot(vob);
		AddAmbientLight();


		if (waynetEditor.pickedWaypoint2nd)
		{
			//print.PrintRed("pickedWaypoint2nd");
			static bool		blinkDrawIt = true;
			static zDWORD	lastBlinkToggle = 0;
			zREAL	timeValue = ztimer->totalTimeFloat;
			zDWORD	now = int(timeValue / 250);
			if (now != lastBlinkToggle)
			{
				blinkDrawIt = !blinkDrawIt;
				lastBlinkToggle = now;
			}

			if (blinkDrawIt)
			{
				RenderPivot(waynetEditor.pickedWaypoint2nd);
			}
		}

		if (theApp.options.GetIntVal("showInvisibleVobs"))
		{
			int bBoxSize = 5000;
			zCArray<zCVob*> baseVobList;
			zTBBox3D box;
			zVEC3 posToPlace = ogame->GetCameraVob()->GetPositionWorld();
			auto camVob = ogame->GetCamera()->GetVob();

			box.maxs = posToPlace + zVEC3(bBoxSize, bBoxSize, bBoxSize);
			box.mins = posToPlace - zVEC3(bBoxSize, bBoxSize, bBoxSize);
			ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);


			for (int i = 0; i < baseVobList.GetNumInList(); i++) {

				zCVob* vob = baseVobList[i];

				if (vob &&
					(vob != ogame->GetCameraVob()
						&& !vobHiding.IsHidden(vob)
						&& !vob->GetShowVisual() && vob->GetVisual()
						&& !dynamic_cast<zCVobLight*>(vob)
						&& !dynamic_cast<zCVobLevelCompo*>(vob)
						&& !dynamic_cast<zCZone*>(vob)
						&& vob != helperVobs.currentVobRender
						&& vob != pfxManager.testVob

						)
					)
				{
					vob->bbox3D.Draw(GFX_GREEN);
				}
			}
		}

	}
}
