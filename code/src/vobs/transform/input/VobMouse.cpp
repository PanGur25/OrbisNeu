// Mouse which moves and rotates the selected vob

namespace GOTHIC_ENGINE {

	void VobMoving()
	{
		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			return;
		}

		
		if (GetSelectedTool() == TM_NONE)
		{
			//cmd << "tool is none, set tranlation" << endl;

			SetSelectedTool(TM_TRANSLATE);

			if (theApp.options.GetIntVal("safeOneMode") && theApp.options.GetIntVal("oneModeToggle"))
			{
				SetSelectedTool(TM_ONEMODE);
			}
		}

		zCVob* pickedVob = theApp.GetSelectedVob();

		auto pickMode = picking.GetPickMode();


		if (!zinput->GetMouseButtonPressedRight() && pickMode == SWM_MATERIALS)
		{
			/*

			float mod = 1.0f;
			if (keys.KeyPressed("VOB_SPEED_X10", false, true))
			{
				mod *= 10;
			}


			if (keys.KeyPressed("VOB_SPEED_MINUS_10", false, true))
			{
				mod /= 10;
			}

			if (keys.KeyPressed("VOB_TRANS_UP", false, true))
			{

				
				mm.TextureScale(mod, mod);
				

			}

			if (keys.KeyPressed("VOB_TRANS_DOWN", false, true))
			{
				
				mm.TextureScale(-mod, -mod);
				

			}

			if (keys.KeyPressed("VOB_RESET_AXIS", true, true))
			{

				mm.ResetUV();


			}
			*/
		}

