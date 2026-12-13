#pragma once

// SAM-60: snapshot-consistent reads (M2) + public spatial grid (§7.4).
//
// Low-level слой: SoAEntityView из World_GetSoAView(), тик из GameRules_GetTick().
// Core: SnapshotView — иммутабельная версионированная проекция тика.
// High-level opt-in: SpatialGrid поверх снапшота, SnapshotScheduler для exec.
//
// Low-level эквивалент всего файла (без этого заголовка):
//   auto cols = ::dota::detail::g_Api->World_GetSoAView();
//   uint32_t tick = ::dota::detail::g_Api->GameRules_GetTick();
//   // читать только cols.*, только пока тик хоста <= tick + 1.

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/parallel.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace dota {

namespace detail_snapshot {

// SDK-эмуляция Jobs_SnapshotAcquire/Release: счётчик живых снапшотов.
// Хост-вербов пока нет (таблица не меняется), инвариант держится здесь:
// воркер без живого снапшота читать мир не вправе (см.
// AssertSnapshotReadable). Счётчик — только для debug-диагностики и
// запрета чтения вне снапшота, не для управления памятью хоста.
inline std::atomic<int>& ActiveSnapshots() noexcept {
    static std::atomic<int> s{0};
    return s;
}

} // namespace detail_snapshot

struct SnapshotView; // defined below; World::Snapshot family names it first

namespace World {
inline SnapshotView Snapshot() noexcept;
} // namespace World
inline SnapshotView SnapshotAcquire() noexcept;
inline SnapshotView World_SnapshotAcquire() noexcept;

// Имутабельный снапшот читаемой проекции мира на начало тика.
// Памятью колонок владеет хост; SDK только заимствует. Живёт тик + 1 grace:
// тик хоста (GameRules_GetTick) обязан быть <= tick + 1, иначе вид просрочен.
// Взятие через World::Snapshot()/SnapshotAcquire() регистрируется в счётчике
// живых снапшотов (SDK-эмуляция Jobs_SnapshotAcquire); Release() снимает
// регистрацию (эмуляция Jobs_SnapshotRelease) и инвалидирует вид.
struct SnapshotView {
    uint32_t tick = 0;
    SoAEntityView cols{};
    bool has_tick = false;

    uint64_t host_snap_ = 0; // SAM-57: ручка Jobs_SnapshotAcquire (0 = верба нет)

    bool IsValid() const noexcept { return has_tick; }
    size_t Size() const noexcept { return cols.count; }
    uint32_t Tick() const noexcept { return tick; }

    // Просрочка вида относительно текущего тика хоста. Беззнаковая арифметика —
    // переживает wraparound тика.
    bool IsExpired() const noexcept {
        if (!has_tick || !detail::g_Api || !detail::g_Api->GameRules_GetTick)
            return false; // без часов хоста срок проверить нечем — не врём
        const uint32_t now = detail::g_Api->GameRules_GetTick();
        return (now - tick) > 1u;
    }

    void Release() noexcept {
        // SAM-57: Jobs_SnapshotRelease, когда верб есть; иначе только
        // SDK-регистрация. Инвалидация вида — в обоих случаях.
        if (host_snap_ != 0) {
            if (detail::g_Api && detail::g_Api->Jobs_SnapshotRelease)
                detail::g_Api->Jobs_SnapshotRelease(host_snap_);
            host_snap_ = 0;
        }
        if (owns_) {
            owns_ = false;
            detail_snapshot::ActiveSnapshots().fetch_sub(
                1, std::memory_order_acq_rel);
        }
        tick = 0;
        cols = SoAEntityView{};
        has_tick = false;
    }

private:
    friend SnapshotView World::Snapshot() noexcept;
    friend SnapshotView SnapshotAcquire() noexcept;
    friend SnapshotView World_SnapshotAcquire() noexcept;
    bool owns_ = false;
};

namespace World {

// Захват снапшота в начале тика. Только читаемые SoA-колонки, не весь мир.
// Регистрирует снапшот как живой (см. SnapshotAcquire); пара — Release().
// SAM-57: при наличии верба дополнительно берётся host-ручка
// Jobs_SnapshotAcquire (интерфейс; наполнение — задача [5/8]); SDK-счётчик
// живых снапшотов движется в обоих случаях (на нём стоят тесты).
inline SnapshotView Snapshot() noexcept {
    SnapshotView snap;
    if (!detail::g_Api)
        return snap;
    if (detail::g_Api->GameRules_GetTick)
        snap.tick = detail::g_Api->GameRules_GetTick();
    else
        return snap;
    if (!detail::g_Api->World_GetSoAView)
        return snap;
    snap.cols = detail::g_Api->World_GetSoAView();
    snap.has_tick = true;
    snap.owns_ = true;
    if (detail::g_Api->Jobs_SnapshotAcquire)
        snap.host_snap_ = detail::g_Api->Jobs_SnapshotAcquire(snap.tick);
    detail_snapshot::ActiveSnapshots().fetch_add(1,
                                                 std::memory_order_acq_rel);
    return snap;
}

} // namespace World

inline SnapshotView World_SnapshotAcquire() noexcept {
    return World::Snapshot();
}

// SDK-точка Jobs_SnapshotAcquire: тот же захват, имя — для будущего верба.
inline SnapshotView SnapshotAcquire() noexcept {
    return World::Snapshot();
}

// SDK-точка Jobs_SnapshotRelease: снимает регистрацию, инвалидирует вид.
inline void SnapshotRelease(SnapshotView& snap) noexcept {
    snap.Release();
}

// Запрет чтения мира с воркера вне снапшота: вызывать из воркерного кода
// перед любым чтением колонок/грида. На игровом потоке — no-op.
// Ловит нарушение debug-assert'ом хоста (FN_ASSERT).
inline void AssertSnapshotReadable(const char* op) noexcept {
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread &&
        !::dota::detail::g_Api->Jobs_IsMainThread()) {
        const bool has = detail_snapshot::ActiveSnapshots().load(
                             std::memory_order_acquire) > 0;
        if (!has)
            FN_ASSERT(false, op);
    }
}

