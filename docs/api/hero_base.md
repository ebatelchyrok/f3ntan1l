# API: `sdk/include/dota/hero_base.hpp`

## `dota::HeroOf::FindHero`

```cpp
static constexpr const db::HeroSpec* kSpec = db::FindHero(HeroIdV);
```

- **What:** What: Compile-time lookup of this hero's static HeroSpec row (null for units outside the roster).
- **Low-level:** Low-level: db::FindHero binary search over constexpr kHeroes, evaluated at compile time.
- **Cost:** Cost: zero at runtime; no allocation, no verbs.
- **Thread:** Thread: any thread; constant data.

## `dota::HeroOf::Talents`

```cpp
fn::SmallVec<AbilityId, 8> Talents() const noexcept {
```

- **What:** What: Lists the eight talent ability ids of this hero from the static tables.
- **Low-level:** Low-level: db::TalentsFor span copied into a SmallVec; no verbs.
- **Cost:** Cost: no allocation (inline SmallVec of 8); no locks.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::TalentAt`

```cpp
fn::Option<AbilityId> TalentAt(int level) const noexcept {
```

- **What:** What: Returns the talent learned at one level tier (10/15/20/25), empty when none or level is invalid.
- **Low-level:** Low-level: db::TalentsFor + TalentIsLearned (ability level reads).
- **Cost:** Cost: no allocation; at most two level reads.
- **Thread:** Thread: game thread, tick phase that may read entities.

## `dota::HeroOf::Talent`

```cpp
template <typename TalentT> bool Talent() const noexcept {
```

- **What:** What: Same typed check under the historical name.
- **Low-level:** Low-level: Has<Talent> after the same [SAM181-E01] guards, so a
- **Cost:** Cost: no allocation; one level read.
- **Thread:** Thread: game thread, tick phase that may read entities.

## `dota::HeroOf::TalentTierOf`

```cpp
static constexpr int TalentTierOf(AbilityId talent) noexcept {
```

- **What:** What: Unlock level of a talent id for this hero (10/15/20/25, else 0).
- **Low-level:** Low-level: constexpr scan of at most 8 table entries; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::TalentTier`

```cpp
template <typename Talent> static constexpr int TalentTier() noexcept {
```

- **What:** What: Unlock level of the talent type T for this hero (10/15/20/25).
- **Low-level:** Low-level: TalentTierOf(T::kId).
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::Facets`

```cpp
fn::SmallVec<FacetId, 8> Facets() const noexcept {
```

- **What:** What: Lists the facet ids of this hero from the static tables.
- **Low-level:** Low-level: db::FacetsFor span copied into a SmallVec; no verbs.
- **Cost:** Cost: no allocation (inline SmallVec of 8); no locks.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::Facet`

```cpp
fn::Option<FacetId> Facet() const noexcept {
```

- **What:** What: Returns the facet currently selected on the hero, empty when none.
- **Low-level:** Low-level: GetFacetID schema read mapped through db::FacetsFor.
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities.

## `dota::HeroOf::Roles`

```cpp
HeroRoles Roles() const noexcept {
```

- **What:** What: Returns the hero roles as a typed flag set (HeroRole bits).
- **Low-level:** Low-level: db::FindHeroRoles lookup over constexpr kHeroRoles; no verbs.
- **Cost:** Cost: no allocation; binary search by hero id.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::RoleLevel`

```cpp
uint8_t RoleLevel(HeroRole role) const noexcept {
```

- **What:** What: Returns the npc_heroes Rolelevels value for one role (0 when unknown).
- **Low-level:** Low-level: db::FindHeroRoles lookup, bit index into role_levels.
- **Cost:** Cost: no allocation; binary search.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::Complexity`

```cpp
int Complexity() const noexcept {
```

- **What:** What: Returns the hero complexity (0..3) from the static tables, 0 when unknown.
- **Low-level:** Low-level: db::FindHeroRoles lookup.
- **Cost:** Cost: no allocation; binary search.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::BaseMoveSpeed`

```cpp
Speed BaseMoveSpeed() const noexcept {
```

- **What:** What: Static base move speed from the hero table (default 300 when no row).
- **Low-level:** Low-level: reads kSpec; no verbs.
- **Cost:** Cost: no allocation; one table read.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::BaseAttackRange`

```cpp
Distance BaseAttackRange() const noexcept {
```

- **What:** What: Static base attack range from the hero table (default 150 when no row).
- **Low-level:** Low-level: reads kSpec; no verbs.
- **Cost:** Cost: no allocation; one table read.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::BaseVisionDay`

```cpp
Distance BaseVisionDay() const noexcept {
```

- **What:** What: Static daytime vision radius from the hero table (default 1800 when no row).
- **Low-level:** Low-level: reads kSpec; no verbs.
- **Cost:** Cost: no allocation; one table read.
- **Thread:** Thread: any thread; static table data.

## `dota::HeroOf::BaseVisionNight`

```cpp
Distance BaseVisionNight() const noexcept {
```

- **What:** What: Static night vision radius from the hero table (default 800 when no row).
- **Low-level:** Low-level: reads kSpec; no verbs.
- **Cost:** Cost: no allocation; one table read.
- **Thread:** Thread: any thread; static table data.
