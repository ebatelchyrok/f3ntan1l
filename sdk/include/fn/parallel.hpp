#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "fn/algo.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <new>
#include <ranges>
#include <span>
#include <type_traits>
#include <utility>

namespace fn::par {

inline constexpr size_t kDefaultMinBatch = 16;
inline constexpr size_t kMaxBatches      = 64;

// Именованная подсказка пола разреза (§R-01 «.Grain(n) для редких случаев»):
// Grain{n} везде взаимозаменяем с min_batch (неявная конверсия, новых
// перегрузок нет); Grain{0} — авто-эвристика хоста (старт крупными чанками
// по числу воркеров, дальше деление пополам при краже).
struct Grain {
    size_t value = kDefaultMinBatch;
    constexpr Grain(size_t v = kDefaultMinBatch) noexcept : value(v) {}
    constexpr operator size_t() const noexcept { return value; }
};

namespace detail {

template <typename T>
struct IsStdSpan : std::false_type {};
template <typename T, size_t Extent>
struct IsStdSpan<std::span<T, Extent>> : std::true_type {};

template <typename T>
struct IsStdDynamicConstSpan : std::false_type {};
template <typename T>
struct IsStdDynamicConstSpan<std::span<const T>> : std::true_type {};

template <typename BodyFn>
struct ForIndexCtx {
    BodyFn& body;
    size_t  count;
    size_t  chunk;

    static void Run(void* raw_ctx, uint32_t batch_idx) noexcept {
        auto* self = static_cast<ForIndexCtx*>(raw_ctx);
        const size_t beg = static_cast<size_t>(batch_idx) * self->chunk;
        if (beg >= self->count) return;
        const size_t rem = self->count - beg;
        const size_t end = beg + (rem < self->chunk ? rem : self->chunk);
        for (size_t i = beg; i < end; ++i) {
            self->body(i);
        }
    }
};

template <typename T, typename IdentityT, typename MapFn, typename ReduceFn>
struct MapReduceCtx {
    const T*         items;
    size_t           count;
    size_t           chunk;
    IdentityT*       partials;
    const IdentityT& init;
    MapFn&           map_fn;
    ReduceFn&        reduce_fn;

    static void Run(void* raw_ctx, uint32_t batch_idx) noexcept {
        auto* self = static_cast<MapReduceCtx*>(raw_ctx);
        const size_t beg = static_cast<size_t>(batch_idx) * self->chunk;
        if (beg >= self->count) return;
        const size_t rem = self->count - beg;
        const size_t end = beg + (rem < self->chunk ? rem : self->chunk);
        IdentityT local = self->init;
        for (size_t i = beg; i < end; ++i) {
            local = self->reduce_fn(local, self->map_fn(self->items[i]));
        }
        self->partials[batch_idx] = std::move(local);
    }
};

template <typename T, typename IdentityT, typename MapFn, typename ReduceFn>
struct MapReduceOptCtx {
    const T*              items;
    size_t                count;
    size_t                chunk;
    Option<IdentityT>*    partials;
    const IdentityT&      init;
    MapFn&                map_fn;
    ReduceFn&             reduce_fn;

    static void Run(void* raw_ctx, uint32_t batch_idx) noexcept {
        auto* self = static_cast<MapReduceOptCtx*>(raw_ctx);
        const size_t beg = static_cast<size_t>(batch_idx) * self->chunk;
        if (beg >= self->count) return;
        const size_t rem = self->count - beg;
        const size_t end = beg + (rem < self->chunk ? rem : self->chunk);
        IdentityT local = self->init;
        for (size_t i = beg; i < end; ++i) {
            local = self->reduce_fn(local, self->map_fn(self->items[i]));
        }
        self->partials[batch_idx] = Option<IdentityT>(std::move(local));
    }
};

struct BestCandidate {
    bool   valid = false;
    size_t index = 0;
    float  score = 0.0f;
};

template <typename T, typename ScoreFn>
struct BestByCtx {
    const T*       items;
    size_t         count;
    size_t         chunk;
    BestCandidate* partials;
    ScoreFn&       score_fn;

    static void Run(void* raw_ctx, uint32_t batch_idx) noexcept {
        auto* self = static_cast<BestByCtx*>(raw_ctx);
        const size_t beg = static_cast<size_t>(batch_idx) * self->chunk;
        if (beg >= self->count) return;
        const size_t rem = self->count - beg;
        const size_t end = beg + (rem < self->chunk ? rem : self->chunk);
        BestCandidate local{};
        for (size_t i = beg; i < end; ++i) {
            const float s = static_cast<float>(self->score_fn(self->items[i]));
            if (!(s == s)) continue;
            if (!local.valid || s > local.score || (s == local.score && i < local.index)) {
                local.valid = true;
                local.index = i;
                local.score = s;
            }
        }
        self->partials[batch_idx] = local;
    }
};

template <typename T>
struct JoinSlot {
    alignas(T) uint8_t buf[sizeof(T)]{};
    bool has = false;

