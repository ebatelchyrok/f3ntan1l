# Fentanyl — короткие команды из корня репозитория.
#
# Откуда берутся данные (ничего не прописано путём к чужой машине):
#   свежий каталог source2-dump/schema-dump/<игра>/
#   source2-dump/patterns.json          сигнатуры, без RVA
#   dota2dumped-main/                   субмодуль GitHub, интерфейсы
#   Steam (реестр + libraryfolders.vdf) скрипты npc из VPK
#
# С чего начать:
#   just                список команд
#   just doctor         что видно инструментам
#   just regen          дамп -> схемы, паттерны и типы SDK
#   just update-offsets скачать dota2dumped с GitHub и пересобрать типы
#   just dump           снять схему с запущенной Dota 2
#   just verify         проверка сборки

set shell := ["pwsh", "-NoLogo", "-NoProfile", "-Command"]
set windows-shell := ["pwsh", "-NoLogo", "-NoProfile", "-Command"]

alias b := build
alias t := test
alias v := verify

# Список команд.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
probe-vpk:
    Write-Output "in probe-vpk"
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    Write-Output "VPKIS=[$vpk]"

default:
    @just --list

# Инструменты и входные данные генераторов.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
doctor:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Continue'
    function Show($label, $value) { Write-Host ("{0,-16}{1}" -f $label, $value) }

    Write-Host "Toolchain" -ForegroundColor Cyan
    Show "python" (python --version)
    Show "just" (just --version)
    $buck = Find-Buck2
    Show "buck2" ($(if ($buck) { $buck } else { 'MISSING (PATH, tools/buck2.exe или $env:BUCK2)' }))
    Show "pwsh" ($PSVersionTable.PSVersion.ToString())
    $scc = Find-Sccache
    Show "sccache" ($(if ($scc) { "$scc ($(& $scc --version | Select-Object -First 1))" } else { 'нет (опционально: choco install sccache)' }))
    Show "SCCACHE_DIR" ($(if ($env:SCCACHE_DIR) { "$env:SCCACHE_DIR  (кэш включён для just build*)" } else { 'не задан — компиляция без кэша' }))
    $vcvars = Find-VcVars64
    Show "vcvars64" ($(if ($vcvars) { $vcvars } else { 'нет (нужен для just fenv-codegen-ninja)' }))
    $ninja = Get-Command ninja -ErrorAction SilentlyContinue
    Show "ninja" ($(if ($ninja) { $ninja.Source } else { 'нет (choco install ninja)' }))
    $cl = Get-Command cl.exe -ErrorAction SilentlyContinue
    Show "cl.exe" ($(if ($cl) { $cl.Source } else { 'не в PATH, его подставит тулчейн Buck' }))
    Show "dezlock" ('source2-dump\dezlock-dump.exe: ' + $(if (Test-Path 'source2-dump\dezlock-dump.exe') { 'есть' } else { 'нет' }))
    $doxy = Find-Doxygen
    if ($doxy) {
        $ver = & $doxy --version 2>&1 | Select-Object -First 1
        Show "doxygen" "$doxy ($ver)"
    } else {
        Show "doxygen" "нет (choco install doxygen.graphviz для just docs)"
    }

    Write-Host "`nВходы генерации" -ForegroundColor Cyan
    Show "wrapper" $(if (Test-Path 'third_party/wrapper-master.zip') { 'third_party/wrapper-master.zip' } else { 'нет' })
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
        Show "свежий дамп" "нет source2-dump/schema-dump/*  (just dump)"
    }
    foreach ($envName in 'FENTANYL_DUMP_DIR','FENTANYL_DOTA2DUMPED_DIR','FENTANYL_VPK_DIR','FENTANYL_WRAPPER_ZIP','BUCK2') {
        $val = [Environment]::GetEnvironmentVariable($envName)
        if ($val) { Show $envName $val }
    }

