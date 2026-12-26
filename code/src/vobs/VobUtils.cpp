// Helpers for vobs: children, bounding boxes

namespace GOTHIC_ENGINE {

	void GetChildrenCount(zCTree<zCVob>* node)
	{
		zCVob* vob = node->GetData();

		childrenCountVob++;
		node = node->GetFirstChild();
		while (node != NULL)
		{
			GetChildrenCount(node);
			node = node->GetNextChild();

		}
	}

	void SetBBoxValue(int x, int y, int z)
	{
		zCVob* vob = theApp.GetSelectedVob();

		if (vob)
		{
			vob->AddRef();

			zTBBox3D box;
			box = vob->GetBBox3DWorld();

			zVEC3 centerPt = vob->GetPositionWorld();

			box.maxs.n[VX] = centerPt.n[VX] + int(x / 2);
			box.mins.n[VX] = centerPt.n[VX] - int(x / 2);

			box.maxs.n[VY] = centerPt.n[VY] + int(y / 2);
			box.mins.n[VY] = centerPt.n[VY] - int(y / 2);

			box.maxs.n[VZ] = centerPt.n[VZ] + int(z / 2);
			box.mins.n[VZ] = centerPt.n[VZ] - int(z / 2);

			vob->SetBBox3DWorld(box);


			zRELEASE(vob);
		}
		theApp.SelectObject(theApp.pickedVob);
		//theApp.SetSelectedVob(NULL, "SetBBoxValue");
	}

	bool IsSpacerVob(zCVob* pVob)
	{
		if (theApp.bboxMaxsVob == pVob
			|| theApp.bboxMinsVob == pVob
			|| ogame->GetCameraVob() == pVob
			|| theApp.currenItemRender == pVob
			|| theApp.currentVobRender == pVob

			|| pfxManager.testVob == pVob
			|| pfxEditorVob == pVob
			|| theApp.floorVob == pVob
			|| theApp.mobInterSlotsVobs.IsInList(pVob)
			|| theApp.pLightDx11 == pVob
			//|| pVob->GetVobName() == "VOB_SPACER_CAMERA_START" // this vob can be selected, so remove it from here
			)
		{
			return true;
		}

		if (theApp.sidesInit)
		{
			for (int i = 0; i < 6; i++)
			{
				if (theApp.sides[i] == pVob)
				{
					return true;
				}
			}
		}

		return false;
	}

	float GetBboxValue(int coord)
	{
		zCVob* vob = theApp.GetSelectedVob();

		float result = 0;

		if (vob)
		{
			vob->AddRef();

			zVEC3 centerPt = vob->GetPositionWorld();
			zTBBox3D box;
			box = vob->GetBBox3DWorld();

			switch (coord)
			{
			case 0: result = (float)((int)(box.maxs.n[VX] - box.mins.n[VX])); break;
			case 1: result = (float)((int)(box.maxs.n[VY] - box.mins.n[VY])); break;
			case 2: result = (float)((int)(box.maxs.n[VZ] - box.mins.n[VZ])); break;
			}

			zRELEASE(vob);
		}

		return result;
	}

	extern void DrawLightSphere_Loop();


	void UpdatePfxBbox(zCVob* pickedVob)
	{
#if ENGINE >= Engine_G2
		if (auto pVisual = pickedVob->GetVisual())
		{
			if (zCParticleFX* pfx = dynamic_cast<zCParticleFX*>(pVisual))
			{
				zTParticle* p = pfx->firstPart;

				zTBBox3D& bb = pfx->bbox3DWorld;

				bb.Init();

				if (p)
				{
					while (p)
					{
						bb.AddPoint(p->positionWS);
						p = p->next;
					}

				}
				else
				{
					pfx->bbox3DWorld.Init();

					zVEC3 vobPos = pickedVob->GetPositionWorld();

					const zVEC3 vMax(50, 50, 50);

					pfx->bbox3DWorld.AddPoint(vobPos + vMax);
					pfx->bbox3DWorld.AddPoint(vobPos - vMax);

					pickedVob->bbox3D = pfx->bbox3DWorld;

				}
			}
		}
#endif

	}
}
