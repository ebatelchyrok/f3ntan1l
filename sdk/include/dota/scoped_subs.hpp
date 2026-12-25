#pragma once

// Friendly unsubscribe-safe subscription handles for plugin authors.
//
// AutoWire already subscribes On* methods declared on your script class and
// the host unsubscribes everything on unload. This header covers the manual
// case: an extra Hook_Subscribe / Net_InterceptPacket / menu callback taken
// in OnLoad or mid-tick. Handles are RAII move-only value types:
// destruction unsubscribes exactly once, double unsubscribe is a host-side
// no-op (EventBus::Unsubscribe erases by id, missing id removes nothing).
//
// COFF-safe: no std containers, no exceptions, no RTTI, no thread_local.
// No new ABI: SubscribeTrackedHook / Net_InterceptPacket / Menu callback
// registry already exist; this header only wraps them in move-only owners.
//
// Usage:
//
//   class MyScript {
//     dota::ScopedHook on_hurt_;      // member: lives as long as needed
//     dota::ScopedNetRecv<MyMsg> tap_; // typed packet interceptor
//
//     bool OnLoad() {
//       on_hurt_ = dota::ScopedHook(dota::Topic::OnEntityHurt,
//         [](void *ctx, const void *p, size_t n) { ... });
//       tap_ = dota::ScopedNetRecv<MyMsg>(
//         [](MyMsg &m) { return dota::PacketAction::Pass; });
//       return true;
//     }
//     // No OnUnload cleanup needed for these members: destruction runs
//     // before RegisterPluginImpl deletes the instance wrapper, and the
//     // host additionally sweeps untracked hooks on unload.
//   };

#include "dota/detail/abi_autogen.hpp"
#include "dota/menu_and_callbacks.hpp"

namespace dota {

// Move-only owner of one Hook_Subscribe id. Default-constructed handle is
// empty and destroys to a no-op.
class ScopedHook {
public:
  ScopedHook() noexcept = default;

  ScopedHook(TopicId topic, EventCallback cb,
             void *ctx = nullptr, int32_t priority = 500) noexcept
      : id_(detail::SubscribeTrackedHook(topic, cb, ctx, priority)) {}

  ScopedHook(const ScopedHook &) = delete;
  ScopedHook &operator=(const ScopedHook &) = delete;

  ScopedHook(ScopedHook &&other) noexcept : id_(other.id_) {
    other.id_ = 0;
  }

  ScopedHook &operator=(ScopedHook &&other) noexcept {
    if (this != &other) {
      Release();
      id_ = other.id_;
      other.id_ = 0;
    }
    return *this;
  }

