#pragma once

// SAM-57: Jobs ABI v2 — три равноправных слоя, без фасадов.
//
// Поправка владельца: никаких толстых фасадов. Каждый слой ниже — полный:
// эталонный скрипт пишется (а) целиком на low-level, (б) целиком на core,
// (в) смесью — без костылей.
//
// Слой 1 — low-level (`dota::jobs::ll`): прямые типизированные вызовы вербов
// 1:1, хэндлы и их внутренности открыты (dota::JobsTaskDesc, dota::Lane,
// dota::JobsPoolInfo из <dota/jobs_abi.hpp>).
// Слой 2 — core (`dota::jobs`): тонкие прозрачные типы над тем же ABI
// (видно, во что разворачивается; ноль скрытых аллокаций и состояния).
// Слой 3 — opt-in (`dota::jobs::opt`): сахар поверх; каждая операция снабжена
// low-level эквивалентом в комментарии.

#include "dota/detail/abi_autogen.hpp"
#include "dota/jobs_abi.hpp"
#include "fn/crt.hpp"

namespace dota::jobs::ll {

// Игровой поток? Без верба (старый хост, тесты без привязки) — true:
// задач без пула не существует, всё уже на игровом потоке.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool is_main_thread() noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_IsMainThread)
        return true;
    return detail::g_Api->Jobs_IsMainThread();
}

// Диагностика правила SAM-84: сущности читаются только из игрового потока.
// Нарушение с воркера — FN_ASSERT хоста; без верба — no-op.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void assert_main_thread(const char* op) noexcept {
    if (!is_main_thread())
        FN_ASSERT(false, op);
}

// Тонкая 1:1 обёртка: верб есть — вызываем, нет — честный fallback (false/0).
// What: снимок состояния пула (число воркеров, очереди, флаги потоков).
// Low-level: прямое чтение CoreApiTable->Jobs_PoolInfo с проверкой на nullptr.
// Cost: один верб + старт пула при первом вызове; O(воркеры).
// Thread: любой поток; вне пула worker_index = kNoWorker.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один верб + старт пула при первом вызове; O(воркеры).
// Source: —
// Since: —
inline bool pool_info(JobsPoolInfo* out) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_PoolInfo || !out)
        return false;
    detail::g_Api->Jobs_PoolInfo(out);
    return true;
}

// Тонкая 1:1 обёртка: верб есть — вызываем, нет — честный fallback (false).
// What: счётчики исполнителя в профиль — кражи, простои воркеров, глубина дек.
// Low-level: прямое чтение CoreApiTable->Jobs_PoolStats с проверкой на nullptr.
// Cost: один верб; relaxed-счётчики + max глубины дек под мьютексом.
// Thread: любой поток; под гонкой приблизительно, в покое точно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: один верб; relaxed-счётчики + max глубины дек под мьютексом.
// Source: —
// Since: —
inline bool pool_stats(JobsPoolStats* out) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_PoolStats || !out)
        return false;
    detail::g_Api->Jobs_PoolStats(out);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_Spawn)
        return kInvalidJob;
    return detail::g_Api->Jobs_Spawn(&desc);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void join2(JobHandle a, JobHandle b) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_Join2)
        return;
    detail::g_Api->Jobs_Join2(a, b);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ScopeId scope_enter(uint64_t owner_token) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_ScopeEnter)
        return kInvalidScope;
    return detail::g_Api->Jobs_ScopeEnter(owner_token);
}

// true = scope дренирован и закрыт; false = карантин хоста (задачи живы):
// память плагина освобождать и выгружать модуль нельзя, добьёт CancelByOwner.
// Пула/верба нет → true: дренировать нечего (задач без пула не существует),
// карантин возможен только когда верб есть и вернул false.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool scope_exit(ScopeId scope) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_ScopeExit)
        return true;
    return detail::g_Api->Jobs_ScopeExit(scope);
}

