# API: `sdk/include/dota/hero_pack.hpp`

## `dota::pack::HeroPack::valid`

```cpp
constexpr bool valid() const noexcept { return spec != nullptr; }
```

- **What:** What: Reports whether the pack holds a known hero (spec row present).
- **Low-level:** Low-level: null check on the spec pointer; no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::pack::For`

```cpp
inline HeroPack For(HeroId hero) noexcept {
```

- **What:** What: Returns the static data pack for a hero id (invalid view when the hero is unknown).
- **Low-level:** Low-level: db::FindHero/FindHeroRoles/TalentsFor/FacetsFor over constexpr tables.
- **Cost:** Cost: no allocation; binary searches, free at runtime after const-eval.
- **Thread:** Thread: any thread; table rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; binary searches, free at runtime after const-eval.
- **Source:** db::FindHero
- **Since:** build 11300839

## `dota::pack::For`

```cpp
template <typename HeroT> inline HeroPack For() noexcept {
```

- **What:** What: Returns the static data pack for a typed hero (heroes::Lion etc.), same rows as For(HeroId).
- **Low-level:** Low-level: forwards to For(HeroT::kHeroId); no verbs beyond the id overload.
- **Cost:** Cost: no allocation; same as For(HeroId).
- **Thread:** Thread: any thread; table rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; same as For(HeroId).
- **Source:** —
- **Since:** build 11300839

## `dota::pack::ComboSeed`

```cpp
inline size_t ComboSeed(HeroId hero, CHero me, CAbility *out, size_t cap) noexcept {
```

- **What:** What: Fills out with the hero's combo-ready abilities (caller storage), disables first and ultimate last.
- **Low-level:** Low-level: CNPC::AbilitiesInto into a fixed stack buffer, then traits::SpecOf flags;
- **Cost:** Cost: no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).