# 🎮 Hoe Cheat Runnen In Fortnite - Complete Guide

**Datum**: 20-11-2025  
**Status**: ✅ **Complete Installatie & Gebruik Guide**

---

## ⚠️ BELANGRIJK: Volg Deze Volgorde!

**De volgorde is CRITICAAL!** Als je het verkeerd doet, werkt het niet.

---

## 🚀 STAP 1: Test Signing Aanzetten

### ⚠️ EERSTE STAP - MOET EERST!

1. **Open CMD als Administrator**
2. Run dit commando:
   ```cmd
   bcdedit /set testsigning on
   ```
3. **HERSTART je computer** (belangrijk!)
4. Na herstarten, ga verder naar Stap 2

---

## 🔧 STAP 2: Build Driver

### Visual Studio Project Aanmaken (Eén Keer)

1. **Open Visual Studio 2022**
2. **File** → **New** → **Project**
3. Zoek: **"Kernel Mode Driver, Empty (KMDF)"** of **"Empty WDM Driver"**
4. Project naam: **hwid_spoofer**
5. Location: `C:\Users\Gebruiker\Fortnite-External\Fortnite Spoofer`
6. Klik **Create**

### Bestanden Toevoegen

1. **Rechts-klik** op project in Solution Explorer
2. **Add** → **Existing Item**
3. Selecteer **ALLE** `.cpp` en `.hpp` bestanden uit `Fortnite Spoofer` folder
4. Klik **Add**

### Builden

1. Selecteer **DEBUG** mode (bovenin)
2. Druk **F7** (of Build → Build Solution)
3. Wacht tot: **"Build succeeded"**
4. **KLAAR!**

---

## 📦 STAP 3: Build ESP DLL

### Visual Studio Project Aanmaken

1. **File** → **New** → **Project**
2. Zoek: **"Dynamic-Link Library (DLL)"**
3. Project naam: **FortniteESP**
4. Location: `C:\Users\Gebruiker\Fortnite-External\Private Esp\EspUI`
5. Klik **Create**

### Bestanden Toevoegen

1. **Rechts-klik** op project
2. **Add** → **Existing Item**
3. Selecteer **ALLE** bestanden uit `Private Esp\EspUI` folder
4. Klik **Add**

### Builden

1. Selecteer **RELEASE** mode
2. Druk **F7**
3. Wacht tot: **"Build succeeded"**
4. **KLAAR!**

---

## ⚙️ STAP 4: Driver Installeren

### Automatisch (Aanbevolen!)

1. **Rechts-klik** op `DOE_ALLES_AUTOMATISCH.bat`
2. Kies **"Run as Administrator"**
3. Script doet alles automatisch!
4. **KLAAR!**

### Handmatig

1. Open **CMD als Administrator**
2. Run:
   ```cmd
   cd "C:\Users\Gebruiker\Fortnite-External"
   DOE_ALLES_AUTOMATISCH.bat
   ```

---

## 🎮 STAP 5: Fortnite Starten

1. **Start Fortnite** (via Epic Games Launcher)
2. **Wacht** tot je in het menu bent
3. **Laat Fortnite open staan**

---

## 💉 STAP 6: DLL Injecteren

### Methode 1: Via Aimbot Application (Aanbevolen)

1. **Build Aimbot Project** in Visual Studio:
   - Open `Fortnitet-Aimbot\AIMBOT\` project
   - Build → Build Solution (F7)

2. **Run Aimbot Application**:
   - Ga naar build folder (meestal `bin\Release` of `bin\Debug`)
   - Run de `.exe` file

3. **Inject DLL**:
   - Klik op **"Select DLL"** button
   - Selecteer je gebouwde ESP DLL (uit `Private Esp\EspUI\Release\`)
   - Klik op **"Inject"** button
   - **KLAAR!**

### Methode 2: Via Kernel Driver (Geavanceerd)

Als je een injector hebt die via kernel driver werkt:

1. **Open je injector**
2. **Selecteer Fortnite process**
3. **Selecteer ESP DLL**
4. **Inject**

---

## ✅ STAP 7: Controleren Of Het Werkt

### ESP Zichtbaar?

1. **Start een game** in Fortnite
2. **Je zou moeten zien**:
   - ✅ ESP boxes rond spelers
   - ✅ Health bars
   - ✅ Namen boven spelers
   - ✅ Menu (meestal Insert of Delete toets)

### Menu Openen

- Druk op **Insert** of **Delete** (hangt af van je instellingen)
- Menu zou moeten verschijnen

---

## 🎯 Gebruik

### ESP Features

- ✅ **Player ESP** - Zie spelers door muren
- ✅ **Health Bars** - Zie health van spelers
- ✅ **Distance** - Afstand tot spelers
- ✅ **Names** - Speler namen

### Aimbot Features

- ✅ **Auto Aim** - Automatisch richten
- ✅ **Smooth Aim** - Vloeiende beweging
- ✅ **FOV** - Field of View aanpassen

---

## ⚠️ Troubleshooting

### Driver Start Niet

**Probleem**: `sc start FortniteDriver` geeft error

**Oplossing**:
1. Check Test Signing: `bcdedit /enum | findstr testsigning`
2. Moet zeggen: `testsigning Yes`
3. Als niet: `bcdedit /set testsigning on` + herstart

### DLL Injecteert Niet

**Probleem**: Injectie faalt

**Oplossing**:
1. Check of driver draait: `sc query FortniteDriver`
2. Check of Fortnite open is
3. Run injector als Administrator
4. Check of DLL correct gebuild is

### ESP Zichtbaar Maar Niet Werkt

**Probleem**: ESP tekent maar werkt niet goed

**Oplossing**:
1. Check offsets (mogelijk verouderd)
2. Rebuild DLL
3. Herstart Fortnite

### EAC Detecteert

**Probleem**: Ban of detectie

**Oplossing**:
1. Check of alle bypasses actief zijn
2. Check DbgView voor test output
3. Rebuild alles opnieuw
4. Gebruik andere account (test account!)

---

## 📝 Belangrijke Notities

### ⚠️ Test Account Gebruiken!

**Gebruik ALTIJD een test account!**
- Gebruik NOOIT je main account
- Risico op ban bestaat altijd
- Test eerst op test account

### 🔒 Stealth

- ✅ Alle bypasses zijn actief
- ✅ Driver is verborgen
- ✅ Geen detecteerbare API calls
- ⚠️ Maar: 0% detectie is onmogelijk te garanderen

### 🎮 Game Updates

- Offsets kunnen veranderen na game update
- Rebuild mogelijk nodig na update
- Check offsets regelmatig

---

## 🎯 Quick Start (Samenvatting)

1. ✅ Test Signing aan (`bcdedit /set testsigning on` + herstart)
2. ✅ Build driver (Visual Studio → F7)
3. ✅ Build ESP DLL (Visual Studio → F7)
4. ✅ Install driver (`DOE_ALLES_AUTOMATISCH.bat`)
5. ✅ Start Fortnite
6. ✅ Inject DLL (via Aimbot app of injector)
7. ✅ **KLAAR!**

---

**Status**: ✅ **COMPLETE GUIDE**  
**Datum**: 20-11-2025

