# tools/codegen-gen.ps1 — shared codegen pipeline helpers (SAM-132/K0).
#
# Dot-source from just recipes: . ./tools/codegen-gen.ps1
# Every generated header carries the unified banner
# `// Сгенерировано: just gen (IR <hash>, Dota build <N>). Не править.`
# The helpers below compute its two values deterministically from the tree:
#   IR hash    = sha256 over the normalized CUE snapshot (every
#                tools/codegen-cue/*.cue, sorted by path, CR bytes stripped
#                so Windows/Unix agree on LF); first 16 hex chars.
#   Dota build = source2-dump/EXPECTED_REVISION (committed pin).
# `just gen` passes both as --ir-hash/--dota-build to every header emitter
# (codegen-rs requires them fail-closed via Args::banner()).

function Get-CodegenDotaBuild {
    $f = 'source2-dump/EXPECTED_REVISION'
    if (-not (Test-Path $f)) { throw "codegen: no $f (Dota build pin missing)" }
    $b = (Get-Content $f -Raw).Trim()
    if (-not $b) { throw "codegen: $f is empty" }
    return $b
}

function Get-CodegenIrHash {
    $files = @(Get-ChildItem 'tools/codegen-cue/*.cue' -Recurse | Sort-Object FullName)
    if ($files.Count -eq 0) { throw 'codegen: no tools/codegen-cue/*.cue files' }
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        foreach ($f in $files) {
            $arr = [byte[]]([IO.File]::ReadAllBytes($f.FullName) | Where-Object { $_ -ne 13 })
            if ($arr.Length -gt 0) { $sha.TransformBlock($arr, 0, $arr.Length, $null, 0) | Out-Null }
        }
        $sha.TransformFinalBlock([byte[]]@(), 0, 0) | Out-Null
        # Read before Dispose(): .NET clears Hash on dispose.
        $hash = $sha.Hash
    } finally { $sha.Dispose() }
    return (-join ($hash | ForEach-Object { $_.ToString('x2') })).Substring(0, 16)
}

function Get-CodegenBannerArgs {
    $h = Get-CodegenIrHash
    $b = Get-CodegenDotaBuild
    return @('--ir-hash', $h, '--dota-build', $b)
}

function Get-CodegenExe {
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    return $exe
}

# Hermetic families (SAM-132/K0): CUE exports + committed files only, no game
# data. Writes every header into $DestRoot (tree for `just gen`, temp dir for
# `just gen-check`). Fails closed on missing cue/exe/input.
function Invoke-CodegenHermeticGen {
    param([string]$DestRoot)
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { throw 'codegen: нет cue (go install cuelang.org/go/cmd/cue@latest)' }
    $exe = Get-CodegenExe
    if (-not (Test-Path $exe)) { throw "codegen: no $exe (сначала just codegen-rs-build)" }
    $bannerArgs = Get-CodegenBannerArgs
    $tmp = Join-Path ([IO.Path]::GetTempPath()) 'codegen-gen'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    function CueExp($expr, $file) {
        cue export ./tools/codegen-cue -e $expr --out json -f -o (Join-Path $tmp $file)
        if ($LASTEXITCODE -ne 0) { throw "codegen: cue export -e $expr failed" }
        return (Join-Path $tmp $file)
    }
    $routing = CueExp 'routing' 'routing.json'
    & $exe @bannerArgs --ir $routing --out (Join-Path $DestRoot 'entity_scan_families.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: scan-families failed' }
    $manifests = CueExp 'manifests' 'manifests.json'
    & $exe @bannerArgs --emit script-config --ir $manifests --script 'easy' --out (Join-Path $DestRoot 'easy_config.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: script-config failed' }
    $convars = CueExp 'canonicalConvars' 'canonical_convars.json'
    & $exe @bannerArgs --emit convars --convars $convars --out (Join-Path $DestRoot 'convars.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: convars failed' }
    $concommands = CueExp 'canonicalConCommands' 'canonical_concommands.json'
    & $exe @bannerArgs --emit concommands --concommands $concommands --out (Join-Path $DestRoot 'concommands.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: concommands failed' }
    $orders = CueExp 'canonicalOrders' 'canonical_orders.json'
    & $exe @bannerArgs --emit orders --out-dir $DestRoot --orders $orders --schema-enums (Join-Path $DestRoot 'schema_enums_server.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: orders failed' }
    $views = CueExp 'schemaViews' 'schema_views.json'
    $tables = CueExp 'classTables' 'class_tables.json'
    & $exe @bannerArgs --emit schema-views --schema-views $views --class-tables $tables --out (Join-Path $DestRoot 'schema_views.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: schema-views failed' }
    $gcmsgs = CueExp 'gcMessages' 'gc_messages.json'
    & $exe @bannerArgs --emit gc-messages --gc-messages $gcmsgs --protobuf-fields (Join-Path $DestRoot 'protobuf_fields.gen.hpp') --schema-enums (Join-Path $DestRoot 'schema_enums_server.gen.hpp') --out (Join-Path $DestRoot 'protobuf_messages.gen.hpp') --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: gc-messages failed' }
    Write-Host "ok codegen hermetic families -> $DestRoot" -ForegroundColor Green
}

