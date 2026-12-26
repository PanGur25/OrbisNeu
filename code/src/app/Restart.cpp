// The DirectX 11 renderer (GD3D11) has a special build for the editor: g1_spacer.dll and g2_spacer.dll.
// It is chosen by the name of the ini in the command line, and the only name it knows is spacer_net.ini.
// The mod starter gives "-game:orbisneu.ini", so the renderer takes the usual build.
//
// Its ddraw.dll is loaded long before this DLL, so the choice can't be changed in a running game. The game
// is started once more with a line which every part reads in its own way:
//
//     -game=spacer_net.ini    GD3D11\bin\g?_spacer.dll takes the first "-game" with any sign after it
//     -game:orbisneu.ini      Union and the engine take the first "-game:"
//     -game:spacer_net.ini    ddraw.dll looks for this text anywhere in the line
#include "Restart.h"
#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include "BlockedPlugins.h"

static const char OWN_INI[] = "-game:orbisneu.ini";
static const char RENDERER_NAME[] = "-game=spacer_net.ini"; // also the sign that the game was started anew
static const char LOADER_NAME[] = "-game:spacer_net.ini";

// The folder of the game's exe with the slash at the end
static std::string GetSystemFolder()
{
	char path[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, path, MAX_PATH);
	std::string folder = path;
	return folder.substr(0, folder.find_last_of('\\') + 1);
}

// The usual build of the renderer works now, but the one for the editor is installed too
static bool IsWrongRendererLoaded()
{
#ifdef __G2A
	const char* name = "g2_spacer.dll";
#else
	const char* name = "g1_spacer.dll";
#endif
	std::string folder = GetSystemFolder();

	return GetModuleHandleA((folder + "ddraw.dll").c_str())
		&& GetFileAttributesA((folder + "GD3D11\\bin\\" + name).c_str()) != INVALID_FILE_ATTRIBUTES
		&& !GetModuleHandleA(name);
}

// The place where the parameters begin: after the name of the exe, which may be in quotes
static size_t FindParameters(const std::string& line)
{
	size_t end = line[0] == '"' ? line.find('"', 1) : line.find(' ');
	return end == std::string::npos ? line.size() : end + 1;
}

// Union unpacks the plugins of a mod into Data\$Templates$ at every start. The files of this process are in use, so
// the new game could not write its own ones and would crash. A DLL in use can't be written or deleted, but it can be
// renamed. The renamed file is replaced at the next start.
static void FreeUnpackedPlugins()
{
	HANDLE list = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
	MODULEENTRY32 module = { sizeof(module) };

	if (list == INVALID_HANDLE_VALUE) return;

	for (BOOL found = Module32First(list, &module); found; found = Module32Next(list, &module))
	{
		std::string path = module.szExePath;
		CharLowerA(&path[0]);

		if (path.find("\\$templates$\\") == std::string::npos) continue;

		const std::string old = std::string(module.szExePath) + ".old";

		SetFileAttributesA(old.c_str(), FILE_ATTRIBUTE_NORMAL); // Union makes its files read only
		MoveFileExA(module.szExePath, old.c_str(), MOVEFILE_REPLACE_EXISTING);
	}

	CloseHandle(list);
}

// Starts the game with this command line instead of the running one. This process stays and waits for its end
// without a window: the mod starter watches it. If it ended at once, the starter would think that the game is
// over, come back to the screen and move the files of the mod away.
static void StartAnew(std::string line)
{
	STARTUPINFOA start = { sizeof(start) };
	PROCESS_INFORMATION game;

	FreeUnpackedPlugins();

	if (!CreateProcessA(NULL, &line[0], NULL, NULL, FALSE, 0, NULL, NULL, &start, &game)) return;

	AllowSetForegroundWindow(game.dwProcessId);
	CloseHandle(game.hThread);

	DWORD exitCode = 0;
	WaitForSingleObject(game.hProcess, INFINITE);
	GetExitCodeProcess(game.hProcess, &exitCode);
	CloseHandle(game.hProcess);
	TerminateProcess(GetCurrentProcess(), exitCode);
}

// Adds the names by which the renderer finds its build for the editor. Returns false if there is no need
static bool AddRendererNames(std::string& line)
{
	std::string lower = line;
	CharLowerA(&lower[0]);

	if (lower.find(OWN_INI) == std::string::npos || lower.find(RENDERER_NAME) != std::string::npos) return false;
	if (!IsWrongRendererLoaded()) return false;

	size_t parameters = FindParameters(line);
	line = line.substr(0, parameters) + " " + RENDERER_NAME + " " + line.substr(parameters) + " " + LOADER_NAME;
	return true;
}

// Union has already read the settings of this game. The list stays in them, so it happens only once
static bool BlockPlugins()
{
	wchar_t folder[MAX_PATH] = { 0 };
	GetModuleFileNameW(NULL, folder, MAX_PATH);
	if (wchar_t* slash = wcsrchr(folder, L'\\')) *slash = 0;

	return WriteBlockedPlugins(folder) != 0;
}

void RestartIfNeeded()
{
	std::string line = GetCommandLineA();
	bool renderer = AddRendererNames(line);
	bool plugins = BlockPlugins();

	if (renderer || plugins) StartAnew(line);
}
