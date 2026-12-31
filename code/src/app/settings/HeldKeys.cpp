// See HeldKeys.h

namespace GOTHIC_ENGINE {

	HeldKeys heldKeys;

	static const int modifiers[][2] =
	{
		{ KEY_LSHIFT, VK_LSHIFT }, { KEY_RSHIFT, VK_RSHIFT },
		{ KEY_LCONTROL, VK_LCONTROL }, { KEY_RCONTROL, VK_RCONTROL },
		{ KEY_LALT, VK_LMENU }, { KEY_RALT, VK_RMENU }
	};

	static bool IsDown(int virtualKey)
	{
		return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
	}

	// The engine names a key by its place, the system by its meaning
	static bool IsPlaceDown(int code)
	{
		const bool extended = code >= 0x80;
		const UINT virtualKey = MapVirtualKeyA(extended ? 0xE000 | (code & 0x7F) : code, MAPVK_VSC_TO_VK_EX);

		if (virtualKey && IsDown(virtualKey)) return true;

		// the number pad has two meanings, with and without Num Lock
		static const int pad[] = { VK_NUMPAD7, VK_NUMPAD8, VK_NUMPAD9, VK_SUBTRACT, VK_NUMPAD4, VK_NUMPAD5, VK_NUMPAD6, VK_ADD,
			VK_NUMPAD1, VK_NUMPAD2, VK_NUMPAD3, VK_NUMPAD0, VK_DECIMAL };

		return code >= KEY_NUMPAD7 && code <= KEY_DECIMAL && IsDown(pad[code - KEY_NUMPAD7]);
	}

	void HeldKeys::ReadModifiers()
	{
		const HWND window = GetForegroundWindow();

		// the keys of another program are not for the editor
		const bool own = window == hWndApp || window == theApp.mainWin || window == theApp.vobsWin;
		bool* const held = GetKeyEvents();

		for (const int* modifier : modifiers) held[modifier[0]] = own && IsDown(modifier[1]);
	}

	void HeldKeys::ClearOthers()
	{
		static const char* moves[] = { "CAMERA_TRANS_FORWARD", "CAMERA_TRANS_BACKWARD", "CAMERA_TRANS_LEFT", "CAMERA_TRANS_RIGHT",
			"CAMERA_TRANS_UP", "CAMERA_TRANS_DOWN", "VOB_TRANS_FORWARD", "VOB_TRANS_BACKWARD", "VOB_TRANS_LEFT", "VOB_TRANS_RIGHT",
			"VOB_TRANS_UP", "VOB_TRANS_DOWN", "VOB_ROT_VERT_LEFT", "VOB_ROT_VERT_RIGHT", "VOB_ROT_FORWARD", "VOB_ROT_BACK",
			"VOB_ROT_LEFT", "VOB_ROT_RIGHT", "VOB_TRANS_FORWARD_2", "VOB_TRANS_BACKWARD_2", "VOB_TRANS_LEFT_2", "VOB_TRANS_RIGHT_2",
			"VOB_ROT_VERT_LEFT_2", "VOB_ROT_VERT_RIGHT_2", "VOB_ROT_FORWARD_2", "VOB_ROT_BACK_2", "VOB_ROT_LEFT_2", "VOB_ROT_RIGHT_2" };

		bool* const held = GetKeyEvents();
		std::vector<int> kept;

		for (const int* modifier : modifiers)
		{
			if (held[modifier[0]] && IsDown(modifier[1])) kept.push_back(modifier[0]);
		}

		// a key which has already done its work as a command is not held for the engine any more, so it does not come back
		for (const char* move : moves)
		{
			const int code = keys.GetCode(move);

			if (code && held[code] && IsPlaceDown(code)) kept.push_back(code);
		}

		zinput->ClearKeyBuffer();

		for (int code : kept) held[code] = true;
	}
}
