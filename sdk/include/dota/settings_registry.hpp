#pragma once

// dota::settings — реестр настроек плагина (plan_v3 K-14, SAM-179).
//
// Дом: значения хранятся в settings.json в каталоге плагина, проверяются по
// схеме, переносятся между версиями (RenamedFrom), раскладываются по
// профилям (общий / герой / режим) и строятся в меню. Словарь значений —
// fn::Setting<T> из <fn/settings.hpp>; ниже он привязан к вербам Io_* и
// Menu_*, новых вербов ABI не требует.

#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/fixed_string.hpp"
#include "fn/hash.hpp"
#include "fn/io.hpp"
#include "fn/reflect.hpp"
#include "fn/settings.hpp"
#include "fn/strbuf.hpp"
#include "fn/units.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dota::settings {

// Словарь — в fn::settings (структура Settings описывается им); здесь он
// виден без квалификации, чтобы тела реестра переехали без правок.
using ::fn::settings::Hotkey;
using ::fn::settings::IsRenameMarker;
using ::fn::settings::IsSetting;
using ::fn::settings::RenamedFrom;
using ::fn::settings::Setting;
using ::fn::Distance;
using ::fn::Duration;
using ::fn::FixedString;
namespace io = ::fn::io;

// ---- JSON-подмножество настроек (без CRT: свой парсер чисел/строк) ----

// What: вид ошибки разбора settings.json (номер строки — в LoadReport).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class JsonError : uint8_t {
  Ok = 0,
  Truncated,      // обрезанный вход (незакрытая скобка/строка/значение)
  ExpectedKey,    // в объекте ждали "ключ"
  ExpectedColon,  // после ключа ждали ':'
  ExpectedValue,  // после ':' ждали значение
  BadLiteral,     // true/false начинаются иначе
  BadNumber,      // мусор в числе
  BadString,      // плохой escape или незакрытая строка
  TooDeep,        // вложенность глубже лимита (защита от рекурсии)
  TrailingGarbage, // мусор после корневого объекта
  TooLarge,        // вход больше файлового буфера реестра (см. LoadFile)
  VersionMismatch, // файл новее схемы: миграция вперёд отсутствует
};

// What: итог загрузки settings.json (невалидный файл = ok=false + строка).
// Low-level: чистый POD, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct LoadReport {
  bool ok = true;
  JsonError error = JsonError::Ok;
  uint32_t error_line = 0;   // 1-based; 0 = ошибки нет
  uint32_t loaded = 0;       // полей взято из файла
  uint32_t defaulted = 0;    // полей осталось по умолчанию
  uint32_t unknown = 0;      // неизвестных ключей (сохранены дословно)
  uint32_t migrated = 0;     // значений, переехавших по RenamedFrom
};

// What: текст вида ошибки разбора для журнала.
// Low-level: чистый constexpr switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(JsonError e) noexcept {
  switch (e) {
  case JsonError::Ok:
    return "ok";
  case JsonError::Truncated:
    return "truncated input";
  case JsonError::ExpectedKey:
    return "expected string key";
  case JsonError::ExpectedColon:
    return "expected colon";
  case JsonError::ExpectedValue:
    return "expected value";
  case JsonError::BadLiteral:
    return "bad true/false literal";
  case JsonError::BadNumber:
    return "bad number";
  case JsonError::BadString:
    return "bad string";
  case JsonError::TooDeep:
    return "nesting too deep";
  case JsonError::TrailingGarbage:
    return "trailing garbage after root object";
  case JsonError::TooLarge:
    return "input larger than the registry file buffer";
  case JsonError::VersionMismatch:
    return "file version is newer than the schema";
  }
  return "unknown json error";
}

namespace detail_settings {

// What: курсор парсера (позиция + строка для отчётов).
// Low-level: чистый POD, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Cursor {
  const char *p = nullptr;
  const char *end = nullptr;
  uint32_t line = 1;
};

// What: курсор эмиссии JSON (изменяемый буфер записи).
// Low-level: чистый POD, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct OutCursor {
  char *p = nullptr;
  char *end = nullptr;
};

// What: пропустить пробелы, считая строки.
// Low-level: ручной цикл, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline void SkipWs(Cursor &c) noexcept {
  while (c.p < c.end) {
    const char ch = *c.p;
    if (ch == ' ' || ch == '\t' || ch == '\r') {
      ++c.p;
    } else if (ch == '\n') {
      ++c.p;
      ++c.line;
    } else {
      break;
    }
  }
}

// What: разобрать JSON-строку (ключи, active_profile); escapes: \" \\ \n \t.
// Low-level: ручной цикл в счётный буфер вызывающего, без вербов хоста.
// Cost: нет аллокаций; усечение — BadString.
// Thread: любой поток, любая фаза тика.
inline JsonError ParseString(Cursor &c, char *out, size_t cap,
                             size_t *out_len) noexcept {
  if (c.p >= c.end || *c.p != '"')
    return JsonError::ExpectedKey;
  ++c.p;
  size_t n = 0;
  while (c.p < c.end) {
    const char ch = *c.p++;
    if (ch == '"') {
      if (out_len)
        *out_len = n;
      return JsonError::Ok;
    }
    if (ch == '\n') {
      ++c.line;
      return JsonError::BadString; // сырой перевод строки внутри строки
    }
    char v = ch;
    if (ch == '\\') {
      if (c.p >= c.end)
        return JsonError::Truncated;
      const char e = *c.p++;
      if (e == '"')
        v = '"';
      else if (e == '\\')
        v = '\\';
      else if (e == 'n')
        v = '\n';
      else if (e == 't')
        v = '\t';
      else if (e == 'r')
        v = '\r';
      else if (e == 'u') {
        // Ревью-1 (m_escape): \u00XX — единственный вид, который эмитит
        // EmitEscaped (control-символы имён). Старшие нибблы обязаны быть
        // 00: имя живёт в однобайтовом буфере, UTF-8 идёт сырыми байтами.
        unsigned v16 = 0;
        for (int k = 0; k < 4; ++k) {
          if (c.p >= c.end)
            return JsonError::Truncated;
          const char h = *c.p++;
          v16 <<= 4;
          if (h >= '0' && h <= '9')
            v16 |= static_cast<unsigned>(h - '0');
          else if (h >= 'a' && h <= 'f')
            v16 |= static_cast<unsigned>(h - 'a' + 10);
          else if (h >= 'A' && h <= 'F')
            v16 |= static_cast<unsigned>(h - 'A' + 10);
          else
            return JsonError::BadString;
        }
        if (v16 > 0xff)
          return JsonError::BadString;
        v = static_cast<char>(v16);
      } else
        return JsonError::BadString;
    }
    if (out) {
      if (n + 1 >= cap)
        return JsonError::BadString;
      out[n] = v;
    }
    ++n;
  }
  return JsonError::Truncated;
}

// What: срезать JSON-значение целиком (для отложенного декодирования/хранения).
// Low-level: один итеративный проход (вложенность — счётчиком, не рекурсией),
// без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline JsonError SliceValue(Cursor &c, const char *&begin,
                            const char *&finish) noexcept {
  SkipWs(c);
  if (c.p >= c.end)
    return JsonError::Truncated;
  begin = c.p;
  const char ch = *c.p;
  if (ch == '"') {
    // Строки любой длины: ищем закрывающую кавычку проходом (эскейпы
    // пропускаем), без копирования в счётный буфер — иначе active_profile
    // длиннее буфера ронял весь Load.
    ++c.p;
    while (c.p < c.end) {
      const char k = *c.p++;
      if (k == '\\') {
        if (c.p >= c.end)
          return JsonError::Truncated;
        ++c.p;
      } else if (k == '"') {
        finish = c.p;
        return JsonError::Ok;
      } else if (k == '\n') {
        ++c.line;
        return JsonError::BadString;
      }
    }
    return JsonError::Truncated;
  }
  if (ch == '{' || ch == '[') {
    const char open = ch, close = ch == '{' ? '}' : ']';
    int level = 0;
    bool in_str = false;
    while (c.p < c.end) {
      const char k = *c.p++;
      if (k == '\n')
        ++c.line;
      if (in_str) {
        if (k == '\\') {
          if (c.p < c.end)
            ++c.p;
        } else if (k == '"') {
          in_str = false;
        }
        continue;
      }
      if (k == '"') {
        in_str = true;
      } else if (k == open) {
        ++level;
      } else if (k == close) {
        --level;
        if (level == 0) {
          finish = c.p;
          return JsonError::Ok;
        }
      }
    }
    return JsonError::Truncated;
  }
  // literal/number: до разделителя.
  while (c.p < c.end) {
    const char k = *c.p;
    if (k == ',' || k == '}' || k == ']' || k == ' ' || k == '\t' ||
        k == '\r' || k == '\n')
      break;
    ++c.p;
  }
  finish = c.p;
  if (finish == begin)
    return JsonError::ExpectedValue;
  return JsonError::Ok;
}

