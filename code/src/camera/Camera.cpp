// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
	// Add your code here . . .
	struct CameraMovement
	{
		// camera rotation angles
		float yaw;
		float pitch;
		// mouse coordinates on the last frame
		POINT mousePrev;
		// спрятан ли курсор
		bool hideCursor;

		// the camera was handled in this frame; not so in the one before
		bool handled;
		bool interrupted;

		float lastFrameTime;


		CameraMovement::CameraMovement()
		{
			yaw = 90.0f;
			pitch = 0.0f;
			hideCursor = false;
			handled = false;
			interrupted = false;
			lastFrameTime = 0.0f;
		}

	} camMov;


	// While the camera turns, the cursor is moved back to the middle before it reaches the edge of the screen.
	// The size is taken from the monitor with the scene: the resolution in the ini may be absent or different.
	bool IsSetMouseCenter(POINT& mouse)
	{
		MONITORINFO info;
		info.cbSize = sizeof info;

		if (!GetMonitorInfo(MonitorFromWindow(hWndApp, MONITOR_DEFAULTTONEAREST), &info)) return false;

		const RECT& area = info.rcMonitor;
		const int width = area.right - area.left;
		const int height = area.bottom - area.top;
		const int border = min(width, height) / 5;
		bool flag = false;

		if (mouse.x < area.left + border || mouse.x > area.right - width / 4)
		{
			mouse.x = area.left + width / 2;
			flag = true;
		}

		if (mouse.y < area.top + border || mouse.y > area.bottom - height / 4)
		{
			mouse.y = area.top + height / 2;
			flag = true;
		}

		return flag;
	}

	// The camera may have been turned by something else: a loaded world, the interface, a camera flight.
	// Without this it would jump back to the old direction on the first turn with the mouse.
	static void TakeCameraAngles(zCVob* cameraVob)
	{
		zVEC3 at = cameraVob->GetAtVectorWorld();
		const float flat = sqrtf(at[0] * at[0] + at[2] * at[2]);

		if (flat > 0.001f) camMov.yaw = DEGREE * atan2f(at[2], at[0]);

		camMov.pitch = DEGREE * atan2f(at[1], flat);
	}


	// Turns of the wheel since the last call: 1 forward, -1 back. The engine keeps a turn until somebody takes it
	static int TakeWheel()
	{
#if ENGINE == Engine_G1
		const int key = theApp.mouseWheelKeyCodeG1;

		theApp.mouseWheelKeyCodeG1 = 0;
		return (key == zMOUSE_SCROLL_UP) - (key == zMOUSE_SCROLL_DOWN);
#else
		const bool forward = KeyClick(MOUSE_WHEELUP) != 0;
		const bool back = KeyClick(MOUSE_WHEELDOWN) != 0;

		return forward - back;
#endif
	}

	// The wheel moves the camera only while it turns. A turn made in a list or over the scene has to be forgotten,
	// otherwise the camera jumps when the right button is pressed later.
	void ForgetIdleWheel()
	{
		if (!theApp.GameFocused() || !zinput->GetMouseButtonPressedRight()) TakeWheel();
	}

	// While another window has the focus, the camera does not see the mouse and the release of the button. A turn after such
	// a gap starts anew, otherwise the whole way of the cursor since then would turn the camera at once.
	void CheckCameraGap()
	{
		if (!camMov.handled) camMov.interrupted = true;

		camMov.handled = false;
	}

	float		now;
	float		time_corr;


	void CameraMoving()
	{
		if (!ogame->GetCamera() || theApp.camMan.cameraRun)
		{
			return;
		}

		zCVob* movvob = ogame->GetCamera()->connectedVob;
		const bool afterGap = camMov.interrupted;

		camMov.handled = true;
		camMov.interrupted = false;




		POINT mouse;
		POINT delta;

		GetCursorPos(&mouse);


		if (zinput->GetMouseButtonPressedRight())
		{

			//	CRect rc;
			//CMainFrame::mainframe->GetWindowRect(rc);

			if (IsSetMouseCenter(mouse))
			{
				SetCursorPos(mouse.x, mouse.y);
				camMov.mousePrev = mouse;
			}


			if (!camMov.hideCursor || afterGap)
			{
				TakeCameraAngles(movvob);
				camMov.mousePrev = mouse;
				TakeWheel(); // turned before the button was pressed
			}

			if (!camMov.hideCursor)
			{
				camMov.hideCursor = true;
				while (ShowCursor(FALSE) >= 0);


				if (theApp.options.GetIntVal("hideCamWindows") && !theApp.hideWindows)
				{
					(voidFuncPointer)GetProcAddress(theApp.module, "HideWindows")();
					theApp.hideWindows = true;
				}



			}
		}
		else
		{
			if (camMov.hideCursor)
			{
				camMov.hideCursor = false;
				ShowCursor(TRUE);

				if (theApp.hideWindows && !theApp.hideWindowsForce)
				{
					theApp.hideWindows = false;
					(voidFuncPointer)GetProcAddress(theApp.module, "ShowWindows")();
				}

			}

			return;
		}

		zVEC3 unit = movvob->GetAtVectorWorld();
		zVEC3 pos = movvob->GetPositionWorld();
		zVEC3 newVec = zVEC3(0, 0, 0);


		/*************************** TRANSLATION MOVEMENT *****************************/
		float speedTranslate = ((float)(theApp.options.GetIntVal("camTransSpeed")) / 100) * ztimer->frameTimeFloat;


		if (keys.KeyPressed("CAMERA_TRANS_FORWARD", false, true))
		{
			newVec += unit.Normalize() * speedTranslate;
		}


		if (keys.KeyPressed("CAMERA_TRANS_BACKWARD", false, true))
		{
			newVec += (unit.Normalize() * speedTranslate).Minus();
		}

		if (keys.KeyPressed("CAMERA_TRANS_LEFT", false, true))
		{
			newVec += unit.Normalize().Cross(zVEC3(0, 1, 0) * speedTranslate);
		}

		if (keys.KeyPressed("CAMERA_TRANS_RIGHT", false, true))
		{
			newVec += unit.Normalize().Cross(zVEC3(0, -1, 0) * speedTranslate);
		}


		if (keys.KeyPressed("CAMERA_TRANS_UP", false, true))
		{

			newVec += zVEC3(0, 1, 0) * speedTranslate;
		}

		if (keys.KeyPressed("CAMERA_TRANS_DOWN", false, true))
		{
			newVec += zVEC3(0, -1, 0) * speedTranslate;
		}


		// accelerate n-times with left shift pressed
		if (keys.KeyPressed("CAM_SPEED_X10", false, true))
		{
			newVec *= 10;
		}

		// slow down n-times with left control pressed
		if (keys.KeyPressed("CAM_SPEED_MINUS_10", false, true))
		{
			newVec *= 0.2;
		}


		// very fast movement on the map in the direction of view
		const int wheel = TakeWheel();

		if (wheel) newVec = unit * (float)(2000 * wheel);
		

		movvob->SetPositionWorld(pos + newVec);


		/*************************** ROTATION MOVEMENT*****************************/

		delta.x = (mouse.x - camMov.mousePrev.x);
		delta.y = (camMov.mousePrev.y - mouse.y);

		

		camMov.mousePrev = mouse;


		float rotSpeed = (float)(theApp.options.GetIntVal("camRotSpeed")) / 100; // *currentFrameTime;
		// углы поворота
		// += 1.0f * time_corr - friction_rot * rotSpeed * time_corr;


		



		camMov.yaw -= delta.x * rotSpeed;
		camMov.pitch += delta.y * rotSpeed;

		// we limit the maximum angle of the camera so that it does not rotate 360 degrees vertically and the world does not turn upside down
		if (camMov.pitch > 89.0f)
			camMov.pitch = 89.0f;
		if (camMov.pitch < -89.0f)
			camMov.pitch = -89.0f;

		zVEC3 rot;

		rot.n[0] = cos(Radian(camMov.yaw)) * cos(Radian(camMov.pitch));
		rot.n[1] = sin(Radian(camMov.pitch));
		rot.n[2] = sin(Radian(camMov.yaw)) * cos(Radian(camMov.pitch));


		//cmd << "yaw: " << camMov.yaw << " pitch: " << camMov.pitch << endl;

		int slerpValue = theApp.options.GetIntVal("slerpRot");


		if (slerpValue == 0)// || ztimer->frameTimeFloat >= 30.0f)
		{
			zVEC3 newDir = rot.Normalize();
			movvob->SetHeadingAtWorld(newDir);
		}
		else if (slerpValue > 0)
		{
			float slerpVal = 1.0f - (float)slerpValue / 100.0;

			//print.PrintRed(zSTRING(slerpVal, 6));

			zVEC3 oldDir = movvob->GetAtVectorWorld();
			zVEC3 newDir = Slerp(oldDir, rot.Normalize(), slerpVal);
			movvob->SetHeadingAtWorld(newDir);
		}
		
		

		camMov.lastFrameTime = ztimer->frameTimeFloat;
	}
}