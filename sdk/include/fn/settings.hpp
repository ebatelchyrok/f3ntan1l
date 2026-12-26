#pragma once

// fn::settings — словарь настроек плагина (plan_v3 K-14, SAM-179).
//
// Плагин описывает настройки обычной структурой с аннотациями fn::reflect:
// диапазон, шаг, подпись, группа, видимость в простом режиме. Значения —
// fn::Setting<T> (bool/int32_t/float/Duration/Distance/Hotkey).
// Реестр (settings.json, схема, профили, меню, хоткеи, команды) —
// dota::settings::Registry в <dota/settings_registry.hpp>.

#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/fixed_string.hpp"
#include "fn/hash.hpp"
#include "fn/io.hpp"
#include "fn/reflect.hpp"
#include "fn/strbuf.hpp"
#include "fn/units.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>

namespace fn::settings {

// What: допустимый диапазон значения (аннотация Setting).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
template <typename T> struct Range {
  T lo{};
  T hi{};
};

// What: шаг ползунка меню (аннотация Setting).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
template <typename T> struct Step {
  T step{};
};

// What: группа на экране настроек (аннотация Setting, "" = без группы).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Group {
  std::string_view name{};
};

// What: поле скрыто в простом режиме (аннотация Setting).
// Low-level: чистый тег, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Advanced {};

// What: перенос значения со старого имени (маркер-поле схемы, не настройка).
// Low-level: чистый value-тип; Registry сопоставляет Old -> New по именам.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
template <FixedString Old, FixedString New> struct RenamedFrom {};

// What: горячая клавиша (значение Setting: код + режим 0 hold / 1 toggle).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Hotkey {
  int32_t vk = 0;
  uint8_t mode = 0;

  constexpr bool operator==(const Hotkey &) const = default;
};

