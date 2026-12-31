// See KeySets.h

namespace GOTHIC_ENGINE {

	static const KeySetEntry keySets[] =
	{
		//                          old: WASD, Delete        alternative: number pad, X
		{ "CAMERA_TRANS_UP",      { "0_57", "0_18" } },   // Space            E
		{ "CAMERA_TRANS_DOWN",    { "0_45", "0_16" } },   // X                Q
		{ "VOB_DELETE",           { "0_211", "0_45" } },  // Delete           X
		{ "VOB_DUPLICATE",        { "8_46", "8_32" } },   // Shift+C          Shift+D, there D with Shift moves quickly
		{ "VOB_SCALE",            { "0_33", "0_31" } },   // F                S

		{ "VOB_TRANS_FORWARD",    { "0_17", "0_72" } },   // W                Num 8
		{ "VOB_TRANS_BACKWARD",   { "0_31", "0_80" } },   // S                Num 2
		{ "VOB_TRANS_LEFT",       { "0_30", "0_75" } },   // A                Num 4
		{ "VOB_TRANS_RIGHT",      { "0_32", "0_77" } },   // D                Num 6
		{ "VOB_TRANS_UP",         { "0_57", "0_18" } },   // Space            E
		{ "VOB_TRANS_DOWN",       { "0_45", "0_16" } },   // X                Q
		{ "VOB_ROT_VERT_LEFT",    { "0_16", "0_71" } },   // Q                Num 7
		{ "VOB_ROT_VERT_RIGHT",   { "0_18", "0_73" } },   // E                Num 9
		{ "VOB_ROT_FORWARD",      { "0_17", "0_75" } },   // W                Num 4
		{ "VOB_ROT_BACK",         { "0_31", "0_77" } },   // S                Num 6
		{ "VOB_ROT_LEFT",         { "0_30", "0_72" } },   // A                Num 8
		{ "VOB_ROT_RIGHT",        { "0_32", "0_80" } },   // D                Num 2

		// the second keys: the old set gets the number pad here, because its Delete removes
		{ "VOB_TRANS_FORWARD_2",  { "0_72", "0_199" } },  // Num 8            Home
		{ "VOB_TRANS_BACKWARD_2", { "0_80", "0_207" } },  // Num 2            End
		{ "VOB_TRANS_LEFT_2",     { "0_75", "0_211" } },  // Num 4            Delete
		{ "VOB_TRANS_RIGHT_2",    { "0_77", "0_209" } },  // Num 6            Page Down
		{ "VOB_ROT_VERT_LEFT_2",  { "0_71", "0_210" } },  // Num 7            Insert
		{ "VOB_ROT_VERT_RIGHT_2", { "0_73", "0_201" } },  // Num 9            Page Up
		{ "VOB_ROT_FORWARD_2",    { "0_75", "0_211" } },  // Num 4            Delete
		{ "VOB_ROT_BACK_2",       { "0_77", "0_209" } },  // Num 6            Page Down
		{ "VOB_ROT_LEFT_2",       { "0_72", "0_199" } },  // Num 8            Home
		{ "VOB_ROT_RIGHT_2",      { "0_80", "0_207" } }   // Num 2            End
	};

	const KeySetEntry* KeySets::GetEntries(int& count)
	{
		count = _countof(keySets);
		return keySets;
	}

	const char* KeySets::GetDefault(const CString& key)
	{
		for (const KeySetEntry& entry : keySets)
		{
			if (key == entry.key) return entry.value[KEYS_OLD];
		}

		return NULL;
	}

	void KeySets::WriteToIni(KeySet set)
	{
		for (const KeySetEntry& entry : keySets) theApp.spcOpt.Write(CString(entry.value[set]), "KEYS", entry.key);
	}
}
