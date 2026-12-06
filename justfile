# Fentanyl — короткие команды из корня репозитория.
#
# Откуда берутся данные (ничего не прописано путём к чужой машине):
#   свежий каталог source2-dump/schema-dump/<игра>/
#   source2-dump/patterns.json          сигнатуры, без RVA
#   dota2dumped-main/                   субмодуль GitHub, интерфейсы
#   tools/codegen-cue/                  курируемые данные кодогена (CUE)
#
# С чего начать:
#   just                  список команд
#   just doctor           что видно инструментам
#   just fenv-schema      снять схему с запущенной Dota 2 (свой дампер)
#   just codegen-rs-check кодоген: cue + rust render + паритет
#   just verify           проверка сборки

set shell := ["pwsh", "-NoLogo", "-NoProfile", "-Command"]
set windows-shell := ["pwsh", "-NoLogo", "-NoProfile", "-Command"]

alias b := build
alias t := test
alias v := verify

# Список команд.

default:
    @just --list

# Инструменты и входные данные генераторов.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
doctor:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Continue'
    function Show($label, $value) { Write-Host ("{0,-16}{1}" -f $label, $value) }

    Write-Host "Toolchain" -ForegroundColor Cyan
    Show "just" (just --version)
    $buck = Find-Buck2
    Show "buck2" ($(if ($buck) { $buck } else { 'MISSING (PATH, tools/buck2.exe или $env:BUCK2)' }))
    Show "pwsh" ($PSVersionTable.PSVersion.ToString())
    $scc = Find-Sccache
    Show "sccache" ($(if ($scc) { "$scc ($(& $scc --version | Select-Object -First 1))" } else { 'нет (опционально: choco install sccache)' }))
    Show "SCCACHE_DIR" ($(if ($env:SCCACHE_DIR) { "$env:SCCACHE_DIR  (кэш включён для just build*)" } else { 'не задан — компиляция без кэша' }))
    $vcvars = Find-VcVars64
    Show "vcvars64" ($(if ($vcvars) { $vcvars } else { 'нет (нужен для just fenv-schema-build)' }))
    $ninja = Get-Command ninja -ErrorAction SilentlyContinue
    Show "ninja" ($(if ($ninja) { $ninja.Source } else { 'нет (choco install ninja)' }))
    $cl = Get-Command cl.exe -ErrorAction SilentlyContinue
    Show "cl.exe" ($(if ($cl) { $cl.Source } else { 'не в PATH, его подставит тулчейн Buck' }))
    $doxy = Find-Doxygen
    if ($doxy) {
        $ver = & $doxy --version 2>&1 | Select-Object -First 1
        Show "doxygen" "$doxy ($ver)"
    } else {
        Show "doxygen" "нет (опционально: choco install doxygen)"
    }

    Write-Host "`nВходы генерации" -ForegroundColor Cyan
    Show "dota2dumped" $(if (Test-Path 'dota2dumped-main/hpp') { 'dota2dumped-main/hpp' } else { 'нет' })
    Show "patterns.json" $(if (Test-Path 'source2-dump/patterns.json') { 'source2-dump/patterns.json' } else { 'нет' })
    $dumps = Get-ChildItem 'source2-dump/schema-dump' -Directory -ErrorAction SilentlyContinue |
        Sort-Object LastWriteTime -Descending
    if ($dumps) {
        Show "свежий дамп" ("{0}  ({1:yyyy-MM-dd HH:mm})" -f $dumps[0].Name, $dumps[0].LastWriteTime)
        $dumps | Select-Object -Skip 1 | ForEach-Object {
            Show "" ("{0}  ({1:yyyy-MM-dd HH:mm})" -f $_.Name, $_.LastWriteTime)
        }
    } else {
        Show "свежий дамп" "нет source2-dump/schema-dump/*  (just fenv-schema)"
    }
    foreach ($envName in 'FENTANYL_DUMP_DIR','FENTANYL_DOTA2DUMPED_DIR','FENTANYL_VPK_DIR','FENTANYL_WRAPPER_ZIP','BUCK2') {
        $val = [Environment]::GetEnvironmentVariable($envName)
        if ($val) { Show $envName $val }
    }


