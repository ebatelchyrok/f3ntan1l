# API: `sdk/include/dota/world_objects.hpp`

## `dota::CTree::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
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

## `dota::CTree::Id`

```cpp
constexpr Handle Id() const noexcept { return raw_.id; }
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

## `dota::CTree::Entity`

```cpp
CEntity Entity() const noexcept { return CEntity(raw_.id); }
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

## `dota::CTree::TreeId`

```cpp
constexpr uint32_t TreeId() const noexcept { return raw_.tree_id; }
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

## `dota::CTree::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::CTree::IsStanding`

```cpp
constexpr bool IsStanding() const noexcept { return raw_.is_alive; }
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

## `dota::CTree::IsActive`

```cpp
constexpr bool IsActive() const noexcept { return IsStanding(); }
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

## `dota::CTree::IsTemporary`

```cpp
constexpr bool IsTemporary() const noexcept { return raw_.is_temp; }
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

## `dota::CTree::Abi`

```cpp
constexpr const TreeInfoAbi &Abi() const noexcept { return raw_; }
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

## `dota::CTree::IsMangoTree`

```cpp
bool IsMangoTree() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsMangoTree (server)
- **Since:** —

## `dota::CTree::ExpireTime`

```cpp
float ExpireTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_fExpireTime (server)
- **Since:** —

## `dota::CTree::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CTree::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CRune::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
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

## `dota::CRune::Id`

```cpp
constexpr Handle Id() const noexcept { return raw_.id; }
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

## `dota::CRune::Entity`

```cpp
CEntity Entity() const noexcept { return CEntity(raw_.id); }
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

## `dota::CRune::Type`

