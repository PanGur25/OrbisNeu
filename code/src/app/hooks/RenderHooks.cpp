// Engine hooks: renderer, video mode, helper models

namespace GOTHIC_ENGINE {

	HOOK ivk_zCRnd_D3D_XD3D_InitPerDX AS(&zCRnd_D3D::XD3D_InitPerDX, &zCRnd_D3D::XD3D_InitPerDX_Hook);
	int zCRnd_D3D::XD3D_InitPerDX_Hook(long flags, int x, int y, int bpp, int id) {
		int result = THISCALL(ivk_zCRnd_D3D_XD3D_InitPerDX)(0, x, y, bpp, id);
		return result;
	}

	// This hook prevents the game from modifying the window style on lower resolutions.
	// Without this, the main window in C# will have additional border that will prevent
	// from interacting with C# UI while using mouse.
	// NOTE! this fix works only during game startup, changing the game resolution
	// while OrbisNeu is running might still not work properly.
	int vidSetMode_Union(VIDMODE*);
	HOOK ivk_vidSetMode AS(&vidSetMode, &vidSetMode_Union);
	int vidSetMode_Union(VIDMODE*)
	{
		ivk_vidSetMode.Detach();
		return false;
	}

	HOOK ivk_zCVob_Render AS(&zCVob::Render, &zCVob::Render_Union);
	BOOL  __fastcall zCVob::Render_Union(zTRenderContext& renderContext)
	{
		//turn off standart sphere
		if (false && lightEditor.s_pLightSphereMesh != NULL && lightEditor.vobLightSelected == this && theApp.options.GetIntVal("showLightRadiusVob"))
		{
			if (lightEditor.vobLightSelected->lightData.range != 0.0f)
			{
				zREAL scaler = lightEditor.vobLightSelected->lightData.range / lightEditor.s_pLightSphereMesh->GetBBox3D().GetSphere3D().radius;
				lightEditor.s_pLightSphereMesh->Scale(scaler, scaler, scaler);
			}

			zCCamera::activeCam->SetTransform(zCAM_TRAFO_WORLD, this->trafoObjToWorld);
			zTCam_ClipType	meshClip = zCCamera::activeCam->BBox3DInFrustum(lightEditor.s_pLightSphereMesh->GetBBox3D(), renderContext.clipFlags);
			renderContext.distVobToCam = zCCamera::activeCam->camMatrix.GetTranslation().LengthApprox();
			renderContext.hintLightingFullbright = TRUE;

			if ((meshClip != zCAM_CLIP_TRIV_OUT) && (renderContext.distVobToCam < 5000.0F))		// 50m
			{
				//zTRnd_AlphaBlendSource oldBlendSrc = zrenderer->GetAlphaBlendSource();
				//zTRnd_AlphaBlendFunc   oldBlendFunc= zrenderer->GetAlphaBlendFunc  ();
				zTRnd_PolyDrawMode	   oldDrawMode = zrenderer->GetPolyDrawMode();
				//zREAL				   oldBlendFac = zrenderer->GetAlphaBlendFactor();

				zrenderer->SetPolyDrawMode(zRND_DRAW_WIRE);
				//zrenderer->SetAlphaBlendSource(zRND_ALPHA_SOURCE_CONSTANT);
				//zrenderer->SetAlphaBlendFunc  (zRND_ALPHA_FUNC_BLEND	 );
				//zrenderer->SetAlphaBlendFactor(0.5F						 );

				if (lightEditor.vobLightSelected->lightData.range != 0.0f)
					lightEditor.s_pLightSphereMesh->Render(renderContext);

				//zrenderer->SetAlphaBlendSource(oldBlendSrc);
				//zrenderer->SetAlphaBlendFunc  (oldBlendFunc);
				//zrenderer->SetAlphaBlendFactor(oldBlendFac);
				zrenderer->SetPolyDrawMode(oldDrawMode);

			};
		}

#if ENGINE >= Engine_G2
		auto saveOption = zCVob::GetAnimationsEnabled();

		//cmd << saveOption << endl;

		if (!this->visual || this->CastTo<zCVobSpot>() || this->CastTo<zCVobStartpoint>() || this->CastTo<zCVobWaypoint>())
		{
			//if (!_this->visual)
			{
				zCVob::SetAnimationsEnabled(FALSE);

				renderContext.m_AniMode = zVISUAL_ANIMODE_NONE;

				/*cmd << _this->GetObjectName()
					<< " " << zCVob::GetAnimationsEnabled()
					<< " " << (int)_this->visual
					<< endl;*/

			}
		}
#endif

		BOOL result = THISCALL(ivk_zCVob_Render)(renderContext);

#if ENGINE >= Engine_G2
		zCVob::SetAnimationsEnabled(saveOption);
#endif
		return result;
	}

