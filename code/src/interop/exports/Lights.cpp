// Functions for the interface. Light presets

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_Light_AddPreset()
		{
			CString presetName = Stack_PeekString();

			zCVobLightPreset* preset = zNEW(zCVobLightPreset);

			preset->presetName = presetName.ToChar();
			theApp.UpdateLightPresetData(preset->lightData);

			zCVobLight::lightPresetList.Insert(preset);
		}

		__declspec(dllexport) void Extern_Light_DeletePreset()
		{
			CString presetName = Stack_PeekString();

			int idx = theApp.GetLightPresetIdx(presetName);
			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);

			zRELEASE(preset);
			zCVobLight::lightPresetList.RemoveIndex(idx);
		}

		__declspec(dllexport) void Extern_Light_SavePresets()
		{
			zCVobLight::SaveLightPresets();
		}

		__declspec(dllexport) void Extern_Light_UpdatePresetName()
		{
			CString currentPresetName = Stack_PeekString();
			CString newPresetName = Stack_PeekString();

			int idx = theApp.GetLightPresetIdx(currentPresetName);

			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);
			preset->presetName = newPresetName.ToChar();
		}

		_declspec(dllexport) void Extern_Light_ApplyPresetOnLightVobs()
		{
			CString presetName = Stack_PeekString();

			zCArray<zCVob*> lightVobs;
			ogame->GetGameWorld()->SearchVobListByClass(zCVobLight::classDef, lightVobs, nullptr);

			for (int i = 0; i < lightVobs.GetNumInList(); i++)
			{
				zCVobLight* lightVob = dynamic_cast<zCVobLight*>(lightVobs[i]);
				if (!lightVob)
					continue;

				if (lightVob->lightPresetInUse != presetName.ToChar())
					continue;

				lightVob->SetByPreset(presetName);
			}
		}

		_declspec(dllexport) int Extern_Light_UpdatePresetFromLightVob()
		{
			if (!theApp.vobLightSelected)
				return false;

			CString presetName = Stack_PeekString();
			int idx = theApp.GetLightPresetIdx(presetName);

			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);
			preset->lightData = theApp.vobLightSelected->lightData;

			theApp.UpdateLightPresetView(preset->lightData);

			return true;
		}

		_declspec(dllexport) void Extern_Light_UsePresetOnLightVob()
		{
			if (!theApp.vobLightSelected)
				return;

			CString presetName = Stack_PeekString();
			theApp.vobLightSelected->SetByPreset(presetName);

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(theApp.vobLightSelected);
			zSTRING arcString;
			arch->GetBufferString(arcString);

			theApp.SetProperties(arcString, "zCVobLight");
		}

		__declspec(dllexport) void Extern_Light_QueryPresetData()
		{
			CString presetName = Stack_PeekString();
			int idx = theApp.GetLightPresetIdx(presetName);

			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);

			if (!preset)
			{
				print.PrintRed("No light preset found with name: " + presetName);
				return;
			}

			theApp.UpdateLightPresetView(preset->lightData);
		}

		__declspec(dllexport) void Extern_Light_CreateVob()
		{
			CString vobName = Stack_PeekString();
			CString presetName = Stack_PeekString();
			OutFile("Extern_Light_CreateVob: vob " + A vobName, true);
			theApp.CreateLightVob(vobName, presetName);
		}

		__declspec(dllexport) int Extern_Light_ApplyChanges()
		{
			CString presetName = Stack_PeekString();
			const char* newVobName = Stack_PeekString();

			if (theApp.vobLightSelected)
			{
				theApp.vobLightSelected->objectName = newVobName;
				theApp.UpdateLightPresetData(theApp.vobLightSelected->lightData);

				zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

				arch->SetStringEOL(zSTRING("\n"));
				arch->WriteObject(theApp.vobLightSelected);
				zSTRING arcString;
				arch->GetBufferString(arcString);

				theApp.SetProperties(arcString, "zCVobLight");

				return false;
			}

			if (presetName == "")
				return false;

			int idx = theApp.GetLightPresetIdx(presetName);
			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);

			theApp.UpdateLightPresetData(preset->lightData);

			return true;
		}

		// Applies the data currently pushed by the C# Light preset editor.
		// This intentionally ignores vobLightSelected: preset edits must work
		// even while a light vob is selected in the world.
		__declspec(dllexport) int Extern_Light_ApplyPresetChanges()
		{
			CString presetName = Stack_PeekString();
			if (presetName == "")
				return false;

			int idx = theApp.GetLightPresetIdx(presetName);
			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);
			if (!preset)
				return false;

			cmd << "Preset update: " << presetName << endl;

			theApp.UpdateLightPresetData(preset->lightData);
			return true;
		}

		__declspec(dllexport) void Extern_Light_DynamicCompile(bool toggle)
		{
			theApp.dynLightCompile = toggle;

			if (theApp.dynLightCompile && theApp.vobLightSelected)
			{
				theApp.DoCompileLight(1, 15);
				PlaySoundGame(ToStr "CS_IAI_ME_ME");
			}
		}
	}
}
