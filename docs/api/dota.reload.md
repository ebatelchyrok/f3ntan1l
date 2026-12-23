# API: `sdk/include/dota/reload.hpp`

## `dota::reload::ReloadStepName`

```cpp
constexpr std::string_view ReloadStepName(ReloadStep s) noexcept {
```

- **What:** What: names one K-10 transaction step for logs and the overlay.
- **Low-level:** Low-level: table lookup, no verbs.
- **Cost:** Cost: none at runtime (constexpr string_view data).
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none at runtime (constexpr string_view data).
- **Source:** —
- **Since:** build 11300839

## `dota::reload::DecideBranchFate`

```cpp
constexpr BranchFate DecideBranchFate(uint32_t saved_version, uint32_t current_version) noexcept {
```

- **What:** What: picks the Z-07 owner decision for a branch payload version.
- **Low-level:** Low-level: integer compare, no verbs.
- **Cost:** Cost: none at runtime.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none at runtime.
- **Source:** —
- **Since:** build 11300839

## `dota::reload::CarryBranch`

```cpp
inline BranchFate CarryBranch(const BranchAnchor& saved, uint32_t current_version, std::string_view label) noexcept {
```

- **What:** What: carries one branch/search anchor across the reload and journals why.
- **Low-level:** Low-level: DecideBranchFate plus one host log line, no other verbs.
- **Cost:** Cost: one log write on the reload path.
- **Thread:** Thread: game thread on the transfer step (new generation, before first tick). Thread level: Game Phase: game thread on the transfer step (new generation, before first tick).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread on the transfer step (new generation, before first tick).
- **Price:** one log write on the reload path.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).