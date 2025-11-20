@echo off
echo ========================================
echo Bypass Verification Test Runner
echo ========================================
echo.
echo This script helps you run the bypass tests
echo.
echo Prerequisites:
echo 1. Build driver in DEBUG mode
echo 2. Load driver with kernel debugger (WinDbg)
echo 3. Tests will run automatically
echo.
echo Alternative: Use DbgView to view test output
echo.
echo ========================================
echo.
echo Opening DbgView instructions...
echo.
echo Steps:
echo 1. Download DbgView from Sysinternals
echo 2. Run DbgView as Administrator
echo 3. Enable "Capture Kernel" checkbox
echo 4. Load your driver
echo 5. View test output in DbgView
echo.
pause