```cpp
constexpr Enum::RuneType Type() const noexcept { return raw_.type; }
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

## `dota::CRune::IsBounty`

```cpp
constexpr bool IsBounty() const noexcept {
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

## `dota::CRune::IsWater`

```cpp
constexpr bool IsWater() const noexcept {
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

## `dota::CRune::IsWisdom`

```cpp
constexpr bool IsWisdom() const noexcept {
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

## `dota::CRune::IsShield`

```cpp
constexpr bool IsShield() const noexcept {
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

## `dota::CRune::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::CRune::SpawnTime`

```cpp
constexpr float SpawnTime() const noexcept { return raw_.spawn_time; }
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

## `dota::CRune::Abi`

```cpp
constexpr const RuneInfoAbi &Abi() const noexcept { return raw_; }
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

## `dota::CRune::IsPowerup`

```cpp
constexpr bool IsPowerup() const noexcept {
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

## `dota::CRune::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CRune::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CRune::PickUp`

```cpp
void PickUp(CNPC unit, bool queue = false) const noexcept {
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

## `dota::CPhysicalItem::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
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

## `dota::CPhysicalItem::Id`

```cpp
constexpr Handle Id() const noexcept { return raw_.id; }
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

## `dota::CPhysicalItem::Entity`

```cpp
CEntity Entity() const noexcept { return CEntity(raw_.id); }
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

## `dota::CPhysicalItem::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::CPhysicalItem::DropTime`

```cpp
constexpr float DropTime() const noexcept { return raw_.spawn_time; }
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

## `dota::CPhysicalItem::Abi`

```cpp
constexpr const PhysicalItemInfoAbi &Abi() const noexcept { return raw_; }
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

## `dota::CPhysicalItem::ContainedItem`

```cpp
CItem ContainedItem() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hItem (server)
- **Since:** —

## `dota::CPhysicalItem::ItemType`

```cpp
ItemId ItemType() const noexcept {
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

## `dota::CPhysicalItem::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CPhysicalItem::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CPhysicalItem::PickUp`

```cpp
void PickUp(CNPC unit, bool queue = false) const noexcept {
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

## `dota::CThinker::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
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

## `dota::CThinker::Id`

```cpp
constexpr Handle Id() const noexcept { return raw_.id; }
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

## `dota::CThinker::Entity`

```cpp
CEntity Entity() const noexcept { return CEntity(raw_.id); }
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

## `dota::CThinker::Caster`

```cpp
CNPC Caster() const noexcept { return CNPC(raw_.caster); }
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

## `dota::CThinker::Ability`

```cpp
CAbility Ability() const noexcept { return CAbility(raw_.ability); }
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

## `dota::CThinker::ModifierId`

```cpp
constexpr BuffId ModifierId() const noexcept {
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

## `dota::CThinker::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::CThinker::Radius`

```cpp
constexpr Distance Radius() const noexcept { return Distance{raw_.radius}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CThinker::CreateTime`

```cpp
constexpr float CreateTime() const noexcept { return raw_.create_time; }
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

## `dota::CThinker::Abi`

```cpp
constexpr const ThinkerInfoAbi &Abi() const noexcept { return raw_; }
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

## `dota::CThinker::Team`

```cpp
Enum::TeamNum Team() const noexcept {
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

## `dota::CThinker::Remaining`

```cpp
Duration Remaining() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CThinker::Contains`

```cpp
bool Contains(WorldPos pos) const noexcept {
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

## `dota::CThinker::IsHostileTo`

```cpp
bool IsHostileTo(CEntity unit) const noexcept {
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

## `dota::CThinker::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CThinker::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CWard::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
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

## `dota::CWard::Id`

```cpp
constexpr Handle Id() const noexcept { return raw_.id; }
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

## `dota::CWard::Entity`

```cpp
CEntity Entity() const noexcept { return CEntity(raw_.id); }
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

## `dota::CWard::Owner`

```cpp
CNPC Owner() const noexcept { return CNPC(raw_.owner); }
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

## `dota::CWard::Team`

```cpp
constexpr Enum::TeamNum Team() const noexcept { return raw_.team; }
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

## `dota::CWard::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::CWard::IsObserver`

```cpp
constexpr bool IsObserver() const noexcept { return !raw_.is_sentry; }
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

## `dota::CWard::IsSentry`

```cpp
constexpr bool IsSentry() const noexcept { return raw_.is_sentry; }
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

## `dota::CWard::SpawnTime`

```cpp
constexpr float SpawnTime() const noexcept { return raw_.spawn_time; }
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

## `dota::CWard::Abi`

```cpp
constexpr const WardInfoAbi &Abi() const noexcept { return raw_; }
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

## `dota::CWard::VisionRadius`

```cpp
constexpr Distance VisionRadius() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CWard::TrueSightRadius`

```cpp
constexpr Distance TrueSightRadius() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CWard::Remaining`

```cpp
Duration Remaining() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CWard::IsEnemyOf`

```cpp
bool IsEnemyOf(CEntity unit) const noexcept {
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

## `dota::CWard::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CWard::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::LiveStoreLookup::Find`

```cpp
static fn::Option<CTree> Find(Handle id) noexcept {
```

- **What:** What: полный снапшот дерева по id для Live::Now (вид с данными, не probe).
- **Low-level:** Low-level: StoreFindById по World_GetTrees, окно 128, как World::Trees.
- **Cost:** один скан окна без аллокаций; холодный путь (проверка при Now).
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
- **Source:** —
- **Since:** —

## `dota::LiveStoreLookup::Find`

```cpp
static fn::Option<CRune> Find(Handle id) noexcept {
```

- **What:** What: полный снапшот руны по id для Live::Now (вид с данными, не probe).
- **Low-level:** Low-level: StoreFindById по World_GetRunes, окно 32, как World::Runes.
- **Cost:** один скан окна без аллокаций; холодный путь (проверка при Now).
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
- **Source:** —
- **Since:** —

## `dota::LiveStoreLookup::Find`

```cpp
static fn::Option<CWard> Find(Handle id) noexcept {
```

- **What:** What: полный снапшот варда по id для Live::Now (вид с данными, не probe).
- **Low-level:** Low-level: StoreFindById по World_GetWards, окно 64, как World::Wards.
- **Cost:** один скан окна без аллокаций; холодный путь (проверка при Now).
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
- **Source:** —
- **Since:** —

## `dota::CLotusPool::LotusCount`

```cpp
int32_t LotusCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nLotusCount (server); offline FieldId::m_nLotusesAvailable (server)
- **Since:** —

## `dota::CLotusPool::MaxLotuses`

```cpp
int32_t MaxLotuses() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nLotusMax (server)
- **Since:** —

## `dota::CLotusPool::HasLotuses`

```cpp
bool HasLotuses() const noexcept { return LotusCount() > 0; }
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

## `dota::CLotusPool::InVision`

```cpp
bool InVision() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bInVision (server)
- **Since:** —

## `dota::CLotusPool::Intervals`

```cpp
int32_t Intervals() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nIntervals (server)
- **Since:** —

## `dota::CWisdomShrine::IsActive`

```cpp
bool IsActive() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bActive (server)
- **Since:** —

## `dota::CWisdomShrine::IsBeingGranted`

```cpp
bool IsBeingGranted() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsBeingGranted (server)
- **Since:** —

## `dota::CWisdomShrine::Intervals`

```cpp
int32_t Intervals() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nIntervals (server)
- **Since:** —

## `dota::CTormentor::VisualTeam`

```cpp
Enum::TeamNum VisualTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nVisualTeam (server)
- **Since:** —

## `dota::CTormentor::HasShield`

```cpp
bool HasShield() const noexcept {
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

## `dota::CTormentor::HasReflect`

```cpp
bool HasReflect() const noexcept {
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

## `dota::CTormentor::ReflectStacks`

```cpp
int32_t ReflectStacks() const noexcept {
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

## `dota::CTormentor::ShieldAbsorbed`

```cpp
float ShieldAbsorbed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flDamageAbsorbed (server)
- **Since:** —

## `dota::CTormentor::BarrierAmount`

```cpp
float BarrierAmount() const noexcept {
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

## `dota::CWatcher::OwningTeam`

```cpp
Enum::TeamNum OwningTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nCurrentOwningTeam (server); offline FieldId::m_nOwningTeamNumber (server)
- **Since:** —

## `dota::CWatcher::IsCaptured`

```cpp
bool IsCaptured() const noexcept {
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

## `dota::CWatcher::IsCapturedBy`

```cpp
bool IsCapturedBy(Enum::TeamNum team) const noexcept {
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

## `dota::CWatcher::CanBeCaptured`

```cpp
bool CanBeCaptured() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bCanBeCaptured (server)
- **Since:** —

## `dota::CWatcher::CurrentActivity`

```cpp
int32_t CurrentActivity() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nCurrentActivity (server)
- **Since:** —

## `dota::CTwinGate::OtherPortal`

```cpp
CTwinGate OtherPortal() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hOtherPortal (server)
- **Since:** —

## `dota::CTwinGate::CanWarp`

```cpp
bool CanWarp() const noexcept {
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

## `dota::CTwinGate::Warp`

```cpp
void Warp(CNPC unit, bool queue = false) const noexcept {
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

## `dota::CCampBox::Tier`

```cpp
constexpr Enum::CampTier Tier() const noexcept {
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

## `dota::CCampBox::Center`

```cpp
constexpr Vector Center() const noexcept { return data_.center; }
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

## `dota::CCampBox::BoxMin`

```cpp
constexpr Vector BoxMin() const noexcept { return data_.box_min; }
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

## `dota::CCampBox::BoxMax`

```cpp
constexpr Vector BoxMax() const noexcept { return data_.box_max; }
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

## `dota::CCampBox::KnownStacks`

```cpp
constexpr int32_t KnownStacks() const noexcept { return data_.known_stacks; }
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

## `dota::CCampBox::IsKnownClear`

```cpp
constexpr bool IsKnownClear() const noexcept { return data_.is_known_clear; }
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

## `dota::CCampBox::IsEmpty`

```cpp
constexpr bool IsEmpty() const noexcept {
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

## `dota::CCampBox::IsStacked`

```cpp
constexpr bool IsStacked() const noexcept { return data_.known_stacks > 1; }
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

## `dota::CCampBox::Contains`

```cpp
constexpr bool Contains(Vector pos) const noexcept {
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

## `dota::CCampBox::DistTo`

```cpp
float DistTo(Vector pos) const noexcept { return data_.center.Dist2D(pos); }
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

## `dota::CCampBox::DistTo`

```cpp
float DistTo(CEntity ent) const noexcept {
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

## `dota::Camps::AllInto`

```cpp
inline size_t AllInto(std::span<CCampBox> out) noexcept {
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

## `dota::Camps::AllStream`

```cpp
inline fn::Vec<CCampBox, 32> AllStream() noexcept {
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

## `dota::Camps::All`

```cpp
[[deprecated( )]] inline std::span<const CCampBox> All() noexcept {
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

## `dota::Camps::InRadiusInto`

```cpp
inline size_t InRadiusInto(Vector center, Distance radius, std::span<CCampBox> out) noexcept {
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

## `dota::Camps::InRadiusStream`

```cpp
inline fn::Vec<CCampBox, 32> InRadiusStream(Vector center, Distance radius) noexcept {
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

## `dota::Camps::InRadius`

```cpp
[[deprecated( )]] inline std::span<const CCampBox> InRadius(Vector center, Distance radius) noexcept {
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

## `dota::Camps::NearestUnclear`

```cpp
inline fn::Option<CCampBox> NearestUnclear(Vector from) noexcept {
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).