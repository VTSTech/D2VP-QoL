@echo off
setlocal EnableExtensions EnableDelayedExpansion
rem ===========================================================================
rem  D2VP-UseRetailBnet.cmd - put Diablo II back on real Battle.net.
rem
rem  Double-click this file. It removes the two private-realm overrides
rem  written by D2VP-JoinRealm.cmd / D2VP-JoinRealm.reg (HKCU only):
rem    HKCU\Software\Battle.net\Configuration          -> "Override Battle.net gateways"
rem    HKCU\Software\Blizzard Entertainment\Diablo II  -> "BNETIP"
rem  The retail gateway list value is never modified by D2VP, so removing the
rem  overrides is enough - retail defaults rebuild automatically if needed.
rem ===========================================================================

net session >nul 2>&1
if errorlevel 1 (
    powershell -NoProfile -ExecutionPolicy Bypass -Command "Start-Process -FilePath '%~f0' -Verb RunAs" >nul 2>&1
    if errorlevel 1 (
        echo Could not elevate. If this machine blocks scripts, double-click D2VP-UseRetailBnet.reg instead.
        pause
        exit /b 1
    )
    exit /b 0
)

set "GATEKEY=HKCU\Software\Battle.net\Configuration"
set "D2KEY=HKCU\Software\Blizzard Entertainment\Diablo II"
set "GATEVAL=Override Battle.net gateways"

echo.
echo   D2VP - back to real Battle.net
echo   ------------------------------
reg delete "%GATEKEY%" /v "%GATEVAL%" /f >nul 2>&1
if errorlevel 1 (echo   Gateway override: not present, nothing to remove) else (echo   Removed gateway override)
reg delete "%D2KEY%" /v BNETIP /f >nul 2>&1
if errorlevel 1 (echo   BNETIP          : not present, nothing to remove) else (echo   Removed BNETIP)
echo.
echo   Done. Real Battle.net gateways are active again.
echo   Restart d2vp.exe for the change to take effect.
echo.
pause
endlocal