// Сырой ParallelFor с min_batch-подсказкой (п.5): вор хоста не делит интервал
// мельче min_batch; 0 = эвристика хоста. Без верба Ex — честный fallback на
// старый Jobs_ParallelFor (подсказка игнорируется, семантика та же).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void parallel_for_ex(uint32_t count, void (*fn)(void* ctx, uint32_t idx),
                            void* ctx, uint32_t min_batch) noexcept {
    if (!detail::g_Api)
        return;
    if (detail::g_Api->Jobs_ParallelForEx) {
        detail::g_Api->Jobs_ParallelForEx(count, fn, ctx, min_batch);
        return;
    }
    if (detail::g_Api->Jobs_ParallelFor)
        detail::g_Api->Jobs_ParallelFor(count, fn, ctx);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool yield_now() noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_YieldNow)
        return false;
    return detail::g_Api->Jobs_YieldNow();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t now_ns() noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_NowNs)
        return 0;
    return detail::g_Api->Jobs_NowNs();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t tick_remaining_ns() noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_TickRemainingNs)
        return 0;
    return detail::g_Api->Jobs_TickRemainingNs();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_SnapshotAcquire)
        return kInvalidSnap;
    return detail::g_Api->Jobs_SnapshotAcquire(tick);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void snapshot_release(SnapHandle snap) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_SnapshotRelease)
        return;
    detail::g_Api->Jobs_SnapshotRelease(snap);
}

// LaneSubmit: полоса — явный параметр (единственный источник правды),
// desc.lane игнорируется хостом. Spawn, наоборот, читает desc.lane.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_LaneSubmit)
        return kInvalidJob;
    return detail::g_Api->Jobs_LaneSubmit(static_cast<uint8_t>(lane), &desc);
}

// Причина последнего отказа spawn/lane_submit на этом потоке
// (None/Busy/Expired/NoPool/BadDesc). Без верба (старый хост) — None,
// плагин работает без изменений. Low-level эквивалент: прямое чтение
// CoreApiTable->Jobs_LastRejectReason с проверкой на nullptr.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline RejectReason last_reject_reason() noexcept {
    if (!detail::g_Api || !detail::g_Api->Jobs_LastRejectReason)
        return RejectReason::None;
    return static_cast<RejectReason>(
        detail::g_Api->Jobs_LastRejectReason());
}

} // namespace dota::jobs::ll

namespace dota::jobs {

// Полосы как именованные константы — до LaneOf/TaskDesc: `;`-строки сбрасывают
// буфер парсера docs-чека, и док-блоки ниже аттачатся к своим функциям.
inline constexpr Lane kCritical = Lane::Critical;
inline constexpr Lane kDefault = Lane::Default;
inline constexpr Lane kBackground = Lane::Background;
inline constexpr Lane kInherit = Lane::Inherit;

// What: транспортная полоса для логического приоритета (SAM-163, R-02).
// Low-level: чистый switch над TaskPriority, хоста не касается.
// Cost: constexpr, ноль на рантайме.
// Thread: любой.
// Объявлен до TaskDesc: WithPriority использует его (MSVC C3861 иначе).
// Unit: —
// Thread level: Any
// Phase: —
// Price: constexpr, ноль на рантайме.
// Source: —
// Since: —
inline constexpr Lane LaneOf(TaskPriority p) noexcept {
    switch (p) {
    case TaskPriority::Reflex:
        return Lane::Critical;
    case TaskPriority::Tactic:
    case TaskPriority::Strategy:
        return Lane::Default;
    case TaskPriority::Background:
        return Lane::Background;
    }
    return Lane::Default;
}

// Core: те же вербы, тот же ABI-под. TaskDesc — JobsTaskDesc с именованными
// конструкторами (развёртка видна: каждое поле задаётся явно, как в struct).
struct TaskDesc : JobsTaskDesc {
    // What: задача на внешнем ctx (памятью владеет модуль); полоса Inherit.
    // Low-level: JobsTaskDesc с fn/ctx/owner и lane = Inherit (хост резолвит
    // в полосу создателя либо Default вне пула).
    // Cost: ноль (заполнение struct).
    // Thread: любой (полоса применяется хостом при Spawn/LaneSubmit).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль (заполнение struct).
    // Source: —
    // Since: —
    static TaskDesc Single(void (*fn)(void*), void* ctx,
                           uint64_t owner) noexcept {
        TaskDesc d{};
        d.fn = fn;
        d.ctx = ctx;
        d.owner_token = owner;
        d.lane = static_cast<uint8_t>(Lane::Inherit);
        return d;
    }
    // What: задача с inline-состоянием (до 64 байт); полоса Inherit.
    // Low-level: JobsTaskDesc с копией bytes в state/state_size, ctx не нужен.
    // Cost: ноль (копия до 64 байт на стеке вызывающего).
    // Thread: любой (полоса применяется хостом при Spawn/LaneSubmit).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль (копия до 64 байт на стеке вызывающего).
    // Source: —
    // Since: —
    static TaskDesc Inline(void (*fn)(void*), const void* bytes, uint8_t size,
                           uint64_t owner) noexcept {
        TaskDesc d{};
        d.fn = fn;
        d.ctx = nullptr;
        d.owner_token = owner;
        d.lane = static_cast<uint8_t>(Lane::Inherit);
        if (bytes && size > 0 && size <= 64) {
            d.state_size = size;
            for (uint8_t i = 0; i < size; ++i)
                d.state[i] = static_cast<const uint8_t*>(bytes)[i];
        } else if (size > 64) {
            // Не молчим: хост отклонит state_size > 64 (вернёт kInvalidJob),
            // поэтому помечаем дескриптор невалидным сразу.
            d.fn = nullptr;
        }
        return d;
    }

