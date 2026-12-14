# API: `sdk/include/dota/event_semantics.hpp`

## `dota::events::EntityHurt::Victim`

```cpp
CNPC Victim() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::EntityHurt::Attacker`

```cpp
fn::Option<CNPC> Attacker() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::EntityHurt::Inflictor`

```cpp
fn::Option<CEntity> Inflictor() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::EntityHurt::Amount`

```cpp
Damage Amount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::EntityHurt::Flags`

```cpp
DamageFlags Flags() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::LastHit::Victim`

```cpp
CNPC Victim() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::LastHit::Killer`

```cpp
CPlayer Killer() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::LastHit::TowerKill`

```cpp
fn::Option<bool> TowerKill() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::LastHit::HeroKill`

```cpp
fn::Option<bool> HeroKill() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::LastHit::FirstBlood`

```cpp
fn::Option<bool> FirstBlood() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::DotaItemPurchased::Item`

```cpp
ItemId Item() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::DotaItemPurchased::Buyer`

```cpp
CPlayer Buyer() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::events::DotaItemPurchased::Cost`

```cpp
fn::Option<Gold> Cost() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
