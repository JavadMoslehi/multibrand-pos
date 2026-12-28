@echo off
rem Compatibility entry point for existing Monitor scripts.
call "%~dp0..\build_system\make\build.cmd" %*
exit /b %errorlevel%
