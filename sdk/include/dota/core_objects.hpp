#pragma once

// Typed core gameplay objects built on the generated schema::FieldId registry
// and the existing CoreApiTable ABI:
//
//   CGameRules        -> C_DOTAGamerules
//   CPlayerResource   -> C_DOTA_PlayerResource
//   CPlayerController -> C_DOTAPlayerController
//   CInventory        -> C_DOTA_BaseNPC item slots / charges
//
// Invariants (see AGENTS.md):
//   * every wrapper is a trivially copyable 8-byte Handle value type;
//   * every field read goes through schema::FieldId (compile-time checked),
//     never a hardcoded offset or field-name string;
//   * singleton handles come from CoreApiTable::GameRules_GetSingleton, which
//     already resolves C_DOTAGamerules / C_DOTA_PlayerResource /
//     C_DOTAPlayerController, so no ABI version bump is required.
//
// Note on 4-byte engine handle fields: the dump stores CHandle<...> as a
// 32-bit value. Read those explicitly as dota::CHandle (ReadField<CHandle>),
// then call .to_handle(); dota::Handle itself is the 8-byte SDK handle.

#include "dota/entities.hpp"
#include "dota/generated/schema_enums_server.gen.hpp"
#include "dota/player_economy.hpp"
// GameRules free functions (used by CGameRules below); entities.hpp
// deliberately does not include it (dota <-> query cycle by design).
#include "dota/query.hpp"

namespace dota {

// Dota 2 player-slot count, taken from the generated per-player array
// registry (C_DOTA_PlayerResource::m_bSwapWillingness[24]) instead of a
// literal, so a dump change fails at compile time.
inline constexpr uint32_t kPlayerSlotCount =
    schema::FieldArrayTrait<schema::FieldArrayId::m_bSwapWillingness>::kCount;
static_assert(kPlayerSlotCount > 0u, "player slot registry missing");

// ---------------------------------------------------------------------------
// C_DOTA_BaseNPC inventory: items in slots, charges and value.
// ---------------------------------------------------------------------------
class CInventory {
public:
  // Highest InventorySlot value + 1 (Slot1..6, Backpack1..3, Stash1..6,
  // TeleportScroll, NeutralItem).
  static constexpr uint32_t kSlotCount =
      static_cast<uint32_t>(Enum::InventorySlot::NeutralItem) + 1u;
  // NPC_GetItems capacity used by the SDK facades.
  static constexpr uint32_t kMaxItems = 32u;

  constexpr CInventory() noexcept = default;
  constexpr explicit CInventory(Handle owner) noexcept : owner_(owner) {}

  [[nodiscard]] constexpr Handle Owner() const noexcept { return owner_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] constexpr bool IsValid() const noexcept {
    return owner_.IsValid();
  }
  [[nodiscard]] constexpr explicit operator bool() const noexcept {
    return IsValid();
  }
  constexpr bool operator==(const CInventory &) const noexcept = default;

  // COFF-safe core: caller-owned storage, returns item count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t ItemsInto(std::span<CItem> out) const noexcept {
    return detail::FetchNpcHandlesInto<CItem, kMaxItems>(
        owner_, detail::g_Api ? detail::g_Api->NPC_GetItems : nullptr, out);
  }

