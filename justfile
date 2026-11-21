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

# Собрать все цели, которые Buck сам находит в репозитории.
build:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build -j 4 //... --show-output

# Только host DLL.
build-host:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build //host:fentanyl_host --show-output

# Все плагины. Список берётся из plugins/*.cpp, руками его не вести.
build-plugins:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build //plugins:all_plugins_dll //plugins:all_plugins_coff --show-output

# Тесты.
build-tests:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck build //tests/... --show-output

# Host-only smoke test for the vendored PolyHook 2.0 static library: installs a
# detour on a function inside the test process (no game, no RVA), verifies the
# redirection, then removes it.
polyhook-smoke:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:polyhook_smoke_test

# Какие цели плагинов видит Buck.
plugins:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck targets //plugins/...

# Фундамент дампера: отдельная C++20-утилита source2-dump/fenv-schema (CMake + MSVC).
# just fenv-schema-build
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema-build:
    $ErrorActionPreference = 'Stop'
    $src = 'source2-dump/fenv-schema'
    $bld = Join-Path $src 'build'
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        Write-Error 'cmake не найден в PATH (нужны CMake 3.20+ и MSVC x64)'
        exit 1
    }
    cmake -S $src -B $bld -G "Visual Studio 17 2022" -A x64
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
    $ErrorActionPreference = 'Stop'
    $src = 'tools/fenv-codegen'
    $bld = Join-Path $src 'build'
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        Write-Error 'cmake is not on PATH (CMake 3.20+ and MSVC x64 are required)'
        exit 1
    }
    cmake -S $src -B $bld -G "Visual Studio 17 2022" -A x64
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cmake --build $bld --config Release --parallel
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

# То же самое, но сначала перегенерировать заголовки.
verify-regen:
    @python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py --regen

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
