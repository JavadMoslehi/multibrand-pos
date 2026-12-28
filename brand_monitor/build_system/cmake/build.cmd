@echo off
call "%~dp0..\common\build.cmd" cmake %*
exit /b %errorlevel%
