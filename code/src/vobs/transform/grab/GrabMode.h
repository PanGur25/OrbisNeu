// Moving, turning and scaling the selected vob or the group with the mouse after a key, as in Blender:
//   G               the vob follows the mouse
//   R               the vob turns after the mouse; a zone or a trigger only by right angles
//   S               the size, only of the vobs which have one, see scale\VobSize.h
//                   Around the vob the cursor leads, also after it has come out on the other side of the scene
//   X, Y, Z         along or around one axis; the same key again: the axis of the vob, once more: no axis
//   Shift + X, Y, Z only the other two axes
//   Shift + S       after G: the vob sticks with its bottom to the surface under the mouse and turns with it.
//                   The axes and the surface switch each other off
//   Shift           slowly
//   a number        exactly so far, see GrabNumber.h
//   left button, Enter    keep the new place
//   right button, Esc     return the vob
// The keys can be changed in the settings, these are the defaults of the alternative control: app\settings\KeySets.h.
// X, Y and Z are the axes of a person, Z looks up: core\axes\HumanAxes.h. Everything inside counts in the axes of the engine.

namespace GOTHIC_ENGINE {

	enum GrabAction
	{
		GRAB_MOVE,
		GRAB_TURN,
		GRAB_SCALE
	};

	enum GrabLimit
	{
		GRAB_FREE,  // parallel to the screen
		GRAB_AXIS,  // along or around the axis
		GRAB_PLANE  // everything but the axis
	};

	struct GrabRay
	{
		zVEC3 origin;
		zVEC3 dir; // length 1
	};

	class GrabMode
	{
	public:
		GrabMode();

		// Runs in every frame. True while the mode is on: other keys and the mouse buttons must not work
		bool Loop();
		void Render();
		bool IsActive() const { return vob != NULL; }

		// As if the key had been pressed, for the selected vob
		void Start(GrabAction newAction);

	private:
		zCVob* vob;           // NULL: the mode is off
		zMAT4 startTrafo;
		zMAT4 lastTrafo;
		zVEC3 grip;           // what the mouse holds: the start, or a place in sight if the start is not
		GrabAction action;
		float startBottom;    // from the lowest point of the vob to its position at the start
		zVEC2 startMouse;
		DragMouse mouse;
		GrabLimit limit;
		int axis;             // VX, VY or VZ
		bool localAxes;
		bool snap;
		bool waitRelease;     // the button which has ended the mode is still held
		float angle;          // turning: radians since the start
		float lastDirection;  // turning: from the vob to the cursor in the last frame
		bool directionKnown;
		GrabNumber number;    // typed instead of the mouse
		VobSize size;         // scaling: at the start
		GroupMove move;       // the vob or the group
		std::vector<std::pair<KeptVob, VobSize>> sizes; // of all which have one, "size" belongs to the first
		zVEC3 factor;         // scaling: now
		bool byQuarters;      // turning: only the sides of a box change their places, see VobSize.h
		int quarters;

		void TryStart();
		bool ReadAction(GrabAction& newAction) const;
		void Begin(GrabAction newAction);
		void Finish(bool keep);
		void Return();
		void ReadKeys();
		int NumberCount() const;
		int NumberAxis(int index) const;
		void SetLimit(GrabLimit newLimit, int newAxis);
		void Move();
		void Apply(const zMAT4& trafo);

		// GrabMath.cpp
		zVEC3 Axis(int index) const;
		zVEC3 FindGrip() const;
		bool PointUnderMouse(const GrabRay& ray, zVEC3& point) const;
		bool Offset(const GrabRay& now, zVEC3& offset) const;

		// GrabTurn.cpp
		void Turn();
		void TurnBox();
		void FollowAngle();
		zVEC3 TurnAround() const;
		float TurnAngle() const;
		void RollAngles(int& sideAxis, int& tiltAxis, float& side, float& tilt) const;

		// GrabScale.cpp
		bool ReadSizes();
		void RestoreSizes() const;
		float MouseFactor() const;
		void Scale();

		// GrabSnap.cpp
		bool TraceSurface(const GrabRay& ray, zVEC3& point, zVEC3& normal) const;
		bool CanTurn() const;
		zMAT4 PlaceOnSurface(const zVEC3& point, const zVEC3& normal) const;
		bool Snap(const GrabRay& now, zMAT4& trafo) const;

		// GrabDraw.cpp
		void DrawAxis(int index) const;
		void DrawOffset() const;
		void DrawAngle() const;
		void DrawSize() const;
		void DrawNumbers() const;
		void DrawLabel(char* text) const;

		// TurnDraw.cpp
		void DrawTurn() const;
	};

	GrabMode Grab;
}
