#pragma once

// SAM-60: speculative evaluation (M3), generic-примитив без привязки к симуляции.
//
// Low-level слой: fn::par::ForIndex по вариантам вручную + свои StopSource.
// Core: fn::exec::speculate(policy, variants...) — тонкая обёртка над тем же.
// High-level: привязка к sim::World — задача SAM-41, здесь только примитив.
//
// Low-level эквивалент (без этого заголовка):
//   fn::StopSource cancel[N];
//   float score[N]; fn::par::ForIndex(N, 1, [&](size_t i){ score[i] = f[i](cancel[i].token()); });
//   // детерминированный выбор первого подходящего в индексном порядке.

#include "fn/exec.hpp"
#include "fn/parallel.hpp"
#include "fn/stop_token.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <tuple>
#include <type_traits>
#include <utility>

// Forward-only: snapshot-перегрузки ниже принимают SnapshotView только по
// ссылке (вариант читает вид, verb'ов нет). Полная dota/snapshot.hpp здесь
// запрещена: тир T2 не включает dota/-заголовки (только abi_autogen.hpp и
// units.hpp), иначе ломается тировое замыкание (см. just fn-budget-check).
// Вызывающий snapshot-формы уже имеет полный тип (вид получают через
// World::Snapshot()).
namespace dota { struct SnapshotView; }

