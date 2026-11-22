# Shared lookup for developer recipes. No machine-specific paths.
# buck2 is taken from, in order:
#   $env:BUCK2          full path to the executable
#   PATH                Get-Command buck2
#   tools/buck2.exe     next to this repository

function Find-Doxygen {
    if (Get-Command doxygen -ErrorAction SilentlyContinue) {
        return (Get-Command doxygen).Source
    }
    foreach ($p in @(
        'C:\Program Files\doxygen\bin\doxygen.exe',
        'C:\ProgramData\chocolatey\bin\doxygen.exe'
    )) {
        if (Test-Path -LiteralPath $p) { return $p }
    }
    return $null
}

function Find-Buck2 {
    if ($env:BUCK2 -and (Test-Path -LiteralPath $env:BUCK2)) {
        return (Resolve-Path -LiteralPath $env:BUCK2).Path
    }
    $cmd = Get-Command buck2 -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    $local = Join-Path (Resolve-Path (Join-Path $PSScriptRoot '..')).Path 'tools\buck2.exe'
    if (Test-Path -LiteralPath $local) { return $local }
    return $null
}

function Find-Sccache {
    if ($env:SCCACHE -and (Test-Path -LiteralPath $env:SCCACHE)) {
        return (Resolve-Path -LiteralPath $env:SCCACHE).Path
    }
    $cmd = Get-Command sccache -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return $null
}

# vcvars64.bat of the newest installed VS 2022+ with the C++ x64 toolset.
# Overridable with $env:VCVARS64 (full path to any vcvars batch file).
function Find-VcVars64 {
    if ($env:VCVARS64 -and (Test-Path -LiteralPath $env:VCVARS64)) {
        return (Resolve-Path -LiteralPath $env:VCVARS64).Path
    }
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path -LiteralPath $vswhere) {
        $found = & $vswhere -latest -products * `
            -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
            -find 'VC\Auxiliary\Build\vcvars64.bat' 2>$null
        foreach ($candidate in @($found)) {
            if ($candidate -and (Test-Path -LiteralPath $candidate)) { return $candidate }
        }
    }
    return $null
}

# sccache is opt-in: the cache is used only when SCCACHE_DIR is set. The server
# is started once here because ~8 parallel cl.exe wrappers racing to spawn it
# can lose the first connections (WSAECONNRESET) and fail the build.
function Start-SccacheServer {
    if (-not $env:SCCACHE_DIR) { return }
    $scc = Find-Sccache
    if (-not $scc) {
        Write-Host "SCCACHE_DIR задан, но sccache не найден — компиляция без кэша" -ForegroundColor Yellow
        return
    }
    # Server-side setting: it is fixed when the server starts, and without an
    # explicit value sccache falls back to 10 GiB, which this tree outgrows.
    if (-not $env:SCCACHE_CACHE_SIZE) { $env:SCCACHE_CACHE_SIZE = '25G' }
    & $scc --start-server 2>&1 | Out-Null
}

function Invoke-Buck {
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) {
        Write-Error "buck2 не найден. Добавь его в PATH, положи tools/buck2.exe или задай `$env:BUCK2."
        exit 1
    }
    & $buck @args
    exit $LASTEXITCODE
}

if ($MyInvocation.InvocationName -ne '.') {
    $action = $args[0]
    $rest = @()
    if ($args.Count -gt 1) { $rest = $args[1..($args.Count - 1)] }
    switch ($action) {
        'buck' { Invoke-Buck @rest }
        default {
            Write-Error "usage: tools/dev.ps1 buck <buck2 args>"
            exit 2
        }
    }
}
