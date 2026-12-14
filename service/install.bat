@echo off
rem Leonida Voices: installs the local voice service (NVIDIA GPU, ~10 GB). / Installe le service de voix locales.
powershell -ExecutionPolicy Bypass -NoProfile -File "%~dp0install.ps1" %*
pause
