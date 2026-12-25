# API: `sdk/include/dota/play.hpp`

## `dota::play::CastStep::DidIssue`

```cpp
constexpr bool DidIssue() const noexcept { return next != NextCast::Cannot; }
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

## `dota::play::LaneOf`

```cpp
inline LaneId LaneOf(Vector pos) noexcept {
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

## `dota::play::InCone`

```cpp
inline bool InCone(const CNPC &from, Vector point, AngleDeg half, Distance range) noexcept {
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

## `dota::play::InConeOf`

```cpp
inline bool InConeOf(const CNPC &from, const CEntity &target, AngleDeg half, Distance range) noexcept {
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

## `dota::play::Lead`

```cpp
inline Vector Lead(const CNPC &target, Duration travel) noexcept {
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

## `dota::play::RankOf`

```cpp
inline DispelRank RankOf(const CAbility &spell) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::BasicDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Dispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HardDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::StrongDispel (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::play::When`

```cpp
inline Arrival When(const CAbility &spell, const CNPC &caster, const CNPC &target) noexcept {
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

## `dota::play::Fight`

```cpp
inline Engagement Fight(const CNPC &self, const CNPC &target) noexcept {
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

## `dota::play::MatchesRole`

```cpp
inline bool MatchesRole(const CAbility &spell, SpellRole role) noexcept {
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

## `dota::play::BestSpell`

```cpp
inline fn::Option<CAbility> BestSpell(const CNPC &caster, const CNPC &target, SpellRole role) noexcept {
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

## `dota::play::Commit`

```cpp
inline CastStep Commit(const CAbility &spell, const CNPC &caster, const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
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

## `dota::play::RankOf`

```cpp
template <typename Spell> inline DispelRank RankOf(const Spell &spell) noexcept requires requires { spell.RawAbility(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::BasicDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Dispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HardDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::StrongDispel (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::play::When`

```cpp
template <typename Spell> inline Arrival When(const Spell &spell, const CNPC &caster, const CNPC &target) noexcept requires requires { spell.RawAbility(); }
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

## `dota::play::Commit`

```cpp
template <typename Spell> inline CastStep Commit(const Spell &spell, const CNPC &caster, const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept requires requires { spell.RawAbility(); }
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