@echo off
rem double-click to install nullC (runs install.ps1)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" %*
pause