#pragma once

// SAM-139: typed game-event semantics over GameEventExAbi.
//
// CUE dictionary: tools/codegen-cue/canonical_event_fields.cue (suffix/name
// rules with priority, explicit exceptions, per-event semantic records).
// This header implements EventOf<Derived, GameEventId> and thin types for
// the curated events; unlisted events keep the raw payload::X::View until
// the codegen-rs event emitter port (SAM-62 open work) applies the rules
// to all 276 events.
//
// No new ABI: Entity_FromIndex / Player_GetEconomy / Log_Write already
// exist in DOTA_SDK_API_TABLE. Direct and COFF: inline only, no macros,
// no strings but static log literals, no exceptions, no RTTI, no STL.
// Event types are trivially copyable value types (one raw pointer).

#include "dota/entities.hpp"
#include "dota/player_economy.hpp"
#include "dota/units.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "dota/generated/game_events.gen.hpp"
#include "dota/generated/game_event_payloads.gen.hpp"
#include "fn/option.hpp"

#include <cstdint>
#include <type_traits>

namespace dota::events {

namespace detail {

// Entity index carried as Long slot -> CNPC (invalid handle when the host
// knows nothing at that index; never null, never throws).
inline CNPC NpcFromEntindex(int64_t entindex) noexcept {
  if (detail::g_Api == nullptr || detail::g_Api->Entity_FromIndex == nullptr)
    return {};
  if (entindex < 0 || entindex >= 0x8000)
    return {};
  return CNPC{
      detail::g_Api->Entity_FromIndex(static_cast<int32_t>(entindex))};
}

inline CEntity EntityFromEntindex(int64_t entindex) noexcept {
  if (detail::g_Api == nullptr || detail::g_Api->Entity_FromIndex == nullptr)
    return {};
  if (entindex < 0 || entindex >= 0x8000)
    return {};
  return CEntity{
      detail::g_Api->Entity_FromIndex(static_cast<int32_t>(entindex))};
}

// Player id carried as Short/Player slot -> CPlayer (invalid when the host
// has no economy record; never null, never throws).
inline CPlayer PlayerFromId(int64_t player_id) noexcept {
  if (detail::g_Api == nullptr || detail::g_Api->Player_GetEconomy == nullptr)
    return {};
  if (player_id < 0 || player_id > 64)
    return {};
  PlayerEconomyAbi econ{};
  if (!detail::g_Api->Player_GetEconomy(static_cast<int32_t>(player_id),
                                        &econ))
    return {};
  return CPlayer{econ};
}

inline fn::Option<CNPC> OptionalNpc(const GameEventExAbi *ev,
                                    game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot)
    return {};
  return fn::Option<CNPC>{NpcFromEntindex(slot.Value())};
}

inline fn::Option<CEntity> OptionalEntity(
    const GameEventExAbi *ev, game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot)
    return {};
  return fn::Option<CEntity>{EntityFromEntindex(slot.Value())};
}

// Required slot absent on the wire: default value plus one host-trace line
// (Log_Write already exists; static literal, no game strings). The path is
// unreachable for well-formed game events.
inline CNPC RequiredNpc(const GameEventExAbi *ev,
                        game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    Log::Warn("typed event is missing a required entity field");
    return {};
  }
  return NpcFromEntindex(slot.Value());
}

inline CPlayer RequiredPlayer(const GameEventExAbi *ev,
                              game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    Log::Warn("typed event is missing a required player field");
    return {};
  }
  return PlayerFromId(slot.Value());
}

inline Damage RequiredDamage(const GameEventExAbi *ev,
                             game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadFloat(ev, key);
  if (!slot) {
    Log::Warn("typed event is missing a required damage field");
    return {};
  }
  return Damage{slot.Value()};
}

inline DamageFlags RequiredFlags(const GameEventExAbi *ev,
                                 game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    Log::Warn("typed event is missing a required flags field");
    return DamageFlags::None;
  }
  return static_cast<DamageFlags>(static_cast<int32_t>(slot.Value()));
}

inline ItemId RequiredItem(const GameEventExAbi *ev,
                           game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadString(ev, key);
  if (!slot) {
    Log::Warn("typed event is missing a required item field");
    return {};
  }
  return static_cast<ItemId>(slot.Value());
}

}  // namespace detail

