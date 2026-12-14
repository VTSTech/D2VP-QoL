@echo off
setlocal EnableExtensions EnableDelayedExpansion
rem ===========================================================================
rem  D2VP-JoinRealm.cmd - point Diablo II at the D2VP private realm.
rem
rem  Double-click this file (no PowerShell, no admin rights needed - it only
rem  writes HKEY_CURRENT_USER). It does the same thing as:
rem      D2VP-SetPrivateGateway.ps1 -Server d2vp.vts-tech.org
rem
rem  What it writes (both under HKEY_CURRENT_USER, retail list untouched):
rem    HKCU\Software\Battle.net\Configuration
rem      "Override Battle.net gateways" = the realm gateway list
rem    HKCU\Software\Blizzard Entertainment\Diablo II
rem      "BNETIP" = d2vp.vts-tech.org
rem
rem  To go back to real Battle.net: double-click D2VP-UseRetailBnet.cmd.
rem  Prefer files over scripts? Merge D2VP-JoinRealm.reg instead.
rem ===========================================================================

rem --- self-elevate only if the shell is not already elevated ---------------
rem HKCU is always writable, so this normally never triggers; it is here for
rem locked-down machines where a policy blocks the per-user hive.
net session >nul 2>&1
if errorlevel 1 (
    powershell -NoProfile -ExecutionPolicy Bypass -Command "Start-Process -FilePath '%~f0' -Verb RunAs" >nul 2>&1
    if errorlevel 1 (
        echo Could not elevate. If this machine blocks scripts, double-click D2VP-JoinRealm.reg instead.
        pause
        exit /b 1
    )
    exit /b 0
)

set "SERVER=d2vp.vts-tech.org"
set "GATEKEY=HKCU\Software\Battle.net\Configuration"
set "D2KEY=HKCU\Software\Blizzard Entertainment\Diablo II"
set "GATEVAL=Override Battle.net gateways"

echo.
echo   D2VP - point Diablo II at the private realm
echo   --------------------------------------------
echo   Realm : %SERVER%
echo.

rem --- gateway list blob: version 1009, selected index 01, then per gateway
rem     <dns> <zone> <name>, each NUL-terminated, list ends with a double NUL.
rem     The client's parser needs exactly this 3n+1 shape and a version >= 1000
rem     (an older version is autodeleted). 0 = GMT. reg.exe has no escape
rem     syntax for NUL, so the blob is built with real NUL bytes by a one-line
rem     inline PowerShell (only reached when this shell is not elevated).
set "BLOB=%SERVER%"
powershell -NoProfile -ExecutionPolicy Bypass -Command ^
  "$b=@('1009','01','%BLOB%','0','D2VP Private Server') + [char]0; [Microsoft.Win32.Registry]::SetValue('HKEY_CURRENT_USER\Software\Battle.net\Configuration','%GATEVAL%',$b,[Microsoft.Win32.RegistryValueKind]::MultiString)" >nul 2>&1
if errorlevel 1 (
    echo   FAILED to write the gateway list.
    echo   If this machine blocks scripts, double-click D2VP-JoinRealm.reg instead.
    pause
    exit /b 1
)
echo   Wrote gateway list : %GATEVAL%

reg add "%D2KEY%" /v BNETIP /t REG_SZ /d "%SERVER%" /f >nul 2>&1
if errorlevel 1 (
    echo   FAILED to write BNETIP.
    pause
    exit /b 1
)
echo   Wrote BNETIP       : %SERVER%
echo.
echo   Done. The client connects on TCP 6112.
echo   Start d2vp.exe, click Battle.net - the realm button shows
echo   "D2VP Private Server". Restart the client if it was already running.
echo   Back to real Battle.net: D2VP-UseRetailBnet.cmd
echo.
pause
endlocal