		if (!zinput->GetMouseButtonPressedRight() && pickedVob)
		{

			float speedTranslation = ((float)(theApp.options.GetIntVal("vobTransSpeed")) / 100000);
			float rotSpeed = ((float)(theApp.options.GetIntVal("vobRotSpeed")) / 1000);

			//print.PrintRed(zSTRING(speedTranslation, 10));


			float length = 0;

			if (pickedVob->GetVisual())
			{
				zTBBox3D bbox = pickedVob->GetVisual()->GetBBox3D();

				length = (bbox.maxs - bbox.mins).Length();
			}

			zCVobWaypoint* isWaypoint = dynamic_cast<zCVobWaypoint*>(pickedVob);
			zCVobSpot* isFreepoint = dynamic_cast<zCVobSpot*>(pickedVob);

			if (length >= 100 && (!isWaypoint && !isFreepoint))
			{
				speedTranslation = speedTranslation * (1 + length / 200);
			}

			if (isWaypoint || isFreepoint)
			{
				speedTranslation *= 2;
			}

			if (keys.KeyPressed("VOB_SPEED_X10", false, true))
			{
				speedTranslation *= 10;
				rotSpeed *= 3;
			}


			if (keys.KeyPressed("VOB_SPEED_MINUS_10", false, true))
			{
				speedTranslation /= 10;
				rotSpeed /= 10;
			}


			

			


			



			// general manipulations, regardless of the selected tool
			if (ogame->GetCamera() && ogame->GetCamera()->connectedVob)
			{
				zVEC3 pos = pickedVob->GetPositionWorld();
				zVEC3 vobUnit = pickedVob->GetAtVectorWorld().Normalize();

				zVEC3 camUnit = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();

				int y = pos.n[1];

				if (keys.KeyPressed("VOB_TRANS_UP", false, true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					if (pickMode == SWM_VOBS)
					{
						pos.n[1] += speedTranslation * ztimer->frameTimeFloat;
						HandleVobTranslation(pickedVob, pos);

						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos.n[1] += speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}
					}
					/*
					else if (pickMode == SWM_MATERIALS)
					{
						mm.TextureScale(10, 10);
					}
					*/
					
				}

				if (keys.KeyPressed("VOB_TRANS_DOWN", false, true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					if (pickMode == SWM_VOBS)
					{
						pos.n[1] -= speedTranslation * ztimer->frameTimeFloat;
						HandleVobTranslation(pickedVob, pos);

						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos.n[1] -= speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}
					}
					/*
					else if (pickMode == SWM_MATERIALS)
					{
						mm.TextureScale(-10, -10);
					}
					*/
					
				}


				if (keys.KeyPressed("VOB_ROT_VERT_RIGHT", false, true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					HandleVobRotation(pickedVob, 3, ztimer->frameTimeFloat * rotSpeed);
				}

				if (keys.KeyPressed("VOB_ROT_VERT_LEFT", false, true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					HandleVobRotation(pickedVob, 3, -ztimer->frameTimeFloat * rotSpeed);
				}



				

				static int rotType = 4;


				// ROTATE UPSIDE DOWN VOB
				if (keys.KeyPressed("VOB_SET_UPSIDE_DOWN", true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					HandleVobRotation(pickedVob, 7, 0);
				}

				if (keys.KeyPressed("VOB_RESET_AXIS", true))
				{
					if (CheckIfVobBlocked(theApp.pickedVob))
					{
						return;
					}

					HandleVobRotation(pickedVob, rotType, 0);

					rotType++;

					if (rotType > 6)
					{
						rotType = 4;
					}

				}


				// moving
				if ((selectedTool == TM_TRANSLATE || selectedTool == TM_ONEMODE))
				{

					y = pos.n[1];
					zVEC3 unit = camUnit;
					unit[1] = 0;

					//print.PrintRed("1");

					if (keys.KeyPressed("VOB_TRANS_FORWARD", false, true))
					{
						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						pos += unit * speedTranslation * ztimer->frameTimeFloat;
						//pos.n[1] = y;
						HandleVobTranslation(pickedVob, pos);


						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos += unit * speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}
					
					}

					if (keys.KeyPressed("VOB_TRANS_BACKWARD", false, true))
					{
						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						pos -= unit * speedTranslation * ztimer->frameTimeFloat;
						//pos.n[1] = y;
						HandleVobTranslation(pickedVob, pos);


						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos -= unit * speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}

						
					}

					if (keys.KeyPressed("VOB_TRANS_LEFT", false, true))
					{
						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						zVEC3 left = camUnit.Cross(zVEC3(0, 1, 0));
						pos += left * speedTranslation * ztimer->frameTimeFloat;
						//pos.n[1] = y;
						HandleVobTranslation(pickedVob, pos);

						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos += left * speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}

						
					}

					if (keys.KeyPressed("VOB_TRANS_RIGHT", false, true))
					{
						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						zVEC3 right = camUnit.Cross(zVEC3(0, -1, 0));
						pos += right * speedTranslation * ztimer->frameTimeFloat;
						//pos.n[1] = y;
						HandleVobTranslation(pickedVob, pos);


						if (theApp.cameraMoveWithVobActive)
						{
							auto camPos = ogame->GetCameraVob()->GetPositionWorld();
							camPos += right * speedTranslation * ztimer->frameTimeFloat;
							ogame->GetCameraVob()->SetPositionWorld(camPos);
						}
						
					}



				}
				// rotation
				if ((selectedTool == TM_ROTATE || selectedTool == TM_ONEMODE))
				{
					//print.PrintRed("2");

					if (keys.KeyPressed("VOB_ROT_BACK", false, true))
					{
						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						HandleVobRotation(pickedVob, 1, ztimer->frameTimeFloat * rotSpeed);
					}

					if (keys.KeyPressed("VOB_ROT_FORWARD", false, true))
					{

						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						HandleVobRotation(pickedVob, 1, -ztimer->frameTimeFloat * rotSpeed);
					}


					if (keys.KeyPressed("VOB_ROT_RIGHT", false, true))
					{

						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						HandleVobRotation(pickedVob, 2, ztimer->frameTimeFloat * rotSpeed);
					}

					if (keys.KeyPressed("VOB_ROT_LEFT", false, true))
					{

						if (CheckIfVobBlocked(theApp.pickedVob))
						{
							return;
						}

						HandleVobRotation(pickedVob, 2, -ztimer->frameTimeFloat * rotSpeed);
					}
				}

			}


		}

	}
}