	HOOK ivk_zCBspTree_RenderVobList AS(&zCBspTree::RenderVobList, &zCBspTree::RenderVobList_Hook);
	void zCBspTree::RenderVobList_Hook()
	{

		if (theApp.g_bIsPlayingGame)
		{
			THISCALL(ivk_zCBspTree_RenderVobList)();
			return;
		}

		if (theApp.options.GetIntVal("showInvisibleVobs"))
		{
			for (int i = 0; i < this->renderVobList.GetNum(); i++)
			{
				zCVob* vob = this->renderVobList[i];

				if (vob && !vobHiding.IsHidden(vob) && !vob->GetShowVisual() && vob->GetVisual() && ogame->GetCamera())
				{
					int dist = ogame->GetCamera()->GetVob()->GetPositionWorld().Distance(vob->GetPositionWorld());

					if (dist <= theApp.options.GetIntVal("rangeVobs") * 3)
					{
						vob->bbox3D.Draw(GFX_GREEN);
					}
				}
			}
		}

		vobTypeHighlight.Loop();

		THISCALL(ivk_zCBspTree_RenderVobList)();
	}

	/*****************************************************/
	//  Forbit to draw regular Bbbox with new spheres
	/*****************************************************/
	void __fastcall Ivk_BBox3D_Draw(zTBBox3D*, void*, const zCOLOR&);
	CInvoke <void(__thiscall*) (zTBBox3D*, const zCOLOR&)> pIvk_BBox3D_Draw(MultiZenDef(0x00531E90, 0x005488F0, 0, 0x00545EE0), Ivk_BBox3D_Draw, IVK_AUTO);
	void __fastcall Ivk_BBox3D_Draw(zTBBox3D* _this, void* vt, const zCOLOR& col)
	{
		// if we need to hide usual bbox in sphere draw mod
		if (lightEditor.lightSphereSettings.sphereDrawMode != DRAW_NONE)
		{
			// Get selected object
			if (zCVob* selVob = theApp.GetSelectedVob())
			{
				// if selected object is zCVobLight
				zCVobLight* pLight = dynamic_cast<zCVobLight*>(selVob);

				if (pLight && _this == &selVob->bbox3D)
					return;
			}
		}

		zTBBox3D smooth;

		pIvk_BBox3D_Draw(effectBoxes.Get(_this, smooth) ? &smooth : _this, col);
	}


	// =============================================== TEST HOOKS ===============================================
	/*

	void __cdecl SaveMSH(zCFileBIN & file, zCPolygon * *polyList, int numPoly, zCMesh * mesh);
	CInvoke <void(__cdecl*) (zCFileBIN& file, zCPolygon** polyList, int numPoly, zCMesh* mesh)> pSaveMSH(0x0056D940, SaveMSH, IVK_AUTO);
	void __cdecl SaveMSH(zCFileBIN & file, zCPolygon * *polyList, int numPoly, zCMesh * mesh)
	{
		
	}
	*/

	zCArray<zCVisual*> arr_CompletedHelperVisuals;

	// Render help vobs visuals for DX11
	zCVisual* __fastcall Ivk_Vob_GetClassHelperVisual(zCVob*);
	CInvoke <zCVisual* (__thiscall*) (zCVob*)> pIvk_Vob_GetClassHelperVisual(MultiZenDef(0x005D5D60, 0x005F51D0, 0x00000000, 0x006011E0), Ivk_Vob_GetClassHelperVisual, dx11View.IsActive() ? IVK_AUTO : IVK_DISABLED);
	zCVisual* __fastcall Ivk_Vob_GetClassHelperVisual(zCVob* _this)
	{
		// An item of the bag is drawn in a small world of its own, where the engine puts a camera after the item. The renderer
		// draws only the last vob with a mesh there, so the camera must not have one
		if (ogame && ogame->GetWorld() && _this->homeWorld && _this->homeWorld != ogame->GetWorld()) return NULL;
		if (vobHiding.IsHidden(_this)) return NULL;

		zCVisual* vis = pIvk_Vob_GetClassHelperVisual(_this);

		if (!vis)
			return vis;

		// check if it is 3DS
		zCProgMeshProto* progMesh = dynamic_cast<zCProgMeshProto*>(vis);

		if (!progMesh || progMesh->numSubMeshes <= 0 || arr_CompletedHelperVisuals.IsInList(vis))
			return vis;


		for (int i = 0; i < progMesh->numSubMeshes; i++)
		{
			zCMaterial* mat = progMesh->subMeshList[i].material;

			if (!mat || mat->texture)
				continue;

			zSTRING texName = "COLOR_" + mat->GetName();

			mat->SetTexture(texName);
		}

		if (!arr_CompletedHelperVisuals.IsInList(vis))
			arr_CompletedHelperVisuals.Insert(vis);

		return vis;
	}

#if ENGINE <= Engine_G1A
#endif
}
