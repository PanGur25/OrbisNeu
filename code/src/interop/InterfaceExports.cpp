// Functions of the interface library which the editor calls

namespace GOTHIC_ENGINE {

	void InterfaceExports::Load(HMODULE library)
	{
		toggleUIElement = (callInt2Func)GetProcAddress(library, "Export_ToggleUIElement");
		getShaString = (callVoidFunc)GetProcAddress(library, "Export_GetSha256");
		Fill_MatFilter_Filters = (callVoidFunc)GetProcAddress(library, "Fill_MatFilter_Filters");
		Clear_MatFilter_Filters = (callVoidFunc)GetProcAddress(library, "Clear_MatFilter_Filters");
		AddMatByMatFilterName = (callVoidFunc)GetProcAddress(library, "AddMatByMatFilterName");
		MatFilter_SelectFilterByIndex = (callVoidFunc)GetProcAddress(library, "MatFilter_SelectFilterByIndex");
		MatFilter_SelectMaterialByAddr = (callVoidFunc)GetProcAddress(library, "MatFilter_SelectMaterialByAddr");
		MatFilter_ToggleWindow = (callVoidFunc)GetProcAddress(library, "MatFilter_ToggleWindow");
		MatFilter_SetTextureColor = (callVoidFunc)GetProcAddress(library, "MatFilter_SetTextureColor");
		MatFilter_SendTexture = (callVoidFunc)GetProcAddress(library, "MatFilter_SendTexture");
		MatFilter_UpdateTextureSize = (callVoidFunc)GetProcAddress(library, "MatFilter_UpdateTextureSize");
		MatFilter_Clear = (callVoidFunc)GetProcAddress(library, "MatFilter_Clear");
		MatFilter_UpdateTextureBit = (callVoidFunc)GetProcAddress(library, "MatFilter_UpdateTextureBit");
		MatFilter_UpdateTextureAlphaInfo = (callVoidFunc)GetProcAddress(library, "MatFilter_UpdateTextureAlphaInfo");
		MatFilter_OnCreateNewMat = (callVoidFunc)GetProcAddress(library, "MatFilter_OnCreateNewMat");
		MatFilter_AddMatInSearchByName = (callVoidFunc)GetProcAddress(library, "MatFilter_AddMatInSearchByName");
		MatFilter_AddCurrentFilterIndexToSave = (callVoidFunc)GetProcAddress(library, "MatFilter_AddCurrentFilterIndexToSave");
		MatFilter_SetEmptyTexture = (callVoidFunc)GetProcAddress(library, "MatFilter_SetEmptyTexture");
		MatFilter_SetTextureBigDontRender = (callVoidFunc)GetProcAddress(library, "MatFilter_SetTextureBigDontRender");
	}
}
