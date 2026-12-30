// Mods which the user has switched on in the settings. Their files take the place of the files of the game: scripts,
// lines of the dialogues, models, textures. The files on the disk are not touched.
//
// The library of the archives (vdfs32g.dll) can only connect an archive, not disconnect it. So the editor reads the
// files of the mods itself, see ModFiles.cpp, and a mod can be switched off while the editor works. The exception is a
// compressed archive: only the library can read it, and it stays connected until the end of the program.

namespace GOTHIC_ENGINE {

	// Where a file of a mod lies
	struct ModPlace
	{
		std::string archive; // the whole path of the archive on the disk
		std::string name;    // My.mod
		ModFile file;

		bool IsLocal() const { return !file.disk.empty(); } // from the folder of the world, it goes before the game
	};

	// What works together at one moment
	struct ModIndex
	{
		std::vector<std::string> switchedOn;
		std::vector<ModArchive> archives; // the most important one is the first
		std::vector<std::string> failed;
		std::map<std::string, ULONGLONG> stamps; // of all archives of the list, also of the failed ones
		std::vector<std::pair<std::string, std::string>> misspelled; // folders: what was found, what the game expects
		std::map<std::string, std::string> folders; // of the local folder, see LocalFolder.h

		// only for what the editor reads itself
		std::unordered_map<std::string, size_t> files;                     // path -> number of the archive
		std::unordered_map<std::string, std::vector<std::string>> byName;  // name -> paths
		std::set<std::string> hidden;                                      // compiled files which do not fit the local source
	};

	class ModList
	{
	public:
		ModList();

		// Has to be called before the engine reads its first file of the game
		void Connect();

		// Is the list in the settings another one than the list which works now
		bool IsChanged(const std::string& setting) const;

		// The archives of the list which are other files on the disk now than when they were read, and their new stamps
		std::map<std::string, ULONGLONG> GetReplaced() const;

		// The list which works now, as it is written in the settings
		std::string GetSetting() const;

		// Takes the list from the settings. What the engine has read before stays in the memory, see ModSwitch.cpp
		void Switch(const std::string& setting);

		// The paths of the files which would be new, gone or from another archive with this list
		std::vector<std::string> Compare(const std::string& setting) const;

		// The world which is going to be opened. True: the resources next to it are other ones than before, see LocalFolder.h
		bool SetWorld(const std::string& world);
		const std::string& GetGameFolder() const { return gameFolder; }
		const std::string& GetLocalFolder() const { return localFolder; }
		std::string GetLocalPlace() const { return LocalFolder::PlaceFor(world, gameFolder); }

		// Looks what lies next to the world now. Returns the paths of the files which are new or gone
		std::vector<std::string> ReadLocalAgain();

		// Between the path on the disk and the one in the game, \_WORK\DATA\...
		bool IsLocal(const std::string& disk) const;
		std::string ToGamePath(const std::string& disk) const;
		std::string ToDisk(const std::string& path) const;

		// A compiled file of the game or of an archive which must not be used: the folder of the world has another source
		bool Hides(const char* path) const;

		// Where the engine has to write this compiled file, or an empty text if its own place is right
		std::string PlaceCompiled(const std::string& disk);

		// Is there such a file in a mod which is on
		bool Has(const char* path) const;

		// The file of a mod which the editor reads itself. Without a folder in the path only the name is compared
		bool Find(const char* path, ModPlace& place) const;

		// The paths of all such files with this name, without the slash at the begin: _WORK\DATA\...
		std::vector<std::string> FindByName(const char* name) const;

		std::vector<std::string> GetFiles() const;

		// Tells about the mods in the information window: while they are connected at the start, it does not exist yet
		void Report() const;

		// The names of the mods which work now, in the order of their importance
		std::vector<std::string> GetNames() const;

	private:
		std::string gameFolder;  // with the slash at the end
		std::string world;       // which was opened last
		std::string localFolder; // without it. Empty: the world has no resources of its own
		ModIndex now;

		// what works until the end of the program
		std::set<std::string> imported; // compressed archives
		std::set<std::string> withPlugins;

		mutable CRITICAL_SECTION lock; // the engine loads textures and sounds in other threads

		void Read(const std::string& setting);
		void Build(const std::string& setting, ModIndex& index) const;
		void ImportPacked();
		bool NeedsRestart() const;
		std::set<std::string> GetLocalFiles() const;
	};

	extern ModList mods;

	// The first names in one line for a message, and how many there are in all if they do not fit
	template <class List> std::string NamesInLine(const List& list)
	{
		static const size_t MAX_NAMES = 10;

		std::string line;
		size_t number = 0;

		for (auto it = list.begin(); it != list.end() && number < MAX_NAMES; ++it, ++number)
			line += (number ? ", " : "") + *it;

		if (list.size() > MAX_NAMES) line += ", ... (" + std::to_string(list.size()) + ")";

		return line;
	}
}
