@echo off

set CommonCompilerFlags=-DCOMPILER_MSVC=1 -MTd -nologo -Gm- -GR -EHa -O2 -Oi -WX -W4 -wd4505 -wd4201 -wd4390 -wd4100 -wd4189 -wd4459 -wd4456 -DBUILD_DEBUG -D_CRT_SECURE_NO_WARNINGS -DPATH_TRACER_WIN32=1 -FC -Z7
set CommonLinkedFlags=-incremental:no -opt:ref user32.lib gdi32.lib winmm.lib

IF NOT EXIST "%~dp0..\build" mkdir "%~dp0..\build"
pushd "%~dp0..\build" || exit /b 1

cl %CommonCompilerFlags% ../src/path_tracer.cpp -Fmpath_tracer.map /link %CommonLinkedFlags%
set LastError=%ERRORLEVEL%
popd

IF NOT %LastError%==0 GOTO :end

call "%~dp0..\start_path_trace.bat"
set LastError=%ERRORLEVEL%
IF %LastError%==0 start "" "%~dp0..\data\demo.bmp"

:end
exit /b %LastError%
