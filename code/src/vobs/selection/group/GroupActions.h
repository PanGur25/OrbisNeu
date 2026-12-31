// The menu "Group" and its keys

namespace GOTHIC_ENGINE {

	// The numbers go to the interface
	enum GroupAction
	{
		GROUP_SAME,     // selects everything which looks like the selected vobs
		GROUP_CHILDREN, // selects their children too
		GROUP_HIDE,
		GROUP_SHOW,     // everything hidden is back
		GROUP_ALIGN_X,  // to the place of the active vob. The axes are those of a person, see HumanAxes.h
		GROUP_ALIGN_Y,
		GROUP_ALIGN_Z,
		GROUP_ACTIONS
	};

	void DoGroupAction(GroupAction action);
	void GroupKeys();
}
