// Functions for the interface. Loading, saving, compiling and look of the world

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_LoadWorld() {


			CString path = Stack_PeekString().Upper();
			int type = Stack_PeekInt();

			worldFiles.LoadWorld(path, type);

		}

		__declspec(dllexport) int Extern_HasUnsavedChanges() {
			return worldChanges.AreMade();
		}

		// The file which has been opened or saved last. Empty: the world has no file
		__declspec(dllexport) void Extern_GetOpenedWorld() {
			Stack_PushString(worldFiles.openedWorld);
		}

		__declspec(dllexport) void Extern_LoadMesh() {
			CString path = Stack_PeekString().Upper();
			worldFiles.LoadMesh(path);
			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_MergeMesh() {
			CString path = Stack_PeekString().Upper();
			worldFiles.MergeMesh(path);
			//PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_MergeZen() {
			CString path = Stack_PeekString().Upper();
			worldFiles.MergeZen(path);
			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_SaveWorld(int type) {

			int polysSort = Stack_PeekInt();

			CString path = Stack_PeekString().Upper();
			worldFiles.SaveWorld(path, type, polysSort);
			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		// Without the geometry. It is a copy for other programs: the open world stays the one Ctrl+S saves
		__declspec(dllexport) void Extern_SaveWorldCopy() {

			const CString opened = worldFiles.openedWorld;

			Extern_SaveWorld(SAVE_ZEN_UC);
			if (!opened.IsEmpty()) worldFiles.openedWorld = opened;
		}

		__declspec(dllexport) void Extern_SaveMesh() {
			CString path = Stack_PeekString().Upper();

			worldFiles.ExportWorldMesh(path);
			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_SaveVobTree() {
			CString path = Stack_PeekString().Upper();
			worldFiles.SaveVobTree(path);
		}

		__declspec(dllexport) void Extern_OpenVobTree(bool globalInsert, bool insertNearCamera) {
			CString path = Stack_PeekString().Upper();
			worldFiles.OpenVobTree(path, globalInsert, insertNearCamera);
		}

		__declspec(dllexport) int Extern_IsWorldLoaded() {

			return theApp.IsAWorldLoaded();
		}

		__declspec(dllexport) int Extern_IsWorldCompiled() {

			return (ogame->GetWorld() && ogame->GetWorld()->IsCompiled());
		}

		__declspec(dllexport) void Extern_CompileWorld(int mode) {
			worldCompiler.DoCompileWorld(mode);

			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_ComplileLight(int mode, int radius) {
			worldCompiler.DoCompileLight(mode, radius);

			PlaySoundGame(ToStr "CS_IAI_ME_ME");
		}

		__declspec(dllexport) void Extern_AnalyseWaynet()
		{
			CString wayNetMsg = OnWorldAnalysewaynet();

			Stack_PushString(wayNetMsg);
		}

		__declspec(dllexport) void Extern_ResetWorld() {
			theApp.Reset();
		}

		__declspec(dllexport) void Extern_SetTime(int hour, int min) {
			SetTime(hour, min);
		}

		__declspec(dllexport) void Extern_FreezeTime(int enabled) {

			theApp.SetHoldTime(enabled);
		}

		__declspec(dllexport) void Extern_SetRenderMode(int mode) {

			if (mode == 0) {
				zrenderer->SetPolyDrawMode(zRND_DRAW_MATERIAL);
			}
			else
			if (mode == 1) {
				zrenderer->SetPolyDrawMode(zRND_DRAW_MATERIAL_WIRE);
			}
			else
			if (mode == 2) {
				zrenderer->SetPolyDrawMode(zRND_DRAW_FLAT);
			}
			else
			if (mode == 3) {
				zrenderer->SetPolyDrawMode(zRND_DRAW_WIRE);
			}
		}

		__declspec(dllexport) int Extern_GetPolysCount() {

			int result = 0;

			if (ogame && ogame->GetWorld() && ogame->GetWorld()->IsCompiled())
			{
				result = ogame->GetWorld()->bspTree.numPolys;
			}

			return result;
		}

		__declspec(dllexport) void Extern_ToggleNoGrass() {

			theApp.ToggleNoGrass();
		}

		__declspec(dllexport) int Extern_GetOption_CanCompileWorldAgain()
		{
			return theApp.options.GetIntVal("canCompileWorldAgain");
		}

		__declspec(dllexport) void Extern_ChangeRain(int type)
		{
			SpacerRainType rainType = (SpacerRainType)type;

			if (theApp.IsAWorldLoaded())
			{

				zCSkyControler_Outdoor* skyCtrl = dynamic_cast<zCSkyControler_Outdoor*>(ogame->GetWorld()->GetActiveSkyControler());

				if (!skyCtrl) return;

				switch (rainType)
				{
				case SpacerRainType::SPACER_RAIN_TYPE_STOP: {
					
					skyCtrl->rainFX.timeStopRain = skyCtrl->masterTime;
#if ENGINE == Engine_G2A
					skyCtrl->m_bDontRain = TRUE;
#endif				
				}; break;

				case SpacerRainType::SPACER_RAIN_TYPE_SMOOTH: {

#if ENGINE == Engine_G2A
						skyCtrl->SetWeatherType(zTWEATHER_RAIN);
						skyCtrl->m_bDontRain = FALSE;
#endif
						
						zREAL weight = 0.0f;
						skyCtrl->SetRainFXWeight(weight, 0.1F);
					
				}; break;


				case SpacerRainType::SPACER_RAIN_TYPE_FULL: {

#if ENGINE == Engine_G2A
						skyCtrl->SetWeatherType(zTWEATHER_RAIN);
						skyCtrl->m_bDontRain = FALSE;
#endif
						zREAL weight = 0.5f;
						
						skyCtrl->SetRainFXWeight(weight, 0.1F);
				}; break;

				}
			}
		}
	}
}
