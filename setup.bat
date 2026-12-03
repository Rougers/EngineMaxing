@echo off
setlocal
cd /d "%~dp0" || goto error

echo ==============================
echo EngineMaxing Setup
echo ==============================

echo Initializing Git submodules...
git submodule update --init --recursive
if errorlevel 1 goto error

echo Initializing vcpkg...
call vcpkg\bootstrap-vcpkg.bat -disableMetrics
if errorlevel 1 goto error

echo.
echo Setup completed successfully!
echo You can now open the project in Visual Studio.
pause
exit /b 0

:error
echo.
echo Setup failed!
pause
exit /b 1