// Creating and inserting of vobs

namespace GOTHIC_ENGINE {

	struct VobCreator
	{
		void CreateNewVob(CString classNamePtr, CString vobNamePtr, CString visual, int dyn, int stat, int isStaticVob = 0, int aniMode = 0, float aniModeStrength = 0);
		void CreateNewFreepoint(CString classNameChar, CString nameVob, bool autoName, bool ground);
		oCItem* CreateItem(CString name);
		zCVobLight* CreateLightVob(CString vobName, CString presetName);
		void CreatePFX(CString name);
		void CreateVobSpacerCameraStartPos();
		bool CheckForUniqVobs(CString className);
		void OnCreateVob(zCVob * vob, bool select);
		void ToggleInsertBlocked(bool toggle);

		bool selectNextVob = true;
		bool selectNextVobForce = false;
		bool nextInsertBlocked = false;
		bool nextInsertionIsTempPfx = false;
		bool isNextCopyVobInsertNear = false;
		TurnWpMode turnWpMode = TurnWpMode::NONE;
	};

	extern VobCreator vobCreator;
}
