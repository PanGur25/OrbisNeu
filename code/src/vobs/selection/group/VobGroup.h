// Several selected vobs. One of them is the active one, theApp.pickedVob: the windows show it, and it is the only selected
// vob if there is no group. Whoever selects another vob ends the group, so the rest of the editor need not know about it.

namespace GOTHIC_ENGINE {

	class VobGroup
	{
	public:
		VobGroup() : lastActive(NULL), changing(false), version(0) {}

		bool IsActive() const { return !members.empty(); } // two vobs or more, the active one is among them
		bool Has(zCVob* vob) const;
		std::vector<zCVob*> GetMembers() const;

		// The members which are not under another member: a parent takes its children with it
		std::vector<zCVob*> GetRoots() const;

		// "active" may be NULL, then the last one becomes it. None or one vob is an ordinary selection
		void Select(const std::vector<zCVob*>& vobs, zCVob* active = NULL);
		void Toggle(zCVob* vob); // into the group or out of it
		void Clear();            // the active vob stays selected

		void OnSelect(zCVob* vob); // the selected vob has been changed
		void Loop();               // forgets what is not in the world any more

		void ShowBoxes(bool show) const; // of all but the active one, which the editor shows itself

		int GetVersion() const { return version; } // another number: other members

	private:
		std::vector<KeptVob> members;
		zCVob* lastActive; // only compared, never used
		bool changing;
		int version;
	};

	extern VobGroup vobGroup;
}
