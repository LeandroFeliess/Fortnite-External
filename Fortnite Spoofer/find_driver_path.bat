@echo off
cls
echo ========================================
echo Driver Path Finder
echo ========================================
echo.
echo Zoekt naar de gebouwde driver...
echo.

REM Get current directory
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

REM Check common build locations
set DRIVER_FOUND=0

echo Controleren van mogelijke locaties...
echo.

REM Check x64\Debug
if exist "x64\Debug\hwid_spoofer.sys" (
    echo [OK] Driver gevonden in: x64\Debug\hwid_spoofer.sys
    echo.
    echo Volledig pad:
    echo %CD%\x64\Debug\hwid_spoofer.sys
    echo.
    echo Gebruik dit commando:
    echo sc create FortniteDriver type= kernel binPath= "%CD%\x64\Debug\hwid_spoofer.sys"
    echo.
    set DRIVER_FOUND=1
    goto :end
)

REM Check x64\Release
if exist "x64\Release\hwid_spoofer.sys" (
    echo [OK] Driver gevonden in: x64\Release\hwid_spoofer.sys
    echo.
    echo Volledig pad:
    echo %CD%\x64\Release\hwid_spoofer.sys
    echo.
    echo Gebruik dit commando:
    echo sc create FortniteDriver type= kernel binPath= "%CD%\x64\Release\hwid_spoofer.sys"
    echo.
    set DRIVER_FOUND=1
    goto :end
)

REM Check Debug folder
if exist "Debug\hwid_spoofer.sys" (
    echo [OK] Driver gevonden in: Debug\hwid_spoofer.sys
    echo.
    echo Volledig pad:
    echo %CD%\Debug\hwid_spoofer.sys
    echo.
    echo Gebruik dit commando:
    echo sc create FortniteDriver type= kernel binPath= "%CD%\Debug\hwid_spoofer.sys"
    echo.
    set DRIVER_FOUND=1
    goto :end
)

REM Check Release folder
if exist "Release\hwid_spoofer.sys" (
    echo [OK] Driver gevonden in: Release\hwid_spoofer.sys
    echo.
    echo Volledig pad:
    echo %CD%\Release\hwid_spoofer.sys
    echo.
    echo Gebruik dit commando:
    echo sc create FortniteDriver type= kernel binPath= "%CD%\Release\hwid_spoofer.sys"
    echo.
    set DRIVER_FOUND=1
    goto :end
)

:end
if %DRIVER_FOUND%==0 (
    echo [FOUT] Driver niet gevonden!
    echo.
    echo Huidige directory: %CD%
    echo.
    echo Gezochte locaties:
    echo   - %CD%\x64\Debug\hwid_spoofer.sys
    echo   - %CD%\x64\Release\hwid_spoofer.sys
    echo   - %CD%\Debug\hwid_spoofer.sys
    echo   - %CD%\Release\hwid_spoofer.sys
    echo.
    echo OPLOSSING:
    echo 1. Open Visual Studio 2022
    echo 2. Open hwid_spoofer.vcxproj
    echo 3. Selecteer DEBUG of RELEASE mode
    echo 4. Build -^> Build Solution
    echo 5. Run dit script opnieuw
    echo.
)

echo ========================================
echo.
pause

