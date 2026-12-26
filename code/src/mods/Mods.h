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
	};

	class ModList
	{
	public:
		ModList();

		// Has to be called before the engine reads its first file of the game
		void Connect();

		// Is the list in the settings another one than the list which works now
		bool IsChanged(const std::string& setting) const;

		// Takes the list from the settings. What the engine has read before stays in the memory, see ModSwitch.cpp
		void Switch(const std::string& setting);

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
		std::string gameFolder; // with the slash at the end
		std::vector<std::string> switchedOn;
		std::vector<ModArchive> archives; // the most important one is the first
		std::vector<std::string> failed;

		// only for the archives which the editor reads itself
		std::unordered_map<std::string, size_t> files;                     // path -> number of the archive
		std::unordered_map<std::string, std::vector<std::string>> byName;  // name -> paths

		// what works until the end of the program
		std::set<std::string> imported; // compressed archives
		std::set<std::string> withPlugins;

		mutable CRITICAL_SECTION lock; // the engine loads textures and sounds in other threads

		void Read(const std::string& setting);
		void ImportPacked();
		bool NeedsRestart() const;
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
