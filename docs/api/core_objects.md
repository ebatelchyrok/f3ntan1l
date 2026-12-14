# API: `sdk/include/dota/core_objects.hpp`

## `dota::CInventory::IsValid`

```cpp
[[nodiscard]] constexpr bool IsValid() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::ItemsInto`

```cpp
size_t ItemsInto(std::span<CItem> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::InSlot`

```cpp
[[nodiscard]] CItem InSlot(Enum::InventorySlot slot) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::InActiveSlot`

```cpp
[[nodiscard]] CItem InActiveSlot(uint32_t index) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::HasSlot`

```cpp
[[nodiscard]] bool HasSlot(Enum::InventorySlot slot) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Count`

```cpp
[[nodiscard]] uint32_t Count(bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Charges`

```cpp
[[nodiscard]] int32_t Charges(Enum::InventorySlot slot) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::SecondaryCharges`

```cpp
[[nodiscard]] int32_t SecondaryCharges(Enum::InventorySlot slot) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::ById`

```cpp
[[nodiscard]] fn::Option<CItem> ById(ItemId id, bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Has`

```cpp
[[nodiscard]] bool Has(ItemId id, bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Get`

```cpp
template <typename ItemT> [[nodiscard]] fn::Option<ItemT> Get(bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Has`

```cpp
template <typename ItemT> [[nodiscard]] bool Has(bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Active`

```cpp
[[nodiscard]] fn::SmallVec<CItem, 6> Active() const noexcept {
```

- **What:** What: Returns the items sitting in the six active inventory slots.
- **Low-level:** Low-level: iterates slots 0..5 via the inventory schema reads.
- **Cost:** Cost: no allocation (inline SmallVec of 6); up to six slot reads.
- **Thread:** Thread: game thread, tick phase that may read entities.

## `dota::CInventory::TotalCharges`

```cpp
[[nodiscard]] int32_t TotalCharges(ItemId id, bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Value`

```cpp
[[nodiscard]] Gold Value(bool include_backpack = true) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CInventory::Find`

```cpp
template <typename Pred> [[nodiscard]] fn::Option<CItem> Find(Pred pred) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Get`

```cpp
[[nodiscard]] static CGameRules Get() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::GameTime`

```cpp
[[nodiscard]] float GameTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::DotaTime`

```cpp
[[nodiscard]] float DotaTime(bool pregame = false, bool negative = false) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Ping`

```cpp
[[nodiscard]] float Ping() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Tick`

```cpp
[[nodiscard]] uint32_t Tick() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::State`

```cpp
[[nodiscard]] Enum::GameState State() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Mode`

```cpp
[[nodiscard]] Enum::GameMode Mode() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::IsDaytime`

```cpp
[[nodiscard]] bool IsDaytime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::IsNight`

```cpp
[[nodiscard]] bool IsNight() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::TimeOfDay`

```cpp
[[nodiscard]] float TimeOfDay() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::Paused`

```cpp
[[nodiscard]] bool Paused() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::FrameTime`

```cpp
[[nodiscard]] Duration FrameTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::NextBountyRuneIn`

```cpp
[[nodiscard]] Duration NextBountyRuneIn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::NextPowerRuneIn`

```cpp
[[nodiscard]] Duration NextPowerRuneIn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::NextLotusIn`

```cpp
[[nodiscard]] Duration NextLotusIn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::NextWisdomIn`

```cpp
[[nodiscard]] Duration NextWisdomIn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::MatchId`

```cpp
[[nodiscard]] uint64_t MatchId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::RuneCycle`

```cpp
[[nodiscard]] int32_t RuneCycle() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::StartingGold`

```cpp
[[nodiscard]] int32_t StartingGold() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::GoldPerTick`

```cpp
[[nodiscard]] int32_t GoldPerTick() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::GoldTickTime`

```cpp
[[nodiscard]] float GoldTickTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::GameStartTime`

```cpp
[[nodiscard]] float GameStartTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::ActiveTeam`

