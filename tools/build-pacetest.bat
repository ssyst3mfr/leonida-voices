@call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0.."
cl /nologo /O1 /EHsc /std:c++17 /utf-8 /DNOMINMAX /W3 /Fotools\ /Fe:tools\pacetest.exe tools\pacetest.cpp ole32.lib crypt32.lib user32.lib && tools\pacetest.exe