// What: одна настройка (значение + подпись, диапазон, шаг, группа, режим).
// Low-level: чистый value-тип; живое чтение — через вербы Menu_* при
// построенном виджете (как dota::config), иначе локальное поле.
// Cost: нет аллокаций; виджет читается одним вербом.
// Thread: любой поток; виджет — игровой тик.
template <typename T> struct Setting {
  static_assert(std::is_same_v<T, bool> || std::is_same_v<T, int32_t> ||
                    std::is_same_v<T, float> ||
                    std::is_same_v<T, Duration> ||
                    std::is_same_v<T, Distance> ||
                    std::is_same_v<T, Hotkey>,
                "fn::Setting — bool, int32_t, float, Duration, Distance "
                "или Hotkey (другие типы — отдельными полями схемы)");

  T value{};
  std::string_view label{};
  std::string_view desc{};
  T min_{};
  T max_{};
  T step_{};
  bool has_range = false;
  bool has_step = false;
  std::string_view group{};
  bool advanced = false;
  mutable uint64_t widget_ = 0; // 0 = виджет меню ещё не построен

  constexpr Setting() noexcept = default;
  constexpr Setting(T v, std::string_view label) noexcept
      : value(v), label(label) {}
  // What: собрать Setting из значения, подписи и аннотаций (Range/Step/...).
  // Low-level: чистый fold по Apply, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  template <typename... A>
  constexpr Setting(T v, std::string_view label, A... ann) noexcept
      : value(v), label(label) {
    (Apply(ann), ...);
  }

  // What: применить одну аннотацию (часть fold в конструкторе выше).
  // Low-level: чистое присваивание полей, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  constexpr void Apply(Range<T> r) noexcept {
    min_ = r.lo;
    max_ = r.hi;
    has_range = true;
  }
  // What: применить шаг ползунка (часть fold в конструкторе выше).
  // Low-level: чистое присваивание полей, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  constexpr void Apply(Step<T> s) noexcept {
    step_ = s.step;
    has_step = true;
  }
  // What: применить группу экрана (часть fold в конструкторе выше).
  // Low-level: чистое присваивание полей, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  constexpr void Apply(Group g) noexcept { group = g.name; }
  // What: скрыть поле в простом режиме (часть fold в конструкторе выше).
  // Low-level: чистое присваивание полей, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  constexpr void Apply(Advanced) noexcept { advanced = true; }

  // What: живое значение (виджет меню, когда построен, иначе локальное поле).
  // Low-level: один верб Menu_Get* при построенном виджете.
  // Cost: нет аллокаций; без виджета — чтение поля.
  // Thread: любой поток; виджет — игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: любой поток; виджет — игровой тик.
  // Price: Cheap — нет аллокаций; без виджета — чтение поля.
  // Source: —
  // Since: —
  T Get() const noexcept {
    if (widget_ == 0 || !dota::detail::g_Api)
      return value;
    if constexpr (std::is_same_v<T, bool>) {
      if (dota::detail::g_Api->Menu_GetBool)
        return dota::detail::g_Api->Menu_GetBool(widget_);
    } else if constexpr (std::is_same_v<T, int32_t>) {
      if (dota::detail::g_Api->Menu_GetInt)
        return ClampRaw(dota::detail::g_Api->Menu_GetInt(widget_));
    } else if constexpr (std::is_same_v<T, float> || std::is_same_v<T, Duration> ||
                         std::is_same_v<T, Distance>) {
      if (dota::detail::g_Api->Menu_GetFloat)
        return FromFloat(dota::detail::g_Api->Menu_GetFloat(widget_));
    } else if constexpr (std::is_same_v<T, Hotkey>) {
      // kind=4 хранит клавишу в vk/key_mode, а не в ival: чтение — своими
      // вербами (без них — локальное поле, как до BuildMenu).
      if (dota::detail::g_Api->Menu_GetHotkeyVk &&
          dota::detail::g_Api->Menu_GetHotkeyMode)
        return Hotkey{dota::detail::g_Api->Menu_GetHotkeyVk(widget_),
                      static_cast<uint8_t>(
                          dota::detail::g_Api->Menu_GetHotkeyMode(widget_) != 0
                              ? 1
                              : 0)};
    }
    return value;
  }
  // What: записать значение (в поле и, когда построен, в виджет меню).
  // Low-level: один верб Menu_Set* при построенном виджете.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток; виджет — игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: любой поток; виджет — игровой тик.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void Set(T v) noexcept {
    value = ClampRaw(v);
    if (widget_ == 0 || !dota::detail::g_Api)
      return;
    if constexpr (std::is_same_v<T, bool>) {
      if (dota::detail::g_Api->Menu_SetBool)
        dota::detail::g_Api->Menu_SetBool(widget_, value);
    } else if constexpr (std::is_same_v<T, int32_t>) {
      if (dota::detail::g_Api->Menu_SetInt)
        dota::detail::g_Api->Menu_SetInt(widget_, value);
    } else if constexpr (std::is_same_v<T, float> || std::is_same_v<T, Duration> ||
                         std::is_same_v<T, Distance>) {
      if (dota::detail::g_Api->Menu_SetFloat)
        dota::detail::g_Api->Menu_SetFloat(widget_, ToFloat(value));
    } else if constexpr (std::is_same_v<T, Hotkey>) {
      if (dota::detail::g_Api->Menu_SetHotkey)
        dota::detail::g_Api->Menu_SetHotkey(widget_, value.vk, value.mode);
    }
  }
  constexpr operator T() const noexcept { return Get(); }

  // What: подтянуть локальное поле из виджета (перед Save без чтения Get).
  // Low-level: один верб Menu_Get* при построенном виджете.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток; виджет — игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: любой поток; виджет — игровой тик.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  void PullFromWidget() noexcept { value = ClampRaw(Get()); }

  // What: привести значение к диапазону и шагу (no-op без Range/Step).
  // Low-level: чистое сравнение + квантование, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  constexpr T ClampRaw(T v) const noexcept {
    // Ревью-1 (m_step): шаг ползунка K-14 — не мёртвая аннотация: значение
    // квантуется от базы (min при Range, иначе 0), чтобы программные Set и
    // слайдер меню давали одни и те же позиции. Без Step — только кламп.
    if constexpr (std::is_same_v<T, Hotkey> || std::is_same_v<T, bool>) {
      return v;
    } else if constexpr (std::is_same_v<T, int32_t>) {
      if (has_step && step_ > 0) {
        const int64_t base = has_range ? static_cast<int64_t>(min_) : 0;
        const int64_t q =
            static_cast<int64_t>(v) - base; // int64: края int32 безопасны
        const int64_t st = static_cast<int64_t>(step_);
        const int64_t n = q >= 0 ? (q + st / 2) / st : (q - st / 2) / st;
        const int64_t s = base + n * st;
        v = s < -2147483648LL ? -2147483647 - 1
                              : (s > 2147483647LL ? 2147483647
                                                  : static_cast<T>(s));
      }
      if (!has_range)
        return v;
      return v < min_ ? min_ : (v > max_ ? max_ : v);
    } else {
      float x = ToFloat(v);
      if (has_step && ToFloat(step_) > 0.0f) {
        const float base = has_range ? ToFloat(min_) : 0.0f;
        const float t = (x - base) / ToFloat(step_);
        // Каст float->long за пределами ±1e6 — UB: там шаг неразличим во
        // float, квантование пропускаем (значение держит кламп ниже).
        if (t > -1000000.0f && t < 1000000.0f) {
          const long n = static_cast<long>(t + (t >= 0 ? 0.5f : -0.5f));
          x = base + static_cast<float>(n) * ToFloat(step_);
        }
      }
      if (!has_range)
        return FromFloat(x);
      const float lo = ToFloat(min_), hi = ToFloat(max_);
      return FromFloat(x < lo ? lo : (x > hi ? hi : x));
    }
  }

  // What: значение во float для виджета-слайдера.
  // Low-level: чистое чтение поля (.Raw для единиц), без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static constexpr float ToFloat(T v) noexcept {
    if constexpr (std::is_same_v<T, float>) {
      return v;
    } else if constexpr (std::is_same_v<T, int32_t>) {
      return static_cast<float>(v);
    } else if constexpr (std::is_same_v<T, Duration> || std::is_same_v<T, Distance>) {
      return v.Raw();
    } else {
      return 0.0f; // bool/Hotkey слайдером не строятся (см. BuildMenu)
    }
  }

  // What: float виджета обратно в единицу.
  // Low-level: чистый explicit-конструктор, без вербов хоста.
  // Cost: нет аллокаций, нет блокировок.
  // Thread: любой поток, любая фаза тика.
  // Unit: —
  // Thread level: Any
  // Phase: любой поток, любая фаза тика.
  // Price: Cheap — нет аллокаций, нет блокировок.
  // Source: —
  // Since: —
  static constexpr T FromFloat(float f) noexcept {
    if constexpr (std::is_same_v<T, float>) {
      return f;
    } else if constexpr (std::is_same_v<T, int32_t>) {
      return static_cast<int32_t>(f);
    } else if constexpr (std::is_same_v<T, Duration>) {
      return Duration{f};
    } else if constexpr (std::is_same_v<T, Distance>) {
      return Distance{f};
    } else {
      return T{};
    }
  }
};

// What: поле — настройка (а не маркер миграции или подпись).
// Low-level: чистый типаж, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
template <typename T> struct IsSetting : std::false_type {};
template <typename T> struct IsSetting<Setting<T>> : std::true_type {};

// What: поле — маркер RenamedFrom (пропускается обходчиком схемы).
// Low-level: чистый типаж, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
template <typename T> struct IsRenameMarker : std::false_type {};
template <FixedString Old, FixedString New>
struct IsRenameMarker<RenamedFrom<Old, New>> : std::true_type {};

// ---- Реестр — в dota::settings (K-14) ----
// JSON-парсер, LoadReport, профили, меню, хоткеи и команды живут в
// <dota/settings_registry.hpp> как dota::settings::Registry: это доменная
// логика над словарём ниже, а не микро-STL. Здесь — только словарь:
// аннотации, fn::Setting<T> и типажи схемы.

} // namespace fn::settings
