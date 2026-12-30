// Selection with the mouse: vobs without a visible model

namespace GOTHIC_ENGINE {

	void Picking::PickVobInvisible(zVEC3 start, zVEC3 ray)
	{
		//cmd << start.ToString() << " ; " << ray.ToString() << endl;

		zCVob* pFoundVob = NULL;

		zTBBox3D box;

		zCVob* camVob = ogame->GetCamera()->connectedVob;
		zCCamera* cam = ogame->GetCamera();
		zVEC3 currentPos = camVob->GetPositionWorld();
		zCArray<zCVob*> baseVobList;
		zCArray<zCVob*> resVobList;
		zCArray<zCVob*> resultVobList;
		int bBoxSize = 1000;
		int radius_sp = 220;
		zCVob* tryVob = NULL;
		int dist = 10e9;
		int stepDist = 25;
		bool flagExit = false;

		ogame->GetWorld()->traceRayReport.Clear();


		box.maxs = camVob->GetPositionWorld() + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = camVob->GetPositionWorld() - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);

		for (int i = 0; i < baseVobList.GetNumInList(); i++) {


			zCVob* vob = baseVobList[i];

			if (vob
				&& vob != camVob
				&& vob->GetVisual()
				&& !vob->GetShowVisual()
				&& vob != helperVobs.currentVobRender
				&& vob != pfxManager.testVob
				&& vob != helperVobs.currenItemRender
				&& vob != bboxEditor.bboxMaxsVob
				&& vob != bboxEditor.bboxMinsVob
				&& vob != helperVobs.floorVob
				&& !dynamic_cast<zCVobLight*>(vob)
				&& !dynamic_cast<zCVobLevelCompo*>(vob)
				&& !dynamic_cast<zCZone*>(vob)
				&& !IsSpacerVob(vob)
				)
			{
				float m1, m2;

				if (vob->bbox3D.IsIntersecting(camVob->GetPositionWorld(), ray, m1, m2))
				{
					resVobList.Insert(vob);
				}

			}
		}

		//cmd << "Intersect count: " << resVobList.GetNumInList() << endl;

		int i_num = 0;

		for (int i = 0; i < resVobList.GetNumInList(); i++)
		{
			int cur_dist = Dist(camVob, resVobList[i]);

			if (cur_dist < dist)
			{
				dist = cur_dist;
				i_num = i;
			}


		}

		if (resVobList.GetNumInList() > 0)
		{
			pFoundVob = resVobList[i_num];
		}

		ogame->GetWorld()->traceRayReport.foundVob = pFoundVob;
		ogame->GetWorld()->traceRayReport.foundHit = TRUE;
	}

	zCVob* Picking::TrySpherePick()
	{
		zCVob* pFoundVob = NULL;

		zTBBox3D box;

		zCVob* camVob = ogame->GetCamera()->connectedVob;
		zCCamera* cam = ogame->GetCamera();
		zVEC3 currentPos = camVob->GetPositionWorld();
		zCArray<zCVob*> baseVobList;
		zCArray<zCVob*> resVobList;
		zCArray<zCVob*> resultVobList;
		int bBoxSize = 2000;
		int radius_sp = 220;
		zCVob* tryVob = NULL;
		int dist = 10e9;
		int stepDist = 25;
		bool flagExit = false;
		

		box.maxs = camVob->GetPositionWorld() + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = camVob->GetPositionWorld() - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);



		zVEC3 ray00, ray, p;
		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = 1;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		ray = ray.Normalize();
		
		for (int i = 0; i < baseVobList.GetNumInList(); i++) {


			zCVob* vob = baseVobList[i];

			if (vob
				&& vob != camVob
				&& !dynamic_cast<zCVobWaypoint*>(vob)
				&& !dynamic_cast<zCVobSpot*>(vob)
				&& !dynamic_cast<zCVobLight*>(vob)
				&& !dynamic_cast<zCVobLevelCompo*>(vob)
				&& !dynamic_cast<zCZone*>(vob)
				&& vob->GetVisual()
				&& vob->GetVisual()->GetVisualName().Search(".PFX", 1) == -1
				&& vob->GetVisual()->GetVisualName().Search(".pfx", 1) == -1
				&& vob != helperVobs.currentVobRender
				&& vob != pfxManager.testVob
				&& vob != helperVobs.currenItemRender	
				&& vob != bboxEditor.bboxMaxsVob
				&& vob != bboxEditor.bboxMinsVob
				&& vob != helperVobs.floorVob
				&& !IsSpacerVob(vob)
				)
			{
				zVEC3 sphInt = IsSphIntersect(camVob->GetPositionWorld(), vob->GetPositionWorld(), ray, radius_sp);

				if (sphInt != NULL)
				{
					resVobList.Insert(vob);
				}

			}
		}

		//cmd << "Intersect count: " << resVobList.GetNumInList() << endl;

		int i_num = 0;

		for (int i = 0; i < resVobList.GetNumInList(); i++)
		{
			int cur_dist = Dist(camVob, resVobList[i]);

			if (cur_dist < dist)
			{
				dist = cur_dist;
				i_num = i;
			}


		}

		if (resVobList.GetNumInList() > 0)
		{
			pFoundVob = resVobList[i_num];
		}

		return pFoundVob;
	}
}
