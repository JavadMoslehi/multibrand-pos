@echo off
setlocal
if not "%~1"=="" set "POS_CONFIGURATION=%~1"
if not defined POS_CONFIGURATION set "POS_CONFIGURATION=Release"
if not "%POS_CONFIGURATION%"=="Release" if not "%POS_CONFIGURATION%"=="Debug" exit /b 2
if not "%~2"=="" if /i not "%~2"=="build" if /i not "%~2"=="rebuild" if /i not "%~2"=="clean" exit /b 2
if not "%~3"=="" exit /b 2
if not defined POS_SWITCH set "POS_SWITCH=ecd"
if not defined SDKDIRECTORY set "SDKDIRECTORY=C:\PaxPayPro2014"
set "PATH=%SDKDIRECTORY%\build\gcc410\bin;%PATH%"
pushd "%~dp0" || exit /b 1
if not exist out\%POS_CONFIGURATION% mkdir out\%POS_CONFIGURATION%
nmake /nologo /f Makefile POS_CONFIGURATION=%POS_CONFIGURATION% clean
if errorlevel 1 goto done
if /i "%~2"=="clean" goto done
nmake /nologo /f Makefile POS_CONFIGURATION=%POS_CONFIGURATION%
:done
set "rc=%errorlevel%"
popd
exit /b %rc%
