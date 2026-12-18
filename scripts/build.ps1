# Local Windows x64 build for OBS Studio 33.0.3.
# No changes are made to the installed OBS or GitHub Actions.
[CmdletBinding()]
param(
    [string]$ObsSdk,
    [string]$Qt,
    [string]$Generator = 'Visual Studio 18 2026',
    [string]$Toolset = 'v143,version=14.44',
    [switch]$Fresh,
    [switch]$Installer
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$obsVersion = '33.0.3'
$sdkVersion = '10.0.26100.0'
$depVersion = '2026-10-23'
$configuration = 'RelWithDebInfo'
$build = Join-Path $root 'build'
$stage = Join-Path $root 'staging'
$dist = Join-Path $root 'dist'

function Invoke-Checked {
    param([string]$Program, [string[]]$Arguments)
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Program failed (exit code $LASTEXITCODE): $($Arguments -join ' ')"
    }
}

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw 'CMake is missing. Install CMake 4.2 or newer and reopen PowerShell.'
}
$cmakeVersion = (& cmake --version | Select-Object -First 1)
if ($LASTEXITCODE -ne 0 -or $cmakeVersion -notmatch 'cmake version (\d+\.\d+\.\d+)') {
    throw 'Could not determine CMake version.'
}
if ([version]($Matches[1]) -lt [version]'4.2.0') {
    throw 'CMake 4.2 or newer is required for Visual Studio 2026.'
}

