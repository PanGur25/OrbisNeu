// Supported with union (c) 2020 Union team
// Union HEADER file

namespace GOTHIC_ENGINE {
	// Add your code here . . .

	enum KeyMod
	{
		LControl = 2 << 0,
		Alt = 2 << 1,
		LShift = 2 << 2,
		RShift = 2 << 3,
		RAlt = 2 << 4,
		RCtrl = 2 << 5
	};

	class KeyEntry
	{
	public:
		int keyCode;
		int modifier;
	};

	class KeysManager
	{
	public:


		bool KeyPressed(CString keyType, bool clearKey = false, bool ignoreModifiers = false);

		// Moving and turning of the vob: the key or the second one, with any modifiers
		bool VobKeyHeld(CString key);

		int GetCode(const CString& key); // the place of the key on the keyboard, 0 if there is none

		// Every frame, right after the keyboard is read and before the commands of the windows
		void ReadWindowCommands();

		void InitValues();

		void UpdateKey(CString keyType, int code, int mod);

		CString GetIniValue(CString key);

		void ResetDefault();

		void UseSet(KeySet set); // over the keys of the user

	private:

		int commandKey = 0; // the letter of such a command: it moves nothing until it is released

		int GetHeldCommand();
		bool IsMoveKeyHeld(const CString& key);
	};
}