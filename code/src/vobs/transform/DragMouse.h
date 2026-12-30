// The mouse while a vob is being moved or turned with it, as in Blender: at the edge of the scene the cursor
// comes out on the opposite side, and the vob does not notice it. The vob is led not by the cursor but by a
// point which only adds up the way of the mouse, so it may be far outside the screen.

namespace GOTHIC_ENGINE {

	const float SLOW_MOVE = 0.05f; // speed with Shift
	const float SLOW_TURN = 0.1f;

	class DragMouse
	{
	public:
		float x, y; // pixels of the scene

		DragMouse() : x(0.0f), y(0.0f) { cursor.x = cursor.y = 0; }

		void Start();              // the point is where the cursor is
		void Update(float speed);  // once in a frame
		void Pause();              // another window is active: this way of the mouse does not count

	private:
		POINT cursor; // in the last frame

		void CrossEdge();
	};

	bool SlowKeyHeld();
}
