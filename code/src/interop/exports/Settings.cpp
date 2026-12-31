// Functions for the interface. Settings, keys, language and macros

namespace GOTHIC_ENGINE {
	extern "C"
	{
		__declspec(dllexport) void Extern_GetSettingStr()
		{
			CString name = Stack_PeekString();

			CString result = theApp.options.GetVal(name);

			Stack_PushString(result);
		}

		__declspec(dllexport) int Extern_GetSetting()
		{
			CString name = Stack_PeekString();

			return theApp.options.GetIntVal(name);
		}

		__declspec(dllexport) float Extern_GetSettingFloat()
		{
			CString name = Stack_PeekString();

			return theApp.options.GetFloatVal(name);
		}

		__declspec(dllexport) void Extern_SetSetting(int value)
		{
			CString name = Stack_PeekString();

			OutFile("Extern_SetSetting: " + name + " = " + CString(value), false);

			theApp.options.SetIntVal(name, value);
			theApp.options.Apply();
		}

		__declspec(dllexport) void Extern_SetSettingFloat(float value)
		{
			CString name = Stack_PeekString();

			theApp.options.SetFloatVal(name, value);
			theApp.options.Apply();

		}

		__declspec(dllexport) void Extern_SetSettingStr()
		{
			CString key = Stack_PeekString();
			CString value = Stack_PeekString();

			theApp.options.SetStringVal(key, value);
			theApp.options.Apply();

		}

		__declspec(dllexport) void Extern_SendNewKeyPreset(int code, int mod) {

			CString key = Stack_PeekString();
			keys.UpdateKey(key, code, mod);
		}

		__declspec(dllexport) void Extern_GetIniKey() {

			CString key = Stack_PeekString();
			CString result = keys.GetIniValue(key);

			Stack_PushString(result);

		}

		__declspec(dllexport) void Extern_ClearLangStrings() {

			ClearLangStrings();

		}

		__declspec(dllexport) void Extern_ResetKeysDefault() {
			keys.ResetDefault();

		}

		// Writes a prepared set over the keys of the user. 0 the old control, 1 the alternative one: KeySets.h
		__declspec(dllexport) void Extern_UseKeySet(int set) {
			keys.UseSet(set ? KEYS_ALTERNATIVE : KEYS_OLD);
		}

		__declspec(dllexport) void Extern_ClearMacrosCmd() {

			macros.Clean();
		}

		__declspec(dllexport) void Extern_RunMacrosCmd() {

			macros.Run();
		}

		__declspec(dllexport) void Extern_AddMacrosCmd() {

			MacrosType type = (MacrosType)Stack_PeekInt();


			CString raw = Stack_PeekString();

			CString str = Stack_PeekString();



			macros.Add(str, raw, type);
		}
	}
}