// Точная стоимость снапшота в байтах — не оценка: размеры берутся из типов
// колонок, которые реально присутствуют (ненулевые указатели). Тайминги в
// микросекундах меряет CI/live-гейт поверх этих же чисел (см. доку SAM-60);
// здесь только то, что доказуемо без часов.
struct SnapshotCost {
    size_t rows = 0;
    size_t bytes_columns = 0;
    size_t bytes_grid = 0;
    size_t bytes_total = 0;
    uint32_t tick = 0;
};

inline SnapshotCost MeasureSnapshotCost(const SnapshotView& snap,
                                        size_t grid_cells) noexcept {
    SnapshotCost c;
    c.rows = snap.Size();
    c.tick = snap.Tick();
    const size_t n = snap.Size();
    if (snap.cols.handles) c.bytes_columns += n * sizeof(*snap.cols.handles);
    if (snap.cols.positions) c.bytes_columns += n * sizeof(*snap.cols.positions);
    if (snap.cols.healths) c.bytes_columns += n * sizeof(*snap.cols.healths);
    if (snap.cols.max_healths) c.bytes_columns += n * sizeof(*snap.cols.max_healths);
    if (snap.cols.manas) c.bytes_columns += n * sizeof(*snap.cols.manas);
    if (snap.cols.teams) c.bytes_columns += n * sizeof(*snap.cols.teams);
    if (snap.cols.flags) c.bytes_columns += n * sizeof(*snap.cols.flags);
    // Грид: heads[cells] + next[rows], оба uint32.
    c.bytes_grid = grid_cells * sizeof(uint32_t) + n * sizeof(uint32_t);
    c.bytes_total = c.bytes_columns + c.bytes_grid;
    return c;
}

// Планировщик exec для снапшотных чтений: affinity — пул (как WorkerPool),
// плюс контракт: с воркера запрещены прямые verb-чтения мира, только колонки
// SnapshotView. Постановка сюда с воркера — легитимна (chained continuation),
// поэтому assert'а здесь нет: запрет enforced в точках чтения —
// AssertSnapshotReadable() в SpatialGrid-запросах и доступность воркерному
// коду для ручной проверки перед verb-чтениями. Нарушение ловится
// debug-assert'ом хоста (FN_ASSERT).
struct SnapshotScheduler {
    static constexpr bool kIsMainTick = false;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (!fn)
            return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueAsync) {
            ::dota::detail::g_Api->Jobs_EnqueueAsync(
                fn, ctx, ::dota::detail::g_PluginOwnerToken);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const SnapshotScheduler&) const noexcept = default;
};

constexpr SnapshotScheduler SnapshotPool() noexcept { return {}; }

inline bool IsWorkerThread() noexcept {
    return ::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread
               ? !::dota::detail::g_Api->Jobs_IsMainThread()
               : false;
}

