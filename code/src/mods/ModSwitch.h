// Another list of mods while the editor works

namespace GOTHIC_ENGINE {

	class ModSwitch
	{
	public:
		// The next world is opened with everything read anew, even if the list is the same: the files of a mod can be new
		static void Force();

		// Has to be called when the old world is closed and the new one is not open yet
		static void Apply();

	private:
		static bool forced;
	};
}
