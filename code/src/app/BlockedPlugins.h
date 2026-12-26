/*
 * Plugins of Union which the editor can't work with: ZGAMEPAD.DLL crashes the game.
 *
 * Union reads their list from the settings of the editor before it loads any plugin. The settings may be older
 * than the list or absent, so the list is written there before the start: by the launcher in Gothic Sequel, by
 * the editor in Gothic 1 and 2. A list which is already there belongs to the user and is left as it is.
 *
 * It is C, because the launcher is written in it.
 */
#pragma once
#include <windows.h>
#include <string.h>

#define EDITOR_SETTINGS L"orbisneu.ini"
#define BLOCKED_PLUGINS L"Union_MarvinHelper.dll, UNION_VOB_LOCATOR.DLL, GOTHICENGINEIMPROVER.DLL, ZGAMEPAD.DLL"

/* A setting of Union for the time of the editor. system - the folder of the game's exe.
   Returns 1 if the setting was absent and has been written now. */
static int WriteAbsentSetting(const wchar_t* system, const wchar_t* key, const wchar_t* text)
{
	static const wchar_t section[] = L"OVERRIDES_SP";
	static const wchar_t absent[] = L"?";
	wchar_t ini[MAX_PATH], value[8];

	if (wcslen(system) + wcslen(L"\\" EDITOR_SETTINGS) >= MAX_PATH) return 0;
	wcscpy(ini, system);
	wcscat(ini, L"\\" EDITOR_SETTINGS);

	GetPrivateProfileStringW(section, key, absent, value, 8, ini);
	if (wcscmp(value, absent) != 0) return 0;

	return WritePrivateProfileStringW(section, key, text, ini) != 0;
}

static int WriteBlockedPlugins(const wchar_t* system)
{
	return WriteAbsentSetting(system, L"PLUGINS.IgnoreList", BLOCKED_PLUGINS);
}
