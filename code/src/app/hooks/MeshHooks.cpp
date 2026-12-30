// Engine hooks: meshes and their polygons

namespace GOTHIC_ENGINE {

	HOOK Invk_SortPolysByList   AS(&zCMesh::SortPolysByList, &zCMesh::SortPolysByList_Hook);
	void zCMesh::SortPolysByList_Hook(zCPolygon** list, int listLength)
	{
		// no sorting polys for saving ZEN, much less time
		if (!worldFiles.useSortPolys)
		{
			cmd << "Saving no sort polys" << endl;
			return;
		}
		else
		{
			THISCALL(Invk_SortPolysByList)(list, listLength);
		}
	}

	HOOK Ivk_zCMesh_Render AS(&zCMesh::Render, &zCMesh::Render_Patch);
	zBOOL zCMesh::Render_Patch(zTRenderContext& renderContext, zCOLOR* vertexColor)
	{
		const zPOINT3& camPos = zCCamera::activeCamPos;
		zREAL texCacheInPrio = (renderContext.distVobToCam / renderContext.cam->farClipZ) * 0.5F + 0.25F;

		if (renderContext.clipFlags == -1)
		{
			renderContext.clipFlags = zCCamera::CLIP_FLAGS_FULL;
			zTCam_ClipType meshClip = zCCamera::activeCam->BBox3DInFrustum(bbox3D, renderContext.clipFlags);

			if (meshClip == zCAM_CLIP_TRIV_OUT)
				return FALSE;
		};

		size_t markedPos = zCVertexTransform::s_MemMan.Mark();

		for (int polyCtr = 0; polyCtr < numPoly; ++polyCtr)
		{
			zCPolygon* actPoly = Poly(polyCtr);

			// backface culling
			if (zrenderer->GetPolyDrawMode() != zRND_DRAW_WIRE
				&& zrenderer->GetPolyDrawMode() != zRND_DRAW_FLAT
				&& camPos.Dot(actPoly->polyPlane.normal) <= actPoly->polyPlane.distance)
				continue;


			// 3D-Clipping im Frustum, in World Coordinates
			if (renderContext.clipFlags > 0)
			{
				if (!actPoly->ClipToFrustum(renderContext.clipFlags))
					continue;
			}
			else
				actPoly->Unclip();

			if (actPoly->GetMaterial())
			{
				actPoly->GetMaterial()->ApplyTexAniMapping(actPoly);
				if (actPoly->GetMaterial()->texture)
					actPoly->GetMaterial()->texture->CacheIn(texCacheInPrio);
			}


			int	vertCtr = actPoly->numClipVert - 1;
			do
			{
				zCVertex* actVert = (actPoly->clipVert[vertCtr]);
				if (!actVert->transformedIndex)
				{
					zCVertexTransform* trans = actVert->CreateVertexTransform();

					trans->vertCamSpace = (zCCamera::activeCam->camMatrix) * (actVert->position);
					trans->vertCamSpaceZInv = (zVALUE(1)) / trans->vertCamSpace.n[VZ];

					zCCamera::activeCam->ProjectClamp(trans, trans->vertCamSpaceZInv);
				}

				if (vertexColor)
					actPoly->clipFeat[vertCtr]->lightDyn = *vertexColor;
			} while (vertCtr--);

			actPoly->LightDynCamSpace(camPos, playerLightInt);
			zrenderer->DrawPoly(actPoly);
		}

		zCVertexTransform::s_MemMan.Restore(markedPos);
		return TRUE;
	}

	void __cdecl insertionsort_Hook(void*, unsigned int, unsigned int, int(__cdecl*)(void const*, void const*), bool);
#if ENGINE == Engine_G1
	CInvoke <void(__cdecl*) (void*, unsigned int, unsigned int, int(__cdecl*)(void const*, void const*), bool)> insertionsort_Hooked(0x0053F570, insertionsort_Hook, IVK_AUTO);
#elif ENGINE == Engine_G1A
	CInvoke <void(__cdecl*) (void*, unsigned int, unsigned int, int(__cdecl*)(void const*, void const*), bool)> insertionsort_Hooked(0x00556F40, insertionsort_Hook, IVK_AUTO);
#elif ENGINE == Engine_G2
	CInvoke <void(__cdecl*) (void*, unsigned int, unsigned int, int(__cdecl*)(void const*, void const*), bool)> insertionsort_Hooked(0x0054EAA0, insertionsort_Hook, IVK_AUTO);
#elif ENGINE == Engine_G2A
	CInvoke <void(__cdecl*) (void*, unsigned int, unsigned int, int(__cdecl*)(void const*, void const*), bool)> insertionsort_Hooked(0x00553CC0, insertionsort_Hook, IVK_AUTO);
#endif
	void __cdecl insertionsort_Hook(void* data, size_t num, size_t size, int(__cdecl* compare)(const void*, const void*), bool falltoqs)
	{
		if (num >= 200000 && theApp.options.GetVal("bSortMerge"))
		{
			cmd << "Sort merging... Elements: " << num << endl;

			sortData(data, num, size, compare);
		}
		else
		{
			constexpr int MAXSIZE = 24;

			char swapplace[MAXSIZE];

			if (size > MAXSIZE) {
				qsort(data, num, size, compare);
				return;
			}

			int swaps = 0;
			for (int i = 1; i < (int)num; i++) {
				void* lower = d(i);
				for (int j = i - 1; j >= 0; j--) {
					void* upper = lower;
					lower = d(j);
					if ((*compare)(upper, lower) < 0) { 
						swaps++;
						memcpy(&swapplace, upper, size);
						memcpy(upper, lower, size);
						memcpy(lower, &swapplace, size);
					}
					else
						j = 0;
				}
				if (falltoqs && swaps > 5 * i + 5) {
					qsort(data, num, size, compare);
					return;
				}
			}
		}
	}

#if ENGINE <= Engine_G1A
	HOOK ivk_zCCBspNode_LODGenerate PATCH(&zCCBspNode::LODGenerate, &zCCBspNode::LODGenerate_Union);
	void zCCBspNode::LODGenerate_Union(zCMesh* pMesh)
	{
		if (theApp.options.GetIntVal("g1SkipLod"))
		{
			cmd << "-----> SKIPPPPPPP CREATING LOD" << endl;
			return;
		}

		// The engine goes through the whole tree. For the bar this is the second half of the compiling of the world
		static int nodes = 0;
		static int nodesDone = 0;

		if (!parent)
		{
			nodes = CountNodes();
			nodesDone = 0;
		}

		THISCALL(ivk_zCCBspNode_LODGenerate)(pMesh);

		nodesDone++;
		if (nodes > 0) Progress::Percent(50 + 40 * min(nodesDone, nodes) / nodes);
	}
#endif
}
