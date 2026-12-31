// The window of properties while a group is selected: it shows what all the members have, and what is changed there goes into
// each of them. The rest of every vob stays its own.

namespace GOTHIC_ENGINE {

	class GroupProperties
	{
	public:
		GroupProperties() : shown(false), version(0), shows(0) {}

		void Loop(); // tells the window about a new group

		// Lines "name=value", only what the user has changed
		void Apply(const std::string& changes);

	private:
		bool shown;
		int version; // of the group which is shown
		int shows;   // VobProperties::shows: the window has been filled anew since then

		void Show();
	};

	extern GroupProperties groupProperties;
}
