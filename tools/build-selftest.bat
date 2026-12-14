@call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0.."
cl /nologo /O2 /EHsc /std:c++17 /utf-8 /DNOMINMAX /W3 /Fotools\ /Fe:tools\selftest.exe tools\selftest.cpp ole32.lib xaudio2.lib crypt32.lib user32.lib
