/*
 * OrbisNeu.exe - starts Gothic Sequel with the editor attached. In Gothic 1 and 2
 * the editor is a mod and starts through the mod starter of the game.
 *
 * The editor DLLs lie next to this exe. The game is
 * created suspended, and OrbisNeu_Union.dll is queued to be loaded by its main
 * thread before the entry point runs; it loads OrbisNeu_Interface.dll itself.
 */
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>
#include "../code/src/app/BlockedPlugins.h"

#define TITLE L"OrbisNeu"

#define GAME_VERSION L"Gothic Sequel 1.12f"
#define GAME_ENTRY   0x003BE698u
/* Union takes its settings for the time of the editor from the file after "-game:" */
#define GAME_ARGS    L"-zwindow -game:" EDITOR_SETTINGS
#define GAME_EXE     L"gothic.exe"
/* The splash screen lies next to this exe. In Gothic 1 and 2 Union finds it in the archive of the mod */
#define SPLASH_FILE  L"OrbisNeu_Splash.bmp"

static const wchar_t *const g_dlls[] = { L"OrbisNeu_Interface.dll", L"OrbisNeu_Union.dll" };

static int fail(const wchar_t *text, DWORD code)
{
    wchar_t msg[1024];
    if (code) swprintf(msg, 1024, L"%ls\n\n(Windows error %lu)", text, code);
    else      swprintf(msg, 1024, L"%ls", text);
    MessageBoxW(NULL, msg, TITLE, MB_ICONERROR);
    return 1;
}

static int exists(const wchar_t *path)
{
    DWORD a = GetFileAttributesW(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

/* The version is recognised by the entry point; the editor calls the engine by fixed addresses. */
static int right_version(const wchar_t *exe)
{
    unsigned char b[1024];
    DWORD got = 0, pe;
    HANDLE f = CreateFileW(exe, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    ReadFile(f, b, sizeof b, &got, NULL);
    CloseHandle(f);
    if (got < sizeof b) return 0;
    memcpy(&pe, b + 0x3C, 4);
    if (pe > sizeof b - 0x2C || memcmp(b + pe, "PE\0\0", 4)) return 0;
    memcpy(&pe, b + pe + 0x28, 4);
    return pe == GAME_ENTRY;
}

/* 1 - found, 0 - no game in this folder, -1 - another version */
static int find_game(const wchar_t *dir, wchar_t *exe)
{
    swprintf(exe, MAX_PATH, L"%ls\\" GAME_EXE, dir);
    if (!exists(exe)) return 0;
    return right_version(exe) ? 1 : -1;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR args, int show)
{
    wchar_t own[MAX_PATH], sys[MAX_PATH], exe[MAX_PATH], dll[MAX_PATH], cmd[4096], *s;
    STARTUPINFOW si = { sizeof si };
    PROCESS_INFORMATION pi;
    void *remote;
    SIZE_T bytes;
    int found;
    (void)inst; (void)prev; (void)show;

    /* the exe may lie in "system" or in the game folder */
    GetModuleFileNameW(NULL, sys, MAX_PATH);
    if ((s = wcsrchr(sys, L'\\')) != NULL) *s = 0;
    wcscpy(own, sys);
    found = find_game(sys, exe);
    if (!found) {
        if (wcslen(sys) + 8 < MAX_PATH) wcscat(sys, L"\\system");
        found = find_game(sys, exe);
    }
    if (!found)
        return fail(L"The game was not found.\nPut OrbisNeu.exe into the \"system\" folder of the game.", 0);
    if (found < 0)
        return fail(L"Wrong version of the game: this editor is built for " GAME_VERSION L" only.", 0);
    swprintf(dll, MAX_PATH, L"%ls\\SHW32.DLL", sys);
    if (!exists(dll))
        return fail(L"Union is not installed (system\\SHW32.DLL not found).", 0);

    for (int i = 0; i < ARRAYSIZE(g_dlls); i++) { /* the main DLL is the last: its path stays in "dll" */
        if (swprintf(dll, MAX_PATH, L"%ls\\%ls", own, g_dlls[i]) < 0)
            return fail(L"The path of the game folder is too long.", 0);
        if (!exists(dll)) {
            swprintf(cmd, 4096, L"The editor file was not found:\n%ls\n\n"
                                L"Put it next to OrbisNeu.exe.", dll);
            return fail(cmd, 0);
        }
    }

    WriteBlockedPlugins(sys);
    WriteAbsentSetting(sys, L"SPLASH.FileName", SPLASH_FILE);
    swprintf(cmd, 4096, L"\"%ls\" " GAME_ARGS L" %.3000ls", exe, args);
    if (!CreateProcessW(exe, cmd, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, sys, &si, &pi))
        return fail(L"Can't start the game.", GetLastError());

    /* kernel32 has the same address in every 32-bit process of a session */
    bytes = (wcslen(dll) + 1) * sizeof(wchar_t);
    remote = VirtualAllocEx(pi.hProcess, NULL, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote || !WriteProcessMemory(pi.hProcess, remote, dll, bytes, NULL)
        || !QueueUserAPC((PAPCFUNC)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"),
                         pi.hThread, (ULONG_PTR)remote)) {
        DWORD e = GetLastError();
        TerminateProcess(pi.hProcess, 1);
        return fail(L"Can't attach the editor to the game.", e);
    }
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 0;
}
