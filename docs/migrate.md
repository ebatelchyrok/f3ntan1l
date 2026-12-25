# `f3n migrate` (SAM-230, plan_v3 V-03/V-04)

Миграция плагина между изданиями API. Единый источник — registry
[`docs/api/editions.json`](api/editions.json): текущее издание и кодмод
каждого шага. Старое издание в том же выпуске удаляется (решение Q
против legacy): новый код пишется только под текущее издание.

## Издания

| Издание | Что в нём | Шаг |
| --- | --- | --- |
| 1 | Имена до волны 3 (`World::Heroes/LocalHero/Me/Snapshot`, `Health()/MaxHealth()`, `GetOwner/GetAbility/...`, `nx::Sleeper`, `orders::SubmitAsync`, `Watchdog::SetBudgetUs`; что именно авто, а что только detect — в `summary` [`docs/api/editions.json`](api/editions.json)) | `tools/codemod_sam216.py` → 2 |
| 2 | Текущее: `dota::Entities`, `Hp()/MaxHp()`, `Owner()/Ability()/...`, `fn::Sleeper`, `Submit()/Ticket` | — |

Таблица переименований волны 3 — в [`docs/api_migration.md`](api_migration.md).

## Команда

```sh
python3 tools/f3n.py migrate --dir <каталог> [--edition N] [--dry-run] [--json]
```

* Применяет все шаги от издания плагина (карточка `.f3n.manifest`;
  при расхождении карточки и экспорта `DotaPluginEdition` — отказ до
  ручной сверки: хост читает именно экспорт, поэтому карточка
  выравнивается по нему, затем migrate перезапускается) до целевого
  (по умолчанию текущее), печатает diff и отчёт. Плохая карточка
  (`edition` не целое ≥ 1) — тоже отказ, как в `f3n build`.
* `--dry-run` показывает тот же отчёт и ничего не пишет.
* После применения бампит издание в `.f3n.manifest`, в экспорт
  `DotaPluginEdition` и в `.edition` манифеста, затем синтаксически
  проверяет результат (как `f3n build --dir`; без тулчейна — пропуск
  с подсказкой). При неуспешной проверке все записи откатываются:
  повторный запуск воспроизводит тот же отчёт вместо no-op.
* Удалённое без автопереписки (`GetOwner/GetAbility/GetCaster/GetParent`,
  `CModifier::GetName`, `IsReady`, `SubmitAsync`, `OrderBuilder`,
  остаток `docs/sam216_manual_remainder.md` — полный список в
  [`docs/api/editions.json`](api/editions.json)) кодмод только находит:
  migrate применяет автосайты, издание НЕ бампит и выходит с 1 —
  поправь вручную по [`docs/api_migration.md`](api_migration.md)
  и перезапусти.
* Понижение (`--edition` ниже текущего издания плагина) запрещено:
  издания движутся только вперёд.

После миграции: `f3n build --dir <каталог> && f3n test --dir <каталог>`.

## Манифест и хост

Новое издание указывается дважды (single-source, сверка через
`static_assert(fn::ManifestEditionMatch(...))`):

```cpp
inline constexpr fn::Manifest kPluginManifest{..., .edition = 2, ...};
DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 2;
```

и в карточке `.f3n.manifest`: `"edition": 2`. Плагины на макросах
`DOTA_SCRIPT*`/`DOTA_DECLARE_PLUGIN`/`DOTA_HERO_SCRIPT` экспортируют
издание автоматически (`fn::kCurrentEdition`).

Хост сверяет издание до выполнения кода (`host::EditionGateCheck`
поверх `fn::CheckEdition`, во всех трёх путях загрузки):

* экспорт отсутствует (legacy) — грузится как раньше, без гейта;
* издание старше — отказ с командой миграции:
  `plugin edition 1 does not match host edition 2
  (run 'f3n migrate --edition 2', see docs/migrate.md)`;
* издание новее — отказ с требованием нового хоста.

## Ворота CI

* `just codemod-216-check` — в дереве нет имён издания 1.
* `just decay-gates` (`changelog --check --enforce`) — удалённый или
  сменивший сигнатуру верб без кодмода (`docs/api/renames-*.json` или
  `[[deprecated]]`-алиас) роняет сборку.
