// Functions for the interface. Search and conversion of vobs, lists of vobs

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_GetClassFields(bool isNew) {

			theApp.SearchFillVobClass(Stack_PeekString(), isNew);

		}

		__declspec(dllexport) int Extern_GetSearchFoundCount() {

			// final found count of the last search (resultFound size), used by the
			// UI to report "vobs to process" before the conversion result
			return theApp.search.lastFoundCount;
		}

		__declspec(dllexport) void Extern_ClearConvertTarget() {

			// "Old" radio: the conversion target must be NULL so the search/convert
			// button acts as a plain search (SearchDoConvert exits on NULL target)
			if (theApp.search.cur_vob_convert)
			{
				zRELEASE(theApp.search.cur_vob_convert);
				theApp.search.cur_vob_convert = NULL;
			}
		}

		__declspec(dllexport) void Extern_PrepareSearchEntry(int regExOn) {
			theApp.PrepareSearchEntries(regExOn);
		}

		__declspec(dllexport) void Extern_AddSearchEntry() {
			
			int checkMoreThanZero = Stack_PeekInt();
			TSearchNumberType numberType = (TSearchNumberType)Stack_PeekInt();

			CString value = Stack_PeekString();
			TPropEditType type = (TPropEditType)Stack_PeekInt();

			CString groupName = Stack_PeekString();
			CString fieldName = Stack_PeekString();

			theApp.AddSearchEntry(fieldName, groupName, type, value, numberType, checkMoreThanZero);

		}

		__declspec(dllexport) int Extern_SearchVobs(bool derived, bool hasChildren, int type, int fastSearchTypeMask) {

			int radius = Stack_PeekInt();
			int matchNames = Stack_PeekInt();
			int searchOCItem = Stack_PeekInt();
			int selectedCount = Stack_PeekInt();

			bool debug = false; // debug output to console

			int result = theApp.SearchFillVobClass(derived, hasChildren, type, selectedCount, fastSearchTypeMask, matchNames, searchOCItem, radius);

			if (debug)
				cmd << "[REMOVE] Extern_SearchVobs end, result=" << result << endl;

			return result;

		}

		__declspec(dllexport) void Extern_GetConvertSubClasses() {

			theApp.SearchGetSubClasses(Stack_PeekString());

		}

		__declspec(dllexport) void Extern_AddConvertVob() {

			theApp.SearchDoConvert(Stack_PeekString());

		}

		__declspec(dllexport) void Extern_GetInstanceProps() {

			theApp.GetPFXInstanceProps(Stack_PeekString());
		}

		__declspec(dllexport) void Extern_SetVobListType(int type) {

			theApp.vobListSelectedIndex = type;
		}

		__declspec(dllexport) void Extern_SearchVobList() {
			FindNearestVobs();
		}

		__declspec(dllexport) void Extern_SetSearchVobName()
		{
			CString replaceZenPath = Stack_PeekString();
			CString name = Stack_PeekString();
			
			
			theApp.search.searchVobNameGlobal = name;
			theApp.search.replaceZenPath = replaceZenPath;
			
		}

		__declspec(dllexport) void Extern_SetLocatorItemType()
		{
			int type = Stack_PeekInt();
			theApp.itemsLocator.searchType = type;
		}

		__declspec(dllexport) void Extern_SetVobPickFilter(int index)
		{
			theApp.filterPickVobIndex = index;

			//print.PrintRed(Z theApp.filterPickVobIndex);
		}

		__declspec(dllexport) void Extern_CallFindSuchVisualsDebug(int mode)
		{
			if (mode == 0)
			{
				report.DebugClearVisualsList();
			}
			else
			{
				report.DebugRemoveVisuals();
			}
		}

		__declspec(dllexport) void Extern_CallFindSuchVisualsDebugAdd()
		{
			CString visualName = Stack_PeekString();
			report.DebugAddVisualInList(visualName);
		}
	}
}
