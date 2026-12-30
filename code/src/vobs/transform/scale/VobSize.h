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

		bool HasAxis(int axis) const { return kind == SIZE_BOX || kind == SIZE_SOUND || kind == SIZE_DECAL && axis != VZ; }
		bool IsLocal() const { return kind == SIZE_DECAL; }

		// How many sizes can be given one by one: a light 1, a decal 2, a box or a sound 3
		int GetCount() const { return kind == SIZE_BOX || kind == SIZE_SOUND ? 3 : kind == SIZE_DECAL ? 2 : 1; }

		// The engine knows only the box of a zone or a trigger, and its sides always lie along the axes of the world. So it can
		// turn exactly only by right angles: two of the sides change their places
		bool TurnsByQuarters(zCVob* vob) const;
		void Turn(zCVob* vob, int axis, int quarters) const;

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
		zVEC3 sides;   // a decal, a box, a sound
		zVEC3 center;  // a box, a sound
		bool empty;    // a box which had no sides, it gets the smallest ones

		static Kind GetKind(zCVob* vob);
		static bool IsSame(const zVEC3& factor) { return factor[0] == factor[1] && factor[1] == factor[2]; }
		static void SetBox(zCVob* vob, const zVEC3& center, const zVEC3& sides);
		static void SetSound(zCVobSound* sound, const zVEC3& center, const zVEC3& sides, bool ball);
	};
}
