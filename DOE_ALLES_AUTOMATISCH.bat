@echo off
cls
title Fortnite Cheat - Alles Automatisch Installeren
color 0B

echo.
echo ========================================
echo   FORTNITE CHEAT - AUTOMATISCHE INSTALLATIE
echo ========================================
echo.
echo Dit script doet ALLES voor je!
echo.

REM Check admin
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo [FOUT] Dit script moet als Administrator gedraaid worden!
    echo.
    echo OPLOSSING:
    echo 1. Sluit dit venster
    echo 2. Rechts-klik op dit bestand
    echo 3. Kies "Run as Administrator"
    echo.
    pause
    exit /b 1
)

echo [OK] Administrator rechten gecontroleerd
echo.

REM Get script directory
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

echo ========================================
echo   STAP 1: ZOEKEN NAAR DRIVER
echo ========================================
echo.

set DRIVER_PATH=

if exist "Fortnite Spoofer\x64\Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Fortnite Spoofer\x64\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: Fortnite Spoofer\x64\Debug\hwid_spoofer.sys
    goto :install
)

if exist "Fortnite Spoofer\x64\Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Fortnite Spoofer\x64\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: Fortnite Spoofer\x64\Release\hwid_spoofer.sys
    goto :install
)

if exist "Fortnite Spoofer\Debug\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Fortnite Spoofer\Debug\hwid_spoofer.sys
    echo [OK] Driver gevonden: Fortnite Spoofer\Debug\hwid_spoofer.sys
    goto :install
)

if exist "Fortnite Spoofer\Release\hwid_spoofer.sys" (
    set DRIVER_PATH=%CD%\Fortnite Spoofer\Release\hwid_spoofer.sys
    echo [OK] Driver gevonden: Fortnite Spoofer\Release\hwid_spoofer.sys
    goto :install
)

echo [FOUT] Driver niet gevonden!
echo.
echo ========================================
echo   DRIVER MOET EERST GEBUILD WORDEN
echo ========================================
echo.
echo VOLGENDE STAPPEN:
echo.
echo 1. Open Visual Studio 2022
echo.
echo 2. File -^> Open -^> Project/Solution
echo.
echo 3. Ga naar: Fortnite Spoofer folder
echo.
echo 4. Open: hwid_spoofer.vcxproj
echo.
echo 5. Bovenin zie je "Debug" of "Release" - laat dit staan
echo.
echo 6. Klik op: Build -^> Build Solution (of druk F7)
echo.
echo 7. Wacht tot "Build succeeded" verschijnt
echo.
echo 8. Run dit script OPNIEUW
echo.
echo ========================================
echo.
pause
exit /b 1

:install
echo.
echo ========================================
echo   STAP 2: INSTALLEREN VAN DRIVER
echo ========================================
echo.
echo Driver pad: %DRIVER_PATH%
echo.

REM Remove existing service
echo [1/4] Controleren op bestaande service...
sc query FortniteDriver >nul 2>&1
if %errorlevel%==0 (
    echo        Bestaande service gevonden, verwijderen...
    sc stop FortniteDriver >nul 2>&1
    timeout /t 2 >nul
    sc delete FortniteDriver >nul 2>&1
    timeout /t 2 >nul
    echo        [OK] Oude service verwijderd
) else (
    echo        Geen bestaande service
)

REM Check test signing
echo.
echo [2/4] Controleren Test Signing...
bcdedit /enum | findstr /i "testsigning" | findstr /i "Yes" >nul
if %errorlevel% neq 0 (
    echo        Test Signing is UIT - moet aan!
    echo.
    echo        Zet Test Signing aan...
    bcdedit /set testsigning on >nul 2>&1
    if %errorlevel%==0 (
        echo        [OK] Test Signing aangezet
        echo.
        echo        ⚠️ BELANGRIJK: Je moet je computer HERSTARTEN!
        echo.
        echo        Na herstarten, run dit script OPNIEUW.
        echo.
        pause
        exit /b 0
    ) else (
        echo        [FOUT] Kan Test Signing niet aanzetten
        echo        Zet handmatig aan: bcdedit /set testsigning on
    )
) else (
    echo        [OK] Test Signing is aan
)

REM Create service
echo.
echo [3/4] Aanmaken van service...
sc create FortniteDriver type= kernel binPath= "%DRIVER_PATH%"
if %errorlevel% neq 0 (
    echo.
    echo [FOUT] Kan service niet aanmaken!
    echo.
    pause
    exit /b 1
)
echo        [OK] Service aangemaakt

REM Start service
echo.
echo [4/4] Starten van service...
sc start FortniteDriver
if %errorlevel% neq 0 (
    echo.
    echo [FOUT] Kan service niet starten!
    echo.
    echo Mogelijke oorzaken:
    echo   - Test Signing is niet aan (herstart nodig)
    echo   - Driver heeft errors
    echo.
    pause
    exit /b 1
)
echo        [OK] Service gestart

echo.
echo ========================================
echo   ✅ SUCCES! ALLES IS KLAAR!
echo ========================================
echo.
echo Driver is geinstalleerd en gestart!
echo.
echo Tests draaien nu automatisch!
echo.
echo ========================================
echo   VOLGENDE STAP: VIEW TEST OUTPUT
echo ========================================
echo.
echo 1. Download DbgView van:
echo    https://docs.microsoft.com/en-us/sysinternals/downloads/debugview
echo.
echo 2. Run DbgView als Administrator
echo.
echo 3. Vink aan: "Capture Kernel"
echo.
echo 4. Je ziet nu test output!
echo.
echo ========================================
echo.
pause

