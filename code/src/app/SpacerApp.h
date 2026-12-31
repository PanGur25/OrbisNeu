// The editor itself: its windows, settings, main loop and the selected vob. Everything else has its own component, see
// the headers next to the code: worldFiles, picking, vobCreator, overlay and so on

namespace GOTHIC_ENGINE {

	struct SpacerApp
	{
		HMODULE module; // library of the interface, C#
		InterfaceExports exports;
		HWND mainWin; // main window of the interface
		HWND vobsWin;
		bool hideWindows;
		bool hideWindowsForce;

		COption spcOpt;
		CSettings options;

		bool spacerWasInit;
		bool dataFilled;
		bool isExit;
		bool g_bIsPlayingGame;
		bool holdTime;

		zCVob* pickedVob; // the selected vob
		zEVobMotionHeading rotMod;
		bool cameraMoveWithVobActive;

		bool visualEditorActive;
		bool filterMatWindowActive;
		bool foundBadVisualNoExist;
		bool isNewBalanceMod;

		int mouseClicksBlockedTime;
#if ENGINE == Engine_G1
		int mouseWheelKeyCodeG1;
#endif

		int zSpyLevel;
		bool zSpyActive;

		bool pluginsChecked;
		zCArray<zSTRING> whiteArrayPlugins;
		zCArray<zSTRING> blackArrayPlugins;

		ActionRestore restorator;
		CameraManager camMan;
		ItemsLocator itemsLocator;
		AB_NoGrass nograss;
		GrassPlacer gp;
		AB_Debug debug;

		SpacerApp();
		void Init();
		void Reset();
		void CheckForBadPlugins();

		void Loop();
		void PluginLoop();
		void KeysLoop();
		void SpecialWindowsKeys();
		void PreRender();
		void AfterRender();
		void TestLoop();

		zCWorld* GetWorld(zBOOL getEmptyWorldToo);
		bool IsAWorldLoaded();

		zCVob* GetSelectedVob();
		void SetSelectedVob(zCVob* vob, zSTRING funcName = "");
		void OnVobMovement(zCVob* vob);
		void AddVobToFavorite(zCVob* pVob);

		bool GameFocused();
		void ToggleWindowsVisible();
		void CallUIAction(OrbisNeuInterfaceAction action);
		void BlockMouseClick(int time);
		bool IsClicksBlocked();

		void ToggleNoGrass();
		void SetHoldTime(int enabled);
		void PlayMusic(CString name);
	};
}
