// B2 order-emission probe (SAM-30, step 0 prerequisites only).
//
// Minimal plugin: one button fires ONE MoveToPosition at a nearby point,
// the intercept hook records that the order entered the pipeline, and
// OnUpdate logs hero displacement (the only live-movement signal the SDK
// can observe today). Live queue internals (queue_count / flush / seq /
// last_order_latency) are NOT readable through the current ABI — the probe
// logs their absence explicitly instead of inventing numbers. See
// docs/sdk_gap_roadmap.md P0-1 and docs/dota_internals/actuation_paths.md
// (re-anchored build 11305768) for the live side.
//
// Both targets (DLL + COFF .obj) build from this file via dota_plugin glob.

#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;

class B2Probe {
  CMenuTab tab_ = Menu::Create("General", "B2Probe", "B2 Probe");
  CMenuGroup probe_grp_ = tab_.Create("Probe").CreateGroup("Emission");
  CMenuButton fire_btn_ = probe_grp_.Button("Fire single MoveTo");

  bool pending_ = false;
  bool intercept_seen_ = false;
  float t_issue_ = 0.0f;
  uint32_t tick_ = 0;
  Vector from_{};
  Vector dest_{};

public:
  B2Probe() {
    fire_btn_.OnClick([this] { FireOnce(); });
  }

  // One MoveToPosition emission; public so Suite 38 drives the same path as
  // the menu button.
  void FireOnce() {
    if (pending_)
      return;
    if (!script::Playing())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    from_ = me.Pos().ValueOr(Vector{});
    dest_ = Vector{from_.x + 300.0f, from_.y, from_.z};
    t_issue_ = script::Time();
    tick_ = 0;
    intercept_seen_ = false;
    // OnOrderIntercept is published synchronously inside MoveTo, so the
    // pending gate must be up before the call, not after it.
    pending_ = true;
    me.MoveTo(dest_, orders::OrderOpts{.prio = Enum::OrderPriority::Move});
    fn::StrBuf<128> msg;
    msg << "b2probe: fired MoveTo t=" << t_issue_;
    Log::Info(msg.View());
  }

  bool InterceptSeen() const noexcept { return intercept_seen_; }

  bool OnLoad() {
    Log::Info("b2probe loaded: press the button for one MoveTo");
    return true;
  }

  void OnUnload() {}

  void OnOrderIntercept(InterceptContext<OrderPayload> &ctx) {
    if (!pending_ || intercept_seen_)
      return;
    const OrderPayload &ev = ctx.Data();
    if (static_cast<uint32_t>(ev.type) !=
        static_cast<uint32_t>(OrderType::MoveToPosition))
      return;
    CHero me = script::Me();
    if (!me)
      return;
    if (!(ev.issuer.Id() == me.Id()))
      return;
    intercept_seen_ = true;
    fn::StrBuf<128> msg;
    msg << "b2probe: intercept seen type=MoveToPosition issuer-local";
    Log::Info(msg.View());
  }

  void OnUpdate() {
    if (!pending_)
      return;
    ++tick_;
    CHero me = script::Me();
    if (!me) {
      pending_ = false;
      Log::Info("b2probe: hero invalid, probe aborted");
      return;
    }
    const float dt = script::Time() - t_issue_;
    const Vector now = me.Pos().ValueOr(Vector{});
    if (tick_ % 15 == 0 || dt >= 5.0f) {
      const float dx = now.x - from_.x;
      const float dy = now.y - from_.y;
      const float moved2 = dx * dx + dy * dy;
      fn::StrBuf<192> msg;
      msg << "b2probe: t+" << dt << "s tick=" << tick_
          << " intercept=" << (intercept_seen_ ? 1u : 0u) << " moved2=" << moved2
          << " queue/flush/seq: unavailable-without-live-queue-ABI";
      Log::Info(msg.View());
    }
    if (dt >= 5.0f) {
      const float dx = now.x - from_.x;
      const float dy = now.y - from_.y;
      const bool moved = (dx * dx + dy * dy) > 25.0f;
      fn::StrBuf<128> msg;
      msg << "b2probe: done moved=" << (moved ? 1u : 0u)
          << " intercept=" << (intercept_seen_ ? 1u : 0u);
      Log::Info(msg.View());
      pending_ = false;
    }
  }
};

DOTA_SCRIPT(B2Probe)
