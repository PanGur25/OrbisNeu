// Keys which the user goes on holding while something else happens, for example Shift during several clicks.
// The engine is told only once that a key goes down. When it forgets its keys, a held one would have to be pressed anew.

namespace GOTHIC_ENGINE {

	class HeldKeys
	{
	public:
		// Every frame of the editor: Shift, Ctrl and Alt are as they are on the keyboard
		void ReadModifiers();

		// Forgets the keyboard, but not the modifiers and the keys which move the camera or the vob
		void ClearOthers();
	};

	extern HeldKeys heldKeys;
}