    // What: явная транспортная полоса (перезаписывает Inherit из Single/Inline).
    // Low-level: запись lane в JobsTaskDesc.
    // Cost: ноль.
    // Thread: любой.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    TaskDesc& OnLane(Lane lane) noexcept {
        this->lane = static_cast<uint8_t>(lane);
        return *this;
    }
    // What: явный срок в тиках хоста (0 = без дедлайна).
    // Low-level: запись deadline_tick в JobsTaskDesc.
    // Cost: ноль.
    // Thread: любой.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    TaskDesc& WithDeadline(uint32_t tick) noexcept {
        this->deadline_tick = tick;
        return *this;
    }
    // What: явный логический приоритет задачи (SAM-163, R-02).
    // Low-level: LaneOf(p) в поле lane (перезаписывает Inherit).
    // Cost: ноль.
    // Thread: любой (полоса применяется хостом при Spawn/LaneSubmit).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    TaskDesc& WithPriority(TaskPriority p) noexcept {
        this->lane = static_cast<uint8_t>(LaneOf(p));
        return *this;
    }
    // What: приоритет со сроком по умолчанию (SAM-163, R-03): Reflex — тик
    // now_tick (до применения ордеров тика N), Tactic — now_tick + 1,
    // Strategy/Background — без срока. now_tick — dota::GetTick().
    // Low-level: WithPriority(p) + WithDeadline по правилу выше.
    // Cost: ноль.
    // Thread: любой.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    TaskDesc& WithPriority(TaskPriority p, uint32_t now_tick) noexcept {
        WithPriority(p);
        if (p == TaskPriority::Reflex)
            this->deadline_tick = now_tick;
        else if (p == TaskPriority::Tactic)
            this->deadline_tick = now_tick + 1;
        else
            this->deadline_tick = 0;
        return *this;
    }
    // What: флаг кооперативной остановки (неатомарный, проверяется хостом).
    // Low-level: запись stop_flag в JobsTaskDesc.
    // Cost: ноль.
    // Thread: любой (флаг читается воркером пула).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    TaskDesc& WithStop(const volatile uint32_t* flag) noexcept {
        this->stop_flag = flag;
        return *this;
    }
};

// Core-ожидание пары (видно: прямой Jobs_Join2; 0 = пустой handle).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void wait(JobHandle a, JobHandle b) noexcept {
    ll::join2(a, b);
}

// Core-scope: явные Enter/Exit, никакой магии в деструкторе — выход всегда
// виден в коде (scope.Exit()). Незакрытый scope подбирает CancelByOwner.
// Exit возвращает false при карантине: задачи живы, unload запрещён.
struct Scope {
    ScopeId id = kInvalidScope;

    // [[nodiscard]]: забытый Exit() оставляет host-запись до CancelByOwner.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    [[nodiscard]] static Scope Enter(uint64_t owner) noexcept {
        Scope s{};
        s.id = ll::scope_enter(owner);
        return s;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Exit() noexcept {
        if (id == kInvalidScope)
            return true;
        if (!ll::scope_exit(id))
            return false; // карантин: id сохранён для повтора
        id = kInvalidScope;
        return true;
    }
};

