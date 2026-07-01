@echo off
setlocal

set "PATH=C:\msys64\ucrt64\bin;C:\msys64\usr\bin;%PATH%"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
if errorlevel 1 exit /b %errorlevel%

cmake --build build
if errorlevel 1 exit /b %errorlevel%

echo.
echo Built: build\QtStudy.exe
echo Run it with: run.cmd
