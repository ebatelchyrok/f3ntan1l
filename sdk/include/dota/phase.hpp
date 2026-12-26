#pragma once

// SAM-60: фазы тика как механизм (M1, SDK-сторона без хост-вербов).
//
// Low-level слой: сырой Order_Submit + собственный учёт фазы автором.
// Core: TickPhase + PhaseBeacon (драйвер тика плагина выставляет фазу явно).
// High-level opt-in: PhaseScheduler<P> для exec-цепочек, PhaseGate для выдачи
// ордеров только в фазе Orders.
//
// Low-level эквивалент гейта (без этого заголовка):
//   if (my_phase == dota::TickPhase::Orders)
//       ::dota::detail::g_Api->Order_Submit(ev, prio, ttl);
// Unknown маяка — строгий defer (как любая нецелевая фаза); фазы не ведутся —
// выставите маяк в Orders явно. Deferral не зависит от квоты: без
// Crt_QuotaAlloc обёртка берётся из статического пула, проверка фазы та же.

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/exec_sched.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <new>
#include <string_view>

namespace dota {

// Фаза тика Dota: решение считается в Think, ордера уходят только в Orders.
//
// plan_v3 R-10 держит полную таблицу фаз (Hook/Ingest/Events/Think/Decide/
// Arbitrate/Apply/Frame/Idle): первые пять значений — исходная пятёрка SDK
// (числа стабильны), остальные дописаны в порядке таблицы R-10. Числовой
// порядок НЕ равен порядку наступления в тике: хост ведёт фазы как
// Ingest → Think → Decide → Frame → Idle (см. FentanylTick), а Hook,
// Events, Arbitrate и Apply называют слоты драйвера/маяка плагина.
// Think/Decide/Frame — те же точки, что Think/Orders/Draw видели раньше:
// Decide — возврат задач и сбор ордеров, Apply — отправка движку, Frame —
// отрисовка. Имя фазы — оно же полоса профиля (Profiler_BeginZone).
enum class TickPhase : uint8_t {
    Unknown = 0,
    PreUpdate = 1,
    Think = 2,
    Orders = 3,
    PostOrders = 4,
    Draw = 5,
    Hook = 6,      // R-10: перехваты пакетов и вызовов (HookCtx)
    Ingest = 7,    // R-10: чтение мира, новая версия снимка
    Events = 8,    // R-10: разбор событий тика, подписки dota::On
    Decide = 9,    // R-10: возврат задач, сбор предложений ордеров
    Arbitrate = 10, // R-10: конвейер ордеров (мидлвари, конфликты)
    Apply = 11,    // R-10: отправка ордеров движку, квитанции
    Frame = 12,    // R-10: отрисовка оверлеев (DrawCtx)
    Idle = 13,     // R-10: Background и IdleCtx на E-ядрах
};

// What: имя фазы тика; оно же полоса профиля и подпись в журнале ядра.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view TickPhaseName(TickPhase p) noexcept {
    switch (p) {
    case TickPhase::Unknown: return "unknown";
    case TickPhase::PreUpdate: return "pre-update";
    case TickPhase::Think: return "think";
    case TickPhase::Orders: return "orders";
    case TickPhase::PostOrders: return "post-orders";
    case TickPhase::Draw: return "draw";
    case TickPhase::Hook: return "hook";
    case TickPhase::Ingest: return "ingest";
    case TickPhase::Events: return "events";
    case TickPhase::Decide: return "decide";
    case TickPhase::Arbitrate: return "arbitrate";
    case TickPhase::Apply: return "apply";
    case TickPhase::Frame: return "frame";
    case TickPhase::Idle: return "idle";
    }
    return "unknown";
}

