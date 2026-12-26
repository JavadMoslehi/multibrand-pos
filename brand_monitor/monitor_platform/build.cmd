@echo off
setlocal
if not "%~1"=="" set "POS_CONFIGURATION=%~1"
if not defined POS_CONFIGURATION set "POS_CONFIGURATION=Release"
if not "%POS_CONFIGURATION%"=="Release" if not "%POS_CONFIGURATION%"=="Debug" exit /b 2
if not defined POS_SWITCH set "POS_SWITCH=ecd"
pushd "%~dp0" || exit /b 1
if not exist obj_Sxx_%POS_CONFIGURATION% mkdir obj_Sxx_%POS_CONFIGURATION%
nmake /nologo /f makefile POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION% clean
if errorlevel 1 goto done
if /i "%~2"=="clean" goto done
nmake /nologo /f makefile POS_SWITCH=%POS_SWITCH% POS_CONFIGURATION=%POS_CONFIGURATION%
:done
set "rc=%errorlevel%"
popd
exit /b %rc%
