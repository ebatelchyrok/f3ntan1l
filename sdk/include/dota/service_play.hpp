#pragma once

// B5-10 (plan v3 §24.29–24.40): catalog helpers for the interface, service
// and modes areas — view hit-test, notification feed, chat rate gate, mode
// support, network timing correction, patch impact, safety gate.
// Companion areas need no new code and stay where they are:
// 24.29 Camera/Panorama/Players::Local().SelectedUnitsInto (engine_io.hpp,
// player_economy.hpp), 24.30 settings::Registry<Schema>/SetActiveHero
// (settings_registry.hpp), 24.33 FlightRecorder/RecRef (reliability.hpp),
// 24.35 squad::Scenario + GameRules::Mode (squad.hpp, query.hpp),
// 24.38 access::* (access.hpp), 24.39 user::KillSwitch/ControlMode +
// Ticket::NoteObserveOnly (user_panel.hpp, ticket.hpp), 24.40 dota::raw
// (raw.hpp, plugins/experimental|unsafe only).
// Strictly read-only: no new ABI verbs, no string domain calls, nothing that
// sends data to other players or fakes input — chat/ping sends stay explicit
// user actions gated by dota::chat::Allow. Thresholds arrive as caller
// arguments. Namespace closers use `};` (tools/api_docs.py tracks depth on
// `;`/`{` lines; see macro_play.hpp).

#include "dota/coff_caps.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/detail/patch_disabled_gen.hpp"
#include "dota/net.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "dota/user_panel.hpp"
#include "fn/manifest.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::view {

// What: видно ли место на экране (§24.29): проекция в экранные координаты и
// проверка попадания в прямоугольник окна с полем margin_px (dp).
// Low-level: Render_WorldToScreen + Render_ScreenSize; без API или верба — false.
// Cost: два верба отрисовки, без аллокаций и блокировок.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — два верба отрисовки, без аллокаций и блокировок.
// Source: —
// Since: —
inline bool OnScreen(Vector world, float margin_px = 0.0f) noexcept {
  const auto *api = detail::g_Api;
  if (!api || !api->Render_WorldToScreen || !api->Render_ScreenSize)
    return false;
  const ScreenPoint sp = api->Render_WorldToScreen(world);
  if (!sp.visible)
    return false;
  const Vec2 scr = api->Render_ScreenSize();
  if (!(scr.x > 0.0f) || !(scr.y > 0.0f))
    return false;
  return sp.pos.x >= -margin_px && sp.pos.y >= -margin_px &&
         sp.pos.x <= scr.x + margin_px && sp.pos.y <= scr.y + margin_px;
}

}; // namespace dota::view

