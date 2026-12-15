# Конвейер дампера и кодогена: 11 звеньев

SAM-165. Реализация §D-01 из `plan_v3.md`. Askama-миграция идёт отдельно
(`codegen_templating.md`) и здесь не переписывается: звено 8 вызывает
существующие эмиттеры `codegen-rs` как есть (те же команды, что
`Invoke-CodegenHermeticGen`/`Invoke-CodegenLiveGen` в `tools/codegen-gen.ps1`,
включая `--ir-hash`/`--dota-build` и `--strict`); звенья 6–7 не содержат своей
генераторной логики, а собирают `cue export` ровно те JSON-входы, которые эти
эмиттеры потребляют (`specialKindTables`, `canonical*`, `modifierStates`,
`abilityModifiers` — см. `tools/codegen-cue/canonical_inputs.cue`).

## Таблица звеньев

| # | Звено (слаг) | Вход | Выход (JSON) | Владелец |
|---|---|---|---|---|
| 1 | `offline-dump` | Каталог бинарей (`FENTANYL_DOTA2_BIN_DIR`, алиас `FENTANYL_BIN_DIR`) + пин `source2-dump/EXPECTED_REVISION` | `01-offline-dump/fenv-ir.json` | `source2-dump/fenv-schema` `scan --bin-dir <dir> --out` (сборка только MSVC) [owner-check] |
| 2 | `online-dump` | Живой процесс (Menu/Demo) + пин | `02-online-dump/fenv-ir.json` | `source2-dump/fenv-schema` `dump --out` [owner-check] |
| 3 | `reconcile` | IR-A + IR-B | `03-ir/fenv-ir.json`, `reconcile.json` | Сверка достижимого (D-01): онлайн-дамп обязан нести `schema_hash` (иначе он пуст = ошибка), офлайн-хэш сравнивается только когда есть (пробник схемных строк не несёт по построению), `build_id` обязаны нести и совпадать обе стороны; канонический `03-ir/fenv-ir.json` — онлайн-документ |
| 4 | `kv-load` | Каталог игры с `pak01_dir.vpk` (`FENTANYL_VPK_DIR`) | `04-kv/kv-model.json` (`{build, vpk_manifest, files, missing}`) | `codegen-rs --emit vpk-kv` по пяти корневым таблицам (`scripts/npc/items.txt`, `npc_abilities.txt`, `npc_heroes.txt`, `npc_ability_ids.txt`, `npc_units.txt`); per-hero файлы `scripts/npc/heroes/` живые эмиттеры читают из VPK напрямую |
| 5 | `normalize` | `cue vet` + экспорт `gameIR`, привязка к IR/KV | `05-normalized/model.json` (`{gameIR, provenance: {ir, kv, cue, build}}`) | `tools/codegen-cue` (`game_ir.cue`); `ir`/`kv` — sha256 слепков или `"absent"` без оракулов (hermetic-прогон) |
| 6 | `enrich` | Нормализованная модель + пины видов | `06-enriched/enriched.json` (`{tables, kind_tables, special_keys, provenance}`) | `cue export specialKindTables`, `canonicalSpecialKeys` — те же входы, что потребляет `codegen-rs` (`kinds.rs`/`report.rs`) |
| 7 | `api-model` | Обогащённая модель + каноникалы | `07-api-model/api.json` (дерево API: 14 экспортов + `tables`/`kind_tables`/`special_keys` + `provenance`) | `cue export routing`, `manifests`, `canonicalConvars`, `canonicalConCommands`, `canonicalOrders`, `schemaViews`, `classTables`, `gcMessages`, `canonicalAbilities`, `canonicalHeroes`, `canonicalItems`, `canonicalBuffs`, `modifierStates`, `abilityModifiers` — входы ability-stems/report.rs и hermetic-эмиттеров |
| 8 | `emit` | Дерево API | Заголовки в дереве (как `just gen`) + `08-emit/emit.json` (манифест `{files: [{path, sha256}], ir_hash, dota_build, skipped_live}`) | `codegen-rs` эмиттеры + `tools/codegen-gen.ps1` |
| 9 | `verify` | Всё выше | `09-verify/verify.json`, `09-verify/codegen-report.md` | `codegen-report` со всеми флагами `Invoke-CodegenReport` (`--canonical*`, `--modifier-states`, `--ability-modifiers`, `--domain-ids`, баннер, `--vpk-dir`/`--wrapper-zip` при наличии) + сверка манифеста с деревом (fail-closed) |
| 10 | `plugins` | Новые заголовки | `10-plugins/plugins.json` (отчёт CI; только при `ok`) | `.github/workflows/ci.yml` (Windows-job `verify`) [owner-check] |
| 11 | `live-check` | Матч/демка | `11-live-check/live.json` (50 полей: тип+диапазон; только при `ok`) | `codegen-rs --emit ir-layout --strict` [owner-check] |

