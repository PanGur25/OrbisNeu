// Functions for the interface. Search and conversion of vobs, lists of vobs

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_GetClassFields(bool isNew) {

			vobSearch.FillVobClass(Stack_PeekString(), isNew);

		}

		__declspec(dllexport) int Extern_GetSearchFoundCount() {

			// final found count of the last search (resultFound size), used by the
			// UI to report "vobs to process" before the conversion result
			return vobSearch.lastFoundCount;
		}

		__declspec(dllexport) void Extern_ClearConvertTarget() {

			// "Old" radio: the conversion target must be NULL so the search/convert
			// button acts as a plain search (SearchDoConvert exits on NULL target)
			if (vobSearch.cur_vob_convert)
			{
				zRELEASE(vobSearch.cur_vob_convert);
				vobSearch.cur_vob_convert = NULL;
			}
		}

		__declspec(dllexport) void Extern_PrepareSearchEntry(int regExOn) {
			vobSearch.PrepareSearchEntries(regExOn);
		}

		__declspec(dllexport) void Extern_AddSearchEntry() {
			
			int checkMoreThanZero = Stack_PeekInt();
			TSearchNumberType numberType = (TSearchNumberType)Stack_PeekInt();

			CString value = Stack_PeekString();
			TPropEditType type = (TPropEditType)Stack_PeekInt();

			CString groupName = Stack_PeekString();
			CString fieldName = Stack_PeekString();

			vobSearch.AddSearchEntry(fieldName, groupName, type, value, numberType, checkMoreThanZero);

		}

		__declspec(dllexport) int Extern_SearchVobs(bool derived, bool hasChildren, int type, int fastSearchTypeMask) {

			int radius = Stack_PeekInt();
			int matchNames = Stack_PeekInt();
			int searchOCItem = Stack_PeekInt();
			int selectedCount = Stack_PeekInt();

			bool debug = false; // debug output to console

			int result = vobSearch.FillVobClass(derived, hasChildren, type, selectedCount, fastSearchTypeMask, matchNames, searchOCItem, radius);

			if (debug)
				cmd << "[REMOVE] Extern_SearchVobs end, result=" << result << endl;

			return result;

		}

		__declspec(dllexport) void Extern_GetConvertSubClasses() {

			vobSearch.GetSubClasses(Stack_PeekString());

		}

		__declspec(dllexport) void Extern_AddConvertVob() {

			vobSearch.DoConvert(Stack_PeekString());

		}

		__declspec(dllexport) void Extern_GetInstanceProps() {

			pfxEditor.GetPFXInstanceProps(Stack_PeekString());
		}

		__declspec(dllexport) void Extern_SetVobListType(int type) {

			vobTypeHighlight.vobListSelectedIndex = type;
		}

		__declspec(dllexport) void Extern_SearchVobList() {
			FindNearestVobs();
		}

		__declspec(dllexport) void Extern_SetSearchVobName()
		{
			CString replaceZenPath = Stack_PeekString();
			CString name = Stack_PeekString();
			
			
			vobSearch.searchVobNameGlobal = name;
			vobSearch.replaceZenPath = replaceZenPath;
			
		}

		__declspec(dllexport) void Extern_SetLocatorItemType()
		{
			int type = Stack_PeekInt();
			theApp.itemsLocator.searchType = type;
		}

		__declspec(dllexport) void Extern_SetVobPickFilter(int index)
		{
			picking.filterPickVobIndex = index;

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
