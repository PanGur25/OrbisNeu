// New resources while a world is open: files which appear or change on the disk, and mods which are switched on or off.
// The lists of the interface get them at once. If the scene uses them, the user is asked, and then the scene gets them
// too. The world is not loaded again, so nothing that is not saved is lost. Scripts need a world which is opened anew.

namespace GOTHIC_ENGINE {

	class LiveFiles
	{
	public:
		LiveFiles() : lastNews(0), lastLook(0), stableSince(0), lastArchiveLook(0), archivesStableSince(0) {}

		void Loop();
		void WorldIsOpened(); // after the mods and the folder of the world are known

	private:
		FolderWatch game, local;

		std::set<std::string> news; // paths on the disk
		DWORD lastNews;
		SceneFiles waiting;         // for the answer of the user

		DWORD lastLook, stableSince;
		std::string seenSetting, refusedSetting;

		DWORD lastArchiveLook, archivesStableSince;
		std::map<std::string, ULONGLONG> seenArchives; // which were replaced on the disk

		void Collect();
		void TakeNews();
		void ShowInLists(const std::string& disk) const;
		void OfferScene();
		void FollowMods();
		void SwitchMods(const std::string& setting);
		void FollowArchives();
		void ReadArchivesAgain();
		static bool HasScripts(const std::vector<std::string>& files);
		static void ShowModsInLists(bool scriptsChanged);

		static bool AskUser();
		static bool EditorInFront();
		static void Refresh(const SceneFiles& files);
	};

	LiveFiles liveFiles;
}
