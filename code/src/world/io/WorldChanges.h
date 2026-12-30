// Unsaved changes of the world: the reminder about them and the automatic saving

namespace GOTHIC_ENGINE {

	class WorldChanges
	{
	public:
		bool AreMade() const { return made; }
		void Set(bool value);

		void ResetReminder() { timeNotSaved = 0; }
		void ResetAutoSave() { autoSaveTimer = 0; }

		// every frame, they work once a second
		void RemindLoop();
		void AutoSaveLoop();

	private:
		bool made = false;
		bool madeAfterAutoSave = false;
		int timeNotSaved = 0; // in seconds
		int autoSaveTimer = 0;

		void AutoSave();
	};

	extern WorldChanges worldChanges;
}
