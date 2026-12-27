#pragma once

// dota/access.hpp — доступность интерфейса (plan_v3 U-25, §24.38,
// задача SAM-223).
//
// Размер шрифта, контраст, режимы для дальтоников, управление без мыши,
// подсказки для читалки. Чистая модель без вербов хоста: настройки хранит
// хост, этот заголовок даёт clamp/проверку/пересчёт цветов и порядок фокуса.
// Тексты подсказок — ключи `a11y.*` из locale/*.json через locale::Resolve.
// Всё header-only и CRT-free: ни одного верба хоста, ни одной аллокации,
// ноль макросов. Новых ABI-вербов нет.

#include "dota/locale.hpp"
#include "dota/types.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::access {

// ==================== Режимы для дальтоников (U-25, §24.38) ====================

// What: какой цветовой дефицит компенсировать (настройка пользователя).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class ColorBlind : uint8_t { None = 0, Deuteranopia = 1, Protanopia = 2, Tritanopia = 3 };

// What: ключ локализации имени режима (строка настроек из locale/*.json).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view ColorBlindKey(ColorBlind m) noexcept {
  switch (m) {
  case ColorBlind::None:
    return "a11y.mode.none";
  case ColorBlind::Deuteranopia:
    return "a11y.mode.deuteranopia";
  case ColorBlind::Protanopia:
    return "a11y.mode.protanopia";
  case ColorBlind::Tritanopia:
    return "a11y.mode.tritanopia";
  }
  return "a11y.mode.none";
}

// ==================== Настройки (U-25) ====================

// What: настройки доступности пользователя (§24.38): масштаб шрифта,
// высокая контрастность, режим дальтонизма, подсказки читалки,
// управление только с клавиатуры.
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток; пишет хост, читает UI.
struct AccessSettings {
  float font_scale = 1.0f;      // множитель кегля, ClampFontScale держит [1,2]
  bool high_contrast = false;   // чёрно-белые оси вместо полутонов
  ColorBlind color_blind = ColorBlind::None;
  bool screen_reader = false;   // озвучивать HintText-подсказки
  bool keyboard_only = false;   // управление без мыши: фокус всегда видим
};

// What: зажать масштаб шрифта в [1.0, 2.0] (1.0 обычный, 1.25 крупный,
// 1.5+ экстра). Вне диапазона — clamp, не ошибка.
// Low-level: два сравнения, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr float ClampFontScale(float v) noexcept {
  if (v < 1.0f)
    return 1.0f;
  if (v > 2.0f)
    return 2.0f;
  return v;
}

// What: кегль в пикселях из базового и настроек (базовый уже в dp-токенах).
// Low-level: умножение на clamp-нутый масштаб, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr float FontSizePx(float base_px, const AccessSettings &s) noexcept {
  return base_px * ClampFontScale(s.font_scale);
}

// ==================== Контраст (U-25, §24.38) ====================

// What: линеаризованная яркость канала sRGB (таблица 16 точек + lerp).
// Точный pow — CRT и вне белого списка COFF, поэтому аппроксимация:
// shortcut: ошибка <1% яркости; апгрейд — хост-верб с точным pow.
// Low-level: табличный поиск, без вербов хоста и CRT.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline float LinearChannel(uint8_t c) noexcept {
  // Точный sRGB EOTF^-1 в точках i/16 (linear(0.5)=0.2140 и т.д.).
  static constexpr float kTable[17] = {
      0.0000f, 0.0052f, 0.0144f, 0.0294f, 0.0510f, 0.0796f, 0.1160f, 0.1607f,
      0.2140f, 0.2765f, 0.3486f, 0.4303f, 0.5228f, 0.6255f, 0.7388f, 0.8637f,
      1.0000f};
  const float x = static_cast<float>(c) / 255.0f * 16.0f;
  int i = static_cast<int>(x);
  if (i < 0)
    i = 0;
  if (i > 15)
    i = 15;
  const float t = x - static_cast<float>(i);
  return kTable[i] + (kTable[i + 1] - kTable[i]) * t;
}

// What: коэффициент контраста пары цветов по WCAG (L+0.05)/(L+0.05).
// Low-level: LinearChannel обоих цветов, без вербов хоста и CRT.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline float ContrastRatio(Color fg, Color bg) noexcept {
  const float lum_fg = 0.2126f * LinearChannel(fg.r) +
                       0.7152f * LinearChannel(fg.g) +
                       0.0722f * LinearChannel(fg.b);
  const float lum_bg = 0.2126f * LinearChannel(bg.r) +
                       0.7152f * LinearChannel(bg.g) +
                       0.0722f * LinearChannel(bg.b);
  const float hi = lum_fg > lum_bg ? lum_fg : lum_bg;
  const float lo = lum_fg > lum_bg ? lum_bg : lum_fg;
  return (hi + 0.05f) / (lo + 0.05f);
}

