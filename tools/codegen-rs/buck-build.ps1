# Buck hermetic build for codegen-rs: cargo --offline from the vendored tree.
# Usage (genrule only; developers use `just codegen-rs-build`):
#   pwsh -NoLogo -NoProfile -File buck-build.ps1 [-SrcDir <crate sources> | -SrcMarker <file inside crate root>] -Out <codegen-rs.exe path>
# Without -SrcDir/-SrcMarker the script's own directory is the crate root
# (dev-loop fallback only: under Buck2 $PSScriptRoot is the materialized
# script's own dir, NOT the crate root — the genrule passes -SrcMarker).
# Sources are copied to scratch first: the sandbox may expose them read-only
# (or as store symlinks), while cargo always needs a writable tree next to
# Cargo.toml. Network is never touched (--offline --frozen + vendor/).
param(
    [Parameter(Mandatory = $false)][string]$SrcDir = "",
    [Parameter(Mandatory = $false)][string]$SrcMarker = "",
    [Parameter(Mandatory = $true)][string]$Out
)
$ErrorActionPreference = 'Stop'

# Crate root resolution: explicit dir wins; otherwise derive it from a marker
# file inside the root (the genrule passes $(location :codegen_rs[Cargo.toml]),
# i.e. the materialized Cargo.toml alongside src/ and vendor/ — never a lone
# export_file location, whose parent holds only that one file).
# $PSScriptRoot is only a dev-loop fallback.
if ([string]::IsNullOrWhiteSpace($SrcDir)) {
    if (-not [string]::IsNullOrWhiteSpace($SrcMarker)) {
        $SrcDir = Split-Path -Parent $SrcMarker
    } else {
        $SrcDir = $PSScriptRoot
    }
}
# $(location ...) may expand to a cell-relative path while the action runs
# elsewhere: anchor it exactly like $Out below.
if (-not [IO.Path]::IsPathRooted($SrcDir)) { $SrcDir = Join-Path (Get-Location).Path $SrcDir }

# Fail fast when the marker did not resolve to a full crate root (e.g. a lone
# exported file): cargo needs Cargo.toml, src/ and vendor/ side by side.
foreach ($need in @('Cargo.toml', 'src', 'vendor')) {
    if (-not (Test-Path (Join-Path $SrcDir $need))) { Write-Error "crate root incomplete at ${SrcDir}: missing $need (pass -SrcMarker for a file inside the full crate tree, not a lone exported file)"; exit 1 }
}

# Buck passes $OUT relative to the action working directory, but this script
# Push-Locations into scratch below: pin it to an absolute path first.
$actionRoot = (Get-Location).Path
$outPath = if ([IO.Path]::IsPathRooted($Out)) { $Out } else { Join-Path $actionRoot $Out }

$scratch = Join-Path ([IO.Path]::GetTempPath()) ('codegen-rs-buck-' + [Guid]::NewGuid().ToString('N'))
$srcCopy = Join-Path $scratch 'src'
$targetDir = Join-Path $scratch 'target'
$cargoHome = Join-Path $scratch 'cargo-home'
New-Item -ItemType Directory -Force $srcCopy, $targetDir, $cargoHome | Out-Null
try {
    Copy-Item (Join-Path $SrcDir '*') $srcCopy -Recurse -Force
    # Dotfiles (e.g. .cargo-checksum.json) are easy to lose in globs and
    # copies alike; fail loudly if the vendor tree is incomplete.
    $missing = Get-ChildItem $srcCopy/vendor -Recurse -Filter '.cargo-checksum.json' -Force | Measure-Object | Select-Object -ExpandProperty Count
    $crates = Get-ChildItem (Join-Path $SrcDir 'vendor') -Directory | Measure-Object | Select-Object -ExpandProperty Count
    if ($missing -ne $crates) { Write-Error "vendor tree incomplete: $missing checksums for $crates crates"; exit 1 }
    Push-Location $srcCopy
    $env:CARGO_HOME = $cargoHome
    $env:CARGO_TARGET_DIR = $targetDir
    $env:CARGO_NET_OFFLINE = 'true'
    $cargo = (Get-Command cargo -ErrorAction SilentlyContinue).Source
    if (-not $cargo) {
        $cargo = Join-Path $env:USERPROFILE '.cargo\bin\cargo.exe'
    }
    if (-not (Test-Path $cargo)) { Write-Error 'cargo not found (PATH or %USERPROFILE%\.cargo\bin)'; exit 1 }
    & $cargo build --release --offline --locked --frozen 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = Join-Path $targetDir 'release\codegen-rs.exe'
    if (-not (Test-Path $exe)) { Write-Error "cargo did not produce $exe"; exit 1 }
    $dest = Split-Path -Parent $outPath
    if ($dest -and -not (Test-Path $dest)) { New-Item -ItemType Directory -Force $dest | Out-Null }
    Copy-Item $exe $outPath -Force
    if (-not (Test-Path $outPath)) { Write-Error "copy to $outPath failed"; exit 1 }
} finally {
    Pop-Location
    Remove-Item -Recurse -Force $scratch -ErrorAction SilentlyContinue
}
exit 0
