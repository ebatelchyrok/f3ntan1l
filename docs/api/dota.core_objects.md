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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::CInventory::Active`

```cpp
[[nodiscard]] fn::SmallVec<CItem, 6> Active() const noexcept {
```

- **What:** What: Returns the items sitting in the six active inventory slots.
- **Low-level:** Low-level: iterates slots 0..5 via the inventory schema reads.
- **Cost:** no allocation (inline SmallVec of 6); up to six slot reads.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Cheap — no allocation (inline SmallVec of 6); up to six slot reads.
- **Source:** —
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Source:** offline FieldId::m_unMatchID64 (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nRuneCycle (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nStartingGold (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nGoldPerTick (server)
- **Since:** —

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
- **Source:** offline FieldId::m_flGoldTickTime (server)
- **Since:** —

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
- **Source:** offline FieldId::m_flGameStartTime (server)
- **Since:** —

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
- **Source:** offline FieldId::m_iActiveTeam (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nHeroPickState (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nServerHeroPickState (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nServerGameState (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bCreepSpawningEnabled (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bIsInCinematicMode (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bFreeCourierMode (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bGamePaused (server)
- **Since:** —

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
- **Source:** offline FieldId::m_pausingPlayerId (server)
- **Since:** —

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
- **Source:** offline FieldId::m_unpausingPlayerId (server)
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Source:** offline FieldId::m_flHeroPickStateTransitionTime (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nAllDraftPhase (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bAllDraftRadiantFirst (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nAbilityDraftPhase (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nAbilityDraftRoundNumber (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nAbilityDraftAdvanceSteps (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nAbilityDraftPlayerTracker (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bAbilityDraftCurrentPlayerHasPicked (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bIsPlayerDraft (server)
- **Since:** —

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
- **Source:** offline FieldId::m_ePlayerDraftState (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nPlayerDraftPick (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nPlayerDraftActiveTeam (server)
- **Since:** —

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
- **Source:** offline FieldId::m_fPlayerDraftChooseTime (server)
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Source:** offline FieldId::m_nPrimaryEventIndex (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nInventoryUpdated (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nEventPlayerInfo (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nEventNPCReplaced (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bWasDataUpdateCreated (server)
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Source:** offline FieldId::m_nPlayerID (server)
- **Since:** —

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
- **Source:** offline FieldId::m_hAssignedHero (server)
- **Since:** —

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
- **Since:** —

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
- **Source:** offline FieldId::m_bHeroAssigned (server)
- **Since:** —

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
- **Source:** offline FieldId::m_iMinimapMove (server)
- **Since:** —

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
- **Source:** offline FieldId::m_flCenterTime (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bAutoPurchaseItems (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nSelectedControlGroup (server)
- **Since:** —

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
- **Source:** offline FieldId::m_iActions (server)
- **Since:** —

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
- **Source:** offline FieldId::m_flPingAllowance (server)
- **Since:** —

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
- **Source:** offline FieldId::m_flLastPingTime (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bTeleportRequiresHalt (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bChannelRequiresHalt (server)
- **Since:** —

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
- **Source:** offline FieldId::m_bUsingCameraMan (server)
- **Since:** —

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
- **Source:** offline FieldId::m_nWeatherType (server)
- **Since:** —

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
- **Since:** —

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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).