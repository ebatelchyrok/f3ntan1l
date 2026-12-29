# Как устроен мир Dota 2 после волны 5 (SAM-154, план v3 Z-02)

Волна 5 закрывает мир как типизированный граф и каталог 40 областей §24.
Признак готовности из плана: каждая область каталога имеет все 8 частей и
тест на записи, проверка полноты каталога (§O-27) зелёная.

- **Граф мира (B5-1, SAM-215).** `dota/world_graph.hpp` — узлы (`Unit`,
  `Ability`, `Item`, `Modifier`, `Player`, `Team`, `MapObject`, `Projectile`,
  `Match`) и типизированные рёбра (`HasAbility`, `HasItem`, `HasModifier`,
  `CastBy`, `CreatedBy`, `ParentOf`, `OwnedBy`, `SlottedIn`); обход только
  чтение через существующие вербы, без нового ABI. Состояния —
  `dota/buff_types.hpp`, объяснение «почему» — `CNPC::Why()` →
  `dota::StateWhy` (`dota/entities.hpp`).
- **Бой и поле боя (B5-2, SAM-225).** `dota/battlefield.hpp` — формулы урона,
  атака и анимации, видимость и туман, объекты карты, иллюзии и призванные;
  всё на compile-time id и вербах.
- **Антифейл как данные (B5-3, SAM-226).** `dota/order_rules.hpp` — правила
  «не провалиться» в стадии политик ордеров: встроенные правила, порядок,
  JSON-описание, счётчики срабатываний.
- **Навигация (B5-4, SAM-219).** `dota/nav.hpp`, `dota/nav_async.hpp` — поиск
  пути с рёбрами способностей (Blink, TP, Force Staff); общая модель на хосте
  (`host/src/detail/omni_pillars.inl`, `host/src/schema_bridge_omni.cpp`).
- **Время прихода и зоны (B5-5, SAM-227).** `dota/map_index.hpp` и
  `dota/nav.hpp` — `Eta`, маршруты ориентирования, зоны; замеры в
  `tests/sdk_bench.cpp`.
- **Source 2 и режимы (B5-6, SAM-220).** `dota/net.hpp` — тикрейт, сеть и
  задержки как `fn::Estimate` с доверием; режимы `Match`/`Demo`/`Spectate`/
  `Test` в `dota/coff_caps.hpp`; сводка — `docs/source2_systems.md`.
- **Каталог 40 областей (B5-7…B5-10, SAM-232/238/244/246).** Страницы
  `docs/areas/*.md` (по 8 частей: покрытие, «не делаем, потому что», откуда
  данные, тесты, `[owner-check]`) и заголовки областей `dota/fight_items.hpp`,
  `dota/combo.hpp`, `dota/map_farm.hpp`, `dota/macro_play.hpp`,
  `dota/service_play.hpp`. Тесты: `RunSuiteSam232`, `RunSuiteSam238`,
  `RunSuiteSam244`, `RunSuiteSam246` — MockWorld-блок и record-тест
  (`rec::Check`) на каждую область.
- **Проверка полноты и патч-день (B5-11, SAM-247).** `tools/gen_area_docs.py`
  — генератор страниц и гейт §O-27 (`--self-test`, `--check`,
  `just areas-check`); `tools/patch_day.py` — `f3n patch-day` и `--check`
  после патча (`just patch-day-check`); `f3n doctor` показывает каталог
  отдельной проверкой.

## Приёмка волны 5

Гейты в CI (`just docs-check`, `just areas-check`, `just patch-day-check`):

1. `python3 tools/gen_area_docs.py --self-test` — отсутствие страницы, теста,
   record-вызова или причины пробела валит гейт.
2. `python3 tools/gen_area_docs.py --check` — 40 областей §24 в плане и в
   каталоге, 40 страниц, 40 пар «MockWorld + record 24.N», 173 покрытых
   глагола, 79 пробелов — каждый с причиной.
3. `python3 tools/patch_day.py --self-test` и `--check` — отчёт после патча и
   свежесть `sdk/include/dota/detail/patch_disabled_gen.hpp`.

Сценарии MockWorld и record-тесты всех областей идут в `just test`
(`tests/fentanyl_sdk_tests.cpp`). Живая игра и калибровка на реальных матчах —
`[owner-check]` в страницах областей.
