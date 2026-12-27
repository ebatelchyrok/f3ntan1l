# API: `sdk/include/dota/hero_pack.hpp`

## `dota::pack::HeroPack::valid`

```cpp
constexpr bool valid() const noexcept { return spec != nullptr; }
```

- **What:** Reports whether the pack holds a known hero (spec row present).
- **Low-level:** null check on the spec pointer; no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::pack::For`

```cpp
inline HeroPack For(HeroId hero) noexcept {
```

- **What:** Returns the static data pack for a hero id (invalid view when the hero is unknown).
- **Low-level:** db::FindHero/FindHeroRoles/TalentsFor/FacetsFor over constexpr tables.
- **Cost:** no allocation; binary searches, free at runtime after const-eval.
- **Thread:** any thread; table rows are immutable for the process lifetime.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Free — no allocation; binary searches, free at runtime after const-eval.
- **Source:** db::FindHero
- **Since:** —

## `dota::pack::For`

```cpp
template <typename HeroT> inline HeroPack For() noexcept {
```

- **What:** Returns the static data pack for a typed hero (heroes::Lion etc.), same rows as For(HeroId).
- **Low-level:** forwards to For(HeroT::kHeroId); no verbs beyond the id overload.
- **Cost:** no allocation; same as For(HeroId).
- **Thread:** any thread; table rows are immutable for the process lifetime.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation; same as For(HeroId).
- **Source:** —
- **Since:** —

## `dota::pack::ComboSeed`

```cpp
inline size_t ComboSeed(HeroId hero, CHero me, CAbility *out, size_t cap) noexcept {
```

- **What:** Fills out with the hero's combo-ready abilities (caller storage), disables first and ultimate last.
- **Low-level:** CNPC::AbilitiesInto into a fixed stack buffer, then traits::SpecOf flags; talents and non-active/unknown abilities are skipped, order is stable per rank.
- **Cost:** no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).