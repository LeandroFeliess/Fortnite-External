@echo off
cls
echo ========================================
echo Driver Installer
echo ========================================
echo.

REM Get current directory
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

echo Huidige directory: %CD%
echo.
echo Zoeken naar driver...
echo.

REM Try to find driver
set DRIVER_PATH=

if exist "x64\Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\x64\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: x64\Debug\hwid_spoofer.sys
    goto :found
)

if exist "x64\Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\x64\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: x64\Release\hwid_spoofer.sys
    goto :found
)

if exist "Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: Debug\hwid_spoofer.sys
    goto :found
)

if exist "Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: Release\hwid_spoofer.sys
    goto :found
)

echo [FOUT] Driver niet gevonden!
echo.
echo Gezochte locaties:
echo   - %CD%\x64\Debug\hwid_spoofer.sys
echo   - %CD%\x64\Release\hwid_spoofer.sys
echo   - %CD%\Debug\hwid_spoofer.sys
echo   - %CD%\Release\hwid_spoofer.sys
echo.
echo OPLOSSING:
echo 1. Build de driver eerst in Visual Studio
echo 2. Run dit script opnieuw
echo.
pause
exit /b 1

:found
echo ✅ Driver gevonden: %DRIVER_PATH%
echo.
echo Installeren van driver...
echo.

REM Remove existing service if it exists
sc query FortniteDriver >nul 2>&1
if %errorlevel%==0 (
    echo Stoppen van bestaande service...
    sc stop FortniteDriver >nul 2>&1
    timeout /t 2 >nul
    echo Verwijderen van bestaande service...
    sc delete FortniteDriver >nul 2>&1
    timeout /t 2 >nul
)

REM Create service
echo Aanmaken van service...
sc create FortniteDriver type= kernel binPath= "%DRIVER_PATH%"
if %errorlevel% neq 0 (
    echo ❌ Fout bij aanmaken van service!
    echo Zorg dat je Administrator bent!
    pause
    exit /b 1
)

REM Start service
echo Starten van service...
sc start FortniteDriver
if %errorlevel% neq 0 (
    echo ❌ Fout bij starten van service!
    echo Check of Test Signing aan staat: bcdedit /enum | findstr testsigning
    pause
    exit /b 1
)

echo.
echo ✅ Driver succesvol geïnstalleerd en gestart!
echo.
echo Driver pad: %DRIVER_PATH%
echo.
echo Tests draaien nu automatisch!
echo Gebruik DbgView om output te zien.
echo.
pause