// What: метка «опоздал на N тиков» для работы, не успевшей в тик N.
// Low-level: номер тика из GameRules_GetTick, чистая арифметика вычитания.
// Cost: один верб чтения тика, без аллокаций и блокировок.
// Thread: игровой поток (Decide) — там deferred-работа возвращается в N+1.
//
// Что не успело в тик N, возвращается в Decide тика N+1 с этой меткой:
// from_tick ставится при откладывании, LateByTicks — при возврате; метка
// видна в профиле и в журнале ядра рядом с фазой decide.
struct TickLate {
    uint32_t from_tick = 0;

    // What: сколько тиков прошло с откладывания (0 — успели в свой тик).
    // Low-level: вычитание номеров тиков, без вербов хоста.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: игровой поток, фаза Decide.
    // Unit: —
    // Thread level: Game
    // Phase: игровой поток, фаза Decide.
    // Price: Cheap — нет аллокаций, нет блокировок.
    // Source: —
    // Since: —
    constexpr uint32_t LateByTicks(uint32_t now_tick) const noexcept {
        return now_tick >= from_tick ? now_tick - from_tick : 0;
    }
};

// Жизненный цикл сущности (§4.4, SAM-63): событие создания приходит в фазе
// Spawning (часть полей ещё пуста — чтения, способные отсутствовать,
// возвращают fn::Option, а не нули), полный доступ — с onSpawned.
// Для NPC onSpawned — это OnNpcSpawned (сущность уже валидна, `if (unit)`
// достаточно) либо курсорная подписка
// events::ListenAs<payload::NpcSpawned::View>; для остальных сущностей —
// первое появление всех полей (low::GetField/TryRead возвращают Option).
// Тип, а не сноска: AutoWire доставляет создание узким типом (гейт G7:
// OnEntityCreate — CEntity, OnNpcSpawned — CNPC) и фазой в сигнатуре:
// двухаргументные OnEntityCreate(CEntity, SpawnPhase) = Spawning,
// OnNpcSpawned(CNPC, SpawnPhase) = Spawned (одноаргументные формы сохранены
// для совместимости); выбор колбэка дублирует фазу, параметр — фиксирует.
enum class SpawnPhase : uint8_t {
    Spawning = 0, // OnEntityCreate: поля частично пусты, чтения — Option
    Spawned = 1,  // onSpawned (OnNpcSpawned): полный доступ к полям
};

// Явный маяк фазы. Выставляет драйвер тика плагина (единственное место,
// которое знает, где кончается Think и начинается окно ордеров). Трогает
// только игровой поток. Unknown — строгий: фаза не наступила, выдача
// откладывается так же, как в любой нецелевой фазе. Если фазы вообще не
// ведутся, выставите маяк в Orders явно — молчаливой выдачи в Unknown нет.
class PhaseBeacon {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    static TickPhase Current() noexcept { return s_phase_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void SetCurrent(TickPhase p) noexcept { s_phase_ = p; }

private:
    static inline TickPhase s_phase_ = TickPhase::Unknown;
};

namespace detail_phase {

// Прямое объявление: PhaseGateOp::Alloc/Free берут слоты из пула ниже,
// а static_assert пула требует полный тип операции. MSVC и Clang терпят
// любой порядок, GCC — нет.
template <TickPhase P>
struct StaticGatePool;

// Bounded deferral обёртка: проверяет фазу в момент dispatch на игровом
// потоке (включая быстрый путь: фаза могла смениться между Enqueue и
// исполнением). Не та фаза — перепостановка через GameTick (счётчик в
// обёртке, без скрытого глобального состояния). Лимит исчерпан — обёртка
// освобождается, продолжение не вызывается: фаза за 8 тиков так и не
// наступила = ошибка драйвера, молча emitir в не той фазе мы не будем.
// Unknown — тоже «не та фаза»: строгий запрет выдачи вне P.
template <TickPhase P>
struct PhaseGateOp {
    void (*fn)(void*) = nullptr;
    void* ctx = nullptr;
    uint8_t left = 0;
    // 0 = квота, 1 = статический слот (куда возвращать в Free).
    uint8_t from_static = 0;

