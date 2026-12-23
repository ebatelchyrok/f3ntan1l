# API: `sdk/include/dota/core_objects.hpp`

## `dota::CInventory::IsValid`

```cpp
[[nodiscard]] constexpr bool IsValid() const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::ItemsInto`

```cpp
size_t ItemsInto(std::span<CItem> out) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::InSlot`

```cpp
[[nodiscard]] CItem InSlot(Enum::InventorySlot slot) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::InActiveSlot`

```cpp
[[nodiscard]] CItem InActiveSlot(uint32_t index) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::HasSlot`

```cpp
[[nodiscard]] bool HasSlot(Enum::InventorySlot slot) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Count`

```cpp
[[nodiscard]] uint32_t Count(bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Charges`

```cpp
[[nodiscard]] int32_t Charges(Enum::InventorySlot slot) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::SecondaryCharges`

```cpp
[[nodiscard]] int32_t SecondaryCharges(Enum::InventorySlot slot) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::ById`

```cpp
[[nodiscard]] fn::Option<CItem> ById(ItemId id, bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Has`

```cpp
[[nodiscard]] bool Has(ItemId id, bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Get`

```cpp
template <typename ItemT> [[nodiscard]] fn::Option<ItemT> Get(bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Has`

```cpp
template <typename ItemT> [[nodiscard]] bool Has(bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Active`

```cpp
[[nodiscard]] fn::SmallVec<CItem, 6> Active() const noexcept {
```

- **What:** What: Returns the items sitting in the six active inventory slots.
- **Low-level:** Low-level: iterates slots 0..5 via the inventory schema reads.
- **Cost:** Cost: no allocation (inline SmallVec of 6); up to six slot reads.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation (inline SmallVec of 6); up to six slot reads.
- **Source:** —
- **Since:** build 11300839

## `dota::CInventory::TotalCharges`

