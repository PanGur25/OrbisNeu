// Tells which files have changed in a folder and in everything inside of it, while the editor works

namespace GOTHIC_ENGINE {

	class FolderWatch
	{
	public:
		FolderWatch();
		~FolderWatch() { Stop(); }

		void Start(const std::string& folder); // the same folder again: nothing happens
		void Stop();

		// The whole paths since the last call
		std::vector<std::string> Take();

	private:
		std::string folder;
		HANDLE thread, directory, stop;
		std::set<std::string> changed;
		CRITICAL_SECTION lock;

		static DWORD WINAPI Run(void* watch);
		void Listen();

		FolderWatch(const FolderWatch&);
		FolderWatch& operator=(const FolderWatch&);
	};
}
