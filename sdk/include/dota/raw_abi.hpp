#pragma once

// dota::raw ABI (SAM-206, план v3 §A-23): POD-типы вербов сырого доступа.
// Имена POD (UnsafeFault, UnsafeModuleInfo, ...) и вербов (Mem_ReadGuarded ..
// Unsafe_LedgerAt) заморожены ABI: таблица и пин не меняются.
//
// Чистый POD, только <cstddef>/<cstdint>: безопасно для Direct DLL, COFF .obj
// и хоста. Вербы живут в CoreApiTable под capability kCapRaw
// (dota/coff_caps.hpp); пользовательский слой — <dota/raw.hpp>.

#include <cstddef>
#include <cstdint>

namespace dota {

// Что именно случилось при защищённой операции. Значения стабильны (ABI).
enum class UnsafeFaultKind : uint8_t {
  None = 0,
  Access = 1,     // access violation / page fault
  Guard = 2,      // guard page / stack overflow
  Misaligned = 3, // data misalignment
  Illegal = 4,    // illegal / privileged instruction
  Arith = 5,      // деление на ноль, FP-исключение
  Other = 6,      // любое другое SEH-исключение
  BadArgs = 7,    // нулевой адрес/размер/слишком большой размер до обращения
  NotFound = 8,   // модуль/сигнатура не найдены
  Ambiguous = 9,  // сигнатура нашлась больше одного раза (exactly-once)
  Denied = 10,    // капабилити kCapRaw выключена или политика хоста отказала
  HookFailed = 11 // safetyhook отказался ставить хук
};

// Результат защищённой операции: `addr` — адрес, на котором произошёл сбой
// (для BadArgs/NotFound — запрошенный адрес), `code` — NTSTATUS исключения.
struct UnsafeFault {
  uint64_t addr = 0;
  uint32_t code = 0;
  UnsafeFaultKind kind = UnsafeFaultKind::None;
  uint8_t reserved[3] = {};
};

// Предел одной защищённой копии: хост не копирует больше, чтобы ошибка
// размера не превращалась в многогигабайтный memcpy.
inline constexpr size_t kUnsafeMaxCopy = 16u * 1024u * 1024u;

// Флаги Pattern_Resolve.
enum UnsafePatternFlags : uint32_t {
  kPatFirstMatch = 1u << 0, // не требовать exactly-once: вернуть первое
  kPatExecOnly = 1u << 1,   // искать только в исполняемых секциях
  kPatNoCache = 1u << 2,    // не использовать кэш хоста
};

// Итог Pattern_Resolve: сколько раз сигнатура встретилась и где.
struct UnsafePatternResult {
  uint64_t addr = 0;     // абсолютный адрес первого совпадения (0 — нет)
  uint64_t module_base = 0;
  uint32_t rva = 0;      // addr - module_base (для отчёта, не для хардкода)
  uint32_t matches = 0;  // 0, 1 или «2+» (поиск останавливается на втором)
  uint8_t cached = 0;    // 1 — ответ из кэша хоста
  uint8_t reserved[7] = {};
};

inline constexpr size_t kUnsafeMaxSections = 24;

struct UnsafeSectionInfo {
  char name[8] = {};  // PE-имя секции, не NUL-terminated при длине 8
  uint32_t rva = 0;
  uint32_t size = 0;
  uint32_t characteristics = 0; // IMAGE_SCN_*
};

// Read-only сведения о загруженном модуле (Module_Info).
struct UnsafeModuleInfo {
  uint64_t base = 0;
  uint32_t size = 0;
  uint32_t section_count = 0; // реальное число секций (может быть > заполненных)
  UnsafeSectionInfo sections[kUnsafeMaxSections] = {};
};

// Записи реестра причин: каждая выполненная unsafe-операция оставляет
// строку «кто, что, зачем» (инспектор и отчёт показывают её).
enum class UnsafeVerb : uint8_t {
  Read = 0,
  Write = 1,
  Call = 2,
  Pattern = 3,
  Module = 4,
  Detour = 5,
  VmtHook = 6,
};

struct UnsafeLedgerEntry {
  char reason[96] = {};  // текст raw::Reason<"...">, усечён хостом
  uint64_t module_id = 0; // владелец-плагин (0 — хост/тест)
  uint64_t addr = 0;      // последний адрес операции
  uint32_t hits = 0;      // сколько раз вызвана с этой причиной
  uint32_t faults = 0;    // из них завершились ошибкой
  UnsafeVerb verb = UnsafeVerb::Read;
  uint8_t reserved[7] = {};
};

} // namespace dota
