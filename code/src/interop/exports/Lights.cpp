// Functions for the interface. Light presets

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_Light_AddPreset()
		{
			CString presetName = Stack_PeekString();

			zCVobLightPreset* preset = zNEW(zCVobLightPreset);

			preset->presetName = presetName.ToChar();
			lightEditor.UpdateLightPresetData(preset->lightData);

			zCVobLight::lightPresetList.Insert(preset);
		}

		__declspec(dllexport) void Extern_Light_DeletePreset()
		{
			CString presetName = Stack_PeekString();

			int idx = lightEditor.GetLightPresetIdx(presetName);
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

			int idx = lightEditor.GetLightPresetIdx(currentPresetName);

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

				history.BeforeEdit(lightVob);
				lightVob->SetByPreset(presetName);
			}
		}

		_declspec(dllexport) int Extern_Light_UpdatePresetFromLightVob()
		{
			if (!lightEditor.vobLightSelected)
				return false;

			CString presetName = Stack_PeekString();
			int idx = lightEditor.GetLightPresetIdx(presetName);

			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);
			preset->lightData = lightEditor.vobLightSelected->lightData;

			lightEditor.UpdateLightPresetView(preset->lightData);

			return true;
		}

		_declspec(dllexport) void Extern_Light_UsePresetOnLightVob()
		{
			if (!lightEditor.vobLightSelected)
				return;

			CString presetName = Stack_PeekString();
			history.BeforeEdit(lightEditor.vobLightSelected);
			lightEditor.vobLightSelected->SetByPreset(presetName);

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(lightEditor.vobLightSelected);
			zSTRING arcString;
			arch->GetBufferString(arcString);

			vobProperties.SetProperties(arcString, "zCVobLight");
		}

		__declspec(dllexport) void Extern_Light_QueryPresetData()
		{
			CString presetName = Stack_PeekString();
			int idx = lightEditor.GetLightPresetIdx(presetName);

			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);

			if (!preset)
			{
				print.PrintRed("No light preset found with name: " + presetName);
				return;
			}

			lightEditor.UpdateLightPresetView(preset->lightData);
		}

		__declspec(dllexport) void Extern_Light_CreateVob()
		{
			CString vobName = Stack_PeekString();
			CString presetName = Stack_PeekString();
			OutFile("Extern_Light_CreateVob: vob " + A vobName, true);
			vobCreator.CreateLightVob(vobName, presetName);
		}

		__declspec(dllexport) int Extern_Light_ApplyChanges()
		{
			CString presetName = Stack_PeekString();
			const char* newVobName = Stack_PeekString();

			if (lightEditor.vobLightSelected)
			{
				history.BeforeEdit(lightEditor.vobLightSelected);
				lightEditor.vobLightSelected->objectName = newVobName;
				lightEditor.UpdateLightPresetData(lightEditor.vobLightSelected->lightData);

				zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

				arch->SetStringEOL(zSTRING("\n"));
				arch->WriteObject(lightEditor.vobLightSelected);
				zSTRING arcString;
				arch->GetBufferString(arcString);

				vobProperties.SetProperties(arcString, "zCVobLight");

				return false;
			}

			if (presetName == "")
				return false;

			int idx = lightEditor.GetLightPresetIdx(presetName);
			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);

			lightEditor.UpdateLightPresetData(preset->lightData);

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

			int idx = lightEditor.GetLightPresetIdx(presetName);
			zCVobLightPreset* preset = zCVobLight::lightPresetList.GetSafe(idx);
			if (!preset)
				return false;

			cmd << "Preset update: " << presetName << endl;

			lightEditor.UpdateLightPresetData(preset->lightData);
			return true;
		}

		__declspec(dllexport) void Extern_Light_DynamicCompile(bool toggle)
		{
			worldCompiler.dynLightCompile = toggle;

			if (worldCompiler.dynLightCompile && lightEditor.vobLightSelected)
			{
				worldCompiler.DoCompileLight(1, 15);
				PlaySoundGame(ToStr "CS_IAI_ME_ME");
			}
		}
	}
}
