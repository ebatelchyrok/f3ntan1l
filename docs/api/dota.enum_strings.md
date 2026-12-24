# API: `sdk/include/dota/enum_strings.hpp`

## `dota::ParseParticleId`

```cpp
constexpr ParticleId ParseParticleId(std::string_view s) noexcept {
```

- **What:** What: particle script name to its id (hash only; no dump table committed).
- **Low-level:** Low-level: FNV-1a over the string; pure header code.
- **Cost:** no allocation, no verbs, no locks; constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Costly — no allocation, no verbs, no locks; constexpr.
- **Source:** —
- **Since:** —

## `dota::ParseSoundId`

```cpp
constexpr SoundId ParseSoundId(std::string_view s) noexcept {
```

- **What:** What: sound script name to its id (hash only; no dump table committed).
- **Low-level:** Low-level: FNV-1a over the string; pure header code.
- **Cost:** no allocation, no verbs, no locks; constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Costly — no allocation, no verbs, no locks; constexpr.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).