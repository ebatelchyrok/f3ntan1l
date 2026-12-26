#pragma once

// SAM-122: ожидание как sender (дизайн: docs/sdk_v4_runtime_and_dx.md §2.8).
// Channel<T, N, Kind> — ограниченная очередь «воркеры -> игровой поток» без
// аллокаций; Event — одноразовый флаг; CountdownLatch — счётный барьер. Блокирующих
// Wait/Recv в сигнатурах нет: всё ожидание — sender на планировщике
// получателя (по умолчанию GameTickScheduler), закрытие — stopped.
// Без исключений, RTTI, TLS, аллокаций; Direct и COFF; новые externals не
// вводятся (только <atomic>, _mm_pause и хост-очередь планировщиков).

#include "fn/exec_core.hpp"

namespace fn {
namespace sync_detail {

// Короткий guard-спин без yield: секции под ним — десятки инструкций
// (индексы/счётчики/указатели), владение никогда не пересекает границу
// задачи, поэтому помогать пулу здесь нечем — только _mm_pause.
// Порядок: Enter — acquire, Exit — release (всё общее состояние только под guard).
class Guard {
    mutable std::atomic_flag flag_ = ATOMIC_FLAG_INIT;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    void Enter() const noexcept {
        while (flag_.test_and_set(std::memory_order_acquire)) {
            _mm_pause();
        }
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Exit() const noexcept { flag_.clear(std::memory_order_release); }
};

// Узел официанта: живёт внутри op потребителя. Op лежит в блоке AsyncSlot
// или AwaitOpBlock, который держится op-refcount'ом до ровно одного
// терминального вызова (SetValue/SetError/SetStopped) — см. SlotShared и
// AwaitHead. Поэтому producer и dispatch трогают узел безопасно: pop из
// очереди (под guard) безвозвратно отвязывает узел до постановки dispatch
// в хост-очередь, а деструктор op отвязывает только ещё связанный узел.
// Видимость между producer и dispatch переносит хост-очередь планировщика
// (тот же край, что у ContinuesOnState::Dispatch).
struct WaiterLink {
    WaiterLink* next = nullptr;
    WaiterLink* prev = nullptr; // двусвязность — Unlink за O(1), без
                                // линейного прохода под чужим guard'ом
    bool        linked = false; // только под guard владельца очереди
    void*       owner = nullptr; // op*; ставит Start перед Link
    void (*dispatch)(void*) noexcept = nullptr; // терминал op; ставит Start
    // Постановка dispatch на планировщик получателя; ставит Start
    // (стирает Sched op'а: producer типа op не знает).
    void (*enqueue)(WaiterLink*) noexcept = nullptr;
};

// Очередь официантов: связный список. Все методы — только под guard'ом
// объекта-владельца (свой guard не берут).
struct WaitQueue {
    WaiterLink* head_ = nullptr;
    WaiterLink* tail_ = nullptr;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Link(WaiterLink* w) noexcept {
        w->next   = nullptr;
        w->prev   = tail_;
        w->linked = true;
        if (tail_) {
            tail_->next = w;
        } else {
            head_ = w;
        }
        tail_ = w;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Unlink(WaiterLink* w) noexcept {
        if (!w->linked) {
            return;
        }
        if (w->prev) {
            w->prev->next = w->next;
        } else {
            head_ = w->next;
        }
        if (w->next) {
            w->next->prev = w->prev;
        } else {
            tail_ = w->prev;
        }
        w->next   = nullptr;
        w->prev   = nullptr;
        w->linked = false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    WaiterLink* PopOne() noexcept {
        WaiterLink* w = head_;
        if (w) {
            head_ = w->next;
            if (head_) {
                head_->prev = nullptr;
            } else {
                tail_ = nullptr;
            }
            w->next   = nullptr;
            w->prev   = nullptr;
            w->linked = false;
        }
        return w;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    WaiterLink* StealAll() noexcept {
        WaiterLink* h = head_;
        for (WaiterLink* c = h; c; c = c->next) {
            c->linked = false;
            c->prev   = nullptr;
        }
        head_ = tail_ = nullptr;
        return h;
    }
};

// Узел ожидания с env получателя (для EnqueueVia — планировщик получателя).
struct SignalNode : WaiterLink {
    exec::detail::Env env{};
};

} // namespace sync_detail

// Топология канала: контракт вызывающего для аудита (Spsc — ровно один
// producer, Mpsc — много). Очередь корректна в обоих режимах под одним
// guard'ом; Kind фиксирует топологию в типе, а не ветвит реализацию.
enum class ChannelKind : uint8_t { Spsc = 0, Mpsc = 1 };

// Ограниченный канал воркеры -> игровой поток без аллокаций (SAM-122).
// TrySend — никогда не ждёт (false при переполнении или после Close).
// Ожидание — sender: co_await ch.Recv() в dota::Task или ch.RecvSender()
// в цепочках exec/AsyncSlot; доставка — на планировщике получателя
// (по умолчанию GameTickScheduler). Закрытие будит всех ждущих stopped;
// буферизованные сообщения при этом всё ещё вычитываются (drain, затем stopped).
// Канал обязан пережить все свои op (член плагина; op — в слотах/фреймах).
template <typename T, size_t N, ChannelKind Kind = ChannelKind::Spsc>
class Channel {
    static_assert(!std::is_void_v<T>,
                  "fn::Channel payload must not be void (Event/CountdownLatch cover pure signalling)");
    static_assert(N > 0, "fn::Channel capacity must be at least 1");
    static_assert(std::is_nothrow_move_constructible_v<T> ||
                      std::is_nothrow_copy_constructible_v<T>,
                  "fn::Channel moves (or nothrow-copies) payloads into waiter/ring slots: "
                  "COFF has no exceptions");
    static_assert(Kind == ChannelKind::Spsc || Kind == ChannelKind::Mpsc,
                  "fn::Channel kind is Spsc or Mpsc");

public:
    // Узел ожидания с полезной нагрузкой: тип фиксирован каналом, поэтому
    // producer заполняет payload без знания типа op (тот — в owner/dispatch).
    struct WaiterNode : sync_detail::SignalNode {
        exec::detail::ValueSlot<T> payload{}; // заполняет producer под guard до dispatch
    };

    template <typename Sched, typename Rcvr>
    struct RecvOp {
        Channel* ch_;
        WaiterNode       node_{};
        Rcvr             rcvr_;
        // Кому отдана донация на время pending (handle продюсера, 0 — нет).
        // Один эпизод на ожидание: снимается в Dispatch либо в деструкторе
        // при отмене до доставки (хост считает доноров — чужие целы).
        uint64_t         boosted_to_ = 0;
        exec::detail::Env env_;

        RecvOp(Channel* ch, Rcvr rcvr) noexcept
            : ch_(ch), rcvr_(std::move(rcvr)), env_(exec::detail::GetEnvOf(rcvr_)) {
            node_.env = env_;
        }

        RecvOp(const RecvOp&) = delete;
        RecvOp& operator=(const RecvOp&) = delete;
        RecvOp(RecvOp&&) = delete;
        RecvOp& operator=(RecvOp&&) = delete;

        ~RecvOp() noexcept {
            // Обычно узел уже отвязан producer'ом (pop под guard до dispatch).
            // Ветвь — для op, уничтоженного до Start или после inline-завершения.
            bool was_linked = false;
            ch_->guard_.Enter();
            if (node_.linked) {
                ch_->waiters_.Unlink(&node_);
                was_linked = true;
            }
            ch_->guard_.Exit();
            // Отмена до доставки: pending так и не дождался значения —
            // снимаем свою донацию с продюсера (один эпизод на ожидание).
            if (was_linked && boosted_to_ != 0) {
                const auto* a = ::dota::detail::g_Api;
                if (a && a->Jobs_UnboostTask)
                    a->Jobs_UnboostTask(boosted_to_);
                boosted_to_ = 0;
            }
        }

        // What: снять одну донацию с продюсера (один эпизод ожидания).
        // Low-level: один верб Jobs_UnboostTask по handle; 0 — no-op.
        // Cost: один предикат + верб, без локов и аллокаций.
        // Thread: воркер пула (Dispatch/деструктор) либо игровой поток (Dispatch).
        // Unit: —
        // Thread level: Game
        // Phase: —
        // Price: один предикат + верб, без локов и аллокаций.
        // Source: —
        // Since: —
        static void Undonate(uint64_t holder) noexcept {
            if (holder == 0)
                return;
            const auto* a = ::dota::detail::g_Api;
            if (a && a->Jobs_UnboostTask)
                a->Jobs_UnboostTask(holder);
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<RecvOp*>(ctx);
            // Доставка (значением, закрытием либо stop): эпизод ожидания
            // закрыт — донация продюсеру больше не нужна.
            if (self->boosted_to_ != 0) {
                Undonate(self->boosted_to_);
                self->boosted_to_ = 0;
            }
            if (exec::detail::IsStopRequested(self->env_)) {
                self->rcvr_.SetStopped();
                return;
            }
            // Пустой payload = разбужен закрытием (Close крадёт только ещё
            // не получивших сообщение): закрытие — это stopped. Заполненный
            // payload вычитывается и после Close (drain).
            if (!self->node_.payload.has) {
                self->rcvr_.SetStopped();
                return;
            }
            // TakeFrom отдаёт владение (nothrow по трейтам T, см. PlaceInto),
            // остаток moved-from умирает со слотом.
            self->rcvr_.SetValue(Channel::TakeFrom(self->node_.payload));
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        static void EnqueueLink(sync_detail::WaiterLink* w) noexcept {
            auto* node = static_cast<WaiterNode*>(w);
            Sched sched{};
            exec::detail::EnqueueVia(sched, node->dispatch, node->owner, node->env);
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void Start() noexcept {
            if (exec::detail::IsStopRequested(env_)) {
                rcvr_.SetStopped();
                return;
            }
            if (exec::detail::IsExpired(env_)) {
                rcvr_.SetError(exec::ExecError::DeadlineExceeded);
                return;
            }
            ch_->guard_.Enter();
            // Инвариант producer'а: ждущие есть только при пустом кольце,
            // поэтому наличие данных исключает очередь — забираем inline.
            // Перекладка — гарантированно nothrow (см. PlaceInto), секция
            // guard'а остаётся короткой независимо от тяжести T.
            if (ch_->count_ > 0) {
                T v = Channel::TakeFrom(ch_->slots_[ch_->head_]);
                // Возвращаем слот в «пусто»: has=false, moved-from уничтожен.
                ch_->slots_[ch_->head_].Reset();
                ch_->head_ = (ch_->head_ + 1) % N;
                --ch_->count_;
                ch_->guard_.Exit();
                rcvr_.SetValue(std::move(v));
                return;
            }
            if (ch_->closed_) {
                ch_->guard_.Exit();
                rcvr_.SetStopped();
                return;
            }
            // SAM-163 (R-03): наследование через Channel — уходя в pending,
            // донируем свой эффективный приоритет задаче-продюсеру (зеркало
            // holder_task_ у fn::Mutex). Верб — вне guard (хост-очередь под
            // спином не зовём); доставка, успевшая в окно, ловится
            // перепроверкой ниже и гасит донацию сразу.
            const uint64_t prod =
                ch_->producer_task_.load(std::memory_order_acquire);
            ch_->guard_.Exit();
            uint64_t donated = 0;
            if (prod != 0) {
                const auto* a = ::dota::detail::g_Api;
                if (a && a->Jobs_CurrentTask && a->Jobs_BoostTask &&
                    prod != a->Jobs_CurrentTask()) {
                    a->Jobs_BoostTask(prod);
                    donated = prod;
                }
            }
            ch_->guard_.Enter();
            if (ch_->count_ > 0) {
                T v = Channel::TakeFrom(ch_->slots_[ch_->head_]);
                ch_->slots_[ch_->head_].Reset();
                ch_->head_ = (ch_->head_ + 1) % N;
                --ch_->count_;
                ch_->guard_.Exit();
                Undonate(donated);
                rcvr_.SetValue(std::move(v));
                return;
            }
            if (ch_->closed_) {
                ch_->guard_.Exit();
                Undonate(donated);
                rcvr_.SetStopped();
                return;
            }
            node_.owner    = this;
            node_.dispatch = &RecvOp::Dispatch;
            node_.enqueue  = &RecvOp::EnqueueLink;
            boosted_to_    = donated;
            ch_->waiters_.Link(&node_);
            ch_->guard_.Exit();
            // Pending: ровно один терминальный вызов придёт из producer
            // (Dispatch со значением) или из Close (Dispatch с пустым payload).
        }
    };

    template <typename Sched>
    struct RecvSenderT : exec::detail::SenderTag {
        using value_type = T;
        using error_type = exec::ExecError;
        static constexpr bool kNeedsMainTick = Sched::kIsMainTick;
        Channel* ch_ = nullptr;

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Rcvr>
        RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
            return RecvOp<Sched, Rcvr>{ch_, std::move(rcvr)};
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Rcvr>
        RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
            return RecvOp<Sched, Rcvr>{ch_, std::move(rcvr)};
        }
    };

    Channel() noexcept = default;
    Channel(const Channel&) = delete;
    Channel& operator=(const Channel&) = delete;

    // Никогда не ждёт: false — кольцо полно или канал закрыт (fail-closed).
    // Всё общее состояние — под guard (acquire/release на нём).
    // requires фиксируют nothrow-гарантию каждой перегрузки: конструктор
    // пользователя отрабатывает в стековый temp вне guard'а (см. PushImpl),
    // под guard'ом — только nothrow-перекладка через PlaceInto.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool TrySend(const T& v) noexcept
        requires std::is_nothrow_copy_constructible_v<T> {
        return PushImpl(v);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool TrySend(T&& v) noexcept
        requires std::is_nothrow_move_constructible_v<T> {
        return PushImpl(std::move(v));
    }

    // Sender приёма на планировщике получателя (по умолчанию — игровой поток).
    // co_await — в dota::Task; композиция — через exec-адаптеры и AsyncSlot.
    // Sched без kIsMainTick (пул) Task'ом не await'ится (static_assert там),
    // но едет через AsyncSlot со спином на IsReady.
    template <typename Sched = exec::GameTickScheduler>
    auto RecvSender(Sched = {}) noexcept {
        return RecvSenderT<Sched>{{}, this};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    auto Recv() noexcept { return RecvSender(); }

    // Закрытие: новые TrySend — false; ждущие будятся stopped (ровно по
    // одному терминальному вызову через их же Dispatch с пустым payload);
    // буфер дренируется обычным Recv. Хост-верб под guard'ом не зовём:
    // крадём список, отпускаем, потом enqueue.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Close() noexcept {
        sync_detail::WaiterLink* stolen = nullptr;
        guard_.Enter();
        if (!closed_) {
            closed_ = true;
            stolen  = waiters_.StealAll();
        }
        guard_.Exit();
        for (sync_detail::WaiterLink* w = stolen; w;) {
            sync_detail::WaiterLink* nx = w->next;
            w->enqueue(w);
            w = nx;
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsClosed() const noexcept {
        guard_.Enter();
        const bool c = closed_;
        guard_.Exit();
        return c;
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
    // Перекладка stack-temp в занятый слот (только под guard): выбор —
    // по трейтам T, обе ветви nothrow (гарантия — в requires на TrySend).
    // Произвольный ctor пользователя сюда не попадает никогда.
    static void PlaceInto(exec::detail::ValueSlot<T>& dst,
                          exec::detail::ValueSlot<T>& src) noexcept {
        if constexpr (std::is_nothrow_move_constructible_v<T>) {
            dst.Emplace(std::move(*src.Ptr()));
        } else {
            dst.Emplace(static_cast<const T&>(*src.Ptr()));
        }
    }

    // Обратная перекладка из слота (под guard — в Start, вне guard —
    // в Dispatch): та же nothrow-гарантия, что у PlaceInto.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static T TakeFrom(exec::detail::ValueSlot<T>& src) noexcept {
        if constexpr (std::is_nothrow_move_constructible_v<T>) {
            return src.Take();
        } else {
            return static_cast<const T&>(*src.Ptr());
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U>
    bool PushImpl(U&& u) noexcept {
        // Пользовательский ctor (копия/перемещение из аргумента) работает
        // в стековый temp ВНЕ guard'а; под guard'ом — только nothrow-
        // перекладка через PlaceInto. Критическая секция — десятки
        // инструкций независимо от тяжести T.
        exec::detail::ValueSlot<T> tmp;
        tmp.Emplace(std::forward<U>(u));
        sync_detail::WaiterLink* ready = nullptr;
        guard_.Enter();
        if (closed_) {
            guard_.Exit();
            return false;
        }
        // Ждущие есть только при пустом кольце: прямая передача в голову очереди.
        if (sync_detail::WaiterLink* w = waiters_.PopOne()) {
            PlaceInto(static_cast<WaiterNode*>(w)->payload, tmp);
            ready = w;
            guard_.Exit();
        } else if (count_ < N) {
            PlaceInto(slots_[(head_ + count_) % N], tmp);
            ++count_;
            guard_.Exit();
        } else {
            guard_.Exit();
            return false;
        }
        // SAM-163 (R-03): фиксируем задачу-продюсера для донации ждущих
        // (RecvOp::Start читает её, уходя в pending). Только nonzero: send
        // вне пула чужую донационную цель не затирает.
        if (const uint64_t prod = CurrentTask(); prod != 0)
            producer_task_.store(prod, std::memory_order_release);
        // Доставка вне guard: планировщик получателя стёрт в node->enqueue.
        if (ready) {
            ready->enqueue(ready);
        }
        return true;
    }

    // What: handle текущей задачи пула (0 вне пула/без верба) для producer_task_.
    // Low-level: один верб Jobs_CurrentTask (чтение TLS хоста), своих externals нет.
    // Cost: один предикат + верб на успешный push, без локов и аллокаций.
    // Thread: задача пула внутри TrySend; вне пула возвращает 0 (не затирает).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: один предикат + верб на успешный push, без локов и аллокаций.
    // Source: —
    // Since: —
    static uint64_t CurrentTask() noexcept {
        const auto* api = ::dota::detail::g_Api;
        if (api && api->Jobs_CurrentTask)
            return api->Jobs_CurrentTask();
        return 0;
    }

    mutable sync_detail::Guard guard_;
    exec::detail::ValueSlot<T> slots_[N]{};
    sync_detail::WaitQueue     waiters_;
    // Задача пула, последней успешно положившей сообщение (handle через
    // Jobs_CurrentTask; 0 — пусто либо продюсер вне пула). Ждущий читает её,
    // уходя в pending, и донирует свой эффективный приоритет (Jobs_BoostTask),
    // снимает донацию в Dispatch/деструкторе (Jobs_UnboostTask). Stale-handle
    // отбрасывает хост. Без вербов — обычный suspend без донации.
    std::atomic<uint64_t> producer_task_{0};
    size_t head_    = 0;      // индекс следующего чтения (только под guard)
    size_t count_   = 0;      // занято слотов (только под guard)
    bool   closed_  = false;  // только под guard
};

// Одноразовый флаг как sender (SAM-122): Fire будит всех ждущих ровно один
// раз; опоздавшие завершаются inline. Повторный Fire — no-op.
class Event {
public:
    template <typename Sched, typename Rcvr>
    struct WaitOp {
        Event*           ev_;
        sync_detail::SignalNode node_{};
        Rcvr             rcvr_;
        exec::detail::Env env_;

        WaitOp(Event* ev, Rcvr rcvr) noexcept
            : ev_(ev), rcvr_(std::move(rcvr)), env_(exec::detail::GetEnvOf(rcvr_)) {
            node_.env = env_;
        }

        WaitOp(const WaitOp&) = delete;
        WaitOp& operator=(const WaitOp&) = delete;
        WaitOp(WaitOp&&) = delete;
        WaitOp& operator=(WaitOp&&) = delete;

        ~WaitOp() noexcept {
            ev_->guard_.Enter();
            if (node_.linked) {
                ev_->waiters_.Unlink(&node_);
            }
            ev_->guard_.Exit();
        }

        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<WaitOp*>(ctx);
            if (exec::detail::IsStopRequested(self->env_)) {
                self->rcvr_.SetStopped();
                return;
            }
            self->rcvr_.SetValue();
        }

        static void EnqueueLink(sync_detail::WaiterLink* w) noexcept {
            auto* node = static_cast<sync_detail::SignalNode*>(w);
            Sched sched{};
            exec::detail::EnqueueVia(sched, node->dispatch, node->owner, node->env);
        }

        void Start() noexcept {
            if (exec::detail::IsStopRequested(env_)) {
                rcvr_.SetStopped();
                return;
            }
            if (exec::detail::IsExpired(env_)) {
                rcvr_.SetError(exec::ExecError::DeadlineExceeded);
                return;
            }
            ev_->guard_.Enter();
            if (ev_->set_) {
                ev_->guard_.Exit();
                rcvr_.SetValue();
                return;
            }
            node_.owner    = this;
            node_.dispatch = &WaitOp::Dispatch;
            node_.enqueue  = &WaitOp::EnqueueLink;
            ev_->waiters_.Link(&node_);
            ev_->guard_.Exit();
        }
    };

    template <typename Sched>
    struct WaitSenderT : exec::detail::SenderTag {
        using value_type = void;
        using error_type = exec::ExecError;
        static constexpr bool kNeedsMainTick = Sched::kIsMainTick;
        Event* ev_ = nullptr;

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Rcvr>
        WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
            return WaitOp<Sched, Rcvr>{ev_, std::move(rcvr)};
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Rcvr>
        WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
            return WaitOp<Sched, Rcvr>{ev_, std::move(rcvr)};
        }
    };

    Event() noexcept = default;
    Event(const Event&) = delete;
    Event& operator=(const Event&) = delete;

    // Одноразовое срабатывание: крадём всех ждущих (ровно по одному
    // терминальному вызову), флаг остаётся set навсегда.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Fire() noexcept {
        sync_detail::WaiterLink* stolen = nullptr;
        guard_.Enter();
        if (!set_) {
            set_   = true;
            stolen = waiters_.StealAll();
        }
        guard_.Exit();
        for (sync_detail::WaiterLink* w = stolen; w;) {
            sync_detail::WaiterLink* nx = w->next;
            w->enqueue(w);
            w = nx;
        }
    }

    template <typename Sched = exec::GameTickScheduler>
    auto Wait(Sched = {}) noexcept {
        return WaitSenderT<Sched>{{}, this};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsSet() const noexcept {
        guard_.Enter();
        const bool s = set_;
        guard_.Exit();
        return s;
    }

private:
    mutable sync_detail::Guard guard_;
    sync_detail::WaitQueue     waiters_;
    bool set_ = false; // только под guard
};

// Счётный барьер как sender (SAM-122): Wait завершается, когда счётчик
// дойдёт до нуля. Одноразовый (сброса нет): CountdownLatch(0) отпущен сразу.
class CountdownLatch {
public:
    template <typename Sched, typename Rcvr>
    struct WaitOp {
        CountdownLatch*           latch_;
        sync_detail::SignalNode node_{};
        Rcvr             rcvr_;
        exec::detail::Env env_;

        WaitOp(CountdownLatch* latch, Rcvr rcvr) noexcept
            : latch_(latch), rcvr_(std::move(rcvr)), env_(exec::detail::GetEnvOf(rcvr_)) {
            node_.env = env_;
        }

        WaitOp(const WaitOp&) = delete;
        WaitOp& operator=(const WaitOp&) = delete;
        WaitOp(WaitOp&&) = delete;
        WaitOp& operator=(WaitOp&&) = delete;

        ~WaitOp() noexcept {
            latch_->guard_.Enter();
            if (node_.linked) {
                latch_->waiters_.Unlink(&node_);
            }
            latch_->guard_.Exit();
        }

        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<WaitOp*>(ctx);
            if (exec::detail::IsStopRequested(self->env_)) {
                self->rcvr_.SetStopped();
                return;
            }
            self->rcvr_.SetValue();
        }

        static void EnqueueLink(sync_detail::WaiterLink* w) noexcept {
            auto* node = static_cast<sync_detail::SignalNode*>(w);
            Sched sched{};
            exec::detail::EnqueueVia(sched, node->dispatch, node->owner, node->env);
        }

        void Start() noexcept {
            if (exec::detail::IsStopRequested(env_)) {
                rcvr_.SetStopped();
                return;
            }
            if (exec::detail::IsExpired(env_)) {
                rcvr_.SetError(exec::ExecError::DeadlineExceeded);
                return;
            }
            latch_->guard_.Enter();
            if (latch_->count_ == 0) {
                latch_->guard_.Exit();
                rcvr_.SetValue();
                return;
            }
            node_.owner    = this;
            node_.dispatch = &WaitOp::Dispatch;
            node_.enqueue  = &WaitOp::EnqueueLink;
            latch_->waiters_.Link(&node_);
            latch_->guard_.Exit();
        }
    };

    template <typename Sched>
    struct WaitSenderT : exec::detail::SenderTag {
        using value_type = void;
        using error_type = exec::ExecError;
        static constexpr bool kNeedsMainTick = Sched::kIsMainTick;
        CountdownLatch* latch_ = nullptr;

        // What: binds a receiver to this latch, producing the wait operation.
        // Low-level: constructs WaitOp over the latch and the receiver env.
        // Cost: no allocation; Links the waiter node under the guard on Start.
        // Thread: any thread; completion fires on the receiver scheduler.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: Cheap — no allocation; Links the waiter node under the guard on Start.
        // Source: —
        // Since: —
        template <typename Rcvr>
        WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
            return WaitOp<Sched, Rcvr>{latch_, std::move(rcvr)};
        }

        // What: binds a receiver to this latch, producing the wait operation.
        // Low-level: constructs WaitOp over the latch and the receiver env.
        // Cost: no allocation; Links the waiter node under the guard on Start.
        // Thread: any thread; completion fires on the receiver scheduler.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: Cheap — no allocation; Links the waiter node under the guard on Start.
        // Source: —
        // Since: —
        template <typename Rcvr>
        WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
            return WaitOp<Sched, Rcvr>{latch_, std::move(rcvr)};
        }
    };

    explicit CountdownLatch(uint32_t n) noexcept : count_(n) {}
    CountdownLatch(const CountdownLatch&) = delete;
    CountdownLatch& operator=(const CountdownLatch&) = delete;

    // Последний пришедший будит всех ждущих (ровно по одному терминалу).
    // Лишние вызовы после нуля — no-op.
    // What: decrements the barrier; the last arrival wakes all waiters.
    // Low-level: guard-protected counter decrement, StealAll + enqueue.
    // Cost: no allocation; one guard spin, dispatches run on waiters' schedulers.
    // Thread: any thread; extra calls past zero are no-op.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one guard spin, dispatches run on waiters' schedulers.
    // Source: —
    // Since: —
    void CountDown() noexcept {
        sync_detail::WaiterLink* stolen = nullptr;
        guard_.Enter();
        if (count_ > 0 && --count_ == 0) {
            stolen = waiters_.StealAll();
        }
        guard_.Exit();
        for (sync_detail::WaiterLink* w = stolen; w;) {
            sync_detail::WaiterLink* nx = w->next;
            w->enqueue(w);
            w = nx;
        }
    }

    template <typename Sched = exec::GameTickScheduler>
    auto Wait(Sched = {}) noexcept {
        return WaitSenderT<Sched>{{}, this};
    }

    // What: returns the current barrier counter (arrivals still missing).
    // Low-level: guard-protected load of count_.
    // Cost: no allocation; one guard acquire/release pair.
    // Thread: any thread; racy by design (snapshot for orchestration only).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one guard acquire/release pair.
    // Source: —
    // Since: —
    uint32_t Count() const noexcept {
        guard_.Enter();
        const uint32_t c = count_;
        guard_.Exit();
        return c;
    }

private:
    mutable sync_detail::Guard guard_;
    sync_detail::WaitQueue     waiters_;
    uint32_t count_; // только под guard
};

} // namespace fn