  ~ScopedHook() noexcept { Release(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasValue() const noexcept { return id_ != 0; }
  explicit operator bool() const noexcept { return id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Id() const noexcept { return id_; }

  // Detach without unsubscribing: ownership returns to the unload sweep
  // (covered when subscribed during wiring/OnLoad; a runtime subscribe
  // outside them needs an explicit Release before unload).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Leak() noexcept {
    const uint64_t id = id_;
    id_ = 0;
    return id;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Release() noexcept {
    if (id_ == 0)
      return;
    if (detail::g_Api && detail::g_Api->Hook_Unsubscribe)
      detail::g_Api->Hook_Unsubscribe(id_);
    // Untrack on the SDK side so the unload sweep does not revisit the id
    // (RemoveHook keeps the per-owner tags in sync).
    detail::g_PluginSubscriptions.RemoveHook(id_);
    id_ = 0;
  }

private:
  uint64_t id_ = 0;
};

// Move-only owner of one menu widget callback. Default-constructed handle is
// empty and destroys to a no-op. Destruction clears the host callback and
// drops the holder/tracking entry, so no host->plugin call can fire after
// the plugin (or just this handle) is gone.
class ScopedMenuCallback {
public:
  ScopedMenuCallback() noexcept = default;

  template <typename Fn>
  explicit ScopedMenuCallback(uint64_t widget_id, Fn &&cb,
                              bool force_call = false) noexcept
      : widget_id_(widget_id) {
    detail::SetTrackedMenuCallback(widget_id_,
                                   static_cast<Fn &&>(cb), force_call);
  }

  ScopedMenuCallback(const ScopedMenuCallback &) = delete;
  ScopedMenuCallback &operator=(const ScopedMenuCallback &) = delete;

  ScopedMenuCallback(ScopedMenuCallback &&other) noexcept
      : widget_id_(other.widget_id_) {
    other.widget_id_ = 0;
  }

  ScopedMenuCallback &operator=(ScopedMenuCallback &&other) noexcept {
    if (this != &other) {
      Release();
      widget_id_ = other.widget_id_;
      other.widget_id_ = 0;
    }
    return *this;
  }

  ~ScopedMenuCallback() noexcept { Release(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasValue() const noexcept { return widget_id_ != 0; }
  explicit operator bool() const noexcept { return widget_id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t WidgetId() const noexcept { return widget_id_; }

  // Detach without clearing: the callback stays armed host-side and the
  // unload sweep (CleanupMenuCallbacks) still covers it.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Leak() noexcept {
    const uint64_t id = widget_id_;
    widget_id_ = 0;
    return id;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Release() noexcept {
    if (widget_id_ == 0)
      return;
    if (detail::g_Api && detail::g_Api->Menu_SetWidgetCallback)
      detail::g_Api->Menu_SetWidgetCallback(widget_id_, nullptr, nullptr,
                                            false);
    detail::UnlinkMenuCallback(widget_id_);
    detail::g_PluginSubscriptions.UntrackStatelessWidget(widget_id_);
    widget_id_ = 0;
  }

private:
  uint64_t widget_id_ = 0;
};

// Move-only owner of one Net_InterceptPacket id (receive direction by
// default). The handler receives the decoded message by reference and
// returns Pass / Mutated / Drop.
template <typename ProtoMsg> class ScopedNetTap {
public:
  ScopedNetTap() noexcept = default;

  template <typename HandlerFn>
  explicit ScopedNetTap(HandlerFn &&handler, bool recv = true,
                        int32_t priority = 100) noexcept
      : id_(net::detail_net::RegisterInterceptor<ProtoMsg>(
            recv, static_cast<HandlerFn &&>(handler), priority)) {}

  ScopedNetTap(const ScopedNetTap &) = delete;
  ScopedNetTap &operator=(const ScopedNetTap &) = delete;

  ScopedNetTap(ScopedNetTap &&other) noexcept : id_(other.id_) {
    other.id_ = 0;
  }

  ScopedNetTap &operator=(ScopedNetTap &&other) noexcept {
    if (this != &other) {
      Release();
      id_ = other.id_;
      other.id_ = 0;
    }
    return *this;
  }

  ~ScopedNetTap() noexcept { Release(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasValue() const noexcept { return id_ != 0; }
  explicit operator bool() const noexcept { return id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Id() const noexcept { return id_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Release() noexcept {
    if (id_ == 0)
      return;
    net::Unintercept(id_);
    id_ = 0;
  }

private:
  uint64_t id_ = 0;
};

// Move-only owner of one Net_InterceptPacket id registered for wire bytes
// (SAM-94): the handler takes a zero-copy proto::ProtoView and returns
// Pass / Mutated / Drop. Same RAII contract as ScopedNetTap.
template <typename Msg> class ScopedNetView {
public:
  ScopedNetView() noexcept = default;

  template <typename HandlerFn>
  explicit ScopedNetView(HandlerFn &&handler, bool recv = true,
                         int32_t priority = 100) noexcept
      : id_(net::detail_net::RegisterViewInterceptor<Msg>(
            recv, static_cast<HandlerFn &&>(handler), priority)) {}

  ScopedNetView(const ScopedNetView &) = delete;
  ScopedNetView &operator=(const ScopedNetView &) = delete;

  ScopedNetView(ScopedNetView &&other) noexcept : id_(other.id_) {
    other.id_ = 0;
  }

  ScopedNetView &operator=(ScopedNetView &&other) noexcept {
    if (this != &other) {
      Release();
      id_ = other.id_;
      other.id_ = 0;
    }
    return *this;
  }

  ~ScopedNetView() noexcept { Release(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasValue() const noexcept { return id_ != 0; }
  explicit operator bool() const noexcept { return id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint64_t Id() const noexcept { return id_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Release() noexcept {
    if (id_ == 0)
      return;
    net::Unintercept(id_);
    id_ = 0;
  }

private:
  uint64_t id_ = 0;
};

// Typed alias kept for call sites that read better with direction in the name.
template <typename ProtoMsg>
using ScopedNetRecv = ScopedNetTap<ProtoMsg>;

// Direction-named alias for the wire-byte interceptor above.
template <typename Msg> using ScopedNetRecvView = ScopedNetView<Msg>;

} // namespace dota
