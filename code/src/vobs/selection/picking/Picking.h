// Choosing vobs and materials with the mouse

namespace GOTHIC_ENGINE {

	struct Picking
	{
		SpacerWorkMode GetPickMode();
		bool TryPickMouse();
		zVEC2 GetMousePosVirt();
		void PickVob();
		void PickVobNew(bool ctrlUsed);
		void PickVobFilter();
		void PickVobInvisible(zVEC3 start, zVEC3 ray);
		zCVob* TrySpherePick();
		zBOOL PickSceneNew(zCCamera& cam, int xscr, int yscr, zREAL rayLength);
		bool TryShowPickMenu(zCVob* normalHit);
		void ApplyPickSelection(zCVob* vob);
		void PickMaterial();
		bool IsInputBlocked();              // a field of a window is being typed in, or the mouse is over a window
		bool MatchesFilter(zCVob* vob) const; // of the window with the list of vobs

		int filterPickVobIndex = 0;
		bool pickUnshareShow = false;
		zCVob* pickMenuHoverVob = NULL;
		SpacerPickTry pickTryEntry;
	};

	extern Picking picking;
}
