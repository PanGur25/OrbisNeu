
// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
	// Add your code here . . .

	Common::Map<CString, KeyEntry*> keysMap;
	Common::Map<CString, CString> defaultValues;

	// The engine names the keys by their place on an English keyboard. On a German or Czech one Y and Z have changed their
	// places, and the key has to be the one with the letter on it
	static int PlaceOfKey(int code)
	{
		static int swapped = -1;

		if (swapped < 0)
		{
			HKL layout = NULL;

			// the layout of the start belongs to the keyboard, the others are often only for typing
			SystemParametersInfoA(SPI_GETDEFAULTINPUTLANG, 0, &layout, 0);
			swapped = MapVirtualKeyExA(KEY_Y, MAPVK_VSC_TO_VK, layout) == 'Z';
		}

		if (swapped && code == KEY_Y) return KEY_Z;
		if (swapped && code == KEY_Z) return KEY_Y;

		return code;
	}

	bool KeysManager::KeyPressed(CString key, bool clearKey, bool ignoreMod)
	{
		if ((GetForegroundWindow() != hWndApp && GetForegroundWindow() != theApp.mainWin && GetForegroundWindow() != theApp.vobsWin))
		{
			//print.PrintRed("blocked");
			return false;
		}

		if (rendererMenu.BlocksInput()) return false;

		CString value;
		CString temp_str;

		//std::string keyType = key;

		int code = 0;
		int mod = 0;

		auto& foundPair = keysMap[key];

		//if (keysMap.SearchKeyIndex(keyType) != -1)
		if (!foundPair.IsNull())
		{
			//Pair<CString, KeyEntry*> found = keysMap.SearchKey(keyType);

			code = foundPair.GetValue()->keyCode;
			mod = foundPair.GetValue()->modifier;


			//cmd << "Pressed: code: " << code << " mod: " << mod << endl;

			
			//if (found != 0)
			{
				//foundKey.GetKey();
				//code = found[0]->keyCode;
				//mod = found[0]->modifier;
			}
		}
		else
		{



			auto pair = defaultValues[key];


			if (!pair.IsNull())
			{

				theApp.spcOpt.Read(value, "KEYS", pair.GetKey(), pair.GetValue());
			}
			else
			{

				theApp.spcOpt.Read(value, "KEYS", key, "");
			}
			

			//cmd << "Read ini for: " << key << " " << value << endl;

			temp_str = value;
			mod = atoi(temp_str.GetWord('_', 1));
			temp_str = value;
			code = atoi(value.GetWord('_', 2));

			KeyEntry* entry = new KeyEntry();


			entry->keyCode = code;
			entry->modifier = mod;
			keysMap.Insert(key, entry);

		}


		bool modCondition = true;
		if (!code) return false; // no key

		code = PlaceOfKey(code);

		bool keyKodeMatch = zinput->KeyPressed(code);

		// fix for single keys like shift/ctrl/alt, if only one is pressed
		if (code == 1)
		{
			keyKodeMatch = true;
		}

		if (keyKodeMatch)
		{

			if (((mod & KeyMod::LShift) != 0) && !zinput->KeyPressed(KEY_LSHIFT)) modCondition = false;
			if (((mod & KeyMod::LControl) != 0) && !zinput->KeyPressed(KEY_LCONTROL)) modCondition = false;
			if (((mod & KeyMod::Alt) != 0) && !zinput->KeyPressed(KEY_LALT)) modCondition = false;


			if (((mod & KeyMod::RShift) != 0) && !zinput->KeyPressed(KEY_RSHIFT)) modCondition = false;
			if (((mod & KeyMod::RCtrl) != 0) && !zinput->KeyPressed(KEY_RCONTROL)) modCondition = false;
			if (((mod & KeyMod::RAlt) != 0) && !zinput->KeyPressed(KEY_RALT)) modCondition = false;

			if (!ignoreMod)
			{
				if (mod == 0 && zinput->KeyPressed(KEY_LSHIFT))  modCondition = false;
				if (mod == 0 && zinput->KeyPressed(KEY_LCONTROL))  modCondition = false;
				if (mod == 0 && zinput->KeyPressed(KEY_LALT))  modCondition = false;

				if (mod == 0 && zinput->KeyPressed(KEY_RSHIFT))  modCondition = false;
				if (mod == 0 && zinput->KeyPressed(KEY_RCONTROL))  modCondition = false;
				if (mod == 0 && zinput->KeyPressed(KEY_RALT))  modCondition = false;
			}
		}

		bool result = modCondition && keyKodeMatch;

		if (result && clearKey)
		{
			zinput->ClearKey(code);
		}

		return result;

	}

	// The keys which have got another default: who had the old one gets the new one, once
	static void MoveDefaults(const char* flag, const char* (*moves)[3], int count)
	{
		CString done, value;

		theApp.spcOpt.Read(done, "KEYS", flag, "0");
		if (done == "1") return;

		for (int i = 0; i < count; i++)
		{
			theApp.spcOpt.Read(value, "KEYS", moves[i][0], moves[i][2]); // a missing key is written with this value
			if (value == moves[i][1]) theApp.spcOpt.Write(CString(moves[i][2]), "KEYS", moves[i][0]);
		}

		theApp.spcOpt.Write(CString("1"), "KEYS", flag);
	}

	static void TakeNewDefaults()
	{
		static const char* scale[][3] = { { "VOB_SCALE", "4_31", "0_33" } }; // Alt gave the focus to the menu

		// as in Blender: S, X and Shift+D belong to the size, the removal and the copy, the vob moves with the number pad
		static const char* blender[][3] =
		{
			{ "VOB_CUT", "2_44", "2_37" },
			{ "MULTI_PARENT_CUT", "2_45", "2_37" },
			{ "CAMERA_TRANS_UP", "0_57", "0_18" },
			{ "CAMERA_TRANS_DOWN", "0_45", "0_16" },
			{ "VOB_SCALE", "0_33", "0_31" },
			{ "VOB_DELETE", "0_211", "0_45" },
			{ "VOB_TRANS_FORWARD", "0_17", "0_72" },
			{ "VOB_TRANS_BACKWARD", "0_31", "0_80" },
			{ "VOB_TRANS_LEFT", "0_30", "0_75" },
			{ "VOB_TRANS_RIGHT", "0_32", "0_77" },
			{ "VOB_TRANS_UP", "0_57", "0_18" },
			{ "VOB_TRANS_DOWN", "0_45", "0_16" },
			{ "VOB_ROT_VERT_LEFT", "0_16", "0_71" },
			{ "VOB_ROT_VERT_RIGHT", "0_18", "0_73" },
			{ "VOB_ROT_FORWARD", "0_17", "0_75" },
			{ "VOB_ROT_BACK", "0_31", "0_77" },
			{ "VOB_ROT_LEFT", "0_30", "0_72" },
			{ "VOB_ROT_RIGHT", "0_32", "0_80" }
		};

		MoveDefaults("VOB_SCALE_MOVED", scale, _countof(scale));
		MoveDefaults("BLENDER_KEYS_MOVED", blender, _countof(blender));
	}

	// The moves and turns of a vob, but not up and down, have two sets of keys: not every keyboard has a number pad
	bool KeysManager::VobKeyHeld(CString key)
	{
		return KeyPressed(key, false, true) || KeyPressed(key + "_2", false, true);
	}

	void KeysManager::InitValues()
	{
		cmd << "KeysManager: InitValues" << endl;

		defaultValues.Insert("CAMERA_TRANS_FORWARD", "0_17");
		defaultValues.Insert("CAMERA_TRANS_BACKWARD", "0_31");
		defaultValues.Insert("CAMERA_TRANS_RIGHT", "0_32");
		defaultValues.Insert("CAMERA_TRANS_LEFT", "0_30");
		defaultValues.Insert("CAMERA_TRANS_UP", "0_18");
		defaultValues.Insert("CAMERA_TRANS_DOWN", "0_16");
		defaultValues.Insert("VOB_COPY", "2_46");
		defaultValues.Insert("VOB_INSERT", "2_47");
		defaultValues.Insert("VOB_CUT", "2_37");//CTRL+K
		defaultValues.Insert("UNDO", "2_44");//CTRL+Z
		defaultValues.Insert("REDO", "2_21");//CTRL+Y
		defaultValues.Insert("VOB_DUPLICATE", "8_32");//SHIFT+D

		// the second set, the keys over the arrows: Home, End, Delete, Page Down; Insert and Page Up turn
		defaultValues.Insert("VOB_TRANS_FORWARD_2", "0_199");
		defaultValues.Insert("VOB_TRANS_BACKWARD_2", "0_207");
		defaultValues.Insert("VOB_TRANS_LEFT_2", "0_211");
		defaultValues.Insert("VOB_TRANS_RIGHT_2", "0_209");
		defaultValues.Insert("VOB_ROT_VERT_LEFT_2", "0_210");
		defaultValues.Insert("VOB_ROT_VERT_RIGHT_2", "0_201");
		defaultValues.Insert("VOB_ROT_FORWARD_2", "0_211");
		defaultValues.Insert("VOB_ROT_BACK_2", "0_209");
		defaultValues.Insert("VOB_ROT_LEFT_2", "0_199");
		defaultValues.Insert("VOB_ROT_RIGHT_2", "0_207");

		defaultValues.Insert("VOB_SET_ZERO_PARENT", "8_44");
		defaultValues.Insert("VOB_NEAR_CAM", "0_6");
		defaultValues.Insert("VOB_TRANSLATE", "0_2");
		defaultValues.Insert("VOB_ROTATE", "0_3");
		defaultValues.Insert("WP_TOGGLE", "0_4");
		defaultValues.Insert("VOB_ONEMODE", "0_50");
		defaultValues.Insert("VOB_DISABLE_SELECT", "0_5");
		defaultValues.Insert("VOB_FLOOR", "8_33");
		defaultValues.Insert("VOB_FLOOR_IGNORE_BBOX", "2_33");
		defaultValues.Insert("VOB_ALIGN_TO_GROUND", "4_33");
		defaultValues.Insert("VOB_RESET_AXIS", "8_19");
        defaultValues.Insert("MULTI_PARENT_CUT", "2_37");
		defaultValues.Insert("VOB_TRANS_FORWARD", "0_72");
		defaultValues.Insert("VOB_TRANS_BACKWARD", "0_80");
		defaultValues.Insert("VOB_TRANS_LEFT", "0_75");
		defaultValues.Insert("VOB_TRANS_RIGHT", "0_77");
		defaultValues.Insert("VOB_TRANS_UP", "0_18");
		defaultValues.Insert("VOB_TRANS_DOWN", "0_16");
		defaultValues.Insert("CAM_SPEED_X10", "8_1");
		defaultValues.Insert("CAM_SPEED_MINUS_10", "2_1");
		defaultValues.Insert("VOB_SPEED_X10", "8_1");
		defaultValues.Insert("VOB_SPEED_MINUS_10", "2_1");
		defaultValues.Insert("VOB_DELETE", "0_45");
		defaultValues.Insert("VOB_ROT_VERT_RIGHT", "0_73");
		defaultValues.Insert("VOB_ROT_VERT_LEFT", "0_71");
		defaultValues.Insert("VOB_ROT_FORWARD", "0_75");
		defaultValues.Insert("VOB_ROT_BACK", "0_77");
		defaultValues.Insert("VOB_ROT_RIGHT", "0_80");
		defaultValues.Insert("VOB_ROT_LEFT", "0_72");
		defaultValues.Insert("VOBLIST_COLLECT", "0_59");
		defaultValues.Insert("WP_CREATEFAST", "0_60");
		defaultValues.Insert("WIN_HIDEALL", "0_61");
		defaultValues.Insert("GAME_MODE", "0_64");//F6
		defaultValues.Insert("GAME_MODE_CAMERA", "0_63");//F5
		defaultValues.Insert("OPEN_CONTAINER", "8_20");
		defaultValues.Insert("TOGGLE_VOBS", "8_2");
		defaultValues.Insert("TOGGLE_WAYNET", "8_3");
		defaultValues.Insert("TOGGLE_HELPERS", "8_4");
		defaultValues.Insert("TOGGLE_BBOX", "8_5");
		defaultValues.Insert("TOGGLE_INVIS", "8_6");
		defaultValues.Insert("TOGGLE_MUSIC", "0_22");
		defaultValues.Insert("TOGGLE_SCREENINFO", "0_23");
		defaultValues.Insert("LIGHT_RAD_INC", "0_78");
		defaultValues.Insert("LIGHT_RAD_DEC", "0_74");
		defaultValues.Insert("LIGHT_RAD_ZERO", "0_55");


		defaultValues.Insert("TOOL_BBOX_CHANGE", "0_7");

		defaultValues.Insert("TOOL_BBOX_MAXS", "0_2");
		defaultValues.Insert("TOOL_BBOX_MINS", "0_3");
		
		//defaultValues.Insert("TEST_MOVE_LC", "0_6");

		

		defaultValues.Insert("VOB_RESTORE_POS", "2_19");
		defaultValues.Insert("VOB_SET_UPSIDE_DOWN", "8_22"); // SHIFT+U
		defaultValues.Insert("VOB_ADD_FAV", "8_34");
		defaultValues.Insert("CAMERA_SYNC_VOB_MOD", "8_35");//SHIFT+H
		defaultValues.Insert("ROT_MOD_CHANGE", "8_20");//SHIFT+T
		defaultValues.Insert("FAST_FILTER_IGNOREPFX", "8_47");//SHIFT+V
		defaultValues.Insert("CHANGE_VOB_COMPLEX_MOVE", "8_7");//SHIFT+6

		defaultValues.Insert("TOGGLE_GIZMO", "0_20");//T
		defaultValues.Insert("VOB_GRAB", "0_34");//G
		defaultValues.Insert("VOB_TURN", "0_19");//R
		defaultValues.Insert("VOB_SCALE", "0_31");//S
		defaultValues.Insert("VOB_GRAB_X", "0_45");//X
		defaultValues.Insert("VOB_GRAB_Y", "0_21");//Y
		defaultValues.Insert("VOB_GRAB_Z", "0_44");//Z
		defaultValues.Insert("VOB_GRAB_SNAP", "8_31");//SHIFT+S, only after VOB_GRAB

		defaultValues.Insert("FASTKEY_OPEN_ZEN", "2_24");//CTRL+O
		defaultValues.Insert("FASTKEY_OPEN_MESH", "2_50");//CTRL+M
		
		
		TakeNewDefaults();

		auto arr = defaultValues.GetArray();

		CString value = "";

		for (uint i = 0; i < arr.GetNum(); i++)
		{
			auto pair = arr.GetSafe(i);

			if (!pair->IsNull())
			{
				theApp.spcOpt.Read(value, "KEYS", pair->GetKey(), pair->GetValue());
			}
			
		}

		
	}

	void KeysManager::UpdateKey(CString keyType, int code, int mod)
	{

		cmd << "Union: UpdateKey " << keyType << " Code: " << code << " mod: " << mod << endl;


		auto& foundPair = keysMap[keyType];

		if (!foundPair.IsNull() && code >= 0)
		{
			foundPair.GetValue()->keyCode = code;
			foundPair.GetValue()->modifier = mod;
		}
		else
		{
			KeyEntry* entry = new KeyEntry();

			entry->keyCode = code;
			entry->modifier = mod;
			keysMap.Insert(keyType, entry);
		}

		CString value = CString(mod) + "_" + CString(code);

		theApp.spcOpt.Write(value, "KEYS", keyType);

		//cmd << "Union: Update keys ok: " << keyType << endl;

	}


	CString KeysManager::GetIniValue(CString key)
	{
		CString value = "";


		auto pair = defaultValues[key];

		if (!pair.IsNull())
		{
			theApp.spcOpt.Read(value, "KEYS", pair.GetKey(), pair.GetValue());
		}
		else
		{
			theApp.spcOpt.Read(value, "KEYS", key, "");
		}


		return value;
	}


	void KeysManager::ResetDefault()
	{
		DeleteAndClearMap(keysMap);

		auto arr = defaultValues.GetArray();

		CString value = "";

		for (uint i = 0; i < arr.GetNum(); i++)
		{
			auto pair = arr.GetSafe(i);

			if (!pair->IsNull())
			{
				theApp.spcOpt.Write(pair->GetValue(), "KEYS", pair->GetKey());
			}

		}

	}

}