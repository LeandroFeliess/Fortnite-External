@echo off
cls
title Driver Installer - Quick Install
color 0A

echo.
echo ========================================
echo   DRIVER INSTALLER - QUICK INSTALL
echo ========================================
echo.

REM Check admin
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo [FOUT] Dit script moet als Administrator gedraaid worden!
    echo.
    echo Rechts-klik op dit bestand -^> Run as Administrator
    echo.
    pause
    exit /b 1
)

REM Get script directory
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

echo Huidige directory: %CD%
echo.
echo Zoeken naar driver bestand...
echo.

REM Find driver
set DRIVER_PATH=

if exist "x64\Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\x64\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: x64\Debug\hwid_spoofer.sys
    goto :install
)

if exist "x64\Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\x64\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: x64\Release\hwid_spoofer.sys
    goto :install
)

if exist "Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: Debug\hwid_spoofer.sys
    goto :install
)

if exist "Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: Release\hwid_spoofer.sys
    goto :install
)

echo.
echo [FOUT] Driver niet gevonden!
echo.
echo Driver pad: %DRIVER_PATH%
echo.
echo Mogelijke oorzaken:
echo   1. Driver is nog niet gebuild
echo   2. Driver staat in andere folder
echo.
echo OPLOSSING:
echo   1. Open Visual Studio
echo   2. Build het project (DEBUG of RELEASE)
echo   3. Run dit script opnieuw
echo.
echo Gezochte locaties:
echo   - %CD%\x64\Debug\hwid_spoofer.sys
echo   - %CD%\x64\Release\hwid_spoofer.sys
echo   - %CD%\Debug\hwid_spoofer.sys
echo   - %CD%\Release\hwid_spoofer.sys
echo.
pause
exit /b 1

:install
echo.
echo ========================================
echo   INSTALLEREN VAN DRIVER
echo ========================================
echo.
echo Driver pad: %DRIVER_PATH%
echo.

REM Remove existing service
echo [1/3] Controleren op bestaande service...
sc query FortniteDriver >nul 2>&1
if %errorlevel%==0 (
    echo        Bestaande service gevonden, verwijderen...
    sc stop FortniteDriver >nul 2>&1
    timeout /t 1 >nul
    sc delete FortniteDriver >nul 2>&1
    timeout /t 1 >nul
    echo        [OK] Oude service verwijderd
) else (
    echo        Geen bestaande service gevonden
)

REM Create service
echo.
echo [2/3] Aanmaken van nieuwe service...
sc create FortniteDriver type= kernel binPath= "%DRIVER_PATH%"
if %errorlevel% neq 0 (
    echo.
    echo [FOUT] Kan service niet aanmaken!
    echo.
    echo Mogelijke oorzaken:
    echo   - Driver pad is incorrect
    echo   - Onvoldoende rechten
    echo   - Service bestaat al
    echo.
    pause
    exit /b 1
)
echo        [OK] Service aangemaakt

REM Start service
echo.
echo [3/3] Starten van service...
sc start FortniteDriver
if %errorlevel% neq 0 (
    echo.
    echo [FOUT] Kan service niet starten!
    echo.
    echo Mogelijke oorzaken:
    echo   - Test Signing is niet aan: bcdedit /set testsigning on
    echo   - Driver heeft compile errors
    echo   - Onvoldoende rechten
    echo.
    echo Check Test Signing:
    bcdedit /enum | findstr testsigning
    echo.
    pause
    exit /b 1
)
echo        [OK] Service gestart

echo.
echo ========================================
echo   SUCCES!
echo ========================================
echo.
echo Driver is succesvol geinstalleerd en gestart!
echo.
echo Driver pad: %DRIVER_PATH%
echo.
echo Tests draaien nu automatisch!
echo Gebruik DbgView om test output te zien.
echo.
echo ========================================
echo.
pause

