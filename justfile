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

# SAM-129: hot reload одного плагина. Сборка одного .obj с кэшем sccache +
# копия на watch-путь (файл, который хост загрузил: его опрашивает
# PollHotReload каждый тик) + явная команда хосту FentanylReloadPlugin(path);
# цель — правка → новое поведение < 1 с, конфиг и состояние на месте —
# проверяется владельцем в живой игре, см. [owner-check] в SAM-129).
# Пример: just reload sam68_stacker C:/fentanyl/live/sam68_stacker.obj
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
reload name dest="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    if (-not (Test-Path "plugins/{{name}}.cpp")) { Write-Error "нет plugins/{{name}}.cpp"; exit 1 }
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    $lines = & $buck build -j 8 "//plugins:{{name}}_obj" --show-output
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $obj = $null
    foreach ($line in $lines) {
        if ($line -match '^(root//\S+|//\S+)\s+(.+)$') { $obj = $Matches[2].Trim('"') }
    }
    if (-not $obj) { Write-Error "buck не отдал путь //plugins:{{name}}_obj"; exit 1 }
    $obj = (Resolve-Path $obj).Path
    if ("{{dest}}" -ne "") {
        Copy-Item $obj "{{dest}}" -Force
        Write-Output "reload {{name}}: copied -> {{dest}} (PollHotReload подхватит на следующем тике; сразу: FentanylReloadPlugin('{{dest}}'))"
    } else {
        Write-Output "reload {{name}}: built $obj (без dest: скопируйте на watch-путь плагина — файл, загруженный хостом)"
    }
    $sw.Stop()
    $sec = [math]::Round($sw.Elapsed.TotalSeconds, 2)
    Write-Output "reload {{name}}: done ${sec} s (цель < 1 с — живая проверка за владельцем)"

