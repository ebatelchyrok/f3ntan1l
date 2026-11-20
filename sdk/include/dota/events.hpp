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
#include "dota/generated/game_events.gen.hpp"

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
  constexpr Handle Entity() const noexcept {
    return ev_ ? ev_->entity : Handle{};
  }
  constexpr uint8_t Count() const noexcept {
    if (!ev_)
      return 0;
    return ev_->value_count <= kMaxGameEventValues ? ev_->value_count
                                                   : kMaxGameEventValues;
  }
  constexpr bool Empty() const noexcept { return Count() == 0; }
  constexpr const GameEventExAbi *Raw() const noexcept { return ev_; }

  // Typed payload view for this event, e.g.
  // view.As<payload::DotaPlayerKill::View>().VictimUserid().
  template <typename PayloadView> PayloadView As() const noexcept {
    return PayloadView::From(ev_);
  }

  constexpr bool Has(GameEventKey key) const noexcept {
    return FindSlot(key) != nullptr;
  }

  fn::Option<int64_t> Int(GameEventKey key) const noexcept {
    static constexpr uint8_t kFloat =
        static_cast<uint8_t>(GameEventKeyType::Float);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type == kFloat)
      return fn::Option<int64_t>{};
    return fn::Option<int64_t>{slot->i};
  }

  fn::Option<float> Float(GameEventKey key) const noexcept {
    static constexpr uint8_t kFloat =
        static_cast<uint8_t>(GameEventKeyType::Float);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type != kFloat)
      return fn::Option<float>{};
    return fn::Option<float>{slot->f};
  }

  fn::Option<Hash32> StringHash(GameEventKey key) const noexcept {
    static constexpr uint8_t kString =
        static_cast<uint8_t>(GameEventKeyType::String);
    const GameEventValueAbi *slot = FindSlot(key);
    if (!slot || slot->type != kString)
      return fn::Option<Hash32>{};
    return fn::Option<Hash32>{static_cast<Hash32>(slot->i)};
  }

  fn::Option<GameEventKeyType> TypeOf(GameEventKey key) const noexcept {
    if (!ev_)
      return fn::Option<GameEventKeyType>{};
    const GameEventKeySpec *spec = FindGameEventKey(Id(), key);
    if (!spec)
      return fn::Option<GameEventKeyType>{};
    return fn::Option<GameEventKeyType>{spec->type};
  }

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
  static constexpr const GameEventKeySpec *kSpec = FindGameEventKey(E, K);
  static_assert(kSpec != nullptr,
                "dota::events: key is not part of this game event");
  static constexpr GameEventKeyType kType = kSpec->type;
};

template <GameEventId E, GameEventKey K>
fn::Option<int64_t> GetInt(GameEventView view) noexcept {
  static_assert(BoundGameEventKey<E, K>::kType != GameEventKeyType::Float,
                "dota::events::GetInt: Float slot, use GetFloat");
  return view.Int(K);
}

template <GameEventId E, GameEventKey K>
fn::Option<float> GetFloat(GameEventView view) noexcept {
  static_assert(BoundGameEventKey<E, K>::kType == GameEventKeyType::Float,
                "dota::events::GetFloat: not a Float slot");
  return view.Float(K);
}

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
template <typename PayloadView> PayloadView From(GameEventView view) noexcept {
  return PayloadView::From(view.Raw());
}

// Copies the newest Ex events into the caller buffer (newest last). Returns
// the number of entries written; never touches TLS or statics.
inline size_t CopyRecent(std::span<GameEventExAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyGameEx || out.empty())
    return 0;
  return detail::g_Api->Events_CopyGameEx(out.data(), out.size());
}

// Newest Ex event with this id (scans newest-first). Returns false when no
// buffered event matches; `*out` is untouched on failure.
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
inline void ForEachRecent(const fn::Fn<void(GameEventView)> &visitor) noexcept {
  if (!visitor)
    return;
  GameEventExAbi buf[kGameEventExRingCap]{};
  const size_t n = CopyRecent(std::span<GameEventExAbi>(buf));
  for (size_t i = 0; i < n; ++i)
    visitor(GameEventView(&buf[i]));
}

} // namespace dota::events
