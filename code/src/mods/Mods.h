// Mods which the user has switched on in the settings. Their files take the place of the files of the game: scripts,
// lines of the dialogues, models, textures. All of that is read while the game starts, so a change of the list works
// after a restart. The files on the disk are not touched.

namespace GOTHIC_ENGINE {

	class ModList
	{
	public:
		// Has to be called before the engine reads its first file of the game
		void Connect();

		// Is there such a file in a mod which is on. The path is a full one: \_WORK\DATA\...
		bool Has(const char* path) const;

		// Tells about the mods in the information window: while they are connected, it does not exist yet
		void Report();

		// The names of the mods which work now, in the order of their importance
		std::vector<std::string> GetNames() const;

		// Finds the file of a mod which the game would take from its own archive instead
		const ModArchive* FindHidden(const char* path, ModFile& file) const;

		std::string gameFolder; // with the slash at the end

	private:
		std::vector<ModArchive> archives; // the most important one is the first
		std::vector<std::string> failed;
		std::unordered_map<std::string, size_t> hidden; // path -> number of the archive

		std::vector<std::string> ReadSwitchedOn() const;
		void FindHiddenFiles();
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
