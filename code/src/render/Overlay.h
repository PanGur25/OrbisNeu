// Texts and marks over the scene

namespace GOTHIC_ENGINE {

	struct Overlay
	{
		void RenderStartScreen();
		void RenderPortals();
		void RenderAxis();
		void ShowVobInfo();
		void ExtractVisualInfoShow(zCVisual* visual, int& start, int startX, int& longestLine, zSTRING& textToCopy);

		bool showScreenInfo = true;
		bool showVobVisualInfo = false;
		bool wasCopiedPressed = false;
		zCView* viewInfo = NULL;
		zCView* pViewVobInfo = NULL;
		zCView* pViewVobInfoBack = NULL;
	};

	extern Overlay overlay;
}
