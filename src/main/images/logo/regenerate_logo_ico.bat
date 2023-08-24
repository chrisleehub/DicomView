@echo off
REM Regenerate logo.ico from ico-*.png so logo.ico stays equal to the PNG set.
set SCRIPT_DIR=%~dp0
set LOGO_DIR=%SCRIPT_DIR%
cd /d "%SCRIPT_DIR%png2ico_tool"
dotnet run --no-build -- "%LOGO_DIR%" 2>nul
if errorlevel 1 dotnet build -nologo -v q && dotnet run --no-build -- "%LOGO_DIR%"
exit /b 0
