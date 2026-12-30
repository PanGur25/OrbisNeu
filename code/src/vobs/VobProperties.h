// The window of properties: what is shown there and what comes back

namespace GOTHIC_ENGINE {

	struct VobProperties
	{
		void SelectObject(zCObject * object, bool clearInput = true, bool isMatrixUpdate = false);
		void SetProperties(zSTRING & propString, zSTRING classNameVob);
		void ApplyProps(char* str, char* name);
		void ApplyProps(CString str, CString nameCurrent, CString visualStr, int posChanged);

		zCObject* current_object = NULL;
	};

	extern VobProperties vobProperties;
}