```cpp
[[nodiscard]] int32_t TotalCharges(ItemId id, bool include_backpack = true) const noexcept {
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
- **Since:** build 11300839

## `dota::CInventory::Value`

```cpp
[[nodiscard]] Gold Value(bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Gold (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::CInventory::Find`

```cpp
template <typename Pred> [[nodiscard]] fn::Option<CItem> Find(Pred pred) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Get`

```cpp
[[nodiscard]] static CGameRules Get() noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::GameTime`

```cpp
[[nodiscard]] float GameTime() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::DotaTime`

```cpp
[[nodiscard]] float DotaTime(bool pregame = false, bool negative = false) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Ping`

```cpp
[[nodiscard]] float Ping() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Tick`

```cpp
[[nodiscard]] uint32_t Tick() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::State`

```cpp
[[nodiscard]] Enum::GameState State() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Mode`

```cpp
[[nodiscard]] Enum::GameMode Mode() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::IsDaytime`

```cpp
[[nodiscard]] bool IsDaytime() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::IsNight`

```cpp
[[nodiscard]] bool IsNight() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::TimeOfDay`

```cpp
[[nodiscard]] float TimeOfDay() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::Paused`

```cpp
[[nodiscard]] bool Paused() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::FrameTime`

```cpp
[[nodiscard]] Duration FrameTime() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::NextBountyRuneIn`

```cpp
[[nodiscard]] Duration NextBountyRuneIn() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::NextPowerRuneIn`

```cpp
[[nodiscard]] Duration NextPowerRuneIn() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::NextLotusIn`

```cpp
[[nodiscard]] Duration NextLotusIn() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::NextWisdomIn`

```cpp
[[nodiscard]] Duration NextWisdomIn() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::MatchId`

```cpp
[[nodiscard]] uint64_t MatchId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_unMatchID64
- **Since:** build 11300839

## `dota::CGameRules::RuneCycle`

```cpp
[[nodiscard]] int32_t RuneCycle() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nRuneCycle
- **Since:** build 11300839

## `dota::CGameRules::StartingGold`

```cpp
[[nodiscard]] int32_t StartingGold() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nStartingGold
- **Since:** build 11300839

## `dota::CGameRules::GoldPerTick`

```cpp
[[nodiscard]] int32_t GoldPerTick() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nGoldPerTick
- **Since:** build 11300839

## `dota::CGameRules::GoldTickTime`

```cpp
[[nodiscard]] float GoldTickTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flGoldTickTime
- **Since:** build 11300839

## `dota::CGameRules::GameStartTime`

```cpp
[[nodiscard]] float GameStartTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flGameStartTime
- **Since:** build 11300839

## `dota::CGameRules::ActiveTeam`

```cpp
[[nodiscard]] int32_t ActiveTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iActiveTeam
- **Since:** build 11300839

## `dota::CGameRules::HeroPickState`

```cpp
[[nodiscard]] int32_t HeroPickState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nHeroPickState
- **Since:** build 11300839

## `dota::CGameRules::ServerHeroPickState`

```cpp
[[nodiscard]] int32_t ServerHeroPickState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nServerHeroPickState
- **Since:** build 11300839

## `dota::CGameRules::ServerGameState`

```cpp
[[nodiscard]] int32_t ServerGameState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nServerGameState
- **Since:** build 11300839

## `dota::CGameRules::CreepsEnabled`

```cpp
[[nodiscard]] bool CreepsEnabled() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bCreepSpawningEnabled
- **Since:** build 11300839

## `dota::CGameRules::InCinematicMode`

```cpp
[[nodiscard]] bool InCinematicMode() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsInCinematicMode
- **Since:** build 11300839

## `dota::CGameRules::FreeCourierMode`

```cpp
[[nodiscard]] bool FreeCourierMode() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bFreeCourierMode
- **Since:** build 11300839

## `dota::CGameRules::GamePausedFlag`

```cpp
[[nodiscard]] bool GamePausedFlag() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bGamePaused
- **Since:** build 11300839

## `dota::CGameRules::PausingPlayerId`

```cpp
[[nodiscard]] int32_t PausingPlayerId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_pausingPlayerId
- **Since:** build 11300839

## `dota::CGameRules::UnpausingPlayerId`

```cpp
[[nodiscard]] int32_t UnpausingPlayerId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_unpausingPlayerId
- **Since:** build 11300839

## `dota::CGameRules::PausesRemaining`

```cpp
[[nodiscard]] fn::Option<int32_t> PausesRemaining(uint32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::LastPauseTime`

```cpp
[[nodiscard]] fn::Option<float> LastPauseTime(uint32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::PausesRemainingInto`

```cpp
[[nodiscard]] size_t PausesRemainingInto(std::span<int32_t> out) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::HeroPickStateRaw`

```cpp
[[nodiscard]] int32_t HeroPickStateRaw() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::HeroPickPhase`

```cpp
[[nodiscard]] schema_enum::server::DOTA_HeroPickState HeroPickPhase() const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::HeroPickStateTransitionTime`

```cpp
[[nodiscard]] float HeroPickStateTransitionTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flHeroPickStateTransitionTime
- **Since:** build 11300839

## `dota::CGameRules::AllDraftPhase`

```cpp
[[nodiscard]] int32_t AllDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAllDraftPhase
- **Since:** build 11300839

## `dota::CGameRules::AllDraftRadiantFirst`

```cpp
[[nodiscard]] bool AllDraftRadiantFirst() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bAllDraftRadiantFirst
- **Since:** build 11300839

## `dota::CGameRules::AbilityDraftPhase`

```cpp
[[nodiscard]] int32_t AbilityDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftPhase
- **Since:** build 11300839

## `dota::CGameRules::AbilityDraftRound`

```cpp
[[nodiscard]] int32_t AbilityDraftRound() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftRoundNumber
- **Since:** build 11300839

## `dota::CGameRules::AbilityDraftAdvanceSteps`

```cpp
[[nodiscard]] int32_t AbilityDraftAdvanceSteps() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftAdvanceSteps
- **Since:** build 11300839

## `dota::CGameRules::AbilityDraftPlayerTracker`

```cpp
[[nodiscard]] int32_t AbilityDraftPlayerTracker() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftPlayerTracker
- **Since:** build 11300839

## `dota::CGameRules::AbilityDraftCurrentPlayerPicked`

```cpp
[[nodiscard]] bool AbilityDraftCurrentPlayerPicked() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bAbilityDraftCurrentPlayerHasPicked
- **Since:** build 11300839

## `dota::CGameRules::IsPlayerDraft`

```cpp
[[nodiscard]] bool IsPlayerDraft() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsPlayerDraft
- **Since:** build 11300839

## `dota::CGameRules::PlayerDraftPhase`

```cpp
[[nodiscard]] schema_enum::server::DOTA_PlayerDraftState PlayerDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_ePlayerDraftState
- **Since:** build 11300839

## `dota::CGameRules::PlayerDraftPick`

```cpp
[[nodiscard]] int32_t PlayerDraftPick() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerDraftPick
- **Since:** build 11300839

## `dota::CGameRules::PlayerDraftActiveTeam`

```cpp
[[nodiscard]] int32_t PlayerDraftActiveTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerDraftActiveTeam
- **Since:** build 11300839

## `dota::CGameRules::PlayerDraftChooseTime`

```cpp
[[nodiscard]] float PlayerDraftChooseTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_fPlayerDraftChooseTime
- **Since:** build 11300839

## `dota::CGameRules::PlayerDraftTimeBank`

```cpp
[[nodiscard]] fn::Option<float> PlayerDraftTimeBank(uint32_t team_index) const noexcept {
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
- **Since:** build 11300839

## `dota::CGameRules::DecodeMatchVote`

```cpp
[[nodiscard]] static schema_enum::server::DOTAMatchVote DecodeMatchVote(int32_t raw_vote) noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Get`

```cpp
[[nodiscard]] static CPlayerResource Get() noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Player`

```cpp
[[nodiscard]] CPlayer Player(int32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::LocalPlayer`

```cpp
[[nodiscard]] CPlayer LocalPlayer() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::PlayersInto`

```cpp
[[nodiscard]] size_t PlayersInto(std::span<CPlayer> out) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::PlayerCount`

```cpp
[[nodiscard]] uint32_t PlayerCount() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Hero`

```cpp
[[nodiscard]] Handle Hero(int32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::LocalPlayerID`

```cpp
[[nodiscard]] int32_t LocalPlayerID() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Stats`

```cpp
[[nodiscard]] PlayerResourceStatsAbi Stats(int32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::Summary`

```cpp
[[nodiscard]] PlayerResourceSummaryAbi Summary() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::NumPlayers`

```cpp
[[nodiscard]] int32_t NumPlayers() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::NumTeamPlayers`

```cpp
[[nodiscard]] int32_t NumTeamPlayers() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::HaveAllPlayersJoined`

```cpp
[[nodiscard]] bool HaveAllPlayersJoined() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::GetPlayerCountForTeam`

```cpp
[[nodiscard]] int32_t GetPlayerCountForTeam(Enum::TeamNum team) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::IsValidTeamPlayerID`

```cpp
[[nodiscard]] bool IsValidTeamPlayerID(int32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::GetNthPlayerIDOnTeam`

```cpp
[[nodiscard]] int32_t GetNthPlayerIDOnTeam(Enum::TeamNum team, int32_t nth) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::IsHeroSelected`

```cpp
[[nodiscard]] bool IsHeroSelected(std::string_view hero_name) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::WhoSelectedHero`

```cpp
[[nodiscard]] int32_t WhoSelectedHero(std::string_view hero_name) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::GetNumCouriersForTeam`

```cpp
[[nodiscard]] int32_t GetNumCouriersForTeam(Enum::TeamNum team) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::GetNthCourierForTeam`

```cpp
[[nodiscard]] CCourier GetNthCourierForTeam(Enum::TeamNum team, int32_t nth) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::SwapWillingness`

```cpp
[[nodiscard]] fn::Option<bool> SwapWillingness(uint32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::NameSymbol`

```cpp
[[nodiscard]] fn::Option<uintptr_t> NameSymbol(uint32_t player_id) const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerResource::PrimaryEventIndex`

```cpp
[[nodiscard]] int32_t PrimaryEventIndex() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPrimaryEventIndex
- **Since:** build 11300839

## `dota::CPlayerResource::InventoryUpdated`

```cpp
[[nodiscard]] int32_t InventoryUpdated() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nInventoryUpdated
- **Since:** build 11300839

## `dota::CPlayerResource::EventPlayerInfo`

```cpp
[[nodiscard]] int32_t EventPlayerInfo() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nEventPlayerInfo
- **Since:** build 11300839

## `dota::CPlayerResource::EventNpcReplaced`

```cpp
[[nodiscard]] int32_t EventNpcReplaced() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nEventNPCReplaced
- **Since:** build 11300839

## `dota::CPlayerResource::WasDataUpdateCreated`

```cpp
[[nodiscard]] bool WasDataUpdateCreated() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bWasDataUpdateCreated
- **Since:** build 11300839

## `dota::CPlayerController::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerController::Local`

```cpp
[[nodiscard]] static CPlayerController Local() noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerController::PlayerID`

```cpp
[[nodiscard]] int32_t PlayerID() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerID
- **Since:** build 11300839

## `dota::CPlayerController::AssignedHero`

```cpp
[[nodiscard]] Handle AssignedHero() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAssignedHero
- **Since:** build 11300839

## `dota::CPlayerController::AssignedHeroEntity`

```cpp
[[nodiscard]] CHero AssignedHeroEntity() const noexcept {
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
- **Since:** build 11300839

## `dota::CPlayerController::HeroAssigned`

```cpp
[[nodiscard]] bool HeroAssigned() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bHeroAssigned
- **Since:** build 11300839

## `dota::CPlayerController::MinimapMove`

```cpp
[[nodiscard]] int32_t MinimapMove() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iMinimapMove
- **Since:** build 11300839

## `dota::CPlayerController::CenterTime`

```cpp
[[nodiscard]] float CenterTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flCenterTime
- **Since:** build 11300839

## `dota::CPlayerController::AutoPurchaseItems`

```cpp
[[nodiscard]] bool AutoPurchaseItems() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bAutoPurchaseItems
- **Since:** build 11300839

## `dota::CPlayerController::SelectedControlGroup`

```cpp
[[nodiscard]] int32_t SelectedControlGroup() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nSelectedControlGroup
- **Since:** build 11300839

## `dota::CPlayerController::Actions`

```cpp
[[nodiscard]] int32_t Actions() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iActions
- **Since:** build 11300839

## `dota::CPlayerController::PingAllowance`

```cpp
[[nodiscard]] float PingAllowance() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flPingAllowance
- **Since:** build 11300839

## `dota::CPlayerController::LastPingTime`

```cpp
[[nodiscard]] float LastPingTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flLastPingTime
- **Since:** build 11300839

## `dota::CPlayerController::TeleportRequiresHalt`

```cpp
[[nodiscard]] bool TeleportRequiresHalt() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bTeleportRequiresHalt
- **Since:** build 11300839

## `dota::CPlayerController::ChannelRequiresHalt`

```cpp
[[nodiscard]] bool ChannelRequiresHalt() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bChannelRequiresHalt
- **Since:** build 11300839

## `dota::CPlayerController::UsingCameraMan`

```cpp
[[nodiscard]] bool UsingCameraMan() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bUsingCameraMan
- **Since:** build 11300839

## `dota::CPlayerController::WeatherType`

```cpp
[[nodiscard]] int32_t WeatherType() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nWeatherType
- **Since:** build 11300839

## `dota::CPlayerController::SelectedUnitsInto`

```cpp
size_t SelectedUnitsInto(std::span<CNPC> out) const noexcept {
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
- **Since:** build 11300839

## `dota::Inventory`

```cpp
inline CInventory CNPC::Inventory() const noexcept { return CInventory(h_); }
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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).