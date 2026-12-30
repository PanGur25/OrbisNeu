// Search of vobs by their fields, and what can be done with the found ones: show, convert, replace, remove, rename

namespace GOTHIC_ENGINE {

	class VobSearch
	{
	public:
		zCVob* cur_vob = NULL;
		zCVob* cur_vob_convert = NULL;
		CString searchVobNameGlobal;
		CString replaceZenPath;
		int lastFoundCount = 0; // final found count of the last search (for the UI "vobs to process" report)

		struct
		{
			int type = 1;
			int startNumber = 0;
			zSTRING allName;
			zSTRING prefixName;
		} renameOptions;

		// classes and fields for the interface
		void SelectVob(zCVob* pickedVob);
		void FillVobClass(CString vobClass, bool isNewType = false);
		void GetSubClasses(CString className);

		// what has to be found
		void PrepareSearchEntries(int regExOnFromUI);
		void AddSearchEntry(CString fieldName, CString groupName, TPropEditType type, CString value, TSearchNumberType numberSearchTyp, int checkMoreThanZero);

		// runs the search, returns the number of vobs
		int FillVobClass(bool derived, bool hasChildren, int type, int selectedCount, int onlyVisualOrName, int matchNames, int searchOCItem, int radius);

		void DoConvert(CString prop);

	private:
		bool FastSearchVob_String(SearchVobEntry& entry, std::string value);
		bool FastSearch_CheckIntValue(SearchVobEntry& entry, int& value);
		bool FastSearch_CheckFloatValue(SearchVobEntry& entry, float& value);
		bool HandleVob(zCVob*& vob, int selectedCount, int onlyVisualOrName);
		bool HandleVobByFastMethod(zCVob*& vob, int selectedCount, int fastSearchTypeMask);

		bool HandleConvert(zCVob*& vob);
		void ExchangeConvertVobs(zCVob* vob, zCVob* newVob);

		// actions with the found vobs, they return the number of processed vobs
		int ShowFound(int radius, int searchOCItem);
		int ShowSingleWaypoints(int radius);
		int ConvertFound(int radius, int selectedCount);
		int ReplaceFound(int radius);
		int RemoveFound(int radius);
		int ToggleDynColl(int radius);
		int RenameFound(int radius);
	};

	extern VobSearch vobSearch;
}
