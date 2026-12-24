# API: `sdk/include/dota/enum_strings.hpp`

## `dota::ParseParticleId`

```cpp
constexpr ParticleId ParseParticleId(std::string_view s) noexcept {
```

- **What:** What: particle script name to its id (hash only; no dump table committed).
- **Low-level:** Low-level: FNV-1a over the string; pure header code.
- **Cost:** Cost: no allocation, no verbs, no locks; constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `dota::ParseSoundId`

```cpp
constexpr SoundId ParseSoundId(std::string_view s) noexcept {
```

- **What:** What: sound script name to its id (hash only; no dump table committed).
- **Low-level:** Low-level: FNV-1a over the string; pure header code.
- **Cost:** Cost: no allocation, no verbs, no locks; constexpr.
- **Thread:** Thread: any thread, any tick phase.
