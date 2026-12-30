// A number typed while a vob is being moved, turned or scaled, as in Blender: G X 150 Enter, R Y -90 Enter.
//   0..9 . ,     the number, also on the numeric keypad
//   -            changes the sign
//   Tab          the next axis, if there are several of them
//   Backspace    removes a character; when nothing is left, the mouse leads the vob again

namespace GOTHIC_ENGINE {

	class GrabNumber
	{
	public:
		GrabNumber() { Clear(); }

		void Clear();
		void ReadKeys(int newCount);  // how many numbers can be typed now
		bool IsActive() const;
		bool IsTyped(int field) const { return text[field].find_first_of("0123456789") != std::string::npos; }
		float Get(int field, float empty) const;
		std::string GetText(int field) const; // with a mark at the place of typing

	private:
		static const int FIELDS = 3;

		std::string text[FIELDS]; // without the sign
		bool minus[FIELDS];
		int field;
		int count;
	};
}
