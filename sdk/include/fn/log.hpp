#pragma once

// fn::log — структурные логи плагина без макросов (SAM-188, план v3 F-20).
// Формат-строка проверяется при компиляции (fn::FmtString), поля —
// типизированным Value (числа/bool/строки/enum), частота — явным Throttle
// по месту вызова, уровни — по модулю без перезагрузки. Пишет хост:
// плагин лишь передаёт запись синхронному синку (InstallSink), синк обязан
// скопировать текст и поля до возврата.
//
//   fn::log::Info({fn::log::Module("combo")}, "hex {} -> {}", me, target);
//   static fn::log::Throttle s_throttle{};
//   fn::log::InfoLimited(s_throttle, 30, {fn::log::Module("farm")}, "tick");

#include "fn/compat.hpp"
#include "fn/format.hpp"
#include "fn/hash.hpp"

#include <cstddef>
#include <cstdint>
#include <source_location>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn::log {

enum class Level : uint8_t { Debug = 0, Info = 1, Warn = 2, Error = 3 };

// What: имя уровня строкой для текста записи.
// Low-level: таблица из четырёх строк, ни во что не lowers.
// Cost: ноль.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view LevelName(Level l) noexcept {
  switch (l) {
  case Level::Debug:
    return "debug";
  case Level::Info:
    return "info";
  case Level::Warn:
    return "warn";
  case Level::Error:
    return "error";
  }
  return "info";
}

// What: модуль-источник записи хешем имени (уровни — по модулю).
// Low-level: FNV-1a при компиляции, ни во что не lowers.
// Cost: ноль в рантайме.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль в рантайме.
// Source: —
// Since: —
constexpr uint32_t Module(std::string_view name) noexcept {
  return Fnv1a32(name);
}

struct Value {
  enum class Tag : uint8_t { I64, U64, F64, Bool, Str };

  Tag tag = Tag::I64;
  union {
    int64_t i;
    uint64_t u;
    double d;
    bool b;
    std::string_view s;
  };

  constexpr Value() noexcept : i(0) {}
  template <typename T>
    requires(std::is_integral_v<T> && std::is_signed_v<T> &&
             !std::is_same_v<T, bool>)
  constexpr Value(T v) noexcept : tag(Tag::I64), i(static_cast<int64_t>(v)) {}
  template <typename T>
    requires(std::is_integral_v<T> && std::is_unsigned_v<T>)
  constexpr Value(T v) noexcept : tag(Tag::U64), u(static_cast<uint64_t>(v)) {}
  template <typename T>
    requires(std::is_floating_point_v<T>)
  constexpr Value(T v) noexcept : tag(Tag::F64), d(static_cast<double>(v)) {}
  constexpr Value(bool v) noexcept : tag(Tag::Bool), b(v) {}
  constexpr Value(std::string_view v) noexcept : tag(Tag::Str), s(v) {}
  constexpr Value(const char* v) noexcept
      : tag(Tag::Str), s(v != nullptr ? std::string_view(v) : std::string_view{}) {
  }
  template <typename E>
    requires(std::is_enum_v<E>)
  constexpr Value(E e) noexcept : Value(compat::ToUnderlying(e)) {}
};

struct Field {
  std::string_view key{};
  Value value{};
};

struct Record {
  Level level = Level::Info;
  uint32_t module = 0;
  const char* file = "";
  uint32_t line = 0;
  std::string_view text{};
  std::span<const Field> fields{};
};

// Место вызова: модуль + точка, снятая без макроса (Site{mod} у вызова).
struct Site {
  uint32_t module = 0;
  std::source_location loc{};
  constexpr Site(
      uint32_t m,
      std::source_location l = std::source_location::current()) noexcept
      : module(m), loc(l) {}
};

using SinkFn = void (*)(const Record&, void*) noexcept;

namespace detail {
struct Slot {
  uint32_t module = 0;
  uint8_t level = 0;
  bool used = false;
};
inline Slot g_slots[16]{};
inline uint8_t g_default_level = 1; // Info
inline SinkFn g_sink = nullptr;
inline void* g_sink_ctx = nullptr;
inline uint32_t g_dropped = 0;

// What: сборка записи и вызов синка с проверкой уровня.
// Low-level: линейный поиск до 16 слотов, прямой вызов синка.
// Cost: O(слоты); текст уже отформатирован вызывателем.
// Thread: Set-функции — инициализация; Emit/чтение — any.
inline void Emit(Level level, const Site& s, std::string_view text,
                 std::span<const Field> fields) noexcept {
  uint8_t want = g_default_level;
  for (const Slot& sl : g_slots) {
    if (sl.used && sl.module == s.module) {
      want = sl.level;
      break;
    }
  }
  if (static_cast<uint8_t>(level) < want) {
    ++g_dropped;
    return;
  }
  if (g_sink == nullptr) {
    ++g_dropped;
    return;
  }
  const Record r{level, s.module, s.loc.file_name(), s.loc.line(), text,
                 fields};
  g_sink(r, g_sink_ctx);
}
} // namespace detail

// What: установка синхронного синка хоста (копирует запись до возврата).
// Low-level: запись двух указателей, ни во что не lowers.
// Cost: ноль на запись.
// Thread: вызывать при загрузке, до первых записей.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль на запись.
// Source: —
// Since: —
inline void InstallSink(SinkFn sink, void* ctx) noexcept {
  detail::g_sink = sink;
  detail::g_sink_ctx = ctx;
}

// What: число отброшенных записей (ниже уровня, без синка) плюс число
// потерянных настроек SetModuleLevel при переполнении таблицы модулей.
// Low-level: чтение счётчика, ни во что не lowers.
// Cost: ноль.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline uint32_t Dropped() noexcept { return detail::g_dropped; }

