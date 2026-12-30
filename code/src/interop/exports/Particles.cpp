// Functions for the interface. Particle effects and their editor

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_CreatePFX() {

			CString name = Stack_PeekString();
			OutFile("Extern_CreatePFX: vob " + A name, true);
			vobCreator.CreatePFX(name);
		}

		__declspec(dllexport) void Extern_RenderPFX() {
			CString visual = Stack_PeekString();
			pfxManager.RenderPFX(visual);
		}

		__declspec(dllexport) void Extern_KillPFX() {
			pfxManager.RemovePFX();
		}

		__declspec(dllexport) void Extern_GetAllPfx() {

			pfxEditor.GetAllPfx();
		}

		__declspec(dllexport) void Extern_UpdatePFXField() {

			pfxEditor.UpdatePFXField();
		}

		__declspec(dllexport) void Extern_PlacePfxNearCam()
		{
			PlaceNearCamera_PFXEditor();
			print.PrintRed(GetLang("PFX_EDITOR_SET_NEAR_CAMERA_DONE"));
		}

		__declspec(dllexport) void Extern_PfxEditorStopEffect()
		{
			PfxEditorStopEffect();
		}

		__declspec(dllexport) void Extern_PfxEditorApplyOnMesh()
		{
			PfxEditorApplyOnMesh();
		}

		__declspec(dllexport) void Extern_SetPFXMotionType(int type)
		{
			SetMotionTypePFX(type);
		}

		__declspec(dllexport) int Extern_PFX_NameExists()
		{
			CString pfxName = Stack_PeekString();

			zSTRING name = pfxName;

			int size = zCParticleFX::s_emitterPresetList.GetNumInList();

			for (int i = 0; i < size; i++)
			{
				if (auto pfx = zCParticleFX::s_emitterPresetList.GetSafe(i))
				{
					if (pfx->particleFXName == name)
					{
						return TRUE;
					}
				}
			}

			return FALSE;

		}

		// future code
		__declspec(dllexport) void Extern_CreateNewPFX_Clean()
		{
			static auto addPFXNew = (callVoidFunc)GetProcAddress(theApp.module, "AddPacticleToListNew");

			CString pfxName = Stack_PeekString();
			zSTRING name = pfxName;

			zCParticleEmitter* emitter = zNEW(zCParticleEmitter);

			//parserParticleFX->CreateInstance(name, emitter);
			
			emitter->particleFXName = name;

			zCParticleFX::s_emitterPresetList.Insert(emitter);

			zCParticleFX::s_emitterPresetList.QuickSort();

			//zCParticleFX::ParseParticleFXScript();


			zCParticleFX::s_pfxParser->SaveInstance(name, zCParticleFX::SearchParticleEmitter(name));

			zCParticleFX::ParseParticleFXScript();

			
			/*
			Stack_PushString(name);
			addPFXNew();
			*/
		}
	}
}