# Дефолтная сборка: host + все плагины (DLL и COFF) + тесты; всё дерево — build-all.
build:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //host:fentanyl_host //plugins:all_plugins_dll //plugins:all_plugins_coff //tests/... --show-output

# Всё, что Buck находит в репозитории (шире build: включает кодоген и прочее).
build-all:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //... --show-output


# Только host DLL.
build-host:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //host:fentanyl_host --show-output

# Все плагины. Список берётся из plugins/*.cpp, руками его не вести.
build-plugins:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //plugins:all_plugins_dll //plugins:all_plugins_coff --show-output

# Тесты.
build-tests:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //tests/... --show-output

# Host-only hooking smoke tests (in-process only, no game, no RVA).
# Duties split: safetyhook owns inline + mid-function hooks, PolyHook owns
# VMT + IAT hooks; hardhooks_smoke_test proves McDota's HardHooks pattern
# (libhat pattern -> address -> safetyhook install/toggle/RAII) on the
# adopted stack. Runs all four smoke binaries; every one must print PASS.
hooks-smoke:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:safetyhook_smoke_test
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:polyhook_smoke_test
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:polyhook_iat_smoke
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:hardhooks_smoke_test

# Какие цели плагинов видит Buck.
plugins:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck targets //plugins/...

# Фундамент дампера: отдельная C++20-утилита source2-dump/fenv-schema (CMake + MSVC).
# just fenv-schema-build
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema-build:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    $src = 'source2-dump/fenv-schema'
    $bld = Join-Path $src 'build'
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        Write-Error 'cmake не найден в PATH (нужны CMake 3.20+ и MSVC x64)'
        exit 1
    }
    $cache = @()
    if ($env:SCCACHE_DIR) {
        Start-SccacheServer
        $sccache = Find-Sccache
        if ($sccache) { $cache = @("-DCMAKE_CXX_COMPILER_LAUNCHER=$sccache") }
        else { Write-Host "SCCACHE_DIR задан, но sccache не найден — сборка без кэша" -ForegroundColor Yellow }
    }
    cmake -S $src -B $bld -G "Visual Studio 17 2022" -A x64 @cache
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cmake --build $bld --config Release --parallel
    exit $LASTEXITCODE

# Детерминированный IR по DLL игры (пишет source2-dump/fenv-schema/build/fenv-ir.json).
# just fenv-schema [--module schemasystem.dll] [--bin-dir <dir>] [--compact]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema *args="":
    $exe = 'source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe'
    if (-not (Test-Path $exe)) { Write-Error "нет $exe (сначала just fenv-schema-build)"; exit 1 }
    $out = 'source2-dump/fenv-schema/build/fenv-ir.json'
    & $exe scan --out $out {{args}}
    exit $LASTEXITCODE

# Самопроверка утилиты: schemasystem.dll + localize.dll, детерминизм JSON, отсутствие загрузки DLL.
# just fenv-schema-self-test [--bin-dir <dir>] [--verbose]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema-self-test *args="":
    $exe = 'source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe'
    if (-not (Test-Path $exe)) { Write-Error "нет $exe (сначала just fenv-schema-build)"; exit 1 }
    & $exe self-test {{args}}
    exit $LASTEXITCODE

# Живой дамп: manual-map fenv-schema-worker.dll в клиент Dota 2, ожидание
# %TEMP%\fenv-ir.json + %TEMP%\fenv-schema-done, проверка IR.
# just fenv-schema-dump [--dry-run | --self-test | --self-inject] [--unmap]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema-dump *args="":
    $exe = 'source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe'
    if (-not (Test-Path $exe)) { Write-Error "нет $exe (сначала just fenv-schema-build)"; exit 1 }
    & $exe dump {{args}}
    exit $LASTEXITCODE


