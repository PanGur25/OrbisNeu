// The game inside the editor: the scripts of the world run, so there are people with their routines and dialogues,
// monsters, quests, objects one can use and items one can take. After the game the world is as it was edited.

namespace GOTHIC_ENGINE {

	enum PlayFrom
	{
		PLAY_FROM_START,  // the start point of the world
		PLAY_FROM_CAMERA
	};

	class PlayMode
	{
	public:
		void Start(PlayFrom from);
		void Stop();
		void Loop();
		void KeyBegins() { insideKey = true; }
		void KeyEnds(int key);
		bool ShowsVideos() const { return theApp.g_bIsPlayingGame && !starting; }

		PlayMode() : selected(NULL), insideKey(false), starting(false) {}

	private:
		WorldSnapshot snapshot;
		zCVob* editorCamera;
		zCVob* selected;          // in the editor, before the game
		std::vector<zCVob*> members; // of its group
		RECT oldClip;
		int oldLight;
		int oldHelpers[2];
		int oldTestMode;
		int oldDay, oldHour, oldMinute;
		zSTRING oldWorldName;
		bool worldWasChanged;     // by the user, before the game
		bool windowsHidden;       // by the game
		bool escapeHeld;
		bool heroWasBusy;         // in the last frame
		bool insideKey;           // the game works on a key, maybe with an open statistics screen
		bool starting;            // the scripts of the world are being run

		void PutSelectionAway();
		void ReturnSelection();
		static void ResetScripts();
		void RunScripts();
		static void CreateHero();
		static void EnterWorld();
		static bool PlaceHero(PlayFrom from, const zVEC3& cameraPos, const zVEC3& cameraDir);
		void ShowHelpers(bool show);
		static void EndDialogue();
		static std::vector<oCItemContainer*> OpenBags();
		static void CloseBags();
		static void RemovePeople();
		void ReturnCamera() const;
		static bool DocumentIsOpen();
		static bool HeroIsBusy();
		static bool EscapeIsUsed();
		void ShowWindows(bool show);
	};

	PlayMode Play;

	// Plugins of other authors may need a hero in the editor. It is not in the world and does nothing
	void CreateHeroForPlugins();
}
