# API: `sdk/include/dota/clash.hpp`

## `dota::clash::EvalClash`

```cpp
inline ClashVerdict EvalClash(CEntity center, std::span<const CAbility> allies, uint8_t adv_lvl = 1) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::WavesInto`

```cpp
inline size_t WavesInto(std::span<LaneWaveInfoAbi> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::WavesStream`

```cpp
inline fn::Vec<LaneWaveInfoAbi, 32> WavesStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::Waves`

```cpp
[[deprecated( )]] inline std::span<const LaneWaveInfoAbi> Waves() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::WavesInto`

```cpp
inline size_t WavesInto(Enum::LaneId lane_id, std::span<LaneWaveInfoAbi> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::WavesStream`

```cpp
inline fn::Vec<LaneWaveInfoAbi, 32> WavesStream(Enum::LaneId lane_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::Waves`

```cpp
[[deprecated( )]] inline std::span<const LaneWaveInfoAbi> Waves(Enum::LaneId lane_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::PredictClash`

```cpp
inline LaneClashPredictionAbi PredictClash(Enum::LaneId lane_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::lane::MirrorPos`

```cpp
constexpr Vector MirrorPos(Vector pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).