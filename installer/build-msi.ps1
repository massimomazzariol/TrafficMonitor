# Builds Bin\TrafficMonitor_V<version>_x64.msi from the Release build. Needs the WiX Toolset (wix.exe on PATH).
# Build the solution first (Release, x64).
param(
    [string]$Configuration = "Release"
)
$ErrorActionPreference = "Stop"

$root = Split-Path $PSScriptRoot -Parent
$versionMatch = Select-String -Path (Join-Path $root "TrafficMonitor\stdafx.h") -Pattern '#define VERSION L"([0-9.]+)"'
if (-not $versionMatch) { throw "VERSION not found in TrafficMonitor\stdafx.h" }
$version = $versionMatch.Matches[0].Groups[1].Value

$binDir = Join-Path $root "Bin\x64\$Configuration"
if (-not (Test-Path (Join-Path $binDir "TrafficMonitor.exe"))) { throw "Build the solution first: $binDir\TrafficMonitor.exe is missing" }

$output = Join-Path $root "Bin\TrafficMonitor_V${version}_x64.msi"
wix build (Join-Path $PSScriptRoot "TrafficMonitor.wxs") -arch x64 `
    -d "Version=$version" `
    -d "BinDir=$binDir" `
    -d "LangDir=$(Join-Path $root 'TrafficMonitor\language')" `
    -d "IconFile=$(Join-Path $root 'TrafficMonitor\res\TrafficMonitor.ico')" `
    -o $output
if ($LASTEXITCODE -ne 0) { throw "wix build failed ($LASTEXITCODE)" }
Write-Host "MSI: $output"
