@echo off
rem Builds build\LeonidaVoices.asi (Visual Studio 2022 or Build Tools, "Desktop development with C++").
setlocal
cd /d "%~dp0"
set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VC="
if exist "%VSW%" for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VC=%%i\VC\Auxiliary\Build\vcvars64.bat"
if not defined VC set "VC=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VC%" (echo Visual Studio C++ tools not found & exit /b 1)
call "%VC%" >nul || exit /b 1
if not exist build mkdir build
set VH=third_party\vicehook
lib /nologo /def:%VH%\ViceHook.def /machine:x64 /out:build\ViceHook.lib >nul || exit /b 1
cl /nologo /O2 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /utf-8 /W3 /std:c++17 /EHsc /LD /I%VH%\sdk\inc /Fobuild\ /Fe:build\LeonidaVoices.asi src\voices.cpp ^
  /link build\ViceHook.lib user32.lib shell32.lib ole32.lib xaudio2.lib crypt32.lib winhttp.lib || exit /b 1
echo OK