// What: уровень по умолчанию для модулей без своей строки.
// Low-level: запись байта, ни во что не lowers.
// Cost: ноль.
// Thread: инициализация/переконфигурация.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void SetDefaultLevel(Level level) noexcept {
  detail::g_default_level = static_cast<uint8_t>(level);
}

// What: уровень одного модуля; переключение без перезагрузки.
// Возвращает false, когда таблица из 16 слотов полна и настройка потеряна:
// потеря считается в Dropped(), молчаливой потери больше нет.
// Low-level: линейный поиск/свободный слот из 16, ни во что не lowers.
// Cost: O(16).
// Thread: инициализация/переконфигурация.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(16).
// Source: —
// Since: —
inline bool SetModuleLevel(uint32_t module, Level level) noexcept {
  for (detail::Slot& sl : detail::g_slots) {
    if (sl.used && sl.module == module) {
      sl.level = static_cast<uint8_t>(level);
      return true;
    }
  }
  for (detail::Slot& sl : detail::g_slots) {
    if (!sl.used) {
      sl.module = module;
      sl.level = static_cast<uint8_t>(level);
      sl.used = true;
      return true;
    }
  }
  ++detail::g_dropped;
  return false;
}

// What: действующий уровень модуля (свой или по умолчанию).
// Low-level: линейный поиск до 16 слотов, ни во что не lowers.
// Cost: O(слоты).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(слоты).
// Source: —
// Since: —
inline Level LevelForModule(uint32_t module) noexcept {
  for (const detail::Slot& sl : detail::g_slots) {
    if (sl.used && sl.module == module)
      return static_cast<Level>(sl.level);
  }
  return static_cast<Level>(detail::g_default_level);
}

// What: пройдёт ли запись уровня через фильтр (горячая проверка).
// Low-level: LevelForModule, ни во что не lowers.
// Cost: O(слоты).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(слоты).
// Source: —
// Since: —
inline bool ShouldLog(uint32_t module, Level level) noexcept {
  return static_cast<uint8_t>(level) >=
         static_cast<uint8_t>(LevelForModule(module));
}

// What: запись с формат-строкой, проверенной при компиляции.
// Low-level: AppendFmt в стековый буфер + Emit, без аллокаций.
// Cost: форматирование до 512 Б.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б.
// Source: —
// Since: —
template <typename... A>
void Log(Level level, const Site& s,
         FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
  if (!ShouldLog(s.module, level))
    return;
  StrBuf<512> sb{};
  AppendFmt(sb, fmt, args...);
  detail::Emit(level, s, sb.View(), {});
}

// What: Info-запись с формат-строкой, проверенной при компиляции.
// Low-level: Log(Level::Info, ...), без аллокаций.
// Cost: форматирование до 512 Б.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б.
// Source: —
// Since: —
template <typename... A>
void Info(const Site& s, FmtString<std::type_identity_t<A>...> fmt,
          const A&... args) {
  Log(Level::Info, s, fmt, args...);
}

// What: Warn-запись с формат-строкой, проверенной при компиляции.
// Low-level: Log(Level::Warn, ...), без аллокаций.
// Cost: форматирование до 512 Б.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б.
// Source: —
// Since: —
template <typename... A>
void Warn(const Site& s, FmtString<std::type_identity_t<A>...> fmt,
          const A&... args) {
  Log(Level::Warn, s, fmt, args...);
}

// What: Error-запись с формат-строкой, проверенной при компиляции.
// Low-level: Log(Level::Error, ...), без аллокаций.
// Cost: форматирование до 512 Б.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б.
// Source: —
// Since: —
template <typename... A>
void Error(const Site& s, FmtString<std::type_identity_t<A>...> fmt,
           const A&... args) {
  Log(Level::Error, s, fmt, args...);
}

// What: Debug-запись с формат-строкой, проверенной при компиляции.
// Low-level: Log(Level::Debug, ...), без аллокаций.
// Cost: форматирование до 512 Б.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б.
// Source: —
// Since: —
template <typename... A>
void Debug(const Site& s, FmtString<std::type_identity_t<A>...> fmt,
           const A&... args) {
  Log(Level::Debug, s, fmt, args...);
}

// What: запись со структурными полями без форматирования текста.
// Low-level: прямой Emit, без аллокаций.
// Cost: O(слоты).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(слоты).
// Source: —
// Since: —
inline void LogFields(Level level, const Site& s, std::string_view msg,
                      std::span<const Field> fields) {
  if (!ShouldLog(s.module, level))
    return;
  detail::Emit(level, s, msg, fields);
}

struct Throttle {
  uint32_t hits = 0;
};

// What: пропуск N-1 из N вызовов с одного места (лог в цикле не заливает).
// Low-level: счётчик по модулю, ни во что не lowers.
// Cost: ноль.
// Thread: поток места вызова.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline bool Allow(Throttle& t, uint32_t every_n) noexcept {
  if (every_n <= 1u) {
    ++t.hits;
    return true;
  }
  ++t.hits;
  return (t.hits - 1u) % every_n == 0u;
}

// What: Info-запись не чаще одной на every_n вызовов с этого места.
// Low-level: Allow + Info, без аллокаций.
// Cost: форматирование до 512 Б на пропущенную запись.
// Thread: поток места вызова.
// Unit: —
// Thread level: Any
// Phase: —
// Price: форматирование до 512 Б на пропущенную запись.
// Source: —
// Since: —
template <typename... A>
void InfoLimited(Throttle& t, uint32_t every_n, const Site& s,
                 FmtString<std::type_identity_t<A>...> fmt,
                 const A&... args) {
  if (Allow(t, every_n))
    Info(s, fmt, args...);
}

} // namespace fn::log