// Пространственный индекс поверх снапшота (§7.4, SAM-124 §2.11): ячейка 512,
// раскладка SoA (индексы строк, не копии). Строится один проход O(n) раз в
// тик вместе со снапшотом, живёт пока жив вид; сетка общая на все плагины.
// Хранилище — у вызывающего (caller-буферы, без скрытых аллокаций):
// heads — ncells голов связных списков, next — по одному звену на строку.
// Build — последовательный; BuildPar считает ячейки строк на пуле
// (fn::par::ForIndex — та же точка Jobs_ParallelFor, что у par_query),
// цепочки бит-в-бит равны последовательным. Запросы (InRadius/RowsInRadius/
// ForEachRowInRadius) идут поверх грида и возвращают строки по возрастанию
// индексов; fused фильтры — через dota::simd::SnapshotFilterRows.
class SpatialGrid {
public:
    static constexpr float kCell = 512.0f;

    constexpr SpatialGrid() noexcept = default;

    // Границы мира по виду — для подсчёта числа ячеек до аллокации буферов.
    struct Bounds {
        float min_x = 0.0f, min_y = 0.0f, max_x = 0.0f, max_y = 0.0f;
        uint32_t nx = 0, ny = 0;
        size_t cells = 0;
    };

    static Bounds Measure(const SoAEntityView& cols) noexcept {
        Bounds b;
        if (cols.count == 0 || !cols.positions)
            return b;
        float mnx = cols.positions[0].x, mxx = mnx;
        float mny = cols.positions[0].y, mxy = mny;
        for (size_t i = 1; i < cols.count; ++i) {
            const float x = cols.positions[i].x, y = cols.positions[i].y;
            if (x < mnx) mnx = x;
            if (x > mxx) mxx = x;
            if (y < mny) mny = y;
            if (y > mxy) mxy = y;
        }
        b.min_x = mnx;
        b.min_y = mny;
        b.max_x = mxx;
        b.max_y = mxy;
        b.nx = static_cast<uint32_t>((mxx - mnx) / kCell) + 1u;
        b.ny = static_cast<uint32_t>((mxy - mny) / kCell) + 1u;
        b.cells = static_cast<size_t>(b.nx) * static_cast<size_t>(b.ny);
        return b;
    }

    // heads.size() >= bounds.cells, next.size() >= cols.count. false — буферы
    // малы (ничего не тронуто); точный размер заранее даёт Measure().
    // Цепочки хранятся в порядке возрастания индексов строк (вставка с конца),
    // поэтому любой радиус-запрос возвращает строки по возрастанию.
    bool Build(const SoAEntityView& cols, std::span<uint32_t> heads,
               std::span<uint32_t> next) noexcept {
        bounds_ = Measure(cols);
        cols_ = cols;
        if (cols.count == 0 || !cols.positions)
            return true; // пустой вид — валидный пустой грид
        if (heads.size() < bounds_.cells || next.size() < cols.count)
            return false;
        for (size_t i = 0; i < bounds_.cells; ++i)
            heads[i] = kEmpty;
        for (size_t i = cols.count; i-- > 0;) {
            const uint32_t c = CellOf(cols.positions[i].x, cols.positions[i].y);
            next[i] = heads[c];
            heads[c] = static_cast<uint32_t>(i);
        }
        heads_ = heads;
        next_ = next;
        built_ = true;
        return true;
    }

    // Пул-вариант Build: ячейка каждой строки считается на пуле
    // (fn::par::ForIndex — та же точка Jobs_ParallelFor, что у par_query),
    // линовка — один индексный проход в игровом потоке. Цепочки бит-в-бит
    // равны последовательному Build при любом батчинге.
    bool BuildPar(const SoAEntityView& cols, std::span<uint32_t> heads,
                  std::span<uint32_t> next,
                  size_t min_batch = 16) noexcept {
        bounds_ = Measure(cols);
        cols_ = cols;
        if (cols.count == 0 || !cols.positions)
            return true; // пустой вид — валидный пустой грид
        if (heads.size() < bounds_.cells || next.size() < cols.count)
            return false;
        ::fn::par::ForIndex(
            cols.count, min_batch,
            [this, &cols, &next](size_t i) noexcept {
                next[i] =
                    CellOf(cols.positions[i].x, cols.positions[i].y);
            });
        for (size_t i = 0; i < bounds_.cells; ++i)
            heads[i] = kEmpty;
        for (size_t i = cols.count; i-- > 0;) {
            const uint32_t c = next[i]; // ячейка строки, посчитана на пуле
            next[i] = heads[c];
            heads[c] = static_cast<uint32_t>(i);
        }
        heads_ = heads;
        next_ = next;
        built_ = true;
        return true;
    }