    constexpr JoinSlot() noexcept = default;
    JoinSlot(const JoinSlot&) = delete;
    JoinSlot& operator=(const JoinSlot&) = delete;
    ~JoinSlot() noexcept {
        if constexpr (!std::is_trivially_destructible_v<T>) {
            if (has) reinterpret_cast<T*>(buf)->~T();
        }
    }

    template <typename Fn>
    void EmplaceFrom(Fn& fn) noexcept {
        ::new (static_cast<void*>(buf)) T(fn());
        has = true;
    }

    T Take() noexcept {
        return std::move(*reinterpret_cast<T*>(buf));
    }
};

template <>
struct JoinSlot<void> {
    template <typename Fn>
    void EmplaceFrom(Fn& fn) noexcept {
        fn();
    }
};

template <typename FnA, typename FnB>
struct JoinCtx {
    using RetA = std::remove_cvref_t<std::invoke_result_t<FnA&>>;
    using RetB = std::remove_cvref_t<std::invoke_result_t<FnB&>>;

    FnA&           a;
    FnB&           b;
    JoinSlot<RetA> slot_a{};
    JoinSlot<RetB> slot_b{};

    static void Run(void* raw_ctx, uint32_t idx) noexcept {
        auto* self = static_cast<JoinCtx*>(raw_ctx);
        if (idx == 0) {
            self->slot_a.EmplaceFrom(self->a);
        } else if (idx == 1) {
            self->slot_b.EmplaceFrom(self->b);
        }
    }
};

constexpr size_t ComputeBatches(size_t count, size_t min_batch) noexcept {
    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    const size_t raw     = (count + eff_min - 1) / eff_min;
    return raw < kMaxBatches ? (raw > 0 ? raw : 1) : kMaxBatches;
}

// Поэлементный thunk для Jobs_ParallelForEx: хост сам режет [0, count)
// пополам при краже (см. HostJobSystem::RunRange), хвост выполняется целиком
// в одном узле, пол разреза — grain (подсказка min_batch плагина, §R-01).
template <typename BodyFn>
struct ForEachElemCtx {
    BodyFn& body;

