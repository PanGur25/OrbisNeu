// Functions for the interface. Creating and changing of vobs

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_RemoveVob(uint vob) {

			void* ptr = (void*)vob;

			
			if (!IsValidZObject(ptr))
			{
				MessageBox(0, "Bad vob pointer in Extern_RemoveVob!", 0, 0);
				OutFile("Bad vob pointer in Extern_RemoveVob: " + AHEX32((int)ptr), false);
				return;
			}
			


			OutFile("Extern_RemoveVob: " + AHEX32(vob), false);

			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);
			vobRemover.RemoveVob	((zCVob*)vob);
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
		}

		__declspec(dllexport) void Extern_MakeGlobalParent(uint vob) {

			void* ptr = (void*)vob;


			if (!IsValidZObject(ptr))
			{
				MessageBox(0, "Bad vob pointer in Extern_MakeGlobalParent!", 0, 0);
				OutFile("Bad vob pointer in Extern_MakeGlobalParent: " + AHEX32((int)ptr), false);
				return;
			}



			OutFile("Extern_MakeGlobalParent: " + AHEX32(vob), false);
			vobHierarchy.MakeGlobalParent((zCVob*)vob);
		}

		__declspec(dllexport) void Extern_RemoveAsParent(uint vob) {

			void* ptr = (void*)vob;


			if (!IsValidZObject(ptr))
			{
				MessageBox(0, "Bad vob pointer in Extern_RemoveAsParent!", 0, 0);
				OutFile("Bad vob pointer in Extern_RemoveAsParent: " + AHEX32((int)ptr), false);
				return;
			}



			OutFile("Extern_RemoveAsParent: " + AHEX32(vob), false);
			vobHierarchy.Extern_RemoveAsParent((zCVob*)vob);
		}

		__declspec(dllexport) void Extern_CleanGlobalParent() {
			vobHierarchy.CleanGlobalParent();
		}

		__declspec(dllexport) void Extern_ChangeVobParent(uint child, uint parent)
		{

			HandleParentChange((zCVob*)child, (zCVob*)parent);
		}

		__declspec(dllexport) int Extern_CanBeGlobalParent(uint vob) {

			void* ptr = (void*)vob;

			if (!IsValidZObject(ptr))
			{
				return 0;
			}

			zCVob* pVob = (zCVob*)vob;

			if (pVob)
			{
				if (
					pVob->CastTo<zCVobLight>()

					|| dynamic_cast<zCVobWaypoint*>(pVob)
					|| dynamic_cast<oCWaypoint*>(pVob)
					//|| dynamic_cast<zCVobSpot*>(pVob)
					|| dynamic_cast<zCVobStartpoint*>(pVob)
					|| dynamic_cast<oCItem*>(pVob)
					|| dynamic_cast<zCVobLight*>(pVob)
					|| dynamic_cast<zCVobLevelCompo*>(pVob)
					|| dynamic_cast<zCZone*>(pVob)
					|| dynamic_cast<zCVobSound*>(pVob)
					|| dynamic_cast<zCEffect*>(pVob)
					
					|| helperVobs.currentVobRender == pVob
					|| pfxManager.testVob == pVob
					|| pfxEditorVob == pVob
					|| pVob->IsPFX()

					)
				{
					return 0;
				}
			}

			return 1;
		}

		__declspec(dllexport) void Extern_ConnectWP() {

			waynetEditor.ConnectWP();
		}

		__declspec(dllexport) void Extern_DisconnectWP() {

			waynetEditor.DisconnectWP();
		}

		__declspec(dllexport) void Extern_CreateItem() {

			CString name = Stack_PeekString();
			OutFile("Extern_CreateItem: vob " + A name, true);
			vobCreator.CreateItem(name);
		}

		__declspec(dllexport) void Extern_ApplyProps() {

			int posChanged = Stack_PeekInt();

			CString props = Stack_PeekString();
			CString currentName = Stack_PeekString();
			CString visual = Stack_PeekString();

			OutFile("Extern_ApplyProps: vob " + A currentName, true);
			vobProperties.ApplyProps(props, currentName, visual, posChanged);
		}

		// Lines "name=value" for all the selected vobs
		__declspec(dllexport) void Extern_ApplyGroupProps() {

			groupProperties.Apply(std::string(Stack_PeekString()));
		}

		__declspec(dllexport) int Extern_VobNameExist(bool isWaypoint) {

			CString name = Stack_PeekString();

			return CheckVobNameExist(name, isWaypoint);
		}

		__declspec(dllexport) int Extern_CheckUniqueNameExist() {

			CString name = Stack_PeekString();

			return CheckUniqNameExistResult(name);
		}

		__declspec(dllexport) void Extern_CreateWaypoint(bool addToNet, bool autoGenerate) {


			CString name = Stack_PeekString();
			CString vobName = Stack_PeekString();

			waynetEditor.CreateNewWaypointFromNet(name, vobName, addToNet, autoGenerate);
		}

		__declspec(dllexport) void Extern_CreateFreePoint(bool autoGenerate, bool ground) {

			CString className = Stack_PeekString();
			CString vobName = Stack_PeekString();

			vobCreator.CreateNewFreepoint(className, vobName, autoGenerate, ground);
		}

		__declspec(dllexport) void Extern_CreateNewVobVisual(int dyn, int stat) {

			float aniModeStrength = Stack_PeekFloat();
			int aniMode = Stack_PeekInt();
			int isStaticVob = Stack_PeekInt();
			CString name = Stack_PeekString();
			CString vobName = Stack_PeekString();
			CString visual = Stack_PeekString();

			OutFile("Extern_CreateNewVobVisual: vob " + A vobName, true);
			vobCreator.CreateNewVob(name, vobName, visual, dyn, stat, isStaticVob, aniMode, aniModeStrength);
		}

		__declspec(dllexport) float Extern_GetBBox(int mode) {

			return GetBboxValue(mode);
		}

		__declspec(dllexport) void Extern_SetBBox(int x, int y, int z) {

			SetBBoxValue(x, y, z);
		}

		__declspec(dllexport) void Extern_RestorePosition(void* ptr) {

			zCVob* pVob = (zCVob*)ptr;


			if (!IsValidZObject(ptr))
			{
				//MessageBox(0, "Bad vob pointer in Extern_SelectVobSync!", 0, 0);
				OutFile("Bad vob pointer in Extern_RestorePosition: " + AHEX32((int)ptr), false);
				return;
			}

			theApp.restorator.RestoreVobPos(pVob);
		}

		__declspec(dllexport) void Extern_RenderSelectedVob() {

			CString visual = Stack_PeekString();
			AddVobToRender(visual, false);
		}

		__declspec(dllexport) void Extern_KillPreviewItem() {
			AddVobToRender("", true);
		}

		__declspec(dllexport) void Extern_RenderItem() {
			CString visual = Stack_PeekString();
			AddVobToRender(visual, true);
		}

		__declspec(dllexport) void Extern_SaveVobVisualsUnique() {

			CString path = Stack_PeekString();
			
			visualCatalog.GenerateLocationReport(path);
		}

		__declspec(dllexport) int Extern_VisualIsInVDF() {

			CString vdf = Stack_PeekString();
			CString visualName = Stack_PeekString();
			return visualCatalog.IsVisualInVDF(visualName, vdf);
		}

		__declspec(dllexport) int Extern_CanEditBboxCurrentVob() {

			int result = 1;


			if (auto pVob = theApp.GetSelectedVob())
			{
				auto pOcVob = pVob->CastTo<oCVob>();
				auto pWp = pVob->CastTo<zCVobWaypoint>();
				auto pSpot = pVob->CastTo<zCVobSpot>();

				
				if ((pVob->GetVisual() || pOcVob || pSpot || pWp))
				{
					result = 0;
				}
			}
			else
			{
				result = 0;
			}

			return result;
		}

		__declspec(dllexport) void Extern_SaveVobsVisualToFile(uint vob, bool includedChildren)
		{

			CString fileName = Stack_PeekString();

			zCVob* pVob = (zCVob*)vob;

			if (pVob)
			{
				SaveProgMeshToFile(pVob, includedChildren, fileName);
			}
		}

		__declspec(dllexport) void Extern_ToggleVisualVobInfo(bool toggle)
		{
			overlay.showVobVisualInfo = toggle;
		}

		__declspec(dllexport) void Extern_SetRenameOptions(int optType, int startNumber)
		{
			vobSearch.renameOptions.prefixName = Stack_PeekString().ToChar();
			vobSearch.renameOptions.allName = Stack_PeekString().ToChar();

			vobSearch.renameOptions.type = optType;
			vobSearch.renameOptions.startNumber = startNumber;

			//cmd << "optType: " << optType << " startNum: " << startNumber << endl;
		}

		__declspec(dllexport) void Extern_SetVisualVobContainerActive(int active) {

			vobTypeHighlight.vobListVisualActive = active;
		}

		__declspec(dllexport) void Extern_SetVisualVobContainer() {

			CString visualName = Stack_PeekString();

			vobTypeHighlight.vobListVisualStr = visualName.Upper();
		}
	}
}
