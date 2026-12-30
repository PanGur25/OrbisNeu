// Tells which files have changed in a folder and in everything inside of it, while the editor works

namespace GOTHIC_ENGINE {

	class FolderWatch
	{
	public:
		FolderWatch();
		~FolderWatch() { Stop(); }

		// The same folder again: nothing happens. "whole": if too many files change at once for the system to name them, the
		// whole folder counts as new
		void Start(const std::string& folder, bool whole = false);
		void Stop();

		// The whole paths since the last call. "newFolders": folders which have come as a whole. If they were moved, the system
		// tells only about them and not about the files inside
		std::vector<std::string> Take(std::set<std::string>& newFolders);

		bool Contains(const std::string& path) const;

	private:
		std::string folder;
		bool whole;
		HANDLE thread, directory, stop;
		std::set<std::string> changed, arrived;
		CRITICAL_SECTION lock;

		static DWORD WINAPI Run(void* watch);
		void Listen();

		FolderWatch(const FolderWatch&);
		FolderWatch& operator=(const FolderWatch&);
	};
}