    static void Run(void* raw_ctx, uint32_t idx) noexcept {
        (*static_cast<ForEachElemCtx*>(raw_ctx)).body(static_cast<size_t>(idx));
    }
};

} // namespace detail

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename BodyFn>
requires std::invocable<BodyFn&, size_t>
inline void ForIndex(size_t count, size_t min_batch, BodyFn&& body) noexcept {
    if (count == 0) return;
    // Grain{0} — авто: инлайн-порог минимальный, пол разреза выбирает хост.
    const bool auto_grain = (min_batch == 0);
    const size_t eff_min = auto_grain ? 1 : min_batch;
    if (count <= eff_min || count <= 1 || !::dota::detail::g_Api) {
        for (size_t i = 0; i < count; ++i) {
            body(i);
        }
        return;
    }

    // Адаптивный путь (SAM-158, §R-01): весь диапазон уходит хосту через
    // ParallelForEx — деление пополам при краже, хвост целиком, пол — grain
    // (min_batch; Grain{n} — та же подсказка в именованной форме, Grain{0} —
    // авто-эвристика хоста).
    // Диапазон шире верба (uint32_t) — через статическую нарезку ниже.
    if (::dota::detail::g_Api->Jobs_ParallelForEx &&
        count <= static_cast<size_t>(0xFFFFFFFFu)) {
        using CtxT = detail::ForEachElemCtx<std::remove_reference_t<BodyFn>>;
        CtxT ctx{body};
        const uint32_t grain = auto_grain ? 0u
            : eff_min > static_cast<size_t>(0xFFFFFFFFu)
            ? 0xFFFFFFFFu
            : static_cast<uint32_t>(eff_min);
        ::dota::detail::g_Api->Jobs_ParallelForEx(static_cast<uint32_t>(count),
                                                  &CtxT::Run, &ctx, grain);
        return;
    }
    if (!::dota::detail::g_Api->Jobs_ParallelFor) {
        for (size_t i = 0; i < count; ++i) {
            body(i);
        }
        return;
    }

    const size_t batches = detail::ComputeBatches(count, eff_min);
    const size_t chunk   = (count + batches - 1) / batches;
    detail::ForIndexCtx<std::remove_reference_t<BodyFn>> ctx{body, count, chunk};
    void (*thunk)(void*, uint32_t) = &detail::ForIndexCtx<std::remove_reference_t<BodyFn>>::Run;
    ::dota::detail::g_Api->Jobs_ParallelFor(static_cast<uint32_t>(batches), thunk, &ctx);
}

template <typename BodyFn>
requires (!std::is_integral_v<std::remove_cvref_t<BodyFn>> && std::invocable<BodyFn&, size_t>)
inline void ForIndex(size_t count, BodyFn&& body) noexcept {
    ForIndex(count, kDefaultMinBatch, std::forward<BodyFn>(body));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, size_t Extent, typename BodyFn>
requires std::invocable<BodyFn&, T&>
inline void ForEach(std::span<T, Extent> items, BodyFn&& body, size_t min_batch = kDefaultMinBatch) noexcept {
    ForIndex(items.size(), min_batch, [ptr = items.data(), &body](size_t i) noexcept {
        body(ptr[i]);
    });
}

template <std::ranges::random_access_range Range, typename BodyFn>
requires (!detail::IsStdSpan<std::remove_cvref_t<Range>>::value &&
          std::ranges::sized_range<Range> &&
          std::invocable<BodyFn&, std::ranges::range_reference_t<Range>>)
inline void ForEach(Range&& range, BodyFn&& body, size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t count = static_cast<size_t>(std::ranges::size(range));
    if (count == 0) return;
    if constexpr (std::ranges::contiguous_range<Range>) {
        auto* ptr = std::ranges::data(range);
        ForIndex(count, min_batch, [ptr, &body](size_t i) noexcept {
            body(ptr[i]);
        });
    } else {
        auto it = std::ranges::begin(range);
        ForIndex(count, min_batch, [it, &body](size_t i) noexcept {
            body(it[static_cast<std::ptrdiff_t>(i)]);
        });
    }
}

template <typename T, typename IdentityT, typename MapFn, typename ReduceFn>
requires (std::invocable<MapFn&, const T&> &&
          std::invocable<ReduceFn&, IdentityT&, std::invoke_result_t<MapFn&, const T&>> &&
          std::invocable<ReduceFn&, IdentityT&, IdentityT&>)
inline IdentityT MapReduce(
    std::span<const T> items,
    IdentityT          init,
    MapFn&&            map_fn,
    ReduceFn&&         reduce_fn,
    size_t             min_batch = kDefaultMinBatch) noexcept {
    const size_t count = items.size();
    if (count == 0) return init;

    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    if (count <= eff_min || count <= 1 ||
        !::dota::detail::g_Api || !::dota::detail::g_Api->Jobs_ParallelFor) {
        IdentityT acc = std::move(init);
        for (size_t i = 0; i < count; ++i) {
            acc = reduce_fn(acc, map_fn(items[i]));
        }
        return acc;
    }

    const size_t batches = detail::ComputeBatches(count, eff_min);
    const size_t chunk   = (count + batches - 1) / batches;

    if constexpr (std::is_default_constructible_v<IdentityT> && std::is_copy_assignable_v<IdentityT>) {
        IdentityT partials[kMaxBatches]{};
        for (size_t b = 0; b < batches; ++b) {
            partials[b] = init;
        }
        using CtxT = detail::MapReduceCtx<T, IdentityT, std::remove_reference_t<MapFn>, std::remove_reference_t<ReduceFn>>;
        CtxT ctx{items.data(), count, chunk, partials, init, map_fn, reduce_fn};
        void (*thunk)(void*, uint32_t) = &CtxT::Run;
        ::dota::detail::g_Api->Jobs_ParallelFor(static_cast<uint32_t>(batches), thunk, &ctx);

        IdentityT acc = init;
        for (size_t b = 0; b < batches; ++b) {
            if (b * chunk < count) {
                acc = reduce_fn(acc, partials[b]);
            }
        }
        return acc;
    } else {
        Option<IdentityT> partials[kMaxBatches]{};
        using CtxT = detail::MapReduceOptCtx<T, IdentityT, std::remove_reference_t<MapFn>, std::remove_reference_t<ReduceFn>>;
        CtxT ctx{items.data(), count, chunk, partials, init, map_fn, reduce_fn};
        void (*thunk)(void*, uint32_t) = &CtxT::Run;
        ::dota::detail::g_Api->Jobs_ParallelFor(static_cast<uint32_t>(batches), thunk, &ctx);

        IdentityT acc = init;
        for (size_t b = 0; b < batches; ++b) {
            if (partials[b].HasValue()) {
                acc = reduce_fn(acc, partials[b].Value());
            }
        }
        return acc;
    }
}

template <std::ranges::contiguous_range Range, typename IdentityT, typename MapFn, typename ReduceFn>
requires (!detail::IsStdDynamicConstSpan<std::remove_cvref_t<Range>>::value &&
          std::ranges::sized_range<Range>)
inline IdentityT MapReduce(
    Range&&    items,
    IdentityT  init,
    MapFn&&    map_fn,
    ReduceFn&& reduce_fn,
    size_t     min_batch = kDefaultMinBatch) noexcept {
    using ValT = std::remove_cvref_t<std::ranges::range_value_t<Range>>;
    std::span<const ValT> view{std::ranges::data(items), static_cast<size_t>(std::ranges::size(items))};
    return MapReduce(view, std::move(init), std::forward<MapFn>(map_fn),
                     std::forward<ReduceFn>(reduce_fn), min_batch);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename ScoreFn>
requires std::invocable<ScoreFn&, const T&>
inline Option<T> BestBy(
    std::span<const T> items,
    ScoreFn&&          score_fn,
    size_t             min_batch = kDefaultMinBatch) noexcept {
    const size_t count = items.size();
    if (count == 0) return {};

    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    if (count <= eff_min || count <= 1 ||
        !::dota::detail::g_Api || !::dota::detail::g_Api->Jobs_ParallelFor) {
        detail::BestCandidate best{};
        for (size_t i = 0; i < count; ++i) {
            const float s = static_cast<float>(score_fn(items[i]));
            if (!(s == s)) continue;
            if (!best.valid || s > best.score || (s == best.score && i < best.index)) {
                best.valid = true;
                best.index = i;
                best.score = s;
            }
        }
        if (!best.valid) return {};
        return Option<T>(items[best.index]);
    }

    const size_t batches = detail::ComputeBatches(count, eff_min);
    const size_t chunk   = (count + batches - 1) / batches;
    detail::BestCandidate partials[kMaxBatches]{};
    using CtxT = detail::BestByCtx<T, std::remove_reference_t<ScoreFn>>;
    CtxT ctx{items.data(), count, chunk, partials, score_fn};
    void (*thunk)(void*, uint32_t) = &CtxT::Run;
    ::dota::detail::g_Api->Jobs_ParallelFor(static_cast<uint32_t>(batches), thunk, &ctx);

    detail::BestCandidate overall{};
    for (size_t b = 0; b < batches; ++b) {
        const detail::BestCandidate c = partials[b];
        if (!c.valid) continue;
        if (!overall.valid || c.score > overall.score ||
            (c.score == overall.score && c.index < overall.index)) {
            overall = c;
        }
    }
    if (!overall.valid) return {};
    return Option<T>(items[overall.index]);
}

template <std::ranges::contiguous_range Range, typename ScoreFn>
requires (!detail::IsStdDynamicConstSpan<std::remove_cvref_t<Range>>::value &&
          std::ranges::sized_range<Range>)
inline auto BestBy(
    Range&&   items,
    ScoreFn&& score_fn,
    size_t    min_batch = kDefaultMinBatch) noexcept
    -> Option<std::remove_cvref_t<std::ranges::range_value_t<Range>>> {
    using ValT = std::remove_cvref_t<std::ranges::range_value_t<Range>>;
    std::span<const ValT> view{std::ranges::data(items), static_cast<size_t>(std::ranges::size(items))};
    return BestBy(view, std::forward<ScoreFn>(score_fn), min_batch);
}

template <typename FnA, typename FnB>
requires (std::invocable<FnA&> && std::invocable<FnB&>)
inline auto join(FnA&& a, FnB&& b) noexcept {
    using CtxT = detail::JoinCtx<std::remove_reference_t<FnA>, std::remove_reference_t<FnB>>;
    using RetA = typename CtxT::RetA;
    using RetB = typename CtxT::RetB;

    CtxT ctx{a, b};
    auto* api = ::dota::detail::g_Api;
    if (api && api->Jobs_Spawn && api->Jobs_Join2) {
        dota::JobsTaskDesc da{};
        da.fn = +[](void* p) { CtxT::Run(p, 0u); };
        da.ctx = &ctx;
        da.owner_token = ::dota::detail::g_PluginOwnerToken;
        da.lane = static_cast<uint8_t>(dota::Lane::Default);
        dota::JobsTaskDesc db = da;
        db.fn = +[](void* p) { CtxT::Run(p, 1u); };
        const uint64_t ha = api->Jobs_Spawn(&da);
        const uint64_t hb = api->Jobs_Spawn(&db);
        if (ha != 0 && hb != 0) {
            api->Jobs_Join2(ha, hb);
        } else {
            if (ha == 0)
                CtxT::Run(&ctx, 0u);
            if (hb == 0)
                CtxT::Run(&ctx, 1u);
            if (ha != 0 || hb != 0)
                api->Jobs_Join2(ha, hb);
        }
    } else if (api && api->Jobs_ParallelFor) {
        void (*thunk)(void*, uint32_t) = &CtxT::Run;
        api->Jobs_ParallelFor(2u, thunk, &ctx);
    } else {
        CtxT::Run(&ctx, 0u);
        CtxT::Run(&ctx, 1u);
    }

    if constexpr (std::is_void_v<RetA> && std::is_void_v<RetB>) {
        return;
    } else if constexpr (!std::is_void_v<RetA> && std::is_void_v<RetB>) {
        return ctx.slot_a.Take();
    } else if constexpr (std::is_void_v<RetA> && !std::is_void_v<RetB>) {
        return ctx.slot_b.Take();
    } else {
        return Tuple<RetA, RetB>{ctx.slot_a.Take(), ctx.slot_b.Take()};
    }
}

template <typename FnA, typename FnB>
requires (std::invocable<FnA&> && std::invocable<FnB&>)
inline auto Join(FnA&& a, FnB&& b) noexcept {
    return join(std::forward<FnA>(a), std::forward<FnB>(b));
}


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename BodyFn>
requires std::invocable<BodyFn&, size_t>
inline void par_for(size_t count, BodyFn&& body) noexcept {
    ForIndex(count, std::forward<BodyFn>(body));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename BodyFn>
requires std::invocable<BodyFn&, size_t>
inline void par_for(size_t count, size_t min_batch, BodyFn&& body) noexcept {
    ForIndex(count, min_batch, std::forward<BodyFn>(body));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, size_t Extent, typename BodyFn>
requires std::invocable<BodyFn&, T&>
inline void par_for(std::span<T, Extent> items, BodyFn&& body,
                    size_t min_batch = kDefaultMinBatch) noexcept {
    ForEach(items, std::forward<BodyFn>(body), min_batch);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename U, typename MapFn>
requires std::invocable<MapFn&, const T&>
inline void par_map(std::span<const T> in, std::span<U> out, MapFn&& map_fn,
                    size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t n = in.size() < out.size() ? in.size() : out.size();
    if (n == 0)
        return;
    ForIndex(n, min_batch,
             [in_ptr = in.data(), out_ptr = out.data(),
              &map_fn](size_t i) noexcept { out_ptr[i] = map_fn(in_ptr[i]); });
}

template <typename T, typename IdentityT, typename MapFn, typename ReduceFn>
requires (std::invocable<MapFn&, const T&> &&
          std::invocable<ReduceFn&, IdentityT&,
                         std::invoke_result_t<MapFn&, const T&>> &&
          std::invocable<ReduceFn&, IdentityT&, IdentityT&>)
inline IdentityT par_reduce(std::span<const T> items, IdentityT init,
                            MapFn&& map_fn, ReduceFn&& reduce_fn,
                            size_t min_batch = kDefaultMinBatch) noexcept {
    return MapReduce(items, std::move(init), std::forward<MapFn>(map_fn),
                     std::forward<ReduceFn>(reduce_fn), min_batch);
}

template <typename T, typename ReduceFn>
requires (std::invocable<ReduceFn&, T&, T> &&
          std::invocable<ReduceFn&, T&, T&>)
inline T par_reduce(std::span<const T> items, T init, ReduceFn&& reduce_fn,
                    size_t min_batch = kDefaultMinBatch) noexcept {
    return MapReduce(items, std::move(init),
                     [](const T& v) noexcept { return v; },
                     std::forward<ReduceFn>(reduce_fn), min_batch);
}

namespace detail {

struct ParFindBest {
    bool valid = false;
    size_t index = 0;
};

template <typename T, typename PredFn>
struct ParFindCtx {
    const T* items;
    size_t count;
    size_t chunk;
    ParFindBest* partials;
    PredFn& pred_fn;

    static void Run(void* raw_ctx, uint32_t batch_idx) noexcept {
        auto* self = static_cast<ParFindCtx*>(raw_ctx);
        const size_t beg = static_cast<size_t>(batch_idx) * self->chunk;
        if (beg >= self->count)
            return;
        const size_t rem = self->count - beg;
        const size_t end = beg + (rem < self->chunk ? rem : self->chunk);
        ParFindBest local{};
        for (size_t i = beg; i < end; ++i) {
            if (self->pred_fn(self->items[i])) {
                local.valid = true;
                local.index = i;
                break;
            }
        }
        self->partials[batch_idx] = local;
    }
};

} // namespace detail

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
requires std::invocable<PredFn&, const T&>
inline Option<size_t> par_find(std::span<const T> items, PredFn&& pred_fn,
                               size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t count = items.size();
    if (count == 0)
        return {};

    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    if (count <= eff_min || count <= 1 ||
        !::dota::detail::g_Api || !::dota::detail::g_Api->Jobs_ParallelFor) {
        for (size_t i = 0; i < count; ++i) {
            if (pred_fn(items[i]))
                return Option<size_t>(i);
        }
        return {};
    }

    const size_t batches = detail::ComputeBatches(count, eff_min);
    const size_t chunk = (count + batches - 1) / batches;
    detail::ParFindBest partials[kMaxBatches]{};
    using CtxT = detail::ParFindCtx<T, std::remove_reference_t<PredFn>>;
    CtxT ctx{items.data(), count, chunk, partials, pred_fn};
    void (*thunk)(void*, uint32_t) = &CtxT::Run;
    ::dota::detail::g_Api->Jobs_ParallelFor(static_cast<uint32_t>(batches),
                                            thunk, &ctx);

    for (size_t b = 0; b < batches; ++b) {
        if (partials[b].valid)
            return Option<size_t>(partials[b].index);
    }
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
requires std::invocable<PredFn&, const T&>
inline bool par_any(std::span<const T> items, PredFn&& pred_fn,
                    size_t min_batch = kDefaultMinBatch) noexcept {
    return par_find(items, std::forward<PredFn>(pred_fn), min_batch).HasValue();
}


template <typename T, typename Cmp = ::fn::Less>
requires std::invocable<Cmp&, const T&, const T&>
inline void par_sort(std::span<T> items, Cmp cmp = Cmp{},
                     size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t n = items.size();
    if (n < 2)
        return;
    constexpr size_t kRun = 32;
    const size_t nruns = (n + kRun - 1) / kRun;
    ForIndex(nruns, min_batch, [items, &cmp](size_t r) noexcept {
        const size_t lo = r * kRun;
        size_t hi = lo + kRun;
        if (hi > items.size())
            hi = items.size();
        ::fn::detail_algo::InsertionSortSpan(items.subspan(lo, hi - lo), cmp);
    });
    for (size_t width = kRun; width < n;) {
        const size_t npairs = (n + 2 * width - 1) / (2 * width);
        ForIndex(npairs, min_batch, [items, &cmp, width, n](size_t p) noexcept {
            const size_t lo = p * 2 * width;
            size_t mid = lo + width;
            if (mid > n)
                mid = n;
            size_t hi = lo + 2 * width;
            if (hi > n)
                hi = n;
            if (mid < hi)
                ::fn::detail_algo::InplaceMerge(items, lo, mid, hi, cmp);
        });
        if (width > n / 2)
            break;
        width *= 2;
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
requires std::invocable<PredFn&, const T&>
inline size_t par_partition(std::span<const T> in, std::span<T> out,
                            PredFn&& pred_fn,
                            size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t n = in.size();
    if (n == 0 || out.empty())
        return 0;
    const size_t m = n < out.size() ? n : out.size();
    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    if (m <= eff_min || m <= 1 ||
        !::dota::detail::g_Api || !::dota::detail::g_Api->Jobs_ParallelFor) {
        size_t w = 0;
        for (size_t i = 0; i < m; ++i) {
            if (pred_fn(in[i])) {
                out[w++] = in[i];
            }
        }
        size_t w2 = w;
        for (size_t i = 0; i < m; ++i) {
            if (!pred_fn(in[i]))
                out[w2++] = in[i];
        }
        return w;
    }
    const size_t batches = detail::ComputeBatches(m, eff_min);
    const size_t chunk = (m + batches - 1) / batches;
    size_t counts[kMaxBatches]{};
    struct CountCtx {
        const T* in_ptr;
        size_t total;
        size_t chunk;
        size_t* counts;
        PredFn& pred;
        static void Run(void* raw, uint32_t b) noexcept {
            auto* self = static_cast<CountCtx*>(raw);
            const size_t beg = static_cast<size_t>(b) * self->chunk;
            if (beg >= self->total)
                return;
            size_t end = beg + self->chunk;
            if (end > self->total)
                end = self->total;
            size_t c = 0;
            for (size_t i = beg; i < end; ++i) {
                if (self->pred(self->in_ptr[i]))
                    ++c;
            }
            self->counts[b] = c;
        }
    };
    CountCtx cctx{in.data(), m, chunk, counts, pred_fn};
    ::dota::detail::g_Api->Jobs_ParallelFor(
        static_cast<uint32_t>(batches), &CountCtx::Run, &cctx);
    size_t true_off[kMaxBatches]{};
    size_t acc = 0;
    for (size_t b = 0; b < batches; ++b) {
        true_off[b] = acc;
        acc += counts[b];
    }
    const size_t n_true = acc;
    for (size_t b = 0; b < batches; ++b) {
        const size_t beg = b * chunk;
        counts[b] = n_true + beg - true_off[b];
    }
    struct WriteCtx {
        const T* in_ptr;
        T* out_ptr;
        size_t total;
        size_t chunk;
        size_t* true_off;
        size_t* false_off;
        PredFn& pred;
        static void Run(void* raw, uint32_t b) noexcept {
            auto* self = static_cast<WriteCtx*>(raw);
            const size_t beg = static_cast<size_t>(b) * self->chunk;
            if (beg >= self->total)
                return;
            size_t end = beg + self->chunk;
            if (end > self->total)
                end = self->total;
            size_t wt = self->true_off[b];
            size_t wf = self->false_off[b];
            for (size_t i = beg; i < end; ++i) {
                if (self->pred(self->in_ptr[i]))
                    self->out_ptr[wt++] = self->in_ptr[i];
                else
                    self->out_ptr[wf++] = self->in_ptr[i];
            }
        }
    };
    WriteCtx wctx{in.data(), out.data(), m, chunk, true_off, counts, pred_fn};
    ::dota::detail::g_Api->Jobs_ParallelFor(
        static_cast<uint32_t>(batches), &WriteCtx::Run, &wctx);
    return n_true;
}

struct MinMaxIndex {
    bool valid = false;
    size_t min_index = 0;
    size_t max_index = 0;
};

template <typename T, typename Cmp = ::fn::Less>
requires std::invocable<Cmp&, const T&, const T&>
inline Option<MinMaxIndex> par_minmax(std::span<const T> items, Cmp cmp = Cmp{},
                                      size_t min_batch = kDefaultMinBatch) noexcept {
    const size_t n = items.size();
    if (n == 0)
        return {};
    const size_t eff_min = min_batch > 0 ? min_batch : 1;
    if (n <= eff_min || n <= 1 ||
        !::dota::detail::g_Api || !::dota::detail::g_Api->Jobs_ParallelFor) {
        MinMaxIndex best{true, 0, 0};
        for (size_t i = 1; i < n; ++i) {
            if (cmp(items[i], items[best.min_index]))
                best.min_index = i;
            if (cmp(items[best.max_index], items[i]))
                best.max_index = i;
        }
        return Option<MinMaxIndex>(best);
    }
    const size_t batches = detail::ComputeBatches(n, eff_min);
    const size_t chunk = (n + batches - 1) / batches;
    MinMaxIndex partials[kMaxBatches]{};
    struct MinMaxCtx {
        const T* in_ptr;
        size_t total;
        size_t chunk;
        MinMaxIndex* partials;
        Cmp& cmp;
        static void Run(void* raw, uint32_t b) noexcept {
            auto* self = static_cast<MinMaxCtx*>(raw);
            const size_t beg = static_cast<size_t>(b) * self->chunk;
            if (beg >= self->total)
                return;
            size_t end = beg + self->chunk;
            if (end > self->total)
                end = self->total;
            MinMaxIndex local{true, beg, beg};
            for (size_t i = beg + 1; i < end; ++i) {
                if (self->cmp(self->in_ptr[i], self->in_ptr[local.min_index]))
                    local.min_index = i;
                if (self->cmp(self->in_ptr[local.max_index], self->in_ptr[i]))
                    local.max_index = i;
            }
            self->partials[b] = local;
        }
    };
    MinMaxCtx mctx{items.data(), n, chunk, partials, cmp};
    ::dota::detail::g_Api->Jobs_ParallelFor(
        static_cast<uint32_t>(batches), &MinMaxCtx::Run, &mctx);
    MinMaxIndex overall{};
    for (size_t b = 0; b < batches; ++b) {
        if (!partials[b].valid)
            continue;
        if (!overall.valid) {
            overall = partials[b];
            continue;
        }
        if (cmp(items[partials[b].min_index], items[overall.min_index]) ||
            (partials[b].min_index < overall.min_index &&
             !cmp(items[overall.min_index], items[partials[b].min_index])))
            overall.min_index = partials[b].min_index;
        if (cmp(items[overall.max_index], items[partials[b].max_index]) ||
            (partials[b].max_index < overall.max_index &&
             !cmp(items[partials[b].max_index], items[overall.max_index])))
            overall.max_index = partials[b].max_index;
    }
    if (!overall.valid)
        return {};
    return Option<MinMaxIndex>(overall);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
requires std::invocable<PredFn&, const T&>
inline size_t par_count_if(std::span<const T> items, PredFn&& pred_fn,
                           size_t min_batch = kDefaultMinBatch) noexcept {
    return MapReduce(
        items, size_t{0},
        [&pred_fn](const T& v) noexcept -> size_t { return pred_fn(v) ? 1u : 0u; },
        [](size_t a, size_t b) noexcept { return a + b; }, min_batch);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float reduce_unordered_f32(std::span<const float> items, float init = 0.0f,
                                  size_t min_batch = kDefaultMinBatch) noexcept {
    return MapReduce(
        items, init,
        [](const float& v) noexcept { return v; },
        [](float a, float b) noexcept { return a + b; }, min_batch);
}

// What: parallel Map (out-of-place transform); thin host-executor call (F-08/F-15).
// Low-level: ForIndex over Jobs_ParallelFor(Ex); Grain{n} passes as the split hint.
// Cost: one executor dispatch (amortized over batches).
// Thread: worker pool; map_fn must be read-only w.r.t. game state.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one executor dispatch (amortized over batches).
// Source: —
// Since: —
template <typename T, typename U, typename MapFn>
requires std::invocable<MapFn&, const T&>
inline void Map(std::span<const T> in, std::span<U> out, MapFn&& map_fn,
                size_t min_batch = kDefaultMinBatch) noexcept {
    par_map(in, out, std::forward<MapFn>(map_fn), min_batch);
}

// What: parallel MapReduce; deterministic only for an associative combine (R-18).
// Low-level: MapReduce over Jobs_ParallelFor; Grain{n} passes as the split hint.
// Cost: one executor dispatch (amortized over batches).
// Thread: worker pool; both fns must be read-only w.r.t. game state.
template <typename T, typename IdentityT, typename MapFn, typename ReduceFn>
requires (std::invocable<MapFn&, const T&> &&
          std::invocable<ReduceFn&, IdentityT&, std::invoke_result_t<MapFn&, const T&>> &&
          std::invocable<ReduceFn&, IdentityT&, IdentityT&>)
inline IdentityT Reduce(std::span<const T> items, IdentityT init, MapFn&& map_fn,
                        ReduceFn&& reduce_fn, size_t min_batch = kDefaultMinBatch) noexcept {
    return MapReduce(items, std::move(init), std::forward<MapFn>(map_fn),
                     std::forward<ReduceFn>(reduce_fn), min_batch);
}

// What: parallel Reduce with identity map; associative combine required (R-18).
// Low-level: MapReduce over Jobs_ParallelFor; Grain{n} passes as the split hint.
// Cost: one executor dispatch (amortized over batches).
// Thread: worker pool; reduce_fn must be read-only w.r.t. game state.
template <typename T, typename ReduceFn>
requires (std::invocable<ReduceFn&, T&, T> &&
          std::invocable<ReduceFn&, T&, T&>)
inline T Reduce(std::span<const T> items, T init, ReduceFn&& reduce_fn,
                size_t min_batch = kDefaultMinBatch) noexcept {
    return par_reduce(items, std::move(init), std::forward<ReduceFn>(reduce_fn), min_batch);
}

// What: parallel Sort, deterministic by result (fixed merge order, R-18).
// Low-level: par_sort over Jobs_ParallelFor(Ex); Grain{n} passes as the split hint.
// Cost: one executor dispatch per merge level (amortized).
// Thread: worker pool; cmp must be read-only w.r.t. game state.
template <typename T, typename Cmp = ::fn::Less>
requires std::invocable<Cmp&, const T&, const T&>
inline void Sort(std::span<T> items, Cmp cmp = Cmp{},
                 size_t min_batch = kDefaultMinBatch) noexcept {
    par_sort(items, cmp, min_batch);
}

} // namespace fn::par

namespace dota {
namespace par = ::fn::par;
} // namespace dota
