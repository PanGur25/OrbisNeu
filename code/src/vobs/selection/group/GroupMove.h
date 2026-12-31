// Moves and turns the selected vob, or the whole group as one thing around its middle. The places are always counted from
// the start and not from the last frame, so nothing drifts apart.

namespace GOTHIC_ENGINE {

	class GroupMove
	{
	public:
		void Begin(); // remembers where everything is now
		void End() { parts.clear(); }

		// The place of the vob; of a group its middle, turned as the active vob
		static zMAT4 GetPivot();
		const zMAT4& GetStart() const { return start; }

		// "pivot": where it is to be instead of GetStart()
		void Apply(const zMAT4& pivot) const;

		// Everything goes to the place of this vob along one axis
		void PutInLine(int axis, zCVob* leader) const;

		bool Has(zCVob* vob) const; // or a child of it
		float GetBottom() const;    // from the lowest point to the pivot

	private:
		struct Part
		{
			KeptVob vob;
			zMAT4 trafo;
			bool turns;                                  // the box of a zone or a trigger can't be turned, only its place
			std::vector<zCMover::zTMov_Keyframe> keys;   // the way of a mover goes with it
		};

		std::vector<Part> parts;
		zMAT4 start;
		bool isGroup;

		static void ApplyKeys(const Part& part, const zVEC3* turn, const zVEC3& from, const zVEC3& to);
	};

	// The keys which move and turn, for one vob or for the group
	void MoveWithKeys();
}
