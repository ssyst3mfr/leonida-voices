@echo off
rem Leonida Voices: installs the local voice service (NVIDIA version ~10 GB, AMD version ~2 GB). / Installe le service de voix locales.
powershell -ExecutionPolicy Bypass -NoProfile -File "%~dp0install.ps1" %*
pause
