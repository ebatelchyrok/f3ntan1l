#pragma once

// Typed game-event facade over GameEventExAbi.
//
//   GameEventView view(&ex);
//   view.Id();                 // GameEventId (FNV-1a hash of the event name)
//   view.Entity();             // source entity handle (may be empty)
//   view.Has(GameEventKey::Value);
//   view.Int(GameEventKey::Value);        // int-like slots (Bool/Byte/Short/
//                                        // Long/Player/UInt64/String-hash)
//   view.Float(GameEventKey::Gametime);   // Float slots only
//   view.StringHash(GameEventKey::Hero);  // String slots: Hash32, never a ptr
//   view.TypeOf(GameEventKey::Value);     // spec type for this event+key
//
//   events::CopyRecent(span);              // newest Ex events, caller buffer
//   events::FindRecent(id, &out);          // newest Ex event with id
//   events::ForEachRecent([&](GameEventView v) { ... });
//   events::MakeInt(key, v);              // one payload slot (typed)
//   events::Fire(id, entity, slots);       // post to the host queue
// Typed per-event builders live in dota/generated/game_event_fire.gen.hpp:
//   fire::DotaPlayerKill::Fire({.VictimUserid = fn::Option<int64_t>{7}});
//   events::Listen(cursor, visitor);       // NEW events since cursor (advances
//                                         // it); per-subscriber cursor, no
//                                         // dupes, no TLS/statics
//   events::Listen(id, cursor, visitor);   // Listen filtered by event id
//
// Compile-time checked access for a known event/key pair:
//
//   using K = dota::events::BoundGameEventKey<GameEventId::DotaCombatlog,
//                                             GameEventKey::Value>;
//   static_assert(K::kType == GameEventKeyType::Short);
//   events::GetInt<GameEventId::DotaCombatlog, GameEventKey::Value>(view);
//
// No TLS, no statics, no allocations: traversal buffers are caller-owned.
// String payloads are Hash32 by ABI design; resolve display names via
// GameLocalizer, never by storing pointers.

#include "dota/entities.hpp"
#include "dota/generated/game_event_payloads.gen.hpp"
#include "dota/event_semantics.hpp"
#include "dota/generated/game_events.gen.hpp"
#include "fn/fn.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::events {

using game_events::FindGameEventKey;
using game_events::GameEventId;
using game_events::GameEventKey;
using game_events::GameEventKeyName;
using game_events::GameEventKeySpec;
using game_events::GameEventKeyType;
using game_events::GameEventName;

// Read-only view over one ABI payload. The view never owns memory.
class GameEventView {
public:
  constexpr explicit GameEventView(const GameEventExAbi *ev) noexcept
      : ev_(ev) {}

