@echo off
rem Create a placeholder of the CPU1 image when it is not built yet.
rem The first CPU0 build then links and makes the smart bundle (.sbd) that the CPU1 project needs.
rem Build order: CPU0 -> CPU1 -> CPU0 (the last build links the real CPU1 image).
if exist "%~1" exit /b 0
if not exist "%~dp1" mkdir "%~dp1"
echo PLACEHOLDER> "%~1"
echo [INFO] CPU1 image is not built yet. Build the CPU1 project, then build this project again.
exit /b 0
