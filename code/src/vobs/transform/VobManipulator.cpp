// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {

	extern Timer mainTimer;
	extern void _GetCursorPos(POINT* cur);

	// THIS FILE CONTAINS MUCH CODE, NOT ALL OF IT IS USED 

	// update waypoint grid when moving WP
	void WayMovePoint(zCVob* wpvob)
	{
		if (!dynamic_cast<zCVobWaypoint*>(wpvob)) return;
		zCWorld* world = ogame->GetWorld(); if (!world) return;
		zCWayNet* waynet = world->GetWayNet(); if (!waynet) return;

		zCWaypoint* wp = waynet->SearchWaypoint(static_cast<zCVobWaypoint*>(wpvob));
		if (wp) wp->UpdatePositionWorld();
	}


	bool GetFloorPositionForVobHelper(zCVob* vob, zVEC3& centerPos, zCPolygon*& polyIntersect, bool& foundVob)
	{
		if (!vob->GetHomeWorld()) return FALSE;

		zCWorld* wld = vob->GetHomeWorld();

		vob->ignoredByTraceRay = true;

		struct TraceResult
		{
			zVEC3 newPos;
			zCPolygon* polyIntersect = nullptr;
			bool foundVob = false;
			bool hit = false;
		};

		auto traceHit = [&](const zVEC3& dir, int additionalFlags) {
			TraceResult result;

			if (wld->TraceRayNearestHit(centerPos, dir, vob, zTRACERAY_STAT_POLY | zTRACERAY_VOB_IGNORE_NO_CD_DYN | zTRACERAY_POLY_TEST_WATER | additionalFlags)) {
				if (wld->traceRayReport.foundPoly || wld->traceRayReport.foundVob) {
					result.hit = true;
					result.newPos = wld->traceRayReport.foundIntersection;

					if (wld->traceRayReport.foundPoly)
					{
						result.polyIntersect = wld->traceRayReport.foundPoly;
					}

					result.foundVob = wld->traceRayReport.foundVob ? foundVob = true : foundVob = false;
				}
			}

			return result;
		};

		// trace a ray upwards from the Vob to the current height of the camera

		zREAL upDistance = 0.0f;
		if (ogame->GetCamera() && ogame->GetCamera()->connectedVob)
		{
			zREAL camY = ogame->GetCamera()->connectedVob->GetPositionWorld()[VY];
			upDistance = camY - centerPos[VY];
		}

		TraceResult upTrace;
		if (upDistance > 0.0f)
		{
			upTrace = traceHit(zVEC3(0, upDistance, 0), zTRACERAY_POLY_2SIDED);
		}

		auto applyTraceResult = [&](const TraceResult& traceResult) {
			centerPos = traceResult.newPos;
			polyIntersect = traceResult.polyIntersect;
			foundVob = traceResult.foundVob;
		};

		if (upTrace.hit && upTrace.polyIntersect)
		{
			zVEC3 faceNormal = upTrace.polyIntersect->GetNormal();
			// respect only upward facing polygons
			if (faceNormal[VY] > 0.0f)
			{
				applyTraceResult(upTrace);
				vob->ignoredByTraceRay = false;
				return true;
			}
		}

		// if there was no hit (or it was a ceiling polygon) trace a ray downwards

		TraceResult downTrace = traceHit(zVEC3(0, -5000, 0), 0);

		vob->ignoredByTraceRay = false;

		if (downTrace.hit)
		{
			applyTraceResult(downTrace);
			return true;
		}

		return false;
	}

	bool GetFloorPosition(zCVob* vob, zVEC3& centerPos, bool ignoreBBox)
	{
		zCPolygon* polyIntersect;
		bool foundVob;

		
		if (vob && GetFloorPositionForVobHelper(vob, centerPos, polyIntersect, foundVob))
		{
			if (!ignoreBBox)
			{
				zREAL diff = vob->GetPositionWorld()[VY] - vob->GetBBox3DWorld().mins[VY];
				centerPos[VY] += diff;
			}
			centerPos[VY] += 2;
			return TRUE;
		}
		return FALSE;
	}


	void SetOnFloor_impl(zCVob* vob, bool ignoreBBox)
	{

		zVEC3 newPos = vob->GetPositionWorld();

		if (GetFloorPosition(vob, newPos, ignoreBBox)) {
			HandleVobTranslation(vob, newPos);
		}

		if (dynamic_cast<zCVobWaypoint*>(vob))
		{
			WayMovePoint(vob);
		}


	}

	void SetOnFloor(zCVob* vob)
	{
		SetOnFloor_impl(vob, false);
	}



	struct VobMovement
	{
		zCVob* vob;
		bool collDyn;
		bool collStat;
		zVEC3 pos;

	public:
		void RestoreColl()
		{
			vob->SetCollDetDyn(collDyn);
			vob->SetCollDetStat(collStat);
		}
	};

	zCList<VobMovement> vobsToMove;

	void GetChildren(zCTree<zCVob>* node, zCVob* pickedVob)
	{
		zCVob* vob = node->GetData();

		if (vob)
		{

			VobMovement* vobStr = new VobMovement();
			vobStr->vob = vob;
			vobStr->collDyn = vob->collDetectionDynamic;
			vobStr->collStat = vob->collDetectionStatic;
			vobStr->pos = vob->GetPositionWorld();

			vobsToMove.Insert(vobStr);

			vob->SetCollDetDyn(FALSE);
			vob->SetCollDetStat(FALSE);

		}

		node = node->GetFirstChild();

		while (node != NULL)
		{
			GetChildren(node, pickedVob);
			node = node->GetNextChild();
		}
	}

	void HandleVobRotationMatrix(zCVob* pVob, zMAT4 rot)
	{
		if (pVob->globalVobTreeNode)
		{
			GetChildren(pVob->globalVobTreeNode, pVob);
		}

		pVob->SetTrafoObjToWorld(rot);


		for (int i = 0; i < vobsToMove.GetNumInList(); i++)
		{
			vobsToMove.Get(i)->RestoreColl();
		}


		vobsToMove.DeleteListDatas();
	}

	// align a Vob according to the ground normal
	bool AlignVobToGround(zCVob* vob)
	{
		if (!vob || !vob->GetHomeWorld())
		{
			return false;
		}

		const zVEC3 currentPosition = vob->GetPositionWorld();

		zCPolygon* polyIntersect = NULL;
		bool foundVob = false;

		zVEC3 currentPositionOnGround = currentPosition;

		if (GetFloorPositionForVobHelper(vob, currentPositionOnGround, polyIntersect, foundVob))
		{
			if (polyIntersect)
			{
				zVEC3 groundNormal = polyIntersect->GetNormal();

				zMAT4 newMatrix;

				newMatrix.MakeIdentity();

				newMatrix.SetTranslation(currentPosition);

				// align to the ground by using the ground normal as up-vector
				zVEC3 newUp = groundNormal.Normalize();

				// use the current at-vector but project it orthogonal to the normal
				zVEC3 currentAt = -vob->GetAtVectorWorld();
				zVEC3 newAt = (currentAt - (zVEC3(currentAt.Dot(newUp)) * newUp));

				// if the at-vector was parallel to the normal, choose an arbitrary orthogonal vector
				if (newAt.Length() < 0.001f)
				{
					if (fabs(newUp.n[0]) < 0.999f)
					{
						newAt = zVEC3(1, 0, 0).Cross(newUp).Normalize();
					}
					else
					{
						newAt = zVEC3(0, 0, 1).Cross(newUp).Normalize();
					}
				}
				else
				{
					newAt.Normalize();
				}

				zVEC3 newRight = newAt.Cross(newUp).Normalize();

				newAt = newRight.Cross(newUp).Normalize();

				newMatrix.SetRightVector(newRight);
				newMatrix.SetUpVector(newUp);
				newMatrix.SetAtVector(newAt);

				HandleVobRotationMatrix(vob, newMatrix);

				return true;
			}
		}

		return false;
	}

	bool IsVobMover(zCVob* pVob)
	{
		bool result = false;

		if (auto pMover = pVob->CastTo<zCMover>())
		{
			result = true;
		}
		else if (auto pParent = pVob->GetParentVob())
		{
			if (auto pMoverParent = pParent->CastTo<zCMover>())
			{
				result = true;
			}
			else if (auto pParent2 = pParent->GetParentVob())
			{
				if (auto pMover2 = pParent2->CastTo<zCMover>())
				{
					result = true;
				}
			}

		}


		return result;
	}


	void HandleVobRotationMover(zCVob* pickedVob, int type, float angle)
	{
		if (!pickedVob) return;

		zVEC3 pos = pickedVob->GetPositionWorld();
		zVEC3 vobUnit = pickedVob->GetAtVectorWorld().Normalize();

		zVEC3 camUnit = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

		if (type == 1)
		{

			if (theApp.rotMod == zMH_WORLD)
			{
				pickedVob->RotateWorld(zVEC3(1, 0, 0), angle);
			}
			else if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocal(zVEC3(1, 0, 0), angle);
			}
			else
			{
				pickedVob->RotateWorld(camUnit.Cross(zVEC3(0, 1, 0)).Normalize(), angle);
			}
		}

		if (type == 2)
		{

			if (theApp.rotMod == zMH_WORLD)
			{
				pickedVob->RotateWorld(zVEC3(0, 0, 1), angle);
			}
			else if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocal(zVEC3(0, 0, 1), angle);
			}
			else
			{
				zVEC3 newVec = camUnit;
				newVec[1] = 0;

				pickedVob->RotateWorld(newVec, -angle);
			}

		}

		if (type == 3)
		{
			if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocalY(angle);
			}
			else
			{
				pickedVob->RotateWorldY(angle);
			}
		}

		if (type == 4)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(0, 1, 0));
		}

		if (type == 5)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(1, 0, 0));
		}

		if (type == 6)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(0, 0, 1));
		}

		if (type == 7)
		{
			print.PrintRed(GetLang("UNION_VOB_UPSIDE_DOWN"));

			float saveAngle = pickedVob->trafoObjToWorld.GetEulerAngles()[1]; // around vertical axis

			//print.PrintRed(pickedVob->trafoObjToWorld.GetEulerAngles().ToString());

			pickedVob->ResetRotationsWorld();
			pickedVob->RotateLocalX(180.0f);
			pickedVob->RotateWorldY(-DEGREE * saveAngle);
		}


		if (dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			WayMovePoint(pickedVob);
		}
	}

	void HandleVobRotation(zCVob* pickedVob, int type, float angle)
	{

		theApp.updateMatrix.OnUpdateMatrix(pickedVob);
		theApp.SetChangesWereMade(true);

		if (IsVobMover(pickedVob))
		{
			HandleVobRotationMover(pickedVob, type, angle);
			return;
		}

		//bool collDyn = pickedVob->collDetectionDynamic;
		//bool collStat = pickedVob->collDetectionStatic;

		zVEC3 pos = pickedVob->GetPositionWorld();
		zVEC3 vobUnit = pickedVob->GetAtVectorWorld().Normalize();

		zVEC3 camUnit = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

		//pickedVob->SetCollDetDyn(FALSE);
		//pickedVob->SetCollDetStat(FALSE);


		if (pickedVob->globalVobTreeNode)
		{
			GetChildren(pickedVob->globalVobTreeNode, pickedVob);
		}


		if (type == 1)
		{
			if (theApp.rotMod == zMH_WORLD)
			{
				pickedVob->RotateWorld(zVEC3(1, 0, 0), angle);
			}
			else if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocal(zVEC3(1, 0, 0), angle);
			}
			else
			{
				pickedVob->RotateWorld(camUnit.Cross(zVEC3(0, 1, 0)).Normalize(), angle);
			}
			
		}

		if (type == 2)
		{

			if (theApp.rotMod == zMH_WORLD)
			{
				pickedVob->RotateWorld(zVEC3(0, 0, 1), angle);
			}
			else if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocal(zVEC3(0, 0, 1), angle);
			}
			else
			{
				zVEC3 newVec = camUnit;
				newVec[1] = 0;

				pickedVob->RotateWorld(newVec, -angle);
			}

			
		}

		if (type == 3)
		{

			if (theApp.rotMod == zMH_LOCALE)
			{
				pickedVob->RotateLocalY(angle);
			}
			else
			{
				pickedVob->RotateWorldY(angle);
			}
			
		}

		if (type == 4)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(0, 1, 0));
		}

		if (type == 5)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(1, 0, 0));
		}

		if (type == 6)
		{
			print.PrintRed(GetLang("UNION_VOB_AXIS_RESET"));
			pickedVob->SetHeadingAtWorld(zVEC3(0, 0, 1));
		}

		if (type == 7)
		{
			print.PrintRed(GetLang("UNION_VOB_UPSIDE_DOWN"));

			float saveAngle = pickedVob->trafoObjToWorld.GetEulerAngles()[1]; // around vertical axis

			//print.PrintRed(pickedVob->trafoObjToWorld.GetEulerAngles().ToString());

			pickedVob->ResetRotationsWorld();
			pickedVob->RotateLocalX(180.0f);
			pickedVob->RotateWorldY(-DEGREE * saveAngle);

		}


		if (dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			WayMovePoint(pickedVob);
		}

		//pickedVob->SetCollDetDyn(collDyn);
		//pickedVob->SetCollDetStat(collStat);



		for (int i = 0; i < vobsToMove.GetNumInList(); i++)
		{
			vobsToMove.Get(i)->RestoreColl();
		}


		vobsToMove.DeleteListDatas();

	}


	void HandleVobTranslation(zCVob* pickedVob, zVEC3 pos)
	{
		theApp.SetChangesWereMade(true);
		//bool parentAlone = theApp.options.GetIntVal("translateParentAlone");

		theApp.updateMatrix.OnUpdateMatrix(pickedVob);

		//collision check for mover
		if (IsVobMover(pickedVob))
		{
			pickedVob->SetPositionWorld(pos);
			return;
		}

		if (pickedVob->globalVobTreeNode)
		{
			GetChildren(pickedVob->globalVobTreeNode, pickedVob);

			
		}

		
		pickedVob->SetPositionWorld(pos);

		UpdatePfxBbox(pickedVob);


		if (dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			WayMovePoint(pickedVob);
		}

		if (zCCamTrj_KeyFrame* pKey = dynamic_cast<zCCamTrj_KeyFrame*>(pickedVob))
		{
			if (pKey->cscam)
			{
				pKey->cscam->Refresh();
			}
		}


		for (int i = 0; i < vobsToMove.GetNumInList(); i++)
		{
			vobsToMove.Get(i)->RestoreColl();
		}


		vobsToMove.DeleteListDatas();

		theApp.OnVobMovement(pickedVob);
	}

	SpacerToolMode selectedTool = TM_NONE;

	void SetSelectedTool(SpacerToolMode tool)
	{
		//cmd << "SetSelectedTool: " << (int)tool << endl;

		selectedTool = tool;
	}

	SpacerToolMode GetSelectedTool()
	{
		return selectedTool;
	}
}