namespace fn::exec {

// Политика выбора победителя. Порядок проверки — всегда индексный:
// при одинаковых оценках побеждает меньший индекс, независимо от батчинга.
struct FirstAbove {
    float cutoff = 0.0f;
};

template <typename Pred>
struct FirstSatisfying {
    Pred pred{};
};

template <typename Pred>
constexpr FirstSatisfying<std::decay_t<Pred>> first_satisfying(Pred&& p) noexcept {
    return FirstSatisfying<std::decay_t<Pred>>{std::forward<Pred>(p)};
}

constexpr FirstAbove first_above(float cutoff) noexcept {
    return FirstAbove{cutoff};
}

struct SpecOutcome {
    float score = 0.0f;
    size_t index = 0;
    bool decided = false; // false = никто не прошёл политику (score = max)
};

// Вариант-кандидат: оценка от StopToken'а (свой токен на вариант).
// cancel — источник отмены ЭТОГО варианта (может быть nullptr): проигравшим
// дёргают request_stop(), чтобы длинные оценки свернулись на проверках токена.
template <typename Fn>
struct Speculative {
    Fn fn{};
    ::fn::StopSource* cancel = nullptr;
};

template <typename Fn>
constexpr Speculative<std::decay_t<Fn>> speculate_variant(Fn&& f,
                                                         ::fn::StopSource* s = nullptr) noexcept {
    return Speculative<std::decay_t<Fn>>{std::forward<Fn>(f), s};
}

namespace detail_spec {

template <typename V>
inline float EvalOne(const V& v) noexcept {
    const ::fn::StopToken tok =
        v.cancel ? v.cancel->token() : ::fn::StopToken{};
    if (tok.stop_requested())
        return std::numeric_limits<float>::quiet_NaN();
    return static_cast<float>(v.fn(tok));
}

template <typename Tuple, size_t... I>
inline void EvalAt(const Tuple& tup, size_t idx, float* scores,
                   std::index_sequence<I...>) noexcept {
    ((I == idx ? (scores[idx] = EvalOne(std::get<I>(tup)), static_cast<void>(0))
               : static_cast<void>(0)),
     ...);
}

// Snapshot-bound оценка: вариант читает только снапшот (worker-safe,
// verb'ов нет). Поддержаны обе арности варианта:
//   float fn(StopToken) и float fn(const SnapshotView&, StopToken).
template <typename V>
inline float EvalOneSnap(const V& v, const ::dota::SnapshotView& snap) noexcept {
    const ::fn::StopToken tok =
        v.cancel ? v.cancel->token() : ::fn::StopToken{};
    if (tok.stop_requested())
        return std::numeric_limits<float>::quiet_NaN();
    using Fn = std::decay_t<decltype(v.fn)>;
    if constexpr (std::is_invocable_v<const Fn&, const ::dota::SnapshotView&,
                                      ::fn::StopToken>) {
        return static_cast<float>(v.fn(snap, tok));
    } else {
        return static_cast<float>(v.fn(tok));
    }
}

template <typename Tuple, size_t... I>
inline void EvalSnapAt(const Tuple& tup, size_t idx,
                       const ::dota::SnapshotView& snap, float* scores,
                       std::index_sequence<I...>) noexcept {
    ((I == idx
          ? (scores[idx] = EvalOneSnap(std::get<I>(tup), snap),
             static_cast<void>(0))
          : static_cast<void>(0)),
     ...);
}

inline size_t ApplyPolicy(const FirstAbove& pol, const float* scores,
                          size_t count) noexcept {
    for (size_t i = 0; i < count; ++i) {
        const float s = scores[i];
        if (s == s && s >= pol.cutoff)
            return i;
    }
    return count; // никто не прошёл
}

template <typename Pred>
inline size_t ApplyPolicy(const FirstSatisfying<Pred>& pol, const float* scores,
                          size_t count) noexcept {
    for (size_t i = 0; i < count; ++i) {
        const float s = scores[i];
        if (s == s && pol.pred(s))
            return i;
    }
    return count;
}

template <typename Tuple, size_t... I>
inline void CancelLosers(const Tuple& tup, size_t winner,
                         std::index_sequence<I...>) noexcept {
    ((I != winner ? (std::get<I>(tup).cancel
                         ? (std::get<I>(tup).cancel->request_stop(),
                            static_cast<void>(0))
                         : static_cast<void>(0))
                  : static_cast<void>(0)),
     ...);
}

} // namespace detail_spec

// Волновая оценка вариантов на пуле: волна — параллельный ForIndex,
// после каждой волны — детерминированная проверка политики в индексном
// порядке. Нашёл победителя — отменяем остальных (request_stop), дальше
// не считаем, бюджет пула освобождён. wave = размер волны (0/all = все сразу).
// Блокирует вызывающего: с игрового потока — только speculate_sender
// (варианты-сендеры на снапшоте, та же политика и отмены, пул свободен
// между волнами).
template <typename Policy, typename... Vs>
inline SpecOutcome speculate(Policy pol, size_t wave, const Vs&... vs) noexcept {
    constexpr size_t kN = sizeof...(Vs);
    static_assert(kN > 0, "fn::exec::speculate needs at least one variant");
    static_assert(kN <= 32, "fn::exec::speculate: too many variants for stack scores");
    const auto tup = std::forward_as_tuple(vs...);
    float scores[kN];
    for (size_t i = 0; i < kN; ++i)
        scores[i] = std::numeric_limits<float>::quiet_NaN();
    const size_t w = (wave == 0 || wave > kN) ? kN : wave;
    for (size_t lo = 0; lo < kN; lo += w) {
        size_t hi = lo + w;
        if (hi > kN)
            hi = kN;
        ::fn::par::ForIndex(
            hi - lo, 1,
            [&tup, &scores, lo](size_t k) noexcept {
                detail_spec::EvalAt(tup, lo + k, scores,
                                    std::make_index_sequence<kN>{});
            });
        const size_t win = detail_spec::ApplyPolicy(pol, scores, hi);
        if (win < hi) {
            detail_spec::CancelLosers(tup, win, std::make_index_sequence<kN>{});
            return SpecOutcome{scores[win], win, true};
        }
    }
    // Никто не прошёл: честно undecided, score = максимум из посчитанных.
    size_t best = kN;
    for (size_t i = 0; i < kN; ++i) {
        if (!(scores[i] == scores[i]))
            continue;
        if (best == kN || scores[i] > scores[best])
            best = i;
    }
    if (best == kN)
        return SpecOutcome{std::numeric_limits<float>::quiet_NaN(), 0, false};
    return SpecOutcome{scores[best], best, false};
}

template <typename Policy, typename... Vs>
inline SpecOutcome speculate(Policy pol, const Vs&... vs) noexcept {
    return speculate(pol, size_t{0}, vs...);
}

// Волны поверх снапшота (общее ядро sender-форм): каждая волна — отдельный
// ForIndex-барьер на пуле, бюджет пула между волнами освобождён (состояние
// волны — стек вызывающего, слоты вариант-сендеров не держатся между
// волнами). Выбор политики — в индексном порядке, проигравшие отменяются
// через request_stop сразу после решения волны.
template <typename Policy, typename Tuple, size_t... I>
inline SpecOutcome RunSnapWaves(Policy pol, const ::dota::SnapshotView& snap,
                                const Tuple& tup, size_t wave,
                                std::index_sequence<I...>) noexcept {
    constexpr size_t kN = sizeof...(I);
    static_assert(kN > 0, "fn::exec::speculate needs at least one variant");
    static_assert(kN <= 32, "fn::exec::speculate: too many variants for stack scores");
    float scores[kN];
    for (size_t i = 0; i < kN; ++i)
        scores[i] = std::numeric_limits<float>::quiet_NaN();
    const size_t w = (wave == 0 || wave > kN) ? kN : wave;
    for (size_t lo = 0; lo < kN; lo += w) {
        size_t hi = lo + w;
        if (hi > kN)
            hi = kN;
        ::fn::par::ForIndex(
            hi - lo, 1,
            [&tup, &snap, &scores, lo](size_t k) noexcept {
                detail_spec::EvalSnapAt(tup, lo + k, snap, scores,
                                        std::make_index_sequence<kN>{});
            });
        const size_t win = detail_spec::ApplyPolicy(pol, scores, hi);
        if (win < hi) {
            detail_spec::CancelLosers(tup, win, std::make_index_sequence<kN>{});
            return SpecOutcome{scores[win], win, true};
        }
    }
    size_t best = kN;
    for (size_t i = 0; i < kN; ++i) {
        if (!(scores[i] == scores[i]))
            continue;
        if (best == kN || scores[i] > scores[best])
            best = i;
    }
    if (best == kN)
        return SpecOutcome{std::numeric_limits<float>::quiet_NaN(), 0, false};
    return SpecOutcome{scores[best], best, false};
}

// Неблокирующая форма: вся спекуляция — один sender на пуле
// (Schedule(WorkerPool) | Then(волны)). Вызывающий (игровой) поток не
// блокируется: speculate_sender(...) | continues_on(GameTick()) | then(use).
// Варианты сверх wave — не стартуют (волна не началась), бюджет пула
// освобождён между волнами.
template <typename Policy, typename... Vs>
inline auto speculate_sender(Policy pol, size_t wave, const Vs&... vs) noexcept {
    auto tup = std::make_tuple(vs...);
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([pol, tup, wave]() mutable noexcept {
               return std::apply(
                   [&](const auto&... v) noexcept {
                       return speculate(pol, wave, v...);
                   },
                   tup);
           });
}

template <typename Policy, typename... Vs>
inline auto speculate_sender(Policy pol, const Vs&... vs) noexcept {
    return speculate_sender(pol, size_t{0}, vs...);
}

// Snapshot-bound sender-форма: варианты-сендеры на снапшоте — оценка читает
// только колонки снапшота (worker-safe), verb'ов нет. Арность варианта —
// float(StopToken) или float(const SnapshotView&, StopToken).
template <typename Policy, typename... Vs>
inline auto speculate_sender(Policy pol, const ::dota::SnapshotView& snap,
                             size_t wave, const Vs&... vs) noexcept {
    auto tup = std::make_tuple(vs...);
    return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
           ::fn::exec::Then([pol, snap, tup, wave]() mutable noexcept {
               return RunSnapWaves(pol, snap, tup, wave,
                                   std::make_index_sequence<sizeof...(Vs)>{});
           });
}

template <typename Policy, typename... Vs>
inline auto speculate_sender(Policy pol, const ::dota::SnapshotView& snap,
                             const Vs&... vs) noexcept {
    return speculate_sender(pol, snap, size_t{0}, vs...);
}

} // namespace fn::exec