    bool IsBuilt() const noexcept { return built_; }
    Bounds GetBounds() const noexcept { return bounds_; }

    // Строки в радиусе (включая границу) в порядке возрастания индексов:
    // grid-ускоренный кандидатный прямоугольник + k-way merge восходящих
    // цепочек (малые радиусы) либо восходящий brute-скан (радиус на весь мир).
    // Возвращает число записанных строк (<= out.size()).
    size_t RowsInRadius(Vec3 center, float radius,
                        std::span<uint32_t> out) const noexcept {
        size_t written = 0;
        ForEachRowInRadius(
            center, radius,
            [&written, &out](uint32_t row) noexcept {
                if (written >= out.size())
                    return false;
                out[written++] = row;
                return true;
            });
        return written;
    }

    // Хэндлы строк в радиусе (включая границу), в порядке возрастания
    // индексов строк. Невалидные хэндлы пропускаются (не считаются).
    size_t InRadius(Vec3 center, float radius,
                    std::span<Handle> out) const noexcept {
        size_t written = 0;
        ForEachRowInRadius(
            center, radius, [this, &written, &out](uint32_t row) noexcept {
                if (written >= out.size())
                    return false;
                const Handle h =
                    cols_.handles ? cols_.handles[row] : Handle{};
                if (h.IsValid())
                    out[written++] = h;
                return true;
            });
        return written;
    }

    // Ближайший валидный хэндл в радиусе (граница включена), {} если нет.
    // Детерминирован: равные дистанции решает меньший индекс строки.
    Handle ClosestInRadius(Vec3 center, float radius, Handle ignore = {}) const noexcept {
        if (!built_ || radius < 0.0f)
            return {};
        AssertSnapshotReadable("SpatialGrid: worker read without a snapshot");
        const float r2 = radius * radius;
        const uint32_t cx0 = CellX(center.x - radius), cx1 = CellX(center.x + radius);
        const uint32_t cy0 = CellY(center.y - radius), cy1 = CellY(center.y + radius);
        bool found = false;
        float best_d2 = 0.0f;
        uint32_t best_row = 0;
        Handle best{};
        for (uint32_t cy = cy0; cy <= cy1; ++cy) {
            for (uint32_t cx = cx0; cx <= cx1; ++cx) {
                const size_t cell = static_cast<size_t>(cy) * bounds_.nx + cx;
                if (cell >= bounds_.cells)
                    continue;
                for (uint32_t row = heads_[cell]; row != kEmpty; row = next_[row]) {
                    if (row >= cols_.count)
                        break;
                    const Handle h = cols_.handles ? cols_.handles[row] : Handle{};
                    if (!h.IsValid() || h == ignore)
                        continue;
                    const Vec3& p = cols_.positions[row];
                    const float dx = p.x - center.x, dy = p.y - center.y;
                    const float d2 = dx * dx + dy * dy;
                    if (d2 <= r2 &&
                        (!found || d2 < best_d2 ||
                         (d2 == best_d2 && row < best_row))) {
                        found = true;
                        best_d2 = d2;
                        best_row = row;
                        best = h;
                    }
                }
            }
        }
        return best;
    }

