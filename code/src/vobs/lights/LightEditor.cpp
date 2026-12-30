// Light presets in the window of the interface

namespace GOTHIC_ENGINE {

	LightEditor lightEditor;

	int LightEditor::GetLightPresetIdx(const char* presetName)
	{
		for (int i = 0; i < zCVobLight::lightPresetList.GetNumInList(); ++i)
		{
			zCVobLightPreset* preset = zCVobLight::lightPresetList[i];

			if (preset->presetName == presetName)
				return i;
		}

		return -1;
	}

	void LightEditor::UpdateLightPresetData(zCVobLightData& lightData)
	{
		lightData.isStatic = Stack_PeekBool();
		lightData.lightQuality = Stack_PeekInt();
		lightData.SetRange(Stack_PeekInt(), TRUE);

		lightData.colorAniList.EmptyList();
		int colorAniListCount = Stack_PeekInt();
		if (colorAniListCount > 0)
		{
			if (colorAniListCount != 1)
			{
				for (int i = 0; i < colorAniListCount; ++i)
					lightData.colorAniList.InsertAtPos(zCOLOR::FromARGB(Stack_PeekInt()), 0);

				lightData.lightColor = lightData.colorAniList[0];
			}
			else
				lightData.lightColor = zCOLOR::FromARGB(Stack_PeekInt());
		}

		lightData.colorAniFPS = Stack_PeekFloat();
		lightData.colorAniSmooth = Stack_PeekBool();

		lightData.rangeAniScaleList.EmptyList();
		int rangeAniScaleListCount = Stack_PeekInt();
		for (int i = 0; i < rangeAniScaleListCount; ++i)
			lightData.rangeAniScaleList.InsertAtPos(Stack_PeekFloat(), 0);

		lightData.rangeAniFPS = Stack_PeekFloat();
		lightData.rangeAniSmooth = Stack_PeekBool();
	}

	void LightEditor::UpdateLightPresetView(zCVobLightData& lightData)
	{
		Stack_PushBool(lightData.rangeAniSmooth);
		Stack_PushFloat(lightData.rangeAniFPS);

		int rangeAniScaleListCount = lightData.rangeAniScaleList.GetNumInList();
		for (int j = rangeAniScaleListCount - 1; j >= 0; --j)
			Stack_PushFloat(lightData.rangeAniScaleList[j]);

		Stack_PushInt(rangeAniScaleListCount);

		Stack_PushBool(lightData.colorAniSmooth);
		Stack_PushFloat(lightData.colorAniFPS);

		int colorAniListCount = lightData.colorAniList.GetNumInList();
		if (colorAniListCount != 0)
		{
			for (int j = colorAniListCount - 1; j >= 0; --j)
				Stack_PushInt(lightData.colorAniList[j].GetARGBDword());

			Stack_PushInt(colorAniListCount);
		}
		else
		{
			Stack_PushInt(lightData.lightColor.GetARGBDword());
			Stack_PushInt(1);
		}

		Stack_PushInt(lightData.rangeBackup);
		Stack_PushInt(lightData.lightQuality);
		Stack_PushBool(lightData.isStatic);

		(callVoidFunc)GetProcAddress(theApp.module, "UpdateLightPresetView")();
	}
}
