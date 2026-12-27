#pragma once

// SAM-60: par_iter-цепочки query + параллельные алгоритмы как сендеры.
//
// Low-level слой: fn::par::{ForIndex,MapReduce,BestBy,par_sort,...} напрямую
// над спаном + World_GetSoAView() вручную.
// Core: ParQuery<T> — тонкая оболочка над тем же пулом (видно, во что
// разворачивается каждый терминал: двухпроходные батчи fn::par::ForIndex).
// High-level opt-in: collect_sender()/as_sender-обёртки, цепочки .filter.map.
// Кап стрима (64/128) — кап верба: Push сверх капа дропает и ставит
// Overflowed(). Без капа — dota::ParFromSpan над спаном вызывающего;
// collect() растёт через fn::Vec, collect_into() честно режет по буферу.
//
// Low-level эквивалент цепочки (без этого заголовка):
//   fn::par::MapReduce(span, init, map_fn, reduce_fn, batch);

#include "dota/detail/abi_autogen.hpp"
#include "dota/query.hpp"
#include "dota/snapshot.hpp"
#include "fn/algo.hpp"
#include "fn/exec.hpp"
#include "fn/option.hpp"
#include "fn/parallel.hpp"
#include "fn/vec.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace dota {

// Строка снапшота: индекс + заимствованный вид (память колонок — хоста,
// пина нет: живёт тик + 1 grace). Только чтения колонок — никаких verb'ов,
// поэтому безопасна на воркерах при синхронном чтении, пока вызывающий
// держит вид. Sender-цепочки поверх строк ЗАПРЕЩЕНЫ: collect_sender для
// SnapRow удалён из API (static_assert ниже) — отложенный на следующий тик
// sender прочтёт ротированные буферы хоста. Живые хэндлы перед действием
// перепроверяются (serial), здесь — только чтение проекции.
struct SnapRow {
    const SoAEntityView* cols = nullptr;
    uint32_t index = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Vec3 Pos() const noexcept {
        return (cols && cols->positions) ? cols->positions[index] : Vec3{};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float Hp() const noexcept {
        return (cols && cols->healths) ? cols->healths[index] : 0.0f;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float MaxHp() const noexcept {
        return (cols && cols->max_healths) ? cols->max_healths[index] : 0.0f;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float Mana() const noexcept {
        return (cols && cols->manas) ? cols->manas[index] : 0.0f;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint8_t Team() const noexcept {
        return (cols && cols->teams) ? cols->teams[index] : 0u;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Flags() const noexcept {
        return (cols && cols->flags) ? cols->flags[index] : 0u;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Handle Id() const noexcept {
        return (cols && cols->handles) ? cols->handles[index] : Handle{};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Alive() const noexcept { return (Flags() & SoAEntityView::kFlagAlive) != 0u; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsHero() const noexcept { return (Flags() & SoAEntityView::kFlagHero) != 0u; }
};

template <typename T, typename Pred>
class ParQuery;

namespace detail_pq {

// Предикаты цепочек — чистые: operator() const. Замыкания с mutable-состоянием
// сюда нельзя (гонка между ворами); состояние — только через reduce/collect.
template <typename T, typename A, typename B>
struct AndPred {
    A a{};
    B b{};
    bool operator()(const T& v) const noexcept {
        return a(v) && b(v);
    }
};

// Двухпроходной подсчёт совпадений по батчам (порядок — индексный,
// результат не зависит от расписания).
template <typename T, typename Pred>
inline size_t BatchMatchCounts(std::span<const T> items, const Pred& pred,
                               size_t* counts, size_t batches,
                               size_t chunk) noexcept {
    struct Ctx {
        const T* in_ptr;
        size_t total;
        size_t chunk;
        size_t* counts;
        const Pred* pred;
        static void Run(void* raw, uint32_t b) noexcept {
            auto* self = static_cast<Ctx*>(raw);
            const size_t beg = static_cast<size_t>(b) * self->chunk;
            if (beg >= self->total)
                return;
            size_t end = beg + self->chunk;
            if (end > self->total)
                end = self->total;
            size_t c = 0;
            for (size_t i = beg; i < end; ++i) {
                if ((*self->pred)(self->in_ptr[i]))
                    ++c;
            }
            self->counts[b] = c;
        }
    };
    Ctx ctx{items.data(), items.size(), chunk, counts, &pred};
    ::fn::par::ForIndex(batches,
                        [items, &ctx](size_t b) noexcept { Ctx::Run(&ctx, static_cast<uint32_t>(b)); });
    size_t total = 0;
    for (size_t b = 0; b < batches; ++b)
        total += counts[b];
    return total;
}

} // namespace detail_pq

// Нулевой предикат цепочки (в query.hpp только forward-объявление).
template <typename T>
struct IdentityPred {
    constexpr bool operator()(const T&) const noexcept { return true; }
};

// Ленивая параллельная цепочка над спаном. Предикаты хранятся по значению
// (копируемые замыкания), состояние скрытого нет: span + предикат + батч.
template <typename T, typename Pred = IdentityPred<T>>
class ParQuery {
public:
    explicit ParQuery(std::span<const T> items,
                      size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept
        : items_(items), min_batch_(min_batch) {}

    ParQuery(std::span<const T> items, Pred pred, size_t min_batch) noexcept
        : items_(items), pred_(std::move(pred)), min_batch_(min_batch) {}

    size_t Batch() const noexcept { return min_batch_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ParQuery<T, Pred> batch(size_t b) const noexcept {
        return ParQuery<T, Pred>(items_, pred_, b);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename F>
    auto filter(F f) const noexcept {
        detail_pq::AndPred<T, Pred, std::decay_t<F>> both{pred_, std::move(f)};
        return ParQuery<T, decltype(both)>(items_, std::move(both), min_batch_);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t count() const noexcept {
        if (items_.empty())
            return 0;
        if (!UsesPool())
            return CountSeq();
        const size_t batches = BatchCount();
        const size_t chunk = Chunk(batches);
        size_t counts[::fn::par::kMaxBatches]{};
        return detail_pq::BatchMatchCounts(items_, pred_, counts, batches,
                                           chunk);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred2>
    size_t count_if(Pred2 extra) const noexcept {
        return filter(std::move(extra)).count();
    }

    // Ядро: собрать совпадения в caller-буфер. Возвращает число записанных
    // (= count(), усечённое размером буфера). Порядок — индексный.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t collect_into(std::span<T> out) const noexcept {
        if (items_.empty() || out.empty())
            return 0;
        const size_t batches = BatchCount();
        const size_t chunk = Chunk(batches);
        size_t counts[::fn::par::kMaxBatches]{};
        if (!UsesPool()) {
            size_t w = 0;
            for (size_t i = 0; i < items_.size() && w < out.size(); ++i) {
                if (pred_(items_[i]))
                    out[w++] = items_[i];
            }
            return w;
        }
        detail_pq::BatchMatchCounts(items_, pred_, counts, batches, chunk);
        size_t off[::fn::par::kMaxBatches]{};
        size_t acc = 0;
        for (size_t b = 0; b < batches; ++b) {
            off[b] = acc;
            acc += counts[b];
        }
        const size_t total = acc < out.size() ? acc : out.size();
        struct Ctx {
            const T* in_ptr;
            T* out_ptr;
            size_t total_items;
            size_t chunk;
            size_t* off;
            size_t cap;
            const Pred* pred;
            static void Run(void* raw, uint32_t b) noexcept {
                auto* self = static_cast<Ctx*>(raw);
                const size_t beg = static_cast<size_t>(b) * self->chunk;
                if (beg >= self->total_items)
                    return;
                size_t end = beg + self->chunk;
                if (end > self->total_items)
                    end = self->total_items;
                size_t w = self->off[b];
                for (size_t i = beg; i < end && w < self->cap; ++i) {
                    if ((*self->pred)(self->in_ptr[i]))
                        self->out_ptr[w++] = self->in_ptr[i];
                }
            }
        };
        Ctx ctx{items_.data(), out.data(), items_.size(), chunk, off,
                out.size(), &pred_};
        ::fn::par::ForIndex(batches, [&ctx](size_t b) noexcept {
            Ctx::Run(&ctx, static_cast<uint32_t>(b));
        });
        return total;
    }

    // Материализация в растущий Vec. Порядок индексный, реаллокаций нет
    // (размер известен заранее из параллельного count()); само копирование —
    // двухпроходное параллельное через collect_into.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ::fn::Vec<T> collect() const {
        ::fn::Vec<T> out;
        const size_t n = count();
        if (n == 0)
            return out;
        out.Reserve(n < 0xFFFFFFFFu ? static_cast<uint32_t>(n) : 0xFFFFFFFFu);
        if constexpr (std::is_default_constructible_v<T>) {
            if (UsesPool() && n > 1) {
                for (size_t i = 0; i < n; ++i)
                    out.Push(T{});
                collect_into(out.AsMutSpan());
                return out;
            }
        }
        for (size_t i = 0; i < items_.size(); ++i) {
            if (pred_(items_[i]))
                out.Push(items_[i]);
        }
        return out;
    }

    // Sender-вариант: счёт на пуле, результат — на текущем продолжении.
    // Не блокирует игровой поток: scope.spawn(q.collect_sender() |
    // continues_on(GameTick()) | then(use)). Спан захватывается по значению
    // для позднего исполнения. Для строк снапшота ЗАПРЕЩЁН (ловится типом):
    // SnapRow заимствует колонки хоста без пина — используйте блокирующий
    // collect(), пока вызывающий держит вид.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    auto collect_sender() const noexcept {
        static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                      "dota::ParQuery<SnapRow>::collect_sender forbidden: "
                      "SnapRow borrows host columns without a pin; use "
                      "blocking collect() while the caller holds the view");
        ParQuery self = *this;
        return ::fn::exec::Just() |
               ::fn::exec::ContinuesOn(::fn::exec::WorkerPool()) |
               ::fn::exec::Then([self]() mutable { return self.collect(); });
    }

    // Ordered reduce: сборка по дереву в индексном порядке, результат
    // бит-в-бит равен последовательному при любом батчинге.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename IdentityT, typename MapFn, typename ReduceFn>
    IdentityT reduce(IdentityT init, MapFn map_fn, ReduceFn reduce_fn) const noexcept {
        if (items_.empty())
            return init;
        if (!UsesPool()) {
            IdentityT acc = init;
            for (size_t i = 0; i < items_.size(); ++i) {
                if (pred_(items_[i]))
                    acc = reduce_fn(acc, map_fn(items_[i]));
            }
            return acc;
        }
        const size_t batches = BatchCount();
        const size_t chunk = Chunk(batches);
        IdentityT partials[::fn::par::kMaxBatches];
        for (size_t b = 0; b < batches; ++b)
            partials[b] = init;
        struct Ctx {
            const T* in_ptr;
            size_t total;
            size_t chunk;
            IdentityT* partials;
            const Pred* pred;
            MapFn* map_fn;
            ReduceFn* reduce_fn;
            static void Run(void* raw, uint32_t b) noexcept {
                auto* self = static_cast<Ctx*>(raw);
                const size_t beg = static_cast<size_t>(b) * self->chunk;
                if (beg >= self->total)
                    return;
                size_t end = beg + self->chunk;
                if (end > self->total)
                    end = self->total;
                IdentityT local = self->partials[b];
                for (size_t i = beg; i < end; ++i) {
                    if ((*self->pred)(self->in_ptr[i]))
                        local = (*self->reduce_fn)(local, (*self->map_fn)(self->in_ptr[i]));
                }
                self->partials[b] = std::move(local);
            }
        };
        Ctx ctx{items_.data(), items_.size(), chunk, partials, &pred_,
                &map_fn, &reduce_fn};
        ::fn::par::ForIndex(batches, [&ctx](size_t b) noexcept {
            Ctx::Run(&ctx, static_cast<uint32_t>(b));
        });
        IdentityT acc = init;
        for (size_t b = 0; b < batches; ++b) {
            if (b * chunk < items_.size())
                acc = reduce_fn(acc, partials[b]);
        }
        return acc;
    }

    // Минимальный индекс совпадения: параллельный par_find, детерминированно
    // (побаточный локальный минимум + глобальный минимум), {} если нет.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred2>
    ::fn::Option<size_t> find_index(Pred2 extra) const noexcept {
        detail_pq::AndPred<T, Pred, std::decay_t<Pred2>> both{
            pred_, std::move(extra)};
        return ::fn::par::par_find(items_, both, min_batch_);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred2>
    bool any(Pred2 extra) const noexcept {
        return find_index(std::move(extra)).HasValue();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    ::fn::Option<T> min_by(ScoreFn score_fn) const noexcept {
        ::fn::Option<size_t> best;
        float best_s = 0.0f;
        for (size_t i = 0; i < items_.size(); ++i) {
            if (!pred_(items_[i]))
                continue;
            const float s = detail_query::ScoreOf(score_fn(items_[i]));
            if (!(s == s))
                continue;
            if (!best.HasValue() || s < best_s) {
                best = ::fn::Option<size_t>(i);
                best_s = s;
            }
        }
        if (!best.HasValue())
            return {};
        return ::fn::Option<T>(items_[best.Value()]);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    ::fn::Option<T> max_by(ScoreFn score_fn) const noexcept {
        ::fn::Option<size_t> best;
        float best_s = 0.0f;
        for (size_t i = 0; i < items_.size(); ++i) {
            if (!pred_(items_[i]))
                continue;
            const float s = detail_query::ScoreOf(score_fn(items_[i]));
            if (!(s == s))
                continue;
            if (!best.HasValue() || s > best_s) {
                best = ::fn::Option<size_t>(i);
                best_s = s;
            }
        }
        if (!best.HasValue())
            return {};
        return ::fn::Option<T>(items_[best.Value()]);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename MapFn>
    auto map(MapFn map_fn) const noexcept;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
    bool UsesPool() const noexcept {
        const size_t eff = min_batch_ > 0 ? min_batch_ : 1;
        return items_.size() > eff && items_.size() > 1 &&
               ::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_ParallelFor;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t CountSeq() const noexcept {
        size_t c = 0;
        for (size_t i = 0; i < items_.size(); ++i) {
            if (pred_(items_[i]))
                ++c;
        }
        return c;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t BatchCount() const noexcept {
        const size_t eff = min_batch_ > 0 ? min_batch_ : 1;
        return ::fn::par::detail::ComputeBatches(items_.size(), eff);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Chunk(size_t batches) const noexcept {
        return (items_.size() + batches - 1) / batches;
    }

    std::span<const T> items_{};
    Pred pred_{};
    size_t min_batch_ = ::fn::par::kDefaultMinBatch;
};

// Цепочка после map(): значения типа U вычисляются лениво, терминалы те же.
template <typename T, typename U, typename Pred, typename MapFn>
class MappedQuery {
public:
    MappedQuery(std::span<const T> items, Pred pred, MapFn map_fn,
                size_t min_batch) noexcept
        : items_(items), pred_(std::move(pred)), map_fn_(std::move(map_fn)),
          min_batch_(min_batch) {}

    size_t count() const noexcept {
        if (items_.empty())
            return 0;
        if (!UsesPool()) {
            size_t c = 0;
            for (size_t i = 0; i < items_.size(); ++i)
                if (pred_(items_[i]))
                    ++c;
            return c;
        }
        const size_t batches = BatchCount();
        const size_t chunk = Chunk(batches);
        size_t counts[::fn::par::kMaxBatches]{};
        return detail_pq::BatchMatchCounts(items_, pred_, counts, batches,
                                           chunk);
    }

    // Двухпроходной параллельный сбор: подсчёт совпадений по батчам, затем
    // параллельная запись map-результатов по префикс-смещениям. Порядок —
    // индексный, результат бит-в-бит равен последовательному.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t collect_into(std::span<U> out) const noexcept {
        if (items_.empty() || out.empty())
            return 0;
        if (!UsesPool()) {
            size_t w = 0;
            for (size_t i = 0; i < items_.size() && w < out.size(); ++i) {
                if (pred_(items_[i]))
                    out[w++] = map_fn_(items_[i]);
            }
            return w;
        }
        const size_t batches = BatchCount();
        const size_t chunk = Chunk(batches);
        size_t counts[::fn::par::kMaxBatches]{};
        detail_pq::BatchMatchCounts(items_, pred_, counts, batches, chunk);
        size_t off[::fn::par::kMaxBatches]{};
        size_t acc = 0;
        for (size_t b = 0; b < batches; ++b) {
            off[b] = acc;
            acc += counts[b];
        }
        const size_t total = acc < out.size() ? acc : out.size();
        struct Ctx {
            const T* in_ptr;
            U* out_ptr;
            size_t total_items;
            size_t chunk;
            size_t* off;
            size_t cap;
            const Pred* pred;
            const MapFn* map_fn;
            static void Run(void* raw, uint32_t b) noexcept {
                auto* self = static_cast<Ctx*>(raw);
                const size_t beg = static_cast<size_t>(b) * self->chunk;
                if (beg >= self->total_items)
                    return;
                size_t end = beg + self->chunk;
                if (end > self->total_items)
                    end = self->total_items;
                size_t w = self->off[b];
                for (size_t i = beg; i < end && w < self->cap; ++i) {
                    if ((*self->pred)(self->in_ptr[i]))
                        self->out_ptr[w++] = (*self->map_fn)(self->in_ptr[i]);
                }
            }
        };
        Ctx ctx{items_.data(), out.data(), items_.size(), chunk, off,
                out.size(), &pred_, &map_fn_};
        ::fn::par::ForIndex(batches, [&ctx](size_t b) noexcept {
            Ctx::Run(&ctx, static_cast<uint32_t>(b));
        });
        return total;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ::fn::Vec<U> collect() const {
        ::fn::Vec<U> out;
        const size_t n = count();
        if (n == 0)
            return out;
        out.Reserve(n < 0xFFFFFFFFu ? static_cast<uint32_t>(n) : 0xFFFFFFFFu);
        if constexpr (std::is_default_constructible_v<U>) {
            if (UsesPool() && n > 1) {
                for (size_t i = 0; i < n; ++i)
                    out.Push(U{});
                collect_into(out.AsMutSpan());
                return out;
            }
        }
        for (size_t i = 0; i < items_.size(); ++i) {
            if (pred_(items_[i]))
                out.Push(map_fn_(items_[i]));
        }
        return out;
    }

    // Тот же захват спана для позднего исполнения. Для строк снапшота
    // ЗАПРЕЩЁН (ловится типом): входной спан SnapRow заимствует колонки
    // хоста без пина — используйте блокирующий collect(), пока вызывающий
    // держит вид.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    auto collect_sender() const noexcept {
        static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                      "dota::MappedQuery<SnapRow>::collect_sender forbidden: "
                      "SnapRow borrows host columns without a pin; use "
                      "blocking collect() while the caller holds the view");
        MappedQuery self = *this;
        return ::fn::exec::Just() |
               ::fn::exec::ContinuesOn(::fn::exec::WorkerPool()) |
               ::fn::exec::Then([self]() mutable { return self.collect(); });
    }

    // Ordered reduce поверх map: побатчличные локальные свёртки на пуле,
    // сборка в индексном порядке — бит-в-бит равен последовательному.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename IdentityT, typename ReduceFn>
    IdentityT reduce(IdentityT init, ReduceFn reduce_fn) const noexcept {
        if (items_.empty())
            return init;
        if constexpr (std::is_default_constructible_v<IdentityT> &&
                      std::is_copy_assignable_v<IdentityT>) {
            if (UsesPool() && items_.size() > 1) {
                const size_t batches = BatchCount();
                const size_t chunk = Chunk(batches);
                IdentityT partials[::fn::par::kMaxBatches];
                for (size_t b = 0; b < batches; ++b)
                    partials[b] = init;
                struct Ctx {
                    const T* in_ptr;
                    size_t total;
                    size_t chunk;
                    IdentityT* partials;
                    const Pred* pred;
                    const MapFn* map_fn;
                    const ReduceFn* reduce_fn;
                    static void Run(void* raw, uint32_t b) noexcept {
                        auto* self = static_cast<Ctx*>(raw);
                        const size_t beg = static_cast<size_t>(b) * self->chunk;
                        if (beg >= self->total)
                            return;
                        size_t end = beg + self->chunk;
                        if (end > self->total)
                            end = self->total;
                        IdentityT local = self->partials[b];
                        for (size_t i = beg; i < end; ++i) {
                            if ((*self->pred)(self->in_ptr[i]))
                                local = (*self->reduce_fn)(
                                    local, (*self->map_fn)(self->in_ptr[i]));
                        }
                        self->partials[b] = std::move(local);
                    }
                };
                Ctx ctx{items_.data(), items_.size(), chunk, partials,
                        &pred_, &map_fn_, &reduce_fn};
                ::fn::par::ForIndex(batches, [&ctx](size_t b) noexcept {
                    Ctx::Run(&ctx, static_cast<uint32_t>(b));
                });
                IdentityT acc = init;
                for (size_t b = 0; b < batches; ++b) {
                    if (b * chunk < items_.size())
                        acc = reduce_fn(acc, partials[b]);
                }
                return acc;
            }
        }
        IdentityT acc = init;
        for (size_t i = 0; i < items_.size(); ++i) {
            if (pred_(items_[i]))
                acc = reduce_fn(acc, map_fn_(items_[i]));
        }
        return acc;
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
    bool UsesPool() const noexcept {
        const size_t eff = min_batch_ > 0 ? min_batch_ : 1;
        return items_.size() > eff && items_.size() > 1 &&
               ::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_ParallelFor;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t BatchCount() const noexcept {
        const size_t eff = min_batch_ > 0 ? min_batch_ : 1;
        return ::fn::par::detail::ComputeBatches(items_.size(), eff);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Chunk(size_t batches) const noexcept {
        return (items_.size() + batches - 1) / batches;
    }

    std::span<const T> items_{};
    Pred pred_{};
    MapFn map_fn_{};
    size_t min_batch_ = ::fn::par::kDefaultMinBatch;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename Pred>
template <typename MapFn>
inline auto ParQuery<T, Pred>::map(MapFn map_fn) const noexcept {
    return MappedQuery<T, std::invoke_result_t<MapFn&, const T&>, Pred,
                        std::decay_t<MapFn>>(items_, pred_, std::move(map_fn),
                                             min_batch_);
}

// Некэппированный вход в par-цепочки: ParQuery напрямую над спаном
// вызывающего, без стримовых капов 64/128. Кап стрима — свойство верба
// (хост отдаёт не более MaxCap хэндлов за вызов), а не лимит запроса:
// полный набор собирается вызывающим (повторные Into-вызовы / свой буфер),
// затем один ParFromSpan покрывает его целиком.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline ParQuery<T, IdentityPred<T>> ParFromSpan(
    std::span<const T> items,
    size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
    return ParQuery<T, IdentityPred<T>>(items, min_batch);
}

// Строки снапшота как par-источник. Строка — POD (вид + индекс), хранилище
// строк — у вызывающего: FillSnapRows(snap, rows) одним линейным проходом,
// FillSnapRowsPar — тем же проходом на пуле (индексы независимы, порядок
// индексный). Дальше ParQuery<SnapRow>(rows.AsSpan()) — цепочки только по
// колонкам, verb'ов нет, воркеры безопасны. Живые хэндлы перед действием
// перепроверить.
//
// Low-level эквивалент: цикл по SoAEntityView.count с чтением cols.*[i].
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void FillSnapRows(const SnapshotView& snap, ::fn::Vec<SnapRow>& out) {
    out.Clear();
    const size_t n = snap.Size();
    if (n == 0)
        return;
    out.Reserve(n < 0xFFFFFFFFu ? static_cast<uint32_t>(n) : 0xFFFFFFFFu);
    for (uint32_t i = 0; i < static_cast<uint32_t>(n); ++i)
        out.Push(SnapRow{&snap.cols, i});
}

// Пул-вариант: индекс строки i независим от остальных, запись —
// в фиксированный слот (без гонок), порядок индексный.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void FillSnapRowsPar(const SnapshotView& snap, ::fn::Vec<SnapRow>& out) {
    out.Clear();
    const size_t n = snap.Size();
    if (n == 0)
        return;
    out.Reserve(n < 0xFFFFFFFFu ? static_cast<uint32_t>(n) : 0xFFFFFFFFu);
    for (uint32_t i = 0; i < static_cast<uint32_t>(n); ++i)
        out.Push(SnapRow{});
    std::span<SnapRow> dst = out.AsMutSpan();
    const SoAEntityView* cols = &snap.cols;
    ::fn::par::ForIndex(n, [dst, cols](size_t i) noexcept {
        dst[i] = SnapRow{cols, static_cast<uint32_t>(i)};
    });
}

// Query поверх грида: кандидаты берутся из SpatialGrid::RowsInRadius
// (grid-ускорение вместо линейного скана всех строк), дальше — обычный
// ParQuery<SnapRow> только по колонкам снапшота. Возвращает число строк
// в out, порядок — возрастание индексов (порядок грида).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t SnapRowsInRadius(const SnapshotView& snap,
                               const SpatialGrid& grid, Vec3 center,
                               float radius, ::fn::Vec<SnapRow>& out) {
    out.Clear();
    if (!grid.IsBuilt() || radius < 0.0f)
        return 0;
    const size_t n = snap.Size();
    if (n == 0)
        return 0;
    // Индексный scratch вызывающего: grid пишет строки сюда, затем SnapRow.
    ::fn::Vec<uint32_t> rows;
    rows.Reserve(n < 0xFFFFFFFFu ? static_cast<uint32_t>(n) : 0xFFFFFFFFu);
    for (uint32_t i = 0; i < static_cast<uint32_t>(n); ++i)
        rows.Push(0u);
    const size_t m = grid.RowsInRadius(center, radius, rows.AsMutSpan());
    out.Reserve(m < 0xFFFFFFFFu ? static_cast<uint32_t>(m) : 0xFFFFFFFFu);
    for (size_t k = 0; k < m; ++k)
        out.Push(SnapRow{&snap.cols, rows[k]});
    return m;
}

// Параллельные алгоритмы как сендеры (as_sender-формы): счёт на пуле,
// ожидание — корутиной через AsyncSlot, без блокировки игрового потока.
template <typename T, typename Cmp = ::fn::Less>
inline auto par_sort_sender(std::span<T> items, Cmp cmp = Cmp{},
                            size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
    static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                  "dota::par_sort_sender<SnapRow> forbidden: SnapRow borrows "
                  "host columns without a pin");
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([items, cmp, min_batch]() mutable noexcept {
               ::fn::par::par_sort(items, cmp, min_batch);
           });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
inline auto par_partition_sender(std::span<const T> in, std::span<T> out,
                                 PredFn pred_fn,
                                 size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
    static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                  "dota::par_partition_sender<SnapRow> forbidden: SnapRow "
                  "borrows host columns without a pin");
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([in, out, pred_fn, min_batch]() mutable noexcept {
               return ::fn::par::par_partition(in, out, pred_fn, min_batch);
           });
}

template <typename T, typename Cmp = ::fn::Less>
inline auto par_minmax_sender(std::span<const T> items, Cmp cmp = Cmp{},
                              size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
    static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                  "dota::par_minmax_sender<SnapRow> forbidden: SnapRow borrows "
                  "host columns without a pin");
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([items, cmp, min_batch]() mutable noexcept {
               return ::fn::par::par_minmax(items, cmp, min_batch);
           });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PredFn>
inline auto par_count_if_sender(std::span<const T> items, PredFn pred_fn,
                                size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
    static_assert(!std::is_same_v<std::decay_t<T>, SnapRow>,
                  "dota::par_count_if_sender<SnapRow> forbidden: SnapRow "
                  "borrows host columns without a pin");
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([items, pred_fn, min_batch]() mutable noexcept {
               return ::fn::par::par_count_if(items, pred_fn, min_batch);
           });
}

// Определения .par() для стримов (объявлены в dota/query.hpp): та же выборка,
// одна точка перехода в параллельный ParQuery. Покрывает буферизованный
// префикс стрима (кап верба виден через Overflowed()); полный набор без капа —
// через dota::ParFromSpan над спаном вызывающего.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename TUnit, size_t MaxCap>
inline ParQuery<TUnit, IdentityPred<TUnit>>
UnitStream<TUnit, MaxCap>::par() const noexcept {
    return ParQuery<TUnit, IdentityPred<TUnit>>(AsSpan());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, size_t MaxCap>
inline ParQuery<T, IdentityPred<T>> ObjectStream<T, MaxCap>::par() const noexcept {
    return ParQuery<T, IdentityPred<T>>(AsSpan());
}

} // namespace dota
