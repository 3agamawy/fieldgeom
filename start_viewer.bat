@echo off
rem The web viewer: double-click. How to build it and what to try: docs\RUNBOOK.md
rem Options go through to the service. For the others on the network:
rem   start_viewer.bat --listen 192.168.1.20 --port 8765   (this computer's address there)
setlocal
cd /d "%~dp0"
set "EXE=build\default\apps\fg_service.exe"
if not exist "%EXE%" goto missing
if not exist "apps\web\dist\index.html" goto missing
rem On 8 processors at most and with a limit on memory, so that the computer stays usable.
where pwsh >nul 2>nul
if errorlevel 1 (
  "%EXE%" --web apps\web\dist %*
) else (
  pwsh -NoProfile -File tools\gentle.ps1 "%EXE%" --web apps\web\dist %*
)
if errorlevel 1 pause
exit /b
:missing
echo The viewer is not built yet. docs\RUNBOOK.md says how.
pause
