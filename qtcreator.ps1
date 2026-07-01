$ErrorActionPreference = "Stop"

$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"

Start-Process -FilePath "C:\msys64\ucrt64\bin\qtcreator.exe" -ArgumentList "."
