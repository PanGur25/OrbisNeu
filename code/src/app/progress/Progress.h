// The small window with a progress bar for everything that takes long: loading, saving, compiling. The window belongs
// to the interface and has a thread of its own, so it moves while the engine is busy.
//
//   Progress progress("PROGRESS_LOAD_WORLD");  // the window with this title is open until the end of the block
//   Progress progress(NULL);                   // no window, but the other windows of the editor stay alive
//
// The static functions do nothing when no window is open, so hooks of the engine can always call them.

namespace GOTHIC_ENGINE {

	class Progress
	{
	public:
		explicit Progress(const char* titleKey);
		~Progress();

		// The bar only goes forward
		static void Percent(int percent);

		// Saving: every written object moves the bar, from where it is to the end
		static void ExpectObjects(int count);
		static void ObjectWritten();

		// Loading: the bar shows how much of the file of the world has been read. The engine has percents of its own,
		// but it does not count them in the editor
		static void ReadingWorld(zCArchiver* arc); // NULL: the file has been read
		static void ObjectRead(zCArchiver& arc);

		// To be called often during long work: keeps the windows of the editor alive
		static void Step();

	private:
		const char* const titleKey;
		Progress* const outer;
		int objects;
		int allObjects;
		int objectsFrom; // the percent before the first object
		int percent;
		zFILE* worldFile;
		long objectsBegin; // where in the file the objects begin, the geometry of the world is before them
		const DWORD openedAt;

		static Progress* current;
		static DWORD lastStep;

		void Open() const;
		static bool TimeForStep();
		void KeepWindowsAlive() const;
		void DropInput() const;

		Progress(const Progress&);
		Progress& operator=(const Progress&);
	};
}