namespace dota::notify {

// Что за уведомление (§24.31): всплывающее, обратный отсчёт, подпись у точки.
enum class Kind : uint8_t { Toast = 0, Countdown = 1, World = 2 };

inline constexpr size_t kNoteTextCap = 96;
inline constexpr size_t kFeedCap = 8;

// Одно уведомление ленты: приоритет (больше — важнее), срок жизни, текст и
// мировой якорь. has_expiry=false — постоянное до вытеснения.
struct Note {
  Kind kind = Kind::Toast;
  uint8_t priority = 1;
  bool has_expiry = false;
  float expires_s = 0.0f;
  float value_s = 0.0f;
  Vector pos{};
  char text[kNoteTextCap]{};
};

// Лента уведомлений: фиксированный массив без аллокаций и общий лимит
// частоты (min_interval_s <= 0 — без лимита).
struct Feed {
  Note items[kFeedCap]{};
  uint8_t count = 0;
  float min_interval_s = 0.0f;
  float last_push_s = 0.0f;
  bool has_pushed = false;
};

namespace detail {

inline void CopyText(char *dst, size_t cap, std::string_view s) noexcept {
  if (!dst || cap == 0)
    return;
  size_t n = s.size();
  if (n >= cap)
    n = cap - 1;
  for (size_t i = 0; i < n; ++i)
    dst[i] = s[i];
  dst[n] = '\0';
}

} // namespace detail

// What: убрать истёкшие уведомления (has_expiry и expires_s <= now_s).
// Low-level: проход по фиксированному массиву, без вербов хоста.
// Cost: O(kFeedCap)=O(8), без аллокаций и блокировок.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
// Source: —
// Since: —
inline void Prune(Feed &f, float now_s) noexcept {
  size_t w = 0;
  for (size_t i = 0; i < f.count && i < kFeedCap; ++i) {
    const Note &it = f.items[i];
    if (it.has_expiry && it.expires_s <= now_s)
      continue;
    if (w != i)
      f.items[w] = it;
    ++w;
  }
  f.count = static_cast<uint8_t>(w);
}

// What: поставить уведомление в ленту с учётом общего лимита частоты и
// приоритета: при полной ленте вытесняется элемент с наименьшим priority,
// равный или меньший приоритет нового — отказ.
// Low-level: Prune + запись в фиксированный массив, без вербов хоста.
// Cost: O(kFeedCap)=O(8), без аллокаций и блокировок.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
// Source: —
// Since: —
inline bool Push(Feed &f, const Note &n, float now_s) noexcept {
  if (f.min_interval_s > 0.0f && f.has_pushed && now_s >= f.last_push_s &&
      (now_s - f.last_push_s) < f.min_interval_s)
    return false;
  Prune(f, now_s);
  size_t slot = f.count;
  if (slot >= kFeedCap) {
    size_t low = 0;
    for (size_t i = 1; i < kFeedCap; ++i)
      if (f.items[i].priority < f.items[low].priority)
        low = i;
    if (n.priority <= f.items[low].priority)
      return false;
    slot = low;
  } else {
    ++f.count;
  }
  f.items[slot] = n;
  f.last_push_s = now_s;
  f.has_pushed = true;
  return true;
}

// What: что показано сейчас — элемент с наибольшим priority среди неистёкших;
// nullptr, если лента пуста или всё истекло.
// Low-level: проход по фиксированному массиву, без вербов хоста.
// Cost: O(kFeedCap)=O(8), без аллокаций и блокировок.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
// Source: —
// Since: —
inline const Note *Current(const Feed &f, float now_s) noexcept {
  const Note *best = nullptr;
  for (size_t i = 0; i < f.count && i < kFeedCap; ++i) {
    const Note &n = f.items[i];
    if (n.has_expiry && n.expires_s <= now_s)
      continue;
    if (best == nullptr || n.priority > best->priority)
      best = &n;
  }
  return best;
}

// What: всплывающее уведомление на show_for секунд (§24.31); show_for <= 0 —
// отказ без изменения ленты.
// Low-level: Note + Push, без вербов хоста.
// Cost: O(kFeedCap), без аллокаций.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap), без аллокаций.
// Source: —
// Since: —
inline bool Toast(Feed &f, float now_s, std::string_view text,
                  Duration show_for, uint8_t priority = 1) noexcept {
  if (!(show_for.seconds > 0.0f))
    return false;
  Note n{};
  n.kind = Kind::Toast;
  n.priority = priority;
  n.has_expiry = true;
  n.expires_s = now_s + show_for.seconds;
  detail::CopyText(n.text, kNoteTextCap, text);
  return Push(f, n, now_s);
}

// What: обратный отсчёт до события: живёт remaining секунд, помнит остаток в
// value_s и мировой якорь pos; remaining <= 0 — отказ.
// Low-level: Note + Push, без вербов хоста.
// Cost: O(kFeedCap), без аллокаций.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap), без аллокаций.
// Source: —
// Since: —
inline bool Countdown(Feed &f, float now_s, std::string_view label,
                      Duration remaining, Vector pos = Vector(),
                      uint8_t priority = 2) noexcept {
  if (!(remaining.seconds > 0.0f))
    return false;
  Note n{};
  n.kind = Kind::Countdown;
  n.priority = priority;
  n.has_expiry = true;
  n.expires_s = now_s + remaining.seconds;
  n.value_s = remaining.seconds;
  n.pos = pos;
  detail::CopyText(n.text, kNoteTextCap, label);
  return Push(f, n, now_s);
}

// What: подпись у мировой точки на show_for секунд; show_for <= 0 — отказ.
// Low-level: Note + Push, без вербов хоста.
// Cost: O(kFeedCap), без аллокаций.
// Thread: any thread; one owner serializes writes.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(kFeedCap), без аллокаций.
// Source: —
// Since: —
inline bool World(Feed &f, float now_s, std::string_view text, Vector pos,
                  Duration show_for, uint8_t priority = 1) noexcept {
  if (!(show_for.seconds > 0.0f))
    return false;
  Note n{};
  n.kind = Kind::World;
  n.priority = priority;
  n.has_expiry = true;
  n.expires_s = now_s + show_for.seconds;
  n.pos = pos;
  detail::CopyText(n.text, kNoteTextCap, text);
  return Push(f, n, now_s);
}

}; // namespace dota::notify

