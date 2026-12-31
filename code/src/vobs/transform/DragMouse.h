// The mouse while a vob is being moved or turned with it, as in Blender: at the edge of the scene the cursor
// comes out on the opposite side, and the vob does not notice it. Moving is led not by the cursor but by a
// point which only adds up the way of the mouse, so it may be far outside the screen.
// Turning goes around the vob, there the place counts and not the way: it is led by the cursor which one sees.

namespace GOTHIC_ENGINE {

	const float SLOW_MOVE = 0.05f; // speed with Shift
	const float SLOW_TURN = 0.1f;

	class DragMouse
	{
	public:
		float x, y;         // pixels of the scene
		float seenX, seenY; // the cursor itself, never slowed down
		float jumpX, jumpY; // how far it has jumped in this frame to the opposite side

		DragMouse() : x(0.0f), y(0.0f), seenX(0.0f), seenY(0.0f), jumpX(0.0f), jumpY(0.0f) { cursor.x = cursor.y = 0; }

		void Start();              // the point is where the cursor is
		void Update(float speed);  // once in a frame
		bool HasJumped() const { return jumpX != 0.0f || jumpY != 0.0f; }
		void Pause();              // another window is active: this way of the mouse does not count

	private:
		POINT cursor; // in the last frame

		void CrossEdge(float scaleX, float scaleY);
	};

	bool SlowKeyHeld();
}
