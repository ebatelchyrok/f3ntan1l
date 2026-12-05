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
#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>

namespace dota {

// Имутабельный снапшот читаемой проекции мира на начало тика.
// Памятью колонок владеет хост; SDK только заимствует. Живёт тик + 1 grace:
// тик хоста (GameRules_GetTick) обязан быть <= tick + 1, иначе вид просрочен.
// Хост-вербов Jobs_SnapshotAcquire/Release пока нет (таблица не меняется):
// Release() — маркер конца использования, ничего не освобождает.
struct SnapshotView {
    uint32_t tick = 0;
    SoAEntityView cols{};
    bool has_tick = false;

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
        // Точка подключения Jobs_SnapshotRelease, когда хост его заведёт.
        tick = 0;
        cols = SoAEntityView{};
        has_tick = false;
    }
};

namespace World {

// Захват снапшота в начале тика. Только читаемые SoA-колонки, не весь мир.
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
    return snap;
}

} // namespace World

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
// SnapshotView. Ловится debug-assert'ом хоста по affinity задачи.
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

// Пространственный индекс поверх снапшота (§7.4): ячейка 256, раскладка SoA
// (индексы строк, не копии). Строится один проход O(n), живёт пока жив вид.
// Хранилище — у вызывающего (caller-буферы, без скрытых аллокаций):
// heads — ncells голов связных списков, next — по одному звену на строку.
// Будущий хост-пул для build при больших мирах — точка Jobs_ParallelFor,
// сейчас build последовательный: один линейный проход по 37 Б/строка.
class SpatialGrid {
public:
    static constexpr float kCell = 256.0f;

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
        for (size_t i = 0; i < cols.count; ++i) {
            const uint32_t c = CellOf(cols.positions[i].x, cols.positions[i].y);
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

    // Хэндлы строк в радиусе (включая границу). Детерминированно: ячейки и
    // цепочки обходятся в порядке возрастания индексов.
    size_t InRadius(Vec3 center, float radius, std::span<Handle> out) const noexcept {
        if (!built_ || radius < 0.0f || out.empty())
            return 0;
        const float r2 = radius * radius;
        const uint32_t cx0 = CellX(center.x - radius), cx1 = CellX(center.x + radius);
        const uint32_t cy0 = CellY(center.y - radius), cy1 = CellY(center.y + radius);
        size_t written = 0;
        for (uint32_t cy = cy0; cy <= cy1 && written < out.size(); ++cy) {
            for (uint32_t cx = cx0; cx <= cx1 && written < out.size(); ++cx) {
                const size_t cell = static_cast<size_t>(cy) * bounds_.nx + cx;
                if (cell >= bounds_.cells)
                    continue;
                for (uint32_t row = heads_[cell]; row != kEmpty && written < out.size();
                     row = next_[row]) {
                    if (row >= cols_.count)
                        break; // вид ужался после build — не читаем мусор
                    const Vec3& p = cols_.positions[row];
                    const float dx = p.x - center.x, dy = p.y - center.y;
                    if (dx * dx + dy * dy <= r2) {
                        const Handle h = cols_.handles ? cols_.handles[row] : Handle{};
                        if (h.IsValid())
                            out[written++] = h;
                    }
                }
            }
        }
        return written;
    }

    // Ближайший валидный хэндл в радиусе (граница включена), {} если нет.
    // Детерминирован: равные дистанции решает меньший индекс строки.
    Handle ClosestInRadius(Vec3 center, float radius, Handle ignore = {}) const noexcept {
        if (!built_ || radius < 0.0f)
            return {};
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
