// Waypoints: creation and the ways between them

namespace GOTHIC_ENGINE {

	class WaynetEditor
	{
	public:
		zCVob* pickedWaypoint = NULL;
		zCVob* pickedWaypoint2nd = NULL;
		zCVob* selectedWaypointForNet = NULL;
		bool selectedWpForCreateIsBlocked = false;

		void ToggleWP();
		void ConnectWP();
		void DisconnectWP();

		void CreateNewWaypoint(zCVob* newvob, bool addToNet);
		void CreateNewWaypointFromButtonClick();
		void CreateNewWaypointFromNet(CString classNamePtr, CString vobNamePtr, bool addToNet, bool autoGenerate);
	};

	extern WaynetEditor waynetEditor;
}
