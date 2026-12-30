// Particle effects under the mouse. The engine tests only the box of an effect, and the box goes around all particles: it
// can be as big as a room, so a click on anything inside of it chose the effect. Here an effect is hit only where its
// particles are, or in its middle. What stands in front of the particles goes before the effect.

namespace GOTHIC_ENGINE {

	class EffectPick
	{
	public:
		EffectPick(const zVEC3& origin, const zVEC3& ray);

		static bool IsEffect(zCVob* vob);

		// Does the ray meet the effect itself, and how far from the camera
		bool Meets(zCVob* vob, float& distance) const;

		// True: it is an effect, so the search has to go on behind it. The nearest one which is hit is kept
		bool Take(zCVob* vob);

		// When nothing else is left: the kept effect, or NULL if the thing or the wall which was found is in front of it
		zCVob* GetInFront(const zTTraceRayReport& found) const;

	private:
		zVEC3 origin, direction; // length 1
		zCVob* nearest;
		float nearestDistance;

		bool IsNear(const zVEC3& point, float size, float& distance) const;
	};
}
