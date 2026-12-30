// See RendererMenu.h

namespace GOTHIC_ENGINE {

	RendererMenu rendererMenu;

	// The renderer has no function which tells it, but it lets the vob of the camera sleep as long as the window is open
	bool RendererMenu::CameraSleeps()
	{
		return dx11View.IsActive() && ogame && ogame->GetCameraVob() && ogame->GetCameraVob()->sleepingMode == zVOB_SLEEPING;
	}

	// The engine lets the camera sleep too, for example after a world was saved: without F11 it is not the window
	bool RendererMenu::IsOpen()
	{
		const DWORD REACTION = 1000;

		if (GetAsyncKeyState(VK_F11)) keyTime = GetTickCount();

		opened = CameraSleeps() && (opened || keyTime && GetTickCount() - keyTime < REACTION);

		return opened;
	}

	void RendererMenu::Loop()
	{
		const bool open = IsOpen();
		const bool turned = cameraTurned;

		cameraTurned = RightButtonHeld();

		if (open)
		{
			// the turn of the camera ends first, it has hidden the cursor
			if (!blocks && (turned || cameraTurned)) return;

			blocks = true;
		}
		// the click which has closed the window is not for the scene either
		else if (blocks) blocks = LeftButtonHeld() || RightButtonHeld();

		if (!blocks) return;

		zinput->ClearKeyBuffer();
		zinput->ClearKey(MOUSE_LEFT);
		ClearLMB();
	}
}
