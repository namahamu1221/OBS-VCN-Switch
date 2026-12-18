# Package an already-built OBS VCN Switch DLL; does not build OBS or modify it.
[CmdletBinding()]
param([string]$IsccPath)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$stage = Join-Path $root 'staging/obs-vcn-switch'
$dll = Join-Path $stage 'obs-vcn-switch.dll'
if (-not (Test-Path -LiteralPath $dll -PathType Leaf)) {
    throw 'Staged DLL is missing. Run scripts/build.ps1 first.'
}

$iscc = $null
if ($IsccPath) {
    if (-not (Test-Path -LiteralPath $IsccPath -PathType Leaf)) {
        throw "ISCC.exe not found at the specified path: $IsccPath"
    }
    $iscc = (Resolve-Path -LiteralPath $IsccPath).Path
} else {
    $compiler = Get-Command ISCC.exe -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($compiler) { $iscc = $compiler.Source }

    # Inno Setup supports both per-user and machine-wide installations.
    if (-not $iscc) {
        $roots = @(${env:ProgramFiles(x86)}, $env:ProgramFiles)
        if ($env:LOCALAPPDATA) {
            $roots += (Join-Path $env:LOCALAPPDATA 'Programs')
            $roots += $env:LOCALAPPDATA
        }
        foreach ($programs in $roots) {
            if (-not $programs) { continue }
            foreach ($major in @('7','6')) {
                $candidate = Join-Path $programs "Inno Setup $major/ISCC.exe"
                if (Test-Path -LiteralPath $candidate -PathType Leaf) { $iscc = $candidate; break }
            }
            if ($iscc) { break }
        }
    }

    # Also handle custom installation locations registered in Windows.
    if (-not $iscc) {
        $uninstallKeys = @(
            'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
            'HKLM:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
            'HKLM:\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*'
        )
        foreach ($entry in (Get-ItemProperty -Path $uninstallKeys -ErrorAction SilentlyContinue)) {
            if ($entry.DisplayName -notlike 'Inno Setup*' -or -not $entry.InstallLocation) { continue }
            $candidate = Join-Path $entry.InstallLocation 'ISCC.exe'
            if (Test-Path -LiteralPath $candidate -PathType Leaf) { $iscc = $candidate; break }
        }
    }
}
if (-not $iscc) {
    throw 'ISCC.exe not found. Install Inno Setup 6.3+ or 7, or specify -IsccPath with the full path to ISCC.exe. Existing ZIP and DLL are intact.'
}
Write-Host "Inno Setup compiler: $iscc"
$dist = Join-Path $root 'dist'
New-Item -ItemType Directory -Force -Path $dist | Out-Null
& $iscc (Join-Path $root 'installer/obs-vcn-switch.iss')
if ($LASTEXITCODE -ne 0) { throw "Inno Setup failed (exit code $LASTEXITCODE)." }
$setup = Join-Path $dist 'OBS-VCN-Switch-v0.4.1-beta-windows-x64-setup.exe'
if (-not (Test-Path -LiteralPath $setup -PathType Leaf)) { throw "Installer not found: $setup" }
Write-Host "Created: $setup"
