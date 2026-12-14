// SAM-101: doc-tests for docs/cookbook.md (§2, §19, §20, §21) and the
// constexpr parts of docs/fn_reference.md. Compile-only probe, same idiom as
// tests/static_typing.cpp: no main, never linked alone. Every recipe body
// below mirrors the cookbook text 1:1, so a drift between docs and headers
// fails the //tests/... build in CI. Runtime behavior is covered by
// fentanyl_sdk_tests.cpp; here only names, types and constexpr hold.

#include <dota/async.hpp>
#include <dota/channel_state.hpp>
#include <dota/combo.hpp>
#include <dota/script.hpp>
#include <dota/targeting.hpp>
#include <dota/units.hpp>
#include <fn/persist.hpp>
#include <fn/sleeper.hpp>

#include <cstddef>
#include <cstdint>
#include <span>

namespace doc_cookbook {
namespace {

using namespace dota;
using namespace dota::literals;

// ---- Constexpr pins (fn_reference.md mini-shпаргалка). ----

static_assert(fn::PersistKey("sam101.cookbook") == fn::Fnv1a32("sam101.cookbook"),
              "cookbook persist keys are FNV-1a");

constexpr bool DocStoreRoundtrip() {
  fn::Store<2, 16> s;
  const uint32_t k = fn::PersistKey("sam101.cookbook");
  if (!s.Put(k, 1u, 600.0f))
    return false;
  float v = 0.0f;
  if (!s.Get(k, 1u, v) || v != 600.0f)
    return false;
  return s.Remove(k) && s.Size() == 0u;
}
static_assert(DocStoreRoundtrip(), "cookbook fn::Store constexpr roundtrip");

static_assert((600_u / 300_ups) == 2_s, "cookbook unit arithmetic");
static_assert(channel::ChannelVerdict::Free != channel::ChannelVerdict::Cancel,
              "cookbook verdicts are distinct");

// ---- §19: прерывание каста / удержание ченнелинга. ----

void TickChannel(CHero me, CNPC target) {
  auto ult = me.Ultimate();
  if (!ult)
    return;
  switch (channel::GateChannel(me, ult)) {
  case channel::ChannelVerdict::Free: {
    auto can = ult.CanCast(me, target); // fn::Result<bool, CastError>
    if (can.IsOk() && can.Value())
      ult.CastTarget(target, Enum::OrderPriority::ComboCast);
    break;
  }
  case channel::ChannelVerdict::Cast:
    break; // держим, ничего не трогаем
  case channel::ChannelVerdict::Wait:
    break; // ждём следующий тик
  case channel::ChannelVerdict::Cancel:
    me.Stop(Enum::OrderPriority::ComboCast);
    break;
  }
}

// ---- §20: поиск цели. ----

class DocHunter {
  targeting::TargetLock lock_{};

public:
  void Tick(CHero me) {
    auto pick = targeting::BestTarget(me, targeting::HuntRole::Damage, lock_);
    if (!pick.HasValue())
      return;
    CNPC target = pick->target;
    if (!target || !target.IsAlive())
      return;
    (void)pick->switched;
    (void)target;
  }

  void ResetPlan() { targeting::Reset(lock_); }
};

// ---- §2: комбо планом. ----

void TickCombo(CHero me, CNPC target) {
  CAbility pool[4]{};
  size_t n = 0;
  for (CAbility ab : me.AbilitiesStream()) {
    if (n >= 4)
      break;
    if (ab && ab.IsReady())
      pool[n++] = ab;
  }
  if (auto plan = combo::PlanCombo(me, target, {pool, n})) {
    if (plan->kills)
      combo::CommitCombo(me, *plan);
  }
}

// ---- §21: таймеры и корутины. ----

class DocSentry {
  script::Every scan_{0.25_s};
  fn::Sleeper gate_{};

public:
  void Tick(CHero me) {
    if (scan_.Due()) {
      (void)me;
    }
    if (gate_.TryAcquire(0.5_s)) {
      (void)me;
    }
  }
};

Task<void> WatchStun(CNPC foe) {
  if (auto w = co_await WaitTicks{2}; w.IsErr())
    co_return;
  auto stunned = co_await WaitUntil{[&] { return foe.IsStunned(); }, 0.5_s};
  if (stunned.IsErr() || !stunned.Value())
    co_return;
}

Task<void> HexCast(CHero me, CNPC foe) {
  auto hex = me.Item<items::Sheepstick>();
  if (!hex.HasValue())
    co_return;
  fn::Result<bool, CastError> r = co_await hex->RawAbility().CastVerified(foe);
  if (r.IsErr()) {
    (void)r.Error();
  }
}

} // namespace
} // namespace doc_cookbook
