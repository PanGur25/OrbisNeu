// The size which a vob keeps by itself: of a decal, of the range of a light or a sound, of the box of a zone or a trigger.
// Models have none. The engine would draw one with a scaled matrix, but its collision turns the matrix back as if there was
// no scale: the body of an enlarged model would become smaller and lie in another place.

namespace GOTHIC_ENGINE {

	class VobSize
	{
	public:
		VobSize() : kind(SIZE_NONE), radius(0.0f), empty(false) {}

		// False: the vob has no size of its own
		bool Read(zCVob* vob);

		// "factor" belongs to the size at the moment of Read. Without axes only its first number counts
		void Apply(zCVob* vob, const zVEC3& factor) const;

		bool HasAxis(int axis) const { return kind == SIZE_BOX || kind == SIZE_DECAL && axis != VZ; }
		bool IsLocal() const { return kind == SIZE_DECAL; }

		// How many sizes can be given one by one: 1, a decal 2, a box 3
		int GetCount() const { return kind == SIZE_BOX ? 3 : kind == SIZE_DECAL ? 2 : 1; }

		// The size of the moment of Read again
		void Restore(zCVob* vob) const;

		// For the label, in the units of the engine
		zVEC3 Get(const zVEC3& factor) const;

	private:
		enum Kind
		{
			SIZE_NONE,
			SIZE_DECAL,
			SIZE_LIGHT,
			SIZE_SOUND,
			SIZE_BOX
		};

		Kind kind;
		float radius;  // a light, a sound
		zVEC3 sides;   // a decal, a box
		zVEC3 center;  // a box
		bool empty;    // a box which had no sides, it gets the smallest ones

		static Kind GetKind(zCVob* vob);
	};
}
