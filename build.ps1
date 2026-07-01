$ErrorActionPreference = "Stop"

$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build

Write-Host ""
Write-Host "Built: build\QtStudy.exe"
Write-Host "Run it with: .\run.ps1"
