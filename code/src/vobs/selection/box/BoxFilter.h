// Which vobs the selection box takes. Every kind has its own switch in the settings

namespace GOTHIC_ENGINE {

	class BoxFilter
	{
	public:
		BoxFilter(); // reads the settings

		bool Matches(zCVob* vob) const;

	private:
		std::vector<bool> takes; // as the kinds go in BoxFilter.cpp
		bool hidden;
		bool marks;

		bool IsSeen(zCVob* vob) const;
	};

	// It belongs to the world and may be changed: no helper of the editor, no camera, no level itself
	bool IsForGroup(zCVob* vob);
}
