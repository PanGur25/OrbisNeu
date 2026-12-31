// The window of properties: what is shown there and what comes back

namespace GOTHIC_ENGINE {

	struct VobProperties
	{
		void SelectObject(zCObject * object, bool clearInput = true, bool isMatrixUpdate = false);
		void SetProperties(zSTRING & propString, zSTRING classNameVob);
		void ApplyProps(char* str, char* name);
		void ApplyProps(CString str, CString nameCurrent, CString visualStr, int posChanged);

		// The text of the properties goes into the vob, everything which depends on it is renewed
		// "showIt": the window follows. Not for a member of a group, the window shows them all together
		void ReadText(zCVob* oldVob, zSTRING propString, zSTRING name, zSTRING visual, int posChanged, bool showIt = true);

		zCObject* current_object = NULL;
		int shows = 0; // how often the window has been filled
	};

	extern VobProperties vobProperties;
}
