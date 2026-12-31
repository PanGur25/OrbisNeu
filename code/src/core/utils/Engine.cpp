// Helpers: access to the engine and to the system

namespace GOTHIC_ENGINE {

	//RX_FIX

#if ENGINE == Engine_G1
	int& playerLightInt = *(int*)0x0083AB90;
#elif ENGINE == Engine_G1A
	int& playerLightInt = *(int*)0x0088079C;
#elif ENGINE == Engine_G2
	int& playerLightInt = *(int*)0x00890970;
#elif ENGINE == Engine_G2A
	int& playerLightInt = *(int*)0x0089EBB4;
#endif

	
	void PatchSecuredMem(LPCVOID pDst, const void* pSrc, size_t Size, BYTE* originalBytes = nullptr)
	{
		BOOL bProtect;
		DWORD flOldProtect;
		_MEMORY_BASIC_INFORMATION Buffer;

		VirtualQuery(pDst, &Buffer, sizeof(Buffer));

		bProtect = VirtualProtect(Buffer.BaseAddress, Buffer.RegionSize, PAGE_READWRITE, &flOldProtect);

		if (bProtect)
		{
			// saving original data
			if (originalBytes != nullptr)
			{
				memcpy(originalBytes, pDst, Size);
			}

			memcpy((void*)pDst, pSrc, Size);

			VirtualProtect(Buffer.BaseAddress, Buffer.RegionSize, flOldProtect, &flOldProtect);
		}
	}

	// Rays of the editor also hit vobs with animated models, so they can be picked. In the game people would then stand in
	// the way of their own look and see nobody. The original bytes are written here: ORBISNEU.PATCH has already changed them
	void SetCollisionsFixForRayCast(bool toggle)
	{
#if ENGINE == Engine_G1
		static const uint addrPatch = 0x005A6327;
		static BYTE original[] = { 0x0F, 0x85, 0xEF, 0x00, 0x00, 0x00 };
#elif ENGINE == Engine_G1A
		static const uint addrPatch = 0x005C2C21;
		static BYTE original[] = { 0x0F, 0x85, 0xED, 0x00, 0x00, 0x00 };
#else
		static const uint addrPatch = 0x005C8237;
		static BYTE original[] = { 0x0F, 0x85, 0xEF, 0x00, 0x00, 0x00 };
#endif
		static BYTE patchRayCast[] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };

		PatchSecuredMem((void*)addrPatch, toggle ? patchRayCast : original, sizeof(original), NULL);
	}

	void ClearLMB()
	{
#if ENGINE == Engine_G1
		*(int*)0x0086CCB8 = 0;
#elif ENGINE == Engine_G1A
		* (int*)0x008B27B4 = 0;
#elif ENGINE == Engine_G2
		* (int*)0x008C3010 = 0;
#elif ENGINE == Engine_G2A
		*(int*)0x008D1668 = 0;
#endif
	}

	void __cdecl PlaySoundGame(class zSTRING &)
	{
#if ENGINE == Engine_G1
		XCALL(0x00641350);
#elif ENGINE == Engine_G1A
		XCALL(0x006684F0);
#elif ENGINE == Engine_G2
		XCALL(0x0066F250);
#elif ENGINE == Engine_G2A
		XCALL(0x006CBFD0);
#endif

		
	}



	int GetFPS(void)
	{
#if ENGINE == Engine_G1
		XCALL(0x004EF790);
#elif ENGINE == Engine_G1A
		XCALL(0x00502030);
#elif ENGINE == Engine_G2
		XCALL(0x004FB050);
#elif ENGINE == Engine_G2A
		XCALL(0x004FDCD0);
#endif
		
	}


	void __cdecl sysEvent()
	{
#if ENGINE == Engine_G1
		XCALL(0x004F6AC0);
#elif ENGINE == Engine_G1A
		XCALL(0x00509530);
#elif ENGINE == Engine_G2
		XCALL(0x005026F0);
#elif ENGINE == Engine_G2A
		XCALL(0x005053E0);
#endif

	}

	void SetTime(int hour, int min)
	{
		int day, hour_, min_;

		ogame->GetTime(day, hour_, min_);
		ogame->SetTime(day, hour, min);
	}


	void GetDesktopResolution(int& horizontal, int& vertical)
	{
		RECT desktop;
		// Get a handle to the desktop window
		const HWND hDesktop = GetDesktopWindow();
		// Get the size of screen to the variable desktop
		GetWindowRect(hDesktop, &desktop);

		horizontal = desktop.right;
		vertical = desktop.bottom;
	}

	void InitMusicSystem()
	{
		zBOOL musicEnabled = zoptions->ReadBool("SOUND", "musicEnabled", TRUE);
		zCZoneMusic::SetAutochange(musicEnabled);
		zCMusicSystem::DisableMusicSystem(!musicEnabled);
	}

	void ToggleMusic(bool mode)
	{

		zoptions->WriteInt("SOUND", "musicEnabled", (int)mode, 0);

		if (mode)
		{
			print.PrintGreen(ToStr GetLang("UNION_MUSIC_ON"));

			zCMusicSystem::DisableMusicSystem(FALSE);
			zCZoneMusic::SetAutochange(TRUE);
		}
		else
		{
			print.PrintRed(ToStr GetLang("UNION_MUSIC_OFF"));

			zCZoneMusic::SetAutochange(FALSE);
			zCMusicSystem::DisableMusicSystem(TRUE);
		}
	}

	// No check: classes which plugins derive from those of the engine have virtual tables of their own
	bool IsValidZObject(void* ptr)
	{
		return true;
	}


	Common::Map<CString, CString> wordsMap;

	int GetZenLevelCompoCount()
	{
		zCArray<zCVob*> resultList;
		zCWorld* world = ogame->GetWorld();

		world->SearchVobListByClass(zCVobLevelCompo::classDef, resultList, 0);

		zCVob* parentVob = NULL;

		return resultList.GetNumInList();
	}


	void _GetCursorPos(POINT* cur)
	{
		GetCursorPos(cur);

		RECT rect;
		GetWindowRect(hWndApp, &rect);

		cur->x -= rect.left;
		cur->y -= rect.top;
	}

	void zCParser::SetScriptInt(zSTRING name, int value, int index) {
		zCPar_Symbol* sym = GetSymbol(name);

		if (sym) {

			sym->SetValue(value, index);
		}
	}

	zSTRING zCParser::GetScriptString(zSTRING const& str, int index) {
		zSTRING string;
		zCPar_Symbol* ps = GetSymbol(str);
		if (ps)
			ps->GetValue(string, index);
		if (string.Length())
			return string;
		else
			return " ";
		return " ";
	};

	bool CanDoAutoSaveWorld()
	{
		oCWorld* world = ogame->GetGameWorld();
		if (!world || !world->IsCompiled())
			return false;


		return true;
	}
}
