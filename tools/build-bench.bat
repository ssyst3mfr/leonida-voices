@echo off
rem Mod + banc d'essai en jeu (tools\bench.inc) -> build\bench\LeonidaVoices.asi. Jamais a publier.
setlocal
cd /d "%~dp0.."
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
if not exist build\bench mkdir build\bench
cl /nologo /O2 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DLV_BENCH /utf-8 /W3 /std:c++17 /EHsc /LD /Ithird_party\vicehook\sdk\inc /Fobuild\bench\ /Fe:build\bench\LeonidaVoices.asi src\voices.cpp ^
  /link build\ViceHook.lib user32.lib ole32.lib xaudio2.lib crypt32.lib winhttp.lib || exit /b 1
echo OK
