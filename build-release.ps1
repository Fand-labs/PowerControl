# Build PowerControl.exe
# Run from a Visual Studio Developer Command Prompt.
param([string]$Configuration = "Release")
$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
Push-Location $root
try {
    if (Test-Path "app.res") { Remove-Item "app.res" -Force }
    rc app.rc
    if ($LASTEXITCODE -ne 0) { throw "rc failed" }
    cl /O2 /FePowerControl.exe src\main.c user32.lib gdi32.lib shell32.lib app.res /link /SUBSYSTEM:WINDOWS /MACHINE:X86
    if ($LASTEXITCODE -ne 0) { throw "cl failed" }
    Write-Host "Build OK: PowerControl.exe" -ForegroundColor Green
} finally {
    Pop-Location
}
