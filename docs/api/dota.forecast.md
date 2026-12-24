# API: `sdk/include/dota/forecast.hpp`

## `dota::predict::Hash`

```cpp
inline constexpr uint32_t kModelLinear = Hash();
```

- **What:** What: идентификатор линейной модели прогноза (скорость × время).
- **Low-level:** Low-level: константа dota::Hash("predict.linear"); та же, что в CNPC::PosIn.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `dota::predict::Hash`

```cpp
inline constexpr uint32_t kModelFormula = Hash();
```

- **What:** What: модель оценки по статическим формулам, а не по позиции:
- **Low-level:** Low-level: константа dota::Hash("predict.formula").
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `dota::predict::Hash`

```cpp
inline constexpr uint32_t kModelPath = Hash();
```

- **What:** What: модель прогноза вдоль навигационного пути (GridNav/Nav-вербы,
- **Low-level:** Low-level: константа dota::Hash("predict.path").
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `dota::predict::Hash`

```cpp
inline constexpr uint32_t kModelTurn = Hash();
```

- **What:** What: линейная модель со скидкой доверия при развороте цели
- **Low-level:** Low-level: константа dota::Hash("predict.turn").
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `dota::predict::Linear`

```cpp
inline fn::Estimate<WorldPos> Linear(const CNPC &target, Duration ahead) noexcept {
```

- **What:** What: линейный прогноз позиции цели (скорость × время, по следу пути нет
- **Low-level:** Low-level: CNPC::PosIn (NPC_PredictPos + Velocity/IsDormant/Pos).
- **Cost:** до четырёх вербов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до четырёх вербов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::predict::AlongPath`

```cpp
inline fn::Estimate<WorldPos> AlongPath(const CNPC &target, Duration ahead) noexcept {
```

- **What:** What: прогноз вдоль навигационного пути, а не по прямой: линейная цель
- **Low-level:** Low-level: NPC_PredictPos(clamp) + Nav_FindSafePath, без новых вербов.
- **Cost:** два верба + проход по вейпоинтам; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Costly — два верба + проход по вейпоинтам; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::predict::WithTurn`

```cpp
inline fn::Estimate<WorldPos> WithTurn(const CNPC &target, Duration ahead) noexcept {
```

- **What:** What: линейный прогноз со скидкой доверия, когда цель в развороте:
- **Low-level:** Low-level: PosIn + Velocity/Yaw, без новых вербов.
- **Cost:** как Linear плюс два чтения полей; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как Linear плюс два чтения полей; без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).