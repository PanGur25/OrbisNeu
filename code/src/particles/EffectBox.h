// The box which is drawn around a selected particle effect. The engine measures it by the particles in the world: those
// which were left behind stretch it when the effect is moved, and every new measuring makes it jump. Here the box goes
// with the effect and takes the size of its particles smoothly. Only the picture: the box of the engine stays as it is.

namespace GOTHIC_ENGINE {

	class EffectBoxes
	{
	public:
		// False: the box does not belong to a selected effect and has to be drawn as it is
		bool Get(const zTBBox3D* drawn, zTBBox3D& smooth);

	private:
		struct Shape
		{
			zCVisual* visual;
			zMAT4 place;       // of the effect in the last frame
			zMAT4 base;        // the turn which "mins" and "maxs" belong to
			zVEC3 mins, maxs;  // from the middle of the effect
			float seen;        // times in ms
			float settled;     // when the particles from the old place are gone
		};

		std::map<zCVob*, Shape> shapes;

		static zCVob* FindEffect(const zTBBox3D* drawn);
		static bool Measure(zCVob* vob, zVEC3& mins, zVEC3& maxs);
		static float GetLongestLife(zCParticleFX* effect);
		static bool TurnsWithVob(zCParticleFX* effect);
		static bool IsSame(const zMAT4& a, const zMAT4& b);
		static void Turn(const zMAT4& from, const zMAT4& to, zVEC3& mins, zVEC3& maxs);
		void ForgetUnseen(float now);
	};

	extern EffectBoxes effectBoxes;
}
