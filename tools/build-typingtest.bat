@echo off
rem Builds and runs tools\typingtest.exe (no game needed).
cd /d "%~dp0.."
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
if not exist build\tt mkdir build\tt
cl /nologo /O1 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /utf-8 /W1 /std:c++17 /EHs /Ithird_party\vicehook\sdk\inc /Fobuild\tt\ /Fe:tools\typingtest.exe tools\typingtest.cpp ^
  /link user32.lib shell32.lib ole32.lib xaudio2.lib crypt32.lib winhttp.lib || exit /b 1
tools\typingtest.exe
