#pragma once

#include "dota/async.hpp"
#include "dota/config.hpp"
#include "dota/context.hpp"
#include "dota/detail/runtime_bind.hpp"
#include "dota/reload.hpp"
#include "dota/events.hpp"
#include "dota/live.hpp"
#include "dota/monitors.hpp"
#include "dota/net.hpp"
#include "dota/phase.hpp"
#include "dota/prediction.hpp"
#include "dota/scopes.hpp"
#include "dota/services.hpp"
#include "dota/value_kinds.hpp"
#include "fn/manifest.hpp"
#include "fn/strbuf.hpp"

#include <initializer_list>
#include <ranges>
#include <type_traits>

namespace dota::ui::Icon {

inline constexpr std::string_view Cog = "\uf6b6";
inline constexpr std::string_view Check = "\uf00c";
inline constexpr std::string_view RadiusRing = "\uf1ce";
inline constexpr std::string_view Palette = "\uf53f";
inline constexpr std::string_view Eye = "\uf06e";
inline constexpr std::string_view Bell = "\uf0f3";
inline constexpr std::string_view PhaseBoots =
    "panorama/images/items/phase_boots_png.vtex_c";

} // namespace dota::ui::Icon

namespace dota {

namespace detail {

struct MenuCallbackNode {
  uint64_t widget_id = 0;
  MenuCallbackNode *next = nullptr;
  void (*destroy)(MenuCallbackNode *) noexcept = nullptr;
};

template <typename DecayFn> struct MenuCallbackHolder : MenuCallbackNode {
  DecayFn fn;

  template <typename Fn>
  MenuCallbackHolder(uint64_t wid, Fn &&f) noexcept(
      std::is_nothrow_constructible_v<DecayFn, Fn &&>)
      : MenuCallbackNode{wid, nullptr, &Destroy}, fn(std::forward<Fn>(f)) {}

  static void Thunk(void *p) { static_cast<MenuCallbackHolder *>(p)->fn(); }
  static void Destroy(MenuCallbackNode *n) noexcept {
    delete static_cast<MenuCallbackHolder *>(n);
  }
};

inline MenuCallbackNode *g_MenuCallbacks = nullptr;

// Owner tag for the hook subscription being wired right now (game-thread
// only): set to the plugin instance around wire_fn/OnLoad in
// RegisterPluginImpl so SubscribeTrackedHook attributes each id to the
// plugin that owns it. Null outside wiring (manual runtime subscribes).
inline void *g_SubscribeOwner = nullptr;

struct PluginSubscriptionRegistry {
  static constexpr size_t kMaxHookSubscriptions = 128;
  static constexpr size_t kMaxStatelessMenuWidgets = 256;

  std::array<uint64_t, kMaxHookSubscriptions> hook_ids{};
  std::array<void *, kMaxHookSubscriptions> hook_owners{};
  size_t hook_count = 0;
  std::array<uint64_t, kMaxStatelessMenuWidgets> stateless_widget_ids{};
  size_t stateless_widget_count = 0;

  void TrackHook(uint64_t sub_id, void *owner = nullptr) noexcept {
    if (sub_id == 0ULL)
      return;
    for (size_t i = 0; i < hook_count; ++i) {
      if (hook_ids[i] == sub_id)
        return;
    }
    if (hook_count < kMaxHookSubscriptions) {
      hook_ids[hook_count] = sub_id;
      hook_owners[hook_count] = owner;
      ++hook_count;
    }
  }

  // Erase one id from the registry (swap-remove, keeps owners in sync).
  // Returns true when the id was present.
  bool RemoveHook(uint64_t sub_id) noexcept {
    for (size_t i = 0; i < hook_count; ++i) {
      if (hook_ids[i] == sub_id) {
        const size_t last = --hook_count;
        hook_ids[i] = hook_ids[last];
        hook_owners[i] = hook_owners[last];
        hook_ids[last] = 0ULL;
        hook_owners[last] = nullptr;
        return true;
      }
    }
    return false;
  }

  void TrackStatelessWidget(uint64_t widget_id) noexcept {
    if (widget_id == 0ULL)
      return;
    for (size_t i = 0; i < stateless_widget_count; ++i) {
      if (stateless_widget_ids[i] == widget_id)
        return;
    }
    if (stateless_widget_count < kMaxStatelessMenuWidgets) {
      stateless_widget_ids[stateless_widget_count++] = widget_id;
    }
  }

