# Карта репозитория Fentanyl (REPO-MAP)

Краткая карта верхнего уровня. Источники: `AGENTS.md`, `BUCK`, `justfile`, фактическая структура каталогов.
Smoke-тест SAM-52: важна структура, а не глубина.

## Каталоги верхнего уровня

| Каталог | Назначение (одна строка) |
|---|---|
| `host/` | `fentanyl_host.dll`: COFF-загрузчик (`src/coff_loader.cpp`), manual-map (`src/manual_map.cpp`), мост к движку (`include/engine_bridge.hpp`, `include/generated/`) — линкуется с `//sdk`, `internal-sdk`, `imgui`; `host_unsafe` — `safetyhook`, `PolyHook_2_0`, `libhat`. |
| `plugins/` | Плагины-скрипты (`.cpp`: `safe_auto_farmer`, `tinker_brain`, `tinker_typed_controller`, `industrial_showcase`, `starter_script`, `first_script`, `hud_augmenter`, `clean_mod_example`); каждый собирается и как DLL, и как COFF `.obj` через `dota_plugin`. |
| `sdk/` | Публичный API (`fentanyl_sdk`): `include/dota/*` — доменная модель (`dota::`), `include/fn/*` — микро-STL без CRT (`fn::`), `include/nx` — алиасы совместимости, `include/dota/generated/*` — сгенерированные заголовки кодогена. |
| `source2-dump/` | Входные данные кодогена и дампов Source 2: `fenv-schema/` (свой дампер схемы/IR), `vscript-api/` (TSV-покрытие API), `patterns.json` (сигнатуры без RVA), `EXPECTED_REVISION`. |
| `tools/` | Инструментарий: `codegen-rs/` (Rust-рендер кодогена, единственный продюсер), `codegen-cue/` (курируемые CUE-данные), `dev.ps1` (обёртка над buck2), `vendor/` (вендоренные Rust-крейты). |
| `tests/` | Headless-тесты SDK (`fentanyl_sdk_tests`), `test_omni_plugin` (DLL+OBJ из одного исходника) и in-process smoke-тесты хуков (`safetyhook`, PolyHook VMT/IAT — без игры и RVA). |
| `third_party/` | Вендоренные зависимости: `safetyhook` (inline-хуки), `PolyHook_2_0` (VMT/IAT, только для host), `internal-sdk` (PE-паттерны `_patterns.hpp`/`_globals.hpp`), `imgui`, `wrapper-master.zip` (снапшот wrapper-покрытия). |
| `docs/` | Проектная документация, включая `ida_contracts/` (entity_system, schema_abi, netprops, domain_logic). |
| `bzl/` | Правила сборки Buck (`dota_rules.bzl`: флаги DLL/COFF, макрос `dota_plugin`). |
| `.agents/` | Скиллы и скрипты (`fentanyl-sdk-engineering`, включая `verify_sdk_production.py` для `just verify`). |
| `dota2/` | Каталог присутствует в корне; файлов на момент составления карты в нём нет (служебный/зарезервированный). |

Корневые файлы: `BUCK` (алиасы `host`, `tests`, `all_plugins_dll/coff`), `justfile` (`build`, `test`, `verify`, гейты `codegen-rs-check`, `wrapper-coverage-check`, `vscript-coverage-check`, `fn-budget-check`), `AGENTS.md` (архитектурные инварианты — обязательны к соблюдению).

## Поток плагина: COFF → loader/core → API

Плагин — это CRT-free COFF `.obj`-модуль (ключи MSVC `/Zl /GS- /EHs-c- /GR-`, без исключений/RTTI/STL), собираемый из тех же заголовков `sdk/include/`, что и Direct-DLL режим (dual-backend по `AGENTS.md`).
После сборки каждый `.obj` проходит аудит `CoffLoader`: обязательная точка входа `DotaPluginEntry`, внешние символы только из белого списка `LookupSafeCoffExternal` + `__ImageBase`, ноль неподдерживаемых релокаций и таблиц `__CxxFrameHandler4`.
Хост `fentanyl_host` загружает модуль (manual-map/COFF-loader) и отдаёт ему движок через единый X-Macro реестр `DOTA_SDK_API_TABLE` (`bridge_def.hpp`) с версионированием `kCurrentApiVersion`.
Адреса и смещения движка плагин получает только через PE-паттерны и кэшируемый `SchemaSystem` (`Hash32 → offset`), а сущности — через compile-time FNV-1a enum-идентификаторы (`ItemId`, `AbilityId`, …), без хардкода и магических строк.
Все подписки (`Hook_Subscribe`, меню, пакеты) регистрируются с RAII-отпиской и гарантированно освобождаются в `OnUnload`.