    static void Dispatch(void* raw) noexcept {
        auto* self = static_cast<PhaseGateOp*>(raw);
        const TickPhase now = PhaseBeacon::Current();
        if (now == P) {
            auto* f = self->fn;
            void* c = self->ctx;
            Free(self);
            f(c);
            return;
        }
        if (self->left == 0) {
            Free(self); // фаза не наступила за лимит — честный дроп, не emit
            return;
        }
        --self->left;
        EnqueueGameTick(&Dispatch, self);
    }

    static void EnqueueGameTick(void (*f)(void*) noexcept, void* c) noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueMainTick) {
            ::dota::detail::g_Api->Jobs_EnqueueMainTick(
                f, c, ::dota::detail::g_PluginOwnerToken);
        } else {
            f(c);
        }
    }

    static PhaseGateOp* Alloc(void (*f)(void*) noexcept, void* c,
                              uint8_t retries) noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaAlloc) {
            void* raw = ::dota::detail::g_Api->Crt_QuotaAlloc(
                sizeof(PhaseGateOp), alignof(PhaseGateOp));
            if (raw)
                return ::new (raw) PhaseGateOp{f, c, retries, 0};
        }
        // Квоты нет — статический пул: проверка фазы сохраняется.
        auto& slots = StaticGatePool<P>::Slots();
        for (auto& sl : slots) {
            bool expect = false;
            if (sl.used.compare_exchange_strong(expect, true,
                                                std::memory_order_acq_rel)) {
                return ::new (static_cast<void*>(sl.buf))
                    PhaseGateOp{f, c, retries, 1};
            }
        }
        return nullptr;
    }

    static void Free(PhaseGateOp* self) noexcept {
        if (!self)
            return;
        const bool was_static = self->from_static != 0;
        self->~PhaseGateOp();
        if (was_static) {
            auto& slots = StaticGatePool<P>::Slots();
            for (auto& sl : slots) {
                if (static_cast<void*>(sl.buf) == static_cast<void*>(self)) {
                    sl.used.store(false, std::memory_order_release);
                    return;
                }
            }
            return;
        }
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree)
            ::dota::detail::g_Api->Crt_QuotaFree(self, sizeof(PhaseGateOp),
                                                 alignof(PhaseGateOp));
    }
};

// Квота-независимый пул обёрток: когда Crt_QuotaAlloc недоступна или пуста,
// deferral всё равно идёт через PhaseGateOp (проверка фазы в Dispatch), а не
// прямым EnqueueGameTick без проверки. Слоты — статические, флаг занятости —
// atomic (без мьютексов, COFF-safe). Стоит после PhaseGateOp: static_assert
// ниже требует полный тип (MSVC откладывал проверку, GCC/Clang — нет).
template <TickPhase P>
struct StaticGatePool {
    struct Slot {
        std::atomic<bool> used{false};
        alignas(alignof(void*)) uint8_t buf[sizeof(void*) * 4]{};
    };
    static auto Slots() noexcept -> Slot (&)[8] {
        static Slot s[8]{};
        return s;
    }
    static_assert(sizeof(PhaseGateOp<P>) <= sizeof(void*) * 4,
                  "PhaseGateOp must fit the static slot");
};

} // namespace detail_phase

