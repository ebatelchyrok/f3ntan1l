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

function Invoke-Buck {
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
