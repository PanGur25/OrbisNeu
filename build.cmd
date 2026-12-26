@echo off
rem Builds the editor for one game or for all of them:
rem     build.cmd g1 | g1a | g2a | all
rem g1  - Gothic 1 1.08k_mod, g1a - Gothic Sequel 1.12f, g2a - Gothic 2 Night of the Raven 2.6.
rem The results are in ..\Bin\<game>, in the same folders as in the game. Build OrbisNeu_Interface first.
rem
rem SDK is the folder with Union\v1.0l and DirectX7; set your own one in scripts\local.cmd.
rem /MD is required: Union patches __RTDynamicCast in vcruntime140.dll. With /MT every
rem dynamic_cast to an engine class fails (waynet, copy/paste and much more break).
setlocal
set "GAME=%~1"
if /i "%GAME%"=="all" (
    for %%g in (g1 g1a g2a) do call "%~f0" %%g || exit /b 1
    exit /b 0
)
if /i "%GAME%"=="g1"  set "DEF=__G1"  & set "API=Gothic_I_Classic"
if /i "%GAME%"=="g1a" set "DEF=__G1A" & set "API=Gothic_I_Addon"
if /i "%GAME%"=="g2a" set "DEF=__G2A" & set "API=Gothic_II_Addon"
if not defined DEF echo Usage: build.cmd g1 ^| g1a ^| g2a ^| all & exit /b 1

call "%~dp0scripts\env.cmd" || exit /b 1
call "%~dp0scripts\find_interface.cmd" || exit /b 1
if not defined SDK set "SDK=%ALLUSERSPROFILE%\Union\SDK"
set "OUT=%~dp0..\Bin\%GAME%"
set "OBJ=%~dp0..\Bin\obj\%GAME%"
if exist "%OBJ%" del /q "%OBJ%\*.obj"
if not exist "%OBJ%" mkdir "%OBJ%"

cd /d "%~dp0code"
set INC=/I. /I..\libs /I..\libs\winzigizmo\include /IZenGin\Gothic_UserAPI /I"%SDK%\Union\v1.0l\Include" /I"%SDK%\DirectX7\include"
set LIBS=/LIBPATH:..\libs\vdfs /LIBPATH:"%SDK%\Union\v1.0l\Lib" /LIBPATH:"%SDK%\DirectX7\lib" kernel32.lib user32.lib gdi32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib
rc /nologo /fo"%OBJ%\resource.res" resource.rc || exit /b 1
cl /nologo /c /MP /W1 /O2 /Oi /Gy /MD /EHsc /Zi /Fd"%OBJ%\vc.pdb" /Fo"%OBJ%\\" %INC% /DWIN32 /DNDEBUG /D_WINDOWS /D_USRDLL /DGOTHICPLUGIN_EXPORTS /D_MBCS /D_WINDLL /D%DEF% DllMain.cpp Interface.cpp src\app\Restart.cpp ZenGin\%API%\*.cpp || exit /b 1
for /r ..\libs\winzigizmo\src %%f in (*.c) do cl /nologo /c /W3 /O2 /Oi /Gy /MD /Zi /Fd"%OBJ%\vc_gizmo.pdb" /Fo"%OBJ%\wz_%%~nf.obj" /I..\libs\winzigizmo\include /I..\libs\winzigizmo\src "%%f" || exit /b 1
link /nologo /DLL /MACHINE:X86 /DEBUG /OPT:REF /OPT:ICF /OUT:"%OBJ%\OrbisNeu_Union.dll" /PDB:"%OBJ%\OrbisNeu_Union.pdb" %LIBS% "%OBJ%\*.obj" "%OBJ%\resource.res" || exit /b 1

rem the mod starter of the Sequel can't run the editor, so this game has its own launcher
if /i "%GAME%"=="g1a" (
    rc /nologo /fo "%OBJ%\launcher.res" ..\launcher\launcher.rc || exit /b 1
    cl /nologo /W4 /O2 /MT /Fo"%OBJ%\launcher.o" ..\launcher\launcher.c "%OBJ%\launcher.res" /Fe"%OBJ%\OrbisNeu.exe" /link /SUBSYSTEM:WINDOWS user32.lib || exit /b 1
)
python "%~dp0scripts\package.py" %GAME% "%INTERFACE_DLL%" "%OBJ%" "%OUT%" || exit /b 1
echo OK: %OUT%