```cpp
[[nodiscard]] int32_t ActiveTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::HeroPickState`

```cpp
[[nodiscard]] int32_t HeroPickState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::ServerHeroPickState`

```cpp
[[nodiscard]] int32_t ServerHeroPickState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::ServerGameState`

```cpp
[[nodiscard]] int32_t ServerGameState() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::CreepsEnabled`

```cpp
[[nodiscard]] bool CreepsEnabled() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::InCinematicMode`

```cpp
[[nodiscard]] bool InCinematicMode() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::FreeCourierMode`

```cpp
[[nodiscard]] bool FreeCourierMode() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::GamePausedFlag`

```cpp
[[nodiscard]] bool GamePausedFlag() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PausingPlayerId`

```cpp
[[nodiscard]] int32_t PausingPlayerId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::UnpausingPlayerId`

```cpp
[[nodiscard]] int32_t UnpausingPlayerId() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PausesRemaining`

```cpp
[[nodiscard]] fn::Option<int32_t> PausesRemaining(uint32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::LastPauseTime`

```cpp
[[nodiscard]] fn::Option<float> LastPauseTime(uint32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PausesRemainingInto`

```cpp
[[nodiscard]] size_t PausesRemainingInto(std::span<int32_t> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::HeroPickStateRaw`

```cpp
[[nodiscard]] int32_t HeroPickStateRaw() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::HeroPickPhase`

```cpp
[[nodiscard]] schema_enum::server::DOTA_HeroPickState HeroPickPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::HeroPickStateTransitionTime`

```cpp
[[nodiscard]] float HeroPickStateTransitionTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AllDraftPhase`

```cpp
[[nodiscard]] int32_t AllDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AllDraftRadiantFirst`

```cpp
[[nodiscard]] bool AllDraftRadiantFirst() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AbilityDraftPhase`

```cpp
[[nodiscard]] int32_t AbilityDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AbilityDraftRound`

```cpp
[[nodiscard]] int32_t AbilityDraftRound() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AbilityDraftAdvanceSteps`

```cpp
[[nodiscard]] int32_t AbilityDraftAdvanceSteps() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AbilityDraftPlayerTracker`

```cpp
[[nodiscard]] int32_t AbilityDraftPlayerTracker() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::AbilityDraftCurrentPlayerPicked`

```cpp
[[nodiscard]] bool AbilityDraftCurrentPlayerPicked() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::IsPlayerDraft`

```cpp
[[nodiscard]] bool IsPlayerDraft() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PlayerDraftPhase`

```cpp
[[nodiscard]] schema_enum::server::DOTA_PlayerDraftState PlayerDraftPhase() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PlayerDraftPick`

```cpp
[[nodiscard]] int32_t PlayerDraftPick() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PlayerDraftActiveTeam`

```cpp
[[nodiscard]] int32_t PlayerDraftActiveTeam() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PlayerDraftChooseTime`

```cpp
[[nodiscard]] float PlayerDraftChooseTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::PlayerDraftTimeBank`

```cpp
[[nodiscard]] fn::Option<float> PlayerDraftTimeBank(uint32_t team_index) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CGameRules::DecodeMatchVote`

```cpp
[[nodiscard]] static schema_enum::server::DOTAMatchVote DecodeMatchVote(int32_t raw_vote) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Get`

```cpp
[[nodiscard]] static CPlayerResource Get() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Player`

```cpp
[[nodiscard]] CPlayer Player(int32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::LocalPlayer`

```cpp
[[nodiscard]] CPlayer LocalPlayer() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::PlayersInto`

```cpp
[[nodiscard]] size_t PlayersInto(std::span<CPlayer> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::PlayerCount`

```cpp
[[nodiscard]] uint32_t PlayerCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Hero`

```cpp
[[nodiscard]] Handle Hero(int32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::LocalPlayerID`

```cpp
[[nodiscard]] int32_t LocalPlayerID() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Stats`

