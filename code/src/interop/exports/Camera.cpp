// Functions for the interface. Camera and its flights

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_SetCameraPos() {

			float x, y, z, yaw, pitch;

			x = Stack_PeekFloat();
			y = Stack_PeekFloat();
			z = Stack_PeekFloat();
			
			yaw = Stack_PeekFloat();
			pitch = Stack_PeekFloat();

			// fixing so output = input
			yaw = -yaw;
			pitch = -pitch;

			// set our inner camera controller properly
			camMov.pitch = pitch;
			camMov.yaw = yaw + 90.0f; // why? No idea, but it works
			camMov.lastFrameTime = 0;


			yaw = Radian(yaw);
			pitch = Radian(pitch);

			zCQuat q;

			q.EulerToQuat(zVEC3(pitch, yaw, 0.0));
				

			if (ogame && ogame->GetCamera())
			{
				ogame->GetCamera()->connectedVob->SetPositionWorld(zVEC3(x, y, z));
				//ogame->GetCamera()->connectedVob->ResetXZRotationsWorld();
				ogame->GetCamera()->connectedVob->SetRotationWorld(q);

				
			}
		}

		__declspec(dllexport) void Extern_GetCurrentCameraPos()
		{
			if (!ogame || !ogame->GetCameraVob())
			{
				Stack_PushFloat(0);
				Stack_PushFloat(0);
				Stack_PushFloat(0);
				return;
			}

			auto pos = ogame->GetCameraVob()->GetPositionWorld();

			Stack_PushFloat(pos[0]);
			Stack_PushFloat(pos[1]);
			Stack_PushFloat(pos[2]);
		}

		__declspec(dllexport) void Extern_InsertNewCamera() {

			CString name = Stack_PeekString();

			theApp.camMan.InsertCam(name);
		}

		__declspec(dllexport) void Extern_InsertNewSplineKey() {

			theApp.camMan.InsertNewSplineKey();
		}

		__declspec(dllexport) void Extern_InsertNewTargetKey() {

			theApp.camMan.InsertNewTargetKey();
		}

		__declspec(dllexport) void Extern_CameraRun() {

			theApp.camMan.OnRun();
		}

		__declspec(dllexport) void Extern_CameraStop() {

			theApp.camMan.OnStop();
		}

		__declspec(dllexport) void Extern_CameraUpdateSpacerTime(int time, int hide) {

			theApp.camMan.timeDurationOnSpacer = time;
			theApp.camMan.hideVisualWhileActive = hide;
		}

		__declspec(dllexport) void Extern_CameraGotoKey(int key) {

			theApp.camMan.OnChangeKey(key);
		}

		__declspec(dllexport) int Extern_CameraGetMaxKey() {

			if (theApp.camMan.cur_cam)
			{
				return theApp.camMan.cur_cam->GetNumCamKeys();
			}
			else if (theApp.camMan.tempCam)
			{
				return theApp.camMan.tempCam->GetNumCamKeys();
			}
			else
			{
				return 0;
			}
		}

		__declspec(dllexport) void Extern_RemoveTargetKeyByIndex(int index) {
			theApp.camMan.RemoveTargetKeyByIndex(index);
		}

		__declspec(dllexport) void Extern_RemoveSplineKeyByIndex(int index) {
			theApp.camMan.RemoveSplineKeyByIndex(index);
		}

		__declspec(dllexport) void Extern_SelectTargetKeyByIndex(int index) {
			theApp.camMan.SelectTargetKeyByIndex(index);
		}

		__declspec(dllexport) void Extern_SelectSplineKeyByIndex(int index) {
			theApp.camMan.SelectSplineKeyByIndex(index);
		}

		__declspec(dllexport) void Extern_InsertPosKeyAtIndex(int index) {
			theApp.camMan.InsertPosKeyAtIndex(index);
		}

		__declspec(dllexport) void Extern_InsertTargetKeyAtIndex(int index) {
			theApp.camMan.InsertTargetKeyAtIndex(index);
		}

		__declspec(dllexport) void Extern_Camera_CreateVobFromPreset()
		{
			CString camPresetName = Stack_PeekString();

			objectLists.presetsLib.InsertIntoWorld(camPresetName);
		}

		__declspec(dllexport) void Extern_CreateVobSpacerCameraStartPos()
		{
			vobCreator.CreateVobSpacerCameraStartPos();
		}
	}
}
