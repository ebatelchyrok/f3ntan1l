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
// Old raw form: compat::{EntityHurtView, LastHitView, DotaItemPurchasedView}
// are [[deprecated]] aliases over payload::X::View for one release.

#include "dota/entities.hpp"
#include "dota/player_economy.hpp"
#include "dota/units.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "dota/generated/game_events.gen.hpp"
#include "dota/generated/game_event_payloads.gen.hpp"
#include "fn/option.hpp"

#include <atomic>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace dota::events {

namespace detail {

// Engine entindex range: valid slots are [0, kMaxEntindex). Matches the
// host Entity_FromIndex guard (host/src/schema_bridge_abi_entities.cpp).
inline constexpr int32_t kMaxEntindex = 0x8000;

// Entity index carried as Long slot -> CNPC (invalid handle when the host
// knows nothing at that index; never null, never throws).
inline CNPC NpcFromEntindex(int64_t entindex) noexcept {
  if (::dota::detail::g_Api == nullptr || ::dota::detail::g_Api->Entity_FromIndex == nullptr)
    return {};
  if (entindex < 0 || entindex >= kMaxEntindex)
    return {};
  return CNPC{
      ::dota::detail::g_Api->Entity_FromIndex(static_cast<int32_t>(entindex))};
}

inline CEntity EntityFromEntindex(int64_t entindex) noexcept {
  if (::dota::detail::g_Api == nullptr || ::dota::detail::g_Api->Entity_FromIndex == nullptr)
    return {};
  if (entindex < 0 || entindex >= kMaxEntindex)
    return {};
  return CEntity{
      ::dota::detail::g_Api->Entity_FromIndex(static_cast<int32_t>(entindex))};
}

// Player id carried as Short/Player slot -> CPlayer (invalid when the host
// has no economy record; never null, never throws). Valid slots are 0..63.
inline constexpr int32_t kMaxPlayerSlot = 64;

inline CPlayer PlayerFromId(int64_t player_id) noexcept {
  if (::dota::detail::g_Api == nullptr || ::dota::detail::g_Api->Player_GetEconomy == nullptr)
    return {};
  if (player_id < 0 || player_id >= kMaxPlayerSlot)
    return {};
  PlayerEconomyAbi econ{};
  if (!::dota::detail::g_Api->Player_GetEconomy(static_cast<int32_t>(player_id),
                                        &econ))
    return {};
  return CPlayer{econ};
}

// Absent key means absent entity; a stale index (host knows nothing there)
// also yields an empty Option, never a handle that fails IsValid.
inline fn::Option<CNPC> OptionalNpc(const GameEventExAbi *ev,
                                    game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot)
    return {};
  const CNPC npc = NpcFromEntindex(slot.Value());
  if (!npc)
    return {};
  return fn::Option<CNPC>{npc};
}

inline fn::Option<CEntity> OptionalEntity(
    const GameEventExAbi *ev, game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot)
    return {};
  const CEntity ent = EntityFromEntindex(slot.Value());
  if (!ent)
    return {};
  return fn::Option<CEntity>{ent};
}

// Missing-required counter: the task requires a default value plus a counter
// in the host trace when a required slot is absent. One shared relaxed
// counter formatted into a stack buffer; no CRT, no exceptions, no new ABI
// (Log_Write already exists; static literals, no game strings). The path is
// unreachable for well-formed game events.
inline void NoteMissingRequired(const char *kind) noexcept {
  static std::atomic<uint64_t> s_missing{0};
  const uint64_t n = s_missing.fetch_add(1, std::memory_order_relaxed) + 1;
  char buf[96]{};
  size_t len = 0;
  auto put = [&](const char *s) noexcept {
    for (; *s != '\0' && len + 1 < sizeof(buf); ++s)
      buf[len++] = *s;
  };
  put("typed event is missing a required ");
  put(kind);
  put(" field #");
  char digits[20]{};
  size_t nd = 0;
  uint64_t v = n;
  do {
    digits[nd++] = static_cast<char>('0' + (v % 10u));
    v /= 10u;
  } while (v != 0 && nd < sizeof(digits));
  for (size_t i = nd; i > 0 && len + 1 < sizeof(buf); --i)
    buf[len++] = digits[i - 1];
  Log::Warn(std::string_view{buf, len});
}

// Required slot absent on the wire: default value plus the counted
// host-trace line above.
inline CNPC RequiredNpc(const GameEventExAbi *ev,
                        game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    NoteMissingRequired("entity");
    return {};
  }
  return NpcFromEntindex(slot.Value());
}

inline CPlayer RequiredPlayer(const GameEventExAbi *ev,
                              game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    NoteMissingRequired("player");
    return {};
  }
  return PlayerFromId(slot.Value());
}

inline Damage RequiredDamage(const GameEventExAbi *ev,
                             game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadFloat(ev, key);
  if (!slot) {
    NoteMissingRequired("damage");
    return {};
  }
  return Damage{slot.Value()};
}

inline DamageFlags RequiredFlags(const GameEventExAbi *ev,
                                 game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadInt(ev, key);
  if (!slot) {
    NoteMissingRequired("flags");
    return DamageFlags::None;
  }
  return static_cast<DamageFlags>(static_cast<int32_t>(slot.Value()));
}

inline ItemId RequiredItem(const GameEventExAbi *ev,
                           game_events::GameEventKey key) noexcept {
  const auto slot = payload::detail::ReadString(ev, key);
  if (!slot) {
    NoteMissingRequired("item");
    return {};
  }
  return static_cast<ItemId>(slot.Value());
}

}  // namespace detail