# just regen [source2-dump/schema-dump/dota2]
# Дамп -> схемы, паттерны без RVA и доменные типы.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
regen dump_dir="":
    $ErrorActionPreference = 'Stop'
    $dump = '{{dump_dir}}'
    $dumpArgs = @()
    if ($dump) { $dumpArgs = @('--dump-dir', $dump) }

    Write-Host "==> Схемы и паттерны из дампа" -ForegroundColor Cyan
    python tools/import_schema.py @dumpArgs
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "==> Предметы, способности, герои, баффы" -ForegroundColor Cyan
    python tools/gen_domain_sdk.py @dumpArgs
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "==> Энумы модификаторов и активности" -ForegroundColor Cyan
    python tools/generate_omni_types.py @dumpArgs
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "==> Display-имена локализации из VPK (warn+skip без VPK)" -ForegroundColor Cyan
    python tools/gen_localization.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "==> Game events из VPK (warn+skip без VPK)" -ForegroundColor Cyan
    python tools/gen_game_events.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "==> Проверка кодоген-бейзлайнов (не ниже baseline)" -ForegroundColor Cyan
    python tools/check_codegen_baseline.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> Map data из VPK (warn+skip без VPK)" -ForegroundColor Cyan
    python tools/gen_map_data.py
    exit $LASTEXITCODE

# Оффлайн display-имена локализации из VPK (host-only generated заголовок).
# just loc / just loc --vpk <dir>
loc *args="":
    @python tools/gen_localization.py {{args}}

# Game events из VPK (host-only generated заголовок, без ABI-изменений).
# just gameevents / just gameevents --vpk <dir>
gameevents *args="":
    @python tools/gen_game_events.py {{args}}

# Map data из VPK (warn+skip без VPK).
# just mapdata / just mapdata --vpk <dir> --dump <report> --out <header>
mapdata *args="":
    @python tools/gen_map_data.py {{args}}

# Netprops metadata из дампа: class -> field -> metadata flags.
# just netprops / just netprops --dump-dir <schema-dump/<игра>>
netprops *args="":
    @python tools/import_schema.py --only netprops {{args}}

# Схема-манифест из дампа (patch fingerprint, генерирует заголовок).
schema-manifest *args="":
    @python tools/schema_manifest.py {{args}}

# Проверка дрейфа патча: текущий дамп vs зафиксированный манифест.
schema-check *args="":
    @python tools/check_schema_manifest.py {{args}}

# Проверка соответствия паттернов сгенерированным заголовкам.
patterns-check *args="":
    @python tools/check_patterns.py {{args}}

# Scan the installed client.dll for the entity semantic cluster: one match per
# pattern at the documented anchor (docs/ida_contracts/entity_system.md 9.2).
entity-patterns-check *args="":
    @python tools/check_entity_patterns.py {{args}}

# Скачать dota2dumped с GitHub и заново сгенерировать типы.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
update-offsets:
    $ErrorActionPreference = 'Stop'
    Write-Host "==> dota2dumped: fetch с GitHub" -ForegroundColor Cyan
    python tools/fetch_dota2dumped.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> Схемы и паттерны из дампа" -ForegroundColor Cyan
    python tools/import_schema.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> Предметы, способности, герои, баффы" -ForegroundColor Cyan
    python tools/gen_domain_sdk.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> Энумы модификаторов и активности" -ForegroundColor Cyan
    python tools/generate_omni_types.py
    exit $LASTEXITCODE

# Снять схему с запущенной Dota 2. Нужны права администратора. Игру не меняет.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
dump:
    $exe = 'source2-dump\dezlock-dump.exe'
    if (-not (Test-Path $exe)) {
        Write-Error "нет $exe"
        exit 1
    }
    Write-Host "==> $exe  (после дампа: just regen)" -ForegroundColor Cyan
    & $exe
    exit $LASTEXITCODE

# Дефолтная сборка: host + все плагины (DLL и COFF) + тесты; всё дерево — build-all.
build:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //host:fentanyl_host //plugins:all_plugins_dll //plugins:all_plugins_coff //tests/... --show-output

# Всё, что Buck находит в репозитории (шире build: включает кодоген и прочее).
build-all:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //... --show-output

# Только host-утилита кодогенерации tools/fenv-codegen.
build-codegen:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 8 //tools/fenv-codegen:fenv-codegen --show-output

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

# Build the C++20 codegen foundation (CMake + MSVC x64, static CRT).
# just fenv-codegen-build
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-codegen-build:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    $src = 'tools/fenv-codegen'
    $bld = Join-Path $src 'build'
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        Write-Error 'cmake is not on PATH (CMake 3.20+ and MSVC x64 are required)'
        exit 1
    }
    $cache = @()
    if ($env:SCCACHE_DIR) {
        Start-SccacheServer
        $sccache = Find-Sccache
        if ($sccache) { $cache = @("-DCMAKE_CXX_COMPILER_LAUNCHER=$sccache") }
        else { Write-Host "SCCACHE_DIR is set but sccache was not found - building without cache" -ForegroundColor Yellow }
    }
    cmake -S $src -B $bld -G "Visual Studio 17 2022" -A x64 @cache
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cmake --build $bld --config Release --parallel
    exit $LASTEXITCODE

