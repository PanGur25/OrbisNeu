// Selection with the mouse: filter by the kind of the vob

namespace GOTHIC_ENGINE {

	void SpacerApp::PickVobFilter()
	{
		auto cam = ogame->GetCamera();
		float rayLength = -1;
		auto world = ogame->GetWorld();

		const zVALUE RAY_DIST = 60000.0f;

		cam->Activate();						

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		world->traceRayReport.Clear();
		world->traceRayIgnoreVobFlag = TRUE;
		int	traceFlags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		//const 
		//world->traceRayIgnoreVobFlag = FALSE;

		zCArray<zCVob*> ignoreList;

		while (true)
		{
			zBOOL hit = world->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);


			auto pFoundVob = world->traceRayReport.foundVob;

			//only invisible vobs
			if (filterPickVobIndex == 11)
			{
				PickVobInvisible(ray00, ray);
				break;
			}

			if (!pFoundVob)
			{
				break;
			}

		
			if (pFoundVob)
			{
				if (IsSpacerVob(pFoundVob))
				{
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				//oCItem
				if (filterPickVobIndex == 1)
				{
					if (auto pItem = pFoundVob->CastTo<oCItem>())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp & fp
				else if (filterPickVobIndex == 2)
				{
					auto pTryVob = pFoundVob->CastTo<zCVobSpot>();
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob || pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp
				else if (filterPickVobIndex == 3)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//fp
				else if (filterPickVobIndex == 4)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSpot>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//oCMob
				else if (filterPickVobIndex == 5)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMOB>();

					if (pTryVob2)
					{
						//print.PrintRed("oCMOb found");
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//ignore no coll
				else if (filterPickVobIndex == 6)
				{

					if (pFoundVob->GetCollDetDyn())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//trigger
				else if (filterPickVobIndex == 7)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMobInter>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//light
				else if (filterPickVobIndex == 8)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobLight>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// zCVobSound
				else if (filterPickVobIndex == 9)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSound>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				else if (filterPickVobIndex == 10)
				{
					zCVisual* visual = pFoundVob->GetVisual();

					if (visual && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1))
					{
						ignoreList.InsertEnd(pFoundVob);
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 12)
				{
					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>())
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 13)
				{

					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>() || visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1)
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
			}

		}


		//return hit;
	}
}
