// The settings window of the DX11 renderer (F11). It is drawn over the scene, and its version for editors does not switch the
// input of the engine off, so the clicks on it reached the scene. The editor waits until it is closed.

namespace GOTHIC_ENGINE {

	class RendererMenu
	{
	public:
		RendererMenu() : blocks(false), cameraTurned(false), opened(false), keyTime(0) {}

		void Loop();

		// The mouse and the keys belong to the window
		bool BlocksInput() const { return blocks; }

	private:
		bool blocks;
		bool cameraTurned;
		bool opened;
		DWORD keyTime; // when F11 was down

		static bool CameraSleeps();
		bool IsOpen();
	};

	extern RendererMenu rendererMenu;
}
