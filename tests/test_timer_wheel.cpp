// SAM-112: fn::TimerWheel unit tests (standalone: only fn/timer_wheel.hpp).
// Covers insert/cancel/fire, level boundaries, overflow, quota, 10^5 timers
// with the visited_ counter, determinism, and (at_, seq_) firing order.
// Wiring note: async.hpp wheel arms are covered by existing WaitTicks/
// WaitSeconds/WaitUntil suites (unchanged expectations); CI owns the build.
#include <cstdio>

#include "fn/timer_wheel.hpp"

static int failures = 0;
#define CHECK(expr)                                                  \
  do {                                                               \
    if (!(expr)) {                                                   \
      std::printf("FAIL %d: %s\n", __LINE__, #expr);                 \
      ++failures;                                                    \
    }                                                                \
  } while (0)

namespace {

struct FireCtx {
  int* out = nullptr;
  int id = 0;
};

void FireRec(void* ctx) noexcept {
  auto* c = static_cast<FireCtx*>(ctx);
  *c->out = c->id;
}

struct OrderCtx {
  int* log = nullptr;
  int* pos = nullptr;
  int id = 0;
};

void FireOrder(void* ctx) noexcept {
  auto* c = static_cast<OrderCtx*>(ctx);
  c->log[(*c->pos)++] = c->id;
}

}  // namespace

int main() {
  // Insert / fire / cancel.
  {
    fn::TimerWheel<4u, 6u> w;
    fn::TimerNode n{};
    int v = 0;
    FireCtx c{&v, 7};
    CHECK(w.Schedule(&n, 10, &c, &FireRec));
    CHECK(w.Pending() == 1u);
    CHECK(w.Advance(9) == 0 && v == 0);
    CHECK(w.Advance(10) == 1 && v == 7);
    CHECK(w.Pending() == 0u);
    // Cancel before due.
    fn::TimerNode m{};
    int v2 = 0;
    FireCtx c2{&v2, 8};
    CHECK(w.Schedule(&m, 100, &c2, &FireRec));
    w.Cancel(&m);
    CHECK(w.Pending() == 0u);
    CHECK(w.Advance(200) == 0 && v2 == 0);
    // Null / quota rejection.
    CHECK(!w.Schedule(nullptr, 1, &c, &FireRec));
    fn::TimerWheel<2u, 2u, 1u> q;
    fn::TimerNode a{}, b{};
    CHECK(q.Schedule(&a, 1, &c, &FireRec));
    CHECK(!q.Schedule(&b, 2, &c, &FireRec));
    CHECK(q.Pending() == 1u);
  }
  // FIFO for equal stamps (round-1 case: A@lvl1, B@lvl0, same at_).
  {
    fn::TimerWheel<4u, 6u> w;
    fn::TimerNode na{}, nb{};
    int log[8]{}, pos = 0;
    OrderCtx ca{log, &pos, 1}, cb{log, &pos, 2};
    CHECK(w.Schedule(&na, 70, &ca, &FireOrder));  // now=0: cascades
    w.Advance(63);
    CHECK(w.Schedule(&nb, 70, &cb, &FireOrder));  // now=63: level 0
    CHECK(w.Advance(70) == 2);
    CHECK(pos == 2 && log[0] == 1 && log[1] == 2);
  }
  // Cross-level at_ order on a big jump (round-2 case: A@100, B@70).
  {
    fn::TimerWheel<4u, 6u> w;
    fn::TimerNode na{}, nb{};
    int log[8]{}, pos = 0;
    OrderCtx ca{log, &pos, 1}, cb{log, &pos, 2};
    CHECK(w.Schedule(&na, 100, &ca, &FireOrder));
    CHECK(w.Schedule(&nb, 70, &cb, &FireOrder));
    w.Advance(60);
    CHECK(w.Advance(60) == 0);
    CHECK(w.Advance(110) == 2);
    CHECK(pos == 2 && log[0] == 2 && log[1] == 1);  // B(70) before A(100)
  }
  // Levels==1 degenerates to a plain ring (no cascade UB).
  {
    fn::TimerWheel<1u, 4u> w;
    fn::TimerNode nx{}, ny{};
    int v = 0;
    FireCtx cx{&v, 3};
    CHECK(w.Schedule(&nx, 3, &cx, &FireRec));
    CHECK(w.Schedule(&ny, 7, &cx, &FireRec));
    CHECK(w.Advance(10) == 2 && v == 3);
  }
  // Overflow: beyond-horizon timers wait and fire after wrap.
  {
    fn::TimerWheel<2u, 2u> w;  // horizon 16
    fn::TimerNode far{}, near{};
    int v = 0;
    FireCtx cf{&v, 9};
    CHECK(w.Schedule(&far, 100, &cf, &FireRec));
    CHECK(w.Schedule(&near, 5, &cf, &FireRec));
    CHECK(w.Advance(10) == 1 && v == 9);
    CHECK(w.Advance(100) == 1);
  }
  // Overflow is lazy (round-1 fix): beyond-horizon timers cost nothing per
  // tick. NanosWheel horizon is 2^32 ns, so a default 5 s WaitUntil deadline
  // always overflows — an idle tick must still visit no nodes.
  {
    fn::TimerWheel<2u, 2u> w;  // horizon 16
    static fn::TimerNode nodes[20000];
    static FireCtx ctxs[20000];
    int v = 0;
    for (int i = 0; i < 20000; ++i) {
      ctxs[i] = FireCtx{&v, i};
      // Ascending arm: tail fast path keeps Schedule O(1) each.
      CHECK(w.Schedule(&nodes[i], 100000ULL + static_cast<uint64_t>(i),
                       &ctxs[i], &FireRec));
    }
    CHECK(w.Pending() == 20000u);
    w.ResetStats();
    CHECK(w.Advance(10) == 0);  // nothing entered the horizon
    CHECK(w.Visited() == 0);    // far tail never scanned
    CHECK(w.Pending() == 20000u);
    // Advance into the range: due fire, entered-horizon re-place, tail stays.
    CHECK(w.Advance(100010) == 11);
    CHECK(w.Visited() < 100u);
    CHECK(w.Pending() == 20000u - 11u);
    for (int i = 0; i < 11; ++i) w.Cancel(&nodes[i]);  // fired: no-op
    CHECK(w.Pending() == 20000u - 11u);
  }
  // 10^5 timers: fired count exact, visited_ proportional to fired.
  {
    fn::TimerWheel<4u, 6u> w;
    static fn::TimerNode nodes[100000];
    static FireCtx ctxs[100000];
    int sink = 0;
    for (int i = 0; i < 100000; ++i) {
      ctxs[i] = FireCtx{&sink, i};
      CHECK(w.Schedule(&nodes[i], static_cast<uint64_t>(1000 + (i % 500)),
                       &ctxs[i], &FireRec));
    }
    CHECK(w.Pending() == 100000u);
    w.ResetStats();
    CHECK(w.Advance(1001) == 400);  // stamps 1000,1001 x200 each
    CHECK(w.Visited() < 100000u);
    CHECK(w.Pending() == 100000u - 400u);
    w.Cancel(&nodes[0]);  // already fired: no-op
    CHECK(w.Pending() == 100000u - 400u);
  }
  // Determinism: same insertion sequence fires identically twice.
  {
    int log1[16]{}, log2[16]{}, p1 = 0, p2 = 0;
    OrderCtx c1[4]{{log1, &p1, 1}, {log1, &p1, 2}};
    (void)c1;
    auto run = [](int* log, int* pos, int base) {
      fn::TimerWheel<4u, 6u> w;
      fn::TimerNode ns[4]{};
      OrderCtx cs[4]{};
      const uint64_t ats[4]{30, 10, 20, 70};
      for (int i = 0; i < 4; ++i) {
        cs[i] = OrderCtx{log, pos, base + i};
        w.Schedule(&ns[i], ats[i], &cs[i], &FireOrder);
      }
      return w.Advance(100);
    };
    CHECK(run(log1, &p1, 0) == 4);
    CHECK(run(log2, &p2, 0) == 4);
    for (int i = 0; i < 4; ++i) CHECK(log1[i] == log2[i]);
  }
  // Hub: both scales advance, pump accounting is exact.
  {
    fn::TimerHub hub;
    fn::TimerNode t{}, n{};
    int v = 0;
    FireCtx ct{&v, 1}, cn{&v, 2};
    CHECK(hub.ticks.Schedule(&t, 3, &ct, &FireRec));
    CHECK(hub.nanos.Schedule(&n, 50, &cn, &FireRec));
    CHECK(hub.Pending() == 2u);
    hub.PumpTick();  // tick_now=1
    hub.PumpTick();  // tick_now=2
    CHECK(v == 0 && hub.Pending() == 2u);
    hub.PumpTick();  // tick_now=3: tick timer fires
    CHECK(v == 1 && hub.Pending() == 1u);
    hub.PumpGameNs(50);  // ns timer fires
    CHECK(v == 2 && hub.Pending() == 0u);
    hub.Cancel(&t);  // already fired: no-op
    CHECK(hub.Pending() == 0u);
  }
  // Round-2 fix: Hub::Cancel routes by owning wheel — cancelling a
  // nanos-armed node must not corrupt ticks pending_ (used to wrap to
  // 2^32-1, sticking ticks Schedule at false, while nanos leaked).
  {
    fn::TimerHub hub;
    fn::TimerNode t{}, n{};
    int v = 0;
    FireCtx ct{&v, 1}, cn{&v, 2};
    CHECK(hub.ticks.Schedule(&t, 3, &ct, &FireRec));
    CHECK(hub.nanos.Schedule(&n, 50, &cn, &FireRec));
    hub.Cancel(&n);
    CHECK(hub.ticks.Pending() == 1u && hub.nanos.Pending() == 0u);
    hub.Cancel(&n);  // already cancelled: no-op
    CHECK(hub.Pending() == 1u);
    CHECK(hub.nanos.Schedule(&n, 50, &cn, &FireRec));
    CHECK(!hub.ticks.Schedule(&n, 3, &ct, &FireRec));  // armed elsewhere
    CHECK(hub.ticks.Pending() == 1u && hub.nanos.Pending() == 1u);
    hub.PumpGameNs(50);  // nanos node fires
    CHECK(v == 2 && hub.Pending() == 1u);
    hub.PumpTick();
    hub.PumpTick();
    hub.PumpTick();  // tick node fires
    CHECK(v == 1 && hub.Pending() == 0u);
    hub.Cancel(&t);
    hub.Cancel(&n);  // fired: no-op, no pending_ wrap
    CHECK(hub.Pending() == 0u);
    CHECK(hub.ticks.Schedule(&t, 10, &ct, &FireRec));  // quota alive
  }
  // SAM-112 fix: rewound game clock (MockReset/new match) runs behind the
  // hub — the forward-only ns wheel cannot serve such deadlines, so the
  // waiter takes the legacy per-tick poll instead of stranding a node.
  {
    fn::TimerHub hub;
    hub.PumpGameNs(300000000000ULL);  // earlier suite pumped at t=300s
    CHECK(!hub.ClockRewound(300000000000ULL));  // equal: still wheelable
    CHECK(!hub.ClockRewound(300000000001ULL));
    CHECK(hub.ClockRewound(104220000000ULL));  // rewound to t=104.22s
    CHECK(hub.ClockRewound(0ULL));
    // Round-1 fix: a pump run on the rewound clock must not move the
    // detector back — new waits at t=104.22s still take the legacy poll.
    hub.PumpGameNs(104220000000ULL);
    CHECK(hub.ClockRewound(104220000001ULL));
    CHECK(hub.ClockRewound(200000000000ULL));
    hub.PumpGameNs(300000000001ULL);  // clock forward again: wheelable
    CHECK(!hub.ClockRewound(300000000001ULL));
  }
  // SAM-112 fix: unload reset primitive — Jobs_CancelByOwner evicts the
  // queued pump dispatch while pump_armed_ stays true; OnUnload disarms so
  // the next wait re-arms the pump instead of hanging.
  {
    fn::TimerHub hub;
    CHECK(!hub.pump_armed());
    hub.ArmPump();
    CHECK(hub.pump_armed());
    hub.DisarmPump();  // what central OnUnload does after CancelByOwner
    CHECK(!hub.pump_armed());
    hub.ArmPump();  // next wait re-arms
    CHECK(hub.pump_armed());
  }
  // SAM-179 review раунд 2: Rebase снимает все цепочки до пересадки —
  // послотовый цикл перебазировал узел дважды, когда Place клал его в ещё
  // не посещённый слот (wrap того же уровня или старший уровень): remain
  // считался от уже сдвинутого at_, таймер срабатывал раньше остатка.
  {
    fn::TimerWheel<2u, 2u> w;  // horizon 16, slots 4
    fn::TimerNode a{}, b{}, c{};
    int v = 0;
    FireCtx ca{&v, 1}, cb{&v, 2}, cc{&v, 3};
    CHECK(w.Schedule(&a, 16, &ca, &FireRec));  // d=16: overflow at now_=0
    CHECK(w.Schedule(&b, 13, &cb, &FireRec));  // lvl1 slot3, после Advance сядет в lvl0
    CHECK(w.Schedule(&c, 44, &cc, &FireRec));  // beyond horizon: overflow
    CHECK(w.Pending() == 3u);
    CHECK(w.Advance(12) == 0);  // now_=12, никто не due
    CHECK(w.Pending() == 3u);
    w.Rebase(2);  // откат 12 -> 2: остатки 4, 1, 32
    CHECK(a.at_ == 6u);   // 2 + (16 - 12): двойной перебаз давал 3
    CHECK(b.at_ == 3u);   // 2 + (13 - 12)
    CHECK(c.at_ == 34u);  // 2 + (44 - 12), снова beyond horizon
    CHECK(w.Pending() == 3u);
    CHECK(w.Advance(2) == 0);
    CHECK(w.Advance(3) == 1 && v == 2);
    CHECK(w.Advance(6) == 1 && v == 1);
    CHECK(w.Advance(34) == 1 && v == 3);
    CHECK(w.Pending() == 0u);
  }
  // Rebase край: пустое колесо, ход вперёд (no-op), таймер в прошлом.
  {
    fn::TimerWheel<2u, 2u> w;
    w.Rebase(0);  // now_=0: no-op без узлов
    CHECK(w.Pending() == 0u);
    fn::TimerNode a{};
    int v = 0;
    FireCtx ca{&v, 1};
    CHECK(w.Schedule(&a, 5, &ca, &FireRec));
    CHECK(w.Advance(10) == 1 && v == 1);  // now_=10, колесо пусто
    CHECK(w.Pending() == 0u);
    w.Rebase(3);  // пустое: нечего двигать, Pending стоит
    CHECK(w.Pending() == 0u);
    CHECK(w.Advance(4) == 0);  // вперёд после отката: тихий ход
  }
  if (failures == 0) std::printf("timer_wheel: all passed\n");
  return failures == 0 ? 0 : 1;
}