```cpp
[[nodiscard]] PlayerResourceStatsAbi Stats(int32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::Summary`

```cpp
[[nodiscard]] PlayerResourceSummaryAbi Summary() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::NumPlayers`

```cpp
[[nodiscard]] int32_t NumPlayers() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::NumTeamPlayers`

```cpp
[[nodiscard]] int32_t NumTeamPlayers() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::HaveAllPlayersJoined`

```cpp
[[nodiscard]] bool HaveAllPlayersJoined() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::GetPlayerCountForTeam`

```cpp
[[nodiscard]] int32_t GetPlayerCountForTeam(Enum::TeamNum team) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::IsValidTeamPlayerID`

```cpp
[[nodiscard]] bool IsValidTeamPlayerID(int32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::GetNthPlayerIDOnTeam`

```cpp
[[nodiscard]] int32_t GetNthPlayerIDOnTeam(Enum::TeamNum team, int32_t nth) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::IsHeroSelected`

```cpp
[[nodiscard]] bool IsHeroSelected(std::string_view hero_name) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::WhoSelectedHero`

```cpp
[[nodiscard]] int32_t WhoSelectedHero(std::string_view hero_name) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::GetNumCouriersForTeam`

```cpp
[[nodiscard]] int32_t GetNumCouriersForTeam(Enum::TeamNum team) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::GetNthCourierForTeam`

```cpp
[[nodiscard]] CCourier GetNthCourierForTeam(Enum::TeamNum team, int32_t nth) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::SwapWillingness`

```cpp
[[nodiscard]] fn::Option<bool> SwapWillingness(uint32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::NameSymbol`

```cpp
[[nodiscard]] fn::Option<uintptr_t> NameSymbol(uint32_t player_id) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::PrimaryEventIndex`

```cpp
[[nodiscard]] int32_t PrimaryEventIndex() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::InventoryUpdated`

```cpp
[[nodiscard]] int32_t InventoryUpdated() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::EventPlayerInfo`

```cpp
[[nodiscard]] int32_t EventPlayerInfo() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::EventNpcReplaced`

```cpp
[[nodiscard]] int32_t EventNpcReplaced() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerResource::WasDataUpdateCreated`

```cpp
[[nodiscard]] bool WasDataUpdateCreated() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::Resolve`

```cpp
[[nodiscard]] static Handle Resolve() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::Local`

```cpp
[[nodiscard]] static CPlayerController Local() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::PlayerID`

```cpp
[[nodiscard]] int32_t PlayerID() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::AssignedHero`

```cpp
[[nodiscard]] Handle AssignedHero() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::AssignedHeroEntity`

```cpp
[[nodiscard]] CHero AssignedHeroEntity() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::HeroAssigned`

```cpp
[[nodiscard]] bool HeroAssigned() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::MinimapMove`

```cpp
[[nodiscard]] int32_t MinimapMove() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::CenterTime`

```cpp
[[nodiscard]] float CenterTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::AutoPurchaseItems`

```cpp
[[nodiscard]] bool AutoPurchaseItems() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::SelectedControlGroup`

```cpp
[[nodiscard]] int32_t SelectedControlGroup() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::Actions`

```cpp
[[nodiscard]] int32_t Actions() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::PingAllowance`

```cpp
[[nodiscard]] float PingAllowance() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::LastPingTime`

```cpp
[[nodiscard]] float LastPingTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::TeleportRequiresHalt`

```cpp
[[nodiscard]] bool TeleportRequiresHalt() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::ChannelRequiresHalt`

```cpp
[[nodiscard]] bool ChannelRequiresHalt() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::UsingCameraMan`

```cpp
[[nodiscard]] bool UsingCameraMan() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::WeatherType`

```cpp
[[nodiscard]] int32_t WeatherType() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CPlayerController::SelectedUnitsInto`

```cpp
size_t SelectedUnitsInto(std::span<CNPC> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Inventory`

```cpp
inline CInventory CNPC::Inventory() const noexcept { return CInventory(h_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