// What: разобрать число из среза (без strtod/CRT: целая/дробь/экспонента).
// Low-level: ручной цикл, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline bool ParseNumber(std::string_view s, double &out) noexcept {
  if (s.empty())
    return false;
  size_t i = 0;
  bool neg = false;
  if (s[i] == '-' || s[i] == '+') {
    neg = s[i] == '-';
    if (++i >= s.size())
      return false;
  }
  double val = 0;
  bool any = false;
  while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
    val = val * 10.0 + static_cast<double>(s[i] - '0');
    ++i;
    any = true;
  }
  if (i < s.size() && s[i] == '.') {
    ++i;
    double frac = 0.1;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
      val += static_cast<double>(s[i] - '0') * frac;
      frac *= 0.1;
      ++i;
      any = true;
    }
  }
  if (!any)
    return false;
  if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
    ++i;
    bool eneg = false;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) {
      eneg = s[i] == '-';
      ++i;
    }
    // Ревью-1 (m_exp): цифры экспоненты насыщают счётчик, а не крутят int:
    // `1e999999999999` раньше переполнял знаковый int (UB) на входе, который
    // обязан мягко отдаваться в LoadReport. Цифры всё равно проходятся все
    // (валидация хвоста ниже), значение душится лимитом 308 следом.
    int exp = 0;
    bool eany = false;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
      if (exp < 1000000)
        exp = exp * 10 + (s[i] - '0');
      ++i;
      eany = true;
    }
    if (!eany || exp > 308)
      return false;
    double mul = 1.0;
    for (int k = 0; k < exp; ++k)
      mul *= 10.0;
    val = eneg ? val / mul : val * mul;
  }
  if (i != s.size())
    return false;
  out = neg ? -val : val;
  return true;
}

// What: проверить литерал true/false на срезе.
// Low-level: сравнение длины и байт, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline bool ParseBool(std::string_view s, bool &out) noexcept {
  if (s == std::string_view("true")) {
    out = true;
    return true;
  }
  if (s == std::string_view("false")) {
    out = false;
    return true;
  }
  return false;
}

// What: одна разобранная пара "ключ": сырое значение из секции values.
// Low-level: чистый POD (срезы в текст вызывающего), без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Entry {
  char name[48]{};
  uint8_t name_len = 0;
  const char *raw = nullptr;
  uint32_t raw_len = 0;
  uint32_t line = 1;
};

inline constexpr size_t kMaxEntries = 64;
inline constexpr size_t kMaxUnknown = 16;

// What: неизвестный скаляр (дословный срез для переживания Save).
// Low-level: чистый POD со счётным буфером, без вербов хоста.
// Cost: нет аллокаций (112 байт на слот), нет блокировок.
// Thread: любой поток, любая фаза тика.
struct UnknownSlot {
  char name[48]{};
  uint8_t name_len = 0;
  char raw[96]{};
  uint8_t raw_len = 0;
};

// What: разобрать объект {"k":v,...} в таблицу пар (один уровень).
// Low-level: ParseString + SliceValue в цикле, без вербов хоста.
// Cost: нет аллокаций; больше kMaxEntries пар — берутся первые.
// Thread: любой поток, любая фаза тика.
inline JsonError ParseObjectEntries(Cursor &c, Entry *entries, size_t cap,
                                    size_t &count, size_t &dropped) noexcept {
  count = 0;
  dropped = 0;
  SkipWs(c);
  if (c.p >= c.end || *c.p != '{')
    return JsonError::ExpectedValue;
  ++c.p;
  SkipWs(c);
  if (c.p < c.end && *c.p == '}') {
    ++c.p;
    return JsonError::Ok;
  }
  for (;;) {
    SkipWs(c);
    if (c.p >= c.end)
      return JsonError::Truncated;
    const uint32_t key_line = c.line;
    char key[48]{};
    size_t key_len = 0;
    const JsonError ke = ParseString(c, key, sizeof(key), &key_len);
    if (ke != JsonError::Ok)
      return ke == JsonError::ExpectedKey ? JsonError::ExpectedKey : ke;
    SkipWs(c);
    if (c.p >= c.end)
      return JsonError::Truncated;
    if (*c.p != ':')
      return JsonError::ExpectedColon;
    ++c.p;
    const char *begin = nullptr, *finish = nullptr;
    const JsonError ve = SliceValue(c, begin, finish);
    if (ve != JsonError::Ok)
      return ve;
    if (count < cap && count < kMaxEntries) {
      Entry &e = entries[count++];
      const size_t nl = key_len < sizeof(e.name) ? key_len : sizeof(e.name);
      for (size_t i = 0; i < nl; ++i)
        e.name[i] = key[i];
      e.name_len = static_cast<uint8_t>(nl);
      e.raw = begin;
      const size_t rl = static_cast<size_t>(finish - begin);
      e.raw_len = rl < 0xFFFFFFFFu ? static_cast<uint32_t>(rl) : 0xFFFFFFFFu;
      e.line = key_line;
    } else {
      ++dropped;
    }
    SkipWs(c);
    if (c.p >= c.end)
      return JsonError::Truncated;
    if (*c.p == ',') {
      ++c.p;
      continue;
    }
    if (*c.p == '}') {
      ++c.p;
      return JsonError::Ok;
    }
    return JsonError::Truncated;
  }
}

} // namespace detail_settings

// ---- Реестр: схема + значения + профили + меню ----

// What: ёмкости реестра (поля схемы, профили, неизвестные ключи, файл).
// Low-level: чистые константы, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline constexpr size_t kMaxSchemaFields = 64; // = лимит fn::reflect
inline constexpr size_t kMaxChangeSubs = 8; // подписчики события изменений
inline constexpr size_t kMaxProfiles = 8;
inline constexpr size_t kMaxProfileName = 56;
inline constexpr size_t kSettingsFileCap = 4096;
inline constexpr std::string_view kSettingsFileName = "settings.json";

// What: версия схемы (kSettingsVersion поля или 1); смена тянет миграцию.
// Low-level: чистый if constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
template <typename S> constexpr uint32_t SchemaVersion() noexcept {
  if constexpr (requires { S::kSettingsVersion; }) {
    return S::kSettingsVersion;
  } else {
    return 1;
  }
}