// Планировщик exec с привязкой к фазе P (affinity — игровой поток).
// Использование: collect_sender() | continues_on(Phase<Orders>()) | then(emit).
// Ордера внутри then() физически не могут уйти раньше фазы P: dispatch до
// них доходит только при совпадении маяка, проверка — в момент исполнения
// на игровом потоке, а не в момент постановки. Unknown — тоже мимо:
// строгий запрет выдачи вне P. Квота не влияет на гарантию: без квоты
// обёртка берётся из статического пула, а не исполняется напрямую.
template <TickPhase P>
struct PhaseScheduler {
    static constexpr bool kIsMainTick = true;
    // SAM-195: main-tick affinity, so PhaseScheduler satisfies
    // fn::Executor and rides ContinuesOn/Schedule like GameTick.
    static constexpr ::fn::exec::Affinity kAffinity =
        ::fn::exec::Affinity::MainTick;
    // Order-emission capability (task SAM-58 §5): only the Orders phase may
    // emit. This constant names the capability next to the gate; the
    // requires-constrained phased emission verbs take their scheduler
    // through fn::exec::detail::RequireCanEmitOrders (a Draw-phase chain
    // fails to compile) — SAM-60 scope, explicit §5 transfer; runtime
    // enforcement is in PhaseGate (Dispatch/SubmitPhased/FlushPhased admit
    // Orders only).
    static constexpr bool kCanEmitOrders = (P == TickPhase::Orders);
    static constexpr uint8_t kMaxRetries = 8;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (!fn)
            return;
        auto* op = detail_phase::PhaseGateOp<P>::Alloc(fn, ctx, kMaxRetries);
        if (!op) {
            // Квота и статический пул исчерпаны: исполнить без проверки
            // нельзя, честно дропаем (debug-диагностика, не emit).
            FN_ASSERT(false, "PhaseScheduler: gate pool exhausted");
            return;
        }
        detail_phase::PhaseGateOp<P>::EnqueueGameTick(
            &detail_phase::PhaseGateOp<P>::Dispatch, op);
    }

    constexpr bool operator==(const PhaseScheduler&) const noexcept = default;
};

// Draw ban (§5) as a type-level fact: only Orders carries the emission
// capability; every other phase (Draw included) does not. The
// requires-constrained phased emission verbs (SAM-60 scope, explicit §5
// transfer) additionally take their scheduler through
// fn::exec::detail::RequireCanEmitOrders.
static_assert(PhaseScheduler<TickPhase::Orders>::kCanEmitOrders,
              "only the Orders phase may emit orders");
static_assert(!PhaseScheduler<TickPhase::Draw>::kCanEmitOrders,
              "Draw-phase chains must not emit orders");
static_assert(!PhaseScheduler<TickPhase::Think>::kCanEmitOrders,
              "Think-phase chains must not emit orders");

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <TickPhase P>
constexpr PhaseScheduler<P> Phase() noexcept {
    return {};
}

// Выдача ордеров только в фазе Orders (строго: Unknown — не Orders).
// Очередь отложенных — у вызывающего (никакого скрытого состояния слоя):
// SubmitPhased кладёт ордер в pending, FlushPhased выдаёт накопленное,
// но только если маяк — Orders. Вне Orders ордер физически не уходит:
// либо откладывается, либо дропается по лимиту — но никогда не emit'ится.
class PhaseGate {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    template <typename PendingVec>
    static bool SubmitPhased(const OrderEvent& ev, PendingVec& pending,
                             int32_t priority = 0,
                             uint32_t ttl_ms = 500) noexcept {
        if (PhaseBeacon::Current() == TickPhase::Orders) {
            Emit(ev, priority, ttl_ms);
            return true;
        }
        pending.Push(ev);
        (void)priority;
        (void)ttl_ms;
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename PendingVec>
    static size_t FlushPhased(PendingVec& pending, int32_t priority = 0,
                              uint32_t ttl_ms = 500) noexcept {
        if (PhaseBeacon::Current() != TickPhase::Orders)
            return 0; // не фаза ордеров — физически не выдаём, очередь цела
        size_t n = 0;
        for (size_t i = 0; i < pending.Size(); ++i) {
            Emit(pending[i], priority, ttl_ms);
            ++n;
        }
        pending.Clear();
        return n;
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
    static void Emit(const OrderEvent& ev, int32_t priority, uint32_t ttl_ms) noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Order_Submit)
            ::dota::detail::g_Api->Order_Submit(ev, priority, ttl_ms);
    }
};

} // namespace dota
