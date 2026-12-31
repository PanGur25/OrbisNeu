// The axes as a person sees them: Z looks up, as in Blender and 3ds Max. The engine calls this axis Y and the one along the
// ground Z. Only names, order, signs and colours are changed here. The numbers of the engine, the world and its files stay.
//
//            engine    person
//   right    X         X
//   up       Y         Z
//   ahead    Z         Y
//
// Two axes change their places, so a turn changes its sign: from above a positive one goes counterclockwise.

namespace GOTHIC_ENGINE {

	namespace HumanAxes
	{
		// 0, 1, 2 are X, Y, Z. The same exchange leads there and back
		inline int ToEngine(int human) { return human == 0 ? VX : human == 1 ? VZ : VY; }
		inline int FromEngine(int axis) { return ToEngine(axis); }

		inline char Letter(int axis) { return (char)('X' + FromEngine(axis)); }

		// An angle around one of the axes, there and back
		inline float Turn(float angle) { return -angle; }

		// The label of the gizmo, "Y +10.00  Z -5.00" or "Y +30.0" with the sign of a degree, in the words of a person
		std::string Label(const char* gizmoText);

		// X red, Y green, Z blue: the colours of the gizmo belong to the axes of the engine
		void PaintGizmo(winzigizmo_style& style);
		zCOLOR LineColor(int axis); // of the lines which stand on a vob
	}
}