// What: реестр настроек плагина (владение схемой, JSON, профилями, меню).
// Low-level: reflect-обход схемы + Io-вербы (файл) + Menu_-вербы (экран).
// Cost: ~6 КБ статики; Load/Save — O(поля), без аллокаций.
// Thread: Load/Save/BuildMenu — любой поток; колбэки меню — игровой тик.
template <typename Schema> struct Registry {
  static_assert(::fn::Reflectable<Schema>,
                "fn::settings::Registry — только aggregate-схема (см. "
                "fn::reflect): структура настроек без баз и методов.");
  static_assert(::fn::reflect::FieldCount<Schema> <= kMaxSchemaFields,
                "fn::settings::Registry — не больше 64 полей в схеме.");

  // What: слот профиля (снимок значений + маска заданных полей).
  // Low-level: чистый POD, без вербов хоста.
  // Cost: нет аллокаций (sizeof(Schema) на слот), нет блокировок.
  // Thread: любой поток, любая фаза тика.
  struct ProfileSlot {
    char name[kMaxProfileName]{};
    uint8_t name_len = 0;
    Schema snap{};
    uint64_t present = 0; // бит i = поле i задано профилем
    bool used = false;
  };

  Schema live{}; // что читает плагин (активный профиль уже применён)
  Schema base_{}; // значения секции values (без профиля)
  ProfileSlot profiles_[kMaxProfiles]{};
  int8_t active_ = -1; // -1 = база; иначе индекс слота

  // What: живая схема для чтения/записи плагином (cfg->safe_dist).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  const Schema &Current() const noexcept { return live; }
  // What: живая схема для записи плагином (редактирование значений).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  Schema &Current() noexcept { return live; }

  // What: имя активного профиля ("" = база без профиля).
  // Low-level: чтение поля/слота, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  std::string_view ActiveProfileName() const noexcept {
    if (active_ < 0 ||
        static_cast<size_t>(active_) >= kMaxProfiles ||
        !profiles_[static_cast<size_t>(active_)].used)
      return {};
    const ProfileSlot &s =
        profiles_[static_cast<size_t>(active_)];
    return {s.name, s.name_len};
  }

  // What: число занятых слотов профилей.
  // Low-level: счётчик used, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  uint32_t ProfileCount() const noexcept {
    uint32_t n = 0;
    for (size_t i = 0; i < kMaxProfiles; ++i)
      n += profiles_[i].used ? 1u : 0u;
    return n;
  }

  // What: загрузить реестр из текста settings.json (ошибка = отчёт, не крах).
  // Low-level: ручной парсер + reflect-применение + RenamedFrom-миграция.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  LoadReport Load(std::string_view text) noexcept {
    LoadReport rep{};
    ResetToDefaults();
    if (text.empty()) {
      // Пустой вход = все значения по умолчанию (живая схема перестраивается:
      // иначе в live остались бы значения прошлого файла).
      RebuildLive();
      rep.defaulted = static_cast<uint32_t>(SettingsFieldCount());
      NotifyChanged({});
      return rep;
    }
    detail_settings::Cursor c{text.data(), text.data() + text.size(), 1};
    detail_settings::SkipWs(c);
    if (c.p >= c.end || *c.p != '{') {
      return Fail(rep, JsonError::ExpectedValue, c.line);
    }
    ++c.p;
    uint32_t file_version = 1;
    uint32_t version_line = 0;
    char active_name[kMaxProfileName]{};
    size_t active_len = 0;
    uint32_t active_line = 0;
    for (;;) {
      detail_settings::SkipWs(c);
      if (c.p >= c.end)
        return Fail(rep, JsonError::Truncated, c.line);
      if (*c.p == '}') {
        ++c.p;
        break;
      }
      const uint32_t key_line = c.line;
      char key[48]{};
      size_t key_len = 0;
      const JsonError ke =
          detail_settings::ParseString(c, key, sizeof(key), &key_len);
      if (ke != JsonError::Ok)
        return Fail(rep, ke, key_line);
      detail_settings::SkipWs(c);
      if (c.p >= c.end)
        return Fail(rep, JsonError::Truncated, c.line);
      if (*c.p != ':')
        return Fail(rep, JsonError::ExpectedColon, c.line);
      ++c.p;
      const std::string_view k(key, key_len);
      if (k == std::string_view("version")) {
        const char *b = nullptr, *f = nullptr;
        if (detail_settings::SliceValue(c, b, f) != JsonError::Ok)
          return Fail(rep, JsonError::ExpectedValue, c.line);
        double v = 0;
        if (detail_settings::ParseNumber({b, static_cast<size_t>(f - b)}, v)) {
          file_version = static_cast<uint32_t>(v);
          version_line = key_line;
        } else
          NoteError(rep, JsonError::BadNumber, key_line);
      } else if (k == std::string_view("active_profile")) {
        const char *b = nullptr, *f = nullptr;
        if (detail_settings::SliceValue(c, b, f) != JsonError::Ok)
          return Fail(rep, JsonError::ExpectedValue, c.line);
        detail_settings::Cursor sc{b, f, key_line};
        if (detail_settings::ParseString(sc, active_name,
                                         sizeof(active_name),
                                         &active_len) != JsonError::Ok)
          NoteError(rep, JsonError::BadString, key_line);
        else if (active_len > 0)
          active_line = key_line;
      } else if (k == std::string_view("values")) {
        detail_settings::Entry entries[detail_settings::kMaxEntries]{};
        size_t count = 0, dropped = 0;
        const JsonError e = detail_settings::ParseObjectEntries(
            c, entries, detail_settings::kMaxEntries, count, dropped);
        if (e != JsonError::Ok)
          return Fail(rep, e, c.line);
        ApplyEntries(base_, entries, count, rep, true);
      } else if (k == std::string_view("profiles")) {
        detail_settings::Cursor pc = c;
        detail_settings::SkipWs(pc);
        if (pc.p >= pc.end || *pc.p != '{')
          return Fail(rep, JsonError::ExpectedValue, pc.line);
        c = pc;
        ++c.p;
        for (;;) {
          detail_settings::SkipWs(c);
          if (c.p >= c.end)
            return Fail(rep, JsonError::Truncated, c.line);
          if (*c.p == '}') {
            ++c.p;
            break;
          }
          char pname[kMaxProfileName]{};
          size_t pname_len = 0;
          const uint32_t pline = c.line;
          if (detail_settings::ParseString(c, pname, sizeof(pname),
                                           &pname_len) != JsonError::Ok)
            return Fail(rep, JsonError::ExpectedKey, pline);
          detail_settings::SkipWs(c);
          if (c.p >= c.end || *c.p != ':')
            return Fail(rep, JsonError::ExpectedColon, c.line);
          ++c.p;
          detail_settings::Entry pent[detail_settings::kMaxEntries]{};
          size_t pcount = 0, pdropped = 0;
          const JsonError pe = detail_settings::ParseObjectEntries(
              c, pent, detail_settings::kMaxEntries, pcount, pdropped);
          if (pe != JsonError::Ok)
            return Fail(rep, pe, c.line);
          StoreProfileEntries({pname, pname_len}, pent, pcount, rep);
          detail_settings::SkipWs(c);
          if (c.p >= c.end)
            return Fail(rep, JsonError::Truncated, c.line);
          if (*c.p == ',') {
            ++c.p;
            continue;
          }
          if (*c.p == '}') {
            ++c.p;
            break;
          }
          return Fail(rep, JsonError::Truncated, c.line);
        }
      } else {
        const char *b = nullptr, *f = nullptr;
        if (detail_settings::SliceValue(c, b, f) != JsonError::Ok)
          return Fail(rep, JsonError::ExpectedValue, c.line);
        ++rep.unknown; // будущая секция: пропустить, остальные значения живы
      }
      detail_settings::SkipWs(c);
      if (c.p >= c.end)
        return Fail(rep, JsonError::Truncated, c.line);
      if (*c.p == ',') {
        ++c.p;
        continue;
      }
      if (*c.p == '}') {
        ++c.p;
        break;
      }
      return Fail(rep, JsonError::Truncated, c.line);
    }
    detail_settings::SkipWs(c);
    if (c.p < c.end)
      return Fail(rep, JsonError::TrailingGarbage, c.line);
    // Файл новее схемы: миграции вперёд нет (только RenamedFrom), поэтому
    // неуспешная загрузка откатывается в дефолт через Fail — как любая другая
    // ошибка парсинга, без частично применённых значений.
    if (file_version > SchemaVersion<Schema>())
      return Fail(rep, JsonError::VersionMismatch, version_line);
    if (active_len > 0) {
      if (!SelectProfile({active_name, active_len})) {
        // Висячая ссылка на удалённый вручную профиль: база уже применена,
        // живую схему вернуть в дефолт и отметить строкой active_profile.
        NoteError(rep, JsonError::ExpectedValue, active_line);
        RebuildLive();
      }
    } else {
      RebuildLive();
    }
    // loaded уже включает migrated (ApplyRename считает оба сразу): вычитать
    // migrated второй раз нельзя — миграция занижала бы defaulted, а при
    // loaded + migrated > count счётчик переполнялся в огромный uint32.
    const size_t field_count = SettingsFieldCount();
    rep.defaulted = field_count > rep.loaded
                        ? static_cast<uint32_t>(field_count - rep.loaded)
                        : 0u;
    NotifyChanged({});
    return rep;
  }

  // What: загрузить settings.json из каталога плагина (буфер реестра).
  // Low-level: верб Io_Load + Load выше (вне каталога файл не читается).
  // Cost: одна копия файла (до 4 КБ); нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия файла (до 4 КБ); нет аллокаций.
  // Source: —
  // Since: —
  LoadReport LoadFile() noexcept {
    size_t used = 0;
    const io::IoResult probe =
        io::Load(kSettingsFileName, nullptr, 0, &used);
    if (probe == io::IoResult::NotFound) {
      // Файла нет = все значения по умолчанию (живая схема тоже сбрасывается,
      // иначе в live остались бы значения прошлого файла).
      LoadReport rep{};
      ResetToDefaults();
      RebuildLive();
      rep.defaulted = static_cast<uint32_t>(SettingsFieldCount());
      NotifyChanged({});
      return rep;
    }
    if (probe != io::IoResult::Ok) {
      LoadReport rep{};
      return Fail(rep, JsonError::ExpectedValue, 0);
    }
    if (used >= kSettingsFileCap) {
      LoadReport rep{};
      return Fail(rep, JsonError::TooLarge, 0);
    }
    size_t got = 0;
    if (io::Load(kSettingsFileName, file_, kSettingsFileCap, &got) !=
        io::IoResult::Ok) {
      LoadReport rep{};
      return Fail(rep, JsonError::ExpectedValue, 0);
    }
    return Load({file_, got});
  }

  // What: сохранить реестр в буфер (возврат = полный размер, как snprintf).
  // Low-level: reflect-обход + ручная эмиссия JSON, без вербов хоста.
  // Cost: нет аллокаций; больше cap — усечение, размер всё равно полный.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций; больше cap — усечение, размер всё равно полный.
  // Source: —
  // Since: —
  size_t Save(char *out, size_t cap) noexcept {
    detail_settings::OutCursor w{out, cap ? out + cap : out};
    auto put = [&](std::string_view s) {
      for (size_t i = 0; i < s.size() && w.p < w.end; ++i, ++w.p)
        *w.p = s[i];
    };
    auto put_ch = [&](char ch) {
      if (w.p < w.end)
        *w.p++ = ch;
    };
    size_t need = 0;
    auto need_put = [&](std::string_view s) {
      need += s.size();
      put(s);
    };
    auto need_ch = [&](char ch) {
      ++need;
      put_ch(ch);
    };
    need_put("{\"version\":");
    need += EmitUint(w, static_cast<uint64_t>(SchemaVersion<Schema>()), put);
    need_put(",\"active_profile\":\"");
    need += EmitEscaped(w, ActiveProfileName(), put);
    need_put("\",\"values\":{");
    bool first = true;
    // Секция values — БАЗА, не live: иначе значения активного профиля
    // прикипали бы к базе на диске и переживали удаление профиля.
    // Профили едут своими снимками в секции profiles ниже.
    ::fn::reflect::ForEachField(base_, [&](std::string_view name, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value) {
        if (!first)
          need_ch(',');
        first = false;
        need_ch('"');
        need_put(name);
        need_put("\":");
        need += EmitSetting(w, field, put);
      }
    });
    // Ревью-1 (m_escape): unknown-имена — через EmitEscaped (кавычка/бэкслеш
    // в имени ломали JSON и следующий Load падал в дефолты), запятая — под
    // тем же флагом first (при пустой секции values ведущая запятая давала
    // невалидный JSON).
    for (uint8_t i = 0; i < unknown_count_; ++i) {
      if (!first)
        need_ch(',');
      first = false;
      need_ch('"');
      need += EmitEscaped(
          w, {unknowns_[i].name, unknowns_[i].name_len}, put);
      need_put("\":");
      need_put({unknowns_[i].raw, unknowns_[i].raw_len});
    }
    need_put("},\"profiles\":{");
    bool pfirst = true;
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (!profiles_[i].used)
        continue;
      if (!pfirst)
        need_ch(',');
      pfirst = false;
      need_ch('"');
      // Ревью-1 (m_escape): имя профиля — через EmitEscaped, иначе кавычка
      // или control-символ в имени ломает Save→Load round-trip.
      need += EmitEscaped(w, {profiles_[i].name, profiles_[i].name_len}, put);
      need_put("\":{");
      bool ffirst = true;
      const Schema &snap = profiles_[i].snap;
      ::fn::reflect::ForEachField(
          snap, [&](std::string_view name, const auto &field) {
            using F = std::remove_cvref_t<decltype(field)>;
            if constexpr (IsSetting<F>::value) {
              if (!ffirst)
                need_ch(',');
              ffirst = false;
              need_ch('"');
              need_put(name);
              need_put("\":");
              need += EmitSetting(w, field, put);
            }
          });
      need_ch('}');
    }
    need_put("}}");
    if (cap > 0 && out) {
      // NUL-терминатор поверх счётной записи (need его не включает).
      if (w.p < w.end)
        *w.p = '\0';
      else
        out[cap - 1] = '\0';
    }
    return need;
  }

  // What: сохранить settings.json в каталог плагина.
  // Low-level: виджеты в live, live — в базу (без профиля) или в снимок
  // активного профиля, затем Save выше + верб Io_Write.
  // Cost: одна запись файла; нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна запись файла; нет аллокаций.
  // Source: —
  // Since: —
  bool SaveFile() noexcept {
    SyncFromWidgets();
    if (active_ >= 0 &&
        static_cast<size_t>(active_) < kMaxProfiles &&
        profiles_[static_cast<size_t>(active_)].used) {
      // Правка под профилем пишется в ЕГО снимок, база не трогается.
      ProfileSlot &s = profiles_[static_cast<size_t>(active_)];
      s.snap = live;
      s.present = AllSettingsMask();
      ClearWidgets(s.snap);
    } else {
      base_ = live;
      ClearWidgets(base_);
    }
    const size_t need = Save(file_, kSettingsFileCap);
    if (need + 1 > kSettingsFileCap)
      return false;
    return io::Write(kSettingsFileName, file_, need) == io::IoResult::Ok;
  }

  // What: выбрать активный профиль ("" = база); живая схема перестраивается.
  // Low-level: SelectProfile ниже + bulk-событие подписчикам.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  bool SetActiveProfile(std::string_view name) noexcept {
    if (!SelectProfile(name))
      return false;
    NotifyChanged({});
    return true;
  }

  // What: выбрать активный профиль-герой по enum (cfg.For = чтение, это —
  // выбор); имя слота "hero:<число>".
  // Low-level: StrBuf-имя + SetActiveProfile выше.
  // Cost: O(профили); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(профили); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename E>
    requires std::is_enum_v<E>
  bool SetActiveHero(E id) noexcept {
    // Без TLS (COFF-чистота §3: implicit TLS роняет загрузку .obj):
    // стековый буфер, как в For(E) ниже.
    char buf[16]{};
    const size_t n = HeroProfileNameInto(static_cast<uint32_t>(id), buf,
                                         sizeof(buf));
    return SetActiveProfile({buf, n});
  }

  // What: снять снимок живой схемы в слот профиля (создаёт при отсутствии).
  // Low-level: копия live + маска всех полей; виджеты сбрасываются.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  bool StoreProfile(std::string_view name) noexcept {
    if (name.empty() || name.size() > kMaxProfileName)
      return false;
    SyncFromWidgets();
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (profiles_[i].used &&
          name == std::string_view(profiles_[i].name,
                                   profiles_[i].name_len)) {
        profiles_[i].snap = live;
        profiles_[i].present = AllSettingsMask();
        ClearWidgets(profiles_[i].snap);
        NotifyChanged({});
        return true;
      }
    }
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (!profiles_[i].used) {
        profiles_[i].used = true;
        profiles_[i].name_len = static_cast<uint8_t>(name.size());
        for (size_t k = 0; k < name.size(); ++k)
          profiles_[i].name[k] = name[k];
        profiles_[i].snap = live;
        profiles_[i].present = AllSettingsMask();
        ClearWidgets(profiles_[i].snap);
        NotifyChanged({});
        return true;
      }
    }
    return false;
  }

  // What: снимок схемы с применённым профилем (одноразовое чтение cfg.For).
  // Low-level: копия base_ + поверх снимок профиля по маске present.
  // Cost: O(поля) на стеке вызывающего; нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля) на стеке вызывающего; нет аллокаций.
  // Source: —
  // Since: —
  Schema For(std::string_view name) const noexcept {
    Schema out = base_;
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (profiles_[i].used &&
          name == std::string_view(profiles_[i].name,
                                   profiles_[i].name_len)) {
        CopyMasked(out, profiles_[i].snap, profiles_[i].present);
        break;
      }
    }
    return out;
  }

  // What: снимок схемы для типа героя (cfg.For<heroes::Lion>()).
  // Low-level: HeroT::kHeroId -> For(HeroId) выше; без вербов.
  // Cost: O(поля) на стеке вызывающего; нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля) на стеке вызывающего; нет аллокаций.
  // Source: —
  // Since: —
  template <typename HeroT> Schema For() const noexcept {
    return For(HeroT::kHeroId);
  }

  // What: снимок схемы для героя (cfg.For(HeroId::Lion), имя "hero:<число>").
  // Low-level: StrBuf-имя + For выше.
  // Cost: O(поля) на стеке вызывающего; нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля) на стеке вызывающего; нет аллокаций.
  // Source: —
  // Since: —
  template <typename E>
    requires std::is_enum_v<E>
  Schema For(E id) const noexcept {
    char buf[16]{};
    size_t n = HeroProfileNameInto(static_cast<uint32_t>(id), buf,
                                   sizeof(buf));
    return For({buf, n});
  }

  // What: подтянуть все локальные поля из виджетов меню (перед Save/Store).
  // Low-level: PullFromWidget по полям, без вербов, кроме Menu_Get*.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток; виджеты — игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: любой поток; виджеты — игровой тик.
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void SyncFromWidgets() noexcept {
    ::fn::reflect::ForEachField(live, [](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value)
        field.PullFromWidget();
    });
  }

  // What: построить экран настроек (виджеты по типам полей + подсказки).
  // Low-level: вербы Menu_CreateWidget (0 bool, 1 int, 2 float, 4 hotkey),
  // Menu_SetWidgetMeta (1 tip, 3 visible для Advanced).
  // Cost: по вербу на поле; нет аллокаций.
  // Thread: любой поток (обычно OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — по вербу на поле; нет аллокаций.
  // Source: —
  // Since: —
  void BuildMenu(uint64_t group_id, bool show_advanced = false) noexcept {
    if (!dota::detail::g_Api || !dota::detail::g_Api->Menu_CreateWidget)
      return;
    size_t idx = 0;
    ::fn::reflect::ForEachField(live, [&](std::string_view name, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      const size_t my = idx++;
      if constexpr (IsSetting<F>::value) {
        BuildOne(group_id, name, field, show_advanced);
        // Правка меню — тоже изменение настроек: событие с именем поля.
        if (field.widget_ != 0 &&
            dota::detail::g_Api->Menu_SetWidgetCallback != nullptr &&
            my < kMaxSchemaFields) {
          WidgetRoute &r = routes_[my];
          r.reg = this;
          r.index = static_cast<uint8_t>(my);
          r.name_len = name.size() < sizeof(r.name)
                           ? static_cast<uint8_t>(name.size())
                           : static_cast<uint8_t>(sizeof(r.name));
          for (size_t k = 0; k < r.name_len; ++k)
            r.name[k] = name[k];
          dota::detail::g_Api->Menu_SetWidgetCallback(
              field.widget_, &Registry::WidgetChangedThunk, &r, false);
        }
      }
    });
  }

  // ---- Событие изменений, хоткей профилей, консольная команда (п.3) ----
  //
  // Всё поверх существующих вербов, новых в ABI не требует: событие —
  // подписчики заголовка, хоткей — опрос Input_WasKeyPressed на тике,
  // команда — разбор строки (плагин сам зовёт HandleCommand из своего
  // обработчика консоли/чата).

  // What: подписчик изменений (name = имя поля, "" = bulk: load, профиль,
  // reset, команда). Имя валидно только во время вызова — копировать.
  // Прямые записи в поля (cfg->x.Set) событие не дают: реестр видит свои
  // операции (Load/SetActiveProfile/HandleCommand) и правки меню.
  // Low-level: счётный массив, без вербов хоста.
  // Cost: нет аллокаций; Notify — O(подписчики).
  // Thread: любой поток.
  using ChangeCallback = void (*)(void *ctx, std::string_view name);

  // What: подписаться на изменения (false = нет мест, уже kMaxChangeSubs).
  // Low-level: первый свободный слот, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  bool SubscribeChanges(ChangeCallback cb, void *ctx) noexcept {
    if (cb == nullptr)
      return false;
    for (size_t i = 0; i < kMaxChangeSubs; ++i) {
      if (subs_[i].used && subs_[i].cb == cb && subs_[i].ctx == ctx)
        return true; // пара уже подписана: второй слот не занимаем, иначе
                     // одно событие давало бы два вызова на тот же ctx
                     // (UnsubscribeChanges выше тоже снимает пару целиком).
    }
    for (size_t i = 0; i < kMaxChangeSubs; ++i) {
      if (!subs_[i].used) {
        subs_[i].cb = cb;
        subs_[i].ctx = ctx;
        subs_[i].used = true;
        return true;
      }
    }
    return false;
  }

  // What: отписаться (нет такой пары = no-op).
  // Low-level: сброс слота, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void UnsubscribeChanges(ChangeCallback cb, void *ctx) noexcept {
    for (size_t i = 0; i < kMaxChangeSubs; ++i) {
      if (subs_[i].used && subs_[i].cb == cb && subs_[i].ctx == ctx)
        subs_[i] = ChangeSlot{};
    }
  }

  // What: RAII-отписка (живёт у подписчика, в деструкторе отписывается).
  // Low-level: Subscribe в конструкторе, Unsubscribe в деструкторе.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  struct ChangeGuard {
    ChangeGuard() noexcept = default;
    ChangeGuard(const ChangeGuard &) = delete;
    ChangeGuard &operator=(const ChangeGuard &) = delete;
    ChangeGuard(ChangeGuard &&o) noexcept
        : reg_(o.reg_), cb_(o.cb_), ctx_(o.ctx_) {
      o.reg_ = nullptr;
    }
    ChangeGuard &operator=(ChangeGuard &&o) noexcept {
      if (this != &o) {
        reset();
        reg_ = o.reg_;
        cb_ = o.cb_;
        ctx_ = o.ctx_;
        o.reg_ = nullptr;
      }
      return *this;
    }
    ChangeGuard(Registry *reg, ChangeCallback cb, void *ctx) noexcept
        : reg_(nullptr), cb_(cb), ctx_(ctx) {
      if (reg != nullptr && reg->SubscribeChanges(cb, ctx))
        reg_ = reg;
    }
    ~ChangeGuard() noexcept { reset(); }
    // What: досрочно отписаться (деструктор делает то же самое).
    // Low-level: UnsubscribeChanges выше, без вербов хоста.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: любой поток.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — нет аллокаций, нет блокировок.
    // Source: —
    // Since: —
    void reset() noexcept {
      if (reg_ != nullptr) {
        reg_->UnsubscribeChanges(cb_, ctx_);
        reg_ = nullptr;
      }
    }
    explicit operator bool() const noexcept { return reg_ != nullptr; }

  private:
    Registry *reg_ = nullptr;
    ChangeCallback cb_ = nullptr;
    void *ctx_ = nullptr;
  };

  // What: привязать хоткей циклического переключения профилей (vk 0 = нет).
  // Low-level: запись поля, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void BindProfileHotkey(Hotkey hk) noexcept { profile_hotkey_ = hk; }

  // What: опросить хоткей профилей (на игровом тике): нажат — переключить на
  // следующий занятый слот, прошли все — назад в базу. Возврат: переключено.
  // Low-level: Input_WasKeyPressed + SetActiveProfile выше.
  // Cost: O(профили); нет аллокаций.
  // Thread: игровой тик (фронт нажатия — WasKeyPressed).
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик (фронт нажатия — WasKeyPressed).
  // Price: Cheap — O(профили); нет аллокаций.
  // Source: —
  // Since: —
  bool PollProfileHotkey() noexcept {
    if (profile_hotkey_.vk == 0)
      return false;
    const auto *api = dota::detail::g_Api;
    if (api == nullptr || api->Input_WasKeyPressed == nullptr)
      return false;
    if (!api->Input_WasKeyPressed(
            static_cast<uint32_t>(profile_hotkey_.vk)))
      return false;
    const int8_t cur = active_;
    const size_t from = cur < 0 ? 0 : static_cast<size_t>(cur) + 1;
    for (size_t i = from; i < kMaxProfiles; ++i) {
      if (profiles_[i].used)
        return SetActiveProfile(
            {profiles_[i].name, profiles_[i].name_len});
    }
    if (cur != -1)
      return SetActiveProfile({});
    return false; // профилей нет — переключать нечего
  }

  // What: текстовая команда реестра (плагин зовёт из своего обработчика
  // консоли/чата): "set <поле> <значение>", "profile <имя|base>", "reset",
  // "save", "load". Возврат: команда распознана и применена.
  // Low-level: разбор строки + SetFieldByName/SetActiveProfile/Load/Save,
  // событие — как у прямой операции.
  // Cost: O(поля); нет аллокаций.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций.
  // Source: —
  // Since: —
  bool HandleCommand(std::string_view line) noexcept {
    SyncFromWidgets();
    size_t i = 0;
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t'))
      ++i;
    size_t j = i;
    while (j < line.size() && line[j] != ' ' && line[j] != '\t')
      ++j;
    const std::string_view verb(line.data() + i, j - i);
    std::string_view rest =
        j < line.size() ? line.substr(j) : std::string_view{};
    while (!rest.empty() &&
           (rest.front() == ' ' || rest.front() == '\t'))
      rest.remove_prefix(1);
    while (!rest.empty() &&
           (rest.back() == ' ' || rest.back() == '\t'))
      rest.remove_suffix(1);
    if (verb == std::string_view("set")) {
      size_t k = 0;
      while (k < rest.size() && rest[k] != ' ' && rest[k] != '\t')
        ++k;
      const std::string_view name(rest.data(), k);
      std::string_view raw =
          k < rest.size() ? rest.substr(k) : std::string_view{};
      while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\t'))
        raw.remove_prefix(1);
      while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t'))
        raw.remove_suffix(1);
      if (name.empty() || raw.empty())
        return false;
      return SetFieldByName(name, raw);
    }
    if (verb == std::string_view("profile")) {
      if (rest.empty() || rest == std::string_view("base"))
        return SetActiveProfile({});
      return SetActiveProfile(rest);
    }
    if (verb == std::string_view("reset")) {
      base_ = Schema{};
      RebuildLive();
      NotifyChanged({});
      return true;
    }
    if (verb == std::string_view("save"))
      return SaveFile();
    if (verb == std::string_view("load"))
      return LoadFile().ok;
    return false;
  }

