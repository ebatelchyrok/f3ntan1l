#pragma once

#include "dota/entities.hpp"
#include "dota/spaces.hpp"

#include "fn/fixed_string.hpp"

#include <array>
#include <span>
#include <string_view>

namespace dota {

namespace detail {

// What: сырой unversioned-запрос (есть ли провайдер вообще, без версий).
// Нужен только Handle<T>::Get для различения NoProvider/VersionMismatch:
// хост заполняет out_actual только для найденной записи, поэтому провайдер
// с версией 0.0.0 по actual отличить от отсутствия нельзя, а по наличию
// unversioned-записи — можно.
// Low-level: один верб Service_Query, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
inline const void* ServiceQueryRaw(Hash64 id) noexcept {
    return detail::g_Api && detail::g_Api->Service_Query
               ? detail::g_Api->Service_Query(id)
               : nullptr;
}

// Monotonic chain-uniqueness salt (same idiom as NextOrderSeq in orders.hpp).
// Game thread only (the game loop is single-threaded); a hot reload restarts
// the sequence, which is safe because chain ids are resolved against the
// live recorder ring only.
inline uint32_t NextChainSalt() noexcept {
    static uint32_t s_salt = 0;
    return ++s_salt;
}

// What: единственный сырой versioned-запрос для всех svc-обёрток
// (svc::Need/Want/Handle и SDK::UseVersioned ниже): одна семантика,
// без template-id в точке вызова (MSVC C3878 на SDK::UseVersioned<T>).
// Low-level: один верб Service_QueryVersioned, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
inline const void* ServiceQueryVersionedRaw(Hash64 id, SemVer min_version,
                                            SemVer* out_actual) noexcept {
    return detail::g_Api && detail::g_Api->Service_QueryVersioned
               ? detail::g_Api->Service_QueryVersioned(id, min_version,
                                                      out_actual)
               : nullptr;
}

} // namespace detail

namespace SDK {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename T>
inline bool ExposeVersioned(const T* impl, SemVer version) noexcept {
    return detail::g_Api && detail::g_Api->Service_RegisterVersioned
               ? detail::g_Api->Service_RegisterVersioned(T::kServiceId, version, impl)
               : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename T>
inline const T* UseVersioned(SemVer min_version, SemVer* out_actual_ver = nullptr) noexcept {
    SemVer actual{};
    const void* raw =
        detail::ServiceQueryVersionedRaw(T::kServiceId, min_version, &actual);
    if (out_actual_ver)
        *out_actual_ver = actual;
    return static_cast<const T*>(raw);
}

} // namespace SDK

namespace Watchdog {

// What: legacy персональных бюджетов времени (Q-30: бюджетов нет).
// Low-level: верб Watchdog_SetBudgetUs (ABI-совместимость, хост игнорирует).
// Cost: один верб, без аллокаций.
// Thread: любой поток.
//
// Бюджетов нет: сторож один для всех — 250 мс метка в профиле, 3 с зависание
// по лестнице (host::WatchdogPolicy, docs/recovery.md). Вызов сохранён ради
// старых плагинов и ничего не меняет.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один верб, без аллокаций.
// Source: —
[[deprecated("No time budgets (Q-30): fixed 250ms/3s watchdog, see docs/recovery.md")]]
inline void SetBudgetUs(uint32_t max_microseconds) noexcept {
    if (detail::g_Api && detail::g_Api->Watchdog_SetBudgetUs) {
        detail::g_Api->Watchdog_SetBudgetUs(max_microseconds);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline uint32_t LastElapsedUs() noexcept {
    return detail::g_Api && detail::g_Api->Watchdog_GetLastElapsedUs
               ? detail::g_Api->Watchdog_GetLastElapsedUs()
               : 0u;
}

} // namespace Watchdog

class FlightRecorder {
public:
    // Scoped (MSVC C2365/C2904): неконтролируемое перечисление вносило
    // Decision в область класса и конфликтовало с шаблоном Decision<Name>.
    enum class Category : uint8_t {
        Decision = 0,
        Cast     = 1,
        Preempt  = 2,
        Anomaly  = 3,
    };

    // SAM-208 (plan_v3 A-19): идентификатор цепочки «событие → решение → ордер».
    // 0 = вне цепочки (совместимость со старыми записями).
    using ChainId = uint64_t;

    // What: собрать детерминированный id цепочки из тега, актёра и тика.
    // Low-level: FNV-1a смешивание трёх полей, без вербов.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: любой поток, любая фаза тика.
    // Unit: —
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: Cheap — нет аллокаций, нет блокировок.
    // Source: —
    static ChainId MakeChainId(uint32_t tag_hash, Handle actor, uint32_t tick) noexcept {
        uint64_t h = 14695981039346656037ULL;
        h ^= tag_hash;
        h *= 1099511628211ULL;
        h ^= actor.raw;
        h *= 1099511628211ULL;
        h ^= tick;
        h *= 1099511628211ULL;
        return h != 0 ? h : 1u;
    }

    // What: открыть цепочку для связки «событие → решение → ордер».
    // Low-level: MakeChainId от тега, актёра, текущего тика (верб тика)
    // и монотонной соли: два вызова с тем же тегом/актёром в пределах
    // одного тика дают разные id, чужие цепочки не склеиваются.
    // Cost: один верб тика, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб тика, без аллокаций.
    // Source: —
    static ChainId OpenChain(std::string_view tag, const CNPC& actor) noexcept {
        const uint32_t tick =
            detail::g_Api && detail::g_Api->GameRules_GetTick
                ? detail::g_Api->GameRules_GetTick()
                : 0u;
        const uint32_t salt = detail::NextChainSalt();
        return MakeChainId(Hash(tag) ^ (salt * 0x9E3779B9u), actor.Id(), tick);
    }

    // What: открыть цепочку с именем, захэшированным при компиляции.
    // Low-level: как OpenChain, тег — NTTP (опечатка даёт другой id, не сборку).
    // Cost: один верб тика, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб тика, без аллокаций.
    // Source: —
    template <fn::FixedString Name>
    static ChainId OpenChain(const CNPC& actor) noexcept {
        return OpenChain(std::string_view(Name.data(), Name.size()), actor);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    static void Record(const FlightRecordEntry& entry) noexcept {
        if (detail::g_Api && detail::g_Api->Recorder_Log) {
            detail::g_Api->Recorder_Log(entry);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    static void RecordDecision(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        uint8_t channel_mask = 0,
        uint16_t priority = 100,
        Category cat = Category::Decision,
        ChainId chain_id = 0) noexcept {
        FlightRecordEntry e{};
        e.tick         = detail::g_Api && detail::g_Api->GameRules_GetTick ? detail::g_Api->GameRules_GetTick() : 0u;
        e.game_time    = detail::g_Api && detail::g_Api->GameRules_GetGameTime
                                 ? detail::g_Api->GameRules_GetGameTime()
                                 : 0.0f;
        e.category     = static_cast<uint8_t>(cat);
        e.channel_mask = channel_mask;
        e.priority     = priority;
        e.tag_hash     = Hash(tag);
        e.actor        = actor.Id();
        e.pos          = Vec3{pos.x, pos.y, pos.z};
        e.chain_id     = chain_id;
        Record(e);
    }

    // What: решение с именем, захэшированным при компиляции (plan_v3 A-19:
    // g.Rec().Decision<"name">). Строка живёт только в шаблоне, в коде её нет.
    // Low-level: RecordDecision с Hash(Name) и тем же chain_id.
    // Cost: как RecordDecision, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как RecordDecision, без аллокаций.
    // Source: —
    template <fn::FixedString Name>
    static void Decision(
        const CNPC& actor,
        WorldPos pos,
        uint8_t channel_mask = 0,
        uint16_t priority = 100,
        ChainId chain_id = 0) noexcept {
        RecordDecision(std::string_view(Name.data(), Name.size()), actor, pos,
                       channel_mask, priority, Category::Decision, chain_id);
    }

    // What: записать наблюдаемое событие (вход плагина) в той же цепочке.
    // Low-level: RecordDecision с категорией Anomaly и переданным chain_id.
    // Cost: как RecordDecision, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как RecordDecision, без аллокаций.
    // Source: —
    static void RecordEvent(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        ChainId chain_id,
        uint8_t channel_mask = 0) noexcept {
        RecordDecision(tag, actor, pos, channel_mask, 100, Category::Anomaly, chain_id);
    }

    // What: записать исходящий ордер (выход плагина) в той же цепочке.
    // Вызывать сразу после Submit: ордера сами chain не несут, связка идёт
    // через журнал (конвенция A-19, не верб).
    // Low-level: RecordDecision с категорией Cast и переданным chain_id.
    // Cost: как RecordDecision, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как RecordDecision, без аллокаций.
    // Source: —
    static void RecordOrder(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        ChainId chain_id,
        uint16_t priority = 100) noexcept {
        RecordDecision(tag, actor, pos, 0, priority, Category::Cast, chain_id);
    }

    // What: точка графика из рекордера в оверлей/профайлер (plan_v3 A-19:
    // g.Plot<"mana">). Метка — compile-time имя, значений — сколько дали.
    // Low-level: один верб Ui_PlotLines, без аллокаций.
    // Cost: как Ui_PlotLines, без блокировок.
    // Thread: игровой поток (отрисовка).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как Ui_PlotLines, без блокировок.
    // Source: —
    static void Plot(std::string_view label, std::span<const float> values) noexcept {
        if (detail::g_Api && detail::g_Api->Ui_PlotLines) {
            detail::g_Api->Ui_PlotLines(label, values);
        }
    }

    // What: точка графика с именем, захэшированным при компиляции.
    // Low-level: Plot с Name.view().
    // Cost: как Plot, без аллокаций.
    // Thread: игровой поток (отрисовка).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как Plot, без аллокаций.
    // Source: —
    template <fn::FixedString Name>
    static void Plot(std::span<const float> values) noexcept {
        Plot(std::string_view(Name.data(), Name.size()), values);
    }

    // What: метка на таймлайне replay (plan_v3 A-19: Mark<"combo_start">).
    // Low-level: RecordDecision с категорией Preempt и пустым актёром.
    // Cost: как RecordDecision, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как RecordDecision, без аллокаций.
    // Source: —
    template <fn::FixedString Name>
    static void Mark(ChainId chain_id = 0) noexcept {
        FlightRecordEntry e{};
        e.tick      = detail::g_Api && detail::g_Api->GameRules_GetTick
                          ? detail::g_Api->GameRules_GetTick()
                          : 0u;
        e.game_time = detail::g_Api && detail::g_Api->GameRules_GetGameTime
                          ? detail::g_Api->GameRules_GetGameTime()
                          : 0.0f;
        e.category  = static_cast<uint8_t>(Category::Preempt);
        e.tag_hash  = Hash(std::string_view(Name.data(), Name.size()));
        e.chain_id  = chain_id;
        Record(e);
    }

    // COFF-safe core: writes into caller-provided storage, returns count.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    static size_t RecentEntriesInto(std::span<FlightRecordEntry> out) noexcept {
        if (!detail::g_Api || !detail::g_Api->Recorder_GetRecent || out.empty()) return 0;
        size_t n = detail::g_Api->Recorder_GetRecent(out.data(), out.size());
        if (n > out.size()) n = out.size();
        return n;
    }

    // Value variant: fully caller-owned, no aliasing across calls.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    static fn::Vec<FlightRecordEntry, 128> RecentEntriesStream() noexcept {
        fn::Vec<FlightRecordEntry, 128> s;
        FlightRecordEntry buf[128]{};
        const size_t n = RecentEntriesInto(std::span<FlightRecordEntry>(buf, 128));
        for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
        return s;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    [[deprecated("Use RecentEntriesInto(out) or RecentEntriesStream(): "
                 "shared static buffer is racy under fn::par")]]
    static std::span<const FlightRecordEntry> RecentEntries() noexcept {
        // legacy: shared static buffer, kept for source compatibility only.
        DOTA_SCRATCH_TLS std::array<FlightRecordEntry, 128> s_entries{};
        const size_t n = RecentEntriesInto(
            std::span<FlightRecordEntry>(s_entries.data(), s_entries.size()));
        if (n > s_entries.size()) return {s_entries.data(), s_entries.size()};
        return {s_entries.data(), n};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    static bool DumpToFile(std::string_view file_path) noexcept {
        return detail::g_Api && detail::g_Api->Recorder_DumpToFile
                   ? detail::g_Api->Recorder_DumpToFile(file_path)
                   : false;
    }

    // What: найти записи цепочки в буфере вызывающего (восстановление
    // «событие → решение → ордер» по id для replay/отладки). Читает
    // последние min(buf, кольцо хоста) записей прямо в buf и уплотняет
    // совпадения к началу (порядок хронологический); возвращает их число.
    // Окно = размер buf: под всю глубину кольца (~2048) нужен буфер кольца,
    // маленький буфер видит только свежий хвост — цепочки старше окна нет.
    // Low-level: один верб Recorder_GetRecent + линейный проход in-place,
    // без аллокаций и без внутренних статических буферов.
    // Cost: O(buf.size()), без блокировок сверх верба чтения.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — O(buf.size()), без блокировок сверх верба чтения.
    // Source: —
    static size_t ChainInto(ChainId chain, std::span<FlightRecordEntry> buf) noexcept {
        if (chain == 0 || buf.empty()) return 0;
        const size_t n = RecentEntriesInto(buf);
        size_t count = 0;
        for (size_t i = 0; i < n; ++i) {
            if (buf[i].chain_id == chain) buf[count++] = buf[i];
        }
        return count;
    }
};

// SAM-208 (plan_v3 A-19): контекстный вид рекордера для синтаксиса
// g.Rec().Decision<"name">(...). Тонкая обёртка над статикой FlightRecorder,
// состояния нет — копируется свободно, вербы те же.
// Политика записи (решение пользователя): кольцо хоста держит последние ~2048
// записей (минуты игры); весь матч — только при включённой записи, файл
// создаёт только явный DumpToFile по выбору пользователя, автоотправки нет.
struct RecRef {
    // What: открыть цепочку «событие → решение → ордер» от этого контекста.
    // Low-level: FlightRecorder::OpenChain, один верб тика.
    // Cost: без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — без аллокаций.
    // Source: —
    FlightRecorder::ChainId OpenChain(std::string_view tag, const CNPC& actor) const noexcept {
        return FlightRecorder::OpenChain(tag, actor);
    }

    // What: открыть цепочку с compile-time именем.
    // Low-level: FlightRecorder::OpenChain<Name>.
    // Cost: без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — без аллокаций.
    // Source: —
    template <fn::FixedString Name>
    FlightRecorder::ChainId OpenChain(const CNPC& actor) const noexcept {
        return FlightRecorder::OpenChain<Name>(actor);
    }

    // What: решение с compile-time именем в цепочке.
    // Low-level: FlightRecorder::Decision<Name>.
    // Cost: как запись рекордера.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как запись рекордера.
    // Source: —
    template <fn::FixedString Name>
    void Decision(
        const CNPC& actor,
        WorldPos pos,
        uint8_t channel_mask = 0,
        uint16_t priority = 100,
        FlightRecorder::ChainId chain_id = 0) const noexcept {
        FlightRecorder::Decision<Name>(actor, pos, channel_mask, priority, chain_id);
    }

    // What: событие-наблюдение в цепочке.
    // Low-level: FlightRecorder::RecordEvent.
    // Cost: как запись рекордера.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как запись рекордера.
    // Source: —
    void Event(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        FlightRecorder::ChainId chain_id,
        uint8_t channel_mask = 0) const noexcept {
        FlightRecorder::RecordEvent(tag, actor, pos, chain_id, channel_mask);
    }

    // What: ордер в цепочке (вызывать сразу после Submit).
    // Low-level: FlightRecorder::RecordOrder.
    // Cost: как запись рекордера.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как запись рекордера.
    // Source: —
    void Order(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        FlightRecorder::ChainId chain_id,
        uint16_t priority = 100) const noexcept {
        FlightRecorder::RecordOrder(tag, actor, pos, chain_id, priority);
    }

    // What: график из рекордера в оверлей/профайлер.
    // Low-level: FlightRecorder::Plot<Name>.
    // Cost: один верб отрисовки.
    // Thread: игровой поток (отрисовка).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб отрисовки.
    // Source: —
    template <fn::FixedString Name>
    void Plot(std::span<const float> values) const noexcept {
        FlightRecorder::Plot<Name>(values);
    }

    // What: метка на таймлайне replay.
    // Low-level: FlightRecorder::Mark<Name>.
    // Cost: как запись рекордера.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — как запись рекордера.
    // Source: —
    template <fn::FixedString Name>
    void Mark(FlightRecorder::ChainId chain_id = 0) const noexcept {
        FlightRecorder::Mark<Name>(chain_id);
    }
};

namespace Supervision {

// What: заявить о сбое своего компонента (индекс failed из total своих).
// Верб считает сбой на единой лестнице и возвращает scope перезапуска
// по стратегии kManifest.restart (one_for_one/rest_for_one/one_for_all);
// на верху лестницы — false с пустым scope (out_begin/out_count = 0/0),
// сбой уже эскалирован в сбой модуля.
// Low-level: один верб Supervision_ReportComponentFault, без копирования.
// Cost: мьютекс таблицы модулей, без аллокаций.
// Thread: любой поток (верб резолвит вызывающий модуль сам).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — мьютекс таблицы модулей, без аллокаций.
// Source: —
inline bool ReportComponentFault(uint32_t failed, uint32_t total,
                                 uint32_t* out_begin,
                                 uint32_t* out_count) noexcept {
    return detail::g_Api && detail::g_Api->Supervision_ReportComponentFault
               ? detail::g_Api->Supervision_ReportComponentFault(
                     failed, total, out_begin, out_count)
               : false;
}

// What: заявить о сбое и перезапустить возвращённый scope in-image.
// restart_one(i) вызывается для каждого индекса [begin, begin+count);
// компоненты — дерево образа, хост их не трогает. На верху лестницы
// ничего не перезапускается (false: образ мёртв, лестница уже пошла).
// Low-level: ReportComponentFault + вызовы читателя, без вербов.
// Cost: как ReportComponentFault плюс стоимость самих перезапусков.
// Thread: поток вызывающего (обычно тот же, что упал).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — как ReportComponentFault плюс стоимость самих перезапусков.
// Source: —
template <typename RestartOne>
inline bool ReportFaultAndRestart(uint32_t failed, uint32_t total,
                                  RestartOne&& restart_one) noexcept {
    uint32_t begin = 0, count = 0;
    if (!ReportComponentFault(failed, total, &begin, &count)) return false;
    for (uint32_t i = 0; i < count; ++i) restart_one(begin + i);
    return true;
}

} // namespace Supervision

} // namespace dota