Файлы звеньев существуют только при `ok`/`cached`; пропущенное без
оракулов звено пишет только `*.stage.json` со статусом `skipped`
(в `stage.json` тогда `outputs: []`).

Звенья 1–2 и 10–11 требуют Windows/игру и локально на Linux
выполняются как `skipped` с причиной в `*.stage.json` — это НЕ «зелёный»:
exit-код прогона 2 (`INCOMPLETE`), при провале — 1, при полном успехе — 0.

## Схемы JSON

- Эталон IR — `source2-dump/fenv-schema/include/fenv/ir.hpp` (IR v1:
  `meta.build_id`, `meta.schema_hash`, классы/поля/enum/RTTI/netprops).
- Эталон нормализованной модели — `tools/codegen-cue/game_ir.cue`
  (`gameIR`) и `schema.cue` (`#IR` — гейт перед кодогеном).
- `reconcile.json`: `{offline_hash, online_hash, offline_build,
  online_build, verdict}` — `verdict` это `match` (D-01: отсутствие
  онлайн-хэша, расхождение хэшей при непустом офлайн-хэше или несовпадение
  `build_id` = ошибка дампера, Fail останавливает прогон; канонический IR —
  онлайн-документ).
- `emit.json`: `{files: [{path, sha256}], seeds: {name: sha256}, ir_hash,
  dota_build, skipped_live}` — пути относительно репозитория (при
  переопределённом дереве — относительно него), `seeds` — снепшот сидов
  эмиттеров из дерева (`schema_enums_server`, `protobuf_fields`,
  `domain_ids`), `ir_hash` — sha256 CUE-слепка (тот же расчёт,
  что `Get-CodegenIrHash`), `dota_build` — `EXPECTED_REVISION`,
  `skipped_live` — живые семейства без оракулов (`special-kinds`,
  `ability-specials`, `protobuf`).
- Запись каждого звена `stage.json`: `{stage, version, input_hash,
  status, outputs[]}` — выходы звена относительно workdir, без `elapsed_s`
  и абсолютных путей; при `skipped` звено файлов не пишет и `outputs: []`.
  Схема проверяется `--self-test`.

## Кэш

Ключ звена = `sha256(версия звена + байты входов по сортированному списку +
отпечатки тулинга и оракулов)`. Дополнительно к файлам в ключ входят:
sha256 CUE-слепка + `cue version` (звенья 5–9), фингерпринт `codegen-rs`
(байты exe, иначе хэш `src/*.rs`; звенья 4, 8, 9), фингерпринт `fenv-schema`
и манифест bin-каталога (имена+sha256 содержимого каждого файла; звенья
1–2 — живой процесс нехэшируем, манифест бинарей ловит смену патча),
манифест VPK-каталога (имена+sha256 содержимого; звено 4), манифесты
содержимого `FENTANYL_DUMP_DIR` + `FENTANYL_VPK_DIR` и хэш
`third_party/wrapper-master.zip` (звено 8; звено 9 — VPK и zip, дамп оно
не читает). Ключ `emit` включает `api.json` и сиды дерева
`schema_enums_server.gen.hpp` + `domain_ids.gen.hpp` (читает `natvis`;
`protobuf_fields.gen.hpp` живое семейство переписывает, поэтому в ключ
не входит и отслеживается только через снепшот `seeds`). Версии звеньев —
в `tools/codegen_pipeline.py` (`STAGE_VERSIONS`: `v2`, у `emit`/`verify` —
`v3`; меняется при смене команды звена).
Совпал ключ и содержимое выходов на месте — звено пропускается (`cached`;
сверяется и содержимое, правка выхода вручную ведёт к пересчёту).
Дополнительно `emit`/`verify` сверяют дерево с манифестом `emit.json`
(файлы + снепшот `seeds`): правка сгенерированного заголовка в дереве
пересчитывает `emit` (переустановка лечит дерево), а `--only verify`
на таком дереве падает с `mismatched` (fail-closed). Свои выходные файлы
`emit` в ключ не включает: живое семейство `protobuf` переписывает свой
сид, и ключ по выходу давал бы вечный `ok` вместо `cached` (feedback loop).
Смена входа пересчитывает звено и все зависимые ниже по порядку; остальные
остаются `cached`.

