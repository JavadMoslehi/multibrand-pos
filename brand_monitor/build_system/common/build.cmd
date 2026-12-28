@echo off
setlocal
set "backend=%~1"
if /i not "%backend%"=="cmake" if /i not "%backend%"=="meson" goto usage
if not "%~2"=="" set "POS_CONFIGURATION=%~2"
if not defined POS_CONFIGURATION set "POS_CONFIGURATION=Release"
set "mode="
if /i "%POS_CONFIGURATION%"=="Debug" set "mode=debug"
if /i "%POS_CONFIGURATION%"=="Release" set "mode=release"
if not defined mode goto usage
if not "%~3"=="" if /i not "%~3"=="build" if /i not "%~3"=="clean" if /i not "%~3"=="rebuild" goto usage
if not "%~4"=="" if /i not "%~4"=="host" goto usage
if not defined POS_DEVICE set "POS_DEVICE=pax_monitor"
if not defined POS_SWITCH set "POS_SWITCH=ecd"
if not defined SDKDIRECTORY set "SDKDIRECTORY=C:\PaxPayPro2014"
set "preset=%mode%"
set "cross=--cross-file cross-file.ini"
set "cmakesdk=-DPAX_SDK=%SDKDIRECTORY%"
if /i "%~4"=="host" (
    set "preset=host-%mode%"
    set "cross=-Dhost_check=true"
    set "cmakesdk="
) else (
    set "PATH=%SDKDIRECTORY%\build\gcc410\bin;%PATH%"
)
pushd "%~dp0..\%backend%" || exit /b 1
set "dir=out\%preset%"
if /i "%~3"=="clean" goto clean
if /i "%~3"=="rebuild" goto clean
:configure
if /i "%backend%"=="meson" goto meson
if defined cmakesdk (
    cmake --preset "%preset%" "-DPOS_DEVICE=%POS_DEVICE%" "-DPOS_SWITCH=%POS_SWITCH%" "%cmakesdk%"
) else (
    cmake --preset "%preset%" "-DPOS_DEVICE=%POS_DEVICE%" "-DPOS_SWITCH=%POS_SWITCH%"
)
if errorlevel 1 goto done
cmake --build --preset "%preset%"
goto done
:meson
set "reconfigure="
if exist "%dir%\meson-private\coredata.dat" set "reconfigure=--reconfigure"
meson setup %reconfigure% "%dir%" . --buildtype %mode% %cross% "-Dsdk=%SDKDIRECTORY%" "-Dpos_device=%POS_DEVICE%" "-Dpos_switch=%POS_SWITCH%"
if errorlevel 1 goto done
meson compile -C "%dir%"
goto done
:clean
if not exist "%dir%\build.ninja" goto cleaned
ninja -C "%dir%" -t clean
if errorlevel 1 goto done
:cleaned
if /i "%~3"=="rebuild" goto configure
popd
exit /b 0
:done
set "rc=%errorlevel%"
popd
exit /b %rc%
:usage
echo Usage: build.cmd [Debug^|Release] [build^|rebuild^|clean] [host] 1>&2
exit /b 2