# Same codegen build, but with Ninja behind vcvars64.bat: parallel MSBuild-free
# configure, incremental rebuilds measured in seconds.
#   preset: tools/fenv-codegen/CMakePresets.json `ninja-msvc` when present,
#           otherwise a direct `-G Ninja` configure;
#   /MP:    dropped by tools/msvc_compile_launcher.py (see the file header - a
#           target_compile_options flag cannot be removed via -DCMAKE_CXX_FLAGS);
#   cache:  same launcher chains sccache when SCCACHE_DIR is set.
# just fenv-codegen-ninja [extra cmake args]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-codegen-ninja *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    $src = (Resolve-Path 'tools/fenv-codegen').Path
    $root = (Resolve-Path '.').Path
    $bld = Join-Path $src 'build-ninja'
    $vcvars = Find-VcVars64
    if (-not $vcvars) {
        Write-Error 'vcvars64.bat не найден (VS 2022 Build Tools с C++ x64 или $env:VCVARS64)'
        exit 1
    }
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { Write-Error 'cmake is not on PATH'; exit 1 }
    if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
        Write-Error 'ninja is not on PATH (choco install ninja или ninja из VS)'
        exit 1
    }
    $python = (Get-Command python -ErrorAction SilentlyContinue)
    if (-not $python) { Write-Error 'python is not on PATH (нужен для compile launcher)'; exit 1 }

    $launcher = "$($python.Source);$root\tools\msvc_compile_launcher.py"
    $configure = @()
    $presets = Join-Path $src 'CMakePresets.json'
    $hasPreset = $false
    if (Test-Path -LiteralPath $presets) {
        try {
            $doc = Get-Content -LiteralPath $presets -Raw | ConvertFrom-Json
            $hasPreset = @($doc.configurePresets | Where-Object { $_.name -eq 'ninja-msvc' }).Count -gt 0
        } catch {
            Write-Host "CMakePresets.json не читается ($($_.Exception.Message)) — конфигурирую напрямую" -ForegroundColor Yellow
        }
    }
    if ($hasPreset) {
        Write-Host "==> CMake preset ninja-msvc" -ForegroundColor Cyan
        $configure += @('--preset', 'ninja-msvc')
    } else {
        Write-Host "==> CMake -G Ninja (пресета ninja-msvc нет)" -ForegroundColor Cyan
        $configure += @('-S', $src, '-G', 'Ninja')
    }
    $configure += @('-B', $bld, '-DCMAKE_BUILD_TYPE=Release', "-DCMAKE_CXX_COMPILER_LAUNCHER=$launcher")
    if ($env:SCCACHE_DIR) { Write-Host "==> sccache: $env:SCCACHE_DIR" -ForegroundColor Cyan; Start-SccacheServer }
    else { Write-Host "==> SCCACHE_DIR не задан — компиляция без кэша" -ForegroundColor Yellow }

    # vcvars64.bat is a batch file: run the whole configure+build inside cmd so
    # INCLUDE/LIB/PATH of MSVC x64 are set for both steps.
    $script = Join-Path $bld '_build-ninja.cmd'
    New-Item -ItemType Directory -Force $bld | Out-Null
    $quoted = ($configure | ForEach-Object { if ($_ -match '[\s;]') { '"' + $_ + '"' } else { $_ } }) -join ' '
    $lines = @(
        '@echo off',
        'setlocal',
        "call `"$vcvars`" >nul",
        'if errorlevel 1 exit /b 1',
        "cd /d `"$src`"",
        ('cmake ' + $quoted + ' {{args}}'),
        'if errorlevel 1 exit /b 1',
        "cmake --build `"$bld`" --parallel",
        'exit /b %ERRORLEVEL%'
    )
    Set-Content -LiteralPath $script -Value $lines -Encoding ascii
    & cmd /c $script
    exit $LASTEXITCODE

# Golden-fixture semantics + determinism proof for fenv-codegen.
# just fenv-codegen-self-test [--golden <dir>] [--repo-root <dir>]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-codegen-self-test *args="":
    $exe = 'tools/fenv-codegen/build/bin/Release/fenv-codegen.exe'
    if (-not (Test-Path $exe)) { Write-Error "missing $exe (run: just fenv-codegen-build)"; exit 1 }
    & $exe --self-test {{args}}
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
        '//plugins:safe_auto_farmer_obj'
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
        --farmer-obj (Output '//plugins:safe_auto_farmer_obj')
    exit $LASTEXITCODE

# Проверка кодоген-бейзлайнов (не ниже зафиксированных счётчиков).
codegen-baseline:
    @python tools/check_codegen_baseline.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

# Обновить кодоген-бейзлайны после осознанного изменения генератора/дампа.
codegen-baseline-update:
    @python tools/gen_domain_sdk.py --update-baseline
    @python tools/check_codegen_baseline.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

# Проверка раскладки generated-заголовков (per-module/per-hero, не unity).
header-structure:
    @python tools/check_header_structure.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

# Полная проверка: бейзлайны, раскладка заголовков, гигиена, сборка, COFF, тесты.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
verify:
    $ErrorActionPreference = 'Stop'
    Write-Host "==> Кодоген-бейзлайны" -ForegroundColor Cyan
    python tools/check_codegen_baseline.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> Раскладка generated-заголовков" -ForegroundColor Cyan
    python tools/check_header_structure.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py
    exit $LASTEXITCODE

# HTML-справочник API (Doxygen). Результат: docs/build/doxygen/html/index.html
docs:
    @python tools/gen_api_docs.py

# То же и открыть в браузере.
docs-open:
    @python tools/gen_api_docs.py --open

# Полная справка по всем generated-типам (медленно).
docs-full:
    @python tools/gen_api_docs.py --full

# Карта: какие файлы руками, какие переписывает генератор.
map:
    @python tools/map_sdk.py

# just find JudgeOn
# Файл и строка. Сгенерированные попадания помечены.
find name:
    @python tools/map_sdk.py find {{name}}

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

# ---- Domain id sections: Rust render must match the committed header ----
# SpecialKey section gate (global FNV-1a registration order).
# just special-keys-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
special-keys-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $prev = 'sdk/include/dota/generated/domain_ids.gen.hpp'
    if (-not (Test-Path $prev)) { Write-Error "prev header not found: $prev"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'special-keys-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    $rsOut = Join-Path $tmp 'rs_special_keys.hpp'
    $expected = Join-Path $tmp 'expected_special_keys.hpp'
    Write-Host "==> cue export canonical special keys" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit special-keys --canonical $canonJson --wrapper-zip $zip --vpk-dir $vpk --prev-header $prev --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum SpecialKey --mode first --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'special-keys-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok SpecialKey section matches committed header" -ForegroundColor Green
    exit 0

# ItemId section gate.
# just item-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
item-ids-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $loc = 'host/include/generated/localization.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'item-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_items.json'
    $luaJson = Join-Path $tmp 'lua_items.json'
    $rsOut = Join-Path $tmp 'rs_item_ids.hpp'
    $expected = Join-Path $tmp 'expected_itemid.hpp'
    Write-Host "==> cue export canonical items + lua inames probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalItems --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_items_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit item-ids --canonical-items $canonJson --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-items $luaJson --loc $loc --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum ItemId --mode single --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'item-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok ItemId section matches committed header" -ForegroundColor Green
    exit 0

# AbilityId section gate.
# just ability-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
ability-ids-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $loc = 'host/include/generated/localization.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'ability-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_abilities.json'
    $pinsJson = Join-Path $tmp 'ability_classes.json'
    $luaJson = Join-Path $tmp 'lua_abilities.json'
    $rsOut = Join-Path $tmp 'rs_ability_ids.hpp'
    $expected = Join-Path $tmp 'expected_abilityid.hpp'
    Write-Host "==> cue export canonical abilities + lua anames probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalAbilities --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilityClasses --out json -f -o $pinsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_abilities_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit ability-ids --canonical-abilities $canonJson --ability-classes $pinsJson --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-abilities $luaJson --loc $loc --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum AbilityId --mode single --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'ability-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok AbilityId section matches committed header" -ForegroundColor Green
    exit 0

# HeroId section gate.
# just hero-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
hero-ids-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $loc = 'host/include/generated/localization.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'hero-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_heroes.json'
    $luaJson = Join-Path $tmp 'lua_heroes.json'
    $rsOut = Join-Path $tmp 'rs_hero_ids.hpp'
    $expected = Join-Path $tmp 'expected_heroid.hpp'
    Write-Host "==> cue export canonical heroes + lua hnames probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalHeroes --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_heroes_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit hero-ids --canonical-heroes $canonJson --wrapper-zip $zip --dump-dir $dump --repo-root "$PWD" --lua-heroes $luaJson --loc $loc --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum HeroId --mode single --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'hero-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok HeroId section matches committed header" -ForegroundColor Green
    exit 0

# BuffId section gate.
# just buff-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
buff-ids-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'buff-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_buffs.json'
    $luaJson = Join-Path $tmp 'lua_buffs.json'
    $rsOut = Join-Path $tmp 'rs_buff_ids.hpp'
    $expected = Join-Path $tmp 'expected_buffid.hpp'
    Write-Host "==> cue export canonical buffs + lua mod names probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalBuffs --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_buffs_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit buff-ids --canonical-buffs $canonJson --wrapper-zip $zip --dump-dir $dump --repo-root "$PWD" --lua-buffs $luaJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum BuffId --mode single --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'buff-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok BuffId section matches committed header" -ForegroundColor Green
    exit 0

# UnitClassId section gate (schema roots only; no VPK/wrapper/lua inputs).
# just unit-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
unit-ids-check:
    $ErrorActionPreference = 'Stop'
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'unit-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rsOut = Join-Path $tmp 'rs_unit_ids.hpp'
    $expected = Join-Path $tmp 'expected_unitclassid.hpp'
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit unit-ids --dump-dir $dump --repo-root "$PWD" --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum UnitClassId --mode single --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'unit-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok UnitClassId section matches committed header" -ForegroundColor Green
    exit 0

# Tail sections gate (FacetId to EOF).
# just tail-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
tail-ids-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'tail-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonHe = Join-Path $tmp 'canonical_heroes.json'
    $luaJson = Join-Path $tmp 'lua_facets.json'
    $rsOut = Join-Path $tmp 'rs_tail_ids.hpp'
    $expected = Join-Path $tmp 'expected_tail.hpp'
    Write-Host "==> cue export canonical heroes + lua facets probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalHeroes --out json -f -o $canonHe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_facets_probe.py --canonical-heroes $canonHe --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit tail-ids --vpk-dir $vpk --dump-dir $dump --lua-facets $luaJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum FacetId --mode tail --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'tail-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok tail sections match committed header" -ForegroundColor Green
    exit 0

# Engine id sections gate (InterfaceId triple).
# just engine-ids-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
engine-ids-check:
    $ErrorActionPreference = 'Stop'
    $d2d = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dir, _dota2dumped_candidates; r = Path('tools/gen').resolve().parents[1]; d = resolve_dir(r, None, Path('dota2dumped-main/hpp'), _dota2dumped_candidates(r)); print(d if d else '')"
    if (-not $d2d -or -not (Test-Path $d2d)) { Write-Error 'dota2dumped hpp dir not found'; exit 1 }
    $prev = 'sdk/include/dota/generated/domain_ids.gen.hpp'
    if (-not (Test-Path $prev)) { Write-Error "prev header not found: $prev"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'engine-ids-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rsOut = Join-Path $tmp 'rs_engine_ids.hpp'
    $expected = Join-Path $tmp 'expected_engineids.hpp'
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit engine-ids --d2d-dir $d2d --prev-header $prev --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> expected section from committed header" -ForegroundColor Cyan
    python tools/gen/extract_section.py --header sdk/include/dota/generated/domain_ids.gen.hpp --enum InterfaceId --mode triple --out $expected
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText($expected)
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'engine-ids-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok engine ids match committed header" -ForegroundColor Green
    exit 0

# Buffs class header gate: Rust render must match the committed header.
# just buffs-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
buffs-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'buffs-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_buffs.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $luaJson = Join-Path $tmp 'lua_buffs.json'
    $rsOut = Join-Path $tmp 'rs_buffs.gen.hpp'
    Write-Host "==> cue exports + lua probe" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalBuffs --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_buffs_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit buffs --out $rsOut --canonical-buffs $canonJson --wrapper-zip $zip --dump-dir $dump --repo-root "$PWD" --lua-buffs $luaJson --class-tables $tablesJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/buffs.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'buffs-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok buffs classes match committed header" -ForegroundColor Green
    exit 0

# Units/buildings class header gate.
# just units-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
units-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'units-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $unitJson = Join-Path $tmp 'unit_tables.json'
    $rsOut = Join-Path $tmp 'rs_units.gen.hpp'
    Write-Host "==> cue exports" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e unitTables --out json -f -o $unitJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit units --out $rsOut --dump-dir $dump --repo-root "$PWD" --class-tables $tablesJson --unit-tables $unitJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/units_buildings.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'units-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok units classes match committed header" -ForegroundColor Green
    exit 0

# Engine interfaces gate.
# just engine-interfaces-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
engine-interfaces-check:
    $ErrorActionPreference = 'Stop'
    $d2d = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dir, _dota2dumped_candidates; r = Path('tools/gen').resolve().parents[1]; d = resolve_dir(r, None, Path('dota2dumped-main/hpp'), _dota2dumped_candidates(r)); print(d if d else '')"
    if (-not $d2d -or -not (Test-Path $d2d)) { Write-Error 'dota2dumped hpp dir not found'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'engine-interfaces-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rsOut = Join-Path $tmp 'rs_engine_interfaces.gen.hpp'
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit engine-interfaces --d2d-dir $d2d --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/engine_interfaces.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'engine-interfaces-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok engine interfaces match committed header" -ForegroundColor Green
    exit 0

# Protobuf fields gate.
# just protobuf-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
protobuf-check:
    $ErrorActionPreference = 'Stop'
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'protobuf-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rsOut = Join-Path $tmp 'rs_protobuf_fields.gen.hpp'
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit protobuf --dump-dir $dump --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/protobuf_fields.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'protobuf-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok protobuf fields match committed header" -ForegroundColor Green
    exit 0

# Abilities class headers gate: Rust sharded tree must match the committed tree.
# just abilities-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
abilities-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $loc = 'host/include/generated/localization.gen.hpp'
    $prev = 'sdk/include/dota/generated/special_kinds.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'abilities-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    $canonAb = Join-Path $tmp 'canonical_abilities.json'
    $pinsJson = Join-Path $tmp 'ability_classes.json'
    $kindsJson = Join-Path $tmp 'special_kind_tables.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $luaJson = Join-Path $tmp 'lua_abilities.json'
    $luaBehJson = Join-Path $tmp 'lua_ability_behaviors.json'
    $rsOut = Join-Path $tmp 'rs_abilities'
    Write-Host "==> cue exports + lua probes" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilities --out json -f -o $canonAb
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilityClasses --out json -f -o $pinsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kindsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_abilities_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_ability_behaviors_probe.py --out $luaBehJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe --emit abilities --out-dir $rsOut --canonical $canonJson --canonical-abilities $canonAb --ability-classes $pinsJson --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --loc $loc --lua-abilities $luaJson --lua-behaviors $luaBehJson --canonical-kinds $kindsJson --prev-kinds $prev --class-tables $tablesJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $cmDir = 'sdk/include/dota/generated/abilities'
    python tools/gen/dir_compare.py --left (Join-Path $rsOut 'abilities') --right $cmDir
    if ($LASTEXITCODE -ne 0) { Write-Error 'abilities-check FAIL: Rust and committed trees differ'; exit 1 }
    $a = [IO.File]::ReadAllText((Join-Path $rsOut 'abilities.gen.hpp')); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/abilities.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'abilities-check FAIL: Rust umbrella differs from committed header'; exit 1 }
    Write-Host "ok abilities classes match committed headers" -ForegroundColor Green
    exit 0

# Items class headers gate: Rust sharded tree must match the committed tree.
# just items-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
items-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $prev = 'sdk/include/dota/generated/special_kinds.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'items-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    $canonIt = Join-Path $tmp 'canonical_items.json'
    $kindsJson = Join-Path $tmp 'special_kind_tables.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $luaJson = Join-Path $tmp 'lua_items.json'
    $luaBehJson = Join-Path $tmp 'lua_item_behaviors.json'
    $rsOut = Join-Path $tmp 'rs_items'
    Write-Host "==> cue exports + lua probes" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalItems --out json -f -o $canonIt
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kindsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_items_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_ability_behaviors_probe.py --out $luaBehJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe --emit items --out-dir $rsOut --canonical $canonJson --canonical-items $canonIt --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-items $luaJson --lua-behaviors $luaBehJson --canonical-kinds $kindsJson --prev-kinds $prev --class-tables $tablesJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/dir_compare.py --left (Join-Path $rsOut 'items') --right 'sdk/include/dota/generated/items'
    if ($LASTEXITCODE -ne 0) { Write-Error 'items-check FAIL: Rust and committed trees differ'; exit 1 }
    $a = [IO.File]::ReadAllText((Join-Path $rsOut 'items.gen.hpp')); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/items.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'items-check FAIL: Rust umbrella differs from committed header'; exit 1 }
    Write-Host "ok items classes match committed headers" -ForegroundColor Green
    exit 0

# Hero class headers gate: Rust sharded tree must match the committed tree.
# just heroes-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
heroes-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    $prev = 'sdk/include/dota/generated/special_kinds.gen.hpp'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'heroes-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    $canonAb = Join-Path $tmp 'canonical_abilities.json'
    $canonHe = Join-Path $tmp 'canonical_heroes.json'
    $pinsJson = Join-Path $tmp 'ability_classes.json'
    $kindsJson = Join-Path $tmp 'special_kind_tables.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $luaJson = Join-Path $tmp 'lua_abilities.json'
    $luaBehJson = Join-Path $tmp 'lua_ability_behaviors.json'
    $luaSpecsJson = Join-Path $tmp 'lua_hero_specs.json'
    $stemsJson = Join-Path $tmp 'ability_stems.json'
    $rsOut = Join-Path $tmp 'rs_heroes'
    Write-Host "==> cue exports + lua probes" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilities --out json -f -o $canonAb
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalHeroes --out json -f -o $canonHe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilityClasses --out json -f -o $pinsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kindsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_abilities_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_ability_behaviors_probe.py --out $luaBehJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_hero_specs_probe.py --out $luaSpecsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust ability stems (production order: abilities first)" -ForegroundColor Cyan
    & $exe --emit ability-stems --out $stemsJson --canonical $canonJson --canonical-abilities $canonAb --ability-classes $pinsJson --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-abilities $luaJson --lua-behaviors $luaBehJson --canonical-kinds $kindsJson --prev-kinds $prev --class-tables $tablesJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe --emit heroes --out-dir $rsOut --canonical $canonJson --canonical-abilities $canonAb --ability-classes $pinsJson --canonical-heroes $canonHe --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-abilities $luaJson --lua-behaviors $luaBehJson --lua-hero-specs $luaSpecsJson --canonical-kinds $kindsJson --prev-kinds $prev --class-tables $tablesJson --ability-stems $stemsJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/dir_compare.py --left (Join-Path $rsOut 'heroes') --right 'sdk/include/dota/generated/heroes'
    if ($LASTEXITCODE -ne 0) { Write-Error 'heroes-check FAIL: Rust and committed trees differ'; exit 1 }
    $a = [IO.File]::ReadAllText((Join-Path $rsOut 'heroes/all_heroes.gen.hpp')); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/heroes/all_heroes.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'heroes-check FAIL: Rust umbrella differs from committed header'; exit 1 }
    Write-Host "ok heroes classes match committed headers" -ForegroundColor Green
    exit 0

# Schema headers gate: Rust schema render must match the committed headers.
# just schema-headers-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
schema-headers-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'schema-headers-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $schemaJson = Join-Path $tmp 'schema_tables.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $rsOut = Join-Path $tmp 'rs_schema'
    $suggOut = Join-Path $tmp 'suggested.txt'
    Write-Host "==> cue exports" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e schemaTables --out json -f -o $schemaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe --emit schema --out-dir $rsOut --dump-dir $dump --repo-root "$PWD" --schema-tables $schemaJson --class-tables $tablesJson --suggested-out $suggOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $cmDir = 'sdk/include/dota/generated'
    $rsFiles = Get-ChildItem $rsOut -File | Select-Object -ExpandProperty Name | Sort-Object
    $cmFiles = Get-ChildItem $cmDir -File | Where-Object { $_.Name -like 'schema_*.gen.hpp' -or $_.Name -eq 'blob_surface.gen.hpp' -or $_.Name -eq 'script_surface.gen.hpp' } | Select-Object -ExpandProperty Name | Sort-Object
    $onlyRs = @($rsFiles | Where-Object { $_ -notin $cmFiles })
    $onlyCm = @($cmFiles | Where-Object { $_ -notin $rsFiles })
    if ($onlyRs.Count -gt 0 -or $onlyCm.Count -gt 0) { Write-Error ("schema-headers-check FAIL: file-set differs onlyRs=[$($onlyRs -join ',')] onlyCommitted=[$($onlyCm -join ',')]"); exit 1 }
    foreach ($f in $cmFiles) {
        $a = [IO.File]::ReadAllText((Join-Path $rsOut $f)); $b = [IO.File]::ReadAllText((Join-Path $cmDir $f))
        if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error "schema-headers-check FAIL: $f differs from committed header"; exit 1 }
    }
    $sa = [IO.File]::ReadAllText($suggOut); $sb = [IO.File]::ReadAllText('tools/schema_enum_aliases.suggested.txt')
    if (($sa -replace "`r`n","`n") -ne ($sb -replace "`r`n","`n")) { Write-Error 'schema-headers-check FAIL: suggested aliases differ from tracked file'; exit 1 }
    Write-Host "ok schema headers match committed files" -ForegroundColor Green
    exit 0

# Game database gate: Rust render must match the committed header.
# just game-database-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
game-database-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = python -c "import sys; sys.path.insert(0,'tools'); from lib.fentanyl_paths import vpk_dir; v = vpk_dir(); print(v if v else '')"
    if (-not $vpk -or -not (Test-Path (Join-Path $vpk 'pak01_dir.vpk'))) { Write-Error 'VPK not found (set FENTANYL_VPK_DIR or install the game)'; exit 1 }
    $zip = $env:FENTANYL_WRAPPER_ZIP
    if (-not $zip) { $zip = 'third_party/wrapper-master.zip' }
    if (-not (Test-Path $zip)) { Write-Error "wrapper zip not found: $zip"; exit 1 }
    $dump = python -c "import sys; sys.path.insert(0,'tools'); from pathlib import Path; from gen.probe_inputs import resolve_dump_dir; r = Path('tools/gen').resolve().parents[1]; d = resolve_dump_dir(r, None); print(d if d else '')"
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'schema dump dir not found (newest_dump_dir)'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'game-database-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    $canonAb = Join-Path $tmp 'canonical_abilities.json'
    $canonIt = Join-Path $tmp 'canonical_items.json'
    $canonHe = Join-Path $tmp 'canonical_heroes.json'
    $pinsJson = Join-Path $tmp 'ability_classes.json'
    $gameJson = Join-Path $tmp 'game_tables.json'
    $tablesJson = Join-Path $tmp 'class_tables.json'
    $luaJson = Join-Path $tmp 'lua_abilities.json'
    $luaBehJson = Join-Path $tmp 'lua_ability_behaviors.json'
    $luaDbJson = Join-Path $tmp 'lua_gamedb.json'
    $rsOut = Join-Path $tmp 'rs_game_database.gen.hpp'
    Write-Host "==> cue exports + lua probes" -ForegroundColor Cyan
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilities --out json -f -o $canonAb
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalItems --out json -f -o $canonIt
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalHeroes --out json -f -o $canonHe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e canonicalAbilityClasses --out json -f -o $pinsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e gameTables --out json -f -o $gameJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_abilities_probe.py --out $luaJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_ability_behaviors_probe.py --out $luaBehJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen/lua_gamedb_probe.py --out $luaDbJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe --emit game-database --out $rsOut --canonical $canonJson --canonical-abilities $canonAb --ability-classes $pinsJson --canonical-heroes $canonHe --canonical-items $canonIt --wrapper-zip $zip --vpk-dir $vpk --dump-dir $dump --repo-root "$PWD" --lua-abilities $luaJson --lua-behaviors $luaBehJson --lua-gamedb $luaDbJson --game-tables $gameJson --domain-ids 'sdk/include/dota/generated/domain_ids.gen.hpp' --class-tables $tablesJson --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/game_database.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'game-database-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok game database matches committed header" -ForegroundColor Green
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

# NOTE: special_kinds.gen.hpp and ability_specials.gen.hpp are owned by the
# fenv-codegen pipeline (different banners/format); the Rust emitters mirror
# the retired Python oracle path and stay available, but no committed-compare
# gate covers fenv-owned files.
# --- patch resilience -------------------------------------------------------
# Patch preflight: the build-identity pin, the schema/patterns/entity/probe
# gates and a dry-run dump probe in one fail-closed pass. Any RED exits 1 and
# prints the exact next command; docs/post-patch-runbook.md is the recovery
# order (patterns -> slots -> layouts -> regen -> parity -> live re-dump).
#   just patch-check
#   FENTANYL_EXPECTED_REVISION=<rev> just patch-check   # negative-path test
dota_steam_dir := env("FENTANYL_STEAM_DOTA_DIR", "G:\\SteamLibrary\\steamapps\\common\\dota 2 beta")

patch-check *args="":
    @python tools/patch_preflight.py --steam-dota-dir "{{dota_steam_dir}}" {{args}}
