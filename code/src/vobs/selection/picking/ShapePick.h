// Vobs with a model under the mouse: they are hit where something of them is really drawn. The engine itself is less exact.
// It knows only boxes of animated models with a skin and of sprites, a click goes through materials without collision
// (leaves, grass) and does not go through the holes of a texture.

namespace GOTHIC_ENGINE {

	class ShapePick
	{
	public:
		ShapePick(const zVEC3& origin, const zVEC3& ray);

		// Is it chosen here? The search of the engine leaves such ones out
		static bool IsMine(zCVob* vob);

		// Does the engine know only a box of it?
		static bool IsLoose(zCVob* vob);

		// Does the ray meet the vob itself
		bool Meets(zCVob* vob, float& part) const;

		// Looks at all such vobs of the world and keeps the nearest one which is hit
		void Find();

		// The search of the engine has hit it. It counts the holes of a texture as a part of the vob
		void Remember(const zTTraceRayReport& hit);

		// When nothing else is left: the kept vob becomes the found one, unless the thing or the wall which was found is in
		// front of it. The mouse in a wide gap between leaves: a thing which is seen there is taken, but not the ground, the sky or a rock
		void PutInFront(zTTraceRayReport& found) const;

	private:
		// A rock or a wall behind the remembered vob, or something far away: for a person it is the same as the ground
		bool IsBackground(const zTTraceRayReport& hit) const;

		// Is there something of it on several sides of the mouse, a few pixels away? Then the gap is too narrow to be meant
		bool IsAround(zCVob* vob) const;
		float GetDistance(const zTTraceRayReport& hit) const;

		zVEC3 origin, ray;
		zCVob* nearest;
		float nearestPart; // of the ray
		zTTraceRayReport remembered;
	};
}