# SAM-145/K12a: Visual Studio debugger visualizer. Rendered from the fixed
# template in codegen-rs (src/natvis.rs), fail-closed against the committed
# ID enums in domain_ids.gen.hpp. DestNatvis is a fixed SDK-side path for
# `just gen` and a temp file for `just gen-check` (same call, diffed).
function Invoke-CodegenNatvisGen {
    param([string]$DestNatvis)
    $ErrorActionPreference = 'Stop'
    $exe = Get-CodegenExe
    if (-not (Test-Path $exe)) { throw "codegen: no $exe (сначала just codegen-rs-build)" }
    $bannerArgs = Get-CodegenBannerArgs
    & $exe @bannerArgs --emit natvis --domain-ids 'sdk/include/dota/generated/domain_ids.gen.hpp' --out $DestNatvis --strict
    if ($LASTEXITCODE -ne 0) { throw 'codegen: natvis failed' }
    Write-Host "ok codegen natvis -> $DestNatvis" -ForegroundColor Green
}

# Live-oracle families: VPK dump (FENTANYL_VPK_DIR) and schema dump
# (FENTANYL_DUMP_DIR). Skipped loudly when the oracle is absent (CI has no
# game files); `just gen-check` reports them as skipped, never as passed.
function Invoke-CodegenLiveGen {
    param([string]$DestRoot)
    $ErrorActionPreference = 'Stop'
    $exe = Get-CodegenExe
    $bannerArgs = Get-CodegenBannerArgs
    $tmp = Join-Path ([IO.Path]::GetTempPath()) 'codegen-gen'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $vpk = $env:FENTANYL_VPK_DIR
    $skipped = @()
    if ($vpk -and (Test-Path $vpk)) {
        $canon = Join-Path $tmp 'canonical_special_keys.json'
        cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canon
        if ($LASTEXITCODE -ne 0) { throw 'codegen: cue export canonicalSpecialKeys failed' }
        $kinds = Join-Path $tmp 'special_kind_tables.json'
        cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kinds
        if ($LASTEXITCODE -ne 0) { throw 'codegen: cue export specialKindTables failed' }
        $prev = Join-Path $DestRoot 'special_kinds.gen.hpp'
        $emitArgs = @('--emit', 'special-kinds', '--canonical', $canon, '--canonical-kinds', $kinds,  '--vpk-dir', $vpk, '--out', $prev, '--strict')
        if (Test-Path 'third_party/wrapper-master.zip') { $emitArgs += @('--wrapper-zip', 'third_party/wrapper-master.zip') }
        & $exe @bannerArgs @emitArgs
        if ($LASTEXITCODE -ne 0) { throw 'codegen: special-kinds failed' }
        & $exe @bannerArgs --emit ability-specials --vpk-dir $vpk --out (Join-Path $DestRoot 'ability_specials.gen.hpp') --strict
        if ($LASTEXITCODE -ne 0) { throw 'codegen: ability-specials failed' }
    } else { $skipped += @('special-kinds', 'ability-specials (нет FENTANYL_VPK_DIR)') }
    $dump = $env:FENTANYL_DUMP_DIR
    if ($dump -and (Test-Path $dump)) {
        & $exe @bannerArgs --emit protobuf --dump-dir $dump --out (Join-Path $DestRoot 'protobuf_fields.gen.hpp') --strict
        if ($LASTEXITCODE -ne 0) { throw 'codegen: protobuf failed' }
    } else { $skipped += @('protobuf (нет FENTANYL_DUMP_DIR)') }
    if ($skipped.Count -gt 0) { Write-Host ("codegen: пропущены live-семейства: " + ($skipped -join ', ')) -ForegroundColor Yellow }
    else { Write-Host "ok codegen live families -> $DestRoot" -ForegroundColor Green
    }
}