  void UntrackStatelessWidget(uint64_t widget_id) noexcept {
    for (size_t i = 0; i < stateless_widget_count; ++i) {
      if (stateless_widget_ids[i] == widget_id) {
        stateless_widget_ids[i] =
            stateless_widget_ids[--stateless_widget_count];
        stateless_widget_ids[stateless_widget_count] = 0ULL;
        return;
      }
    }
  }
};

inline PluginSubscriptionRegistry g_PluginSubscriptions{};

inline uint64_t SubscribeTrackedHook(TopicId topic, EventCallback cb, void *ctx,
                                     int32_t priority) noexcept {
  if (!g_Api || !g_Api->Hook_Subscribe)
    return 0ULL;
  const uint64_t id = g_Api->Hook_Subscribe(topic, cb, ctx, priority);
  g_PluginSubscriptions.TrackHook(id, g_SubscribeOwner);
  return id;
}

// Quota-owned main-tick continuations (Tick::Spawn in dota/plugin.hpp).
// Jobs_CancelByOwner evicts queued main-tick items WITHOUT invoking them,
// so an op dropped from the queue would leak its quota block and skip the
// Fn destructor. Every Spawn op registers here under the plugin owner token;
// Thunk unregisters on the normal run path, the OnUnload path sweeps the
// rest (destroy Fn + Crt_QuotaFree). Game-thread only, like the queue itself.
struct SpawnSlot {
  uint64_t owner = 0;
  void *op = nullptr;
  void (*destroy_free)(void *) noexcept = nullptr;
};

struct SpawnRegistry {
  static constexpr size_t kMax = 32;
  SpawnSlot slots[kMax]{};
  size_t count = 0;
};

inline SpawnRegistry g_SpawnRegistry{};

inline bool TrackSpawn(uint64_t owner, void *op,
                       void (*destroy_free)(void *) noexcept) noexcept {
  if (owner == 0ULL || op == nullptr || destroy_free == nullptr)
    return false;
  for (auto &s : g_SpawnRegistry.slots) {
    if (s.op == nullptr) {
      s.owner = owner;
      s.op = op;
      s.destroy_free = destroy_free;
      ++g_SpawnRegistry.count;
      return true;
    }
  }
  return false;
}

inline void UntrackSpawn(void *op) noexcept {
  if (op == nullptr)
    return;
  for (auto &s : g_SpawnRegistry.slots) {
    if (s.op == op) {
      s = SpawnSlot{};
      if (g_SpawnRegistry.count > 0)
        --g_SpawnRegistry.count;
      return;
    }
  }
}

// Runs after Jobs_CancelByOwner in the OnUnload path: everything still
// registered was evicted from the main-tick queue without running, so
// destroy the Fn and return the quota block here instead of leaking it.
inline void CancelOwnedSpawns(uint64_t owner) noexcept {
  if (owner == 0ULL)
    return;
  for (auto &s : g_SpawnRegistry.slots) {
    if (s.op != nullptr && s.owner == owner) {
      void *op = s.op;
      auto destroy_free = s.destroy_free;
      s = SpawnSlot{};
      if (g_SpawnRegistry.count > 0)
        --g_SpawnRegistry.count;
      if (destroy_free != nullptr)
        destroy_free(op);
    }
  }
}

inline void CleanupPluginHooks() noexcept {
  for (size_t i = 0; i < g_PluginSubscriptions.hook_count; ++i) {
    const uint64_t id = g_PluginSubscriptions.hook_ids[i];
    if (id != 0ULL && g_Api && g_Api->Hook_Unsubscribe) {
      g_Api->Hook_Unsubscribe(id);
    }
    g_PluginSubscriptions.hook_ids[i] = 0ULL;
    g_PluginSubscriptions.hook_owners[i] = nullptr;
  }
  g_PluginSubscriptions.hook_count = 0;
}

// Per-instance unload sweep (SAM-198): unsubscribes only the hooks owned by
// `owner`, so two live Plugin<> instances in one process (unit tests, host
// running several plugins in-process) can unload independently. Untagged
// (null-owner) entries predate ownership tagging and are left alone.
inline void CleanupPluginHooksFor(void *owner) noexcept {
  if (owner == nullptr) {
    CleanupPluginHooks();
    return;
  }
  size_t i = 0;
  while (i < g_PluginSubscriptions.hook_count) {
    if (g_PluginSubscriptions.hook_owners[i] == owner) {
      const uint64_t id = g_PluginSubscriptions.hook_ids[i];
      if (id != 0ULL && g_Api && g_Api->Hook_Unsubscribe) {
        g_Api->Hook_Unsubscribe(id);
      }
      const size_t last = --g_PluginSubscriptions.hook_count;
      g_PluginSubscriptions.hook_ids[i] = g_PluginSubscriptions.hook_ids[last];
      g_PluginSubscriptions.hook_owners[i] =
          g_PluginSubscriptions.hook_owners[last];
      g_PluginSubscriptions.hook_ids[last] = 0ULL;
      g_PluginSubscriptions.hook_owners[last] = nullptr;
    } else {
      ++i;
    }
  }
}

inline void UnlinkMenuCallback(uint64_t widget_id) noexcept {
  MenuCallbackNode **cur = &g_MenuCallbacks;
  while (*cur) {
    if ((*cur)->widget_id == widget_id) {
      MenuCallbackNode *dead = *cur;
      *cur = dead->next;
      if (dead->destroy)
        dead->destroy(dead);
      return;
    }
    cur = &((*cur)->next);
  }
}

inline void CleanupMenuCallbacks() noexcept {
  while (g_MenuCallbacks) {
    MenuCallbackNode *node = g_MenuCallbacks;
    g_MenuCallbacks = node->next;
    if (g_Api && g_Api->Menu_SetWidgetCallback && node->widget_id) {
      g_Api->Menu_SetWidgetCallback(node->widget_id, nullptr, nullptr, false);
    }
    if (node->destroy)
      node->destroy(node);
  }
  for (size_t i = 0; i < g_PluginSubscriptions.stateless_widget_count; ++i) {
    const uint64_t wid = g_PluginSubscriptions.stateless_widget_ids[i];
    if (wid != 0ULL && g_Api && g_Api->Menu_SetWidgetCallback) {
      g_Api->Menu_SetWidgetCallback(wid, nullptr, nullptr, false);
    }
    g_PluginSubscriptions.stateless_widget_ids[i] = 0ULL;
  }
  g_PluginSubscriptions.stateless_widget_count = 0;
}

template <typename T> struct IsConstSpan : std::false_type {};
template <typename T, size_t E>
struct IsConstSpan<std::span<const T, E>> : std::true_type {};

template <typename Fn>
inline void SetTrackedMenuCallback(uint64_t widget_id, Fn &&cb,
                                   bool force_call) noexcept {
  if (!g_Api || !g_Api->Menu_SetWidgetCallback || !widget_id)
    return;
  using DecayFn = std::decay_t<Fn>;
  UnlinkMenuCallback(widget_id);
  if constexpr (std::is_empty_v<DecayFn> &&
                std::is_default_constructible_v<DecayFn>) {
    g_PluginSubscriptions.TrackStatelessWidget(widget_id);
    g_Api->Menu_SetWidgetCallback(
        widget_id, [](void *) { DecayFn{}(); }, nullptr, force_call);
  } else {
    g_PluginSubscriptions.UntrackStatelessWidget(widget_id);
    using Holder = MenuCallbackHolder<DecayFn>;
    auto *h = new Holder(widget_id, std::forward<Fn>(cb));
    h->next = g_MenuCallbacks;
    g_MenuCallbacks = h;
    g_Api->Menu_SetWidgetCallback(widget_id, &Holder::Thunk, h, force_call);
  }
}

template <typename IdT, size_t Cap = 64>
inline size_t PackMenuHashes(std::span<const IdT> ids,
                             Hash32 (&out_buf)[Cap]) noexcept {
  const size_t n = ids.size() < Cap ? ids.size() : Cap;
  for (size_t i = 0; i < n; ++i) {
    out_buf[i] = static_cast<Hash32>(ids[i]);
  }
  return n;
}

// Meta-kind indices for Menu_SetWidgetMeta (mirror the bridge verb arity;
// new code uses these names instead of bare 2/3).
inline constexpr uint8_t kMenuMetaDisabled = 2;
inline constexpr uint8_t kMenuMetaVisible = 3;

template <typename Derived> class MenuWidgetCommon {
protected:
  uint64_t widget_id_ = 0;

public:
  constexpr MenuWidgetCommon(uint64_t id = 0) noexcept : widget_id_(id) {}

  constexpr uint64_t Id() const noexcept { return widget_id_; }

  Derived &Icon(std::string_view unicode_or_path) noexcept {
    if (g_Api && g_Api->Menu_SetWidgetMeta && widget_id_) {
      g_Api->Menu_SetWidgetMeta(widget_id_, 0, unicode_or_path, true);
    }
    return static_cast<Derived &>(*this);
  }

  Derived &ToolTip(std::string_view tip) noexcept {
    if (g_Api && g_Api->Menu_SetWidgetMeta && widget_id_) {
      g_Api->Menu_SetWidgetMeta(widget_id_, 1, tip, true);
    }
    return static_cast<Derived &>(*this);
  }

  void Disabled(bool state) noexcept {
    if (g_Api && g_Api->Menu_SetWidgetMeta && widget_id_) {
      g_Api->Menu_SetWidgetMeta(widget_id_, kMenuMetaDisabled, {}, state);
    }
  }

  void Visible(bool state) noexcept {
    if (g_Api && g_Api->Menu_SetWidgetMeta && widget_id_) {
      g_Api->Menu_SetWidgetMeta(widget_id_, kMenuMetaVisible, {}, state);
    }
  }

  template <typename Fn>
  void SetCallback(Fn &&cb, bool force_call = false) noexcept {
    SetTrackedMenuCallback(widget_id_, std::forward<Fn>(cb), force_call);
  }
};

} // namespace detail

namespace Topic {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUpdate = Hash64Str("OnUpdate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnDraw = Hash64Str("OnDraw");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnModifierCreate = Hash64Str("OnModifierCreate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnModifierDestroy = Hash64Str("OnModifierDestroy");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnParticleCreate = Hash64Str("OnParticleCreate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnPrepareUnitOrders = Hash64Str("OnPrepareUnitOrders");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnOrderIntercept = Hash64Str("OnOrderIntercept");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnPrepareStructuredOrder =
    Hash64Str("OnPrepareStructuredOrder");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnTeleportChanged = Hash64Str("OnTeleportChanged");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnRoshanChanged = Hash64Str("OnRoshanChanged");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnFocusFire = Hash64Str("OnFocusFire");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnFoWCampActivity = Hash64Str("OnFoWCampActivity");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnLinearProjectileCreate =
    Hash64Str("OnLinearProjectileCreate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnLinearProjectileDestroy =
    Hash64Str("OnLinearProjectileDestroy");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnTrackingProjectile =
    Hash64Str("OnTrackingProjectile");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnAttackStart = Hash64Str("OnAttackStart");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnEntityCreate = Hash64Str("OnEntityCreate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnEntityDestroy = Hash64Str("OnEntityDestroy");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnGameSound = Hash64Str("OnGameSound");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnGameStateChange = Hash64Str("OnGameStateChange");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnFrame = Hash64Str("OnFrame");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUpdateEx = Hash64Str("OnUpdateEx");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnNpcSpawned = Hash64Str("OnNpcSpawned");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnNpcDying = Hash64Str("OnNpcDying");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnSetDormant = Hash64Str("OnSetDormant");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUnitAnimation = Hash64Str("OnUnitAnimation");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUnitAnimationEnd = Hash64Str("OnUnitAnimationEnd");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUnitAddGesture = Hash64Str("OnUnitAddGesture");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnModifierUpdate = Hash64Str("OnModifierUpdate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnEntityHurt = Hash64Str("OnEntityHurt");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnEntityKilled = Hash64Str("OnEntityKilled");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnParticleUpdate = Hash64Str("OnParticleUpdate");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnParticleDestroy = Hash64Str("OnParticleDestroy");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnKeyEvent = Hash64Str("OnKeyEvent");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnGameEnd = Hash64Str("OnGameEnd");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnUnitInventoryUpdated =
    Hash64Str("OnUnitInventoryUpdated");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnChat = Hash64Str("OnChat");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnPing = Hash64Str("OnPing");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnOverhead = Hash64Str("OnOverhead");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnTextInput = Hash64Str("OnTextInput");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnGameEvent = Hash64Str("OnGameEvent");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnGameEventEx = Hash64Str("OnGameEventEx");
// SAM-178 (plan_v3 K-15): смена режима хоста. Публикует ядро из SetHostMode;
// приостановленные сменой плагины в этот момент уже Suspended.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnModeChanged = Hash64Str("OnModeChanged");
// SAM-178 (plan_v3 K-11): поставщик сервиса выгружен или упал. Публикует
// ядро при стирании сервисов владельца; повторный Query вернёт nullptr.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr TopicId OnServiceLost = Hash64Str("OnServiceLost");

// SAM-175: host-to-plugin lifecycle broadcasts (AutoWireCallbacks subscribes
// exactly these). Receiving them is not middleware, so the host allows them
// without kCapIntercept; every other topic needs the right at subscribe time
// (Hook_Subscribe returns 0) and injection needs it too (Hook_Publish gated).
// SAM-178: OnModeChanged/OnServiceLost join the set: a mode-suspended plugin
// must still learn about the switch that suspended it (cleanup on leaving
// Match), and a suspended consumer must learn its provider died. Ticks and
// draw still stop while suspended (the host Publish filter skips everything
// except these two notices).
// What: tests whether a topic is a host-to-plugin lifecycle broadcast (OnUpdate/OnDraw/OnFrame/OnUpdateEx/OnModeChanged/OnServiceLost).
// Low-level: pure constexpr equality over the six lifecycle TopicIds, no host verbs.
// Cost: O(1) compares; no allocation, no locks, constexpr-evaluable.
// Thread: any thread, any tick phase; no shared state.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase; no shared state.
// Price: Cheap — O(1) compares; no allocation, no locks, constexpr-evaluable.
// Source: —
// Since: —
constexpr bool IsLifecycleTopic(TopicId topic) noexcept {
  return topic == OnUpdate || topic == OnDraw || topic == OnFrame ||
         topic == OnUpdateEx || topic == OnModeChanged ||
         topic == OnServiceLost;
}

} // namespace Topic

// SAM-178: payloads ядра для подписчиков OnModeChanged/OnServiceLost.
// Trivially copyable POD: едут через Hook_Publish по значению.
struct ModeChangedPayload {
  uint32_t mode = 0;      // новый режим (биты fn::kMode*)
  uint32_t prev_mode = 0; // предыдущий режим
};

struct ServiceLostPayload {
  Hash64 service_id = 0;      // исчезнувший сервис (Hash64Str имени)
  uint64_t owner_module_id = 0; // бывший владелец (0 — хост, не публикуется)
};

// ==================== FLUENT MENU WIDGETS ====================

template <typename ValT>
class CMenuWidget : public detail::MenuWidgetCommon<CMenuWidget<ValT>> {
  using Base = detail::MenuWidgetCommon<CMenuWidget<ValT>>;
  using Base::widget_id_;

public:
  constexpr CMenuWidget(uint64_t id = 0) noexcept : Base(id) {}

  ValT Get() const noexcept {
    if (!detail::g_Api || !widget_id_)
      return ValT{};
    if constexpr (std::is_same_v<ValT, bool>) {
      return detail::g_Api->Menu_GetBool(widget_id_);
    } else if constexpr (std::is_same_v<ValT, int32_t>) {
      return detail::g_Api->Menu_GetInt(widget_id_);
    } else if constexpr (std::is_same_v<ValT, float>) {
      return detail::g_Api->Menu_GetFloat(widget_id_);
    } else if constexpr (std::is_same_v<ValT, Color>) {
      return detail::g_Api->Menu_GetColor(widget_id_);
    } else {
      return ValT{};
    }
  }

  // What: writes the widget value into the host (switch/slider/picker).
  // Low-level: Menu_SetBool/Int/Float/Color verb by widget_id, no-op without API.
  // Cost: one host verb per call; no allocations, no locks.
  // Thread: game tick; do not call from worker threads.
  // Unit: —
  // Thread level: Game
  // Phase: game tick; do not call from worker threads.
  // Price: Cheap — one host verb per call; no allocations, no locks.
  // Source: —
  // Since: —
  void Set(ValT v) noexcept {
    if (!detail::g_Api || !widget_id_)
      return;
    if constexpr (std::is_same_v<ValT, bool>) {
      detail::g_Api->Menu_SetBool(widget_id_, v);
    } else if constexpr (std::is_same_v<ValT, int32_t>) {
      detail::g_Api->Menu_SetInt(widget_id_, v);
    } else if constexpr (std::is_same_v<ValT, float>) {
      detail::g_Api->Menu_SetFloat(widget_id_, v);
    } else if constexpr (std::is_same_v<ValT, Color>) {
      detail::g_Api->Menu_SetColor(widget_id_, v);
    }
  }

  operator ValT() const noexcept { return Get(); }
};

using CMenuSwitch = CMenuWidget<bool>;
using CMenuSliderInt = CMenuWidget<int32_t>;
using CMenuSliderFloat = CMenuWidget<float>;
using CMenuColorPicker = CMenuWidget<Color>;

template <typename EnumT = int32_t>
class CMenuCombo : public detail::MenuWidgetCommon<CMenuCombo<EnumT>> {
  static_assert(std::is_enum_v<EnumT> || std::is_integral_v<EnumT>,
                "CMenuCombo requires enum or integral type");
  using Base = detail::MenuWidgetCommon<CMenuCombo<EnumT>>;
  using Base::widget_id_;

public:
  constexpr CMenuCombo(uint64_t id = 0) noexcept : Base(id) {}

  EnumT Get() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_GetInt || !widget_id_)
      return EnumT{};
    return static_cast<EnumT>(detail::g_Api->Menu_GetInt(widget_id_));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Set(EnumT v) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_SetInt || !widget_id_)
      return;
    detail::g_Api->Menu_SetInt(widget_id_, static_cast<int32_t>(v));
  }

  operator EnumT() const noexcept { return Get(); }
};

template <typename IdT = uint32_t>
class CMenuMultiSelect
    : public detail::MenuWidgetCommon<CMenuMultiSelect<IdT>> {
  using Base = detail::MenuWidgetCommon<CMenuMultiSelect<IdT>>;
  using Base::widget_id_;

  std::array<IdT, 64> item_ids_{};
  size_t count_ = 0;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  constexpr CMenuMultiSelect(uint64_t id = 0,
                             std::span<const IdT> item_ids = {}) noexcept
      : Base(id) {
    const size_t n = item_ids.size() < 64 ? item_ids.size() : 64;
    for (size_t i = 0; i < n; ++i) {
      item_ids_[i] = item_ids[i];
    }
    count_ = n;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Mask() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_GetMultiSelectMask ||
        !widget_id_)
      return 0ULL;
    return detail::g_Api->Menu_GetMultiSelectMask(widget_id_);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetMask(uint64_t mask) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_SetMultiSelectMask ||
        !widget_id_)
      return;
    detail::g_Api->Menu_SetMultiSelectMask(widget_id_, mask);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsSelectedIndex(size_t idx) const noexcept {
    if (idx >= count_ || idx >= 64)
      return false;
    return (Mask() & (uint64_t{1} << idx)) != 0ULL;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsSelected(IdT id) const noexcept {
    for (size_t i = 0; i < count_; ++i) {
      if (item_ids_[i] == id) {
        return (Mask() & (uint64_t{1} << i)) != 0ULL;
      }
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetSelectedIndex(size_t idx, bool on) noexcept {
    if (idx >= count_ || idx >= 64)
      return;
    uint64_t m = Mask();
    const uint64_t bit = uint64_t{1} << idx;
    m = on ? (m | bit) : (m & ~bit);
    SetMask(m);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetSelected(IdT id, bool on) noexcept {
    for (size_t i = 0; i < count_; ++i) {
      if (item_ids_[i] == id) {
        SetSelectedIndex(i, on);
        return;
      }
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Count() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<const IdT> Items() const noexcept {
    return {item_ids_.data(), count_};
  }
};

template <typename IdT = uint32_t>
class CMenuPriorityList
    : public detail::MenuWidgetCommon<CMenuPriorityList<IdT>> {
  using Base = detail::MenuWidgetCommon<CMenuPriorityList<IdT>>;
  using Base::widget_id_;

public:
  constexpr CMenuPriorityList(uint64_t id = 0) noexcept : Base(id) {}

  size_t GetOrder(IdT *out_ids, size_t max_count) const noexcept {
    if (!out_ids || max_count == 0 || !detail::g_Api ||
        !detail::g_Api->Menu_GetPriorityOrder || !widget_id_) {
      return 0;
    }
    constexpr size_t kMaxItems = 64;
    Hash32 raw_buf[kMaxItems]{};
    const size_t cap = max_count < kMaxItems ? max_count : kMaxItems;
    size_t n = detail::g_Api->Menu_GetPriorityOrder(widget_id_, raw_buf, cap);
    if (n > cap)
      n = cap;
    for (size_t i = 0; i < n; ++i) {
      out_ids[i] = static_cast<IdT>(raw_buf[i]);
    }
    return n;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Vec<IdT, 64> Order() const noexcept {
    fn::Vec<IdT, 64> out;
    IdT buf[64]{};
    const size_t n = GetOrder(buf, 64);
    for (size_t i = 0; i < n; ++i) {
      out.Push(buf[i]);
    }
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetOrder(std::span<const IdT> order) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_SetPriorityOrder || !widget_id_)
      return;
    Hash32 raw_buf[64]{};
    const size_t n = detail::PackMenuHashes<IdT>(order, raw_buf);
    detail::g_Api->Menu_SetPriorityOrder(widget_id_,
                                         std::span<const Hash32>(raw_buf, n));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetOrder(std::initializer_list<IdT> order) noexcept {
    SetOrder(std::span<const IdT>(order.begin(), order.size()));
  }
};

class CMenuText : public detail::MenuWidgetCommon<CMenuText> {
  using Base = detail::MenuWidgetCommon<CMenuText>;

public:
  constexpr CMenuText(uint64_t id = 0) noexcept : Base(id) {}

  fn::StrBuf<96> Get() const noexcept {
    fn::StrBuf<96> out;
    if (!detail::g_Api || !detail::g_Api->Menu_GetText || !this->Id())
      return out;
    char buf[96]{};
    detail::g_Api->Menu_GetText(this->Id(), buf, sizeof(buf));
    out.Append(buf);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Set(std::string_view text) noexcept {
    if (detail::g_Api && detail::g_Api->Menu_SetText && this->Id())
      detail::g_Api->Menu_SetText(this->Id(), text);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Matches() const noexcept {
    return detail::g_Api && detail::g_Api->Menu_WidgetMatches && this->Id() &&
           detail::g_Api->Menu_WidgetMatches(this->Id());
  }
};

class CMenuButton : public detail::MenuWidgetCommon<CMenuButton> {
  using Base = detail::MenuWidgetCommon<CMenuButton>;

public:
  constexpr CMenuButton(uint64_t id = 0) noexcept : Base(id) {}

  template <typename Fn> CMenuButton &OnClick(Fn &&cb) noexcept {
    this->SetCallback(std::forward<Fn>(cb), false);
    return *this;
  }
};

// ==================== DECLARATIVE WIDGET DEPENDENCIES (SAM-76, high sugar) ===
//
// Low-level equivalent — ручной fan-out в SetCallback мастера, как было в
// plugins/example_umbrella.cpp до портирования на этот сахар:
//
//   master_.SetCallback([this] {
//     const bool off = !master_;
//     dep_a_.Disabled(off); dep_b_.Disabled(off); // + строка на каждый виджет
//   }, true);
//
// Классы ошибок ручного варианта: (1) виджет, забытый в списке, молча живёт
// своей жизнью при выключенном мастере; (2) порядок колбэков значим (второй
// читает состояние, взведённое первым); (3) без force_call(true) начальное
// состояние не применено. MenuSync держит ОДИН список пар {зависимый, мастер}
// и применяет его одним Refresh(): новый виджет — одна строка Follow, забыть
// негде, порядка нет. Транспорт — те же вербы Menu_GetBool/Menu_SetWidgetMeta,
// что у Get()/Disabled() выше (нового ABI нет); состояние — только этот
// объект-член скрипта (фиксированный массив на 8 правил, без колбэков,
// аллокаций и скрытых подписок).
//
// Канонический вызов — из колбэка мастера (ноль цены в тике):
//
//   sync_.Follow(dep_a_, master_); sync_.Follow(dep_b_, master_);
//   master_.SetCallback([this] { sync_.Refresh(); }, true);
//
// Refresh() идемпотентен, его можно звать и каждый тик, но это вербы в хост
// на каждый кадр — событие дешевле. invert — для «активен, пока мастер
// выключен». UI::Var<bool> участвует через Id() (см. UI ниже).
class MenuSync {
public:
  struct Rule {
    uint64_t target = 0;
    uint64_t source = 0;
    bool invert = false;
  };
  static constexpr size_t kMaxRules = 8;

private:
  Rule rules_[kMaxRules]{};
  uint8_t count_ = 0;

public:
  constexpr MenuSync() noexcept = default;

  // Источник — bool-виджет (CMenuSwitch / UI::Var<bool>: Get() возвращает
  // bool, чтение идёт вербом Menu_GetBool); приёмник — любой виджет с Id().
  // Fail closed: нулевые id и переполнение капа (возврат false) правило не
  // создают. Не-bool источник не скомпилируется: Get() обязан вернуть bool.
  template <typename DstW, typename SrcW>
    requires(requires(const DstW &d, const SrcW &s) {
      { d.Id() } -> std::convertible_to<uint64_t>;
      { s.Id() } -> std::convertible_to<uint64_t>;
      { s.Get() } -> std::same_as<bool>;
    })
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Follow(const DstW &dst, const SrcW &src, bool invert = false) noexcept {
    if (count_ >= kMaxRules || dst.Id() == 0 || src.Id() == 0)
      return false;
    rules_[count_++] = Rule{dst.Id(), src.Id(), invert};
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Refresh() noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_GetBool ||
        !detail::g_Api->Menu_SetWidgetMeta)
      return;
    for (uint8_t i = 0; i < count_; ++i) {
      const bool on = detail::g_Api->Menu_GetBool(rules_[i].source);
      const bool off = rules_[i].invert ? on : !on;
      detail::g_Api->Menu_SetWidgetMeta(rules_[i].target,
                                       detail::kMenuMetaDisabled, {}, off);
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint8_t Size() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Empty() const noexcept { return count_ == 0; }
};

class CMenuGroup {
  uint64_t group_id_ = 0;

public:
  constexpr CMenuGroup() noexcept = default;
  constexpr explicit CMenuGroup(uint64_t id) noexcept : group_id_(id) {}

  CMenuSwitch Switch(std::string_view name, bool def = false,
                     std::string_view icon = "") noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return {};
    uint64_t id = detail::g_Api->Menu_CreateWidget(group_id_, 0, name, &def);
    CMenuSwitch w(id);
    if (!icon.empty())
      w.Icon(icon);
    return w;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuSliderInt Slider(std::string_view name, int32_t min_v, int32_t max_v,
                        int32_t def) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return {};
    struct {
      int32_t min_v, max_v, def;
    } init{min_v, max_v, def};
    return CMenuSliderInt(
        detail::g_Api->Menu_CreateWidget(group_id_, 1, name, &init));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuSliderFloat Slider(std::string_view name, float min_v, float max_v,
                          float def) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return {};
    struct {
      float min_v, max_v, def;
    } init{min_v, max_v, def};
    return CMenuSliderFloat(
        detail::g_Api->Menu_CreateWidget(group_id_, 2, name, &init));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuSliderFloat SliderDistance(std::string_view name, Distance min_v,
                                  Distance max_v, Distance def) noexcept {
    return Slider(name, min_v.units, max_v.units, def.units);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuSliderFloat SliderDuration(std::string_view name, Duration min_v,
                                  Duration max_v, Duration def) noexcept {
    return Slider(name, min_v.seconds, max_v.seconds, def.seconds);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuColorPicker ColorPicker(std::string_view name, Color def,
                               std::string_view icon = "") noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return {};
    uint64_t id = detail::g_Api->Menu_CreateWidget(group_id_, 3, name, &def);
    CMenuColorPicker w(id);
    if (!icon.empty())
      w.Icon(icon);
    return w;
  }

  template <typename EnumT = int32_t>
  CMenuCombo<EnumT> Combo(std::string_view name,
                          std::span<const std::string_view> items,
                          EnumT def = EnumT{}) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateCombo)
      return {};
    return CMenuCombo<EnumT>(detail::g_Api->Menu_CreateCombo(
        group_id_, name, items, static_cast<int32_t>(def)));
  }

  template <typename EnumT = int32_t>
  CMenuCombo<EnumT> Combo(std::string_view name,
                          std::initializer_list<std::string_view> items,
                          EnumT def = EnumT{}) noexcept {
    return Combo<EnumT>(
        name, std::span<const std::string_view>(items.begin(), items.size()),
        def);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename IdT = uint32_t>
  CMenuMultiSelect<IdT> MultiSelect(std::string_view name,
                                    std::span<const IdT> item_ids,
                                    uint64_t default_mask = 0) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateMultiSelect)
      return {0, item_ids};
    Hash32 raw_buf[64]{};
    const size_t n = detail::PackMenuHashes<IdT>(item_ids, raw_buf);
    const uint64_t id = detail::g_Api->Menu_CreateMultiSelect(
        group_id_, name, std::span<const Hash32>(raw_buf, n), default_mask);
    return CMenuMultiSelect<IdT>(id, item_ids);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename IdT = uint32_t>
  CMenuMultiSelect<IdT> MultiSelect(std::string_view name,
                                    std::initializer_list<IdT> item_ids,
                                    uint64_t default_mask = 0) noexcept {
    return MultiSelect<IdT>(
        name, std::span<const IdT>(item_ids.begin(), item_ids.size()),
        default_mask);
  }

  template <typename RangeT>
    requires(!detail::IsConstSpan<std::remove_cvref_t<RangeT>>::value &&
             std::ranges::contiguous_range<const RangeT &> &&
             std::ranges::sized_range<const RangeT &>)
  auto MultiSelect(std::string_view name, const RangeT &item_ids,
                   uint64_t default_mask = 0) noexcept {
    using IdT = std::remove_cv_t<std::ranges::range_value_t<const RangeT &>>;
    return MultiSelect<IdT>(name,
                            std::span<const IdT>(std::ranges::data(item_ids),
                                                 std::ranges::size(item_ids)),
                            default_mask);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename IdT = uint32_t>
  CMenuPriorityList<IdT>
  PriorityList(std::string_view name,
               std::span<const IdT> default_order) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreatePriorityList)
      return {};
    Hash32 raw_buf[64]{};
    const size_t n = detail::PackMenuHashes<IdT>(default_order, raw_buf);
    return CMenuPriorityList<IdT>(detail::g_Api->Menu_CreatePriorityList(
        group_id_, name, std::span<const Hash32>(raw_buf, n)));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename IdT = uint32_t>
  CMenuPriorityList<IdT>
  PriorityList(std::string_view name,
               std::initializer_list<IdT> default_order) noexcept {
    return PriorityList<IdT>(name, std::span<const IdT>(default_order.begin(),
                                                        default_order.size()));
  }

  template <typename RangeT>
    requires(!detail::IsConstSpan<std::remove_cvref_t<RangeT>>::value &&
             std::ranges::contiguous_range<const RangeT &> &&
             std::ranges::sized_range<const RangeT &>)
  auto PriorityList(std::string_view name,
                    const RangeT &default_order) noexcept {
    using IdT = std::remove_cv_t<std::ranges::range_value_t<const RangeT &>>;
    return PriorityList<IdT>(
        name, std::span<const IdT>(std::ranges::data(default_order),
                                   std::ranges::size(default_order)));
  }

  CMenuText Text(std::string_view name, std::string_view initial = {}) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateText)
      return {};
    return CMenuText(detail::g_Api->Menu_CreateText(group_id_, name, initial));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Filter(std::string_view query) noexcept {
    if (detail::g_Api && detail::g_Api->Menu_SetSearch)
      detail::g_Api->Menu_SetSearch(group_id_, query);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuButton Button(std::string_view name) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateButton)
      return {};
    return CMenuButton(detail::g_Api->Menu_CreateButton(group_id_, name));
  }
};

class CMenuTab {
  uint64_t tab_id_ = 0;

public:
  constexpr CMenuTab() noexcept = default;
  constexpr explicit CMenuTab(uint64_t id) noexcept : tab_id_(id) {}

  CMenuTab &Icon(std::string_view icon) noexcept {
    if (detail::g_Api && detail::g_Api->Menu_SetWidgetMeta && tab_id_) {
      detail::g_Api->Menu_SetWidgetMeta(tab_id_, 0, icon, true);
    }
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuTab Create(std::string_view sub_tab) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateSubTab)
      return {};
    return CMenuTab(detail::g_Api->Menu_CreateSubTab(tab_id_, sub_tab));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CMenuGroup CreateGroup(std::string_view group_name) noexcept {
    if (!detail::g_Api || !detail::g_Api->Menu_CreateGroup)
      return {};
    return CMenuGroup(detail::g_Api->Menu_CreateGroup(tab_id_, group_name));
  }
};

namespace Menu {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CMenuTab Create(std::string_view first_tab, std::string_view section,
                       std::string_view second_tab) noexcept {
  if (!detail::g_Api || !detail::g_Api->Menu_CreateTab)
    return {};
  return CMenuTab(
      detail::g_Api->Menu_CreateTab(first_tab, section, second_tab));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetTheme(ThemeSlot slot, Color color) noexcept {
  if (detail::g_Api && detail::g_Api->Menu_SetThemeColor)
    detail::g_Api->Menu_SetThemeColor(static_cast<uint8_t>(slot), color);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Color Theme(ThemeSlot slot) noexcept {
  if (!detail::g_Api || !detail::g_Api->Menu_GetThemeColor)
    return {};
  return detail::g_Api->Menu_GetThemeColor(static_cast<uint8_t>(slot));
}

} // namespace Menu

namespace Config {

// Storage key namespace for persisted profiles:
//   key = Hash(profile) ^ kConfigProfileStorageSalt
// Keeps the on-disk layout stable and collision-separated from plugin keys.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kConfigProfileStorageSalt = Hash("fenv.config.profile");

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Hash32 StorageKey(std::string_view profile) noexcept {
  return Hash(profile) ^ kConfigProfileStorageSalt;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Save(std::string_view profile = "default") noexcept {
  return (detail::g_Api && detail::g_Api->Config_SaveProfile)
             ? detail::g_Api->Config_SaveProfile(profile)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Load(std::string_view profile = "default") noexcept {
  return (detail::g_Api && detail::g_Api->Config_LoadProfile)
             ? detail::g_Api->Config_LoadProfile(profile)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kConfigKeySalt = Hash("fenv.config.key");

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline bool Read(Hash32 key, T &out) noexcept {
  static_assert(std::is_trivially_copyable_v<T>);
  return Storage::GetT(key ^ kConfigKeySalt, out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline bool Write(Hash32 key, const T &value) noexcept {
  static_assert(std::is_trivially_copyable_v<T>);
  return Storage::SetT(key ^ kConfigKeySalt, value);
}

} // namespace Config

namespace UI {

enum class KeyMode : uint8_t { Hold = 0, Toggle = 1 };

template <typename T> class Var {
  std::string_view path_{};
  T def_{};
  T min_{};
  T max_{};
  mutable uint64_t id_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void EnsureInit() const noexcept {
    if (id_ != 0 || !detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return;
    if constexpr (std::is_same_v<T, bool>) {
      id_ = detail::g_Api->Menu_CreateWidget(0, 0, path_, &def_);
    } else if constexpr (std::is_same_v<T, int32_t>) {
      struct {
        int32_t a, b, c;
      } init{min_, max_, def_};
      id_ = detail::g_Api->Menu_CreateWidget(0, 1, path_, &init);
    } else if constexpr (std::is_same_v<T, float>) {
      struct {
        float a, b, c;
      } init{min_, max_, def_};
      id_ = detail::g_Api->Menu_CreateWidget(0, 2, path_, &init);
    }
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  constexpr Var(std::string_view path, T def, T min_v = T{},
                T max_v = T{}) noexcept
      : path_(path), def_(def), min_(min_v), max_(max_v) {}

  T Get() const noexcept {
    EnsureInit();
    if (!detail::g_Api || !id_)
      return def_;
    if constexpr (std::is_same_v<T, bool>)
      return detail::g_Api->Menu_GetBool(id_);
    else if constexpr (std::is_same_v<T, int32_t>)
      return detail::g_Api->Menu_GetInt(id_);
    else if constexpr (std::is_same_v<T, float>)
      return detail::g_Api->Menu_GetFloat(id_);
    else
      return def_;
  }

  // Id виджета для MenuSync::Follow (та же ленивая инициализация, что у
  // Get(): первый вызов создаёт виджет). 0 — виджет не создан (нет хоста).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Id() const noexcept {
    EnsureInit();
    return id_;
  }

  operator T() const noexcept { return Get(); }
};

class KeyBind {
  std::string_view path_{};
  int32_t vk_ = 0;
  KeyMode mode_ = KeyMode::Hold;
  mutable uint64_t id_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void EnsureInit() const noexcept {
    if (id_ != 0 || !detail::g_Api || !detail::g_Api->Menu_CreateWidget)
      return;
    struct {
      int32_t vk;
      uint8_t mode;
    } init{vk_, static_cast<uint8_t>(mode_)};
    id_ = detail::g_Api->Menu_CreateWidget(0, 4, path_, &init);
  }

public:
  constexpr KeyBind(std::string_view path, int32_t vk = 0,
                    KeyMode mode = KeyMode::Hold) noexcept
      : path_(path), vk_(vk), mode_(mode) {}
  constexpr KeyBind(std::string_view path, Enum::KeyCode kc,
                    KeyMode mode = KeyMode::Hold) noexcept
      : path_(path), vk_(static_cast<int32_t>(kc)), mode_(mode) {}

  bool IsActive() const noexcept {
    EnsureInit();
    if (!detail::g_Api || !id_)
      return false;
    return detail::g_Api->Menu_GetBool(id_);
  }

  operator bool() const noexcept { return IsActive(); }
};

} // namespace UI

// ==================== STRICT EVENT PAYLOADS & AUTO-WIRING ====================

struct ParticleCreateEvent {
  int32_t index = -1;
  CEntity entity{};
  CNPC entityForModifiers{};
  Enum::ParticleAttachment attachType = Enum::ParticleAttachment::AbsOrigin;
  std::string_view fullName{};
  std::string_view name{};
  uint32_t hash = 0;
};

struct PrepareOrderEvent {
  Enum::UnitOrder order = Enum::UnitOrder::None;
  CEntity target{};
  Vector position{};
  CAbility ability{};
  CNPC npc{};
  bool queue = false;
  bool showEffects = true;
};

// Домен §4.1 (SAM-63): автор получает домен, *Abi — только wire-формат
// на границе AutoWire (декодируется здесь же). Abi-типизированных колбэков
// автора нет (гейт G11 запрещает requires(Abi) и Abi-строки в авторских
// доках); остатки Abi в топиках — транспорт для прямых подписчиков.
// Hash32 ниже — не сырой доступ, а кодоген-ID (звук/сиквенс/частица,
// 1:1 с game_database/dump; low-валюта по поправке владельца 2026-12-06).
struct SoundEvent {
  Hash32 sound_hash = 0; // кодоген-ID звука (1:1 с game_database/dump), не сырой доступ
  CEntity source{};
  Vec3 pos{};
  float volume = 1.0f;
  float game_time = 0.0f;
  uint32_t guid = 0;
};

// SAM-208 (plan_v3 A-20): звуки — наблюдаемые факты игры. Звук приходит живым
// событием OnGameSound (кодоген-ID, строк в коде нет): id прибывает из игры,
// а не из строковой таблицы. Предикат ниже — чистая проверка «слышно ли»
// по позиции наблюдателя.
// What: слышно ли наблюдаемое звуковое событие в радиусе (по 3D-дистанции).
// Low-level: чистая арифметика позиций, без вербов хоста.
// Cost: ноль, без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — ноль, без аллокаций.
// Source: —
// Since: —
inline bool SoundHeardNear(const SoundEventAbi& ev, Vec3 listener_pos, float radius_units) noexcept {
  const float dx = ev.pos.x - listener_pos.x;
  const float dy = ev.pos.y - listener_pos.y;
  const float dz = ev.pos.z - listener_pos.z;
  return (dx * dx + dy * dy + dz * dz) <= radius_units * radius_units;
}

// What: domain-вариант предиката слышимости (декодированное событие + позиция).
// Low-level: чистая арифметика позиций, без вербов хоста.
// Cost: ноль, без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — ноль, без аллокаций.
// Source: —
// Since: —
inline bool SoundHeardNear(const SoundEvent& ev, Vec3 listener_pos, float radius_units) noexcept {
  SoundEventAbi abi{};
  abi.sound_hash = ev.sound_hash;
  abi.pos = ev.pos;
  return SoundHeardNear(abi, listener_pos, radius_units);
}

struct UnitAnimationState {
  CNPC unit{};
  Enum::GameActivity activity = Enum::GameActivity::Idle;
  int32_t sequence_variant = 0;
  float playback_rate = 1.0f;
  float cast_point = 0.0f;
  float start_time = 0.0f;
  float duration = 0.0f;
  Hash32 sequence_hash = 0; // кодоген-ID сиквенса (1:1 с dump), не сырой доступ
  bool is_active = false;
};

struct TrackedParticle {
  int32_t index = -1;
  Hash32 name_hash = 0; // кодоген-ID частицы (1:1 с dump), не сырой доступ
  CEntity entity{};
  CEntity modifier_entity{};
  Enum::ParticleAttachment attach_type = Enum::ParticleAttachment::AbsOrigin;
  std::array<Vec3, 16> cp{};
  uint16_t cp_mask = 0;
  float create_time = 0.0f;
  bool active = false;
};

struct OrderPayload {
  OrderType type = OrderType::None;
  CNPC issuer{};
  CNPC target{};
  Vector target_pos{};
  CAbility ability{};
  bool queue = false;
};

struct ModifierEventPayload {
  CNPC parent{};
  CModifier modifier{};
};

struct TeleportChangedAbi {
  TeleportInfoAbi info{};
  bool started = false;
};

struct FoWCampActivityAbi {
  CampInfoAbi camp{};
  Handle suspected_enemy{};
  Vec3 last_particle_pos{};
};

struct PluginCallbacks {
  uint32_t api_version = detail::kCurrentApiVersion;
  // SAM-87: 0 по умолчанию — плагин обязан записать pin явно
  // (RegisterPluginImpl); host отклоняет незаполненный pin.
  uint32_t api_pin = 0;
  const char *name = nullptr;
  void *instance = nullptr;
  bool (*OnLoad)(void *instance) = nullptr;
  void (*OnUnload)(void *instance) = nullptr;
};

class PluginBase {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  bool OnLoad() { return true; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void OnUnload() {}
};

namespace detail {

// Единые декодеры Abi-wire -> домен (раунд ревью-1: четыре подписки ниже
// дублировали эти поля вручную — риск дрейфа; порядок полей сверен с
// SoundEventAbi/UnitAnimationStateAbi/TrackedParticleAbi в types.hpp).
inline UnitAnimationState
DecodeUnitAnimationState(const UnitAnimationStateAbi *raw) noexcept {
  return UnitAnimationState{CNPC(raw->unit), raw->activity,
                            raw->sequence_variant, raw->playback_rate,
                            raw->cast_point, raw->start_time, raw->duration,
                            raw->sequence_hash, raw->is_active};
}

inline TrackedParticle
DecodeTrackedParticle(const TrackedParticleAbi *raw) noexcept {
  return TrackedParticle{raw->index, raw->name_hash, CEntity(raw->entity),
                         CEntity(raw->modifier_entity), raw->attach_type,
                         raw->cp, raw->cp_mask, raw->create_time, raw->active};
}

template <typename ScriptT>
void AutoWireCallbacks(ScriptT *instance, int32_t priority = 500) noexcept {
  // SAM-175: lifecycle topics need no kCapIntercept (IsLifecycleTopic), so a
  // present Hook_Subscribe always wires these; skip only when there is no API.
  if (!g_Api || !g_Api->Hook_Subscribe)
    return;

  if constexpr (requires { instance->OnUpdate(); }) {
    SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          static_cast<ScriptT *>(p)->OnUpdate();
          return Enum::Flow::Continue;
        },
        instance, priority);
  } else if constexpr (requires(float dt) { instance->OnUpdate(dt); }) {
    SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          float dt = (payload && sz >= sizeof(float))
                         ? *static_cast<const float *>(payload)
                         : 0.033f;
          static_cast<ScriptT *>(p)->OnUpdate(dt);
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires { instance->OnDraw(); }) {
    SubscribeTrackedHook(
        Topic::OnDraw,
        [](void *p, const void *, size_t) -> Enum::Flow {
          static_cast<ScriptT *>(p)->OnDraw();
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // §4.4 (SAM-63): фаза — в доставке, а не в сноске. OnEntityCreate =
  // Spawning: часть полей ещё пуста, чтения — Option, а не нули. Форма с
  // фазой предпочтительна; одноаргументная сохранена для совместимости.
  if constexpr (requires(CEntity e, SpawnPhase ph) {
                  instance->OnEntityCreate(e, ph);
                }) {
    SubscribeTrackedHook(
        Topic::OnEntityCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(CEntity)) {
            static_cast<ScriptT *>(p)->OnEntityCreate(
                *static_cast<const CEntity *>(payload), SpawnPhase::Spawning);
          } else if (payload && sz >= sizeof(Handle)) {
            static_cast<ScriptT *>(p)->OnEntityCreate(
                CEntity(*static_cast<const Handle *>(payload)),
                SpawnPhase::Spawning);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  } else if constexpr (requires(CEntity e) {
                        instance->OnEntityCreate(e);
                      }) {
    SubscribeTrackedHook(
        Topic::OnEntityCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(CEntity)) {
            static_cast<ScriptT *>(p)->OnEntityCreate(
                *static_cast<const CEntity *>(payload));
          } else if (payload && sz >= sizeof(Handle)) {
            static_cast<ScriptT *>(p)->OnEntityCreate(
                CEntity(*static_cast<const Handle *>(payload)));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CEntity e) { instance->OnEntityDestroy(e); }) {
    SubscribeTrackedHook(
        Topic::OnEntityDestroy,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(CEntity)) {
            static_cast<ScriptT *>(p)->OnEntityDestroy(
                *static_cast<const CEntity *>(payload));
          } else if (payload && sz >= sizeof(Handle)) {
            static_cast<ScriptT *>(p)->OnEntityDestroy(
                CEntity(*static_cast<const Handle *>(payload)));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC e, CModifier m) {
                  instance->OnModifierCreate(e, m);
                }) {
    SubscribeTrackedHook(
        Topic::OnModifierCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ModifierEventPayload)) {
            const auto *ev = static_cast<const ModifierEventPayload *>(payload);
            static_cast<ScriptT *>(p)->OnModifierCreate(ev->parent,
                                                        ev->modifier);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC e, CModifier m) {
                  instance->OnModifierDestroy(e, m);
                }) {
    SubscribeTrackedHook(
        Topic::OnModifierDestroy,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ModifierEventPayload)) {
            const auto *ev = static_cast<const ModifierEventPayload *>(payload);
            static_cast<ScriptT *>(p)->OnModifierDestroy(ev->parent,
                                                         ev->modifier);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const ParticleCreateEvent &d) {
                  instance->OnParticleCreate(d);
                }) {
    SubscribeTrackedHook(
        Topic::OnParticleCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ParticleCreateEvent)) {
            static_cast<ScriptT *>(p)->OnParticleCreate(
                *static_cast<const ParticleCreateEvent *>(payload));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(PrepareOrderEvent &o) {
                  { instance->OnPrepareUnitOrders(o) } -> std::same_as<bool>;
                }) {
    SubscribeTrackedHook(
        Topic::OnPrepareUnitOrders,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(PrepareOrderEvent)) {
            auto *ev = const_cast<PrepareOrderEvent *>(
                static_cast<const PrepareOrderEvent *>(payload));
            if (!static_cast<ScriptT *>(p)->OnPrepareUnitOrders(*ev)) {
              return Enum::Flow::Consume;
            }
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(InterceptContext<OrderPayload> &ctx) {
                  instance->OnOrderIntercept(ctx);
                }) {
    SubscribeTrackedHook(
        Topic::OnOrderIntercept,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(OrderPayload)) {
            auto *ev = const_cast<OrderPayload *>(
                static_cast<const OrderPayload *>(payload));
            InterceptContext<OrderPayload> ctx(*ev);
            static_cast<ScriptT *>(p)->OnOrderIntercept(ctx);
            if (ctx.State() == InterceptFlow::Block)
              return Enum::Flow::Consume;
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(InterceptContext<net::StructuredOrder> &ctx) {
                  instance->OnPrepareUnitOrders(ctx);
                }) {
    SubscribeTrackedHook(
        Topic::OnPrepareStructuredOrder,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(StructuredOrderAbi)) {
            auto *abi = const_cast<StructuredOrderAbi *>(
                static_cast<const StructuredOrderAbi *>(payload));
            std::array<CNPC, 16> issuer_objs{};
            size_t icount = abi->issuer_count <= 16 ? abi->issuer_count : 16;
            for (size_t i = 0; i < icount; ++i)
              issuer_objs[i] = CNPC(abi->issuers[i]);

            net::StructuredOrder ord{};
            ord.order = abi->order;
            ord.issuers = {issuer_objs.data(), icount};
            ord.target = CEntity(abi->target);
            ord.position = abi->position;
            ord.vector_direction = abi->vector_direction;
            ord.ability = CAbility(abi->ability);
            ord.forced_input = abi->forced_input;
            ord.queue = abi->queue;
            ord.bypass_humanizer = abi->bypass_humanizer;

            InterceptContext<net::StructuredOrder> ctx(ord);
            using RetT =
                decltype(static_cast<ScriptT *>(p)->OnPrepareUnitOrders(ctx));
            InterceptFlow flow = InterceptFlow::Pass;
            if constexpr (std::is_same_v<RetT, InterceptFlow>) {
              flow = static_cast<ScriptT *>(p)->OnPrepareUnitOrders(ctx);
            } else {
              static_cast<ScriptT *>(p)->OnPrepareUnitOrders(ctx);
              flow = ctx.State();
            }
            if (flow == InterceptFlow::Mutated ||
                ctx.State() == InterceptFlow::Mutated) {
              abi->order = ord.order;
              abi->target = ord.target.Id();
              abi->position = ord.position;
              abi->vector_direction = ord.vector_direction;
              abi->ability = ord.ability.Id();
              abi->forced_input = ord.forced_input;
              abi->queue = ord.queue;
              abi->bypass_humanizer = ord.bypass_humanizer;
            }
            if (flow == InterceptFlow::Block ||
                ctx.State() == InterceptFlow::Block) {
              return Enum::Flow::Consume;
            }
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const monitors::TeleportInfo &tp, bool started) {
                  instance->OnTeleportChanged(tp, started);
                }) {
    SubscribeTrackedHook(
        Topic::OnTeleportChanged,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TeleportChangedAbi)) {
            const auto *raw = static_cast<const TeleportChangedAbi *>(payload);
            monitors::TeleportInfo tp{
                CHero(raw->info.hero), raw->info.start_pos, raw->info.end_pos,
                raw->info.player_color, raw->info.end_game_time};
            static_cast<ScriptT *>(p)->OnTeleportChanged(tp, raw->started);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const monitors::RoshanStatus &rosh) {
                  instance->OnRoshanChanged(rosh);
                }) {
    SubscribeTrackedHook(
        Topic::OnRoshanChanged,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(RoshanStatusAbi)) {
            const auto *raw = static_cast<const RoshanStatusAbi *>(payload);
            monitors::RoshanStatus rosh{
                raw->is_alive, raw->estimated_hp,     raw->current_pit_pos,
                raw->location, raw->min_respawn_time, raw->max_respawn_time};
            static_cast<ScriptT *>(p)->OnRoshanChanged(rosh);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const monitors::FocusFireAlert &alert) {
                  instance->OnFocusFire(alert);
                }) {
    SubscribeTrackedHook(
        Topic::OnFocusFire,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(FocusFireAlertAbi)) {
            const auto *raw = static_cast<const FocusFireAlertAbi *>(payload);
            std::array<CNPC, 16> atk{};
            size_t n = raw->attacker_count <= 16 ? raw->attacker_count : 16;
            for (size_t i = 0; i < n; ++i)
              atk[i] = CNPC(raw->attackers[i]);
            monitors::FocusFireAlert alert{CNPC(raw->victim),
                                           {atk.data(), n},
                                           raw->incoming_lethal_damage_in_1s};
            static_cast<ScriptT *>(p)->OnFocusFire(alert);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(monitors::CCamp camp, CHero enemy, Vector pos) {
                  instance->OnFoWCampActivity(camp, enemy, pos);
                }) {
    SubscribeTrackedHook(
        Topic::OnFoWCampActivity,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(FoWCampActivityAbi)) {
            const auto *raw = static_cast<const FoWCampActivityAbi *>(payload);
            monitors::CCamp camp{raw->camp.id, raw->camp.tier, raw->camp.pos,
                                 raw->camp.is_stacked};
            static_cast<ScriptT *>(p)->OnFoWCampActivity(
                camp, CHero(raw->suspected_enemy), raw->last_particle_pos);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const monitors::LinearProjectileEvent &proj) {
                  instance->OnLinearProjectileCreate(proj);
                }) {
    SubscribeTrackedHook(
        Topic::OnLinearProjectileCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(LinearProjectileEventAbi)) {
            const auto *raw =
                static_cast<const LinearProjectileEventAbi *>(payload);
            monitors::LinearProjectileEvent proj{
                CNPC(raw->source), CAbility(raw->ability), raw->origin,
                raw->velocity,     raw->max_dist,          raw->max_speed,
                raw->fow_radius,   raw->handle_id};
            static_cast<ScriptT *>(p)->OnLinearProjectileCreate(proj);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(uint32_t handle_id) {
                  instance->OnLinearProjectileDestroy(handle_id);
                }) {
    SubscribeTrackedHook(
        Topic::OnLinearProjectileDestroy,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(uint32_t)) {
            static_cast<ScriptT *>(p)->OnLinearProjectileDestroy(
                *static_cast<const uint32_t *>(payload));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const TrackingProjectile &proj) {
                  instance->OnTrackingProjectile(proj);
                }) {
    SubscribeTrackedHook(
        Topic::OnTrackingProjectile,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TrackingProjectileAbi)) {
            TrackingProjectile proj(
                *static_cast<const TrackingProjectileAbi *>(payload));
            static_cast<ScriptT *>(p)->OnTrackingProjectile(proj);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const AttackRecord &atk) {
                  instance->OnAttackStart(atk);
                }) {
    SubscribeTrackedHook(
        Topic::OnAttackStart,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(AttackEventAbi)) {
            AttackRecord atk(*static_cast<const AttackEventAbi *>(payload));
            static_cast<ScriptT *>(p)->OnAttackStart(atk);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // Domain branch (§4.1): new code receives SoundEvent.
  if constexpr (requires(const SoundEvent &snd) {
                  instance->OnGameSound(snd);
                }) {
    SubscribeTrackedHook(
        Topic::OnGameSound,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(SoundEventAbi)) {
            const auto *raw = static_cast<const SoundEventAbi *>(payload);
            const SoundEvent ev{raw->sound_hash, CEntity(raw->source),
                               raw->pos, raw->volume, raw->game_time,
                               raw->guid};
            static_cast<ScriptT *>(p)->OnGameSound(ev);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(Enum::GameState old_st, Enum::GameState new_st) {
                  instance->OnGameStateChange(old_st, new_st);
                }) {
    SubscribeTrackedHook(
        Topic::OnGameStateChange,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameStateChangeAbi)) {
            const auto *ev = static_cast<const GameStateChangeAbi *>(payload);
            static_cast<ScriptT *>(p)->OnGameStateChange(ev->old_state,
                                                         ev->new_state);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires { instance->OnFrame(); }) {
    SubscribeTrackedHook(
        Topic::OnFrame,
        [](void *p, const void *, size_t) -> Enum::Flow {
          static_cast<ScriptT *>(p)->OnFrame();
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires { instance->OnGameEnd(); }) {
    SubscribeTrackedHook(
        Topic::OnGameEnd,
        [](void *p, const void *, size_t) -> Enum::Flow {
          static_cast<ScriptT *>(p)->OnGameEnd();
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // Domain branch (§4.1): new code receives EntityHurtEvent.
  if constexpr (requires(const EntityHurtEvent &ev) {
                  instance->OnEntityHurt(ev);
                }) {
    SubscribeTrackedHook(
        Topic::OnEntityHurt,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityHurtEventAbi)) {
            const auto *raw = static_cast<const EntityHurtEventAbi *>(payload);
            const EntityHurtEvent ev{CEntity(raw->source),
                                     CEntity(raw->target),
                                     CAbility(raw->ability), raw->damage,
                                     raw->game_time};
            static_cast<ScriptT *>(p)->OnEntityHurt(ev);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // Domain branch (§4.1): new code receives EntityKilledEvent.
  if constexpr (requires(const EntityKilledEvent &ev) {
                  instance->OnEntityKilled(ev);
                }) {
    SubscribeTrackedHook(
        Topic::OnEntityKilled,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityKilledEventAbi)) {
            const auto *raw =
                static_cast<const EntityKilledEventAbi *>(payload);
            const EntityKilledEvent ev{CEntity(raw->source),
                                       CEntity(raw->target),
                                       CAbility(raw->ability),
                                       raw->game_time};
            static_cast<ScriptT *>(p)->OnEntityKilled(ev);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // Domain branches (§4.1): new code receives UnitAnimationState /
  // TrackedParticle (decoded from the Abi wire format at the boundary).
  if constexpr (requires(const UnitAnimationState &st) {
                  instance->OnUnitAnimation(st);
                }) {
    SubscribeTrackedHook(
        Topic::OnUnitAnimation,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(UnitAnimationStateAbi)) {
            const auto *raw =
                static_cast<const UnitAnimationStateAbi *>(payload);
            static_cast<ScriptT *>(p)->OnUnitAnimation(
                DecodeUnitAnimationState(raw));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const UnitAnimationState &st) {
                  instance->OnUnitAnimationEnd(st);
                }) {
    SubscribeTrackedHook(
        Topic::OnUnitAnimationEnd,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(UnitAnimationStateAbi)) {
            const auto *raw =
                static_cast<const UnitAnimationStateAbi *>(payload);
            static_cast<ScriptT *>(p)->OnUnitAnimationEnd(
                DecodeUnitAnimationState(raw));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const TrackedParticle &tp) {
                  instance->OnParticleUpdate(tp);
                }) {
    SubscribeTrackedHook(
        Topic::OnParticleUpdate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TrackedParticleAbi)) {
            const auto *raw = static_cast<const TrackedParticleAbi *>(payload);
            static_cast<ScriptT *>(p)->OnParticleUpdate(
                DecodeTrackedParticle(raw));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const TrackedParticle &tp) {
                  instance->OnParticleDestroy(tp);
                }) {
    SubscribeTrackedHook(
        Topic::OnParticleDestroy,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TrackedParticleAbi)) {
            const auto *raw = static_cast<const TrackedParticleAbi *>(payload);
            static_cast<ScriptT *>(p)->OnParticleDestroy(
                DecodeTrackedParticle(raw));
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(float dt) { instance->OnUpdateEx(dt); }) {
    SubscribeTrackedHook(
        Topic::OnUpdateEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          float dt = (payload && sz >= sizeof(float))
                         ? *static_cast<const float *>(payload)
                         : 0.0f;
          static_cast<ScriptT *>(p)->OnUpdateEx(dt);
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // §4.4 (SAM-63): onSpawned — это OnNpcSpawned с полным доступом
  // (сущность валидна, `if (unit)` достаточно). Форма с фазой
  // предпочтительна; одноаргументная сохранена для совместимости.
  if constexpr (requires(CNPC unit, SpawnPhase ph) {
                  instance->OnNpcSpawned(unit, ph);
                }) {
    SubscribeTrackedHook(
        Topic::OnNpcSpawned,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(Handle))
            static_cast<ScriptT *>(p)->OnNpcSpawned(
                CNPC(*static_cast<const Handle *>(payload)),
                SpawnPhase::Spawned);
          return Enum::Flow::Continue;
        },
        instance, priority);
  } else if constexpr (requires(CNPC unit) {
                         instance->OnNpcSpawned(unit);
                       }) {
    SubscribeTrackedHook(
        Topic::OnNpcSpawned,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(Handle))
            static_cast<ScriptT *>(p)->OnNpcSpawned(
                CNPC(*static_cast<const Handle *>(payload)));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC unit) { instance->OnNpcDying(unit); }) {
    SubscribeTrackedHook(
        Topic::OnNpcDying,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(Handle))
            static_cast<ScriptT *>(p)->OnNpcDying(
                CNPC(*static_cast<const Handle *>(payload)));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC unit, bool dormant) {
                  instance->OnSetDormant(unit, dormant);
                }) {
    SubscribeTrackedHook(
        Topic::OnSetDormant,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(DormantEvent)) {
            const auto *ev = static_cast<const DormantEvent *>(payload);
            static_cast<ScriptT *>(p)->OnSetDormant(CNPC(ev->unit), ev->dormant);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC parent, CModifier mod) {
                  instance->OnModifierUpdate(parent, mod);
                }) {
    SubscribeTrackedHook(
        Topic::OnModifierUpdate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ModifierEventPayload)) {
            const auto *ev = static_cast<const ModifierEventPayload *>(payload);
            static_cast<ScriptT *>(p)->OnModifierUpdate(ev->parent, ev->modifier);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const GestureEvent &ev) {
                  instance->OnUnitAddGesture(ev);
                }) {
    SubscribeTrackedHook(
        Topic::OnUnitAddGesture,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GestureEvent))
            static_cast<ScriptT *>(p)->OnUnitAddGesture(
                *static_cast<const GestureEvent *>(payload));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(CNPC unit) { instance->OnUnitInventoryUpdated(unit); }) {
    SubscribeTrackedHook(
        Topic::OnUnitInventoryUpdated,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(Handle))
            static_cast<ScriptT *>(p)->OnUnitInventoryUpdated(
                CNPC(*static_cast<const Handle *>(payload)));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const ChatLineEvent &ev) { instance->OnChat(ev); }) {
    SubscribeTrackedHook(
        Topic::OnChat,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ChatLineEvent))
            static_cast<ScriptT *>(p)->OnChat(
                *static_cast<const ChatLineEvent *>(payload));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const OverheadEvent &ev) { instance->OnOverhead(ev); }) {
    SubscribeTrackedHook(
        Topic::OnOverhead,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(OverheadEvent))
            static_cast<ScriptT *>(p)->OnOverhead(
                *static_cast<const OverheadEvent *>(payload));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(const TextInputEvent &ev) { instance->OnTextInput(ev); }) {
    SubscribeTrackedHook(
        Topic::OnTextInput,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TextInputEvent))
            static_cast<ScriptT *>(p)->OnTextInput(
                *static_cast<const TextInputEvent *>(payload));
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // OnGameEvent(GameEventAbi) retired (§4.1): the topic still carries the
  // legacy wire ring for direct subscribers (feed::RecentGame), but authors
  // bind OnGameEventEx(events::GameEventView) below — no Abi-typed callback.
  // Domain branch (§4.1): new code receives the typed payload view
  // (events::GameEventView, same object the polling path uses).
  if constexpr (requires(const events::GameEventView &v) {
                  instance->OnGameEventEx(v);
                }) {
    SubscribeTrackedHook(
        Topic::OnGameEventEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventExAbi)) {
            const events::GameEventView v(
                static_cast<const GameEventExAbi *>(payload));
            static_cast<ScriptT *>(p)->OnGameEventEx(v);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  // Domain branch (§4.1): new code receives KeyEvent.
  if constexpr (requires(const KeyEvent &kev) {
                  instance->OnKeyEvent(kev);
                }) {
    SubscribeTrackedHook(
        Topic::OnKeyEvent,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(KeyEventAbi)) {
            const auto *raw = static_cast<const KeyEventAbi *>(payload);
            const KeyEvent kev{raw->key, raw->event};
            static_cast<ScriptT *>(p)->OnKeyEvent(kev);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

}

template <typename ScriptT, typename HeroT>
void AutoWireHeroCallbacks(ScriptT *instance, int32_t priority = 500) noexcept {
  AutoWireCallbacks(instance, priority);
  if (!g_Api || !g_Api->Hook_Subscribe)
    return;

  if constexpr (requires(HeroT me) { instance->OnUpdate(me); }) {
    SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (auto me = ::dota::Heroes::GetLocal().As<HeroT>()) {
            static_cast<ScriptT *>(p)->OnUpdate(*me);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }

  if constexpr (requires(HeroT me) { instance->OnDraw(me); }) {
    SubscribeTrackedHook(
        Topic::OnDraw,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (auto me = ::dota::Heroes::GetLocal().As<HeroT>()) {
            static_cast<ScriptT *>(p)->OnDraw(*me);
          }
          return Enum::Flow::Continue;
        },
        instance, priority);
  }
}

// SAM-198 (plan_v3 B3-2 §A-01/A-02): контексты вместо глобальных статиков.
// Точки входа принимают GameCtx&/InitCtx&: Init регистрирует (сервисы,
// конфиг, точки расширения), Think/Orders читают мир через контекст. Старые
// сигнатуры (голые OnLoad()/Think(Tick)) продолжают работать; обе сразу —
// static_assert ниже (молчаливый игнор хуже шума).
template <typename S>
concept HasOnLoadCtx = requires(S *s, ctx::InitCtx &i) { s->OnLoad(i); };
template <typename S>
concept HasOnUnloadCtx = requires(S *s, ctx::InitCtx &i) { s->OnUnload(i); };
template <typename S>
concept HasThinkCtx = requires(S *s, ctx::GameCtx &g) { s->Think(g); };
template <typename S>
concept HasOrdersCtx = requires(S *s, ctx::GameCtx &g) { s->Orders(g); };

template <typename ScriptClass, typename WireFn>
bool RegisterPluginImpl(const CoreApiTable *api, PluginCallbacks *out_cb,
                        const char *name, int32_t priority,
                        WireFn &&wire_fn) noexcept {
  // SAM-183 E01: Now<T> в состоянии плагина запрещён (и старый DOTA_SCRIPT,
  // и новый dota::Plugin — оба идут сюда). Хранить — только Live<T>.
  // Ограничение зонда (как у E17): whole-class проверка точна для агрегатов;
  // приватные поля не-агрегатов ей не видны (static_assert ниже для них
  // no-op) — такие поля проверяйте попольно через dota::RequireTickLocal,
  // а до кодмода держите класс в plugins/.migrate-pending
  // (исполнение — гейт just migrate-pending-check).
  static_assert(!::dota::detail_live::ContainsNowTick<ScriptClass>(),
                "[SAM183-E01] Now<T> нельзя хранить в состоянии плагина: это "
                "вид на сущность в текущем тике, после смерти сущности он "
                "пустеет, а после тика протухает. Храните dota::Live<T> и "
                "открывайте вид в тике через live.Now(g). См. "
                "docs/migration_live.md.");
  // SAM-183 E03: сырые ручки без поколения (CHero/... и Option<...>) в
  // состоянии плагина запрещены — храните dota::Live<T>. То же ограничение
  // зонда: приватные поля не-агрегатов — попольно через RequireLiveStorage,
  // до кодмода — plugins/.migrate-pending (гейт just migrate-pending-check).
  static_assert(!::dota::detail_live_stale::ContainsStaleHandle<ScriptClass>(),
                "[SAM183-E03] Сырую ручку сущности (CHero/CNPC/... или "
                "fn::Option<...> на ней) нельзя хранить в состоянии плагина: "
                "без поколения она протухает молча. Храните dota::Live<T> и "
                "открывайте вид в тике через live.Now(g). См. "
                "docs/migration_live.md.");
  // SAM-190 E15: Sim<T> в состоянии плагина запрещён (значение живёт только
  // внутри ветви, ветвь — не дольше выдавшего WorkerCtx). Хранить —
  // dota::Live<T>/dota::Snap<T>. То же ограничение зонда: приватные поля
  // не-агрегатов — попольно через dota::RequireSimLocal.
  static_assert(!::dota::detail_simkind::ContainsSim<ScriptClass>(),
                "[SAM190-E15] Sim<T> нельзя хранить в состоянии плагина: "
                "значение живёт только внутри ветви (ветвь — не дольше "
                "выдавшего WorkerCtx). Храните dota::Live<T> или "
                "dota::Snap<T> и вводите ручку в ветвь через branch.Of(live). "
                "См. docs/value_kinds.md.");
  // SAM-160: single-major gate. Same major with pin drift loads: the table
  // is append-only, so an older plugin only calls indices that still exist.
  // The other direction (new plugin on an old host) is rejected host-side
  // via DotaPluginAbiRequires (auto-exported by DOTA_SCRIPT* below, read by
  // host::AbiGateCheck) before OnLoad ever runs.
  if (!api || ::dota::abi::AbiMajor(api->version) !=
                     ::dota::abi::AbiMajor(kCurrentApiVersion))
    return false;
  InitCompatHost(api);
  InitControlledRuntimes(api);
  auto *inst = new ScriptClass();
  // Tag wire-time SubscribeTrackedHook ids with this instance so the unload
  // sweep below removes only its own hooks (stacked Plugin<> instances in
  // one process unload independently).
  g_SubscribeOwner = inst;
  // SAM-196: the wire refuses the entry on an incompatible reload state
  // (kNoRoute/kFieldMismatch — the host rolls back instead of zero-starting).
  const bool wired = wire_fn(inst, priority);
  g_SubscribeOwner = nullptr;
  if (!wired) {
    delete inst;
    return false;
  }
  if (out_cb) {
    out_cb->api_version = kCurrentApiVersion;
    out_cb->api_pin = kApiPin;
    out_cb->name = name;
    out_cb->instance = inst;
    out_cb->OnLoad = [](void *p) -> bool {
      // SAM-198: контекстный OnLoad(InitCtx&) предпочтительнее голого.
      // Подписки из пользовательского OnLoad (например, ScopedHook::Leak)
      // тегируются владельцем, чтобы выгрузка сняла именно их.
      if constexpr (HasOnLoadCtx<ScriptClass>) {
        static_assert(!requires(ScriptClass *s) { s->OnLoad(); },
                      "dota::Plugin: define OnLoad() or OnLoad(InitCtx&), not "
                      "both (the context form replaces the bare one)");
        ctx::InitCtx init{};
        g_SubscribeOwner = p;
        if constexpr (std::is_void_v<decltype(std::declval<ScriptClass *>()
                                                  ->OnLoad(std::declval<
                                                           ctx::InitCtx &>()))>) {
          static_cast<ScriptClass *>(p)->OnLoad(init);
          g_SubscribeOwner = nullptr;
          return true;
        } else {
          const bool ok = static_cast<ScriptClass *>(p)->OnLoad(init);
          g_SubscribeOwner = nullptr;
          return ok;
        }
      } else if constexpr (requires(ScriptClass *s) { s->OnLoad(); }) {
        g_SubscribeOwner = p;
        const bool ok = static_cast<ScriptClass *>(p)->OnLoad();
        g_SubscribeOwner = nullptr;
        return ok;
      } else {
        (void)p;
        return true;
      }
    };
    // OnUnload is a plain function pointer: no captures, so the name lives
    // in a per-ScriptClass static (one registration per script class).
    static const char *s_unload_name = nullptr;
    s_unload_name = name;
    out_cb->OnUnload = [](void *p) {
      const char *name = s_unload_name;
      auto *obj = static_cast<ScriptClass *>(p);
      // SAM-198: контекстный OnUnload(InitCtx&) предпочтительнее голого.
      if constexpr (HasOnUnloadCtx<ScriptClass>) {
        static_assert(!requires(ScriptClass *s) { s->OnUnload(); },
                      "dota::Plugin: define OnUnload() or OnUnload(InitCtx&), "
                      "not both (the context form replaces the bare one)");
        ctx::InitCtx init{};
        obj->OnUnload(init);
      } else if constexpr (requires(ScriptClass *s) { s->OnUnload(); }) {
        obj->OnUnload();
      }
      // SAM-198 (A-01): владеющие поля (Script, UnitScripts, Every, Watch,
      // HookSub) гаснет хост через fn::reflect — ручных Step()/Cancel() у
      // автора нет. Идёт после пользовательского OnUnload (ручной Stop раньше
      // тоже корректен: CancelSource хранит первую причину, повторный Stop —
      // no-op). Нерефлектабельные классы шагают поля вручную, как раньше.
      if constexpr (::fn::Reflectable<ScriptClass>) {
        ::dota::StopFields(*obj, ::dota::CancelReason::Unload);
      }
      // SAM-129: состояние в арену хоста ДО отмены задач и delete — новая
      // версия восстановит совпавшие по имени+типу поля; висящие Spawn уже
      // покрыты CancelByOwner + sweep ниже (корутины не переживают reload).
      // Только когда новая версия это прочитает (WireReloadedState): иначе
      // low-level плагины без cfg и версии засоряют одиночный stash чужими
      // данными. SAM-196: версионированный stash, когда класс объявляет
      // kStateVersion — и без cfg тоже (иначе класс с версией, но без меню
      // никогда не отдал бы новой версии свой блоб, а unversioned запись
      // затирала бы версионированную в единственном слоте хоста).
      if constexpr (::fn::Reflectable<ScriptClass> &&
                    (::dota::config::HasCfg<ScriptClass> ||
                     ::dota::reload::HasStateVersion<ScriptClass>)) {
        ::dota::reload::StashReloadedState(*obj, name ? name : "");
      }
      if constexpr (::dota::config::HasCfg<ScriptClass>) {
        ::dota::config::SaveIfCfg(*obj, name ? name : "");
      }
      if (g_Api && g_Api->Jobs_CancelByOwner && g_PluginOwnerToken) {
        g_Api->Jobs_CancelByOwner(g_PluginOwnerToken);
      }
      // SAM-112: CancelByOwner evicted the queued pump dispatch (if any)
      // while pump_armed_ stayed true — disarm so the next wait re-arms it
      // instead of hanging on a pump that never runs again.
      ::fn::TimerHub &hub = ::fn::DefaultTimerHub();
      hub.DisarmPump();
      // SAM-198: StopFields above abandoned in-flight wheel waits; their
      // quota blocks are released only when the wheel fires into the
      // abandoned receiver (async.hpp drain rule). The pump dispatch that
      // would do it was just evicted, so re-arm while timers are pending —
      // otherwise the wheel never advances again and the quota leaks.
      if (hub.Pending() > 0) {
        ::dota::detail_async::EnsureTimerPump();
      }
      // Main-tick Spawn continuations evicted above never ran: free their
      // quota blocks + Fn destructors here, otherwise they leak (Thunk is
      // the only other path that releases them).
      CancelOwnedSpawns(g_PluginOwnerToken);
      delete obj;
      // Только свои хуки: соседние Plugin<> в том же процессе переживают
      // чужую выгрузку (вложенные регистрации в тестах, несколько плагинов
      // в хосте).
      CleanupPluginHooksFor(obj);
      CleanupMenuCallbacks();
      ::dota::net::detail_net::CleanupPluginNetInterceptors();
    };
  }
  return true;
}

} // namespace detail

} // namespace dota

// SAM-160: every registration macro also exports the plugin's group needs
// (DotaPluginAbiRequires, content = the SDK's own group versions). The host
// reads it at load and gates per group via host::AbiGateCheck; a rebuilt
// plugin on an older host is rejected as TooNew before OnLoad. SAM-230:
// the same macros export the API edition (DotaPluginEdition =
// ::fn::kCurrentEdition); the host refuses a foreign edition before OnLoad
// with the `f3n migrate` command. Manual
// DotaPluginEntry authors (see plugins/sam126_lion_combo.cpp) export the
// same symbol by hand: DOTA_EXPORT_ATTR const char DotaPluginAbiRequires[] =
// DOTA_ABI_REQUIRES_DEFAULT_LITERAL; (a literal: an array cannot initialize
// another array, MSVC C2440).
#define DOTA_SCRIPT(ScriptClass)                                               \
  DOTA_EXPORT_ATTR bool DotaPluginEntry(                                       \
      const ::dota::detail::CoreApiTable *api,                                 \
      ::dota::PluginCallbacks *out_cb) {                                       \
    return ::dota::detail::RegisterPluginImpl<ScriptClass>(                    \
        api, out_cb, #ScriptClass, 500, [](ScriptClass *inst, int32_t prio) {  \
          ::dota::detail::AutoWireCallbacks(inst, prio);                       \
          return ::dota::reload::ReloadEntryMayProceed(                        \
              ::dota::reload::WireScriptReload(*inst, #ScriptClass).status);   \
        });                                                                    \
  }                                                                            \
  DOTA_EXPORT_ATTR const char DotaPluginAbiRequires[] =                        \
      DOTA_ABI_REQUIRES_DEFAULT_LITERAL;                                         \
  DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = ::fn::kCurrentEdition;

#define DOTA_DECLARE_PLUGIN(PluginClass, PluginNameStr, PriorityVal)           \
  DOTA_EXPORT_ATTR bool DotaPluginEntry(                                       \
      const ::dota::detail::CoreApiTable *api,                                 \
      ::dota::PluginCallbacks *out_cb) {                                       \
    return ::dota::detail::RegisterPluginImpl<PluginClass>(                    \
        api, out_cb, PluginNameStr, PriorityVal,                               \
        [](PluginClass *inst, int32_t prio) {                                  \
          ::dota::detail::AutoWireCallbacks(inst, prio);                       \
          return ::dota::reload::ReloadEntryMayProceed(                        \
              ::dota::reload::WireScriptReload(*inst, PluginNameStr).status);   \
        });                                                                    \
  }                                                                            \
  DOTA_EXPORT_ATTR const char DotaPluginAbiRequires[] =                        \
      DOTA_ABI_REQUIRES_DEFAULT_LITERAL;                                         \
  DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = ::fn::kCurrentEdition;

#define DOTA_HERO_SCRIPT(ScriptClass, HeroType)                                \
  DOTA_EXPORT_ATTR bool DotaPluginEntry(                                       \
      const ::dota::detail::CoreApiTable *api,                                 \
      ::dota::PluginCallbacks *out_cb) {                                       \
    return ::dota::detail::RegisterPluginImpl<ScriptClass>(                    \
        api, out_cb, #ScriptClass, 500, [](ScriptClass *inst, int32_t prio) {  \
          ::dota::detail::AutoWireHeroCallbacks<ScriptClass, HeroType>(inst,   \
                                                                       prio);  \
          return true;                                                         \
        });                                                                    \
  }                                                                            \
  DOTA_EXPORT_ATTR const char DotaPluginAbiRequires[] =                        \
      DOTA_ABI_REQUIRES_DEFAULT_LITERAL;                                         \
  DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = ::fn::kCurrentEdition;
