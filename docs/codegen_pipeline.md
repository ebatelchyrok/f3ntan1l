# Конвейер дампера и кодогена: 11 звеньев

SAM-165. Реализация §D-01 из `plan_v3.md`. Askama-миграция идёт отдельно
(`codegen_templating.md`) и здесь не переписывается: звенья 6–8 вызывают
существующие эмиттеры `codegen-rs` как есть.

## Таблица звеньев

| # | Звено (слаг) | Вход | Выход (JSON) | Владелец |
|---|---|---|---|---|
| 1 | `offline-dump` | Бинари патча (`source2-dump/EXPECTED_REVISION`) | `01-offline-dump/fenv-ir.json` | `source2-dump/fenv-schema` (worker, сборка только MSVC) [owner-check] |
| 2 | `online-dump` | Живой процесс (Menu/Demo) | `02-online-dump/fenv-ir.json` | `source2-dump/fenv-schema` `dump` [owner-check] |
| 3 | `reconcile` | IR-A + IR-B | `03-ir/fenv-ir.json`, `reconcile.json` | `fenv-schema` двухпроходная сверка `schema_hash` (D-07) |
| 4 | `kv-load` | KV героев/способностей/предметов (`FENTANYL_VPK_DIR`) | `04-kv/kv-model.json` | `tools/codegen-rs/src/vpk.rs`, `kv.rs` |
| 5 | `normalize` | IR + KV-модель | `05-normalized/model.json` | `tools/codegen-cue` (`cue vet`, экспорт `gameIR`) |
| 6 | `enrich` | Нормализованная модель + правила/пины | `06-enriched/enriched.json` | `codegen-rs`: `kinds.rs`, `effects.rs`, `upgrades.rs` |
| 7 | `api-model` | Обогащённая модель | `07-api-model/api.json` | `codegen-rs` `ability-stems` + `report.rs` |
| 8 | `emit` | Дерево API | Заголовки + `08-emit/emit.json` (манифест `{file, sha256}`) | `codegen-rs` эмиттеры + `tools/codegen-gen.ps1` |
| 9 | `verify` | Всё выше | `09-verify/verify.json`, `build/codegen-report.md` | `tools/ir_diff/ir_diff.py`, `just gen-check` |
| 10 | `plugins` | Новые заголовки | `10-plugins/plugins.json` (отчёт CI) | `.github/workflows/ci.yml` (Windows-job `verify`) [owner-check] |
| 11 | `live-check` | Матч/демка | `11-live-check/live.json` (50 полей: тип+диапазон) | `codegen-rs --emit ir-layout --strict` [owner-check] |

Звенья 1–2 и 10–11 требуют Windows/игру и локально на Linux не
выполняются: оркестратор помечает их `skipped` с причиной, а не «зелёным».

## Схемы JSON

- Эталон IR — `source2-dump/fenv-schema/include/fenv/ir.hpp` (IR v1:
  `meta.build_id`, `meta.schema_hash`, классы/поля/enum/RTTI/netprops).
- Эталон нормализованной модели — `tools/codegen-cue/game_ir.cue`
  (`gameIR`) и `schema.cue` (`#IR` — гейт перед кодогеном).
- `reconcile.json`: `{offline_hash, online_hash, verdict}` —
  `verdict` это `match` или `mismatch` (D-01: расхождение = ошибка дампера).
- `emit.json`: `{files: [{path, sha256}], ir_hash, dota_build}` — тот же
  баннер, что в заголовках (`just gen (IR <hash>, Dota build <N>)`).
- Запись каждого звена `stage.json`: `{stage, version, input_hash,
  status, elapsed_s, outputs[]}`. Схема проверяется `--self-test`.

## Кэш

Ключ звена = `sha256(версия звена + байты входов по сортированному списку)`.
Версии звеньев — в `tools/codegen_pipeline.py` (`STAGE_VERSIONS`, сейчас `v1`
везде; меняется при смене команды звена). Совпал ключ и файлы выхода на
месте — звено пропускается (`cached`). Смена входа пересчитывает звено и все
зависимые ниже по порядку; остальные остаются `cached`.

## CLI

```
python3 tools/codegen_pipeline.py gen [--workdir build/pipeline]
    [--stop-after <звено>] [--from <звено>] [--only <звено>]
    [--diff <old.json>..<new.json>]
```

- Между звеньями только JSON-файлы в `--workdir`; `gen-check` после
  перегенерации пуст (существующий гейт, не дублируется здесь).
- `--stop-after`: остановиться после звена (каждое звено отдаёт валидный
  JSON по своей схеме); `--from`/`--only`: перезапустить кусок.
- Время каждого звена печатается таблицей в stdout (в файлы не пишется,
  чтобы не ломать детерминизм).
- `--diff`: сверка двух IR через `tools/ir_diff/ir_diff.py` без сборки.
- `f3n gen` — зарезервированное написание из плана (самого `f3n` в репозитории
  пока нет, волна 4); текущее написание — `just gen-pipeline`.

## Детерминизм

Байт-в-байт: сортированные ключи, LF, без временных меток и адресов в выходе.
Сверка — повторный прогон без изменений: все звенья `cached` за секунды.

## Старый генератор

`tools/gen_domain_sdk.py` в репозитории уже нет (остались только упоминания
в документах). Остаток, который новый конвейер пока не покрывает:

- заголовки с баннером «frozen output of the retired Python generator»
  (см. `docs/obnovlenie.md`) — правятся вместе с переносом семейства
  в `codegen-rs`, по одному семейству за раз;
- live-семейства (`special-kinds`, `ability-specials`, `protobuf`) требуют
  VPK/дамп и вне hermetic-прогона пропускаются громко, как раньше.