# SAM-135/K1: deterministic build/codegen-report.md (gitignored build
# artifact). Hermetic inputs + committed headers; VPK only when the oracle
# exists. The Rust emitter prints the one-line summary with the path.
function Invoke-CodegenReport {
    param([string]$DestReport)
    $ErrorActionPreference = 'Stop'
    $exe = Get-CodegenExe
    if (-not (Test-Path $exe)) { throw "codegen: no $exe (сначала just codegen-rs-build)" }
    $bannerArgs = Get-CodegenBannerArgs
    $tmp = Join-Path ([IO.Path]::GetTempPath()) 'codegen-gen'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    function CueExp($expr, $file) {
        cue export ./tools/codegen-cue -e $expr --out json -f -o (Join-Path $tmp $file)
        if ($LASTEXITCODE -ne 0) { throw "codegen: cue export -e $expr failed" }
        return (Join-Path $tmp $file)
    }
    $canon = CueExp 'canonicalSpecialKeys' 'rep_special_keys.json'
    $kinds = CueExp 'specialKindTables' 'rep_kind_tables.json'
    $abs = CueExp 'canonicalAbilities' 'rep_abilities.json'
    $heroes = CueExp 'canonicalHeroes' 'rep_heroes.json'
    $items = CueExp 'canonicalItems' 'rep_items.json'
    $buffs = CueExp 'canonicalBuffs' 'rep_buffs.json'
    $modstates = CueExp 'modifierStates' 'rep_modifier_states.json'
    $abmods = CueExp 'abilityModifiers' 'rep_ability_modifiers.json'
    $emitArgs = @('--emit', 'codegen-report', '--canonical', $canon, '--canonical-kinds', $kinds,  '--canonical-abilities', $abs, '--canonical-heroes', $heroes, '--canonical-items', $items, '--canonical-buffs', $buffs, '--modifier-states', $modstates, '--ability-modifiers', $abmods, '--domain-ids', 'sdk/include/dota/generated/domain_ids.gen.hpp', '--out', $DestReport)
    if (Test-Path 'third_party/wrapper-master.zip') { $emitArgs += @('--wrapper-zip', 'third_party/wrapper-master.zip') }
    if ($env:FENTANYL_VPK_DIR -and (Test-Path $env:FENTANYL_VPK_DIR)) { $emitArgs += @('--vpk-dir', $env:FENTANYL_VPK_DIR) }
    & $exe @bannerArgs @emitArgs
    if ($LASTEXITCODE -ne 0) { throw 'codegen: codegen-report failed' }
    Write-Host "ok codegen report -> $DestReport" -ForegroundColor Green
}