// Common base for typed events (docs/codegen_v4.md §3.5): Valid/Entity/Raw
// plus From, so events::From<T>, GameEventView::As<T> and ListenAs<T> accept
// every derived type with no extra wiring. One raw pointer, like View.
template <typename Derived, game_events::GameEventId kId> struct EventOf {
  const GameEventExAbi *raw_ = nullptr;

  constexpr EventOf() noexcept = default;
  constexpr explicit EventOf(const GameEventExAbi *raw) noexcept
      : raw_(raw) {}

  static constexpr Derived From(const GameEventExAbi *raw) noexcept {
    return Derived{raw};
  }

  constexpr bool Valid() const noexcept {
    return raw_ != nullptr && raw_->name == static_cast<uint32_t>(kId);
  }
  constexpr Handle Entity() const noexcept {
    return raw_ != nullptr ? raw_->entity : Handle{};
  }
  constexpr const GameEventExAbi *Raw() const noexcept { return raw_; }
};

// entity_hurt: the damage instance the game just applied.
struct EntityHurt
    : EventOf<EntityHurt, game_events::GameEventId::EntityHurt> {
  using EventOf<EntityHurt,
                game_events::GameEventId::EntityHurt>::EventOf;

  /// Victim. Raw key `entindex_killed`. Always present.
  CNPC Victim() const noexcept {
    return detail::RequiredNpc(raw_, game_events::GameEventKey::EntindexKilled);
  }
  /// Attacker. Raw key `entindex_attacker`. Empty for world damage.
  fn::Option<CNPC> Attacker() const noexcept {
    return detail::OptionalNpc(raw_,
                               game_events::GameEventKey::EntindexAttacker);
  }
  /// Inflictor ability/item entity. Raw key `entindex_inflictor`.
  /// Empty for plain attacks.
  fn::Option<CEntity> Inflictor() const noexcept {
    return detail::OptionalEntity(raw_,
                                  game_events::GameEventKey::EntindexInflictor);
  }
  /// Damage dealt. Raw key `damage`. Always present.
  Damage Amount() const noexcept {
    return detail::RequiredDamage(raw_, game_events::GameEventKey::Damage);
  }
  /// Damage flags. Raw key `damagebits`. Always present.
  DamageFlags Flags() const noexcept {
    return detail::RequiredFlags(raw_, game_events::GameEventKey::Damagebits);
  }
};

static_assert(std::is_trivially_copyable_v<EntityHurt>);

// last_hit: a unit died to a player-credited hit.
struct LastHit : EventOf<LastHit, game_events::GameEventId::LastHit> {
  using EventOf<LastHit, game_events::GameEventId::LastHit>::EventOf;

  /// Dead unit. Raw key `EntKilled`. Always present.
  CNPC Victim() const noexcept {
    return detail::RequiredNpc(raw_, game_events::GameEventKey::EntKilled);
  }
  /// Credited player. Raw key `PlayerID`. Always present.
  CPlayer Killer() const noexcept {
    return detail::RequiredPlayer(raw_, game_events::GameEventKey::PlayerID);
  }
  /// Raw key `TowerKill`. Set only on tower-credited kills.
  fn::Option<bool> TowerKill() const noexcept {
    return payload::detail::ReadBool(raw_, game_events::GameEventKey::TowerKill);
  }
  /// Raw key `HeroKill`. Set only on hero-credited kills.
  fn::Option<bool> HeroKill() const noexcept {
    return payload::detail::ReadBool(raw_, game_events::GameEventKey::HeroKill);
  }
  /// Raw key `FirstBlood`. Set only on first blood.
  fn::Option<bool> FirstBlood() const noexcept {
    return payload::detail::ReadBool(raw_, game_events::GameEventKey::FirstBlood);
  }
};

static_assert(std::is_trivially_copyable_v<LastHit>);

// dota_item_purchased: a player bought an item.
struct DotaItemPurchased
    : EventOf<DotaItemPurchased, game_events::GameEventId::DotaItemPurchased> {
  using EventOf<DotaItemPurchased,
                game_events::GameEventId::DotaItemPurchased>::EventOf;

  /// Bought item. Raw key `itemname` (FNV-1a hash). Always present.
  ItemId Item() const noexcept {
    return detail::RequiredItem(raw_, game_events::GameEventKey::Itemname);
  }
  /// Buying player. Raw key `PlayerID`. Always present.
  CPlayer Buyer() const noexcept {
    return detail::RequiredPlayer(raw_, game_events::GameEventKey::PlayerID);
  }
  /// Price paid. Raw key `itemcost`. Empty for free grants.
  fn::Option<Gold> Cost() const noexcept {
    const auto slot =
        payload::detail::ReadInt(raw_, game_events::GameEventKey::Itemcost);
    if (!slot)
      return {};
    return fn::Option<Gold>{Gold{static_cast<int32_t>(slot.Value())}};
  }
};

static_assert(std::is_trivially_copyable_v<DotaItemPurchased>);

}  // namespace dota::events
