@echo off
rem Finds OrbisNeu_Interface.dll, the result of build.cmd of the repository OrbisNeu_Interface.
rem It is looked for next to this repository; another folder is set in local.cmd:
rem     set "INTERFACE=D:\OrbisNeu_Interface"
set "INTERFACE_DLL="
set "DLL_PATH=OrbisNeu_Interface\bin\x86\Release\OrbisNeu_Interface.dll"
if defined INTERFACE (
    if exist "%INTERFACE%\%DLL_PATH%" set "INTERFACE_DLL=%INTERFACE%\%DLL_PATH%"
) else (
    for %%i in (OrbisNeu_Interface-master OrbisNeu_Interface) do if exist "%~dp0..\..\%%i\%DLL_PATH%" set "INTERFACE_DLL=%~dp0..\..\%%i\%DLL_PATH%"
)
if not defined INTERFACE_DLL echo OrbisNeu_Interface.dll was not found: run build.cmd of OrbisNeu_Interface & exit /b 1
exit /b 0
