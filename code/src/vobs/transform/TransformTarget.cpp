// Common for the ways to move a vob with the mouse: the gizmo and the G key

namespace GOTHIC_ENGINE {

	// The vob which can be moved with the mouse now, or NULL
	zCVob* GetTransformTarget()
	{
		if (theApp.g_bIsPlayingGame || theApp.isExit) return NULL;

		if (!ogame || !ogame->GetWorld() || !ogame->GetCamera() || !ogame->GetCamera()->connectedVob) return NULL;

		if (picking.GetPickMode() != SWM_VOBS || theApp.filterMatWindowActive || theApp.camMan.cameraRun
			|| GetSelectedTool() == TM_BBOXEDIT)
			return NULL;

		zCVob* vob = theApp.GetSelectedVob();

		return vob && vob->GetHomeWorld() ? vob : NULL;
	}

	// ClearLMB() resets the engine state, so the system is asked whether the button is still held
	bool LeftButtonHeld()
	{
		const int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;

		return (GetAsyncKeyState(button) & 0x8000) || zinput->GetMouseButtonPressedLeft();
	}

	// Only the system knows it for sure: if the button is released over another window, the engine still counts it as held
	bool RightButtonHeld()
	{
		const int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_LBUTTON : VK_RBUTTON;

		return (GetAsyncKeyState(button) & 0x8000) != 0;
	}

	// Place and rotation at once
	void HandleVobTrafo(zCVob* vob, const zMAT4& trafo)
	{
		bool turned = false;

		for (int r = 0; r < 3; r++)
		{
			turned = turned || memcmp(&trafo.v[r][0], &vob->trafoObjToWorld.v[r][0], 3 * sizeof(float));
		}

		if (turned)
		{
			if (IsVobMover(vob)) vob->SetTrafoObjToWorld(trafo);
			else HandleVobRotationMatrix(vob, trafo);
		}

		HandleVobTranslation(vob, trafo.GetTranslation());
	}
}