  constexpr GameEventId Id() const noexcept {
    return static_cast<GameEventId>(ev_ ? ev_->name : 0u);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Entity() const noexcept {
    return ev_ ? ev_->entity : Handle{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint8_t Count() const noexcept {
    if (!ev_)
      return 0;
    return ev_->value_count <= kMaxGameEventValues ? ev_->value_count
                                                   : kMaxGameEventValues;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return Count() == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const GameEventExAbi *Raw() const noexcept { return ev_; }

  // Typed payload view for this event, e.g.
  // view.As<payload::DotaPlayerKill::View>().VictimUserid().
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename PayloadView> PayloadView As() const noexcept {
    return PayloadView::From(ev_);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Has(GameEventKey key) const noexcept {
    return FindSlot(key) != nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<int64_t> Int(GameEventKey key) const noexcept {
    static constexpr uint8_t kFloat =
        static_cast<uint8_t>(GameEventKeyType::Float);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type == kFloat)
      return fn::Option<int64_t>{};
    return fn::Option<int64_t>{slot->i};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<float> Float(GameEventKey key) const noexcept {
    static constexpr uint8_t kFloat =
        static_cast<uint8_t>(GameEventKeyType::Float);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type != kFloat)
      return fn::Option<float>{};
    return fn::Option<float>{slot->f};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Hash32> StringHash(GameEventKey key) const noexcept {
    static constexpr uint8_t kString =
        static_cast<uint8_t>(GameEventKeyType::String);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type != kString)
      return fn::Option<Hash32>{};
    return fn::Option<Hash32>{static_cast<Hash32>(slot->i)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<GameEventKeyType> TypeOf(GameEventKey key) const noexcept {
    if (!ev_)
      return fn::Option<GameEventKeyType>{};
    const GameEventKeySpec *spec = FindGameEventKey(Id(), key);
    if (!spec)
      return fn::Option<GameEventKeyType>{};
    return fn::Option<GameEventKeyType>{spec->type};
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
  constexpr const GameEventValueAbi *FindSlot(GameEventKey key) const noexcept {
    if (!ev_)
      return nullptr;
    const uint32_t want = static_cast<uint32_t>(key);
    const uint8_t n = Count();
    for (uint8_t k = 0; k < n; ++k) {
      if (ev_->values[k].key_hash == want)
        return &ev_->values[k];
    }
    return nullptr;
  }

  const GameEventExAbi *ev_ = nullptr;
};

// Binds one event/key pair at compile time. Fails the build when the key is
// not part of the event, so a VPK/gameevents drift surfaces at compile time
// instead of silently reading an absent slot at runtime.
template <GameEventId E, GameEventKey K> struct BoundGameEventKey {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr const GameEventKeySpec *kSpec = FindGameEventKey(E, K);
  static_assert(kSpec != nullptr,
                "dota::events: key is not part of this game event");
  static constexpr GameEventKeyType kType = kSpec->type;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <GameEventId E, GameEventKey K>
fn::Option<int64_t> GetInt(GameEventView view) noexcept {
  static_assert(BoundGameEventKey<E, K>::kType != GameEventKeyType::Float,
                "dota::events::GetInt: Float slot, use GetFloat");
  return view.Int(K);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <GameEventId E, GameEventKey K>
fn::Option<float> GetFloat(GameEventView view) noexcept {
  static_assert(BoundGameEventKey<E, K>::kType == GameEventKeyType::Float,
                "dota::events::GetFloat: not a Float slot");
  return view.Float(K);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <GameEventId E, GameEventKey K>
fn::Option<Hash32> GetStringHash(GameEventView view) noexcept {
  static_assert(BoundGameEventKey<E, K>::kType == GameEventKeyType::String,
                "dota::events::GetStringHash: not a String slot");
  return view.StringHash(K);
}

// Typed payload view over a GameEventView, e.g.
// events::From<payload::DotaPlayerKill::View>(view).VictimUserid().
// Equivalent to view.As<...>(); the payload View validates the event id via
// Valid() and yields None for absent keys.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename PayloadView> PayloadView From(GameEventView view) noexcept {
  return PayloadView::From(view.Raw());
}

// Copies the newest Ex events into the caller buffer (newest last). Returns
// the number of entries written; never touches TLS or statics.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CopyRecent(std::span<GameEventExAbi> out) noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Events_CopyGameEx || out.empty())
    return 0;
  return ::dota::detail::g_Api->Events_CopyGameEx(out.data(), out.size());
}

// Newest Ex event with this id (scans newest-first). Returns false when no
// buffered event matches; `*out` is untouched on failure.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool FindRecent(GameEventId event, GameEventExAbi *out) noexcept {
  if (out == nullptr)
    return false;
  GameEventExAbi buf[kGameEventExRingCap]{};
  const size_t n = CopyRecent(std::span<GameEventExAbi>(buf));
  const uint32_t want = static_cast<uint32_t>(event);
  for (size_t i = n; i-- > 0;) {
    if (buf[i].name == want) {
      *out = buf[i];
      return true;
    }
  }
  return false;
}

// Visits buffered Ex events oldest-first through a caller-local snapshot.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ForEachRecent(const fn::Fn<void(GameEventView)> &visitor) noexcept {
  if (!visitor)
    return;
  GameEventExAbi buf[kGameEventExRingCap]{};
  const size_t n = CopyRecent(std::span<GameEventExAbi>(buf));
  for (size_t i = 0; i < n; ++i)
    visitor(GameEventView(&buf[i]));
}

// ---- Fire path (host Events_PostGameEx) ----
//
// Value constructors encode one GameEventValueAbi slot. String carries the
// FNV-1a Hash32 in `i` (never a pointer); Bool/Byte/Short/Long/Player go in
// `i`; Float goes in `f`; UInt64 is transported as int64. Key codes come
// from the generated GameEventKey enum (hashes, same as the read path).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeValue(GameEventKey key, int64_t v,
                                   GameEventKeyType type) noexcept {
  GameEventValueAbi slot{};
  slot.key_hash = static_cast<uint32_t>(key);
  slot.type = static_cast<uint8_t>(type);
  slot.i = v;
  return slot;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeInt(GameEventKey key, int32_t v) noexcept {
  return MakeValue(key, v, GameEventKeyType::Long);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeBool(GameEventKey key, bool v) noexcept {
  return MakeValue(key, v ? 1 : 0, GameEventKeyType::Bool);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeFloat(GameEventKey key, float v) noexcept {
  GameEventValueAbi slot{};
  slot.key_hash = static_cast<uint32_t>(key);
  slot.type = static_cast<uint8_t>(GameEventKeyType::Float);
  slot.f = v;
  return slot;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeStringHash(GameEventKey key, Hash32 v) noexcept {
  return MakeValue(key, static_cast<int64_t>(v), GameEventKeyType::String);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakePlayer(GameEventKey key, int32_t player_id) noexcept {
  return MakeValue(key, player_id, GameEventKeyType::Player);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline GameEventValueAbi MakeUInt64(GameEventKey key, uint64_t v) noexcept {
  return MakeValue(key, static_cast<int64_t>(v), GameEventKeyType::UInt64);
}

// Posts one event to the host queue. Returns false when the bridge is
// absent or the payload exceeds kMaxGameEventValues; never touches TLS.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Fire(GameEventId id, CEntity entity,
                 std::span<const GameEventValueAbi> values) noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Events_PostGameEx)
    return false;
  if (values.size() > kMaxGameEventValues)
    return false;
  GameEventExAbi ev{};
  ev.name = static_cast<Hash32>(id);
  ev.entity = entity.Id();
  ev.value_count = static_cast<uint8_t>(values.size());
  for (size_t i = 0; i < values.size(); ++i)
    ev.values[i] = values[i];
  ::dota::detail::g_Api->Events_PostGameEx(&ev);
  return true;
}

// Convenience: fire a bare event with no entity or payload.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Fire(GameEventId id) noexcept {
  return Fire(id, CEntity{}, {});
}

// ---- Listen path (host Events_CopyGameExSince) ----
//
// Cursor subscriptions: the caller owns a uint64_t cursor (start 0); each
// call delivers only events pushed after the cursor, oldest-first, and
// advances it. Two listeners need two cursors: per-subscriber state, so one
// subscriber never starves another (unlike a destructive drain). Never
// repeats an event; events evicted from the host ring before the call are
// skipped (the cursor jumps forward). No TLS, no statics, no allocation:
// the traversal buffer is caller-owned (here: a stack snapshot).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ListenSince(std::span<GameEventExAbi> out,
                          uint64_t &cursor) noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Events_CopyGameExSince || out.empty())
    return 0;
  return ::dota::detail::g_Api->Events_CopyGameExSince(out.data(), out.size(),
                                              &cursor);
}

// Visits events newer than cursor oldest-first through a caller-local
// snapshot; advances cursor past everything delivered.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Listen(uint64_t &cursor,
                   const fn::Fn<void(GameEventView)> &visitor) noexcept {
  if (!visitor)
    return;
  GameEventExAbi buf[kGameEventExRingCap]{};
  const size_t n = ListenSince(std::span<GameEventExAbi>(buf), cursor);
  for (size_t i = 0; i < n; ++i)
    visitor(GameEventView(&buf[i]));
}

// Listen filtered by event id. The cursor still advances past ALL buffered
// events (including other ids), so a filtered listener never re-sees
// skipped events on the next call.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Listen(GameEventId event, uint64_t &cursor,
                   const fn::Fn<void(GameEventView)> &visitor) noexcept {
  if (!visitor)
    return;
  const uint32_t want = static_cast<uint32_t>(event);
  Listen(cursor, [&](GameEventView v) {
    if (v.Id() == static_cast<GameEventId>(want))
      visitor(v);
  });
}

// Subscribe by payload View type (SAM-62 §2.3, event template), e.g.
// ListenAs<payload::DotaPlayerKill::View>: the same View form that
// GameEventView::As and events::From accept. The id filter is the View's own
// Valid() check, so a renamed/removed event fails at compile time instead
// of silently matching nothing. Low-level equivalent: Listen(cursor,
// visitor) with a manual Valid() gate.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename PayloadView>
inline void ListenAs(uint64_t &cursor,
                     const fn::Fn<void(PayloadView)> &visitor) noexcept {
  if (!visitor)
    return;
  Listen(cursor, [&](GameEventView v) {
    const auto view = PayloadView::From(v.Raw());
    if (view.Valid())
      visitor(view);
  });
}

} // namespace dota::events
