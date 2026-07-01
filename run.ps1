$ErrorActionPreference = "Stop"

$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"

& ".\build\QtStudy.exe"