// Common base for typed events (docs/codegen_v4.md §3.5): Valid/Entity/Raw
// plus From, so events::From<T>, GameEventView::As<T> and ListenAs<T> accept
// every derived type with no extra wiring. One raw pointer, like View.
template <typename Derived, game_events::GameEventId kId> struct EventOf {
  // Event id for generic dispatch (dota::On<Ev> keys subscriptions on this;
  // payload Views carry the same member, so both forms satisfy the Ev concept).
  static constexpr game_events::GameEventId kEvent = kId;

  const GameEventExAbi *raw_ = nullptr;

  constexpr EventOf() noexcept = default;
  constexpr explicit EventOf(const GameEventExAbi *raw) noexcept
      : raw_(raw) {}

  static constexpr Derived From(const GameEventExAbi *raw) noexcept {
    return Derived{raw};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Valid() const noexcept {
    return raw_ != nullptr && raw_->name == static_cast<uint32_t>(kId);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Entity() const noexcept {
    return raw_ != nullptr ? raw_->entity : Handle{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const GameEventExAbi *Raw() const noexcept { return raw_; }
};

// entity_hurt: the damage instance the game just applied.
struct EntityHurt
    : EventOf<EntityHurt, game_events::GameEventId::EntityHurt> {
  using EventOf<EntityHurt,
                game_events::GameEventId::EntityHurt>::EventOf;

  /// Victim. Raw key `entindex_killed`. Always present.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Victim() const noexcept {
    return detail::RequiredNpc(raw_, game_events::GameEventKey::EntindexKilled);
  }
  /// Attacker. Raw key `entindex_attacker`. Empty for world damage.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<CNPC> Attacker() const noexcept {
    return detail::OptionalNpc(raw_,
                               game_events::GameEventKey::EntindexAttacker);
  }
  /// Inflictor ability/item entity. Raw key `entindex_inflictor`.
  /// Empty for plain attacks.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<CEntity> Inflictor() const noexcept {
    return detail::OptionalEntity(raw_,
                                  game_events::GameEventKey::EntindexInflictor);
  }
  /// Damage dealt. Raw key `damage`. Always present.
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage Amount() const noexcept {
    return detail::RequiredDamage(raw_, game_events::GameEventKey::Damage);
  }
  /// Damage flags. Raw key `damagebits`. Always present.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  DamageFlags Flags() const noexcept {
    return detail::RequiredFlags(raw_, game_events::GameEventKey::Damagebits);
  }
};

static_assert(std::is_trivially_copyable_v<EntityHurt>);

// last_hit: a unit died to a player-credited hit.
struct LastHit : EventOf<LastHit, game_events::GameEventId::LastHit> {
  using EventOf<LastHit, game_events::GameEventId::LastHit>::EventOf;

  /// Dead unit. Raw key `EntKilled`. Always present.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Victim() const noexcept {
    return detail::RequiredNpc(raw_, game_events::GameEventKey::EntKilled);
  }
  /// Credited player. Raw key `PlayerID`. Always present.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CPlayer Killer() const noexcept {
    return detail::RequiredPlayer(raw_, game_events::GameEventKey::PlayerID);
  }
  /// Raw key `TowerKill`. Set only on tower-credited kills.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<bool> TowerKill() const noexcept {
    return payload::detail::ReadBool(raw_, game_events::GameEventKey::TowerKill);
  }
  /// Raw key `HeroKill`. Set only on hero-credited kills.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<bool> HeroKill() const noexcept {
    return payload::detail::ReadBool(raw_, game_events::GameEventKey::HeroKill);
  }
  /// Raw key `FirstBlood`. Set only on first blood.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ItemId Item() const noexcept {
    return detail::RequiredItem(raw_, game_events::GameEventKey::Itemname);
  }
  /// Buying player. Raw key `PlayerID`. Always present.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CPlayer Buyer() const noexcept {
    return detail::RequiredPlayer(raw_, game_events::GameEventKey::PlayerID);
  }
  /// Price paid. Raw key `itemcost`. Empty for free grants.
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Gold> Cost() const noexcept {
    const auto slot =
        payload::detail::ReadInt(raw_, game_events::GameEventKey::Itemcost);
    if (!slot)
      return {};
    return fn::Option<Gold>{Gold{static_cast<int32_t>(slot.Value())}};
  }
};

static_assert(std::is_trivially_copyable_v<DotaItemPurchased>);

// One-release compat (SAM-139): the old raw form payload::X::View. The
// generated header is frozen (tools/fenv-codegen removed; the codegen-rs
// event emitter port is SAM-62 open work), so it cannot carry attributes —
// the deprecation lives on these aliases, not on the structs. Prefer the
// thin typed events above; the aliases go away with the emitter port.
namespace compat {
// Note: the attribute follows the alias name (not before `using`): that is
// the standard alias-declaration grammar, accepted by MSVC, GCC and Clang.
using EntityHurtView [[deprecated("Use dota::events::EntityHurt")]] =
    payload::EntityHurt::View;
using LastHitView [[deprecated("Use dota::events::LastHit")]] =
    payload::LastHit::View;
using DotaItemPurchasedView [[deprecated("Use dota::events::DotaItemPurchased")]] =
    payload::DotaItemPurchased::View;
}  // namespace compat

}  // namespace dota::events