namespace dota::chat {

// Ограничитель частоты повторов одного ключа (§24.32): общий лимит
// уведомлений/пингов, чтобы не засорять чат и экран.
struct RateGate {
  struct Slot {
    uint32_t key = 0;
    float last_s = 0.0f;
    bool used = false;
  };
  static constexpr size_t kCap = 8;
  Slot slots[kCap]{};
};

// What: можно ли снова пинговать/писать ключ key в момент now_s: не чаще
// min_interval_s (<= 0 — без ограничения); ключ ника не хранит.
// Low-level: линейный поиск по 8 слотам, без вербов хоста.
// Cost: O(kCap)=O(8), без аллокаций и блокировок.
// Thread: game thread, обработчик действия пользователя.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(kCap)=O(8), без аллокаций и блокировок.
// Source: —
// Since: —
inline bool Allow(RateGate &g, uint32_t key, float now_s,
                  float min_interval_s) noexcept {
  size_t found = RateGate::kCap;
  size_t free_slot = RateGate::kCap;
  for (size_t i = 0; i < RateGate::kCap; ++i) {
    if (g.slots[i].used && g.slots[i].key == key) {
      found = i;
      break;
    }
    if (!g.slots[i].used && free_slot == RateGate::kCap)
      free_slot = i;
  }
  if (found != RateGate::kCap) {
    RateGate::Slot &s = g.slots[found];
    if (min_interval_s > 0.0f && now_s >= s.last_s &&
        (now_s - s.last_s) < min_interval_s)
      return false;
    s.last_s = now_s;
    return true;
  }
  size_t slot = free_slot;
  if (slot == RateGate::kCap) {
    slot = 0;
    for (size_t i = 1; i < RateGate::kCap; ++i)
      if (g.slots[i].last_s < g.slots[slot].last_s)
        slot = i;
  }
  g.slots[slot].key = key;
  g.slots[slot].last_s = now_s;
  g.slots[slot].used = true;
  return true;
}

// What: очистить ограничитель (новая игра, реплей, возврат в меню).
// Low-level: сброс фиксированного массива, без вербов хоста.
// Cost: ноль.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void Reset(RateGate &g) noexcept { g = RateGate{}; }

}; // namespace dota::chat

namespace dota::net {

// What: тайминг с поправкой на задержку приказа (O-22/§24.36): base +
// OrderLatencyFor(kind) при доверии > 0; без сигнала хоста — base как есть.
// Low-level: OrderLatencyFor (один верб статистики канала), без аллокаций.
// Cost: O(Kinds + Cap^2), без аллокаций.
// Thread: any thread, any tick phase.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — O(Kinds + Cap^2), без аллокаций.
// Source: —
// Since: —
inline Duration WithLatency(Enum::UnitOrder kind, Duration base) noexcept {
  const fn::Estimate<Duration> e = OrderLatencyFor(kind);
  if (!(e.Confidence() > 0.0f))
    return base;
  return Duration{base.seconds + e.Raw().seconds};
}

// What: предупреждать ли о высокой задержке для точной фичи (§24.36):
// оценка есть (доверие > 0) и строго больше порога threshold.
// Low-level: OrderLatencyFor, без вербов сверх него и аллокаций.
// Cost: O(Kinds + Cap^2), без аллокаций.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — O(Kinds + Cap^2), без аллокаций.
// Source: —
// Since: —
inline bool HighLatency(Enum::UnitOrder kind, Duration threshold) noexcept {
  const fn::Estimate<Duration> e = OrderLatencyFor(kind);
  return e.Confidence() > 0.0f && e.Raw().seconds > threshold.seconds;
}

}; // namespace dota::net