  // Item in an explicit inventory slot (empty CItem when absent).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CItem InSlot(Enum::InventorySlot slot) const noexcept {
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    const int32_t target = static_cast<int32_t>(slot);
    for (size_t i = 0; i < n; ++i) {
      if (items[i] && items[i].Slot() == target)
        return items[i];
    }
    return {};
  }

  // Item in one of the six active slots (0..5).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CItem InActiveSlot(uint32_t index) const noexcept {
    if (index >= Enum::kActiveInventorySlots.size())
      return {};
    return InSlot(Enum::kActiveInventorySlots[index]);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool HasSlot(Enum::InventorySlot slot) const noexcept {
    return static_cast<bool>(InSlot(slot));
  }

  // Number of carried items (active slots + backpack by default).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] uint32_t Count(bool include_backpack = true) const noexcept {
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    uint32_t count = 0;
    for (size_t i = 0; i < n; ++i) {
      if (items[i] && (include_backpack || items[i].InActiveSlot()))
        ++count;
    }
    return count;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t Charges(Enum::InventorySlot slot) const noexcept {
    return InSlot(slot).Charges();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t
  SecondaryCharges(Enum::InventorySlot slot) const noexcept {
    return InSlot(slot).GetSecondaryCharges();
  }

  // First item matching ItemId (typed enum, never a string).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<CItem>
  ById(ItemId id, bool include_backpack = true) const noexcept {
    const Hash32 wanted = static_cast<Hash32>(id);
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    for (size_t i = 0; i < n; ++i) {
      if (!items[i] || items[i].NameHash() != wanted)
        continue;
      if (!include_backpack && !items[i].InActiveSlot())
        continue;
      return items[i];
    }
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool Has(ItemId id,
                         bool include_backpack = true) const noexcept {
    return ById(id, include_backpack).HasValue();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename ItemT>
  [[nodiscard]] fn::Option<ItemT>
  Get(bool include_backpack = true) const noexcept {
    CItem it = ById(static_cast<ItemId>(ItemT::kId), include_backpack)
                   .ValueOr(CItem{});
    if (!it)
      return {};
    return ItemT(it.Id());
  }
  // Typed presence check (K8): `inv.Has<items::Sheepstick>()`.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename ItemT>
  [[nodiscard]] bool Has(bool include_backpack = true) const noexcept {
    return Get<ItemT>(include_backpack).HasValue();
  }
  // Items sitting in the six active slots (K8 inventory iteration).
  // What: Returns the items sitting in the six active inventory slots.
  // Low-level: iterates slots 0..5 via the inventory schema reads.
  // Cost: no allocation (inline SmallVec of 6); up to six slot reads.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Cheap — no allocation (inline SmallVec of 6); up to six slot reads.
  // Source: —
  // Since: —
  [[nodiscard]] fn::SmallVec<CItem, 6> Active() const noexcept {
    fn::SmallVec<CItem, 6> out;
    for (uint32_t i = 0; i < 6; ++i) {
      if (CItem it = InActiveSlot(i)) out.Push(it);
    }
    return out;
  }

  // Summed charges of every copy of ItemId (e.g. stacked consumables).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t
  TotalCharges(ItemId id, bool include_backpack = true) const noexcept {
    const Hash32 wanted = static_cast<Hash32>(id);
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    int32_t total = 0;
    for (size_t i = 0; i < n; ++i) {
      if (!items[i] || items[i].NameHash() != wanted)
        continue;
      if (!include_backpack && !items[i].InActiveSlot())
        continue;
      total += items[i].Charges();
    }
    return total;
  }

  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Gold Value(bool include_backpack = true) const noexcept {
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    int32_t total = 0;
    for (size_t i = 0; i < n; ++i) {
      if (!items[i] || (!include_backpack && !items[i].InActiveSlot()))
        continue;
      total += items[i].GetCost();
    }
    return Gold{total > 0 ? total : 0};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Pred>
  [[nodiscard]] fn::Option<CItem> Find(Pred pred) const noexcept {
    CItem items[kMaxItems]{};
    const size_t n = ItemsInto(std::span<CItem>(items, kMaxItems));
    for (size_t i = 0; i < n; ++i) {
      if (items[i] && pred(items[i]))
        return items[i];
    }
    return {};
  }

private:
  Handle owner_{};
};

static_assert(sizeof(CInventory) == sizeof(Handle),
              "CInventory must stay an 8-byte Handle value type");
static_assert(std::is_trivially_copyable_v<CInventory>,
              "CInventory must be trivially copyable (COFF-safe)");

// ---------------------------------------------------------------------------
// C_DOTAGamerules
// ---------------------------------------------------------------------------
class CGameRules : public CObject {
public:
  using CObject::CObject;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static Handle Resolve() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetSingleton)
               ? detail::g_Api->GameRules_GetSingleton(SingletonId::GameRules)
               : Handle{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static CGameRules Get() noexcept {
    return CGameRules(Resolve());
  }

  [[nodiscard]] constexpr explicit operator bool() const noexcept {
    return h_.IsValid();
  }

  // ABI clock/state: usable even when the live singleton handle is stale.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] float GameTime() const noexcept {
    return ::dota::GameRules::GetGameTime();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] float DotaTime(bool pregame = false,
                               bool negative = false) const noexcept {
    return ::dota::GameRules::GetDOTATime(pregame, negative);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] float Ping() const noexcept {
    return ::dota::GameRules::GetPing();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] uint32_t Tick() const noexcept {
    return ::dota::GameRules::GetTick();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Enum::GameState State() const noexcept {
    return ::dota::GameRules::State();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Enum::GameMode Mode() const noexcept {
    return ::dota::GameRules::Mode();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool IsDaytime() const noexcept {
    return ::dota::GameRules::IsDaytime();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool IsNight() const noexcept {
    return ::dota::GameRules::IsNighttime();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] float TimeOfDay() const noexcept {
    return ::dota::GameRules::TimeOfDay();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool Paused() const noexcept {
    return ::dota::GameRules::IsPaused();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Duration FrameTime() const noexcept {
    return ::dota::GameRules::FrameTime();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Duration NextBountyRuneIn() const noexcept {
    return ::dota::GameRules::NextBountyRuneIn();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Duration NextPowerRuneIn() const noexcept {
    return ::dota::GameRules::NextPowerRuneIn();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Duration NextLotusIn() const noexcept {
    return ::dota::GameRules::NextLotusIn();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Duration NextWisdomIn() const noexcept {
    return ::dota::GameRules::NextWisdomIn();
  }

  // Schema-backed state (compile-time FieldId, 0/false when the handle is
  // dead).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_unMatchID64 (server)
  // Since: —
  [[nodiscard]] uint64_t MatchId() const noexcept {
    return ReadField<uint64_t>(schema::FieldId::m_unMatchID64, 0u);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nRuneCycle (server)
  // Since: —
  [[nodiscard]] int32_t RuneCycle() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nRuneCycle, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nStartingGold (server)
  // Since: —
  [[nodiscard]] int32_t StartingGold() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nStartingGold, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nGoldPerTick (server)
  // Since: —
  [[nodiscard]] int32_t GoldPerTick() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nGoldPerTick, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flGoldTickTime (server)
  // Since: —
  [[nodiscard]] float GoldTickTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_flGoldTickTime, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flGameStartTime (server)
  // Since: —
  [[nodiscard]] float GameStartTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_flGameStartTime, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iActiveTeam (server)
  // Since: —
  [[nodiscard]] int32_t ActiveTeam() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_iActiveTeam, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nHeroPickState (server)
  // Since: —
  [[nodiscard]] int32_t HeroPickState() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nHeroPickState, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nServerHeroPickState (server)
  // Since: —
  [[nodiscard]] int32_t ServerHeroPickState() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nServerHeroPickState, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nServerGameState (server)
  // Since: —
  [[nodiscard]] int32_t ServerGameState() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nServerGameState, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bCreepSpawningEnabled (server)
  // Since: —
  [[nodiscard]] bool CreepsEnabled() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bCreepSpawningEnabled, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsInCinematicMode (server)
  // Since: —
  [[nodiscard]] bool InCinematicMode() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bIsInCinematicMode, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bFreeCourierMode (server)
  // Since: —
  [[nodiscard]] bool FreeCourierMode() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bFreeCourierMode, false);
  }

  // ---- Pause state (C_DOTAGameRules schema reads; 0/false when dead) ----
  // m_bGamePaused is the networked pause flag; Paused() above is the ABI
  // clock view. Pausing/UnpausingPlayerId are PlayerID_t wire ints.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bGamePaused (server)
  // Since: —
  [[nodiscard]] bool GamePausedFlag() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bGamePaused, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_pausingPlayerId (server)
  // Since: —
  [[nodiscard]] int32_t PausingPlayerId() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_pausingPlayerId, -1);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_unpausingPlayerId (server)
  // Since: —
  [[nodiscard]] int32_t UnpausingPlayerId() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_unpausingPlayerId, -1);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<int32_t>
  PausesRemaining(uint32_t player_id) const noexcept {
    return ArrayAt<schema::FieldArrayId::m_nPausesRemaining>(player_id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<float>
  LastPauseTime(uint32_t player_id) const noexcept {
    return ArrayAt<schema::FieldArrayId::m_nLastPauseTime>(player_id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] size_t
  PausesRemainingInto(std::span<int32_t> out) const noexcept {
    return ReadArrayInto<schema::FieldArrayId::m_nPausesRemaining>(out);
  }

  // ---- Draft state (typed engine enums, raw int fallback) ----
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t HeroPickStateRaw() const noexcept {
    return HeroPickState();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] schema_enum::server::DOTA_HeroPickState
  HeroPickPhase() const noexcept {
    return static_cast<schema_enum::server::DOTA_HeroPickState>(
        HeroPickState());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flHeroPickStateTransitionTime (server)
  // Since: —
  [[nodiscard]] float HeroPickStateTransitionTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_flHeroPickStateTransitionTime,
                            0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nAllDraftPhase (server)
  // Since: —
  [[nodiscard]] int32_t AllDraftPhase() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nAllDraftPhase, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bAllDraftRadiantFirst (server)
  // Since: —
  [[nodiscard]] bool AllDraftRadiantFirst() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bAllDraftRadiantFirst, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nAbilityDraftPhase (server)
  // Since: —
  [[nodiscard]] int32_t AbilityDraftPhase() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nAbilityDraftPhase, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nAbilityDraftRoundNumber (server)
  // Since: —
  [[nodiscard]] int32_t AbilityDraftRound() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nAbilityDraftRoundNumber, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nAbilityDraftAdvanceSteps (server)
  // Since: —
  [[nodiscard]] int32_t AbilityDraftAdvanceSteps() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nAbilityDraftAdvanceSteps, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nAbilityDraftPlayerTracker (server)
  // Since: —
  [[nodiscard]] int32_t AbilityDraftPlayerTracker() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nAbilityDraftPlayerTracker, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bAbilityDraftCurrentPlayerHasPicked (server)
  // Since: —
  [[nodiscard]] bool AbilityDraftCurrentPlayerPicked() const noexcept {
    return ReadField<bool>(
        schema::FieldId::m_bAbilityDraftCurrentPlayerHasPicked, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsPlayerDraft (server)
  // Since: —
  [[nodiscard]] bool IsPlayerDraft() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bIsPlayerDraft, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_ePlayerDraftState (server)
  // Since: —
  [[nodiscard]] schema_enum::server::DOTA_PlayerDraftState
  PlayerDraftPhase() const noexcept {
    return static_cast<schema_enum::server::DOTA_PlayerDraftState>(
        ReadField<int32_t>(schema::FieldId::m_ePlayerDraftState, 0));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nPlayerDraftPick (server)
  // Since: —
  [[nodiscard]] int32_t PlayerDraftPick() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nPlayerDraftPick, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nPlayerDraftActiveTeam (server)
  // Since: —
  [[nodiscard]] int32_t PlayerDraftActiveTeam() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nPlayerDraftActiveTeam, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_fPlayerDraftChooseTime (server)
  // Since: —
  [[nodiscard]] float PlayerDraftChooseTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_fPlayerDraftChooseTime, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<float>
  PlayerDraftTimeBank(uint32_t team_index) const noexcept {
    return ArrayAt<schema::FieldArrayId::m_flPlayerDraftTimeBank>(team_index);
  }

  // ---- Match vote (typed decode, no live schema backing) ----
  // The schema dump exposes no C_DOTAGamerules vote fields and no vote
  // game event (only DotaPauseEvent and DotaGameStateChange), so there is
  // no Schema_ReadField backing. This maps a caller-supplied match-vote
  // payload integer onto the generated DOTAMatchVote domain enum;
  // unknown values collapse to INVALID.
  // NOTE: intentionally self-contained (mirrors
  // dota::GameRules::DecodeMatchVote in query.hpp) so this header stays
  // standalone and never depends on include order via the umbrella header.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static schema_enum::server::DOTAMatchVote
  DecodeMatchVote(int32_t raw_vote) noexcept {
    using Vote = schema_enum::server::DOTAMatchVote;
    if (raw_vote == static_cast<int32_t>(Vote::DOTAMatchVote_POSITIVE))
      return Vote::DOTAMatchVote_POSITIVE;
    if (raw_vote == static_cast<int32_t>(Vote::DOTAMatchVote_NEGATIVE))
      return Vote::DOTAMatchVote_NEGATIVE;
    return Vote::DOTAMatchVote_INVALID;
  }
};

static_assert(std::is_trivially_copyable_v<CGameRules>,
              "CGameRules must be trivially copyable (COFF-safe)");

// ---------------------------------------------------------------------------
// C_DOTA_PlayerResource
// ---------------------------------------------------------------------------
class CPlayerResource : public CObject {
public:
  using CObject::CObject;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static Handle Resolve() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetSingleton)
               ? detail::g_Api->GameRules_GetSingleton(
                     SingletonId::PlayerResource)
               : Handle{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static CPlayerResource Get() noexcept {
    return CPlayerResource(Resolve());
  }

  [[nodiscard]] constexpr explicit operator bool() const noexcept {
    return h_.IsValid();
  }

  // Player economy/identity comes from the host ABI (Player_*), which reads
  // the live PlayerResource. Works even if the raw singleton handle is stale.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CPlayer Player(int32_t player_id) const noexcept {
    return Players::ById(player_id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CPlayer LocalPlayer() const noexcept {
    return Players::Local();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] size_t PlayersInto(std::span<CPlayer> out) const noexcept {
    return Players::AllInto(out);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] uint32_t PlayerCount() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Player_GetAllEconomies)
      return 0u;
    PlayerEconomyAbi economies[kPlayerSlotCount]{};
    const size_t n =
        detail::g_Api->Player_GetAllEconomies(economies, kPlayerSlotCount);
    return n > kPlayerSlotCount ? kPlayerSlotCount : static_cast<uint32_t>(n);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] Handle Hero(int32_t player_id) const noexcept {
    return Players::ById(player_id).Abi().hero;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t LocalPlayerID() const noexcept {
    return (detail::g_Api && detail::g_Api->Player_GetLocalID)
               ? detail::g_Api->Player_GetLocalID()
               : -1;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] PlayerResourceStatsAbi Stats(int32_t player_id) const noexcept {
    PlayerResourceStatsAbi out{};
    if (detail::g_Api && detail::g_Api->Player_GetResourceStats)
      detail::g_Api->Player_GetResourceStats(player_id, &out);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] PlayerResourceSummaryAbi Summary() const noexcept {
    PlayerResourceSummaryAbi out{};
    if (detail::g_Api && detail::g_Api->Player_GetResourceSummary)
      detail::g_Api->Player_GetResourceSummary(&out);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t NumPlayers() const noexcept {
    return Summary().total_players;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t NumTeamPlayers() const noexcept {
    return Summary().team_players;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool HaveAllPlayersJoined() const noexcept {
    const auto summary = Summary();
    return summary.valid && summary.all_joined;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t
  GetPlayerCountForTeam(Enum::TeamNum team) const noexcept {
    if (team == Enum::TeamNum::None)
      return 0;
    CPlayer buf[kPlayerSlotCount]{};
    const size_t n =
        Players::AllInto(std::span<CPlayer>(buf, kPlayerSlotCount));
    int32_t count = 0;
    for (size_t i = 0; i < n; ++i)
      count += buf[i].IsTeamPlayer() && buf[i].Team() == team ? 1 : 0;
    return count;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool IsValidTeamPlayerID(int32_t player_id) const noexcept {
    return Players::ById(player_id).IsTeamPlayer();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t GetNthPlayerIDOnTeam(Enum::TeamNum team,
                                             int32_t nth) const noexcept {
    if (team == Enum::TeamNum::None || nth < 0)
      return -1;
    CPlayer buf[kPlayerSlotCount]{};
    const size_t n =
        Players::AllInto(std::span<CPlayer>(buf, kPlayerSlotCount));
    for (size_t i = 0; i < n; ++i) {
      if (buf[i].Team() == team && buf[i].TeamSlot() == nth)
        return buf[i].PlayerID();
    }
    return -1;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] bool IsHeroSelected(std::string_view hero_name) const noexcept {
    return WhoSelectedHero(hero_name) >= 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t
  WhoSelectedHero(std::string_view hero_name) const noexcept {
    if (hero_name.empty())
      return -1;
    const int32_t wanted = static_cast<int32_t>(Hash(hero_name));
    CPlayer buf[kPlayerSlotCount]{};
    const size_t n =
        Players::AllInto(std::span<CPlayer>(buf, kPlayerSlotCount));
    for (size_t i = 0; i < n; ++i) {
      if (buf[i].SelectedHeroID() == wanted)
        return buf[i].PlayerID();
    }
    return -1;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] int32_t
  GetNumCouriersForTeam(Enum::TeamNum team) const noexcept {
    if (team == Enum::TeamNum::None)
      return 0;
    CCourier buf[32]{};
    const size_t n = Couriers::AllInto(std::span<CCourier>(buf, 32));
    int32_t count = 0;
    for (size_t i = 0; i < n; ++i)
      count += buf[i] && buf[i].Team() == team ? 1 : 0;
    return count;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CCourier GetNthCourierForTeam(Enum::TeamNum team,
                                              int32_t nth) const noexcept {
    if (team == Enum::TeamNum::None || nth < 0)
      return {};
    CCourier buf[32]{};
    const size_t n = Couriers::AllInto(std::span<CCourier>(buf, 32));
    int32_t seen = 0;
    for (size_t i = 0; i < n; ++i) {
      if (!buf[i] || buf[i].Team() != team)
        continue;
      if (seen++ == nth)
        return buf[i];
    }
    return {};
  }

  // Typed per-player arrays (generated FieldArrayId, no magic stride/count).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<bool>
  SwapWillingness(uint32_t player_id) const noexcept {
    return ArrayAt<schema::FieldArrayId::m_bSwapWillingness>(player_id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] fn::Option<uintptr_t>
  NameSymbol(uint32_t player_id) const noexcept {
    return ArrayAt<schema::FieldArrayId::m_iszName>(player_id);
  }

  // Schema-backed broadcast/event counters.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nPrimaryEventIndex (server)
  // Since: —
  [[nodiscard]] int32_t PrimaryEventIndex() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nPrimaryEventIndex, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nInventoryUpdated (server)
  // Since: —
  [[nodiscard]] int32_t InventoryUpdated() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nInventoryUpdated, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nEventPlayerInfo (server)
  // Since: —
  [[nodiscard]] int32_t EventPlayerInfo() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nEventPlayerInfo, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nEventNPCReplaced (server)
  // Since: —
  [[nodiscard]] int32_t EventNpcReplaced() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nEventNPCReplaced, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bWasDataUpdateCreated (server)
  // Since: —
  [[nodiscard]] bool WasDataUpdateCreated() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bWasDataUpdateCreated, false);
  }
};

static_assert(std::is_trivially_copyable_v<CPlayerResource>,
              "CPlayerResource must be trivially copyable (COFF-safe)");

// ---------------------------------------------------------------------------
// C_DOTAPlayerController
// ---------------------------------------------------------------------------
class CPlayerController : public CObject {
public:
  using CObject::CObject;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static Handle Resolve() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetSingleton)
               ? detail::g_Api->GameRules_GetSingleton(
                     SingletonId::LocalPlayerController)
               : Handle{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] static CPlayerController Local() noexcept {
    return CPlayerController(Resolve());
  }

  [[nodiscard]] constexpr explicit operator bool() const noexcept {
    return h_.IsValid();
  }

  // m_nPlayerID is a 4-byte engine PlayerID_t blob; -1 when unavailable.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nPlayerID (server)
  // Since: —
  [[nodiscard]] int32_t PlayerID() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nPlayerID, -1);
  }

  // m_hAssignedHero is a 4-byte CHandle; convert through dota::CHandle.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAssignedHero (server)
  // Since: —
  [[nodiscard]] Handle AssignedHero() const noexcept {
    return ReadField<CHandle>(schema::FieldId::m_hAssignedHero, CHandle{})
        .to_handle();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[nodiscard]] CHero AssignedHeroEntity() const noexcept {
    return CHero(AssignedHero());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bHeroAssigned (server)
  // Since: —
  [[nodiscard]] bool HeroAssigned() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bHeroAssigned, false);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iMinimapMove (server)
  // Since: —
  [[nodiscard]] int32_t MinimapMove() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_iMinimapMove, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flCenterTime (server)
  // Since: —
  [[nodiscard]] float CenterTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_flCenterTime, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bAutoPurchaseItems (server)
  // Since: —
  [[nodiscard]] bool AutoPurchaseItems() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bAutoPurchaseItems, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nSelectedControlGroup (server)
  // Since: —
  [[nodiscard]] int32_t SelectedControlGroup() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nSelectedControlGroup, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iActions (server)
  // Since: —
  [[nodiscard]] int32_t Actions() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_iActions, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flPingAllowance (server)
  // Since: —
  [[nodiscard]] float PingAllowance() const noexcept {
    return ReadField<float>(schema::FieldId::m_flPingAllowance, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flLastPingTime (server)
  // Since: —
  [[nodiscard]] float LastPingTime() const noexcept {
    return ReadField<float>(schema::FieldId::m_flLastPingTime, 0.0f);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bTeleportRequiresHalt (server)
  // Since: —
  [[nodiscard]] bool TeleportRequiresHalt() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bTeleportRequiresHalt, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bChannelRequiresHalt (server)
  // Since: —
  [[nodiscard]] bool ChannelRequiresHalt() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bChannelRequiresHalt, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bUsingCameraMan (server)
  // Since: —
  [[nodiscard]] bool UsingCameraMan() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bUsingCameraMan, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nWeatherType (server)
  // Since: —
  [[nodiscard]] int32_t WeatherType() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nWeatherType, 0);
  }

  // Local player's currently selected units (ABI Player_GetSelectedUnits,
  // which is local-player scoped and takes no npc handle).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t SelectedUnitsInto(std::span<CNPC> out) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Player_GetSelectedUnits ||
        out.empty())
      return 0;
    Handle raw[kPlayerSlotCount]{};
    size_t n = detail::g_Api->Player_GetSelectedUnits(raw, kPlayerSlotCount);
    if (n > kPlayerSlotCount)
      n = kPlayerSlotCount;
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = CNPC(raw[i]);
    return n;
  }
};

static_assert(std::is_trivially_copyable_v<CPlayerController>,
              "CPlayerController must be trivially copyable (COFF-safe)");

// CNPC inventory facade (declared in dota/entities.hpp).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CInventory CNPC::Inventory() const noexcept { return CInventory(h_); }

} // namespace dota
