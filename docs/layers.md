# Слои SDK и правила зависимостей (SAM-160, plan_v3 V-01)

Слои идут снизу вверх: `fn::` → ядро хоста → среда выполнения → `dota::raw` →
типизированный `dota::` → помощники и ИИ → плагины. Зависимость вниз разрешена,
вверх и вбок запрещена. Проверка — машинная: `just check-layers`
(`tools/check_layers.py`) по графу `#include`; нарушение даёт ошибку вида
`файл:строка: [RULE]`, а не замечание в ревью.

## Отображение слоёв на репозиторий

| Слой (план) | Пути в репозитории |
|---|---|
| `fn::` (CRT/STL без знания об игре) | `sdk/include/fn/**` |
| ядро хоста + среда выполнения | `host/**` (в этом репозитории обе живут в `host/`; разрез — по поверхности API, не по путям) |
| `dota::raw` (сгенерированное + транспорт) | `sdk/include/dota/detail/**`, `sdk/include/dota/generated/**`, `data_host.hpp`, `schema_proxy.hpp`, `field_traits.hpp`, `types.hpp`, `units.hpp` |
| типизированный `dota::` | остальные `sdk/include/dota/**`, совместимость `sdk/include/sdk/**` |
| помощники и ИИ | подмножество типизированного слоя, см. ниже |
| плагины | `plugins/**` |

Внутри `sdk/include` сырое и типизированное взаимно рекурсивны по дизайну
кодогена (сгенерированные классы наследуются от доменных типов и наоборот),
поэтому `check-layers` машинно ловит только рёбра МЕЖДУ тирами; обратные
рёбра внутри `sdk/` (raw→typed, low/core/high из SAM-63) этим гейтом не
ловятся — их держат конвенция, кодоген и ревью.

Под-слои SAM-63 внутри типизированного `dota::` (продолжить, не дублировать):
`low.hpp` (примитивы 1:1 над вербами) → `core` (доменные типы
`CEntity`/`CHero`/`CAbility`/…) → `high` (opt-in помощники:
`combo`, `dx_combo`, `map_aware`, `threat`, `dx`, `human*`,
`tactical_intelligence`). Правило то же: high включает core/low, не наоборот;
`dota/unsafe.hpp` в core/high нет (только `plugins/experimental/`,
`plugins/unsafe/`, см. `docs/unsafe.md`).

## Кто что может включать

| Включающий \ включаемое | `fn/` | `sdk/` (остальной) | `host/` | `plugins/` |
|---|---|---|---|---|
| `fn/` | да | только allowlist ниже | нет (R1) | нет (R1) |
| `sdk/` (остальной) | да | да | нет (R1) | нет (R1) |
| `host/` | да | да | да (свой слой) | нет (R2) |
| `plugins/` | да | да (кроме `unsafe.hpp`) | нет (R2) | да (свой слой) |

- R1 (вверх): `sdk → host`, `fn → sdk` вне allowlist, и так далее.
- R2 (вбок): `host ↔ plugins` — пиры, рёбра запрещены в обе стороны.
- R3 (`unsafe`): `dota/unsafe.hpp` — только из `plugins/experimental/**`
  и `plugins/unsafe/**`; хост реализует вербы, но заголовок не включает.

## Allowlist исключений

Файл `tools/check_layers_allowlist.txt`, строка — `откуда -> куда` с причиной,
владельцем и сроком. Сейчас там только транспортный карв-аут тира T2:
`fn/*` может видеть `dota/detail/abi_autogen.hpp` (слово таблицы вербов) и
`dota/units.hpp` (единицы `Distance`/`Duration`/…) — то же правило продублировано
в коде (`fn/speculate.hpp`). Новое исключение — только с причиной и сроком;
«навсегда» допустимо лишь для транспортного карв-аута.

## Версии ABI: одна мажорная (plan_v3 V-02, Q-05)

- Реестр групп — `DOTA_ABI_GROUPS(G)` в `sdk/include/dota/detail/bridge_def.hpp`:
  одна строка на баннер таблицы (`Memory`, `Units`, `Net`, … `Unsafe`),
  формат `Имя, major, minor, patch`. Все major равны `kAbiReleaseMajor`.
- `kCurrentApiVersion` остаётся мажором выпуска; сверка единого мажора —
  `static_assert` в `abi_autogen.hpp`.
- Patch — правка без смены сигнатуры и смысла; patch не пишется в манифест
  и никогда не гейтит загрузку. Minor — только добавления (новый верб,
  новое опциональное поле): старый плагин грузится. Major — изменение или
  удаление: грузится только свой мажор.
- Добавление верба = append под своим баннером + bump minor своей группы
  + обновление пина (`kPinnedApiPin`/`kPinnedApiCount`, их `static_assert`
  ловит дрейф таблицы).
- Политика загрузки (`dota::abi::DecideTableLoad`, одна на все три пути:
  COFF, DLL, manual-map — см. `host::AbiGateCheck`): чужой major — отказ
  с текстом и командой `f3n migrate` (см. `docs/migrate.md`); манифест,
  просящий больший minor группы, неизвестную группу или битый — отказ до
  `OnLoad` (нужен более новый хост / правка манифеста); тот же major без
  манифеста (legacy-плагин) — загрузка, таблица append-only. Манифест
  экспортируют все `DOTA_SCRIPT*` автоматически
  (`DOTA_ABI_REQUIRES_DEFAULT_LITERAL`, он же `dota::abi::kAbiRequiresDefault`
  для чтения из кода); ручные точки входа — двумя строками
  (см. `plugins/sam126_lion_combo.cpp`). Баннеры и bump minor проверяет
  `tools/check_abi_groups.py` (`just check-abi-groups`).

## Манифест плагина: какие группы и какие версии нужны

Опциональный экспортированный символ `DotaPluginAbiRequires`
(имя — `dota::abi::kAbiRequiresSymbol`), формат:

```text
Units>=30.0,Net>=30.1
```

Patch не пишется и не читается (patch-релизы загрузку не ломают —
`Decide` patch игнорирует). Загрузчик читает символ при загрузке и гейтит
все три пути через `host::AbiGateCheck`; пин таблицы остался сборочным
static_assert и диагностикой, гейтом загрузки в пределах мажора не является.