    size_t CountInRadius(Vec3 center, float radius) const noexcept {
        if (!built_ || radius < 0.0f)
            return 0;
        AssertSnapshotReadable("SpatialGrid: worker read without a snapshot");
        const float r2 = radius * radius;
        const uint32_t cx0 = CellX(center.x - radius), cx1 = CellX(center.x + radius);
        const uint32_t cy0 = CellY(center.y - radius), cy1 = CellY(center.y + radius);
        size_t total = 0;
        for (uint32_t cy = cy0; cy <= cy1; ++cy) {
            for (uint32_t cx = cx0; cx <= cx1; ++cx) {
                const size_t cell = static_cast<size_t>(cy) * bounds_.nx + cx;
                if (cell >= bounds_.cells)
                    continue;
                for (uint32_t row = heads_[cell]; row != kEmpty; row = next_[row]) {
                    if (row >= cols_.count)
                        break;
                    const Vec3& p = cols_.positions[row];
                    const float dx = p.x - center.x, dy = p.y - center.y;
                    if (dx * dx + dy * dy <= r2)
                        ++total;
                }
            }
        }
        return total;
    }

private:
    static constexpr uint32_t kEmpty = 0xFFFFFFFFu;
    // Курсор k-way merge: хватит на прямоугольник ~8x8 ячеек (4096x4096 при
    // ячейке 512). Больший прямоугольник идёт восходящим brute-сканом.
    static constexpr size_t kMaxMergeCells = 64;

public:
    // Обход matching-строк в порядке возрастания индексов. emit(row) — true
    // = продолжать, false = остановить и вернуть число вызовов. Вызов с
    // пустым/непостроенным гридом или отрицательным радиусом — no-op (0).
    // Публичен для fused фильтров (dota::simd::SnapshotFilterRows): радиус
    // идёт по сетке, команда/флаги — скалярно по кандидатам.
    template <typename EmitFn>
    size_t ForEachRowInRadius(Vec3 center, float radius, EmitFn&& emit) const noexcept {
        if (!built_ || radius < 0.0f)
            return 0;
        AssertSnapshotReadable("SpatialGrid: worker read without a snapshot");
        const float r2 = radius * radius;
        const uint32_t cx0 = CellX(center.x - radius), cx1 = CellX(center.x + radius);
        const uint32_t cy0 = CellY(center.y - radius), cy1 = CellY(center.y + radius);
        const size_t w = static_cast<size_t>(cx1) - cx0 + 1u;
        const size_t h = static_cast<size_t>(cy1) - cy0 + 1u;
        size_t called = 0;
        if (w * h <= kMaxMergeCells) {
            // Малый прямоугольник: k-way merge восходящих цепочек —
            // глобально восходящий порядок без сортировки.
            uint32_t curs[kMaxMergeCells]{};
            size_t nc = 0;
            for (uint32_t cy = cy0; cy <= cy1; ++cy) {
                for (uint32_t cx = cx0; cx <= cx1; ++cx) {
                    const size_t cell = static_cast<size_t>(cy) * bounds_.nx + cx;
                    if (cell >= bounds_.cells)
                        continue;
                    curs[nc++] = heads_[cell];
                }
            }
            for (;;) {
                uint32_t best = kEmpty;
                size_t bi = 0;
                bool found = false;
                for (size_t k = 0; k < nc; ++k) {
                    uint32_t r = curs[k];
                    if (r == kEmpty)
                        continue;
                    if (r >= cols_.count) {
                        curs[k] = kEmpty; // вид ужался — цепь дальше невалидна
                        continue;
                    }
                    if (!found || r < best) {
                        found = true;
                        best = r;
                        bi = k;
                    }
                }
                if (!found)
                    break;
                curs[bi] = next_[best];
                if (best >= cols_.count)
                    break;
                const Vec3& p = cols_.positions[best];
                const float dx = p.x - center.x, dy = p.y - center.y;
                if (dx * dx + dy * dy <= r2) {
                    ++called;
                    if (!emit(best))
                        break;
                }
            }
            return called;
        }
        // Большой прямоугольник: восходящий скан всех строк с grid-prefilter
        // по ячейке (тот же порядок, что у brute-force в тестах).
        for (uint32_t i = 0; i < static_cast<uint32_t>(cols_.count); ++i) {
            const uint32_t c = CellOf(cols_.positions[i].x, cols_.positions[i].y);
            const uint32_t cx = bounds_.nx != 0 ? c % bounds_.nx : 0;
            const uint32_t cy = bounds_.nx != 0 ? c / bounds_.nx : 0;
            if (cx < cx0 || cx > cx1 || cy < cy0 || cy > cy1)
                continue;
            const Vec3& p = cols_.positions[i];
            const float dx = p.x - center.x, dy = p.y - center.y;
            if (dx * dx + dy * dy <= r2) {
                ++called;
                if (!emit(i))
                    break;
            }
        }
        return called;
    }

private:
    uint32_t CellX(float x) const noexcept {
        const float f = (x - bounds_.min_x) / kCell;
        if (f <= 0.0f || bounds_.nx == 0)
            return 0;
        uint32_t c = static_cast<uint32_t>(f);
        return c < bounds_.nx ? c : bounds_.nx - 1u;
    }

    uint32_t CellY(float y) const noexcept {
        const float f = (y - bounds_.min_y) / kCell;
        if (f <= 0.0f || bounds_.ny == 0)
            return 0;
        uint32_t c = static_cast<uint32_t>(f);
        return c < bounds_.ny ? c : bounds_.ny - 1u;
    }

    uint32_t CellOf(float x, float y) const noexcept {
        return CellY(y) * bounds_.nx + CellX(x);
    }

    Bounds bounds_{};
    SoAEntityView cols_{};
    std::span<uint32_t> heads_{};
    std::span<uint32_t> next_{};
    bool built_ = false;
};

} // namespace dota