private:
  detail_settings::UnknownSlot unknowns_[detail_settings::kMaxUnknown]{};
  uint8_t unknown_count_ = 0;
  char file_[kSettingsFileCap]{}; // буфер LoadFile/SaveFile
  // Подписчики события изменений (п.3) и маршруты виджет-колбэков меню.
  struct ChangeSlot {
    ChangeCallback cb = nullptr;
    void *ctx = nullptr;
    bool used = false;
  };
  ChangeSlot subs_[kMaxChangeSubs]{};
  struct WidgetRoute {
    Registry *reg = nullptr;
    uint8_t index = 0; // индекс поля в reflect-обходе (включая маркеры)
    char name[48]{};
    uint8_t name_len = 0;
  };
  WidgetRoute routes_[kMaxSchemaFields]{};
  Hotkey profile_hotkey_{}; // хоткей PollProfileHotkey (vk 0 = не привязан)

  // What: разослать событие подписчикам (name валидно только во время вызова).
  // Low-level: прямой обход слотов, без вербов хоста.
  // Cost: O(подписчики); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(подписчики); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void NotifyChanged(std::string_view name) noexcept {
    for (size_t i = 0; i < kMaxChangeSubs; ++i) {
      if (subs_[i].used && subs_[i].cb != nullptr)
        subs_[i].cb(subs_[i].ctx, name);
    }
  }

  // What: thunk виджет-колбэка меню (ctx = маршрут поля).
  // Low-level: каст + OnWidgetChanged, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: игровой тик (колбэк меню).
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик (колбэк меню).
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void WidgetChangedThunk(void *ctx) noexcept {
    const auto *r = static_cast<const WidgetRoute *>(ctx);
    if (r == nullptr || r->reg == nullptr)
      return;
    r->reg->OnWidgetChanged(r->index, {r->name, r->name_len});
  }

  // What: правка в меню: подтянуть поле из виджета и дать точечное событие.
  // Low-level: reflect-обход по индексу + PullFromWidget + NotifyChanged.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: игровой тик (колбэк меню).
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик (колбэк меню).
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void OnWidgetChanged(uint8_t index, std::string_view name) noexcept {
    size_t i = 0;
    ::fn::reflect::ForEachField(live, [&](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      const size_t my = i++;
      if constexpr (IsSetting<F>::value) {
        if (my == index)
          field.PullFromWidget();
      }
    });
    NotifyChanged(name);
  }

  // What: применить "set <поле> <значение>" (точечное событие с именем поля).
  // Low-level: поиск по имени + DecodeInto выше (он же клампит и пушит в
  // виджет через Setting::Set).
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  bool SetFieldByName(std::string_view name, std::string_view raw) noexcept {
    bool done = false;
    bool ok = false;
    ::fn::reflect::ForEachField(live, [&](std::string_view fname, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value) {
        if (!done && fname == name) {
          done = true;
          LoadReport dummy{};
          if (DecodeInto(field, raw, 1, dummy)) {
            ok = true;
            NotifyChanged(fname);
          }
        }
      }
    });
    return ok;
  }

  // What: записать первую ошибку отчёта (повторные считают молча).
  // Low-level: чистое присваивание, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static LoadReport &NoteError(LoadReport &rep, JsonError e,
                               uint32_t line) noexcept {
    rep.ok = false;
    if (rep.error == JsonError::Ok) {
      rep.error = e;
      rep.error_line = line;
    }
    return rep;
  }

  // What: откат реестра в дефолт при ошибке (невалидный файл = значения по
  // умолчанию + строка первой ошибки, а не частично применённый файл и не
  // старые значения живой схемы).
  // Low-level: сброс base_/профилей + RebuildLive, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  LoadReport Fail(LoadReport &rep, JsonError e, uint32_t line) noexcept {
    NoteError(rep, e, line);
    ResetToDefaults();
    RebuildLive();
    rep.loaded = 0;
    rep.migrated = 0;
    rep.unknown = 0;
    rep.defaulted = static_cast<uint32_t>(SettingsFieldCount());
    NotifyChanged({});
    return rep;
  }

  // What: сбросить базу, профили и активный слот в значения по умолчанию.
  // Low-level: присваивание схемы + флаги, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void ResetToDefaults() noexcept {
    base_ = Schema{};
    for (size_t i = 0; i < kMaxProfiles; ++i)
      profiles_[i].used = false;
    active_ = -1;
    unknown_count_ = 0;
  }

  // What: число полей-настроек схемы (без маркеров миграции).
  // Low-level: reflect-обход со счётчиком, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static size_t SettingsFieldCount() noexcept {
    size_t n = 0;
    Schema probe{};
    ::fn::reflect::ForEachField(probe, [&](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value)
        ++n;
    });
    return n;
  }

  // What: битовая маска всех полей-настроек (для снимков профилей).
  // Low-level: reflect-обход с индексом, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static uint64_t AllSettingsMask() noexcept {
    uint64_t mask = 0;
    size_t idx = 0;
    Schema probe{};
    ::fn::reflect::ForEachField(probe, [&](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value)
        mask |= 1ULL << (idx % 64);
      ++idx;
    });
    return mask;
  }

  // What: сбросить привязки виджетов в снимке (снимок — данные, не UI).
  // Low-level: reflect-обход, widget_ = 0, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void ClearWidgets(Schema &s) noexcept {
    ::fn::reflect::ForEachField(s, [](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value)
        field.widget_ = 0;
    });
  }

  // What: copiar поля по маске (применение профиля поверх базы).
  // Low-level: reflect-обход двух схем, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  //
  // Значения копируются, привязки виджетов dst НЕ трогаются: RebuildLive
  // обязан сохранять меню-подписки живой схемы (иначе меню отваливалось
  // от значений). Снимки чистят виджеты сами, явно (StoreProfile и ниже).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void CopyMasked(Schema &dst, const Schema &src,
                         uint64_t mask) noexcept {
    size_t idx = 0;
    ::fn::reflect::ForEachField(dst, [&](std::string_view, auto &d) {
      using F = std::remove_cvref_t<decltype(d)>;
      const size_t my = idx++;
      if constexpr (IsSetting<F>::value) {
        if (mask & (1ULL << (my % 64))) {
          bool done = false;
          size_t j = 0;
          ::fn::reflect::ForEachField(src, [&](std::string_view, const auto &s) {
            using G = std::remove_cvref_t<decltype(s)>;
            const size_t sj = j++;
            if constexpr (std::is_same_v<F, G>) {
              if (sj == my && !done) {
                d.value = s.value;
                done = true;
              }
            }
          });
        }
      }
    });
  }

  // What: перестроить живую схему (база + активный профиль).
  // Low-level: копия + CopyMasked выше, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  //
  // Привязки виджетов живут только в live (base_/снимки их чистят), поэтому
  // голая копия base_ стирала бы меню-подписки и Get/Set переставал ходить
  // в Menu_*. Привязки сохраняются, значения проталкиваются в виджеты.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void RebuildLive() noexcept {
    uint64_t widgets[kMaxSchemaFields]{};
    CollectWidgets(live, widgets);
    live = base_;
    RestoreWidgets(live, widgets);
    if (active_ >= 0 &&
        static_cast<size_t>(active_) < kMaxProfiles &&
        profiles_[static_cast<size_t>(active_)].used) {
      const ProfileSlot &s = profiles_[static_cast<size_t>(active_)];
      CopyMasked(live, s.snap, s.present);
    }
    PushToWidgets(live);
  }

  // What: тихое переключение профиля без события (для Load: событие одно,
  // bulk, в конце загрузки).
  // Low-level: копия base_ + поверх снимок профиля по маске present.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  bool SelectProfile(std::string_view name) noexcept {
    if (name.empty() || name == std::string_view("base")) {
      active_ = -1;
      RebuildLive();
      return true;
    }
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (profiles_[i].used &&
          name == std::string_view(profiles_[i].name,
                                   profiles_[i].name_len)) {
        active_ = static_cast<int8_t>(i);
        RebuildLive();
        return true;
      }
    }
    return false;
  }

  // What: снять привязки виджетов живой схемы в счётный массив.
  // Low-level: reflect-обход, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void CollectWidgets(const Schema &s, uint64_t *out) noexcept {
    size_t n = 0;
    ::fn::reflect::ForEachField(s, [&](std::string_view, const auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value) {
        if (n < kMaxSchemaFields)
          out[n++] = field.widget_;
      }
    });
  }

  // What: вернуть привязки виджетов в живую схему после копии из базы.
  // Low-level: reflect-обход, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void RestoreWidgets(Schema &s, const uint64_t *in) noexcept {
    size_t n = 0;
    ::fn::reflect::ForEachField(s, [&](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value) {
        if (n < kMaxSchemaFields)
          field.widget_ = in[n++];
      }
    });
  }

  // What: протолкнуть текущие значения в построенные виджеты меню.
  // Low-level: Setting::Set (кламп + Menu_Set*), без вербов, кроме Menu_*.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток; виджеты — игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: любой поток; виджеты — игровой тик.
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static void PushToWidgets(Schema &s) noexcept {
    ::fn::reflect::ForEachField(s, [](std::string_view, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if constexpr (IsSetting<F>::value)
        field.Set(field.value);
    });
  }

  // What: декодировать сырое JSON-значение в поле (диапазон = default+ошибка).
  // Low-level: ParseNumber/ParseBool + ClampRaw-валидация, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename T>
  static bool DecodeInto(Setting<T> &s, std::string_view raw, uint32_t line,
                         LoadReport &rep) noexcept {
    using RawT = T;
    if constexpr (std::is_same_v<RawT, bool>) {
      bool b = false;
      if (!detail_settings::ParseBool(raw, b)) {
        NoteError(rep, JsonError::BadLiteral, line);
        return false;
      }
      s.Set(b);
      return true;
    } else if constexpr (std::is_same_v<RawT, int32_t>) {
      double d = 0;
      if (!detail_settings::ParseNumber(raw, d) || d < -2147483648.0 ||
          d > 2147483647.0) {
        NoteError(rep, JsonError::BadNumber, line);
        return false;
      }
      const int32_t v = static_cast<int32_t>(d);
      if (s.has_range && (v < s.min_ || v > s.max_)) {
        NoteError(rep, JsonError::BadNumber, line);
        return false;
      }
      s.Set(v);
      return true;
    } else if constexpr (std::is_same_v<RawT, float> ||
                         std::is_same_v<RawT, Duration> ||
                         std::is_same_v<RawT, Distance>) {
      double d = 0;
      if (!detail_settings::ParseNumber(raw, d) || d < -3.4e38 ||
          d > 3.4e38) {
        NoteError(rep, JsonError::BadNumber, line);
        return false;
      }
      const float f = static_cast<float>(d);
      const RawT v = Setting<RawT>::FromFloat(f);
      if (s.has_range) {
        const float lo = Setting<RawT>::ToFloat(s.min_);
        const float hi = Setting<RawT>::ToFloat(s.max_);
        if (f < lo || f > hi) {
          NoteError(rep, JsonError::BadNumber, line);
          return false;
        }
      }
      s.Set(v);
      return true;
    } else if constexpr (std::is_same_v<RawT, Hotkey>) {
      if (!raw.empty() && raw.front() == '{') {
        detail_settings::Cursor hc{raw.data(), raw.data() + raw.size(), line};
        detail_settings::Entry he[4]{};
        size_t hcount = 0, hdrop = 0;
        if (detail_settings::ParseObjectEntries(hc, he, 4, hcount, hdrop) !=
            JsonError::Ok) {
          NoteError(rep, JsonError::BadNumber, line);
          return false;
        }
        int32_t vk = s.value.vk;
        uint8_t mode = s.value.mode;
        for (size_t i = 0; i < hcount; ++i) {
          const std::string_view hk(he[i].name, he[i].name_len);
          const std::string_view hv(he[i].raw, he[i].raw_len);
          double d = 0;
          if (!detail_settings::ParseNumber(hv, d)) {
            NoteError(rep, JsonError::BadNumber, he[i].line);
            return false;
          }
          if (hk == std::string_view("vk")) {
            // Ревью-1 (m_vk): каст double->int32 без проверки давал UB на
            // `{"vk":1e12}` (в отличие от скалярной ветки выше): вне диапазона
            // — дефолт с ошибкой, как требует QA-1.
            if (d < -2147483648.0 || d > 2147483647.0) {
              NoteError(rep, JsonError::BadNumber, he[i].line);
              return false;
            }
            vk = static_cast<int32_t>(d);
          } else if (hk == std::string_view("mode"))
            mode = static_cast<uint8_t>(d < 0 ? 0 : (d > 1 ? 1 : d));
        }
        s.Set(Hotkey{vk, mode});
        return true;
      }
      double d = 0;
      if (!detail_settings::ParseNumber(raw, d) || d < -2147483648.0 ||
          d > 2147483647.0) {
        NoteError(rep, JsonError::BadNumber, line);
        return false;
      }
      s.Set(Hotkey{static_cast<int32_t>(d), 0});
      return true;
    } else {
      return false;
    }
  }

  // What: применить пары секции к схеме (прямые ключи + RenamedFrom + unknown).
  // Low-level: reflect-обходы по индексу, без вербов хоста.
  // Cost: O(поля x пары); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля x пары); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void ApplyEntries(Schema &dst, detail_settings::Entry *entries, size_t count,
                    LoadReport &rep, bool keep_unknown) noexcept {
    bool used[detail_settings::kMaxEntries]{};
    uint64_t seen = 0;
    // Прямые ключи.
    size_t idx = 0;
    ::fn::reflect::ForEachField(dst, [&](std::string_view name, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      const size_t my = idx++;
      if constexpr (IsSetting<F>::value) {
        for (size_t i = 0; i < count; ++i) {
          if (used[i])
            continue;
          if (name == std::string_view(entries[i].name, entries[i].name_len)) {
            used[i] = true;
            if (DecodeInto(field,
                           {entries[i].raw, entries[i].raw_len},
                           entries[i].line, rep)) {
              seen |= 1ULL << (my % 64);
              ++rep.loaded;
            }
            break;
          }
        }
      }
    });
    // RenamedFrom: старый ключ едет в новое поле, когда нового нет.
    ::fn::reflect::ForEachField(dst, [&](std::string_view, auto &marker) {
      using M = std::remove_cvref_t<decltype(marker)>;
      if constexpr (!IsRenameMarker<M>::value)
        return;
      else
        ApplyRename(dst, M{}, entries, count, used, seen, rep);
    });
    // Остаток — неизвестные скаляры (дословно переживают Save).
    if (keep_unknown) {
      for (size_t i = 0; i < count; ++i) {
        if (used[i])
          continue;
        const size_t rl = entries[i].raw_len;
        if (unknown_count_ >= detail_settings::kMaxUnknown || rl > 95 ||
            entries[i].name_len > 47)
          continue;
        detail_settings::UnknownSlot &u = unknowns_[unknown_count_++];
        u.name_len = entries[i].name_len;
        for (size_t k = 0; k < entries[i].name_len; ++k)
          u.name[k] = entries[i].name[k];
        u.raw_len = static_cast<uint8_t>(rl);
        for (size_t k = 0; k < rl; ++k)
          u.raw[k] = entries[i].raw[k];
        ++rep.unknown;
      }
    } else {
      for (size_t i = 0; i < count; ++i)
        rep.unknown += used[i] ? 0u : 1u;
    }
  }

  // What: один маркер RenamedFrom (старый ключ -> новое поле).
  // Low-level: поиск индексов по именам + DecodeInto, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <FixedString Old, FixedString New>
  void ApplyRename(Schema &dst, RenamedFrom<Old, New>,
                   detail_settings::Entry *entries, size_t count, bool *used,
                   uint64_t &seen, LoadReport &rep) noexcept {
    const std::string_view old_name(Old.value);
    const std::string_view new_name(New.value);
    size_t new_idx = kMaxSchemaFields + 1;
    size_t idx = 0;
    ::fn::reflect::ForEachField(dst, [&](std::string_view name, auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      const size_t my = idx++;
      if constexpr (IsSetting<F>::value) {
        if (name == new_name)
          new_idx = my;
      }
    });
    if (new_idx > kMaxSchemaFields)
      return;
    if (seen & (1ULL << (new_idx % 64)))
      return; // новое имя уже задано напрямую — оно побеждает
    for (size_t i = 0; i < count; ++i) {
      if (used[i])
        continue;
      if (old_name != std::string_view(entries[i].name, entries[i].name_len))
        continue;
      size_t j = 0;
      bool done = false;
      ::fn::reflect::ForEachField(
          dst, [&](std::string_view, auto &field) {
            using F = std::remove_cvref_t<decltype(field)>;
            const size_t my = j++;
            if constexpr (IsSetting<F>::value) {
              if (my == new_idx && !done) {
                if (DecodeInto(field,
                               {entries[i].raw, entries[i].raw_len},
                               entries[i].line, rep)) {
                  used[i] = true;
                  seen |= 1ULL << (my % 64);
                  ++rep.migrated;
                  ++rep.loaded;
                }
                done = true;
              }
            }
          });
      break;
    }
  }

  // What: разобрать слот профиля из его пар (поверх копии базы).
  // Low-level: ApplyEntries без сохранения unknown, без вербов хоста.
  // Cost: O(поля x пары); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля x пары); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void StoreProfileEntries(std::string_view name,
                           detail_settings::Entry *entries, size_t count,
                           LoadReport &rep) noexcept {
    if (name.empty() || name.size() > kMaxProfileName)
      return;
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (profiles_[i].used &&
          name == std::string_view(profiles_[i].name,
                                   profiles_[i].name_len))
        return; // дубль секции — первый побеждает
    }
    for (size_t i = 0; i < kMaxProfiles; ++i) {
      if (profiles_[i].used)
        continue;
      profiles_[i].used = true;
      profiles_[i].name_len = static_cast<uint8_t>(name.size());
      for (size_t k = 0; k < name.size(); ++k)
        profiles_[i].name[k] = name[k];
      profiles_[i].snap = base_;
      ApplyEntries(profiles_[i].snap, entries, count, rep, false);
      profiles_[i].present = ProfilePresentMask(profiles_[i].snap, base_);
      ClearWidgets(profiles_[i].snap);
      return;
    }
  }

  // What: маска полей, где снимок отличается от базы (границы профиля).
  // Low-level: побайтовое сравнение Setting-полей, без вербов хоста.
  // Cost: O(поля); нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поля); нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static uint64_t ProfilePresentMask(const Schema &snap,
                                     const Schema &base) noexcept {
    uint64_t mask = 0;
    size_t idx = 0;
    ::fn::reflect::ForEachField(snap, [&](std::string_view, const auto &s) {
      using F = std::remove_cvref_t<decltype(s)>;
      const size_t my = idx++;
      if constexpr (IsSetting<F>::value) {
        bool same = false;
        size_t j = 0;
        ::fn::reflect::ForEachField(
            base, [&](std::string_view, const auto &b) {
              using G = std::remove_cvref_t<decltype(b)>;
              const size_t bj = j++;
              if constexpr (std::is_same_v<F, G>) {
                if (bj == my)
                  same = FieldSame(s, b);
              }
            });
        if (!same)
          mask |= 1ULL << (my % 64);
      }
    });
    return mask;
  }

  // What: равенство значений двух настроек (для границ профиля).
  // Low-level: сравнение value (Hotkey — по полям), без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename T>
  static bool FieldSame(const Setting<T> &a,
                        const Setting<T> &b) noexcept {
    return a.value == b.value;
  }

  // What: имя слота героя ("hero:<число>") в буфер вызывающего.
  // Low-level: ручная запись, без вербов хоста.
  // Cost: нет аллокаций; 16 байт на стеке вызывающего.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций; 16 байт на стеке вызывающего.
  // Source: —
  // Since: —
  static size_t HeroProfileNameInto(uint32_t id, char *out,
                                    size_t cap) noexcept {
    const char *pre = "hero:";
    size_t n = 0;
    for (size_t i = 0; pre[i] && n < cap; ++i)
      out[n++] = pre[i];
    char rev[12]{};
    size_t rn = 0;
    uint32_t v = id;
    do {
      rev[rn++] = static_cast<char>('0' + (v % 10));
      v /= 10;
    } while (v > 0 && rn < sizeof(rev));
    for (size_t i = 0; i < rn && n < cap; ++i)
      out[n++] = rev[rn - 1 - i];
    return n;
  }

  // HeroProfileName удалён (review раунд 2): static thread_local даёт .obj
  // TLS-секцию, которую отклоняет CoffLoader (§3 Dual-Backend). Имя слота
  // строится HeroProfileNameInto в стековый буфер вызывающего (см.
  // SetActiveHero/For выше).

  // What: эмиссия uint в счётный курсор (возврат = занятые байты need).
  // Low-level: ручной цикл, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename Put>
  static size_t EmitUint(detail_settings::OutCursor &w, uint64_t v,
                         Put &put) noexcept {
    char tmp[24]{};
    size_t n = 0;
    uint64_t x = v;
    do {
      tmp[n++] = static_cast<char>('0' + (x % 10));
      x /= 10;
    } while (x > 0);
    size_t need = 0;
    for (size_t i = 0; i < n; ++i) {
      ++need;
      if (w.p < w.end)
        *w.p++ = tmp[n - 1 - i];
    }
    (void)put;
    return need;
  }

  // What: эмиссия строки с escape (", \, control-символы) в счётный курсор.
  // Low-level: ручной цикл, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename Put>
  static size_t EmitEscaped(detail_settings::OutCursor &w, std::string_view s,
                            Put &put) noexcept {
    size_t need = 0;
    auto raw = [&](char ch) {
      ++need;
      if (w.p < w.end)
        *w.p++ = ch;
    };
    for (size_t i = 0; i < s.size(); ++i) {
      const char ch = s[i];
      const unsigned u = static_cast<unsigned char>(ch);
      // Ревью-1 (m_escape): сырые control-символы/перевод строки в имени
      // ломали Save→Load round-trip (ParseString их отвергает как BadString
      // и реестр падал в дефолты): короткие формы для \n \t \r, остальное
      // <0x20 и DEL — как \u00XX (парсер выше их понимает).
      if (ch == '"' || ch == '\\') {
        raw('\\');
        raw(ch);
      } else if (ch == '\n') {
        raw('\\');
        raw('n');
      } else if (ch == '\t') {
        raw('\\');
        raw('t');
      } else if (ch == '\r') {
        raw('\\');
        raw('r');
      } else if (u < 0x20 || u == 0x7f) {
        raw('\\');
        raw('u');
        raw('0');
        raw('0');
        const unsigned hi = (u >> 4) & 0xf, lo = u & 0xf;
        raw(static_cast<char>(hi < 10 ? '0' + hi : 'A' + (hi - 10)));
        raw(static_cast<char>(lo < 10 ? '0' + lo : 'A' + (lo - 10)));
      } else {
        raw(ch);
      }
    }
    (void)put;
    return need;
  }

  // What: эмиссия float без CRT (6 знаков, нули справа режутся).
  // Low-level: целая/дробь вручную; NaN/inf/вне int64 — как 0.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename Put>
  static size_t EmitFloat(detail_settings::OutCursor &w, float v,
                          Put &put) noexcept {
    size_t need = 0;
    auto emit = [&](std::string_view s) {
      need += s.size();
      put(s);
    };
    // Ревью-1 (M3): гард обязан держать каст ниже в int64: при |v| в
    // [2^63, 1e30) старый гард пропускал, а каст давал UB/мусор и Save
    // ломал валидный JSON вместо обещанной санитизации в 0. 2^63 точно
    // представима во float, сравнение на границе точное.
    if (!(v < 9223372036854775808.0f && v > -9223372036854775808.0f)) {
      emit("0");
      return need;
    }
    if (v < 0.0f) {
      emit("-");
      v = -v;
    }
    const int64_t ip = static_cast<int64_t>(v);
    char tmp[24]{};
    size_t n = 0;
    int64_t x = ip;
    do {
      tmp[n++] = static_cast<char>('0' + (x % 10));
      x /= 10;
    } while (x > 0 && n < sizeof(tmp));
    for (size_t i = 0; i < n; ++i) {
      const char ch = tmp[n - 1 - i];
      ++need;
      if (w.p < w.end)
        *w.p++ = ch;
    }
    float frac = v - static_cast<float>(ip);
    char digits[6]{};
    for (int i = 0; i < 6; ++i) {
      frac *= 10.0f;
      int d = static_cast<int>(frac);
      if (d < 0)
        d = 0;
      if (d > 9)
        d = 9;
      digits[i] = static_cast<char>('0' + d);
      frac -= static_cast<float>(d);
    }
    int last = 5;
    while (last >= 0 && digits[last] == '0')
      --last;
    if (last >= 0) {
      emit(".");
      for (int i = 0; i <= last; ++i) {
        ++need;
        if (w.p < w.end)
          *w.p++ = digits[i];
      }
    }
    return need;
  }

  // What: эмиссия значения настройки в JSON (bool/число/hotkey-объект).
  // Low-level: EmitUint/EmitFloat выше, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  template <typename T, typename Put>
  static size_t EmitSetting(detail_settings::OutCursor &w, const Setting<T> &s,
                            Put &put) noexcept {
    if constexpr (std::is_same_v<T, bool>) {
      const std::string_view v = s.value ? "true" : "false";
      put(v);
      return v.size();
    } else if constexpr (std::is_same_v<T, int32_t>) {
      if (s.value < 0) {
        put("-");
        return 1 + EmitUint(w,
                            static_cast<uint64_t>(-(int64_t)s.value), put);
      }
      return EmitUint(w, static_cast<uint64_t>(s.value), put);
    } else if constexpr (std::is_same_v<T, float> || std::is_same_v<T, Duration> ||
                         std::is_same_v<T, Distance>) {
      return EmitFloat(w, Setting<T>::ToFloat(s.value), put);
    } else if constexpr (std::is_same_v<T, Hotkey>) {
      // "{\"vk\":" = 6 байт, ",\"mode\":" = 8 байт: завышение need пишет в
      // файл NUL и мусор в хвосте, следующий Load уходит в TrailingGarbage.
      put("{\"vk\":");
      size_t need = 6;
      if (s.value.vk < 0) {
        put("-");
        need +=
            1 + EmitUint(w, static_cast<uint64_t>(-(int64_t)s.value.vk), put);
      } else {
        need += EmitUint(w, static_cast<uint64_t>(s.value.vk), put);
      }
      put(",\"mode\":");
      need += 8;
      need += EmitUint(w, static_cast<uint64_t>(s.value.mode), put);
      put("}");
      need += 1;
      return need;
    } else {
      put("0");
      return 1;
    }
  }

  // What: один виджет меню под поле (тип -> kind 0/1/2/4 + tip + visible).
  // Low-level: вербы Menu_CreateWidget/Menu_SetWidgetMeta.
  // Cost: по вербу на поле; нет аллокаций.
  // Thread: любой поток (обычно OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — по вербу на поле; нет аллокаций.
  // Source: —
  // Since: —
  template <typename T>
  static void BuildOne(uint64_t group_id, std::string_view name,
                       Setting<T> &s, bool show_advanced) noexcept {
    auto *api = dota::detail::g_Api;
    if (!api)
      return;
    // Ревью-1 (m_label): подпись виджета — аннотация label (K-14), имя поля —
    // запасной вариант. Метки обязаны быть уникальны в группе (тот же ключ
    // Menu_CreateWidget, что раньше строился из имени).
    const std::string_view disp = s.label.empty() ? name : s.label;
    char full[96]{};
    size_t fn = 0;
    if (!s.group.empty()) {
      for (size_t i = 0; i < s.group.size() && fn + 2 < sizeof(full); ++i)
        full[fn++] = s.group[i];
      if (fn + 2 < sizeof(full)) {
        full[fn++] = ':';
        full[fn++] = ' ';
      }
    }
    for (size_t i = 0; i < disp.size() && fn + 1 < sizeof(full); ++i)
      full[fn++] = disp[i];
    const std::string_view wname(full, fn);
    if constexpr (std::is_same_v<T, bool>) {
      const bool def = s.value;
      s.widget_ = api->Menu_CreateWidget(group_id, 0, wname, &def);
    } else if constexpr (std::is_same_v<T, int32_t>) {
      struct Init {
        int32_t mn, mx, def;
      } init{s.has_range ? s.min_ : -1000000, s.has_range ? s.max_ : 1000000,
             s.value};
      s.widget_ = api->Menu_CreateWidget(group_id, 1, wname, &init);
    } else if constexpr (std::is_same_v<T, float> || std::is_same_v<T, Duration> ||
                         std::is_same_v<T, Distance>) {
      struct Init {
        float mn, mx, def;
      } init{s.has_range ? Setting<T>::ToFloat(s.min_) : -1000000.0f,
             s.has_range ? Setting<T>::ToFloat(s.max_) : 1000000.0f,
             Setting<T>::ToFloat(s.value)};
      s.widget_ = api->Menu_CreateWidget(group_id, 2, wname, &init);
    } else if constexpr (std::is_same_v<T, Hotkey>) {
      struct Init {
        int32_t vk;
        uint8_t mode;
      } init{s.value.vk, s.value.mode};
      s.widget_ = api->Menu_CreateWidget(group_id, 4, wname, &init);
    } else {
      return;
    }
    if (s.widget_ == 0)
      return;
    if (!s.desc.empty() && api->Menu_SetWidgetMeta)
      api->Menu_SetWidgetMeta(s.widget_, 1, s.desc, false);
    if (s.advanced && !show_advanced && api->Menu_SetWidgetMeta)
      api->Menu_SetWidgetMeta(s.widget_, 3, {}, false);
  }
};

} // namespace dota::settings
