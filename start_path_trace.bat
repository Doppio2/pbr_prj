@echo off
setlocal DisableDelayedExpansion

set "PathTracerExe=%~dp0build\path_tracer.exe"
set "PathTracerLog=%~dp0data\demo_config.txt"
if not exist "%PathTracerExe%" (
    echo [ERROR] Path tracer executable missing. Build it with src\build.bat first. 1>&2
    exit /b 1
)

"%PathTracerExe%" %* >> "%PathTracerLog%"
set "PathTracerExitCode=%ERRORLEVEL%"
if "%PathTracerExitCode%"=="0" echo Render stats appended to "%PathTracerLog%".
exit /b %PathTracerExitCode%
