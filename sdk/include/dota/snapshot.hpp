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

#include "dota/column_ids.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/shapes.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/exec_sched.hpp"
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

struct SnapshotView; // defined below; SnapshotAcquire captures it

// Имутабельный снапшот читаемой проекции мира на начало тика.
// Памятью колонок владеет хост; SDK только заимствует. Живёт тик + 1 grace:
// тик хоста (GameRules_GetTick) обязан быть <= tick + 1, иначе вид просрочен.
// Взятие через SnapshotAcquire() регистрируется в счётчике
// живых снапшотов (SDK-эмуляция Jobs_SnapshotAcquire); Release() снимает
// регистрацию (эмуляция Jobs_SnapshotRelease) и инвалидирует вид.
struct SnapshotView {
    friend SnapshotView SnapshotAcquire() noexcept;

    uint32_t tick = 0;
    SoAEntityView cols{};
    bool has_tick = false;

    uint64_t host_snap_ = 0; // SAM-57: ручка Jobs_SnapshotAcquire (0 = верба нет)

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsValid() const noexcept { return has_tick; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Size() const noexcept { return cols.count; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Tick() const noexcept { return tick; }

    // Просрочка вида относительно текущего тика хоста. Беззнаковая арифметика —
    // переживает wraparound тика.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsExpired() const noexcept {
        if (!has_tick || !detail::g_Api || !detail::g_Api->GameRules_GetTick)
            return false; // без часов хоста срок проверить нечем — не врём
        const uint32_t now = detail::g_Api->GameRules_GetTick();
        return (now - tick) > 1u;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
private:
    bool owns_ = false;
};

// What: захват снапшота в начале тика (SAM-216: канон, spelling World::Snapshot удалён).
// Low-level: тик из GameRules_GetTick + читаемые SoA-колонки из World_GetSoAView;
// при наличии верба дополнительно host-ручка Jobs_SnapshotAcquire (SAM-57: интерфейс,
// наполнение — задача [5/8]); SDK-счётчик живых снапшотов движется в обоих случаях.
// Cost: один верб чтения колонок + инкремент счётчика; без аллокаций.
// Thread: игровой поток (воркеры читают готовый вид через Snap-запросы).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один верб чтения колонок + инкремент счётчика; без аллокаций.
// Source: —
// Since: —
inline SnapshotView SnapshotAcquire() noexcept {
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

// SAM-216 (волна 3): переходный спеллинг World_SnapshotAcquire удалён —
// канон SnapshotAcquire() (то же тело).

// What: SDK-точка Jobs_SnapshotRelease — снимает регистрацию, инвалидирует вид.
// Low-level: тонкая обёртка над SnapshotView::Release (та же семантика 1:1).
// Cost: один декремент счётчика; без аллокаций.
// Thread: любой (обычно игровой поток, парой к SnapshotAcquire).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один декремент счётчика; без аллокаций.
// Source: —
// Since: —
inline void SnapshotRelease(SnapshotView& snap) noexcept {
    snap.Release();
}

// What: запрет чтения мира с воркера вне снапшота.
// Low-level: вызывать из воркерного кода перед любым чтением колонок/грида;
// нарушение ловит debug-assert хоста (FN_ASSERT).
// Cost: один atomic-load счётчика; без аллокаций.
// Thread: любой (на игровом потоке — no-op).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один atomic-load счётчика; без аллокаций.
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// SAM-157: счётчики памяти и перестройки снимка для замера полного матча
// (план v3 R-05 шаг 1). Чистые наблюдатели над заимствованным видом: поведение
// снимка не меняют, памяти не аллоцируют, работают на вызывающем потоке.
// Сборка с -DDOTA_NO_SNAPSHOT_COUNTERS оставляет только нулевые заглушки
// (вызовы инлайнятся в ничто, накладных расходов в release нет).
struct SnapshotColumnStat {
    const char* name = "";
    size_t rows = 0;
    size_t elem_bytes = 0;
    size_t bytes = 0;
    bool present = false;
};

// Байты по каждой из 7 SoA-колонок вида. Порядок фиксирован:
// handles, positions, healths, max_healths, manas, teams, flags.
struct SnapshotColumnReport {
    static constexpr size_t kColumns = 7;
    static_assert(kColumns == dota::kColumnCount,
                  "snapshot column report drifted from dota::ColumnId");
    SnapshotColumnStat columns[kColumns]{};
    size_t present_columns = 0;
    size_t rows = 0;
    size_t bytes_columns = 0;
};

// What: раскладывает байты снимка по колонкам (для строки профиля на колонку).
// Low-level: чистый sizeof-подсчёт над SoAEntityView, вербов не вызывает.
// Cost: O(1), без аллокаций и локов.
// Thread: любой; вид должен быть валиден на вызывающем потоке.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline SnapshotColumnReport MeasureSnapshotColumns(const SnapshotView& snap) noexcept {
#if defined(DOTA_NO_SNAPSHOT_COUNTERS)
    return SnapshotColumnReport{};
#else
    SnapshotColumnReport r;
    r.rows = snap.Size();
    const size_t n = snap.Size();
    const SoAEntityView& v = snap.cols;
    r.columns[0] = {"handles", n, sizeof(Handle), v.handles ? n * sizeof(Handle) : 0u, v.handles != nullptr};
    r.columns[1] = {"positions", n, sizeof(Vec3), v.positions ? n * sizeof(Vec3) : 0u, v.positions != nullptr};
    r.columns[2] = {"healths", n, sizeof(float), v.healths ? n * sizeof(float) : 0u, v.healths != nullptr};
    r.columns[3] = {"max_healths", n, sizeof(float), v.max_healths ? n * sizeof(float) : 0u, v.max_healths != nullptr};
    r.columns[4] = {"manas", n, sizeof(float), v.manas ? n * sizeof(float) : 0u, v.manas != nullptr};
    r.columns[5] = {"teams", n, sizeof(uint8_t), v.teams ? n * sizeof(uint8_t) : 0u, v.teams != nullptr};
    r.columns[6] = {"flags", n, sizeof(uint32_t), v.flags ? n * sizeof(uint32_t) : 0u, v.flags != nullptr};
    for (size_t i = 0; i < SnapshotColumnReport::kColumns; ++i) {
        if (r.columns[i].present)
            ++r.present_columns;
        r.bytes_columns += r.columns[i].bytes;
    }
    return r;
#endif
}

// Доля ячеек, изменившихся между двумя версиями снимка. Ячейка — это
// пересечение строки и колонки, присутствующей в обоих видах; строки сверх
// min(prev, cur) считаются изменёнными целиком (только changed_rows, без
// вклада в ячейки). Замена тикам изменений колонок (SAM-118): пока хост не
// ведёт per-column change ticks, diff двух последовательных видов даёт ту же
// долю для калибровки кусков кольца (В0-2).
struct SnapshotChangeReport {
    size_t changed_cells = 0;
    size_t total_cells = 0;
    size_t changed_rows = 0;
    size_t compared_rows = 0;
    // What: доля изменившихся ячеек [0,1]; 0 при пустом пересечении видов.
    // Low-level: чистое деление полей отчёта, вербов не вызывает.
    // Cost: O(1), без аллокаций и локов.
    // Thread: любой.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), без аллокаций и локов.
    // Source: —
    // Since: —
    double changed_fraction() const noexcept {
        return total_cells == 0 ? 0.0
                                : static_cast<double>(changed_cells) /
                                      static_cast<double>(total_cells);
    }
};

// What: считает изменившиеся ячейки между двумя видами (поэлементное !=).
// Low-level: прямое чтение SoA-буферов обоих видов, вербов не вызывает.
// Cost: O(rows) сравнений, без аллокаций и локов.
// Thread: любой; оба вида должны быть валидны на вызывающем потоке.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(rows) сравнений, без аллокаций и локов.
// Source: —
// Since: —
inline SnapshotChangeReport CountSnapshotChanges(const SnapshotView& prev,
                                                 const SnapshotView& cur) noexcept {
#if defined(DOTA_NO_SNAPSHOT_COUNTERS)
    (void)prev;
    (void)cur;
    return SnapshotChangeReport{};
#else
    SnapshotChangeReport r;
    const size_t n = prev.Size() < cur.Size() ? prev.Size() : cur.Size();
    r.compared_rows = n;
    const SoAEntityView& a = prev.cols;
    const SoAEntityView& b = cur.cols;
    // Построчный подсчёт без scratch-буфера: строка валидна, пока живы виды.
    size_t both_cols = 0;
    if (a.handles && b.handles) ++both_cols;
    if (a.positions && b.positions) ++both_cols;
    if (a.healths && b.healths) ++both_cols;
    if (a.max_healths && b.max_healths) ++both_cols;
    if (a.manas && b.manas) ++both_cols;
    if (a.teams && b.teams) ++both_cols;
    if (a.flags && b.flags) ++both_cols;
    r.total_cells = n * both_cols;
    for (size_t i = 0; i < n; ++i) {
        size_t row_changed = 0;
        if (a.handles && b.handles && a.handles[i].raw != b.handles[i].raw) ++row_changed;
        if (a.positions && b.positions &&
            (a.positions[i].x != b.positions[i].x ||
             a.positions[i].y != b.positions[i].y ||
             a.positions[i].z != b.positions[i].z)) ++row_changed;
        if (a.healths && b.healths && a.healths[i] != b.healths[i]) ++row_changed;
        if (a.max_healths && b.max_healths && a.max_healths[i] != b.max_healths[i]) ++row_changed;
        if (a.manas && b.manas && a.manas[i] != b.manas[i]) ++row_changed;
        if (a.teams && b.teams && a.teams[i] != b.teams[i]) ++row_changed;
        if (a.flags && b.flags && a.flags[i] != b.flags[i]) ++row_changed;
        r.changed_cells += row_changed;
        if (row_changed > 0) ++r.changed_rows;
    }
    const size_t tail = prev.Size() > cur.Size() ? prev.Size() - cur.Size()
                                                 : cur.Size() - prev.Size();
    r.changed_rows += tail;
    return r;
#endif
}

// План нарезки колонок снимка на COW-куски фиксированного размера (вход для
// кольца версий В0-2): число кусков, байты таблицы ссылок (один 8-байтовый
// ref на кусок) и внутренняя фрагментация. Чистая арифметика.
struct SnapshotChunkPlan {
    size_t chunk_bytes = 0;
    size_t chunks = 0;
    size_t table_bytes = 0;
    size_t waste_bytes = 0;
};

// What: считает куски/таблицу/фрагментацию для заданного размера куска.
// Low-level: чистая целочисленная арифметика, вербов не вызывает.
// Cost: O(1), без аллокаций и локов.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline SnapshotChunkPlan PlanSnapshotChunks(size_t total_bytes,
                                            size_t chunk_bytes) noexcept {
#if defined(DOTA_NO_SNAPSHOT_COUNTERS)
    (void)total_bytes;
    (void)chunk_bytes;
    return SnapshotChunkPlan{};
#else
    SnapshotChunkPlan p;
    if (chunk_bytes == 0)
        return p;
    p.chunk_bytes = chunk_bytes;
    p.chunks = total_bytes == 0 ? 0 : (total_bytes + chunk_bytes - 1u) / chunk_bytes;
    p.table_bytes = p.chunks * sizeof(void*);
    p.waste_bytes = p.chunks * chunk_bytes - total_bytes;
    return p;
#endif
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
    // SAM-195: pool affinity + no order emission, so this scheduler keeps
    // satisfying fn::Executor (ContinuesOn/Schedule) next to its
    // fn::exec::SnapshotScheduler twin; dispatch stays Jobs_EnqueueAsync.
    static constexpr ::fn::exec::Affinity kAffinity =
        ::fn::exec::Affinity::Pool;
    static constexpr bool kCanEmitOrders = false;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr SnapshotScheduler SnapshotPool() noexcept { return {}; }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsBuilt() const noexcept { return built_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Bounds GetBounds() const noexcept { return bounds_; }

    // Строки в радиусе (включая границу) в порядке возрастания индексов:
    // grid-ускоренный кандидатный прямоугольник + k-way merge восходящих
    // цепочек (малые радиусы) либо восходящий brute-скан (радиус на весь мир).
    // Возвращает число записанных строк (<= out.size()).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Хэндлы строк внутри 2D-полигона (граница включена), в порядке обхода
    // ячеек грида. Вырожденный полигон/непостроенный грид — 0.
    // What: collect valid handles whose 2D position lies inside the polygon.
    // Low-level: polygon AABB -> cell range -> math::Contains per row.
    // Cost: O(cells in AABB); no allocation, no locks.
    // Thread: any; read-only over the built grid.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(cells in AABB); no allocation, no locks.
    // Source: —
    // Since: —
    size_t InPolygon(const math::Polygon& poly,
                     std::span<Handle> out) const noexcept {
        if (!built_ || poly.pts.size() < 3 || out.empty())
            return 0;
        AssertSnapshotReadable("SpatialGrid: worker read without a snapshot");
        float minx = poly.pts[0].x, maxx = minx;
        float miny = poly.pts[0].y, maxy = miny;
        for (size_t i = 1; i < poly.pts.size(); ++i) {
            const Vec2& p = poly.pts[i];
            if (p.x < minx) minx = p.x;
            if (p.x > maxx) maxx = p.x;
            if (p.y < miny) miny = p.y;
            if (p.y > maxy) maxy = p.y;
        }
        const uint32_t cx0 = CellX(minx), cx1 = CellX(maxx);
        const uint32_t cy0 = CellY(miny), cy1 = CellY(maxy);
        size_t written = 0;
        for (uint32_t cy = cy0; cy <= cy1 && written < out.size(); ++cy) {
            for (uint32_t cx = cx0; cx <= cx1 && written < out.size(); ++cx) {
                const size_t cell = static_cast<size_t>(cy) * bounds_.nx + cx;
                if (cell >= bounds_.cells)
                    continue;
                for (uint32_t row = heads_[cell]; row != kEmpty && written < out.size();
                     row = next_[row]) {
                    if (row >= cols_.count)
                        break;
                    const Handle h = cols_.handles ? cols_.handles[row] : Handle{};
                    if (!h.IsValid())
                        continue;
                    const Vec3& p = cols_.positions[row];
                    if (math::Contains(poly, Vec2{p.x, p.y}))
                        out[written++] = h;
                }
            }
        }
        return written;
    }

    // Ближайший валидный хэндл без ограничения радиуса; {} на пустом гриде.
    // Детерминирован: равные дистанции решает меньший индекс строки.
    // What: nearest valid handle to a point, expanding cell rings.
    // Low-level: ring scan of cells with a distance lower-bound stop.
    // Cost: O(cells until nearest ring); no allocation, no locks.
    // Thread: any; read-only over the built grid.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — stops at the nearest ring; no allocation.
    // Source: —
    // Since: —
    Handle Nearest(Vec3 center, Handle ignore = {}) const noexcept {
        if (!built_ || cols_.count == 0 || bounds_.nx == 0 || bounds_.ny == 0)
            return {};
        AssertSnapshotReadable("SpatialGrid: worker read without a snapshot");
        const int nx = static_cast<int>(bounds_.nx);
        const int ny = static_cast<int>(bounds_.ny);
        const int c0x = static_cast<int>(CellX(center.x));
        const int c0y = static_cast<int>(CellY(center.y));
        const int maxk = nx > ny ? nx : ny;
        bool found = false;
        float best_d2 = 0.0f;
        uint32_t best_row = 0;
        Handle best{};
        for (int k = 0; k < maxk; ++k) {
            const int xlo = c0x - k > 0 ? c0x - k : 0;
            const int xhi = c0x + k < nx - 1 ? c0x + k : nx - 1;
            const int ylo = c0y - k > 0 ? c0y - k : 0;
            const int yhi = c0y + k < ny - 1 ? c0y + k : ny - 1;
            for (int cy = ylo; cy <= yhi; ++cy) {
                for (int cx = xlo; cx <= xhi; ++cx) {
                    if (k > 0 && cx != xlo && cx != xhi && cy != ylo && cy != yhi)
                        continue;
                    const size_t cell = static_cast<size_t>(cy) * bounds_.nx +
                                        static_cast<size_t>(cx);
                    for (uint32_t row = heads_[cell]; row != kEmpty;
                         row = next_[row]) {
                        if (row >= cols_.count)
                            break;
                        const Handle h =
                            cols_.handles ? cols_.handles[row] : Handle{};
                        if (!h.IsValid() || h == ignore)
                            continue;
                        const Vec3& p = cols_.positions[row];
                        const float dx = p.x - center.x, dy = p.y - center.y;
                        const float d2 = dx * dx + dy * dy;
                        if (!found || d2 < best_d2 ||
                            (d2 == best_d2 && row < best_row)) {
                            found = true;
                            best_d2 = d2;
                            best_row = row;
                            best = h;
                        }
                    }
                }
            }
            if (found) {
                // Нижняя граница расстояния до ещё не просмотренных ячеек.
                float edge2 = 0.0f;
                bool has_edge = false;
                const auto take = [&edge2, &has_edge](float d) noexcept {
                    if (!(d > 0.0f))
                        return;
                    if (!has_edge || d * d < edge2)
                        edge2 = d * d;
                    has_edge = true;
                };
                if (xlo > 0)
                    take(center.x - (bounds_.min_x +
                                     static_cast<float>(xlo) * kCell));
                if (xhi < nx - 1)
                    take((bounds_.min_x + static_cast<float>(xhi + 1) * kCell) -
                         center.x);
                if (ylo > 0)
                    take(center.y - (bounds_.min_y +
                                     static_cast<float>(ylo) * kCell));
                if (yhi < ny - 1)
                    take((bounds_.min_y + static_cast<float>(yhi + 1) * kCell) -
                         center.y);
                if (!has_edge || best_d2 < edge2)
                    break;
            }
        }
        return best;
    }

private:
    static constexpr uint32_t kEmpty = 0xFFFFFFFFu;
    // Курсор k-way merge: хватит на прямоугольник ~8x8 ячеек (4096x4096 при
    // ячейке 512). Больший прямоугольник идёт восходящим brute-сканом.
    static constexpr size_t kMaxMergeCells = 64;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
    uint32_t CellX(float x) const noexcept {
        const float f = (x - bounds_.min_x) / kCell;
        if (f <= 0.0f || bounds_.nx == 0)
            return 0;
        uint32_t c = static_cast<uint32_t>(f);
        return c < bounds_.nx ? c : bounds_.nx - 1u;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t CellY(float y) const noexcept {
        const float f = (y - bounds_.min_y) / kCell;
        if (f <= 0.0f || bounds_.ny == 0)
            return 0;
        uint32_t c = static_cast<uint32_t>(f);
        return c < bounds_.ny ? c : bounds_.ny - 1u;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
