# Build locally with OBS/Qt development packages matching OBS Studio 33.0.3.
param(
    [Parameter(Mandatory=$true)][string]$ObsSdk,
    [Parameter(Mandatory=$true)][string]$Qt,
    [string]$Generator = "Visual Studio 17 2022"
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$obsPath = (Resolve-Path -LiteralPath $ObsSdk).Path
$qtPath = (Resolve-Path -LiteralPath $Qt).Path
function Invoke-CMake {
    & cmake @args
    if ($LASTEXITCODE -ne 0) { throw "CMake failed ($LASTEXITCODE)" }
}
$build = Join-Path $root 'build'
$stage = Join-Path $root 'staging'
Invoke-CMake -S $root -B $build -G $Generator -A x64 "-DCMAKE_PREFIX_PATH=$obsPath;$qtPath"
Invoke-CMake --build $build --config Release
Invoke-CMake --install $build --config Release --prefix $stage
$dll = Join-Path $stage 'obs-plugins/64bit/obs-vcn-switch.dll'
if (!(Test-Path -LiteralPath $dll)) { throw "DLL not found: $dll" }
$dist = Join-Path $root 'dist'
New-Item -ItemType Directory -Force -Path $dist | Out-Null
$zip = Join-Path $dist 'OBS-VCN-Switch-v0.3.0-alpha-windows-x64.zip'
Compress-Archive -Path (Join-Path $stage 'obs-plugins') -DestinationPath $zip -Force
Write-Host "Created: $zip"