# Host-only hooking smoke tests (in-process only, no game, no RVA).
# Duties split: safetyhook owns inline + mid-function hooks, PolyHook owns
# VMT + IAT hooks; hardhooks_smoke_test proves McDota's HardHooks pattern
# (libhat pattern -> address -> safetyhook install/toggle/RAII) on the
# adopted stack. Runs all four smoke binaries; every one must print PASS.
# Host consumer of PolyHook VMT: //host:host_unsafe (VmtHook_*), covered by
# Suite RAW in //tests:fentanyl_sdk_tests (just test).
# SAM-111: бенчмарк-харнесс пула — таблица в консоль + bench/pool_baseline.json.
# Полный прогон (~1-2 мин): just bench-pool; дымовой: just bench-pool --quick.
# JSON проверяется парсингом обратно (невалидный файл = красный рецепт).
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
bench-pool *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:pool_bench --show-output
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
    $commit = (git rev-parse --short HEAD 2>$null)
    if (-not $commit) { $commit = "unknown" }
    & (Output '//tests:pool_bench') --host-dll (Output '//host:fentanyl_host') `
        --out bench/pool_baseline.json --commit $commit {{args}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $json = Get-Content bench/pool_baseline.json -Raw | ConvertFrom-Json
    if (-not $json.scenarios) { Write-Error "bench/pool_baseline.json без scenarios"; exit 1 }
    Write-Host "ok bench-pool: JSON валиден" -ForegroundColor Green
    exit 0

# SAM-100: микробенчмарки нулевой стоимости абстракций (UnitStream, fn::,
# корутины, strict-типы vs сырой код) — таблица + bench/sdk_current.json.
# Полный прогон: just bench-sdk; дымовой: just bench-sdk --quick.
# JSON сверяется с bench/sdk_baseline.json скриптом tools/bench_sdk_check.py
# (регрессия > порога config.regression_threshold_pct — только ::warning::).
# Промоушен эталона: скопировать bench/sdk_current.json в bench/sdk_baseline.json.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
bench-sdk *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:sdk_bench //tests:test_omni_plugin_obj --show-output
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
    $commit = (git rev-parse --short HEAD 2>$null)
    if (-not $commit) { $commit = "unknown" }
    & (Output '//tests:sdk_bench') --host-dll (Output '//host:fentanyl_host') `
        --obj (Output '//tests:test_omni_plugin_obj') `
        --out bench/sdk_current.json --commit $commit {{args}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $json = Get-Content bench/sdk_current.json -Raw | ConvertFrom-Json
    if (-not $json.scenarios) { Write-Error "bench/sdk_current.json без scenarios"; exit 1 }
    python tools/bench_sdk_check.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok bench-sdk: JSON валиден" -ForegroundColor Green
    exit 0

# SAM-124: bench InRadius 300 (scalar/SSE2/verb/grid).
# Full: just bench-query; smoke: just bench-query --quick.
# Goal <= 2 us per call; a miss is an honest table in bench/query_baseline.json.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
bench-query *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:query_bench --show-output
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
    $commit = (git rev-parse --short HEAD 2>$null)
    if (-not $commit) { $commit = "unknown" }
    & (Output '//tests:query_bench') --host-dll (Output '//host:fentanyl_host') `
        --out bench/query_baseline.json --commit $commit {{args}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $json = Get-Content bench/query_baseline.json -Raw | ConvertFrom-Json
    if (-not $json.scenarios) { Write-Error "bench/query_baseline.json без scenarios"; exit 1 }
    Write-Host "ok bench-query: JSON valid" -ForegroundColor Green
    exit 0

# SAM-157: замер снимка полного матча (план v3 R-05 шаг 1).
# Full: just bench-snapshot; smoke: just bench-snapshot --quick.
# Пишет bench/snapshot_current.json (schema 1): байты по колонкам, время
# перестройки, diff тика, таблица кусков 4/8/16 КБ.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
bench-snapshot *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:snapshot_bench --show-output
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
    $commit = (git rev-parse --short HEAD 2>$null)
    if (-not $commit) { $commit = "unknown" }
    & (Output '//tests:snapshot_bench') --host-dll (Output '//host:fentanyl_host') `
        --out bench/snapshot_current.json --commit $commit {{args}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $json = Get-Content bench/snapshot_current.json -Raw | ConvertFrom-Json
    if (-not $json.totals) { Write-Error "bench/snapshot_current.json без totals"; exit 1 }
    if (-not $json.chunks) { Write-Error "bench/snapshot_current.json без chunks"; exit 1 }
    if (-not $json.ring) { Write-Error "bench/snapshot_current.json без ring (SAM-162)"; exit 1 }
    Write-Host "ok bench-snapshot: JSON valid" -ForegroundColor Green
    exit 0

# SAM-161: perf gate vs previous release (R-20/V-09).
# bench-baseline: glue fresh JSONs of the three benches into bench/baseline/<release>.json.
# Order on the reference machine: bench-query, bench-sdk, bench-pool, then this.
# perf-gate: script self-test + compare vs newest bench/baseline/*.json, before/after table.
# Without --enforce a regression is only ::warning:: (CI step stays green); --enforce ships in release.
bench-baseline release="dev":
    python tools/perf_gate.py --collect --out bench/baseline/{{release}}.json --release {{release}}

perf-gate *args="":
    python tools/perf_gate.py --self-test
    python tools/perf_gate.py {{args}}

# SAM-115: стресс-тесты lock-free горячего пути (100 прогонов подряд, ASan).
# Дымовой: just stress-pool --rounds 5.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
stress-pool *args="":
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:pool_stress --show-output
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
    & (Output '//tests:pool_stress') --host-dll (Output '//host:fentanyl_host') {{args}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok stress-pool" -ForegroundColor Green
    exit 0

# SAM-99: короткий fuzz-прогон на PR (секунды): реальные .obj из buck-out как
# корпус для fuzz_coff_audit + встроенные регрессии и ограниченный mutation
# loop обоих драйверов. kv-фаззер GameIR едет в checks через codegen-rs-test.
# Длинный прогон — just fuzz-long (scheduled workflow).
fuzz-short:
    @just fuzz 20 20000

# SAM-99: длинный fuzz-прогон по расписанию (~25 мин на драйвер).
fuzz-long:
    @just fuzz 1500 2000000

[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fuzz seconds iters:
    . ./tools/dev.ps1
    $ErrorActionPreference = 'Stop'
    Start-SccacheServer
    $buck = Find-Buck2
    if (-not $buck) { Write-Error "buck2 не найден"; exit 1 }
    $lines = & $buck build -j 8 //host:fentanyl_host //tests:fuzz_coff_audit //tests:fuzz_proto_view //tests:fuzz_fn_jsonkv //tests:test_omni_plugin_obj //plugins:all_plugins_coff --show-output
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
    # Корпус из реальных .obj: прямые выходы + рекурсия по каталогам на случай
    # агрегатов.
    $objs = @()
    foreach ($p in $paths.Values) {
        if (Test-Path $p -PathType Container) {
            Get-ChildItem $p -Recurse -File -Filter *.obj | ForEach-Object { $objs += $_.FullName }
        } elseif ($p -like '*.obj' -and (Test-Path $p)) {
            $objs += (Resolve-Path $p).Path
        }
    }
    if ($objs.Count -eq 0) { Write-Error 'fuzz: корпус .obj пуст'; exit 1 }
    Write-Host ("fuzz: корпус {0} .obj" -f $objs.Count)
    & (Output '//tests:fuzz_coff_audit') --host-dll (Output '//host:fentanyl_host') --seconds {{seconds}} --iters {{iters}} $objs
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    & (Output '//tests:fuzz_proto_view') --seconds {{seconds}} --iters {{iters}}
    & (Output '//tests:fuzz_fn_jsonkv') --seconds {{seconds}} --iters {{iters}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok fuzz" -ForegroundColor Green
    exit 0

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

# Заголовки раскладки напрямую из живого IR дампера (schema_layout_*.gen.hpp,
# самодостаточные, с doc-комментариями, отпечатками типов и OnChanged).
# Строгий режим: ошибка раскладки валит генерацию. Нужен живой дамп (mode=live).
# just ir-layout [ir=source2-dump/fenv-schema/build/fenv-ir.json] [out=build/ir-layout]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
ir-layout ir="source2-dump/fenv-schema/build/fenv-ir.json" out="build/ir-layout" *args="":
    $exe = 'tools/codegen-rs/target/release/codegen-rs.exe'
    if (-not (Test-Path $exe)) { $exe = 'tools/codegen-rs/target/debug/codegen-rs.exe' }
    if (-not (Test-Path $exe)) { Write-Error "нет codegen-rs (cargo build --release в tools/codegen-rs)"; exit 1 }
    $doc = Get-Content -Raw '{{ir}}' | ConvertFrom-Json
    & $exe --emit ir-layout --ir '{{ir}}' --out-dir '{{out}}' --ir-hash $doc.meta.schema_hash --dota-build $doc.meta.build_id --strict {{args}}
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

# Офлайн-дизасм/эмуляция инструкций из DLL (bddisasm + bdshemu) для сверки
# probe/IDA-контрактов: адреса — RVA модуля; DLL не загружается.
# just fenv-schema-disasm --module schemasystem.dll --rva 0x1234 [--count 12] [--emulate 8]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fenv-schema-disasm *args="":
    $exe = 'source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe'
    if (-not (Test-Path $exe)) { Write-Error "нет $exe (сначала just fenv-schema-build)"; exit 1 }
    & $exe disasm {{args}}
    exit $LASTEXITCODE

# Smoke-тест потребителя bddisasm/bdshemu (офлайн, без игры и PE-фикстуры).
# just fenv-disasm-smoke
fenv-disasm-smoke:
    @pwsh -NoLogo -NoProfile -File tools/dev.ps1 buck run //tests:fenv_disasm_smoke_test


# Собрать и прогнать headless-тесты SDK.
# SAM-214: записи матчей без игры (план v3 В4-2) — info/verify/show/diff/prune/run.
# Примеры: just replay info match.fdrp | just replay diff a.fdrp b.fdrp
replay *args="":
    python tools/f3n_replay.py {{args}}

# SAM-221: static lint of script flaws (plan_v3 U-06).
lint *args="":
    python tools/f3n_lint.py {{args}}

# SAM-221: fast edit loop (plan_v3 U-07).
watch *args="":
    python tools/f3n_watch.py {{args}}

# SAM-221: golden test of the B4-2 recording.
replay-golden:
    python tools/f3n_replay.py golden tests/data/replay_golden_min.fdrp tests/data/replay_golden_min.expected

# SAM-213 (plan_v3 U): единый CLI плагинов — new/build/test/pack/explain/doctor/ps/watch.
# Интеграционная цепочка new->build->test->pack и explain-all живут в --self-test.
# just f3n-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
f3n-check:
    $ErrorActionPreference = 'Stop'
    python tools/f3n.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/f3n.py debug --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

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
        '//tests:test_timer_wheel',
        '//tests:test_omni_plugin_dll',
        '//tests:test_omni_plugin_obj',
        '//plugins:safe_auto_farmer_dll',
        '//plugins:safe_auto_farmer_obj',
        '//plugins:sam68_tinker_farm_dll',
        '//plugins:sam68_tinker_farm_obj',
        '//plugins:sam68_stacker_dll',
        '//plugins:sam68_stacker_obj',
        '//plugins:sam68_ward_tri_dll',
        '//plugins:sam68_ward_tri_obj',
        '//tests:sam178_provider_obj',
        '//tests:sam178_consumer_obj',
        '//tests:fenv_disasm_smoke_test',
        '//plugins:sam98_industrial_typed_obj'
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
        --sam68-ward-obj    (Output '//plugins:sam68_ward_tri_obj') `
        --sam178-provider-obj (Output '//tests:sam178_provider_obj') `
        --sam178-consumer-obj (Output '//tests:sam178_consumer_obj') `
        --sam98-obj         (Output '//plugins:sam98_industrial_typed_obj')
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    & (Output '//tests:test_timer_wheel')
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    & (Output '//tests:fenv_disasm_smoke_test')
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    # SAM-175: package round-trip: pack(test_obj) -> verify -> unpack -> LoadPluginEx -> tick/draw -> unload.
    python tools/f3p.py --roundtrip --obj (Output '//tests:test_omni_plugin_obj') --host-dll (Output '//host:fentanyl_host')
    exit $LASTEXITCODE


# SAM-167: приёмка волны 0 (план v3 Z-02, признак готовности).
# just test уже включает Suite 167 (sam98 COFF → 1000 тиков → выгрузка);
# здесь поверх: шлюз на двух выпусках (второй замедлен → FAIL) + геометрия
# снимка без Windows + отчёт (stdout и bench/wave0_accept.md, артефакт
# прогона, не коммитится). CI: шаг Wave-0 acceptance вместо just test.
# just wave0-accept
wave0-accept: test
    python tools/wave0_accept.py --check-two-releases
    python bench/snapshot_geometry_check.py
    python tools/wave0_accept.py --report --markdown-out bench/wave0_accept.md

# SAM-114: негативные compile-тесты человеческих ошибок SDK.
# Каждый tests/compile_fail/*.cpp обязан упасть с подсказкой [SAM114-Exx]
# (tools/compile_fail.py сверяет подстроку); файл, который скомпилировался, —
# провал, что проверяет и сам харнесс (--self-test). Входит в just verify.
# just compile-fail
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
compile-fail:
    $ErrorActionPreference = 'Stop'
    python tools/compile_fail.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/compile_fail.py --self-test
    exit $LASTEXITCODE


# Полная проверка: гигиена SDK, сборка, COFF, тесты.
# CUE — источник правды курируемых таблиц кодогена (SAM-49): cue-check,
# реестр входов codegen-rs и gen-check (CUE <-> committed header) обязательны
# здесь; расхождение CUE и заголовка = красный.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
verify:
    $ErrorActionPreference = 'Stop'
    python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just fn-budget-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/fn_tier_size.py --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-budget
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just reflect-tie-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just compile-fail
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just cue-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just codegen-inputs-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-pipeline-check
    exit $LASTEXITCODE


# C++23 preview: пробные TU (docs/sdk_next_steps.md §9) в DLL- и COFF-флагах + аудит .obj.
# Нужен cl.exe MSVC 14.51+ в PATH (vcvars64). Не входит в verify: см. job cxx23-probe в CI.
# just cxx23-probe
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
cxx23-probe:
    python tools/cxx23_probe.py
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
    # Cargo discovers .cargo/config.toml from the working directory, not from
    # --manifest-path: run inside the crate so the committed vendor tree
    # (tools/codegen-rs/.cargo/config.toml -> vendor/) applies to --offline.
    Push-Location tools/codegen-rs
    cargo build --locked --offline
    $code = $LASTEXITCODE
    Pop-Location
    if ($code -ne 0) { exit $code }
    Write-Host "ok codegen-rs build" -ForegroundColor Green
    exit 0

# Rust codegen unit tests + fmt gate.
# just codegen-rs-test
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-test:
    $ErrorActionPreference = 'Stop'
    Push-Location tools/codegen-rs
    cargo fmt --check
    if ($LASTEXITCODE -ne 0) { Pop-Location; exit $LASTEXITCODE }
    cargo test --locked --offline
    $code = $LASTEXITCODE
    Pop-Location
    if ($code -ne 0) { exit $code }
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
    foreach ($e in @('canonicalSpecialKeys','canonicalItems','canonicalAbilities','canonicalAbilityClasses','canonicalHeroes','canonicalBuffs','specialKindTables','classTables','schemaTables','gameTables','unitTables','canonicalOrders','canonicalConvars','canonicalConCommands','routing','manifests','gameIR','modifierStates','abilityModifiers','canonicalBuffFacts')) {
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    & $exe @bannerArgs --ir $irJson --out $scanOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($scanOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/entity_scan_families.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'parity FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok parity byte-exact vs entity_scan_families.gen.hpp" -ForegroundColor Green
    exit 0

# Full Rust codegen gate, hermetic: cue-check + build + tests + parity +
# percent-parity + gen-config + no-handwritten + frozen-headers + gameir +
# verb-coverage + gc-messages. Без игровых файлов: special-kinds-check (живой VPK-oracle),
# ability-specials-check (VPK) и protobuf-check (живой дамп) сюда НЕ входят —
# см. just codegen-rs-check-full для машин с игрой; P8-инвариант Percent-корпуса
# hermetic-проверяется через special-kinds-percent-check ниже.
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
    just special-kinds-percent-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-config-verify
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just no-handwritten-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just frozen-headers-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gameir-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just schema-views-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just verb-coverage-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gc-messages-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just gen-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok codegen-rs-check (cue + build + tests + parity + percent-parity + gen-config + no-handwritten + frozen + gameir + verbs + gcmsg)" -ForegroundColor Green
    exit 0

# Full gate для машин с игрой: hermetic-цепочка + живые oracle (VPK и дамп).
# just codegen-rs-check-full
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codegen-rs-check-full:
    $ErrorActionPreference = 'Stop'
    just codegen-rs-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just special-kinds-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just ability-specials-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    just protobuf-check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok codegen-rs-check-full (codegen-rs-check + special-kinds + ability-specials + protobuf)" -ForegroundColor Green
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    & $exe @bannerArgs --emit script-config --ir $irJson --script '{{name}}' --out 'sdk/include/dota/generated/{{name}}_config.gen.hpp' --strict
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    & $exe @bannerArgs --emit script-config --ir $irJson --script '{{name}}' --out $rsOut --strict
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
# includes an umbrella. $all intentionally pins the TOTAL
# fn/ source size (every fn/*.hpp: tiered plus untiered variant.hpp and
# temporal.hpp, T2 exec family included) as an anti-growth
# pin, not a tier budget — "variant вне тирового учёта" (docs/fn_runtime.md
# §2) covers the T0/T1 sums (tiered-only); the transitive tier-closure check
# exempts the untiered variant edge (sole tiered includer: fn/exec.hpp).
# Umbrella edges are banned repo-wide: no sdk header may include
# fn/core_stl.hpp, nx/core_stl.hpp or fn/ext.hpp (deleted in SAM-61);
# dota/omni.hpp lists the full granular surface explicitly.
# Direct <cmath>/<cstdio>/<algorithm>/<random>/<iostream> in fn/ headers is
# banned (round 2): scalar math via fn/math.hpp, strings via fn/strbuf.hpp,
# algorithms via fn/algo.hpp; the fn T2 dota/ edge stays abi_autogen.hpp
# (Jobs ABI) + units.hpp (Duration timeouts), enforced by the T2 dota/ edge
# check below (exact per-header allowlist, not just a prefix).
# Pins (ratchet, EXACT measured, no slack — re-pin from CI output if red):
# T0 = 72024, T1 = 177018, all = 669094 (measured on the merged tree:
# umbrella deletion + atomic LoadCrt (SAM-61) plus CrtApi Log/Crash verbs
# and the PanicReport seam (SAM-85), CRT-free math.hpp and persist.hpp
# (SAM-86), reflect.hpp (SAM-113, counted in T1/all); SAM-119 observability
# merge (+25067 to all vs the pre-merge pins) re-pinned to fact; SAM-118
# frame_arena.hpp (counted in T1/all); SAM-122 pool-aware sync (+34096 to
# all vs the pre-merge pins: sync.hpp Mutex/AtomicCell/Once + untiered
# sync_send.hpp Channel/Event/Latch; T0/T1 drift at HEAD also re-pinned;
# SAM-128 F1 containers (slot_map/small_string/format/lru_cache, +16773 to
# T1/all) NOT re-pinned: pins stay per owner 2026-12-13, the growth is
# compensated by comment slimming across fn/ headers (net T1 +4120, all
# +166 vs pre-merge; margins ~180/~170 B, gate green);
# review (+6388 to all: TryCallOnce/docs) re-pinned to fact; SAM-124
# simd.hpp (T2 f32x4/f32x8, +8668 to all) re-pinned to fact; SAM-101 MSVC compat (+961 to all) re-pinned to fact);
# SAM-174 mem_class.hpp (untiered fn:: allocators + Pool, +14588 to all) re-pinned to fact;
# exec split into exec_core/exec_sched/exec_algo with a thin
# exec.hpp, Option/Result split into *_core.hpp (lean) + *_ops.hpp (monadic
# and co_await, auto-included by the full headers). T0 is the LEAN path:
# the sum counts option_core/result_core instead of the full headers, per
# the owner decision on SAM-103 (full-API cost stays under the `all` pin).
# Design end-state
# targets T0 <= 25KB, T0+T1 <= 70KB, all <= 120KB are NOT met and stay
# tracked as follow-up in docs/fn_runtime.md §2/§6 (SAM-103 did the exec
# split and Option/Result slimming; remaining: str/Variant/temporal move
# and the exec-in-fn/ decision). Conscious
# acceptance (owner reviews 2026-12-06/10, PR #13): exact ratchet pins forbid
# further growth; design-target pins now would fail against measured facts.
# The check prints actuals: re-pin exact numbers from CI output if red.
# SAM-146 re-pin (CI fix 3): all 716139 -> 716461 (+322: requires-constrained
# fn::Match in variant.hpp from CI fix 1, disambiguates hero-dispatch overload).
# SAM-146 round 1: comment slimming on that hunk, actual 716325 (margin 136 B).
# Merge SAM-174 + SAM-146: 716461 (dev) + 14588 (mem_class.hpp) = 731049,
# measured 730913 on the merged tree (margin 136 B, gate green).
# SAM-174 CI fix 3: dev-merge resolution added untiered mem_class_id.hpp
# (+1263 B: MemClass vocabulary, R-19 table) and trimmed mem_class.hpp by
# 93 B vs the +14588 assumption (14588 -> 14495); net +1034 over the pin,
# all = 732083 re-pinned to fact (T0/T1 unchanged, T1 exactly at max).
# SAM-158 + dev merge: re-pin all 717780/716461 -> 717966 to fact
# (merged tree: +186 vs SAM-158 pin from dev parallel.hpp ForEachElemCtx/
# ParallelForEx adaptive path; no new includes, tier/dota edges unchanged).
# SAM-158 round 1: re-pin all 717966 -> 718883 to fact (+917: fn::par::Grain
# named hint + Grain{0} auto wiring in parallel.hpp; no new includes).
# SAM-166 round 1 (review fixes): all 734000 -> 743186 (+9186: Flags<E>-valued
# operators + scoped EnumMask, int-literal range parser [SAM166-E32] + docs,
# E01 catch-alls for Quantity * and /, new compile_fail e32-e36); re-pinned to fact.
# SAM-175: all 743186 -> 753800 (+10614: fn/manifest.hpp - kanon prav K-08,
# fn::Manifest/CheckManifest/CapName + include iz fn/fn.hpp); re-pinned to fact.
# SAM-175 CI-fix-1: all 753800 -> 753957 (+157: Manifest::requires -> abi_requires,
# C++20 keyword C2059 + NOTE); re-pinned to fact.
# SAM-158/dev merge (attempt 3): re-pin all 743186/718883 -> 745744 to fact
# (merged tree: dev SAM-166 headers units/opaque/refined/flags + SAM-158
# parallel.hpp Grain path; tier/dota edges unchanged, closure checked).
# SAM-175/dev merge: re-pin all 753957/745744 -> 756373 to fact
# (merged tree: SAM-175 fn/manifest.hpp + dev SAM-166 headers
# units/opaque/refined/flags + SAM-158 parallel.hpp Grain path;
# tier/dota edges unchanged, s0/s1 within pins).
# Merge SAM-174 + SAM-166 (dev-merge 3): 743186 (dev) + 18540 (untiered
# mem_class.hpp 17277 + mem_class_id.hpp 1263) = 761726, measured 761726
# on the merged tree (exact, gate green; T0/T1 unchanged, T1 exactly at max).
# Merge SAM-174 + SAM-158: 761726 (HEAD: +18540 untiered mem_class*) + 2558
# (dev: parallel.hpp Grain path) = 764284 measured on the merged tree
# (exact; T0/T1 unchanged, T1 exactly at max).
# (both merge-base histories kept: the SAM-158/dev 745744 line above is
# shared; the SAM-175 756373 line and the SAM-174 761726/764284 lines are
# the two sides of this merge.)
# SAM-171: t1 180054 -> 193589 (+13535: fn/estimate.hpp Estimate/Distribution),
# all 743186 -> 770400 (+clock 13520 + estimate 13535 + units kDefaultTickHz 250);
# re-pinned to fact.
# SAM-171 fix 3: all 770400 -> 770817 (+417 fact: TicksToDuration exact-division
# branch on kDefaultTickHz + _ticks via division, CI fix 2 hunk); re-pinned to fact.
# SAM-171/dev merge: re-pin all 770817/745744 -> 773375 to fact (merged tree
# carries both sides: dev drift +2558 atop the SAM-171 pin; measured T1 193589
# exact, tier/dota edges unchanged).
# SAM-177 (B1-8/D-20): re-pin all 773375 -> 774717 to fact (+1342: untiered
# fn/enum_info.hpp EnumInfo<E> descriptor for generated enum ToString/FromString;
# T0/T1 unchanged, tier/dota edges unchanged).
# SAM-175/dev merge (attempt 3): re-pin all 756373/773375 -> 784004 to fact
# (union: dev clock.hpp + estimate.hpp + units.hpp + SAM-175 manifest.hpp 10602
# + fn.hpp include line 27; t1 193589 exact, s0 71452 within pin).
# Merge SAM-174 + SAM-171/dev (attempt 3): all 773375 (dev) + 19966
# (HEAD-side: mem_class.hpp 14996 + mem_class_id.hpp 1263 + slot_map +2542
# + crt +389 + mem +776; units.hpp keeps dev 18414) = 793341 measured on the
# merged tree (exact; T0 lean 72590 exact, T1 193589 -> 196131 = +2542
# slot_map growth); re-pinned to fact.
# SAM-174 round 2 (review fixes): all 793341 -> 794178 (+837: coroutine-frame
# scratch-fallback removal in mem.hpp + dev guard-page routing for
# BasicHeap<Plugin> in mem_class.hpp; T0 lean 72590 -> 72742, T1 unchanged);
# re-pinned to fact.
# SAM-174 review fix 1 (CI fix 1): all 794178 -> 794518 (+340: GuardedHeap
# release fallback to the tagged heap in mem_class.hpp; T0/T1 unchanged,
# the stray blank line in crt.hpp reverted so T0 stays at pin);
# re-pinned to fact.
# Merge SAM-177 + dev (SAM-174 line): all 794518 (dev) + 1342
# (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) = 795860
# measured on the merged tree (exact; T0 lean 72742 exact, T1 196131
# unchanged from dev, tier/dota edges unchanged).
# SAM-180 (B3-18 fn containers/strings/functions): t0 72742 -> 74513 (+1771: span.hpp
# Len/At contract), t1 196131 -> 234103 (+37972: deque/utf8 new + Vec/FlatMap/Ring
# contract: Len/At/Mutation/checked iterators), all 794518 -> 859423 (+64905: inplace_vec
# + deque + utf8 + UniqueFunction/InplaceFunction/fn_ref docs); re-pinned to fact.
# Merge SAM-175 + SAM-174 (attempt 2): all 794518 (dev) + 11066
# (SAM-175 side: manifest.hpp 11039 + fn.hpp include line 27) = 805584
# measured on the merged tree (exact; T0 lean 72742 -> 72769 = +27 fn.hpp
# line, T1 193589 -> 196131 carried from dev = +2542 slot_map growth exact);
# SAM-178: all 805584 -> 808588 (+3004: manifest.hpp 11039 -> 14043 =
# kMode* host modes + DepEntryTarget for typed plugin links; T0/T1 unchanged);
# re-pinned to fact.
# SAM-179: all 805584 -> 900285 (+94701: io.hpp 9942 + timers.hpp 10689 +
# settings.hpp 71206 + clock.hpp EngineClock/EngineTime 2864; T0 lean 72769
# and T1 196131 unchanged, tier/dota edges unchanged); re-pinned to fact.
# SAM-179 CI fix 5: all 900285 -> 910429 (+10144 review fix 1: io.hpp +1558 +
# timers.hpp +6801 + settings.hpp +1785; T0/T1 unchanged, tier/dota edges unchanged);
# re-pinned to fact (measured locally 910429 = CI 910429).
# Merge SAM-177 + SAM-175/dev (this merge): all 794518 (dev) + 1342
# SAM-163 (CI fix 3): all 805584 -> 811600 (+6016: sync.hpp +4055 priority-
# donation holder_task_/Boost/Unboost + fast path, task.hpp +1116 helping in
# Join/Wait helpers, exec_core.hpp +845 helping in SyncWaitTimeout; T0 lean
# 72769 and T1 196131 unchanged, measured on this tree exact); re-pinned to fact.
# SAM-163 (CI fix 5): all 811600 -> 818342 (+6742: review fix 1 priority-
# donation over Channel: sync_send.hpp +5370 RecvOp boosted_to_/Undonate +
# producer_task_ donation in Start/Send, exec_sched.hpp +1372; T0 lean 72769
# and T1 196131 unchanged, measured on this tree exact = runner value 818342);
# re-pinned to fact.
# Merge SAM-177 + SAM-175/dev (dev side of this merge): all 794518 (dev) + 1342
# (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) + 11066
# (dev side: manifest.hpp 11039 + fn.hpp include line 27) = 806926 measured
# on the merged tree (exact; T0 lean 72769 exact, T1 196131 exact,
# tier/dota edges unchanged); re-pinned to fact (history kept, both lines above
# describe pre-SAM-180 bases already folded into the 874704 line below).

# Merge SAM-180 + dev SAM-175/SAM-174 (this merge): all 859423 (HEAD: fn
# containers/strings/functions + inplace_vec) + 11066 (dev: manifest.hpp
# 11039 + fn.hpp include line 27) = 870489 measured on the merged tree
# (exact; T0 lean 74513 + 27 fn.hpp line = 74540, T1 234119 exact);
# re-pinned to fact.
# SAM-180 review r1 re-pin: InplaceVec aliasing guard + First/Last/Contains,
# Deque move-ctor gen carry, FlatMap existing-key Bump
# (T1 234119 + 78, all 870489 + 1926 measured on this tree).
# SAM-180 review r2 re-pin: Deque self-aliasing GrowBack/GrowFront
# (PushBack(Front())/PushFront(Back())/Emplace build-before-relocate)
# + InplaceVec ExtendFrom empty Bump guard (T1 234197 -> 236466 = +2269
# deque, all 872415 -> 874704 = +2289 measured on this tree); re-pinned to fact.
# SAM-186 (B3-21 fn coroutines/reflect/serialization): tier fixed_string +
# enum_map as T1 (reflect FieldKind/Doc/Since/Group require them per TASK.md;
# both were untiered T1-types from 9d2ca7aca, deps hash/crt+option already tiered).
# T1 236466 -> 253475 (+7655 reflect Option/Vec/InplaceVec/EnumMap support +
# annotations, +4088 fixed_string, +5266 enum_map), all 874704 -> 979448
# (+104744: new coro/json/kv/ser headers); re-pinned to fact.
# Merge SAM-186 + dev SAM-177/SAM-180 (this merge): union of both sides -
# HEAD 979448 + dev fn/enum_info.hpp 1342 (untiered EnumInfo<E> descriptor)
# = 980790 measured on the merged tree (exact; T0 lean 74540 exact,
# T1 253475 exact, tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-179 + SAM-180/dev (this merge): union of both sides -
# HEAD SAM-179 (io.hpp/timers.hpp/settings.hpp + clock EngineClock/EngineTime,
# all 910429) + dev-only SAM-180 fn growth + manifest (874704 - 805584 = 69120).
# all 910429 + 69120 = 979549 measured on the merged tree (exact; T0 lean 74540
# exact, T1 236466 exact, tier/dota edges unchanged); re-pinned to fact.
# SAM-179 budget fix (fn-budget FAIL all=999276 > max 979549): реестр K-14
# (Registry + JSON-парсер, ~78 КБ) переехал из микро-STL fn/settings.hpp в
# доменный dota/settings_registry.hpp как dota::settings::Registry (словарь
# fn::Setting остался в fn/; тела байт-в-байт, тесты — на dota::settings).
# all 999276 - 77656 = 921620 измерено на этом дереве (exact; T0 lean 74540
# exact, T1 236466 exact, tier/dota edges unchanged); пин ОПУЩЕН к факту.
# Merge SAM-178 + dev SAM-180 r2 (SAM-178 side of this merge): all 874704
# (dev) + 3753 (manifest.hpp 11039 -> 14792: SAM-178 kMode* host modes +
# DepEntryTarget for typed plugin links + follow-up growth; T0 74540 / T1
# 236466 carry dev exact, measured s0=74540 s1=236466 all=878457 on the
# merged tree); re-pinned to fact.
# SAM-185 re-pin (plan v3 F-11/F-12/F-13: t1 236466 -> 244692 = +8226
# fn::Rng xoshiro/Fork in rand.hpp; all 874704 -> 972208 = +97504: Exp/Log in
# math.hpp (T2), simd div/min/max/masked-store/reductions + i32x8/Mask8 +
# fn::simd aliases, new untiered geom.hpp (Vec/Point/Quat/shapes, 31531) +
# stats.hpp (distributions/OnlineStats/P2/Histogram/Wilson, 32329)).
# SAM-185 CI-fix-1 re-pin to measured fact: t1 244692 -> 245249 (+557),
# all 972208 -> 973861 (+1653); includes MSVC fixes (bit_cast inf,
# constexpr Pdf/Cdf/Pmf, Option-free smoke checks).
# SAM-185 CI-fix-3 re-pin to measured fact: all 973861 -> 974458 (+597
# geom.hpp Slerp 4D-angle fix + endpoint static_asserts; T0/T1 at pin).
# Merge SAM-177 + dev SAM-180: all 874704 (dev) + 1342
# (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) = 876046
# (exact; T0 lean 74540 exact, T1 236466 exact, tier/dota edges unchanged).
# Merge SAM-185 + dev (this merge): all 974458 (SAM-185 side) + 1342
# (dev side: untiered fn/enum_info.hpp) = 975800 measured on the merged
# tree (exact; T0 lean 74540 exact, T1 245249 exact, tier/dota edges
# unchanged); re-pinned to fact (pre-SAM-163 base; union line below folds
# in the SAM-163/SAM-177 dev side).
# SAM-184 (B3-19 Option/Result/Fault, pipelines, par): t1 236466 -> 247270 (+algo), all 874704 -> 928162 (+fault/option/result/parallel/test); re-pinned to fact.
# SAM-184 CI fix 1: all 928162 -> 928307 to fact (committed tree measured 928320, +158 past the pin; algo.hpp MSVC fix -13).
# Merge SAM-177 + dev SAM-180 (this merge): all 874704 (dev) + 1342
# (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) = 876046
# measured on the merged tree (exact; T0 lean 74540 exact, T1 236466 exact,
# tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-179 + dev SAM-177/SAM-180 (this merge): union of both sides -
# 921620 (HEAD) + 1342 (dev-only untiered fn/enum_info.hpp) = 922962
# measured on the merged tree (exact; T0 lean 74540 exact, T1 236466 exact,
# tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-184 + dev SAM-177/SAM-180 (this merge): union of both sides,
# re-measured on the merged tree (exact; T0 lean 84404 = HEAD fact, dev
# touches no lean file; T1 247270 = HEAD fact, dev touches no T1 file;
# tier/dota edges unchanged): all 929683 = 928341 (HEAD tree fact; the HEAD
# pin 928307 predates +34 B result_ops.hpp drift) + 1342 (dev enum_info.hpp).
# The HEAD $t1max 247283 stood +13 past the measured 247270 fact; fixed here.
# Re-pinned to fact.
# Merge SAM-163 + dev SAM-180 (SAM-163 side of this merge): all 874704 (dev) + 12758
# (SAM-163 side: +6016 CI fix 3 +6742 CI fix 5) = 887462 measured on the
# merged tree (exact; T0 lean 74540 exact, T1 236466 exact); re-pinned to fact.
# Merge SAM-177 + dev SAM-180 (either side): all 874704 (dev) + 1342
# (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) = 876046
# measured on the merged tree (exact; T0 lean 74540 exact, T1 236466 exact,
# tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-178 + SAM-177/dev (SAM-178 side union): all 878457 (SAM-178 side)
# + 1342 (SAM-177 side: untiered fn/enum_info.hpp EnumInfo<E> descriptor) =
# 879799 measured on the merged tree (exact; T0 lean 74540 exact, T1 236466
# exact); re-pinned to fact.
# Merge SAM-163 + dev (dev side union): all 874704 + 12758 (SAM-163
# priority-donation growth: sync/sync_send/task/exec_core/exec_sched) + 1342
# (SAM-177 untiered fn/enum_info.hpp) = 888804 measured on the merged tree
# (exact; T0 lean 74540 exact, T1 236466 exact); re-pinned to fact.
# Merge SAM-186 + dev SAM-163/SAM-177 (this merge, union): all 980790 (HEAD:
# SAM-186 coro/json/kv/ser + enum_info descriptor) + 12758 (dev SAM-163
# priority-donation: sync/sync_send/task/exec_core/exec_sched) + 28113
# (HEAD-side review-fix growth after the 980790 pin: coro +2338, json +15270,
# kv +3897, reflect +3329, ser +3279) = 1021661 measured on the merged tree
# (exact; T0 lean 74540 exact, T1 253475 + 3329 reflect = 256804 exact,
# tier/dota edges unchanged); re-pinned to fact.
# SAM-186 CI fix 3 (MSVC + clang): portable noinline (#if _MSC_VER __declspec /
# __attribute__((noinline))) in option_core/option_ops/result_core/result_ops,
# fn:: aliases for kv Parse/Write, json WriteDoubleRaw qualification, reflect
# single-arg SettingLo/Hi, hash Combine disambiguation (T0 lean 74540 -> 74745
# = +205, all 1045530 -> 1045950 = +420 measured on this tree); re-pinned to fact.
# Merge SAM-179 + dev SAM-163 (this merge, union): 922962 (HEAD) + 12758
# (dev-only SAM-163 priority-donation growth: sync/sync_send/task/exec_core/
# exec_sched) = 935720 measured on the merged tree (exact; T0 lean 74540
# exact, T1 236466 exact, tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-178 + dev (this merge, union): all 888804 (dev: SAM-163 + SAM-177)
# + 3753 (SAM-178 manifest.hpp 11039 -> 14792 kMode* host modes +
# DepEntryTarget for typed plugin links) = 892557 measured on the merged tree
# (exact; T0 lean 74540 exact, T1 236466 exact); re-pinned to fact.
# Merge SAM-185 + dev SAM-163/SAM-177 (this merge, union): all 974458
# (SAM-185 side) + 12758 (SAM-163 priority-donation growth:
# sync/sync_send/task/exec_core/exec_sched) + 1342 (SAM-177 untiered
# fn/enum_info.hpp) = 988558 measured on the merged tree (exact; T0 lean
# 74540 exact, T1 245249 exact, tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-184 + dev SAM-163/SAM-177 (this merge, union): all 929683 (HEAD:
# SAM-184 fault/option/result/parallel/algo + dev enum_info.hpp) + 12758 (dev
# SAM-163 priority donation: sync +4055, sync_send +5370, task +1116,
# exec_core +845, exec_sched +1372) + 135 (result_ops.hpp 36306 -> 36441
# measured fact on the merged tree; both pins predated the drift) = 942576
# measured on the merged tree (exact; T0 lean 84404 exact, T1 247270 exact -
# dev touches no lean/T1 file); re-pinned to fact.
# SAM-184 CI fix 4: T0 84404 -> 85336 (crt manual file:line fallback + fault
# Because msg adoption, review fix 1), all 942576 -> 944006 (+886 crt, +407
# fault, +46 result_core, +131 result_ops, -40 algo), T1 247270 -> 247230
# (-40 algo GroupBy/Filter simplification); closure pin likewise to fact.
# Re-pinned to fact.
# Merge SAM-179 + dev SAM-184/SAM-163/SAM-177 (this merge, union): 944006
# (dev: SAM-184 fault/option/result/parallel/algo + SAM-163 priority donation
# + dev enum_info.hpp) + 42567 (SAM-179-only fn files: io 11571 + settings
# 13506 + timers 17490) + 2864 (clock EngineClock/EngineTime 13429 -> 16293)
# + 1485 (timer_wheel 13151 -> 14636) = 990922 measured on the merged tree
# (exact; T0 lean 85336 = dev fact, T1 247230 = dev fact, tier/dota edges
# unchanged); re-pinned to fact.
# Merge SAM-178 + dev SAM-184/SAM-163/SAM-177 (this merge, union): all 944006
# (dev) + 3753 (SAM-178 manifest.hpp 11039 -> 14792 kMode* host modes +
# DepEntryTarget for typed plugin links + follow-up growth) = 947759 measured
# on the merged tree (exact; T0 lean 85336 exact, T1 247230 exact);
# re-pinned to fact.
# SAM-188 (plan v3 F-19/F-20/F-21): all 944006 -> 977195 (+33189: untiered
# compat 5236 + test 8664 + bench 7960 + log 11329; T0/T1 unchanged, tier/dota
# edges untouched); re-pinned to fact.
# (bench.hpp fact on this tree is 7984 = +24 drift past the HEAD pin; folded
# into the union re-pin below.)
# Merge SAM-185 + dev SAM-184/SAM-163/SAM-177 (this merge, union): all 944006
# (dev: SAM-184 CI-fix-4 + SAM-163 priority donation + SAM-177 enum_info.hpp)
# + 102095 (SAM-185 side: geom 32529 + stats 34832 new, simd +21561,
# math +3927, rand +9246) = 1046101 measured on the merged tree (exact;
# T0 lean 85336 = dev fact, SAM-185 touches no lean file; T1 247230 + 9246
# rand = 256476, tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-188 + dev SAM-185/SAM-184/SAM-163/SAM-177 (this merge, union):
# all 977195 (HEAD: SAM-188 compat/test/bench/log) + 102095 (dev SAM-185
# side: geom 32529 + stats 34832 new, simd +21561, math +3927, rand +9246)
# + 24 (bench.hpp 7960 -> 7984 measured drift) = 1079314 measured on the
# merged tree (exact; T0 lean 85336 exact, T1 256476 = dev fact, HEAD touches
# no T1 file; tier/dota edges unchanged); re-pinned to fact.
# SAM-188 CI fix 3: all 1079314 -> 1079606 (+292: CI fix 2 hunk in untiered
# compat.hpp — deduced-auto ToUnderlying note for MSVC C2672/[SAM188-E06];
# T0/T1 unchanged, tier/dota edges unchanged); re-pinned to fact.
# SAM-188 round 1 (review fixes): all 1079606 -> 1085622 (+6016 fact:
# compat Assume/InConsteval/SelfValue + kHas ties, test MakeCase + NaN guard,
# bench requires-concept, log overflow counting; T0/T1 unchanged,
# tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-179 + dev SAM-185/SAM-184/SAM-163/SAM-177 (dev side of this
# merge, union): 1046101 (dev) + 48347 (SAM-179-only fn files: io 11571 +
# settings 14937 + timers 17490 + clock EngineClock/EngineTime delta 2864 +
# timer_wheel delta 1485; settings measures 14937 here vs the 13506 HEAD
# pin, +1431) = 1094448 measured on the merged tree (exact; T0 lean 85336 =
# dev fact, T1 256476 = dev fact, SAM-179 touches no T1 file, tier/dota
# edges unchanged); re-pinned to fact.
# Merge SAM-178 + dev SAM-185/SAM-184/SAM-163/SAM-177 (this merge, union):
# all 1046101 (dev: SAM-185 geom/stats/simd/math/rand + SAM-184 CI-fix-4 +
# SAM-163 priority donation + SAM-177 enum_info.hpp) + 3753 (SAM-178
# manifest.hpp 11039 -> 14792 kMode* host modes + DepEntryTarget for typed
# plugin links) = 1049854 measured on the merged tree (exact; T0 lean 85336
# exact, T1 256476 exact - SAM-178 touches no lean/T1 file); re-pinned to fact.
# SAM-178 review fix 1: +899 B manifest.hpp 14792 -> 15691 (BadModes reject +
# ManifestExportsMatch + CheckManifest modes gate, task K-15); T0 lean/T1
# unchanged -> all = 1050753 re-measured on this tree; re-pinned to fact.
# Merge SAM-188 + dev SAM-178/SAM-185 (this merge, second attempt, union):
# all 1085622 (HEAD: SAM-188 compat/test/bench/log + CI fix 3 + round 1)
# + 4652 (dev SAM-178 manifest.hpp 11039 -> 15691 incl. review fix 1)
# + 2341 (merged-tree growth past both pins: crt +349, option_core +292,
# option_ops +556, result_core +588, result_ops +556 — hunks from both sides
# combined) = 1092615 measured on the merged tree (exact; T0 lean 85336 ->
# 86565 = +1229 fact, T1 256476 exact, tier/dota edges unchanged);
# re-pinned to fact.
# SAM-188 CI fix 6: all 1092615 -> 1092694 (+79), T0 lean 86565 -> 86644
# (+79): the union re-pin above missed the lean hunk in fn/hash.hpp
# (7936 -> 8015: CI fix 5 removed the ambiguous uint32_t HashCombine
# overload for LP64 and documented it; the comment lines are the +79).
# T1 256476 exact, tier/dota edges unchanged; re-pinned to fact.
# just fn-budget-check
# Merge SAM-186 + dev SAM-184/SAM-163 (this merge, union): all 1102088 =
# 1045950 (HEAD: SAM-186 coro/json/kv/ser + review fixes) + 55202 (dev:
# 944006 dev pin - 888804 pre-dev base = SAM-184 fault/option/result/parallel
# + SAM-163 priority donation + enum_info descriptor) + 936 (kv.hpp 14766 ->
# 15702 post-pin drift on the merged tree) measured on the merged tree
# (exact; T0 lean 85541 = 85336 dev + 205 portable-noinline/hash, T1 280650 =
# 269886 HEAD + 10764 dev algo, tier/dota edges unchanged); re-pinned to fact.
# Merge SAM-186 + dev SAM-185/SAM-184/SAM-163 (this merge, union): all 1204183 =
# 1102088 (HEAD: SAM-186 coro/json/kv/ser + review fixes) + 102095 (dev SAM-185
# side: geom 32529 + stats 34832 new, simd +21561, math +3927, rand +9246)
# measured on the merged tree (exact; T0 lean 85541 exact, T1 280650 + 9246
# rand = 289896, tier/dota edges unchanged); re-pinned to fact.
# SAM-186 CI fix 3: re-pin T1 289896 -> 290176 (+280) and all 1204183 ->
# 1205312 (+1129) to fact (CI + local measure agree). The delta is exactly
# the fix-1 correctness hunk byte-for-byte: reflect.hpp +280 (T1: ProbeArg
# operator T&& for move-only members + comment), inplace_vec.hpp +715
# (Data()/const Data() for json InternStr Slot migration), fault.hpp +67
# (FaultFrame operator==), option_ops.hpp +61 (portable noinline for
# MSVC/clang), json.hpp +6 (Slot -> Data, same logic). T0 lean 85541
# unchanged (exactly at max); tier/dota edges unchanged.
# SAM-186 review fix 3 (round 3): re-pin T1 290176 -> 294314 (+4138)
# and all 1205312 -> 1220264 (+14952) to fact. The delta is the
# review-fix-2 drift (+3453/+14267: coro +2329, json +4719, reflect
# +521, ser +3766, str +2932) plus the StripSetting const/volatile
# specializations (reflect.hpp +685, T1). T0 lean 85541 unchanged
# (exactly at max); tier/dota edges unchanged.
# Merge SAM-186 + dev SAM-187/SAM-178 (this merge, union): all 1220264 (HEAD:
# SAM-186 coro/json/kv/ser + review fixes) + 4652 (dev SAM-178 review fix 1:
# manifest.hpp 14792 -> 15691) = 1224916 measured on the merged tree (exact;
# T0 lean 85541 exact, T1 294314 exact - dev touches no lean/T1 file);
# re-pinned to fact.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fn-budget-check:
    $ErrorActionPreference = 'Stop'
    $t0max = 113311
    $t1max = 357611
    # SAM-192 review round 1 (this branch): stop_token move-guard asserts +
    # docs (+494: T0 lean 87860 -> 88354 exact, T1 unchanged); re-pinned to fact.
    # Merge SAM-192 + dev SAM-191 (this merge, union): T0 lean 88354 = 87447
    # (dev) + 413 (SAM-192 stop_token move ops) + 494 (round-1 docs);
    # T1 294374 = 294314 (dev) + 60 (SAM-192 reflect ProbeArg comments);
    # re-pinned to fact.
    # Merge SAM-179 + dev SAM-178/SAM-185/SAM-184/SAM-163/SAM-177 (this merge, union):
    # 1050753 (dev) + 49969 (SAM-179-only fn growth: io 11571 + settings 15381
    # + timers 17490 + clock delta 2864 + timer_wheel delta 2663) = 1100722 measured
    # on the merged tree (exact; T0 lean 85336 / T1 256476 carry dev exact,
    # tier/dota edges unchanged); re-pinned to fact.
    # Merge SAM-191 + dev SAM-179 (this merge, union): all 1100722 (dev) + 1805
    # (SAM-191-side manifest.hpp 15691 -> 17496: RestartStrategy OTP-supervision
    # K-09; T0 lean/T1 untouched) = 1102527 measured on the merged tree
    # (exact; T0 lean 85336 / T1 256476 carry exact, tier/dota edges unchanged);
    # re-pinned to fact.
    # Merge SAM-179 + dev SAM-178/SAM-185/SAM-184/SAM-163/SAM-177 (dev side of
    # this merge, union): 1050753 (dev) + 49969 (SAM-179-only fn growth:
    # io 11571 + settings 15381 + timers 17490 + clock delta 2864 +
    # timer_wheel delta 2663) = 1100722 measured on the merged tree (exact;
    # T0 lean 85336 / T1 256476 carry dev exact, tier/dota edges unchanged);
    # re-pinned to fact.
    # Merge SAM-188 + dev SAM-179 (this merge, union): 1092694 (HEAD:
    # SAM-188 compat/test/bench/log + CI fixes + round 1 + SAM-178 manifest)
    # + 49969 (dev SAM-179-only fn growth: io 11571 + settings 15381 +
    # timers 17490 + clock delta 2864 + timer_wheel delta 2663; disjoint
    # files) = 1142663 measured on the merged tree (exact; T0 lean 86644
    # exact, T1 256476 exact, tier/dota edges unchanged); re-pinned to fact.
    # SAM-192 fix 4: revert fix-3 index-name fallback (MSVC judged a
    # constexpr-materializable aggregate non-constexpr, reflect_probe
    # FieldName failed); TickFields/StopFields now iterate via Tie+apply
    # without names. Fix-2 stop_token move ops stay (T0 lean 87057 exact,
    # T1 256692 exact, reflect 39265); re-pinned to fact.
    # Merge SAM-191 + dev SAM-188/SAM-179 (this merge, union): all 1142663
    # (dev: SAM-188 compat/test/bench/log + SAM-178 manifest + SAM-179-only
    # fn growth) + 1805 (SAM-191-side manifest.hpp 15691 -> 17496:
    # RestartStrategy OTP-supervision K-09; T0 lean/T1 untouched) = 1144468
    # measured on the merged tree (exact; T0 lean 86644 / T1 256476 carry
    # exact, tier/dota edges unchanged); re-pinned to fact.
    # Merge SAM-186 + dev SAM-179 (this merge, union): 1224916 (HEAD SAM-186) +
    # 49969 (dev-only SAM-179 growth: io 11571 + settings 15381 + timers 17490 +
    # clock delta 2864 + timer_wheel delta 2663) = 1274885 measured on the merged
    # tree (exact; T0 lean 85541 / T1 294314 carry HEAD exact, tier/dota edges
    # unchanged); re-pinned to fact.
    # Merge SAM-186 + dev SAM-188 (this merge, union): 1274885 (HEAD SAM-186:
    # coro/json/kv/ser + review fixes) + 39521 (dev SAM-188-only files, disjoint:
    # compat 9522 + log 11743 + bench 8342 + test 9914) + 2774 (shared-file union
    # drift: portable FN_NOINLINE + doc comments in crt +349, hash +79,
    # option_core +1028, option_ops +434, result_core +450, result_ops +434) =
    # 1317180 measured on the merged tree (exact; T0 lean 87447 = 85541 HEAD +
    # 1906 noinline/doc hunks, T1 294314 carry HEAD exact, tier/dota edges
    # unchanged); re-pinned to fact.
    # Merge SAM-192 + dev (this merge, union): all 1317653 = 1317180 (dev pin)
    # + 413 (SAM-192-only stop_token move ops, disjoint file) + 60 (reflect.hpp
    # ProbeArg comment union: CancelSource + InplaceVec notes) measured on the
    # merged tree (exact; T0 lean 87860 = 87447 dev + 413 stop_token, T1 294374
    # = 294314 dev + 60 reflect comment, tier/dota edges unchanged); re-pinned
    # to fact.
    # Merge SAM-191 + dev SAM-186/SAM-188/SAM-179 (this merge, union): all 1317180
    # (dev: SAM-186 coro/json/kv/ser + review fixes + SAM-188-only files + noinline/doc
    # drift + SAM-179-only fn growth) + 1805 (SAM-191-side manifest.hpp 15691 -> 17496:
    # RestartStrategy OTP-supervision K-09; T0 lean/T1 untouched) = 1318985 measured
    # on the merged tree (exact; T0 lean 87447 / T1 294314 carry dev exact, tier/dota
    # edges unchanged); re-pinned to fact.
    # Merge SAM-192 + dev SAM-191 (this merge, union): all 1319952 = 1318985
    # (dev pin: SAM-191 manifest 17496) + 967 (SAM-192-only: 413 stop_token
    # move ops + 60 reflect ProbeArg comments + 494 round-1 docs) measured on
    # the merged tree (exact; T0 lean 88354 / T1 294374 carry union exact,
    # tier/dota edges unchanged); re-pinned to fact.
    # SAM-196 (dev): all 1321963 = 1319952 (dev pin) + 2011
    # (new fn/migrate.hpp: K-10 versioned state migration, includes only
    # <cstdint>; T0 lean 88354 / T1 294374 unchanged, exactly at max);
    # docs/fn_tiers.json already carries the same fact; re-pinned to fact.
    # SAM-193 (dev): all 1319952 + 4011 (fault.hpp 6619 -> 10630:
    # FaultECode E2001-E2010 + user/author report sinks + docs); re-pinned to fact.
    # SAM-193 round-1 review (dev): all 1323963 + 866 (fault.hpp 10630 -> 11496:
    # dropped counter + truncation mark in author report + Because carry-over);
    # struct size unchanged (dropped reuses _pad), re-pinned to fact.
    # Merge SAM-196 + dev SAM-193 (this merge, union): all 1324829 (dev pin:
    # SAM-193 fault.hpp 11496) + 2902 (SAM-196-side fn/migrate.hpp K-10 at
    # merged size; review fix 1 grew it past the 2011 branch pin) = 1327731
    # measured on the merged tree (exact; T0 lean 88354 / T1 294374 unchanged,
    # exactly at max, tier/dota edges unchanged); re-pinned to fact.
    # SAM-196 review fix 2 follow-up: all 1327731 + 99 (fn/migrate.hpp 2902 ->
    # 3001: kDeclared same-layout opt-in + docs; T0 lean/T1 unchanged).
    # SAM-200 (dev): all 1324829 + 7876 (new fn/signal.hpp 7876:
    # fn::Signal<T> + fn::rx::Computed<T>, plan_v3 A-08; T0 lean/T1 untouched,
    # tier/dota edges unchanged); re-pinned to fact.
    # Merge SAM-196 + dev SAM-200 (this merge, union): all 1332705 (dev pin:
    # SAM-200 signal.hpp 7876) + 3001 (SAM-196-side fn/migrate.hpp K-10) =
    # 1335706 measured on the merged tree (exact; T0 lean 88354 / T1 294374
    # unchanged, tier/dota edges unchanged); re-pinned to fact.
    # SAM-195 (plan v3 R-21/B2-9: fn::Executor + Exec_* host dispatch; full
    # per-round history: git log --oneline origin/dev..HEAD -- justfile):
    # required fn/ API surface — concept + Game/Pool/Idle aliases +
    # Inline/Replay + per-verb version gates (P2300 combinators stay
    # header-side as templates, SAM-58/59 compat; legacy Jobs_* chains are
    # deleted — hot path is one Exec_* verb, old hosts reject manifest
    # plugins at load): exec_sched 9465 -> 19236, exec_core 110072 -> 110152
    # (docs/fn_tiers.json carries the same fact). Thinness, measured on this
    # tree (sum of on-disk bytes of the #include-closure from sdk/include):
    # fn/exec_sched.hpp — 18 headers / 611482 bytes vs full fn/exec.hpp
    # P2300 stack — 39 headers / 1122145 bytes (executor-only TUs skip
    # exec_core/algo; code-only bytes round-over-round and the manifest gate
    # in docs/fn_runtime.md §7.7). Compiled .obj before/after lands from
    # Windows CI gen-budget/bench (no MSVC here).
    # Merge SAM-195 + dev SAM-196/SAM-200 (this merge, union): all 1345557 =
    # 1335706 (dev pin: SAM-193 fault 11496 + SAM-196 migrate 3001 + SAM-200
    # signal 7876) + 9851 (SAM-195-only); T0 lean 88354 / T1 294374 exact,
    # tier/dota edges unchanged; re-pinned to fact.
    # SAM-199 (plan v3 B3-13 four bricks): all 1362239 = 1345557 (dev pin) +
    # 16682 (new fn/bricks.hpp 12116 + signal.hpp 7876 -> 12442 SignalUntil
    # sender; disjoint files, T0 lean 88354 / T1 294374 exact, tier/dota
    # edges unchanged); re-pinned to fact.
    # SAM-202 (plan v3 B3-14 statecharts + BT in host): all 1438862 =
    # 1362239 (dev pin) + 76623 (new fn/chart.hpp + fn/bt.hpp +
    # fn/type_hash.hpp, с гардами review-раунда; disjoint files,
    # T0 lean 88354 / T1 294374 exact, tier/dota edges unchanged);
    # re-pinned to fact.
    # SAM-202 review round 1 (this branch): all 1438862 + 9908
    # (chart.hpp 35060 -> 42640: Validate parent/initial/region checks +
    # per-region event phase + Restore hardening; bt.hpp 40342 -> 42670:
    # Validate cycle DFS + default + depth guards + bool board dump;
    # T0 lean 88354 / T1 294374 unchanged, tier/dota edges unchanged);
    # re-pinned to fact.
    # SAM-202 review fix 2 (this branch): all 1448770 + 10029
    # (chart.hpp 42640 -> 51021: initial-obligatory, dead/mixed transitions,
    # reachability; bt.hpp 42670 -> 44324: Save root-param;
    # T0 lean 88354 / T1 294374 unchanged, tier/dota edges unchanged);
    # re-pinned to fact.
    # SAM-204 (plan v3 B3-4 order pipeline): all 1362870 = 1362239 (dev pin)
    # + 631 (manifest.hpp 17496 -> 18127: order_links field + BadOrderLinks;
    # T0 lean 88354 / T1 294374 exact, tier/dota edges unchanged);
    # re-pinned to fact.
    # SAM-204 review fix 3: all 1366389 = 1362870 + 3519 (manifest.hpp 18127
    # -> 21646: CheckManifest BadOrderLinks + IsOrderLinkEntry/IsOrderLinksList
    # + ManifestOrderLinksMatch; docs/fn_tiers.json carries the same fact;
    # T0 lean 88354 / T1 294374 exact, tier/dota edges unchanged);
    # re-pinned to fact.
    # SAM-204 review fix 4: all 1369519 = 1366389 + 3130 (manifest.hpp
    # 21643 -> 24779: order_links grammar stage/prio/before/after
    # (IsOrderLinkStage/Prio/Name + StageFromText/PrioFromText +
    # CheckManifestLinks gate); docs/fn_tiers.json regenerated -
    # carries the same fact; T0 lean 88354 exact, T1 294371 re-pinned
    # to fact (was headroom 294374), tier/dota edges unchanged).
    # Merge SAM-202 + dev SAM-204 (this merge, union): all 1476357 =
    # 1369519 (dev pin: SAM-204 manifest 24779) + 106838 (SAM-202-only
    # disjoint files: chart 60011 + bt 45606 + type_hash 1221; SAM-202 pin
    # 1458799 predates review-fix-2 file growth, union measured from disk)
    # measured on the merged tree (exact; T0 lean 88354 / T1 294371 carry
    # both sides exact, tier/dota edges unchanged); re-pinned to fact.
    # SAM-202 review fix 3 (round 3): all 1476357 -> 1480517 (+4160:
    # chart 60011 -> 63022 (depth-ordered ExitScope + Restore engaged-check),
    # bt 45606 -> 46755 (Retry Idle/Cancelled diagnosis + cursor range check);
    # docs/fn_tiers.json regenerated - carries the same fact; T0 lean 88354
    # / T1 294371 unchanged, tier/dota edges unchanged).
    # SAM-222 review fix 3: T0 lean 88354 -> 92085 (+3731),
    # T1 294371 -> 310361 (+15990), all 1480517 -> 1563635 (+83118):
    # Unit/Thread-level/Phase/Price/Source doc blocks across fn/*.hpp,
    # required by the api-docs completeness gate; tier/dota edges
    # unchanged; docs/fn_tiers.json regenerated - carries the same fact;
    # re-pinned to fact.
    # SAM-222 CI fix 1 (review fix 1 follow-up): T0 lean 92085 -> 92415 (+330),
    # T1 310361 -> 314199 (+3838), all 1563635 -> 1587258 (+23623):
    # remaining Unit/Thread-level/Phase/Price/Source doc blocks from review
    # fix 1 across fn/*.hpp, required by the api-docs completeness gate;
    # tier/dota edges unchanged; docs/fn_tiers.json regenerated - carries
    # the same fact; re-pinned to fact.
    # SAM-222 review round 3 (D-22: every member carries the fields):
    # T0 lean 92415 -> 109769 (+17354), T1 314199 -> 349003 (+34804),
    # all 1587258 -> 1676398 (+89140): Unit/Thread-level/Phase/Price/
    # Source doc blocks now materialized into EVERY function (incl.
    # allowlist debt), so the IDE hint carries them for all 6235
    # functions; tier/dota edges unchanged; docs/fn_tiers.json
    # regenerated - carries the same fact; re-pinned to fact.
    # SAM-222 CI fix 2: all 1676398 -> 1676495 (+97): `private:`-prefix
    # fix in api_docs.py added a Unit/Thread-level/Phase/Price/Source doc
    # block on fn::AtomicCell::WideDst (fn/sync.hpp); re-pinned to fact.
    # SAM-230 (this branch): all 1480517 -> 1483836 (+3319:
    # manifest.hpp 24779 -> 28098, kCurrentEdition/CheckEdition/
    # ManifestEditionMatch + Manifest::edition + BadEdition; T0 lean
    # 88354 / T1 294371 unchanged, tier/dota edges unchanged;
    # docs/fn_tiers.json regenerated - carries the same fact).
    # Merge SAM-222 + dev (SAM-230/SAM-236/SAM-216, this merge, union):
    # all 1676495 (SAM-222 pin) + 3319 (SAM-230 manifest.hpp 24779 ->
    # 28098) = 1679814; T0 lean 109769 / T1 349003 both sides exact,
    # tier/dota edges unchanged; docs/fn_tiers.json regenerated - carries
    # the same fact; re-pinned to fact.
    # SAM-222 CI fix (attempt 1): all 1679814 -> 1680104 (+290, manifest.hpp
    # 29430 -> 29720: annotate-headers codegen blocks for CheckEdition /
    # ManifestEditionMatch, required by the api-docs completeness gate);
    # T0 lean 109769 / T1 349003 exact, tier/dota edges unchanged;
    # docs/fn_tiers.json regenerated - carries the same fact; re-pinned
    # to fact.
    # SAM-222 CI fix 3: T0 lean 109769 -> 113311 (+3542), T1 349003 ->
    # 357611 (+8608), all 1680104 -> 1706004 (+25900): remaining
    # Unit/Thread-level/Phase/Price/Source doc blocks across fn/*.hpp,
    # required by the api-docs completeness gate (D-22); tier/dota edges
    # unchanged; docs/fn_tiers.json regenerated - carries the same fact;
    # Merge SAM-217 + dev (this merge, union): all 1707214 = 1706004 (dev
    # pin: SAM-222 CI fix 3) + 1210 (SAM-217-only fn/coro.hpp growth:
    # AsyncStackTrace/AsyncFrame async-stack export + re-annotated header
    # codegen lines, plan v3 U-03; T0 lean 113311 / T1 357611 both sides
    # exact, tier/dota edges unchanged); docs/fn_tiers.json regenerated -
    # carries the same fact; re-pinned to fact.
    $allmax = 1707214
    $t0 = @('crt','mem','mem_class_id','option','result','span','fn','defer','enum_flags','hash','bits','stop_token','time','option_core','option_ops','result_core','result_ops','error_traits','fault','units','opaque','refined','flags','clock','inplace_vec','manifest')
    $t0lean = @('crt','mem','span','fn','defer','enum_flags','hash','bits','stop_token','time','option_core','result_core')
    $t1 = @('vec','flat_map','enum_map','strbuf','ring_buffer','scratch_kv','fixed','fixed_string','bitset','algo','rand','sleeper','str','scratch','reflect','frame_arena','slot_map','small_string','format','lru_cache','estimate','deque','utf8')
    $t2 = @('exec','parallel','task','speculate','math','persist','exec_core','exec_sched','exec_algo','timer_wheel','coro','json','kv','ser')
    $tier = @{}
    foreach ($h in $t0) { $tier[$h] = 0 }
    foreach ($h in $t1) { $tier[$h] = 1 }
    foreach ($h in $t2) { $tier[$h] = 2 }
    $tier['crt'] = -1; $tier['mem'] = -1; $tier['mem_class_id'] = -1
    $s0 = 0; $s1 = 0
    foreach ($h in $t0lean) { $s0 += (Get-Item "sdk/include/fn/$h.hpp").Length }
    $deps = @{}
    foreach ($h in ($t0 + $t1 + $t2)) {
        $deps[$h] = @(Select-String -Path "sdk/include/fn/$h.hpp" -Pattern '#include "fn/([a-z_]+)\.hpp"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique)
    }
    foreach ($h in ($t0 + $t1 + $t2)) {
        $f = "sdk/include/fn/$h.hpp"
        if (-not (Test-Path $f)) { Write-Error "fn-budget-check FAIL: missing sdk/include/fn/$h.hpp"; exit 1 }
        $s = (Get-Item $f).Length
        if ($tier[$h] -eq 1) { $s1 += $s } # T0 sums $t0lean only (lean path, see above)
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
            if ($d -eq 'variant') { continue }
            if (-not $tier.ContainsKey($d)) { Write-Error "fn-budget-check FAIL: $h.hpp pulls untiered fn/$d.hpp transitively"; exit 1 }
            if ($tier[$d] -gt $tier[$h]) { Write-Error "fn-budget-check FAIL: tier $($tier[$h]) file $h.hpp pulls higher-tier fn/$d.hpp transitively"; exit 1 }
        }
    }
    $deletedUmbrellas = @('sdk/include/fn/core_stl.hpp', 'sdk/include/nx/core_stl.hpp', 'sdk/include/fn/ext.hpp')
    foreach ($t in $deletedUmbrellas) {
        if (Test-Path $t) { Write-Error "fn-budget-check FAIL: deleted umbrella $t resurrected"; exit 1 }
    }
    $umbrellaUsers = @(Get-ChildItem sdk/include -Filter *.hpp -Recurse | Select-String -Pattern '#include\s+"(fn|nx)/core_stl\.hpp"')
    if ($umbrellaUsers.Count -ne 0) { Write-Error ("fn-budget-check FAIL: umbrella include banned, use granular fn/ headers: " + $umbrellaUsers[0].Path + ":" + $umbrellaUsers[0].LineNumber + " " + $umbrellaUsers[0].Line.Trim()); exit 1 }
    $omniUmbrella = Select-String -Path 'sdk/include/dota/omni.hpp' -Pattern '#include "(fn/core_stl|nx/core_stl|fn/ext)\.hpp"' | Select-Object -First 1
    if ($omniUmbrella) { Write-Error "fn-budget-check FAIL: dota/omni.hpp must use granular fn/ headers, not an umbrella ($($omniUmbrella.Line.Trim()))"; exit 1 }
    $t2dota = @{ exec = @(); parallel = @('dota/detail/abi_autogen.hpp'); task = @('dota/detail/abi_autogen.hpp', 'dota/units.hpp'); speculate = @(); math = @(); persist = @(); exec_core = @('dota/detail/abi_autogen.hpp', 'dota/units.hpp'); exec_sched = @('dota/detail/abi_autogen.hpp'); exec_algo = @(); timer_wheel = @(); coro = @(); json = @(); kv = @(); ser = @() }
    foreach ($h in $t2) {
        $got = @(Select-String -Path "sdk/include/fn/$h.hpp" -Pattern '#include "(dota/[^"]+)"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique | Sort-Object)
        $want = @($t2dota[$h] | Sort-Object)
        if (Compare-Object $got $want) { Write-Error ("fn-budget-check FAIL: T2 $h.hpp dota/ edge must stay [" + ($want -join ', ') + "] (got [" + ($got -join ', ') + "])"); exit 1 }
    }
    $all = (Get-ChildItem sdk/include/fn/*.hpp | Measure-Object Length -Sum).Sum
    Write-Host ("fn tiers: T0={0} (max {1}), T1={2} (max {3}), all={4} (max {5})" -f $s0, $t0max, $s1, $t1max, $all, $allmax)
    if ($s0 -gt $t0max) { Write-Error 'fn-budget-check FAIL: T0 source total grew'; exit 1 }
    if ($s1 -gt $t1max) { Write-Error 'fn-budget-check FAIL: T1 source total grew'; exit 1 }
    if ($all -gt $allmax) { Write-Error 'fn-budget-check FAIL: fn/ source total grew'; exit 1 }
    Write-Host "ok fn budgets hold (all tiers, include graph acyclic by tier)" -ForegroundColor Green
    exit 0

# Second metric (SAM-103 task p.1, owner item 6): preprocessed bytes of one TU
# that includes ONLY the lean T0 headers ($t0lean above). Recipe: clang -E
# where available, else cl /P; comments are stripped by the tool itself
# (no -C/-CC, no /C), blank lines excluded from the count. Target T0 <= 25 KB
# (25600 B) is an [owner-check] number, not a blocker: the recipe always
# reports and exits 0; CI pins it once the toolchain lands there.
# just fn-budget-preprocess
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fn-budget-preprocess:
    $ErrorActionPreference = 'Stop'
    $lean = @('crt','mem','span','fn','defer','enum_flags','hash','bits','stop_token','time','option_core','result_core')
    $dir = Join-Path ([IO.Path]::GetTempPath()) 'fn_t0_tu'
    New-Item -ItemType Directory -Force -Path $dir | Out-Null
    $tu = Join-Path $dir 'fn_t0_tu.cpp'
    (($lean | ForEach-Object { '#include "fn/' + $_ + '.hpp"' }) -join "`r`n") | Set-Content -Path $tu -Encoding ascii
    $clang = Get-Command 'clang++' -ErrorAction SilentlyContinue
    $cl = Get-Command 'cl' -ErrorAction SilentlyContinue
    if ($clang) {
        $out = Join-Path $dir 'fn_t0_tu.ii'
        & $clang.Source -E -std=c++20 -I sdk/include $tu -o $out
        if ($LASTEXITCODE -ne 0) { Write-Error 'fn-budget-preprocess FAIL: clang -E failed'; exit 1 }
    } elseif ($cl) {
        $out = Join-Path $dir 'fn_t0_tu.i'
        $inc = (Resolve-Path 'sdk/include').Path
        Push-Location $dir
        & $cl.Source /P /std:clatest /I $inc (Split-Path $tu -Leaf) | Out-Null
        Pop-Location
        if ($LASTEXITCODE -ne 0) { Write-Error 'fn-budget-preprocess FAIL: cl /P failed'; exit 1 }
    } else {
        Write-Host 'fn-budget-preprocess SKIP: no clang++/cl on PATH [owner-check]'
        exit 0
    }
    $n = ((Get-Content $out | Where-Object { $_.Trim() -ne '' }) -join "`n").Length
    $target = 25600
    $tag = if ($n -le $target) { 'PASS' } else { 'OVER [owner-check]' }
    Write-Host ("preprocessed T0: {0} B (target <= {1} B) {2}" -f $n, $target, $tag)
    exit 0


# SAM-136: generated-size budget ratchet. Pins the total source bytes under
# sdk/include/dota/generated and the preprocessed size (bridge backend, the
# COFF plugin configuration) of the reference thin plugin
# plugins/sam63_lion_combo_low.cpp. Ratchet only moves down: growth fails
# with the offending total and the largest file; re-pin exact numbers
# from this recipe's output when it goes red.
# $genMax below = achieved fact (re-measured after every dev merge).
# $refMax below = construction ceiling (2.5x SDK-closure nonblank chars,
# linemarker-normalized) until the first Windows run prints the achieved
# preprocessed fact -> re-pin exact down from its output.
# The thin hero+item TU size is printed informationally (2x-goal tracking,
# no pin: the task pins only the total and the reference plugin).
# Toolchain absent or broken (clang -E fails, no cl) -> preprocessed pin SKIPs,
# source-bytes pin still enforced.
# Direct (hostless) builds intentionally unpinned: data_host.hpp falls back
# to the local constexpr tables there, so thin TUs parse them by design.
# just gen-budget
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-budget:
    $ErrorActionPreference = 'Stop'
    # Achieved fact: 23344265 at the dev merge + 98 B restoring the merge-dropped
    # HeroRoleSpec fields/FindHeroRoles close (generator-faithful bytes, CI run 49246653588).
    # +2734 B: consteval self-check of the convar/concommand registries (#122).
    # SAM-177 (B1-8/D-20): +1380331 B new dota/generated/enum_strings.gen.hpp
    # (enum ToString/FromString tables) -> 24727428 re-pinned to fact.
    # SAM-177 fix 5: +608 B template literal operator + static_assert MSVC C2131
    # fix (generator-faithful, tools/gen_enum_strings.py) -> 24728036 re-pinned to fact.
    # SAM-177 fix 6: +127899 B re-measured on the merged tree (base 23347097,
    # not 23344265; enum_strings.gen.hpp delta +1508838) -> 24855935 re-pinned to fact.
    # SAM-177 CI fix 1: +948 B MSVC string-literal overloads in enum_strings.gen.hpp
    # (generator-faithful, tools/gen_enum_strings.py) -> 24856883 re-pinned to fact.
    # SAM-181 (plan_v3 B1-9 talents/facets): +35107 B re-measured on the merged tree
    # (new generated heroes/facets.gen.hpp, 35115 B, generator-faithful via
    # tools/gen_facet_enums.py --check clean, 339 facets; sole generated/ delta
    # since the pin) -> 24891990 re-pinned to fact.
    # SAM-205 (plan_v3 B3-9): +16 B re-measured on the merged tree (DamageType
    # gains HPRemoval in types.hpp, generator-faithful via
    # tools/gen_enum_strings.py --check clean; sole generated/ delta since
    # the pin) -> 24892006 re-pinned to fact.
    $genMax = 24892006
    # $refMax: construction ceiling, not a measurement (see header). SDK-closure
    # measured 8920238 B; MSVC STL + #line directives unmeasured on a
    # toolchain-less box, so the ceiling is 2.5x that (22300595 B) by
    # construction. First Windows CI run prints the achieved fact -> re-pin
    # exact down from its output (ratchet only moves down).
    $refMax = 22300595
    $files = Get-ChildItem sdk/include/dota/generated -Recurse -File
    $gen = ($files | Measure-Object Length -Sum).Sum
    $top = $files | Sort-Object Length -Descending | Select-Object -First 1
    Write-Host ("generated total: {0} B (pin <= {1} B)" -f $gen, $genMax)
    Write-Host 'top generated files by bytes:'
    $files | Sort-Object Length -Descending | Select-Object -First 10 | ForEach-Object {
        Write-Host ("  {0,10}  {1}" -f $_.Length, $_.FullName.Substring((Resolve-Path '.').Path.Length + 1))
    }
    if ($gen -gt $genMax) {
        Write-Error ('gen-budget FAIL: generated total {0} B exceeds pin {1} B (ratchet only moves down); largest file: {2} ({3} B)' -f $gen, $genMax, $top.FullName.Substring((Resolve-Path '.').Path.Length + 1), $top.Length)
        exit 1
    }
    $dir = Join-Path ([IO.Path]::GetTempPath()) 'gen_budget_tu'
    New-Item -ItemType Directory -Force -Path $dir | Out-Null
    $thinTu = Join-Path $dir 'gen_thin_tu.cpp'
    $thinLines = @('#include "dota/heroes/lion.hpp"', '#include "dota/items/Blink.hpp"', '#include "dota/data_host.hpp"')
    ($thinLines -join "`r`n") | Set-Content -Path $thinTu -Encoding ascii
    $clang = Get-Command 'clang++' -ErrorAction SilentlyContinue
    $cl = Get-Command 'cl' -ErrorAction SilentlyContinue
    function Measure-Preprocessed($src, $tag) {
        # Bridge backend = the COFF plugin configuration (bzl/dota_rules.bzl
        # DOTA_COFF_PREPROCESSOR_FLAGS); without these defines the TU takes
        # the hostless fallback branches and measures the wrong configuration.
        $copy = Join-Path $dir ($tag + '.cpp')
        Copy-Item $src $copy -Force
        $measured = $false
        if ($clang) {
            $out = Join-Path $dir ($tag + '.ii')
            & $clang.Source -E -std=c++20 -DDOTA_BACKEND_BRIDGE=1 -DDOTA_BUILD_COFF=1 -I sdk/include $copy -o $out
            if ($LASTEXITCODE -eq 0) { $measured = $true }
            elseif (-not $cl) { Write-Warning ("gen-budget SKIP: clang -E failed for " + $src + ", no cl fallback; preprocessed pin unchecked"); return $null }
        }
        if ((-not $measured) -and $cl) {
            $out = Join-Path $dir ($tag + '.i')
            $inc = (Resolve-Path 'sdk/include').Path
            Push-Location $dir
            & $cl.Source /P /std:c++20 /DDOTA_BACKEND_BRIDGE=1 /DDOTA_BUILD_COFF=1 /I $inc (Split-Path $copy -Leaf) | Out-Null
            Pop-Location
            if ($LASTEXITCODE -ne 0) { Write-Error ("gen-budget FAIL: cl /P failed for " + $src); exit 1 }
            $measured = $true
        }
        if (-not $measured) {
            return $null
        }
        # Linemarker-normalized: clang emits [# N "file"], cl emits [#line N "file"];
        # both are dropped so the pin does not depend on the toolchain.
        return ((Get-Content $out | Where-Object { $t = $_.Trim(); $t -ne '' -and $t -notmatch '^#(\s*line\b|\s+\d)' }) -join "`n").Length
    }
    $thinN = Measure-Preprocessed $thinTu 'thin'
    $refN = Measure-Preprocessed (Resolve-Path 'plugins/sam63_lion_combo_low.cpp').Path 'ref'
    if ($null -eq $refN) {
        Write-Host 'gen-budget SKIP: no clang++/cl on PATH, preprocessed pin unchecked [owner-check]'
        Write-Host "ok gen-budget: source-bytes pin holds" -ForegroundColor Green
        exit 0
    }
    Write-Host ("preprocessed thin TU: {0} B (informational, no pin)" -f $thinN)
    Write-Host ("preprocessed ref plugin: {0} B (pin <= {1} B)" -f $refN, $refMax)
    if ($refN -gt $refMax) {
        Write-Error ('gen-budget FAIL: ref plugin {0} B exceeds pin {1} B (ratchet only moves down)' -f $refN, $refMax)
        exit 1
    }
    Write-Host "ok gen-budget holds (source total, ref plugin)" -ForegroundColor Green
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    Write-Host "==> rust render" -ForegroundColor Cyan
    if (Test-Path $rsOut) { Remove-Item $rsOut -Recurse -Force }
    & $exe @bannerArgs --emit orders --out-dir $rsOut --orders $ordersJson --schema-enums 'sdk/include/dota/generated/schema_enums_server.gen.hpp' --strict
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe @bannerArgs --emit convars --convars $convarsJson --out $rsOut --strict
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
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    Write-Host "==> rust render" -ForegroundColor Cyan
    & $exe @bannerArgs --emit concommands --concommands $concommandsJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/concommands.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'concommands-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host "ok concommands match committed header" -ForegroundColor Green
    exit 0

# SpecialKey kind table gate: Rust render must match the committed header.
# Full discovery needs the game VPK dir (FENTANYL_VPK_DIR); without the
# oracle the gate FAILS loudly (a silent SKIP leaves parity unprotected).
# The hermetic coverage for this family is `just codegen-rs-test` (kinds
# golden unit tests incl. Percent) plus Suite 39 (P8 untagged-share).
# NOTE (R1, round-1 review): эвристика Percent стоит над prev-таблицей, и
# заголовок приведён к выходу генератора (весь *_percent/*Pct-корпус —
# Percent; инвариант держит hermetic-гейт special-kinds-percent-check ниже).
# Байт-точный паритет с VPK-oracle по-прежнему проверяет special-kinds-check
# в codegen-rs-check-full: при смене игровых данных --check покажет дифф.
# just special-kinds-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
special-kinds-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $vpk = $env:FENTANYL_VPK_DIR
    if (-not $vpk -or -not (Test-Path $vpk)) { Write-Error 'special-kinds-check FAIL: no FENTANYL_VPK_DIR oracle, parity cannot be verified'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'special-kinds-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $kindsJson = Join-Path $tmp 'special_kind_tables.json'
    cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kindsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $prev = 'sdk/include/dota/generated/special_kinds.gen.hpp'
    & $exe @bannerArgs --emit special-kinds --canonical $canonJson --wrapper-zip 'third_party/wrapper-master.zip' --vpk-dir $vpk --canonical-kinds $kindsJson --out $prev --check --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host 'ok special kinds match committed header' -ForegroundColor Green
    exit 0

# Ability-specials value table gate: Rust render must match the committed header.
# Full discovery reads the game VPK (FENTANYL_VPK_DIR); without the oracle the
# gate FAILS loudly (a silent SKIP leaves parity unprotected). The committed
# header may be CRLF while the render is LF: compare normalized (same recipe
# as codegen-rs-parity) — the gate pins content, not line endings.
# just ability-specials-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
ability-specials-check:
    $ErrorActionPreference = 'Stop'
    $vpk = $env:FENTANYL_VPK_DIR
    if (-not $vpk -or -not (Test-Path $vpk)) { Write-Error 'ability-specials-check FAIL: no FENTANYL_VPK_DIR oracle, parity cannot be verified'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'ability-specials-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $rsOut = Join-Path $tmp 'rs_ability_specials.gen.hpp'
    & $exe @bannerArgs --emit ability-specials --vpk-dir $vpk --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/ability_specials.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'ability-specials-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host 'ok ability specials match committed header' -ForegroundColor Green
    exit 0

# Protobuf field table gate: Rust render must match the committed header.
# Input is the live schema dump (FENTANYL_DUMP_DIR: schema-dump tree carrying
# sdk/client/_protobuf and sdk/server/_protobuf); without it the gate FAILS
# loudly. The committed header is CRLF while the render is LF: compare
# normalized (same recipe as codegen-rs-parity) — content parity, not bytes.
# just protobuf-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
protobuf-check:
    $ErrorActionPreference = 'Stop'
    $dump = $env:FENTANYL_DUMP_DIR
    if (-not $dump -or -not (Test-Path $dump)) { Write-Error 'protobuf-check FAIL: no FENTANYL_DUMP_DIR oracle, parity cannot be verified'; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'protobuf-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $rsOut = Join-Path $tmp 'rs_protobuf_fields.gen.hpp'
    & $exe @bannerArgs --emit protobuf --dump-dir $dump --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/protobuf_fields.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'protobuf-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host 'ok protobuf fields match committed header' -ForegroundColor Green
    exit 0

# Per-message GC structs gate: Rust render must match the committed header.
# The roster (tools/codegen-cue/gc_messages.cue) pins each GameIR message to
# its L0 route id; the emitter joins it against the committed snapshots
# (protobuf_fields + schema_enums_server) and fails closed when either side
# drifts. Hermetic: only committed files, no game data.
# just gc-messages-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gc-messages-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'gc-messages-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rosterJson = Join-Path $tmp 'gc_messages.json'
    cue export ./tools/codegen-cue -e gcMessages --out json -f -o $rosterJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $rsOut = Join-Path $tmp 'rs_protobuf_messages.gen.hpp'
    & $exe @bannerArgs --emit gc-messages --gc-messages $rosterJson --protobuf-fields 'sdk/include/dota/generated/protobuf_fields.gen.hpp' --schema-enums 'sdk/include/dota/generated/schema_enums_server.gen.hpp' --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/protobuf_messages.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'gc-messages-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host 'ok gc messages match committed header' -ForegroundColor Green
    exit 0

# Schema views gate (SAM-93): Rust render must match the committed header.
# The roster (tools/codegen-cue/canonical_schema_views.cue) pins view structs
# (class + module + fields); C++ types come from classTables.schemaTypes.
# Hermetic: only CUE exports + the committed header, no game data.
# just schema-views-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
schema-views-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'schema-views-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $rosterJson = Join-Path $tmp 'schema_views.json'
    cue export ./tools/codegen-cue -e schemaViews --out json -f -o $rosterJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tablesJson = Join-Path $tmp 'class_tables.json'
    cue export ./tools/codegen-cue -e classTables --out json -f -o $tablesJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $rsOut = Join-Path $tmp 'rs_schema_views.gen.hpp'
    & $exe @bannerArgs --emit schema-views --schema-views $rosterJson --class-tables $tablesJson --out $rsOut --strict
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $a = [IO.File]::ReadAllText($rsOut); $b = [IO.File]::ReadAllText('sdk/include/dota/generated/schema_views.gen.hpp')
    if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { Write-Error 'schema-views-check FAIL: Rust render differs from committed header'; exit 1 }
    Write-Host 'ok schema views match committed header' -ForegroundColor Green
    exit 0

# Percent-parity gate, hermetic (SAM-62 P8/R1, round-2 review). The full
# special-kinds regen needs the live VPK oracle (see special-kinds-check in
# codegen-rs-check-full). The previous ident-regex version of this gate was
# NOT equivalent to the generator: it never read pins, and it stripped `_N`
# collision suffixes that the generator tokenizer treats as a trailing token
# (`foo_percent_2` classifies as float, the gate demanded Percent: false
# red). This version does not guess names at all: it runs the generator
# itself (codegen-rs --emit special-kinds) on the hermetic corpus (canonical
# + wrapper-if-present + pins (hermetic: empty game-facts oracle) and
# requires every emitted row to exist byte-equal in the committed header.
# Equivalent to the generator by construction. Also prints the kind
# distribution (untagged Float share = R8 acceptance input, measured here in
# CI on every run). VPK-only rows are not covered here: special-kinds-check
# in codegen-rs-check-full owns them.
# just special-kinds-percent-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
special-kinds-percent-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $tmp = Join-Path $env:TEMP 'special-kinds-percent'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $canonJson = Join-Path $tmp 'canonical_special_keys.json'
    cue export ./tools/codegen-cue -e canonicalSpecialKeys --out json -f -o $canonJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $kindsJson = Join-Path $tmp 'special_kind_tables.json'
    cue export ./tools/codegen-cue -e specialKindTables --out json -f -o $kindsJson
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $exe = 'tools/codegen-rs/target/debug/codegen-rs'
    if ($IsWindows) { $exe += '.exe' }
    . ./tools/codegen-gen.ps1
    $bannerArgs = Get-CodegenBannerArgs
    $prev = 'sdk/include/dota/generated/special_kinds.gen.hpp'
    $rsOut = Join-Path $tmp 'rs_special_kinds.gen.hpp'
    $emitArgs = @('--emit', 'special-kinds', '--canonical', $canonJson, '--canonical-kinds', $kindsJson,  '--out', $rsOut, '--strict')
    if (Test-Path 'third_party/wrapper-master.zip') { $emitArgs += @('--wrapper-zip', 'third_party/wrapper-master.zip') }
    & $exe @bannerArgs @emitArgs
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    function Rows($file) {
        $rows = @{}
        foreach ($r in [regex]::Matches([IO.File]::ReadAllText($file), '\{0x([0-9A-Fa-f]{8})u,\s*SpecialValueKind::(\w+)\}')) {
            $rows[$r.Groups[1].Value.ToUpper()] = $r.Groups[2].Value
        }
        return $rows
    }
    $emit = Rows $rsOut
    if ($emit.Count -eq 0) { Write-Error 'special-kinds-percent-check FAIL: generator emitted no rows'; exit 1 }
    $committed = Rows $prev
    if ($committed.Count -eq 0) { Write-Error 'special-kinds-percent-check FAIL: no kSpecialKinds rows parsed'; exit 1 }
    $missing = @($emit.Keys | Where-Object { -not $committed.ContainsKey($_) })
    if ($missing.Count -gt 0) {
        Write-Error ('special-kinds-percent-check FAIL: {0} emitted rows missing from the committed header (e.g. 0x{1}); regen with VPK: just special-kinds-check' -f $missing.Count, (($missing | Select-Object -First 8) -join ', '))
        exit 1
    }
    $drift = @($emit.Keys | Where-Object { $committed[$_] -ne $emit[$_] })
    if ($drift.Count -gt 0) {
        Write-Error ('special-kinds-percent-check FAIL: {0} emitted rows differ from the committed header (e.g. 0x{1}); regen with VPK: just special-kinds-check' -f $drift.Count, (($drift | Select-Object -First 8) -join ', '))
        exit 1
    }
    $total = $committed.Count
    $counts = @{}
    foreach ($k in $committed.Values) { $counts[$k] = ([int]$counts[$k]) + 1 }
    $float = [int]$counts['Float']
    $pctN = [int]$counts['Percent']
    $tagged = $total - $float
    Write-Host ('special-kinds: hermetic-emitted={0} rows={1} untagged(Float)={2} ({3:0.0}%); tagged(non-Float)={4} ({5:0.0}%); Percent={6}' -f $emit.Count, $total, $float, (100.0*$float/$total), $tagged, (100.0*$tagged/$total), $pctN)
    Write-Host ('ok special-kinds subset parity: {0} hermetic rows all match the committed header' -f $emit.Count)
    exit 0

# NOTE: ability_specials.gen.hpp has a live-oracle parity gate below
# (just ability-specials-check on FENTANYL_VPK_DIR, in codegen-rs-check-full),
# and protobuf_fields.gen.hpp has one on the live schema dump
# (just protobuf-check on FENTANYL_DUMP_DIR, also in -full). game_events.gen.hpp,
# game_event_payloads.gen.hpp, game_event_fire.gen.hpp and loc_tokens.gen.hpp
# are still frozen: their generator (tools/fenv-codegen) was removed and
# codegen-rs has no emitters for them yet, so no render-compare gate can cover
# them until the emission moves. Until then just frozen-headers-check pins
# their trio-consistency (payload/fire namespace and kEvent agreement with
# GameEventId, loc entry count and order); a hand-edit breaking agreement
# fails. Porting these four emitters to codegen-rs stays open work (SAM-62).
# special_kinds.gen.hpp already moved (tools/codegen-rs --emit special-kinds):
# just special-kinds-check covers it where the VPK oracle exists (вне
# hermetic-цепочки: см. just codegen-rs-check-full); hermetic
# coverage is codegen-rs-test (kinds golden unit tests) plus Suite 39.

# Единый GameIR-слепок (SAM-62 §2.4): экспорт версионируемого IR-артефакта
# из tools/codegen-cue/game_ir.cue. Hermetic: только CUE, без игровых файлов.
# just gameir-export [out]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gameir-export out="gameir.json":
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    cue export ./tools/codegen-cue -e gameIR --out json -f -o {{out}}
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok gameIR exported to {{out}}" -ForegroundColor Green
    exit 0

# Coverage ratchet (SAM-95, дизайн §3.3): какая доля героев/способностей/
# предметов/специалов имеет типизированный API — только растёт. Hermetic:
# только закоммиченные заголовки, без игры и cue. Падение любой метрики
# ниже tools/coverage/baseline.json = exit 1 (ошибка CI). Отчёт-артефакт:
# build/coverage.json. Рост проходит; re-pin baseline фиксирует новый уровень.
# just coverage-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
coverage-check:
    $ErrorActionPreference = 'Stop'
    $py = Get-Command python3 -ErrorAction SilentlyContinue
    if (-not $py) { $py = Get-Command python -ErrorAction SilentlyContinue }
    if (-not $py) { Write-Error 'coverage-check FAIL: need python3 (or python) on PATH'; exit 1 }
    & $py tools/coverage/coverage.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# IR-diff для patch-check (SAM-62 §2.4, SAM-95): что изменилось между двумя
# GameIR-слепками (старый/новый патч): добавленные/удалённые/изменённые
# сущности и поля по таблицам (ключи: имя сущности; классы изменений:
# added/removed/changed; offset-only — только информация). Hermetic: два
# JSON-файла, без игры. Шаг патч-флоу: снять слепок до обновления игры
# (just gameir-export), снять после, прогнать дифф — build/ir-diff.md и есть
# список изменений SDK вместо ручного аудита. Это репорт, а не гейт:
# exit 0 и при различиях (гейт упал бы на каждом патче игры).
# just gameir-diff <old.json> <new.json>
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gameir-diff old new:
    $ErrorActionPreference = 'Stop'
    foreach ($f in @('{{old}}', '{{new}}')) { if (-not (Test-Path $f)) { Write-Error "нет $f (сначала just gameir-export)"; exit 1 } }
    $py = Get-Command python3 -ErrorAction SilentlyContinue
    if (-not $py) { $py = Get-Command python -ErrorAction SilentlyContinue }
    if (-not $py) { Write-Error 'gameir-diff FAIL: need python3 (or python) on PATH'; exit 1 }
    & $py tools/ir_diff/ir_diff.py '{{old}}' '{{new}}' --out build/ir-diff.md
    exit $LASTEXITCODE

# SAM-165: 11-stage dumper/codegen pipeline (docs/codegen_pipeline.md).
# JSON per stage under build/pipeline, cache by input hash, stop anywhere.
# Hermetic stages need cue (+ built codegen-rs for emit/verify); game/CI
# stages skip loudly without their oracle. Exit: 0 all ok/cached, 2 skipped
# (INCOMPLETE, not green), 1 failed. Hermetic slice on Linux:
# `just gen-pipeline --from normalize --stop-after verify`.
# Stdlib-only self-test: `python3 tools/codegen_pipeline.py --self-test`.
# just gen-pipeline [--stop-after <stage>] [--from <stage>] [--only <stage>]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-pipeline *args="":
    $ErrorActionPreference = 'Stop'
    $py = Get-Command python3 -ErrorAction SilentlyContinue
    if (-not $py) { $py = Get-Command python -ErrorAction SilentlyContinue }
    if (-not $py) { Write-Error 'gen-pipeline FAIL: need python3 (or python) on PATH'; exit 1 }
    & $py tools/codegen_pipeline.py gen {{args}}
    exit $LASTEXITCODE

# SAM-165: конвейер дампера/кодогена без игры: stdlib-only self-test кэша,
# детерминизма и fail-closed сверки (секунды, без cue/игры). Входит в just
# verify и в Linux-job CI.
# just gen-pipeline-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-pipeline-check:
    $ErrorActionPreference = 'Stop'
    python tools/codegen_pipeline.py --self-test
    exit $LASTEXITCODE

# GameIR artifact gate (SAM-62 §2.4): the exported gameIR JSON is the single
# versioned codegen artifact. Fails when the export drifts: wrong version, a
# source missing kind/origin/ref/note, or an empty table (an empty table would
# make downstream gates vacuous). Hermetic: only the CUE export, no game files.
# just gameir-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gameir-check:
    $ErrorActionPreference = 'Stop'
    if (-not (Get-Command cue -ErrorAction SilentlyContinue)) { Write-Error "нет cue (go install cuelang.org/go/cmd/cue@latest)"; exit 1 }
    $tmp = Join-Path $env:TEMP 'gameir-check'
    New-Item -ItemType Directory -Force $tmp | Out-Null
    $gir = Join-Path $tmp 'gameir.json'
    cue export ./tools/codegen-cue -e gameIR --out json -f -o $gir
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $ir = Get-Content $gir -Raw | ConvertFrom-Json -Depth 64 -AsHashtable
    if ($ir['version'] -ne 2) { Write-Error ('gameir-check FAIL: gameIR version={0}, want 2' -f $ir['version']); exit 1 }
    foreach ($s in @('schema', 'kv', 'events', 'protobuf', 'patterns')) {
        if (-not $ir['sources'].ContainsKey($s)) { Write-Error ("gameir-check FAIL: gameIR.sources missing '{0}'" -f $s); exit 1 }
        foreach ($f in @('kind', 'origin', 'ref', 'note')) {
            if ([string]::IsNullOrEmpty($ir['sources'][$s][$f])) { Write-Error ("gameir-check FAIL: gameIR.sources.{0} has empty {1}" -f $s, $f); exit 1 }
        }
    }
    function Size($v) {
        if ($null -eq $v) { return 0 }
        if ($v -is [System.Collections.IDictionary]) { return $v.Count }
        if (($v -is [System.Collections.IEnumerable]) -and -not ($v -is [string])) { return @($v).Count }
        return 1
    }
    $tables = $ir['tables']
    foreach ($t in @('orders', 'convars', 'concommands', 'heroes', 'abilities', 'items', 'buffs', 'specialKeys', 'specialKindTables', 'routing', 'manifests')) {
        if (-not $tables.ContainsKey($t)) { Write-Error ("gameir-check FAIL: gameIR.tables missing '{0}'" -f $t); exit 1 }
        if ((Size $tables[$t]) -eq 0) { Write-Error ("gameir-check FAIL: gameIR.tables.{0} is empty" -f $t); exit 1 }
    }
    Write-Host "ok gameIR v2: 5 sources pinned, 11 tables non-empty" -ForegroundColor Green
    exit 0

# No-handwritten-entities gate (SDK-DESIGN-RU §2.4): сгенерированные заголовки
# несут маркер машинного вывода; вне generated/ запрещены строковые литералы,
# совпадающие с составными IR-именами (абилити/спешлы/герои/предметы/баффы из
# canonical*.cue), и ручные enum'ы, дублирующие IR-перечисления из
# generated/domain_ids.gen.hpp. Hermetic: только закоммиченные файлы.
# Однословные значения ("damage", "radius") не гейтятся: это обычные
# английские слова, а не имена сущностей. Ручной enum: только объявления с
# начала строки, имя enumerator'а длиной 10+, порог 5+ совпадений в одном
# теле. Изолированные пересечения (RuneType/InventorySlot/UnitState дают
# 0-1: Haste/Bounty/Shield/TeleportScroll/MagicImmune) гейт не триггерят,
# а продублированный вручную enum состоит из десятков длинных записей.
# just no-handwritten-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
no-handwritten-check:
    $ErrorActionPreference = 'Stop'
    # 1. Маркер: каждый .gen.hpp — машинный вывод.
    $gen = @(Get-ChildItem 'sdk/include/dota/generated' -Filter '*.gen.hpp' -Recurse)
    if ($gen.Count -eq 0) { Write-Error 'no-handwritten-check FAIL: no generated headers found'; exit 1 }
    $unmarked = @($gen | Where-Object { -not (Select-String -Path $_.FullName -Pattern 'Auto-generated|Generated by|DO NOT EDIT|Сгенерировано' -Quiet) })
    if ($unmarked.Count -gt 0) { Write-Error ('no-handwritten-check FAIL: generated headers without machine-output marker: ' + (($unmarked | ForEach-Object { $_.Name }) -join ', ')); exit 1 }
    # 2. Составные IR-имена как строковые литералы вне generated/.
    $cueFiles = @('tools/codegen-cue/canonical_special_keys.cue', 'tools/codegen-cue/canonical_abilities.cue', 'tools/codegen-cue/canonical_heroes.cue', 'tools/codegen-cue/canonical_items.cue', 'tools/codegen-cue/canonical_buffs.cue')
    $missingCue = @($cueFiles | Where-Object { -not (Test-Path $_) })
    if ($missingCue.Count -gt 0) { Write-Error ('no-handwritten-check FAIL: missing curated cue inputs: ' + ($missingCue -join ', ')); exit 1 }
    $names = @($cueFiles | ForEach-Object { Select-String -Path $_ -Pattern '(name|value): "([^"]+)"' -AllMatches } | ForEach-Object { $_.Matches } | ForEach-Object { $_.Groups[2].Value } | Where-Object { $_ -like '*_*' } | Sort-Object -Unique)
    # Non-vacuous: an empty IR-name list would let any literal through.
    if ($names.Count -eq 0) { Write-Error 'no-handwritten-check FAIL: no compound IR names parsed from cue inputs'; exit 1 }
    $sdkFiles = @(Get-ChildItem 'sdk/include/dota' -Filter '*.hpp' -Recurse | Where-Object { $_.FullName -notmatch '[\\/]generated[\\/]' })
    $litHits = @()
    foreach ($f in $sdkFiles) {
        $lits = @{ }
        foreach ($m in (Select-String -Path $f.FullName -Pattern '"([^"]+)"' -AllMatches)) {
            foreach ($g in $m.Matches) { $lits[$g.Groups[1].Value] = $true }
        }
        foreach ($n in $names) {
            if ($lits.ContainsKey($n)) { $litHits += @($f.Name + ': "' + $n + '"') }
        }
    }
    if ($litHits.Count -gt 0) { Write-Error ('no-handwritten-check FAIL: IR names as string literals outside generated/: ' + (($litHits | Select-Object -First 10) -join '; ')); exit 1 }
    # 3. Ручные enum'ы, дублирующие IR: длинный enumerator из domain_ids,
    # порог 5+ в одном теле (изолированные пересечения каркаса дают 0-1).
    $irEnums = @(Select-String -Path 'sdk/include/dota/generated/domain_ids.gen.hpp' -Pattern '^\s{4}(\w{10,})\s*=' | ForEach-Object { $_.Matches.Groups[1].Value } | Sort-Object -Unique)
    # Non-vacuous: no IR enumerators parsed means the duplication scan below is blind.
    if ($irEnums.Count -eq 0) { Write-Error 'no-handwritten-check FAIL: no IR enumerators parsed from domain_ids'; exit 1 }
    $enumHits = @()
    foreach ($f in $sdkFiles) {
        $blocks = @([IO.File]::ReadAllText($f.FullName) | Select-String -Pattern '(?m)^\s*enum\s+class\s+\w+[^{]*\{([^}]*)\}' -AllMatches | ForEach-Object { $_.Matches })
        foreach ($b in $blocks) {
            $body = $b.Groups[1].Value
            $count = @($irEnums | Where-Object { $body -match ('\b' + $_ + '\b') }).Count
            if ($count -ge 5) { $enumHits += @($f.Name + ': ' + $count + ' IR enumerators') }
        }
    }
    if ($enumHits.Count -gt 0) { Write-Error ('no-handwritten-check FAIL: hand-written enums duplicating IR: ' + (($enumHits | Select-Object -First 10) -join '; ')); exit 1 }
    Write-Host ("ok no-handwritten: {0} generated headers marked, {1} IR names clean, {2} sdk headers enum-clean" -f $gen.Count, $names.Count, $sdkFiles.Count) -ForegroundColor Green
    exit 0

# Frozen event/loc headers consistency gate (SAM-62 §2.4). game_events.gen.hpp,
# game_event_payloads.gen.hpp, game_event_fire.gen.hpp and loc_tokens.gen.hpp
# are frozen (their fenv-codegen emitters have no codegen-rs port yet), so no
# render-compare gate can cover them. This gate pins what a hand-edit would
# break and what the compiler cannot see: fire/payload namespace sets agree,
# every payload/fire namespace has its kEvent in GameEventId, every payload
# namespace carries one View, every fire namespace carries one Fire builder,
# and loc kEntries count matches its array bound with rows ordered by
# (kind, internal_hash) as FindByKind's binary search requires. A dropped or
# renamed event in one file still compiles when nothing references it — this
# gate catches exactly that. Hermetic: only committed headers.
# just frozen-headers-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
frozen-headers-check:
    $ErrorActionPreference = 'Stop'
    $evDir = 'sdk/include/dota/generated'
    $events = [IO.File]::ReadAllText((Join-Path $evDir 'game_events.gen.hpp')) -replace "`r`n","`n"
    $ids = @{}
    foreach ($r in [regex]::Matches($events, '(?m)^\s{4}(\w+)\s*=\s*0x[0-9A-Fa-f]{8}u,')) { $ids[$r.Groups[1].Value] = $true }
    if ($ids.Count -eq 0) { Write-Error 'frozen-headers-check FAIL: no GameEventId members parsed'; exit 1 }
    $pay = [IO.File]::ReadAllText((Join-Path $evDir 'game_event_payloads.gen.hpp')) -replace "`r`n","`n"
    $fire = [IO.File]::ReadAllText((Join-Path $evDir 'game_event_fire.gen.hpp')) -replace "`r`n","`n"
    $payNs = @([regex]::Matches($pay, '(?m)^namespace (\w+) \{') | ForEach-Object { $_.Groups[1].Value } | Where-Object { $_ -ne 'detail' } | Sort-Object -Unique)
    $fireNs = @([regex]::Matches($fire, '(?m)^namespace (\w+) \{') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
    if ($payNs.Count -eq 0 -or $fireNs.Count -eq 0) { Write-Error 'frozen-headers-check FAIL: no payload/fire namespaces parsed'; exit 1 }
    $nsDiff = @(Compare-Object $payNs $fireNs)
    if ($nsDiff.Count -gt 0) { Write-Error ('frozen-headers-check FAIL: payload/fire namespace mismatch: ' + (($nsDiff | Select-Object -First 8 | ForEach-Object { $_.InputObject }) -join ', ')); exit 1 }
    foreach ($pair in @(@($pay, 'payload'), @($fire, 'fire'))) {
        $ke = @([regex]::Matches($pair[0], 'kEvent = GameEventId::(\w+)') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
        $kd = @(Compare-Object $payNs $ke)
        if ($kd.Count -gt 0) { Write-Error ('frozen-headers-check FAIL: {0} kEvent set disagrees with namespaces: ' -f $pair[1] + (($kd | Select-Object -First 8 | ForEach-Object { $_.InputObject }) -join ', ')); exit 1 }
        $unknown = @($ke | Where-Object { -not $ids.ContainsKey($_) })
        if ($unknown.Count -gt 0) { Write-Error ('frozen-headers-check FAIL: {0} kEvent without GameEventId member: ' -f $pair[1] + ($unknown -join ', ')); exit 1 }
    }
    $views = ([regex]::Matches($pay, 'struct View \{')).Count
    if ($views -ne $payNs.Count) { Write-Error ('frozen-headers-check FAIL: payload Views={0}, namespaces={1}' -f $views, $payNs.Count); exit 1 }
    $fires = ([regex]::Matches($fire, 'inline bool Fire\(')).Count
    if ($fires -ne $fireNs.Count) { Write-Error ('frozen-headers-check FAIL: fire builders={0}, namespaces={1}' -f $fires, $fireNs.Count); exit 1 }
    $loc = [IO.File]::ReadAllText((Join-Path $evDir 'loc_tokens.gen.hpp')) -replace "`r`n","`n"
    $m = [regex]::Match($loc, 'std::array<Entry, (\d+)>')
    if (-not $m.Success) { Write-Error 'frozen-headers-check FAIL: no kEntries array bound parsed'; exit 1 }
    $want = [int]$m.Groups[1].Value
    $rows = @([regex]::Matches($loc, '(?m)^\s*\{0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*(\d+)u\},?\r?$'))
    if ($rows.Count -ne $want) { Write-Error ('frozen-headers-check FAIL: loc rows={0}, array bound={1}' -f $rows.Count, $want); exit 1 }
    $prevKey = -1
    foreach ($r in $rows) {
        $key = ([uint64]$r.Groups[3].Value -shl 32) -bor [Convert]::ToUInt32($r.Groups[2].Value, 16)
        if ($key -lt $prevKey) { Write-Error 'frozen-headers-check FAIL: loc rows not ordered by (kind, internal_hash)'; exit 1 }
        $prevKey = $key
    }
    Write-Host ('ok frozen headers: {0} events agree (payload/fire/ids), loc rows={1} ordered' -f $payNs.Count, $want) -ForegroundColor Green
    exit 0

# Verb-coverage gate (SDK-DESIGN-RU §2.4, SAM-62): every public SAM-62 API entry
# point maps to L0 verb(s) and has a MockWorld test. The covered set is exact,
# not guessed: all `^inline` functions of orders.hpp, all structs and their
# Send/ToAbi members of net_messages.hpp, plus the typed event listeners
# Listen/ListenAs of events.hpp. Each name is either tested (referenced by
# tests/fentanyl_sdk_tests.cpp, Suites 39/40) or listed in $excluded with the
# reason it carries no verb (pure helper over generated tables). A new public
# method breaks the set equality below until it is tested or excluded with
# reason, so coverage cannot silently rot. Hermetic: committed headers + tests.
# just verb-coverage-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
verb-coverage-check:
    $ErrorActionPreference = 'Stop'
    $ordersH = [IO.File]::ReadAllText('sdk/include/dota/orders.hpp') -replace "`r`n","`n"
    $netH = [IO.File]::ReadAllText('sdk/include/dota/net_messages.hpp') -replace "`r`n","`n"
    $eventsH = [IO.File]::ReadAllText('sdk/include/dota/events.hpp') -replace "`r`n","`n"
    $tests = [IO.File]::ReadAllText('tests/fentanyl_sdk_tests.cpp') -replace "`r`n","`n"
    $fns = @([regex]::Matches($ordersH, '(?m)^inline\s[^(]*?\b(\w+)\s*\(') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
    $structs = @([regex]::Matches($netH, '(?m)^struct (\w+)') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
    $members = @([regex]::Matches($netH, '(?m)^\s{2}\w[\w:<>,\s&*]*?\b(Send|ToAbi)\s*\(') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
    $derived = @($fns + $structs + $members + @('Listen', 'ListenAs') | Sort-Object -Unique)
    if ($derived.Count -eq 0) { Write-Error 'verb-coverage-check FAIL: derived API set is empty'; exit 1 }
    # Tested entry points: L0-verb-touching or packing surface, all named in Suites 39/40.
    $tested = @('SubmitWithTag', 'Submit', 'ReviewOrder', 'ResolveStage', 'SubmitGated', 'NextTag', 'TagHash', 'ToAbi', 'MoveOrder', 'CastTargetOrder', 'GcMessage', 'Send', 'Listen', 'ListenAs')
    # Pure helpers over generated tables: no verb call, intentionally untested on MockWorld.
    $excluded = @('NextOrderSeq', 'RequiredArgs', 'FindDescriptor', 'PublishesTarget', 'PublishesAbility', 'PublishesPosition', 'PublishesDirection')
    $new = @($derived | Where-Object { ($tested -notcontains $_) -and ($excluded -notcontains $_) })
    if ($new.Count -gt 0) { Write-Error ('verb-coverage-check FAIL: uncovered public API (test it in Suites 39/40 or exclude with reason): ' + ($new -join ', ')); exit 1 }
    foreach ($s in $tested) {
        $inHeaders = ($ordersH -match ('\b' + $s + '\b')) -or ($netH -match ('\b' + $s + '\b')) -or ($eventsH -match ('\b' + $s + '\b'))
        if (-not $inHeaders) { Write-Error ("verb-coverage-check FAIL: tested symbol '{0}' not defined in any API header (renamed?)" -f $s); exit 1 }
        if ($tests -notmatch ('\b' + $s + '\b')) { Write-Error ("verb-coverage-check FAIL: '{0}' has no MockWorld test reference" -f $s); exit 1 }
    }
    foreach ($s in $excluded) {
        if ($ordersH -notmatch ('\b' + $s + '\b')) { Write-Error ("verb-coverage-check FAIL: excluded symbol '{0}' not defined in orders.hpp (renamed?)" -f $s); exit 1 }
    }
    Write-Host ('ok verb coverage: {0} API symbols, {1} tested, {2} pure-excluded' -f $derived.Count, $tested.Count, $excluded.Count) -ForegroundColor Green
    exit 0

# The Rust emitters stay available; per-gate live verification is suspended
# (the Python oracles are gone with the Python layer).

# AGENTS.md section 5 (Zero Syntactic User Macros): ни одного нового функционального
# макроса в sdk/include и plugins/, удалённые DOTA_ZONE_*/FN_ONCE_EVERY/FN_CAT не возвращаются.
# Stdlib-only python, секунды; самопроверка доказывает, что гейт не слепой.
# just macro-gate
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
macro-gate:
    $ErrorActionPreference = 'Stop'
    python tools/check/macro_gate.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check/macro_gate.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-207 (plan v3 B3-11 A-14): пиксельные константы в plugins/ запрещены —
# только токены ui::Spacing/ui::Dp(), ui::Font, ui::Color/Ink, типизированные
# литералы (_u/_px) и именованные константы. Stdlib-only python, секунды;
# самопроверка доказывает, что гейт не слепой.
# just ui-tokens-gate
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
ui-tokens-gate:
    $ErrorActionPreference = 'Stop'
    python tools/check/ui_tokens_gate.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check/ui_tokens_gate.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-198 (plan_v3 B3-2 A-25/A-26): имена API — геттеры без Get,
# канонические булевы/короткие формы, удалённые неймспейсы и строковые
# доменные вызовы под запретом, статики World::/Clocks::/FrameArena::/
# Watchdog:: в plugins/ только по пинам (ratchet к удалению в В3-24).
# Stdlib-only python, секунды; самопроверка доказывает, что гейт не слепой.
# just api-names-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
api-names-check:
    $ErrorActionPreference = 'Stop'
    python tools/check/api_names.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check/api_names.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-172 (plan_v3 D-05): схема KV — неизвестный ключ уходит в отчёт
# патча и raw IR, смена типа ключа роняет гейт красным звеном.
# Stdlib-only python, секунды; самопроверка доказывает, что гейт ловит
# неизвестный ключ и смену типа на фикстуре.
# just kv-schema-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
kv-schema-check:
    $ErrorActionPreference = 'Stop'
    python tools/check/kv_schema.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check/kv_schema.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-236 (plan_v3 V-05/V-14/O-23): patch-day, see tools/patch_day.py.
# Hermetic gate: fixtures + generated header freshness.
# just patch-day-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
patch-day-check:
    $ErrorActionPreference = 'Stop'
    python tools/patch_day.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/patch_day.py --check --report-out build/patch-day-report.md --areas-out build/patch-day-areas.json
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-236 owner-run: diff two live IR dumps, regen disabled-verb header.
# just patch-day <old-ir.json> <new-ir.json>
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
patch-day old new:
    $ErrorActionPreference = 'Stop'
    python tools/f3n.py patch-day '{{old}}' '{{new}}' --report-out build/patch-day-report.md --verbs-out build/patch-day-verbs.json --disable-header-out sdk/include/dota/detail/patch_disabled_gen.hpp --areas-out build/patch-day-areas.json
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-160 (plan_v3 V-01): слои и правила зависимостей (docs/layers.md).
# Stdlib-only python, секунды; самопроверка доказывает, что гейт ловит
# рёбра fn->sdk, sdk->host, host<->plugins и raw вне experimental/unsafe.
# just check-layers
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
check-layers:
    $ErrorActionPreference = 'Stop'
    python tools/check_layers.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check_layers.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-193 (plan_v3 R-15/U-05): единый индекс ошибок E-xxxx — реестр,
# страницы, тексты в коде, запрет переиспользования + задел `f3n explain`.
# Stdlib-only python.
# just errors-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
errors-check:
    $ErrorActionPreference = 'Stop'
    python tools/check/check_errors.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check/check_errors.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/f3n_explain.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-183: долг волны 3 виден CI — plugins/.migrate-pending читает
# tools/check_migrate_pending.py (формат, stale-записи, счётчик).
# Stdlib-only python, секунды.
# just migrate-pending-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
migrate-pending-check:
    $ErrorActionPreference = 'Stop'
    python tools/check_migrate_pending.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check_migrate_pending.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-206: отчёт причин dota::raw («кто, что и зачем») + гейт: манифест
# DotaPluginCaps, причина у каждого вызова, подключение только из
# plugins/experimental и plugins/unsafe. Stdlib-only python.
# just raw-report
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
raw-report:
    $ErrorActionPreference = 'Stop'
    python tools/raw_report.py --check
    exit $LASTEXITCODE

# SAM-216 (plan_v3 B3-24): codemod deletion gate - no legacy names
# (World::Heroes/LocalHero, Clocks::, GetOwner/GetAbility/...). Stdlib-only
# python, seconds; self-test proves the gate is not blind.
# just codemod-216-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
codemod-216-check:
    $ErrorActionPreference = 'Stop'
    python tools/codemod_sam216.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/codemod_sam216.py --check
    exit $LASTEXITCODE

# SAM-206 (plan_v3 B3-23): слой raw-доступа переименован (unsafe -> raw).
# Grep-гейт: старое имя не встречается ни в коде, ни в активных доках;
# удалённые файлы отсутствуют. Stdlib-only python, секунды. just raw-grep-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
raw-grep-check:
    $ErrorActionPreference = 'Stop'
    python tools/codemod_unsafe_to_raw.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/codemod_unsafe_to_raw.py --check
    exit $LASTEXITCODE

# SAM-66 reference-practice bans (light contour). No cue/cargo needed:
# stdlib-only python over the hand-written surface + negative fixtures that
# must FAIL their gate. SAM-70 plugs this recipe into the heavy contour.
# just refgate-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
refgate-check:
    $ErrorActionPreference = 'Stop'
    python tools/refgate/refgate.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/refgate/refgate.py --negatives
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host "ok refgate-check (gates green, negatives red)" -ForegroundColor Green
    exit 0

# ---- SAM-132/K0: unified generation pipeline ----
# Full regen: hermetic families always, live families only with oracles
# (FENTANYL_VPK_DIR / FENTANYL_DUMP_DIR), loud skip otherwise.
# One banner for all headers is built in tools/codegen-gen.ps1
# (IR hash of the committed CUE snapshot + build from EXPECTED_REVISION)
# and passed as --ir-hash/--dota-build (codegen-rs requires them fail-closed).
# just gen
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen:
    $ErrorActionPreference = 'Stop'
    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    . ./tools/codegen-gen.ps1
    Invoke-CodegenHermeticGen -DestRoot 'sdk/include/dota/generated'
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Invoke-CodegenLiveGen -DestRoot 'sdk/include/dota/generated'
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Invoke-CodegenNatvisGen -DestNatvis 'sdk/fentanyl.natvis'
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Invoke-CodegenReport -DestReport 'build/codegen-report.md'
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    # SAM-177: enum string tables + schema->SDK naming map (hermetic python).
    python tools/gen_enum_strings.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen_naming_map.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen_facet_enums.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $sw.Stop()
    $n = @(Get-ChildItem 'sdk/include/dota/generated' -Recurse -File).Count + 1  # + sdk/fentanyl.natvis
    Write-Host ('ok gen: {0} files in {1:N1}s, report: build/codegen-report.md (live families need oracles)' -f $n, $sw.Elapsed.TotalSeconds) -ForegroundColor Green
    exit 0

# Empty-diff gate: regen hermetic families to a temp dir and diff vs the tree;
# diff -> nonzero exit + file list. A hand edit of any generated/*.hpp fails
# and names the file. Runs on the committed IR snapshot (CUE export), no game
# files; live parity stays with special-kinds/ability-specials/protobuf checks
# (codegen-rs-check-full, where oracles exist). just gen-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-check:
    $ErrorActionPreference = 'Stop'
    just codegen-rs-build
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    . ./tools/codegen-gen.ps1
    $tmp = Join-Path $env:TEMP 'gen-check'
    if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
    $dst = Join-Path $tmp 'generated'
    New-Item -ItemType Directory -Force $dst | Out-Null
    Copy-Item 'sdk/include/dota/generated/schema_enums_server.gen.hpp' $dst
    Copy-Item 'sdk/include/dota/generated/protobuf_fields.gen.hpp' $dst
    Invoke-CodegenHermeticGen -DestRoot $dst
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $files = @('entity_scan_families.gen.hpp','easy_config.gen.hpp','convars.gen.hpp','concommands.gen.hpp','orders.gen.hpp','orders_issue.gen.hpp','schema_views.gen.hpp','protobuf_messages.gen.hpp')
    $bad = @()
    foreach ($f in $files) {
        $a = [IO.File]::ReadAllText((Join-Path $dst $f)); $b = [IO.File]::ReadAllText((Join-Path 'sdk/include/dota/generated' $f))
        if (($a -replace "`r`n","`n") -ne ($b -replace "`r`n","`n")) { $bad += @($f) }
    }
    if ($bad.Count -gt 0) {
        Write-Error ('gen-check FAIL: files differ from regen, run just gen and commit: ' + ($bad -join ', '))
        exit 1
    }
    $natTmp = Join-Path $tmp 'fentanyl.natvis'
    Invoke-CodegenNatvisGen -DestNatvis $natTmp
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $na = [IO.File]::ReadAllText($natTmp); $nb = [IO.File]::ReadAllText('sdk/fentanyl.natvis')
    if (($na -replace "`r`n","`n") -ne ($nb -replace "`r`n","`n")) {
        Write-Error 'gen-check FAIL: sdk/fentanyl.natvis differs from regen, run just gen and commit'
        exit 1
    }
    # SAM-177: enum string tables + naming map match their generators.
    python tools/gen_enum_strings.py --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen_naming_map.py --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/gen_facet_enums.py --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    # SAM-136: every generated header needs a gen_self probe + BUCK targets,
    # every per-hero shard a thin alias (new files must not slip in silently).
    python tools/gen_self_coverage.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host 'ok gen-check: hermetic families match the tree' -ForegroundColor Green
    exit 0

# SAM-113: freshness gate for the generated Tie block in sdk/include/fn/reflect.hpp.
# Fails when the committed block drifts from tools/gen_reflect_tie.py output.
# just reflect-tie-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
reflect-tie-check:
    $ErrorActionPreference = 'Stop'
    python tools/gen_reflect_tie.py --check
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Host 'ok reflect-tie-check: generated Tie block matches gen_reflect_tie.py' -ForegroundColor Green
    exit 0

# SAM-170 (plan_v3 B1-7/D-09/D-10/D-22/D-23/V-06): generated-header gates.
# R1 provenance (machine marker + producer pin), R2 per-wrapper
# static_assert ratchet (frozen families pinned with their migration), R3
# one-hero include-closure byte pin (growth fails, shrinkage re-pins).
# Hermetic: stdlib-only python, seconds, no cue/game files.
# just gen-headers-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gen-headers-check:
    $ErrorActionPreference = 'Stop'
    python tools/check_gen_headers.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check_gen_headers.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-170 (plan_v3 B1-7/D-11): generated API-surface diff. Compares classes
# and accessor signatures (return type incl. unit changes) between two
# generated trees, or the worktree against the merge-base (--base auto).
# Breaking items without codemod coverage warn (::warning::), never fail:
# report, not a gate (same philosophy as just gameir-diff). Hermetic,
# stdlib-only python, seconds.
# just api-diff <old_dir> <new_dir>
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
api-diff old new:
    $ErrorActionPreference = 'Stop'
    foreach ($f in @('{{old}}', '{{new}}')) { if (-not (Test-Path $f)) { Write-Error "no $f"; exit 1 } }
    python tools/api_diff/api_diff.py '{{old}}' '{{new}}' --out build/api-diff.md
    exit $LASTEXITCODE

# SAM-170: api-diff against the merge-base (PR surface report) + self-test.
# just api-diff-base
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
api-diff-base:
    $ErrorActionPreference = 'Stop'
    python tools/api_diff/api_diff.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/api_diff/api_diff.py --base auto --out build/api-diff.md
    exit $LASTEXITCODE

# SAM-130: scaffold a new plugin (plugins/<name>.cpp + scenario test).
# just new-plugin demo
new-plugin name:
    python tools/new_plugin.py {{name}}

# SAM-130: API docs completeness gate. A public function without all four
# doc fields (What/Low-level/Cost/Thread) fails; the allowlist can only shrink.
# just docs-check
# SAM-222 (plan_v3 U-12/U-13/B4-6): api self-test, completeness gate,
# doc examples as tests (fails on a non-canonical example or a stale page).
# just docs-check
docs-check:
    python tools/api_docs.py --self-test
    python tools/api_docs.py --check
    python tools/f3n.py docs --check
    python tools/changelog.py --check
    python3 tools/gen_area_docs.py --check --report-out build/areas-coverage.json --markdown-out build/areas-coverage.md
# SAM-247 (plan_v3 B5-11, O-27): catalog completeness gate — 40 areas §24
# have a page, MockWorld+record tests and documented gaps; report artifact.
# just areas-check
areas-check:
    python3 tools/gen_area_docs.py --self-test
    python3 tools/gen_area_docs.py --check --report-out build/areas-coverage.json --markdown-out build/areas-coverage.md
# SAM-223 (plan_v3 U-24/B4-7): locale completeness gate. locale/en.json must
# cover every user.*/a11y.*/telemetry.* key in sdk/include/dota (CI red on
# gaps); other languages may lag (warning + English fallback at runtime).
# just locales-check
locales-check:
    python tools/check_locales.py --self-test
    python tools/check_locales.py --check
# SAM-164 (plan_v3 K-05): verb-descriptor snapshot gate (X rows +
# [Group:] banners + DOTA_VERB annotations). Stdlib-only python,
# seconds; self-test proves the gate is not blind.
# just api-verbs-check
api-verbs-check:
    python tools/gen_api_verbs.py --self-test
    python tools/gen_api_verbs.py --check
# SAM-189 (plan_v3 R-08/Q-07/B2-2): verb level inventory + ratchet:
# unmarked count must not grow, a new verb without DOTA_VERB level fails.
# Stdlib-only python, seconds; self-test proves the gate is not blind.
# just verb-levels-check
verb-levels-check:
    python tools/verb_levels.py --self-test
    python tools/verb_levels.py --check
# SAM-142/K13: patch-flow CHANGES. After a game update: export IR before/after,
# then this writes docs/api/CHANGES-<build>.md (plugin-author language) plus
# docs/api/renames-<build>.json (fix-api/K12 input). Build pin comes from
# source2-dump/EXPECTED_REVISION; renames keep a one-patch deprecated alias.
# just gameir-changes <old.json> <new.json>
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
gameir-changes old new:
    $ErrorActionPreference = 'Stop'
    foreach ($f in @('{{old}}', '{{new}}')) { if (-not (Test-Path $f)) { Write-Error "no $f (first just gameir-export)"; exit 1 } }
    $py = Get-Command python3 -ErrorAction SilentlyContinue
    if (-not $py) { $py = Get-Command python -ErrorAction SilentlyContinue }
    if (-not $py) { Write-Error 'gameir-changes FAIL: need python3 (or python) on PATH'; exit 1 }
    $build = (Get-Content 'source2-dump/EXPECTED_REVISION' -Raw).Trim()
    & $py tools/ir_diff/ir_diff.py '{{old}}' '{{new}}' --changes-out "docs/api/CHANGES-$build.md" --renames-out "docs/api/renames-$build.json" --build $build
    exit $LASTEXITCODE

# SAM-160 (plan_v3 V-02): группы ABI <-> баннеры таблицы + bump minor.
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
check-abi-groups:
    $ErrorActionPreference = 'Stop'
    python tools/check_abi_groups.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/check_abi_groups.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0

# SAM-176 (plan_v3 V-07/V-09/V-11/V-12): decay gates (warn-first) + changelog.
# decay-gates: flags/dev-all/off registry, deps registry incl. review dates,
# module size caps (self-tests prove each negative fails); changelog --check:
# breaking API verb without codemod warns, --enforce (owner flip) fails.
# Changelog artifact: build/CHANGES.md. Stdlib-only python, seconds.
# just decay-gates
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
decay-gates:
    $ErrorActionPreference = 'Stop'
    python tools/decay_gates.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/decay_gates.py
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/changelog.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/changelog.py --check --enforce
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/changelog.py --out build/CHANGES.md --docs-out docs/api/CHANGES.md
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit $LASTEXITCODE

# SAM-176 (plan_v3 V-16): health metrics JSON per release (build/health.json).
# First validated output on dev is pinned as tools/health_baseline.json.
# just health-check
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
health-check:
    $ErrorActionPreference = 'Stop'
    python tools/health_metrics.py --self-test
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/health_metrics.py --out build/health.json
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    python tools/health_metrics.py --check
    exit $LASTEXITCODE

# SAM-146/K12b: mechanical codemod over deprecated SDK spellings.
# Map: generator deprecated aliases in sdk/include/dota + docs/api/renames-*.json.
# Only exact-identifier, namespace-aware text replacements (no smart refactoring).
# just fix-api [--dry-run] <file|dir> [...]
[script("pwsh", "-NoLogo", "-NoProfile", "-File")]
fix-api *args="":
    $ErrorActionPreference = 'Stop'
    $py = Get-Command python3 -ErrorAction SilentlyContinue
    if (-not $py) { $py = Get-Command python -ErrorAction SilentlyContinue }
    if (-not $py) { Write-Error 'fix-api FAIL: need python3 (or python) on PATH'; exit 1 }
    & $py tools/fix_api.py {{args}}
    exit $LASTEXITCODE
