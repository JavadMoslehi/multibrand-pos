@echo off
call "%~dp0..\common\build.cmd" meson %*
exit /b %errorlevel%
