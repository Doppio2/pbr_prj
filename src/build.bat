@echo off

set CommonCompilerFlags=-DCOMPILER_MSVC=1 -MTd -nologo -Gm- -GR -EHa -O2 -Oi -WX -W4 -wd4505 -wd4201 -wd4390 -wd4100 -wd4189 -wd4459 -wd4456 -DBUILD_DEBUG -D_CRT_SECURE_NO_WARNINGS -DPATH_TRACER_WIN32=1 -FC -Z7
set CommonLinkedFlags=-incremental:no -opt:ref user32.lib gdi32.lib winmm.lib

IF NOT EXIST ..\build mkdir ..\build
pushd ..\build

cl %CommonCompilerFlags% ../src/path_tracer.cpp -Fmpath_tracer.map /link %CommonLinkedFlags%
set LastError=%ERRORLEVEL%
popd

IF NOT %LastError%==0 GOTO :end

pushd ..\data
REM ..\build\path_tracer.exe
REM start test.bmp
popd

:end
