// Vobs which are put out of sight for a while, to get at what is behind them. The vobs themselves are not changed: they are
// invisible only while the picture is being made, so neither the file of the world nor undo ever knows about it.

namespace GOTHIC_ENGINE {

	class VobHiding
	{
	public:
		VobHiding() : applied(false) {}

		void Hide(const std::vector<zCVob*>& vobs); // with their children
		int ShowAll();                              // how many there were
		void Clear();                               // another world

		bool IsHidden(zCVob* vob) const { return !known.empty() && known.count(vob) != 0; }
		void AddTo(zCArray<zCVob*>& ignored) const; // for the rays of the mouse

		void Apply(bool hide); // around the drawing
		void Loop();           // forgets what is not in the world any more

		// The work of the editor in the middle of the drawing sees the vobs as they are
		struct Pause
		{
			Pause();
			~Pause();
			const bool wasApplied;
		};

	private:
		struct Entry
		{
			KeptVob vob;
			bool shown;
		};

		std::vector<Entry> hidden;
		std::unordered_set<zCVob*> known;
		bool applied;

		void Add(zCVob* vob);
	};

	extern VobHiding vobHiding;
}