## CLI

```
python3 tools/codegen_pipeline.py gen [--workdir build/pipeline]
    [--stop-after <звено>] [--from <звено>] [--only <звено>]
    [--diff <old.json>..<new.json>]
```

- Между звеньями только JSON-файлы в `--workdir`; `gen-check` после
  перегенерации пуст (существующий гейт, не дублируется здесь).
- `--stop-after`: остановиться после звена (каждое звено отдаёт валидный
  JSON по своей схеме: `*.stage.json` — всегда, выходы — для `ok`/`cached`;
  пропущенное без оракулов звено пишет только `*.stage.json` со статусом
  `skipped`); `--from`/`--only`: перезапустить кусок.
- Время каждого звена замеряется в памяти и печатается в stdout
  (`stage status hash секунды` + итог; в файлы не пишется,
  чтобы не ломать детерминизм).
- `--diff`: сверка двух IR через `tools/ir_diff/ir_diff.py` без сборки.
- `f3n gen` — зарезервированное написание из плана (самого `f3n` в репозитории
  пока нет, волна 4); текущее написание — `just gen-pipeline`.
- Hermetic-срез на Linux (без игры; нужны `cue` и собранный `codegen-rs`):
  `python3 tools/codegen_pipeline.py gen --from normalize --stop-after verify`
  (звенья 1–4 дают `provenance.ir/kv = "absent"`, что видно в JSON).
- Переопределения путей — только для тестов/CI, по умолчанию стандартные:
  `CODEGEN_RS_EXE`, `FENV_SCHEMA_EXE`, `FENTANYL_CUE_EXE`, `FENTANYL_PIPELINE_TREE`.

## Переменные окружения

- `FENTANYL_DOTA2_BIN_DIR` — каталог бинарей Dota 2 (резолвится и самим
  `fenv-schema`; алиас `FENTANYL_BIN_DIR` — для совместимости).
- `FENTANYL_VPK_DIR` — каталог игры, внутри обязан быть `pak01_dir.vpk`
  (читается через `vpk.rs`, а не глобом по `*.txt`).
- `FENTANYL_DUMP_DIR` — дерево живого schema-дампа (только `protobuf`).

## Детерминизм

Байт-в-байт: сортированные ключи, LF, без временных меток и адресов в выходе
(абсолютных путей хоста нет ни в одном JSON даже при workdir и дереве вне
репозитория: выходы звеньев — относительно workdir, файлы манифеста —
относительно дерева; `--self-test` проверяет это без маскировки путей).
Сверка — повторный прогон без изменений:
все звенья `cached` за секунды, `*.stage.json` побайтово стабильны.

## Старый генератор

`tools/gen_domain_sdk.py` в репозитории уже нет (остались только упоминания
в документах). Остаток, который новый конвейер пока не покрывает:

- заголовки с баннером «frozen output of the retired Python generator»
  (см. `docs/obnovlenie.md`) — правятся вместе с переносом семейства
  в `codegen-rs`, по одному семейству за раз;
- live-семейства (`special-kinds`, `ability-specials`, `protobuf`) требуют
  VPK/дамп и вне hermetic-прогона пропускаются громко, как раньше.