namespace dota::modes {

// What: поддерживает ли плагин режим хоста (K-15, §24.34): kModeAny — любой
// известный одиночный бит; иначе бит host_mode обязан входить в plugin_modes.
// Неизвестный/нулевой/мультибитный host_mode — отказ (fail closed).
// Low-level: чистое сравнение битов, без вербов хоста.
// Cost: ноль.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr bool Supports(uint32_t plugin_modes, uint32_t host_mode) noexcept {
  if (host_mode == 0u || (host_mode & (host_mode - 1u)) != 0u ||
      (host_mode & ~::fn::kModeKnownMask) != 0u)
    return false;
  if (plugin_modes == ::fn::kModeAny)
    return true;
  return (plugin_modes & host_mode) != 0u;
}

}; // namespace dota::modes

namespace dota::patch {

// What: сломан ли верб текущим патчем (таблица отключённых вербов
// patch_disabled_gen.hpp).
// Low-level: FindPatchDisabledReason, без вербов хоста.
// Cost: O(kPatchDisabledVerbCount), без аллокаций.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(kPatchDisabledVerbCount), без аллокаций.
// Source: —
// Since: —
inline bool VerbDisabled(const char *verb) noexcept {
  return verb != nullptr && abi::FindPatchDisabledReason(verb) != nullptr;
}

// What: затронут ли плагин патчем (§24.37): хотя бы один из его вербов
// отключён в этой сборке.
// Low-level: VerbDisabled по списку, без вербов хоста.
// Cost: O(count x kPatchDisabledVerbCount), без аллокаций.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(count x kPatchDisabledVerbCount), без аллокаций.
// Source: —
// Since: —
inline bool PluginAffected(const char *const *verbs, size_t count) noexcept {
  if (!verbs)
    return false;
  for (size_t i = 0; i < count; ++i)
    if (VerbDisabled(verbs[i]))
      return true;
  return false;
}

// What: сменилась ли сборка между старым и новым дампом (kPatchDisabledOldBuild
// против kPatchDisabledNewBuild из patch_disabled_gen.hpp).
// Low-level: посимвольное сравнение, без вербов хоста.
// Cost: O(длина строки сборки), без аллокаций.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(длина строки сборки), без аллокаций.
// Source: —
// Since: —
constexpr bool BuildChanged() noexcept {
  const char *a = abi::kPatchDisabledOldBuild;
  const char *b = abi::kPatchDisabledNewBuild;
  if (!a || !b)
    return a != b;
  while (*a != '\0' && *a == *b) {
    ++a;
    ++b;
  }
  return *a != *b;
}

}; // namespace dota::patch

namespace dota::safety {

// What: можно ли плагину сейчас отправлять приказы (§24.39): выключатель
// пользователя не блокирует плагин, плагин не в Observe, режим хоста допускает
// ордера (Match/Test, см. coff::ModeAllowsOrders).
// Low-level: IsBlocked + ModeAllowsOrders, без вербов хоста.
// Cost: ноль.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline bool CanIssueOrders(const user::KillSwitch &ks, uint32_t plugin_id,
                           bool observed, uint32_t host_mode) noexcept {
  return !user::IsBlocked(ks, plugin_id) && !observed &&
         coff::ModeAllowsOrders(host_mode);
}

}; // namespace dota::safety
