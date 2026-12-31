// The left button in the scene. A click selects one vob as before, now when the button is released. A drag makes a box and
// selects what is in it:
//   nothing held   these vobs instead of the present ones
//   Shift          adds them. A click with Shift adds one vob or takes it out
//   Alt            takes them out
//   Ctrl           also through walls
//   right button, Esc    no box

namespace GOTHIC_ENGINE {

	class SelectBox
	{
	public:
		SelectBox() : state(BOX_OFF) {}

		void Press();
		void Loop();   // once in a frame
		void Render() const;
		void Cancel();
		bool IsDrawn() const { return state == BOX_DRAWN; } // other keys and tools wait

	private:
		enum State
		{
			BOX_OFF,
			BOX_PRESSED, // may still become a click
			BOX_DRAWN,
			BOX_REFUSED  // the button is still held
		};

		State state;
		winzigizmo_vec2 start, now;

		void ReadMouse();
		void Take() const;
		BoxArea GetArea() const;
	};

	extern SelectBox selectBox;
}
