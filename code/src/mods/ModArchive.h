// The list of the files in one *.mod or *.vdf. The game reads archives itself, but a mod is connected after them, and
// then the files of the game win. To give a file of the mod its place, the editor has to know where it lies.

namespace GOTHIC_ENGINE {

	struct ModFile
	{
		DWORD offset;
		DWORD size;
		std::string disk; // not in an archive: the whole path of the file, see LocalFolder.h
	};

	class ModArchive
	{
	public:
		std::string path; // from the folder of the game: Data\ModVDF\My.mod
		std::string name; // My.mod
		DWORD time;       // of the archive, in the format of DOS. Of two archives the game prefers the newer one
		bool folder;      // not an archive, but a folder with loose files
		ULONGLONG stamp;  // of the file on the disk: another one, if the archive was replaced
		bool packed;      // Union can pack the files inside. The game reads them, this class does not

		// by the path in capital letters: \_WORK\DATA\SCRIPTS\_COMPILED\GOTHIC.DAT
		std::unordered_map<std::string, ModFile> files;

		bool Read(const std::string& gameFolder, const std::string& path);

		// Time and size of a file in one number, 0: there is no such file
		static ULONGLONG GetStamp(const std::string& disk);

	private:
		struct Head
		{
			char comment[256];
			char signature[16];
			DWORD entries, files, time, size, table, kind;
		};

		struct Entry
		{
			char name[64];
			DWORD offset; // of a folder: the number of its first entry
			DWORD size;
			DWORD kind;
			DWORD attributes;
		};

		static const DWORD FOLDER = 0x80000000, LAST = 0x40000000;
		static const DWORD KIND_PLAIN = 80, KIND_PACKED = 160;
		static const int MAX_DEPTH = 32;

		void AddFolder(const std::vector<Entry>& table, DWORD first, const std::string& folder, int depth);
	};
}