$pluginArgs = @()
if ($ObsSdk -or $Qt) {
    if (-not ($ObsSdk -and $Qt)) { throw 'Specify both -ObsSdk and -Qt, or neither for automatic setup.' }
    $obsPath = (Resolve-Path -LiteralPath $ObsSdk).Path
    $qtPath = (Resolve-Path -LiteralPath $Qt).Path
    $pluginArgs += "-DCMAKE_PREFIX_PATH=$obsPath;$qtPath"
} else {
    if ($Generator -ne 'Visual Studio 18 2026' -or $Toolset -ne 'v143,version=14.44') {
        throw 'Automatic mode uses the official OBS 33.0.3 Windows generator/toolset. Custom values require -ObsSdk and -Qt.'
    }
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) { throw 'Git is required for automatic setup.' }
    $deps = Join-Path $root '.deps'
    $obsSource = Join-Path $deps "obs-studio-$obsVersion"
    New-Item -ItemType Directory -Force -Path $deps | Out-Null
    if (-not (Test-Path -LiteralPath $obsSource)) {
        Write-Host "[1/4] Downloading official OBS Studio $obsVersion sources..."
        Invoke-Checked git @('clone','--depth','1','--branch',$obsVersion,
            '--recurse-submodules','--shallow-submodules','https://github.com/obsproject/obs-studio.git',$obsSource)
    }
    if (-not (Test-Path -LiteralPath (Join-Path $obsSource '.git'))) {
        throw "Incomplete OBS source checkout: $obsSource. Move it aside and rerun."
    }
    $head = (& git -C $obsSource rev-parse HEAD)
    if ($LASTEXITCODE -ne 0) { throw 'Could not read OBS checkout revision.' }
    $tagCommit = (& git -C $obsSource rev-parse "refs/tags/$obsVersion^{commit}")
    if ($LASTEXITCODE -ne 0 -or $head -ne $tagCommit) {
        throw "OBS source checkout is not the $obsVersion tag. Move it aside and rerun."
    }
    Invoke-Checked git @('-C',$obsSource,'submodule','update','--init','--recursive','--depth','1')
    Write-Host "[2/4] Configuring OBS SDK (downloads matching obs-deps and Qt)..."
    # Official preset pins VS 2026, v143 14.44, SDK 26100 and dependency hashes.
    # OBS itself and its core modules are not needed for our two import libraries.
    Invoke-Checked cmake @('--preset','windows-x64','-S',$obsSource,
        '-DENABLE_FRONTEND=OFF','-DENABLE_CORE_MODULES=OFF','-DENABLE_BROWSER=OFF',
        '-DENABLE_SCRIPTING=OFF')
    $obsBuild = Join-Path $obsSource 'build_x64'
    Invoke-Checked cmake @('--build',$obsBuild,'--config',$configuration,
        '--target','libobs','obs-frontend-api','--parallel')

    $obsDeps = Join-Path $obsSource ".deps/obs-deps-$depVersion-x64"
    $qtPath = Join-Path $obsSource ".deps/obs-deps-qt6-$depVersion-x64"
    $libobsConfig = Join-Path $obsBuild 'libobs'
    $frontendConfig = Join-Path $obsBuild 'frontend/api'
    $pthreadConfig = Join-Path $obsBuild 'deps/w32-pthreads'
    $finders = Join-Path $obsSource 'cmake/finders'
    foreach ($required in @(
        (Join-Path $libobsConfig 'libobsConfig.cmake'),
        (Join-Path $frontendConfig 'obs-frontend-apiConfig.cmake'),
        (Join-Path $pthreadConfig 'w32-pthreadsConfig.cmake'),
        (Join-Path $qtPath 'lib/cmake/Qt6/Qt6Config.cmake'),
        $obsDeps
    )) {
        if (-not (Test-Path -LiteralPath $required)) { throw "Expected OBS SDK component not found: $required" }
    }
    # Use official CMake build-tree exports; no full OBS install/package needed.
    $pluginArgs += "-Dlibobs_DIR=$libobsConfig"
    $pluginArgs += "-Dobs-frontend-api_DIR=$frontendConfig"
    $pluginArgs += "-Dw32-pthreads_DIR=$pthreadConfig"
    $pluginArgs += "-DCMAKE_MODULE_PATH=$finders"
    $pluginArgs += "-DCMAKE_PREFIX_PATH=$obsDeps;$qtPath"
    $pluginArgs += "-DQt6_DIR=$(Join-Path $qtPath 'lib/cmake/Qt6')"
}
Write-Host '[3/4] Building OBS VCN Switch...'
# CMake serializes CMAKE_MODULE_PATH into its compiler try_compile project.
# Windows backslashes (e.g. C:\Users) would be parsed as escape sequences.
# Normalize every CMake package path, including semicolon-separated prefixes.
$pluginArgs = @($pluginArgs | ForEach-Object { $_.Replace('\', '/') })
$configureArgs = @('-S',$root,'-B',$build,'-G',$Generator,
    '-A',"x64,version=$sdkVersion",'-T',$Toolset) + $pluginArgs
if ($Fresh) { $configureArgs = @('--fresh') + $configureArgs }
Invoke-Checked cmake $configureArgs
Invoke-Checked cmake @('--build',$build,'--config',$configuration,'--parallel')
Invoke-Checked cmake @('--install',$build,'--config',$configuration,'--prefix',$stage)
$dll = Join-Path $stage 'obs-vcn-switch/obs-vcn-switch.dll'
if (-not (Test-Path -LiteralPath $dll)) { throw "DLL not found: $dll" }

Write-Host '[4/4] Packaging OBS 33 plugin folder...'
New-Item -ItemType Directory -Force -Path $dist | Out-Null
$zip = Join-Path $dist 'OBS-VCN-Switch-v0.4.0-beta-windows-x64.zip'
Compress-Archive -Path (Join-Path $stage 'obs-vcn-switch') -DestinationPath $zip -Force
Write-Host "Created: $zip"
Write-Host "DLL: $dll"
Write-Host 'OBS was not modified. See README for manual installation.'

if ($Installer) {
    $compiler = Get-Command ISCC.exe -ErrorAction SilentlyContinue
    $iscc = if ($compiler) { $compiler.Source } else { $null }
    if (-not $iscc) {
        foreach ($programs in @(${env:ProgramFiles(x86)}, $env:ProgramFiles)) {
            if (-not $programs) { continue }
            foreach ($major in @('7','6')) {
                $candidate = Join-Path $programs "Inno Setup $major/ISCC.exe"
                if (Test-Path -LiteralPath $candidate) { $iscc = $candidate; break }
            }
            if ($iscc) { break }
        }
    }
    if (-not $iscc) { throw 'ZIP was built. Install Inno Setup 6.3+ or 7 for -Installer.' }
    Invoke-Checked $iscc @((Join-Path $root 'installer/obs-vcn-switch.iss'))
    $setup = Join-Path $dist 'OBS-VCN-Switch-v0.4.0-beta-windows-x64-setup.exe'
    if (-not (Test-Path -LiteralPath $setup)) { throw "Installer not found: $setup" }
    Write-Host "Created: $setup"
}
