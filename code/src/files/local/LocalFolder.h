// A modification which lies in its own folder and is not packed: Meshes, Textures, Anims, Worlds and so on next to the
// world which is opened. Its files go first, then the ones of the game, then the archives.

namespace GOTHIC_ENGINE {

	class LocalFolder
	{
	public:
		// The folder of the resources which this world belongs to, without the slash at the end. It is searched in the folder
		// of the game, for example Gothic\MyMod. Empty: the world lies in _work\Data, or there is nothing next to it
		static std::string FindFor(const std::string& world, const std::string& gameFolder);

		// Where the resources of this world would lie, also if there are none now
		static std::string PlaceFor(const std::string& world, const std::string& gameFolder);

		// Gives its files as if they were an archive of a mod
		bool Read(const std::string& folder, ModArchive& archive);

		// Folders with a mistake in the name: what was found, what the game expects
		std::vector<std::pair<std::string, std::string>> misspelled;

		// Where the folders really lie, also the misspelled ones: MESHES\_COMPILED -> the path on the disk
		std::map<std::string, std::string> folders;

	private:
		static const int MAX_DEPTH = 16;
		static const int LEVELS = 5; // Worlds can have folders inside

		struct Child
		{
			std::string name;
			bool folder;
		};

		static std::vector<Child> List(const std::string& folder);
		static bool IsWorlds(const std::string& folder);
		static std::string FullPath(const std::string& world, const std::string& gameFolder);
		static bool HasResources(const std::string& folder);

		void AddFolder(const std::string& folder, const std::string& known, ModArchive& archive, int depth);
	};
}
