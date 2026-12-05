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
// Полная форма M1 (хост-памп фаз, continues_on(Phase<Orders>()) без повторов)
// ждёт хост-вербов и здесь не эмулируется.

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <new>

namespace dota {

// Фаза тика Dota: решение считается в Think, ордера уходят только в Orders.
// Порядок объявления — порядок наступления в тике.
enum class TickPhase : uint8_t {
    Unknown = 0,
    PreUpdate = 1,
    Think = 2,
    Orders = 3,
    PostOrders = 4,
    Draw = 5,
};

// Явный маяк фазы. Выставляет драйвер тика плагина (единственное место,
// которое знает, где кончается Think и начинается окно ордеров). Трогает
// только игровой поток; Unknown = драйвер фаз не заведён (всё разрешено,
// как раньше).
class PhaseBeacon {
public:
    static TickPhase Current() noexcept { return s_phase_; }
    static void SetCurrent(TickPhase p) noexcept { s_phase_ = p; }

private:
    static inline TickPhase s_phase_ = TickPhase::Unknown;
};

namespace detail_phase {

// Bounded deferral обёртка: проверяет фазу в момент dispatch на игровом
// потоке. Не та фаза — перепостановка через GameTick (счётчик в обёртке,
// без скрытого глобального состояния). Лимит исчерпан — обёртка
// освобождается, продолжение не вызывается: фаза за 8 тиков так и не
// наступила = ошибка драйвера, молча emitir не в той фазе мы не будем.
template <TickPhase P>
struct PhaseGateOp {
    void (*fn)(void*) = nullptr;
    void* ctx = nullptr;
    uint8_t left = 0;

    static void Dispatch(void* raw) noexcept {
        auto* self = static_cast<PhaseGateOp*>(raw);
        const TickPhase now = PhaseBeacon::Current();
        if (now == P || now == TickPhase::Unknown) {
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

    static void Free(PhaseGateOp* self) noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree)
            ::dota::detail::g_Api->Crt_QuotaFree(self, sizeof(PhaseGateOp),
                                                 alignof(PhaseGateOp));
    }
};

} // namespace detail_phase

// Планировщик exec с привязкой к фазе P (affinity — игровой поток).
// Использование: collect_sender() | continues_on(Phase<Orders>()) | then(emit).
// Ордера внутри then() физически не могут уйти раньше фазы P: dispatch до
// них доходит только при совпадении маяка. Unknown-маяк = фазы не ведутся,
// поведение как GameTick.
template <TickPhase P>
struct PhaseScheduler {
    static constexpr bool kIsMainTick = true;
    static constexpr uint8_t kMaxRetries = 8;

    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (!fn)
            return;
        const TickPhase now = PhaseBeacon::Current();
        if (now == P || now == TickPhase::Unknown ||
            !::dota::detail::g_Api || !::dota::detail::g_Api->Crt_QuotaAlloc) {
            // Совпало (или квота недоступна — деградируем к GameTick, см. ниже).
            detail_phase::PhaseGateOp<P>::EnqueueGameTick(fn, ctx);
            return;
        }
        void* raw = ::dota::detail::g_Api->Crt_QuotaAlloc(
            sizeof(detail_phase::PhaseGateOp<P>), alignof(detail_phase::PhaseGateOp<P>));
        if (!raw) {
            detail_phase::PhaseGateOp<P>::EnqueueGameTick(fn, ctx);
            return;
        }
        auto* op = ::new (raw) detail_phase::PhaseGateOp<P>{fn, ctx, kMaxRetries};
        detail_phase::PhaseGateOp<P>::EnqueueGameTick(
            &detail_phase::PhaseGateOp<P>::Dispatch, op);
    }

    constexpr bool operator==(const PhaseScheduler&) const noexcept = default;
};

template <TickPhase P>
constexpr PhaseScheduler<P> Phase() noexcept {
    return {};
}

// Выдача ордеров только в фазе Orders. Очередь отложенных — у вызывающего
// (никакого скрытого состояния слоя): SubmitPhased кладёт ордер в pending,
// FlushPhased выдаёт накопленное, но только если маяк — Orders.
class PhaseGate {
public:
    template <typename PendingVec>
    static bool SubmitPhased(const OrderEvent& ev, PendingVec& pending,
                             int32_t priority = 0,
                             uint32_t ttl_ms = 500) noexcept {
        if (PhaseBeacon::Current() == TickPhase::Orders ||
            PhaseBeacon::Current() == TickPhase::Unknown) {
            Emit(ev, priority, ttl_ms);
            return true;
        }
        pending.Push(ev);
        (void)priority;
        (void)ttl_ms;
        return false;
    }

    template <typename PendingVec>
    static size_t FlushPhased(PendingVec& pending, int32_t priority = 0,
                              uint32_t ttl_ms = 500) noexcept {
        if (PhaseBeacon::Current() != TickPhase::Orders &&
            PhaseBeacon::Current() != TickPhase::Unknown)
            return 0; // не фаза ордеров — физически не выдаём, очередь цела
        size_t n = 0;
        for (size_t i = 0; i < pending.Size(); ++i) {
            Emit(pending[i], priority, ttl_ms);
            ++n;
        }
        pending.Clear();
        return n;
    }

private:
    static void Emit(const OrderEvent& ev, int32_t priority, uint32_t ttl_ms) noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Order_Submit)
            ::dota::detail::g_Api->Order_Submit(ev, priority, ttl_ms);
    }
};

} // namespace dota