# Собрать и прогнать headless-тесты SDK.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
test:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }

    $targets = @(
        '//host:fentanyl_host',
        '//tests:fentanyl_sdk_tests',
        '//tests:test_omni_plugin_dll',
        '//tests:test_omni_plugin_obj',
        '//plugins:safe_auto_farmer_dll',
        '//plugins:safe_auto_farmer_obj',
        '//plugins:sam68_tinker_farm_dll',
        '//plugins:sam68_tinker_farm_obj',
        '//plugins:sam68_stacker_dll',
        '//plugins:sam68_stacker_obj',
        '//plugins:sam68_ward_tri_dll',
        '//plugins:sam68_ward_tri_obj'
    )
    $lines = & $buck build @targets --show-output
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $paths = @{}
    foreach ($line in $lines) {
        if ($line -match '^(root//\S+|//\S+)\s+(.+)$') {
            $paths[$Matches[1] -replace '^root', ''] = $Matches[2].Trim('"')
        }
    }
    function Output([string]$target) {
        if (-not $paths.ContainsKey($target)) { throw "Buck не отдал путь для $target" }
        return (Resolve-Path $paths[$target]).Path
    }

    & (Output '//tests:fentanyl_sdk_tests') `
        --host-dll   (Output '//host:fentanyl_host') `
        --test-dll   (Output '//tests:test_omni_plugin_dll') `
        --test-obj   (Output '//tests:test_omni_plugin_obj') `
        --farmer-dll (Output '//plugins:safe_auto_farmer_dll') `
        --farmer-obj (Output '//plugins:safe_auto_farmer_obj') `
        --sam68-tinker-dll  (Output '//plugins:sam68_tinker_farm_dll') `
        --sam68-tinker-obj  (Output '//plugins:sam68_tinker_farm_obj') `
        --sam68-stacker-dll (Output '//plugins:sam68_stacker_dll') `
        --sam68-stacker-obj (Output '//plugins:sam68_stacker_obj') `
        --sam68-ward-dll    (Output '//plugins:sam68_ward_tri_dll') `
        --sam68-ward-obj    (Output '//plugins:sam68_ward_tri_obj')
    exit $LASTEXITCODE


# Полная проверка: гигиена SDK, сборка, COFF, тесты.
# (Python-гейты бейзлайнов/раскладки удалены вместе с Python-слоем;
# детерминизм кодогена покрывает just codegen-rs-check.)
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
verify:
    $ErrorActionPreference = 'Stop'
    python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just fn-budget-check
    exit $LASTEXITCODE


# Удалить артефакты Buck и кэш Python.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
clean:
    . ./tools/dev.ps1
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    & $buck clean
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    if (Test-Path 'tools/__pycache__') { Remove-Item -Recurse -Force 'tools/__pycache__' }
    if (Test-Path '.ruff_cache') { Remove-Item -Recurse -Force '.ruff_cache' }

# ---- Rust codegen gates (codegen-rs is the single producer) ----
# Build the Rust codegen binary (hermetic vendored offline build).
# just codegen-rs-build
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-build:
    $ErrorActionPreference = 'Stop'
    cargo build --locked --offline --manifest-path tools/codegen-rs/Cargo.toml
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok codegen-rs build" -ForegroundColor Green
    exit 0

# Rust codegen unit tests + fmt gate.
# just codegen-rs-test
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-test:
    $ErrorActionPreference = 'Stop'
    cargo fmt --manifest-path tools/codegen-rs/Cargo.toml --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cargo test --locked --offline --manifest-path tools/codegen-rs/Cargo.toml
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok codegen-rs tests" -ForegroundColor Green
    exit 0

# CUE validity gate: vet + every expression must evaluate to JSON.
# just cue-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
cue-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    cue vet ./tools/codegen-cue
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'cue-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    foreach ($e in @('canonicalSpecialKeys','canonicalItems','canonicalAbilities','canonicalAbilityClasses','canonicalHeroes','canonicalBuffs','specialKindTables','classTables','schemaTables','gameTables','unitTables','canonicalOrders','canonicalConvars','canonicalConCommands','routing','manifests')) {
        cue export ./tools/codegen-cue -e $e --out json -f -o (Join-Path $tmp ($e + '.json'))
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    }
    Write-Host "ok cue vet + exports" -ForegroundColor Green
    exit 0

# Entity-scan routing parity: Rust render must match the committed header.
# just codegen-rs-parity
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-parity:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'codegen-rs-parity'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $irJson = Join-Path $tmp 'ir.json'
    $scanOut = Join-Path $tmp 'scan.gen.hpp'
    Write-Host "==> cue export routing IR" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e routing --out json -f -o $irJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> rust render" -ForegroundColor Cyan
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    & $exe --ir $irJson --out $scanOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($scanOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/entity_scan_families.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'parity FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok parity byte-exact vs entity_scan_families.gen.hpp" -ForegroundColor Green
    exit 0

# Full Rust codegen gate: cue-check + build + tests + parity.
# just codegen-rs-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-check:
    $ErrorActionPreference = 'Stop'
    just cue-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just codegen-rs-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just codegen-rs-parity
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-config-verify
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok codegen-rs-check (cue + build + tests + parity + gen-config)" -ForegroundColor Green
    exit 0

# Script config: CUE manifest -> typed dota::script::config struct.
# Installs sdk/include/dota/generated/<name>_config.gen.hpp.
# just gen-config <name>
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-config name:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'gen-config'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $irJson = Join-Path $tmp 'manifests.json'
    cue export ./tools/codegen-cue -e manifests --out json -f -o $irJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    & $exe --emit script-config --ir $irJson --script '{{name}}' --out 'sdk/include/dota/generated/{{name}}_config.gen.hpp' --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok gen-config {{name}} installed" -ForegroundColor Green
    exit 0

# Script config verify: Rust render must match the committed header.
# just gen-config-verify [name]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-config-verify name="easy":
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'gen-config-verify'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $irJson = Join-Path $tmp 'manifests.json'
    $rsOut = Join-Path $tmp '{{name}}.gen.hpp'
    cue export ./tools/codegen-cue -e manifests --out json -f -o $irJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    & $exe --emit script-config --ir $irJson --script '{{name}}' --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/{{name}}_config.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'gen-config-verify FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok {{name}} config matches committed header" -ForegroundColor Green
    exit 0

# Wrapper ability-facade coverage (SAM-51). Every @WrapperClass ability in
# third_party/wrapper-master.zip must resolve to a generated facade in
# sdk/include/dota/generated/{abilities,heroes}/*.gen.hpp — directly by
# normalized class name, or through canonicalAbilityClasses pins (norm ->
# cls, e.g. tinkermarchofthemachines -> TinkerMarch). Anything else must be
# listed in tools/codegen-cue/canonical_wrapper.cue
# (wrapperCoverage.excludedAbilities) with a reason. Offline and
# deterministic: compares the committed wrapper snapshot against the
# committed headers. just wrapper-coverage-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
wrapper-coverage-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $zip = 'third_party/wrapper-master.zip'
    if (-not (Test-Path $zip)) { Write-Error "нет $zip"; exit 1 }
    $exJson = Join-Path $env:TEMP 'wrapper-coverage-exclusions.json'
    cue export ./tools/codegen-cue -e wrapperCoverage --out json -f -o $exJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $excluded = @((Get-Content $exJson -Raw | ConvertFrom-Json).excludedAbilities)
    $pinsJson = Join-Path $env:TEMP 'wrapper-coverage-pins.json'
    cue export ./tools/codegen-cue -e canonicalAbilityClasses --out json -f -o $pinsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $pinmap = @{}
    foreach ($p in (Get-Content $pinsJson -Raw | ConvertFrom-Json)) { $pinmap[$p.norm] = ($p.cls.ToLower() -replace '[^a-z0-9]', '') }
    $tmp = Join-Path $env:TEMP 'wrapper-coverage'
    $wroot = Join-Path $tmp 'w'
    if (Test-Path $wroot) { Remove-Item $wroot -Recurse -Force }
    Expand-Archive -Path $zip -DestinationPath $wroot -Force
    $norm = { param($s) ($s.ToLower() -replace '[^a-z0-9]', '') }
    $wrapper = Get-ChildItem (Join-Path $wroot 'wrapper-master/wrapper/Objects/Abilities') -Filter '*.ts' -Recurse | Where-Object { $_.Name -ne 'index.ts' -and $_.FullName -notmatch '\\Base\\' } | ForEach-Object { $m = Select-String -Path $_.FullName -Pattern '@WrapperClass\("([^"]+)"\)' | Select-Object -First 1; if ($m) { &$norm $m.Matches.Groups[1].Value } } | Sort-Object -Unique
    $generated = Select-String -Path 'sdk/include/dota/generated/abilities/*.gen.hpp','sdk/include/dota/generated/heroes/*.gen.hpp' -Pattern '^class (\w+)' | ForEach-Object { &$norm $_.Matches.Groups[1].Value } | Sort-Object -Unique
    $uncovered = @($wrapper | Where-Object {
        $w = $_
        if ($w -in $generated) { return $false }
        if ($w -in $excluded) { return $false }
        if ($pinmap.ContainsKey($w) -and ($pinmap[$w] -in $generated)) { return $false }
        return $true
    })
    Remove-Item $wroot -Recurse -Force -ErrorAction SilentlyContinue
    if ($uncovered.Count -gt 0) {
        Write-Error ("wrapper-coverage-check FAIL: {0} wrapper abilities without generated facade: {1}" -f $uncovered.Count, ($uncovered -join ', '))
        exit 1
    }
    Write-Host ("ok wrapper coverage: {0} wrapper abilities, all have generated facades ({1} excluded)" -f $wrapper.Count, $excluded.Count) -ForegroundColor Green
    exit 0

# Codegen input registry (SAM-49). Every codegen-rs CLI input must be listed
# in tools/codegen-cue/canonical_inputs.cue with its single allowed source
# (cue = curated CUE export; anything else = live dump/VPK, committed repo
# file, legacy lua probe output, emitter pipeline, or plain CLI). Adding a
# new --flag without a manifest entry fails here. just codegen-inputs-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-inputs-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $manJson = Join-Path $env:TEMP 'codegen-inputs.json'
    cue export ./tools/codegen-cue -e codegenInputs --out json -f -o $manJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $manifest = @((Get-Content $manJson -Raw | ConvertFrom-Json) | ForEach-Object { $_.flag })
    $binary = @(Select-String -Path 'tools/codegen-rs/src/main.rs' -Pattern '"--([a-z-]+)" =>' | ForEach-Object { '--' + $_.Matches.Groups[1].Value } | Sort-Object -Unique)
    $missing = @($binary | Where-Object { $_ -notin $manifest })
    $stale = @($manifest | Where-Object { $_ -notin $binary })
    if ($missing.Count -gt 0) { Write-Error ("codegen-inputs-check FAIL: undocumented codegen-rs inputs: {0}" -f ($missing -join ', ')); exit 1 }
    if ($stale.Count -gt 0) { Write-Error ("codegen-inputs-check FAIL: manifest lists removed inputs: {0}" -f ($stale -join ', ')); exit 1 }
    Write-Host ("ok codegen inputs registry: {0} flags, all sourced" -f $binary.Count) -ForegroundColor Green
    exit 0

# VScript API coverage (SAM-50). Every p*-disposition.tsv row marked `facade`
# must resolve to an implemented symbol: `path::..::Symbol` rows must define
# Symbol (callable) in that sdk header; `path:line` rows must mention the row
# name near the pinned line. Offline and deterministic: compares the committed
# sweep/disposition review against the committed headers. just vscript-coverage-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
vscript-coverage-check:
    $ErrorActionPreference = 'Stop'
    $rows = @()
    foreach ($f in @('p1_disposition','p2_disposition','p3_disposition','p4_disposition','p5_disposition')) {
        $rows += Import-Csv -Delimiter "`t" -Path "source2-dump/vscript-api/$f.tsv"
    }
    $fac = @($rows | Where-Object { $_.disposition -eq 'facade' })
    $missing = @()
    foreach ($r in $fac) {
        $t = $r.target
        if ($t -match '^(\S+\.hpp):(\d+)\s*(.*)$') {
            $file = 'sdk/include/' + $Matches[1]
            $ln = [int]$Matches[2]
            if (-not (Test-Path $file)) { $missing += @($r.name + ' [missing file ' + $file + ']'); continue }
            $ctx = Get-Content $file | Select-Object -Skip ([Math]::Max(0, $ln - 16)) -First 31
            if (-not ($ctx -match ('\b' + [regex]::Escape($r.name) + '\b'))) { $missing += @($r.name + ' [not found near ' + $file + ':' + $ln + ']') }
            continue
        }
        $head = ($t -split '[\s(]')[0]
        $di = $head.IndexOf('::')
        if ($di -lt 0) { $missing += @($r.name + ' [unparsable target]'); continue }
        $file = 'sdk/include/' + $head.Substring(0, $di)
        $sym = $head.Substring($head.LastIndexOf('::') + 2)
        if ([string]::IsNullOrEmpty($sym)) { $missing += @($r.name + ' [empty symbol]'); continue }
        if (-not (Test-Path $file)) { $missing += @($r.name + ' [missing file ' + $file + ']'); continue }
        $pat = '\b' + [regex]::Escape($sym) + '\s*\('
        $hit = Select-String -Path $file -Pattern $pat | Select-Object -First 1
        if (-not $hit) { $missing += @($r.name + ' [no ' + $sym + '(...) in ' + $file + ']') }
    }
    if ($missing.Count -gt 0) {
        Write-Error ("vscript-coverage-check FAIL: {0} facade rows without implementation: {1}" -f $missing.Count, (($missing | Select-Object -First 10) -join '; '))
        exit 1
    }
    Write-Host ("ok vscript coverage: {0} facade rows implemented" -f $fac.Count) -ForegroundColor Green
    exit 0

