#pragma once

#include "dota/entities.hpp"
#include "dota/spaces.hpp"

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

template <typename T>
inline bool ExposeVersioned(const T* impl, SemVer version) noexcept {
    return detail::g_Api && detail::g_Api->Service_RegisterVersioned
               ? detail::g_Api->Service_RegisterVersioned(T::kServiceId, version, impl)
               : false;
}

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
[[deprecated("No time budgets (Q-30): fixed 250ms/3s watchdog, see docs/recovery.md")]]
inline void SetBudgetUs(uint32_t max_microseconds) noexcept {
    if (detail::g_Api && detail::g_Api->Watchdog_SetBudgetUs) {
        detail::g_Api->Watchdog_SetBudgetUs(max_microseconds);
    }
}

inline uint32_t LastElapsedUs() noexcept {
    return detail::g_Api && detail::g_Api->Watchdog_GetLastElapsedUs
               ? detail::g_Api->Watchdog_GetLastElapsedUs()
               : 0u;
}

} // namespace Watchdog

class FlightRecorder {
public:
    enum Category : uint8_t {
        Decision = 0,
        Cast     = 1,
        Preempt  = 2,
        Anomaly  = 3,
    };

    static void Record(const FlightRecordEntry& entry) noexcept {
        if (detail::g_Api && detail::g_Api->Recorder_Log) {
            detail::g_Api->Recorder_Log(entry);
        }
    }

    static void RecordDecision(
        std::string_view tag,
        const CNPC& actor,
        WorldPos pos,
        uint8_t channel_mask = 0,
        uint16_t priority = 100,
        Category cat = Decision) noexcept {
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
        Record(e);
    }

    // COFF-safe core: writes into caller-provided storage, returns count.
    static size_t RecentEntriesInto(std::span<FlightRecordEntry> out) noexcept {
        if (!detail::g_Api || !detail::g_Api->Recorder_GetRecent || out.empty()) return 0;
        size_t n = detail::g_Api->Recorder_GetRecent(out.data(), out.size());
        if (n > out.size()) n = out.size();
        return n;
    }

    // Value variant: fully caller-owned, no aliasing across calls.
    static fn::Vec<FlightRecordEntry, 128> RecentEntriesStream() noexcept {
        fn::Vec<FlightRecordEntry, 128> s;
        FlightRecordEntry buf[128]{};
        const size_t n = RecentEntriesInto(std::span<FlightRecordEntry>(buf, 128));
        for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
        return s;
    }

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

    static bool DumpToFile(std::string_view file_path) noexcept {
        return detail::g_Api && detail::g_Api->Recorder_DumpToFile
                   ? detail::g_Api->Recorder_DumpToFile(file_path)
                   : false;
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