// Core-тонкие обёртки над ll (критерий слоёв (б) поправки владельца):
// эталонный скрипт пишется целиком на core без спуска в low-level.
// Развёртка каждой — прямой вызов одноимённого ll-верба, ноль скрытого
// состояния (видно, во что разворачивается).
// What: снимок состояния пула (число воркеров, очереди, флаги потоков).
// Low-level: прямой вызов ll::pool_info, ноль скрытого состояния.
// Cost: один верб + старт пула при первом вызове; O(воркеры).
// Thread: любой поток; вне пула worker_index = kNoWorker.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один верб + старт пула при первом вызове; O(воркеры).
// Source: —
// Since: —
inline bool pool_info(JobsPoolInfo& out) noexcept {
    return ll::pool_info(&out);
}

// What: счётчики исполнителя в профиль — кражи, простои воркеров, глубина дек.
// Low-level: прямой вызов ll::pool_stats, ноль скрытого состояния.
// Cost: один верб; relaxed-счётчики + max глубины дек под мьютексом.
// Thread: любой поток; под гонкой приблизительно, в покое точно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: один верб; relaxed-счётчики + max глубины дек под мьютексом.
// Source: —
// Since: —
inline bool pool_stats(JobsPoolStats& out) noexcept {
    return ll::pool_stats(&out);
}

// What: постановка задачи в пул (фасад Spawn: разовая работа с результатом
// через JoinHandle или fire-and-forget с последующим wait/scope).
// Low-level: прямой вызов ll::spawn над CoreApiTable->Jobs_Spawn.
// Cost: lock-free быстрый путь (slab узлов, учёт в узле); inline при останове.
// Thread: любой поток; полоса читается из TaskDesc::lane.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — lock-free быстрый путь (slab узлов, учёт в узле); inline при останове.
// Source: —
// Since: —
inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
    return ll::spawn(desc);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool yield_now() noexcept {
    return ll::yield_now();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t now_ns() noexcept {
    return ll::now_ns();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t tick_remaining_ns() noexcept {
    return ll::tick_remaining_ns();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
    return ll::snapshot_acquire(tick);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void snapshot_release(SnapHandle snap) noexcept {
    ll::snapshot_release(snap);
}

// Полоса — явный параметр (единственный источник правды), как ll.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
    return ll::lane_submit(lane, desc);
}

// Core-обёртка над ll (критерий слоёв (б) поправки владельца): развёртка —
// прямой вызов одноимённого ll-верба, ноль скрытого состояния.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline RejectReason last_reject_reason() noexcept {
    return ll::last_reject_reason();
}

// Правило SAM-84: доступ к сущностям только из игрового потока.
// Core-обёртки: развёртка — прямой вызов одноимённого ll-хелпера.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool is_main_thread() noexcept {
    return ll::is_main_thread();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void assert_main_thread(const char* op) noexcept {
    ll::assert_main_thread(op);
}

} // namespace dota::jobs

namespace dota::jobs::opt {

// Opt-in сахар. Low-level эквивалент каждого — в комментарии (требование слоёв).

// Критичная задача (результат нужен в этом тике).
// Эквивалент: TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Critical) + ll::spawn.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline JobHandle critical(void (*fn)(void*), void* ctx,
                          uint64_t owner) noexcept {
    TaskDesc d = TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Critical);
    return ll::spawn(d);
}

// Фоновая задача (идёт при пустых остальных, первая жертва отмены).
// Эквивалент: TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Background) + ll::spawn.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline JobHandle background(void (*fn)(void*), void* ctx,
                            uint64_t owner) noexcept {
    TaskDesc d = TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Background);
    return ll::spawn(d);
}

// Уступка внутри длинной задачи: выполнить чужое + проверить stop/дедлайн.
// Эквивалент: if (ll::yield_now()) return; // сворачиваемся
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool yield_if_needed() noexcept {
    return ll::yield_now();
}

// Structured scope вокруг f: вход, работа, дренированный выход.
// Эквивалент: auto s = Scope::Enter(owner); f(s); s.Exit();
// Возвращает false при карантине (задачи живы, unload запрещён).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Fn>
inline bool with_scope(uint64_t owner, Fn& f) noexcept {
    Scope s = Scope::Enter(owner);
    f(s);
    return s.Exit();
}

} // namespace dota::jobs::opt