# fn:: granularity budgets (SAM-39/SAM-61, SDK-DESIGN-RU.md ch. 5.3): tier
# source totals must not grow, and every tiered header may only include the
# same or a lower tier (foundation crt/mem always allowed), proven over the
# TRANSITIVE closure: including a header must not pull more than its tier,
# directly or indirectly. SAM-61 removed all exemptions: no tiered header
# includes an umbrella; ext.hpp is deleted. $all intentionally pins the TOTAL
# fn/ source size (every fn/*.hpp: tiered plus the grandfathered core_stl.hpp
# umbrella, untiered variant.hpp and the ext.hpp tombstone) as an anti-growth
# pin, not a tier budget — "variant вне тирового учёта" (docs/fn_runtime.md
# §2) covers the T0/T1 sums and the tier rule, which stay tiered-only.
# The grandfathered core_stl.hpp itself is pinned to T0+T1+variant, and
# dota/omni.hpp must use granular fn/ headers (no umbrella edge).
# Direct <cmath>/<cstdio>/<algorithm>/<random>/<iostream> in fn/ headers is
# banned (round 2): scalar math via fn/math.hpp, strings via fn/strbuf.hpp,
# algorithms via fn/algo.hpp; the fn T2 dota/ edge stays abi_autogen.hpp
# (Jobs ABI) + units.hpp (Duration timeouts).
# Pins: T0 92112 + time.hpp (1818B measured) + churn slack = 96256;
# T1 unchanged (no T1 additions); all 296022 + time.hpp + math.hpp (1056B
# measured) + churn slack = 300118. Design end-state targets are T0 <= 25KB,
# T0+T1 <= 70KB, all <= 120KB (needs str slimming, variant relocation,
# consumer migration — tracked in docs/fn_runtime.md §2/§6, not this task).
# The check prints actuals: re-pin exact numbers from CI output if red.
# just fn-budget-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fn-budget-check:
    $ErrorActionPreference = 'Stop'
    $t0max = 96256
    $t1max = 108851
    $allmax = 300118
    $t0 = @('crt','mem','option','result','span','fn','defer','enum_flags','hash','bits','stop_token','time')
    $t1 = @('vec','flat_map','strbuf','ring_buffer','scratch_kv','fixed','bitset','algo','rand','sleeper','str','scratch')
    $t2 = @('exec','parallel','task','speculate','math')
    $tier = @{}
    foreach ($h in $t0) { $tier[$h] = 0 }
    foreach ($h in $t1) { $tier[$h] = 1 }
    foreach ($h in $t2) { $tier[$h] = 2 }
    $tier['crt'] = -1; $tier['mem'] = -1
    $s0 = 0; $s1 = 0
    $deps = @{}
    foreach ($h in ($t0 + $t1 + $t2)) {
        $deps[$h] = @(Select-String -Path "sdk/include/fn/$h.hpp" -Pattern '#include "fn/([a-z_]+)\.hpp"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique)
    }
    foreach ($h in ($t0 + $t1 + $t2)) {
        $f = "sdk/include/fn/$h.hpp"
        if (-not (Test-Path $f)) { Write-Error "fn-budget-check FAIL: missing sdk/include/fn/$h.hpp"; exit 1 }
        $s = (Get-Item $f).Length
        if ($tier[$h] -le 0) { $s0 += $s } elseif ($tier[$h] -eq 1) { $s1 += $s }
        $umbrella = Select-String -Path $f -Pattern '#include "fn/(core_stl|ext)\.hpp"' | Select-Object -First 1
        if ($umbrella) { Write-Error "fn-budget-check FAIL: tiered $h.hpp must not include an umbrella ($($umbrella.Line.Trim()))"; exit 1 }
        $sysBad = Select-String -Path $f -Pattern '#include <(cmath|cstdio|algorithm|random|iostream)>' | Select-Object -First 1
        if ($sysBad) { Write-Error "fn-budget-check FAIL: tiered $h.hpp must not include <$($sysBad.Matches.Groups[1].Value)> directly (use fn/math.hpp, fn/strbuf.hpp, fn/algo.hpp)"; exit 1 }
        $seen = @{}
        $queue = [System.Collections.Generic.List[string]]::new()
        $queue.Add($h)
        $qi = 0
        while ($qi -lt $queue.Count) {
            $cur = $queue[$qi]; $qi++
            if ($seen.ContainsKey($cur)) { continue }
            $seen[$cur] = $true
            if ($deps.ContainsKey($cur)) {
                foreach ($d in $deps[$cur]) { if (-not $seen.ContainsKey($d)) { $queue.Add($d) } }
            }
        }
        $seen.Remove($h)
        foreach ($d in $seen.Keys) {
            if ($d -eq 'core_stl' -or $d -eq 'ext') { continue }
            if (-not $tier.ContainsKey($d)) { Write-Error "fn-budget-check FAIL: $h.hpp pulls untiered fn/$d.hpp transitively"; exit 1 }
            if ($tier[$d] -gt $tier[$h]) { Write-Error "fn-budget-check FAIL: tier $($tier[$h]) file $h.hpp pulls higher-tier fn/$d.hpp transitively"; exit 1 }
        }
    }
    $grandfathered = @(Select-String -Path 'sdk/include/fn/core_stl.hpp' -Pattern '#include "fn/([a-z_]+)\.hpp"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique)
    foreach ($d in $grandfathered) {
        if ($d -eq 'variant') { continue }
        if (-not $tier.ContainsKey($d)) { Write-Error "fn-budget-check FAIL: grandfathered core_stl.hpp pulls untiered fn/$d.hpp"; exit 1 }
        if ($tier[$d] -gt 1) { Write-Error "fn-budget-check FAIL: grandfathered core_stl.hpp must stay within T0+T1, pulls tier $($tier[$d]) fn/$d.hpp"; exit 1 }
    }
    $omniUmbrella = Select-String -Path 'sdk/include/dota/omni.hpp' -Pattern '#include "(fn/core_stl|nx/core_stl|fn/ext)\.hpp"' | Select-Object -First 1
    if ($omniUmbrella) { Write-Error "fn-budget-check FAIL: dota/omni.hpp must use granular fn/ headers, not an umbrella ($($omniUmbrella.Line.Trim()))"; exit 1 }
    $all = (Get-ChildItem sdk/include/fn/*.hpp | Measure-Object Length -Sum).Sum
    Write-Host ("fn tiers: T0={0} (max {1}), T1={2} (max {3}), all={4} (max {5})" -f $s0, $t0max, $s1, $t1max, $all, $allmax)
    if ($s0 -gt $t0max) { Write-Error 'fn-budget-check FAIL: T0 source total grew'; exit 1 }
    if ($s1 -gt $t1max) { Write-Error 'fn-budget-check FAIL: T1 source total grew'; exit 1 }
    if ($all -gt $allmax) { Write-Error 'fn-budget-check FAIL: fn/ source total grew'; exit 1 }
    Write-Host "ok fn budgets hold (all tiers, include graph acyclic by tier)" -ForegroundColor Green
    exit 0


# Unit orders gate: Rust render must match the committed headers.
# The CUE roster must equal the schema DOTA_UNIT_ORDER_* set exactly;
# a game update surfaces here as FAIL, never as silent drift.
# just orders-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
orders-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'orders-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $ordersJson = Join-Path $tmp 'canonical_orders.json'
    $rsOut = Join-Path $tmp 'rs_orders'
    Write-Host "==> cue export canonical orders" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalOrders --out json -f -o $ordersJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe --emit orders --out-dir $rsOut --orders $ordersJson --schema-enums 'sdk/include/dota/generated/schema_enums_server.gen.hpp' --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $cmDir = 'sdk/include/dota/generated'
    foreach ($f in @('orders.gen.hpp','orders_issue.gen.hpp')) {
        $a = [IO.File]::ReadAllText((Join-Path $rsOut $f)); $b = [IO.File]::ReadAllText((Join-Path $cmDir $f))
        if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error "orders-check FAIL: $f differs from committed header"; exit 1 }
    }
    Write-Host "ok unit orders match committed headers" -ForegroundColor Green
    exit 0

# ConVar registry gate: Rust render must match the committed header.
# The CUE roster is IDA-verified against client.dll registrations; a game
# update that adds, removes or renames a convar surfaces here as FAIL.
# just convars-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
convars-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'convars-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $convarsJson = Join-Path $tmp 'canonical_convars.json'
    $rsOut = Join-Path $tmp 'rs_convars.gen.hpp'
    Write-Host "==> cue export canonical convars" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalConvars --out json -f -o $convarsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit convars --convars $convarsJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/convars.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'convars-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok convars match committed header" -ForegroundColor Green
    exit 0

# Console command registry gate: Rust render must match the committed header.
# The CUE roster is IDA-verified against client.dll RegisterConCommand call
# sites; a game update that adds, renames or removes a command surfaces here
# as FAIL, never as silent drift.
# just concommands-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
concommands-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'concommands-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $concommandsJson = Join-Path $tmp 'canonical_concommands.json'
    $rsOut = Join-Path $tmp 'rs_concommands.gen.hpp'
    Write-Host "==> cue export canonical commands" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalConCommands --out json -f -o $concommandsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit concommands --concommands $concommandsJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/concommands.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'concommands-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok concommands match committed header" -ForegroundColor Green
    exit 0

# NOTE: special_kinds.gen.hpp, ability_specials.gen.hpp, game_events.gen.hpp,
# game_event_payloads.gen.hpp, game_event_fire.gen.hpp and loc_tokens.gen.hpp
# are frozen: their generator (tools/fenv-codegen) was removed, so no
# committed-compare gate covers them until the emission moves to codegen-rs.
# The Rust emitters stay available; per-gate live verification is suspended
# (the Python oracles are gone with the Python layer).