// What: проходит ли пара проверку контраста (каждый оверлей, §24.38):
// обычный текст 4.5, крупный (шрифт 1.25+) 3.0.
// Low-level: ContrastRatio + порог, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline bool MeetsContrast(Color fg, Color bg, bool large_text) noexcept {
  return ContrastRatio(fg, bg) >= (large_text ? 3.0f : 4.5f);
}

// What: подтянуть цвет текста к проходящему: чёрный или белый — какой даёт
// больший контраст с фоном (high_contrast делает то же принудительно).
// Low-level: два ContrastRatio, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline Color EnsureContrast(Color fg, Color bg, bool large_text) noexcept {
  if (MeetsContrast(fg, bg, large_text))
    return fg;
  const Color black{0, 0, 0, 255};
  const Color white{255, 255, 255, 255};
  return ContrastRatio(black, bg) >= ContrastRatio(white, bg) ? black : white;
}

// What: пересчёт цвета под дефицит (палитра Okabe–Ito: красно-зелёную пару
// видно как рыжий/сине-зелёный, сине-жёлтую — как синий/жёлтый).
// Доминанта канала — разница >64; альфу не трогаем.
// Low-level: сравнения каналов, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
constexpr Color RemapForColorBlind(Color c, ColorBlind m) noexcept {
  if (m == ColorBlind::None)
    return c;
  const bool redish = c.r > c.g + 64 && c.r > c.b + 64;
  const bool greenish = c.g > c.r + 64 && c.g > c.b + 64;
  const bool blueish = c.b > c.r + 64 && c.b > c.g + 64;
  const bool yellowish = c.r > 128 && c.g > 128 && c.b < 96;
  switch (m) {
  case ColorBlind::None:
    return c;
  case ColorBlind::Deuteranopia:
  case ColorBlind::Protanopia:
    if (redish)
      return {213, 94, 0, c.a}; // рыжий вместо красного
    if (greenish)
      return {0, 158, 115, c.a}; // сине-зелёный вместо зелёного
    return c;
  case ColorBlind::Tritanopia:
    if (blueish)
      return {0, 114, 178, c.a}; // синий вместо фиолетово-синего
    if (yellowish)
      return {240, 228, 66, c.a}; // жёлтый вместо жёлто-зелёного
    return c;
  }
  return c;
}

// ==================== Управление без мыши (U-25) ====================

// What: следующий индекс фокуса в кольце из count элементов (Tab/Shift+Tab):
// шаг +1/-1 с заворотом; пустое кольцо — 0.
// Low-level: целочисленная арифметика, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
constexpr uint32_t AdvanceFocus(uint32_t current, uint32_t count,
                               int step) noexcept {
  if (count == 0)
    return 0;
  const int64_t n = static_cast<int64_t>(count);
  int64_t next = (static_cast<int64_t>(current) + step) % n;
  if (next < 0)
    next += n;
  return static_cast<uint32_t>(next);
}

// ==================== Подсказки для читалки (U-25) ====================

// What: ключ подсказки фокуса панели (озвучить при keyboard_only/screen_reader).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view HintFocusKey() noexcept {
  return "a11y.hint.focus";
}

// What: ключ подсказки таймера (звуковой сигнал вместо визуального, §24.38).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view HintTimerKey() noexcept {
  return "a11y.hint.timer";
}

// What: ключ подсказки строки конфликта («кто кого перебил», U-19).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view HintConflictKey() noexcept {
  return "a11y.hint.conflict";
}

// What: текст подсказки для читалки: ключ a11y.* через таблицы перевода
// с падением в запасной язык (Resolve). Хост озвучивает при screen_reader.
// Low-level: locale::Resolve, без вербов хоста.
// Cost: O(N), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(N), без аллокаций.
// Source: —
// Since: —
inline locale::Resolved HintText(std::string_view key, const locale::Entry *table,
                                size_t n, const locale::Entry *fallback_table,
                                size_t fallback_n) noexcept {
  return locale::Resolve(key, table, n, fallback_table, fallback_n);
}

} // namespace dota::access
