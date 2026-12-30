// Functions of the interface library which the editor calls

namespace GOTHIC_ENGINE {

	struct InterfaceExports
	{
			callInt2Func toggleUIElement;
			callVoidFunc getShaString;
			callVoidFunc Fill_MatFilter_Filters;
			callVoidFunc Clear_MatFilter_Filters;
			callVoidFunc AddMatByMatFilterName;
			callVoidFunc MatFilter_SelectFilterByIndex;
			callVoidFunc MatFilter_SelectMaterialByAddr;
			callVoidFunc MatFilter_ToggleWindow;
			callVoidFunc MatFilter_SetTextureColor;
			callVoidFunc MatFilter_SendTexture;
			callVoidFunc MatFilter_UpdateTextureSize;
			callVoidFunc MatFilter_Clear;
			callVoidFunc MatFilter_UpdateTextureBit;
			callVoidFunc MatFilter_UpdateTextureAlphaInfo;
			callVoidFunc MatFilter_OnCreateNewMat;
			callVoidFunc MatFilter_AddMatInSearchByName;
			callVoidFunc MatFilter_AddCurrentFilterIndexToSave;
			callVoidFunc MatFilter_SetEmptyTexture;
			callVoidFunc MatFilter_SetTextureBigDontRender;

		void Load(HMODULE library);
	};
}
