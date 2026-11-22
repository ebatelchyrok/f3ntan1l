# Ninja + MSVC x64 build for fenv-codegen (Release only).
#
# Bootstraps the Visual C++ x64 environment (vcvars64.bat) and then configures
# and builds the `ninja-msvc` preset from CMakePresets.json. This is the fast
# local/CI path: CMakeLists.txt drops /MP for Ninja because Ninja already
# parallelizes at the build-system level.
#
# Environment (all optional, no machine-specific paths here):
#   FENV_CODEGEN_SCCACHE      compiler launcher for the preset. Set it to the
#                             sccache executable, or to `1` to use `sccache` from
#                             PATH. Unset (the default) configures an unlaunched
#                             build: sccache stays an explicit opt-in so a broken
#                             or half-configured cache cannot break `just
#                             fenv-codegen-build`.
#   VCINSTALLDIR              Visual C++ install root; vcvars64.bat is taken from
#                             there before falling back to vswhere.
#
# usage: pwsh -NoLogo -NoProfile -File tools/fenv-codegen/build-ninja.ps1

[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'

$source = $PSScriptRoot

function Find-VcVars64 {
    if ($env:VCINSTALLDIR) {
        $candidate = Join-Path $env:VCINSTALLDIR 'Auxiliary\Build\vcvars64.bat'
        if (Test-Path -LiteralPath $candidate) {
            return (Resolve-Path -LiteralPath $candidate).Path
        }
    }
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path -LiteralPath $vswhere)) {
        return $null
    }
    $install = & $vswhere -latest -products * `
        -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        -property installationPath
    if ($LASTEXITCODE -ne 0 -or -not $install) {
        return $null
    }
    $candidate = Join-Path $install.Trim() 'VC\Auxiliary\Build\vcvars64.bat'
    if (Test-Path -LiteralPath $candidate) {
        return (Resolve-Path -LiteralPath $candidate).Path
    }
    return $null
}

function Import-VcEnvironment([string]$vcvars) {
    # `set` after vcvars64.bat is the only supported way to pull the MSVC
    # environment into the current process on every PowerShell version.
    $lines = & cmd.exe /c "`"$vcvars`" >nul 2>&1 && set"
    if ($LASTEXITCODE -ne 0) {
        throw "vcvars64.bat failed (exit $LASTEXITCODE): $vcvars"
    }
    foreach ($line in $lines) {
        if ($line -match '^([^=]+)=(.*)$') {
            Set-Item -Path "env:$($Matches[1])" -Value $Matches[2]
        }
    }
}

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw 'cmake is not on PATH (CMake 3.20+ is required)'
}
if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
    throw 'ninja is not on PATH (the ninja-msvc preset requires it)'
}

if ($env:VSCMD_ARG_TGT_ARCH -ne 'x64') {
    $vcvars = Find-VcVars64
    if (-not $vcvars) {
        throw 'vcvars64.bat not found; install the MSVC x64 toolchain or set VCINSTALLDIR'
    }
    Import-VcEnvironment $vcvars
}

# Compiler launcher stays opt-in: the preset reads FENV_CODEGEN_SCCACHE and
# configures an unlaunched build when it is empty. `1` means "sccache from PATH".
if ($env:FENV_CODEGEN_SCCACHE -eq '1') {
    $sccache = Get-Command sccache -ErrorAction SilentlyContinue
    if (-not $sccache) {
        throw 'FENV_CODEGEN_SCCACHE=1 but sccache is not on PATH'
    }
    $env:FENV_CODEGEN_SCCACHE = $sccache.Source
}

if ($env:FENV_CODEGEN_SCCACHE) {
    Write-Host "[build-ninja] compiler launcher: $env:FENV_CODEGEN_SCCACHE"
} else {
    Write-Host '[build-ninja] compiler launcher: none (set FENV_CODEGEN_SCCACHE=1 to use sccache)'
}

Push-Location $source
try {
    & cmake --preset ninja-msvc
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    & cmake --build --preset ninja-msvc --parallel
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
} finally {
    Pop-Location
}

$exe = Join-Path $source 'build-ninja\bin\fenv-codegen.exe'
if (-not (Test-Path -LiteralPath $exe)) {
    throw "build finished but $exe is missing"
}
Write-Host "[build-ninja] built $exe"
