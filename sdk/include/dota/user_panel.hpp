#pragma once

// dota/user_panel.hpp — пользовательский слой В4-5 (plan_v3 U-16…U-23,
// задача SAM-218).
//
// Чистая модель данных для карточки прав, панели «что делают плагины»,
// конфликтов, режима Observe, kill switch, безопасного сбоя, обновлений и
// отчёта о проблеме. Источники поведения уже есть и здесь не дублируются:
// права — fn::caps + dota::coff (ValidateManifestCaps/CheckManifest),
// арбитраж — order_pipe::Arbitrate + Conflict, наблюдение —
// Ticket::NoteObserveOnly, настройки — схема dota/forms.hpp (B2-13).
// Этот заголовок только складывает их в витрину для UI: тексты, вердикты,
// JSON панели, выключатели, сборка отчёта.
//
// Всё header-only и CRT-free: ни одного верба хоста, ни одной аллокации,
// ноль макросов, только dota::/fn:: типы. Новых ABI-вербов нет, версия
// таблицы не бампится. Тексты идут через ключи локализации (B4-7, U-24);
// RU/EN-строки ниже — встроенный fallback без сети (телеметрия и отправка
// отчёта всегда только с явного согласия, U-26).

#include "dota/detail/bridge_def.hpp"
#include "dota/locale.hpp"
#include "dota/order_pipeline.hpp"
#include "fn/fault.hpp"
#include "fn/manifest.hpp"
#include "fn/result.hpp"
#include "fn/strbuf.hpp"

#include <cstdint>
#include <string_view>

namespace dota::user {

// ==================== Локализация (U-24, B4-7) ====================

// What: язык встроенного fallback-текста (без сети, U-26).
// Канон — dota::locale::Lang, здесь алиас для совместимости.
// Low-level: алиас типа, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
using Lang = locale::Lang;

// What: nullptr-безопасная строка для прямой вставки в StrBuf
// (конструирование string_view из nullptr — UB, прячем за хелпером).
// Low-level: тернарник, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view SafeStr(const char *s) noexcept {
  return s != nullptr ? std::string_view(s) : std::string_view("?");
}

// What: JSON-строка с экранированием: имя из манифеста может содержать
// кавычку, неэкранированная вставка ломает JSON или подделывает поля.
// Low-level: посимвольный проход, без вербов хоста.
// Cost: O(байты), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(байты), без аллокаций.
// Source: —
// Since: —
template <size_t N>
void AppendJsonStr(::fn::StrBuf<N> &out, std::string_view v) noexcept {
  static constexpr char kHex[] = "0123456789abcdef";
  out.Append("\"");
  for (const char ch : v) {
    const unsigned u = static_cast<unsigned char>(ch);
    switch (ch) {
    case '"':
      out.Append("\\\"");
      break;
    case '\\':
      out.Append("\\\\");
      break;
    case '\n':
      out.Append("\\n");
      break;
    case '\r':
      out.Append("\\r");
      break;
    case '\t':
      out.Append("\\t");
      break;
    default:
      if (u < 0x20) {
        const char esc[6] = {'\\', 'u', '0', '0', kHex[(u >> 4) & 0xFu],
                             kHex[u & 0xFu]};
        out.Append(std::string_view(esc, 6));
      } else {
        out.Append(std::string_view(&ch, 1));
      }
      break;
    }
  }
  out.Append("\"");
}

// What: ключ локализации одного права для файлов перевода пакета (U-24).
// Low-level: чистый switch по биту права, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view CapKey(uint64_t cap) noexcept {
  switch (cap) {
  case ::fn::caps::kCapOrders:
    return "user.cap.orders";
  case ::fn::caps::kCapUserOrders:
    return "user.cap.user_orders";
  case ::fn::caps::kCapIntercept:
    return "user.cap.intercept";
  case ::fn::caps::kCapOverride:
    return "user.cap.override";
  case ::fn::caps::kCapDraw:
    return "user.cap.draw";
  case ::fn::caps::kCapFiles:
    return "user.cap.files";
  case ::fn::caps::kCapServices:
    return "user.cap.services";
  case ::fn::caps::kCapNet:
    return "user.cap.net";
  case ::fn::caps::kCapRaw:
    return "user.cap.raw";
  default:
    break;
  }
  return "user.cap.unknown";
}

// What: что право значит простыми словами (карточка U-16, kCapOrders:
// «может отдавать приказы вашему герою»).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view CapText(uint64_t cap, Lang lang) noexcept {
  const bool ru = (lang == Lang::Ru);
  switch (cap) {
  case ::fn::caps::kCapOrders:
    return ru ? "может отдавать приказы вашему герою"
              : "can issue orders to your hero";
  case ::fn::caps::kCapUserOrders:
    return ru ? "видит и меняет ваши собственные приказы"
              : "can see and change your own orders";
  case ::fn::caps::kCapIntercept:
    return ru ? "перехватывает события и чужие приказы"
              : "intercepts events and others' orders";
  case ::fn::caps::kCapOverride:
    return ru ? "перебивает действия других плагинов"
              : "can override other plugins' actions";
  case ::fn::caps::kCapDraw:
    return ru ? "рисует поверх игры" : "draws an overlay";
  case ::fn::caps::kCapFiles:
    return ru ? "хранит свои файлы" : "stores its own files";
  case ::fn::caps::kCapServices:
    return ru ? "предоставляет сервисы другим плагинам"
              : "provides services to other plugins";
  case ::fn::caps::kCapNet:
    return ru ? "ходит в сеть" : "accesses the network";
  case ::fn::caps::kCapRaw:
    return ru ? "прямой доступ к памяти игры (эксперт)"
              : "direct game memory access (expert)";
  default:
    break;
  }
  return ru ? "неизвестное право" : "unknown capability";
}

// Все права пользователя одним списком (порядок карточки стабилен).
inline constexpr uint64_t kUserCaps[9] = {
    ::fn::caps::kCapOrders,     ::fn::caps::kCapUserOrders,
    ::fn::caps::kCapIntercept,  ::fn::caps::kCapOverride,
    ::fn::caps::kCapDraw,       ::fn::caps::kCapFiles,
    ::fn::caps::kCapServices,   ::fn::caps::kCapNet,
    ::fn::caps::kCapRaw,
};

// ==================== Доверие к пакету (K-18) ====================

// What: уровень доверия к пакету (plan_v3 K-18).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class TrustLevel : uint8_t { Ours = 0, KnownAuthor = 1, Unknown = 2 };

// What: ключ локализации уровня доверия.
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view TrustKey(TrustLevel t) noexcept {
  switch (t) {
  case TrustLevel::Ours:
    return "user.trust.ours";
  case TrustLevel::KnownAuthor:
    return "user.trust.known";
  case TrustLevel::Unknown:
    return "user.trust.unknown";
  }
  return "user.trust.unknown";
}

// What: уровень доверия простыми словами (подпись/хеш, K-18).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view TrustText(TrustLevel t, Lang lang) noexcept {
  const bool ru = (lang == Lang::Ru);
  switch (t) {
  case TrustLevel::Ours:
    return ru ? "Наш: подписан ключом проекта"
              : "Ours: signed with the project key";
  case TrustLevel::KnownAuthor:
    return ru ? "Известный автор: подпись принята вами"
              : "Known author: signature accepted by you";
  case TrustLevel::Unknown:
    return ru ? "Неизвестный: только хеш, установка по явному согласию"
              : "Unknown: hash only, installs on explicit consent";
  }
  return ru ? "Неизвестный" : "Unknown";
}

// ==================== Карточка прав (U-16) ====================

// What: одна строка карточки: право, обязательно ли, выдано ли.
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct CapRow {
  uint64_t cap = 0;
  bool required = false; // в caps_required (иначе не показывается)
  bool optional = false; // в caps_optional: отказ = сокращённый режим
  bool granted = false;  // пользователь выдал
};

// What: строка карточки для одного бита права.
// Low-level: битовые маски манифеста, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr CapRow RowFor(uint64_t cap, uint64_t required, uint64_t optional,
                        uint64_t granted) noexcept {
  CapRow r{};
  r.cap = cap;
  r.required = (required & cap) != 0;
  r.optional = (optional & cap) != 0;
  r.granted = (granted & cap) != 0;
  return r;
}

// What: вердикт карточки: грузить ли плагин и в каком режиме.
// Low-level: битовые маски, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct CardVerdict {
  bool loads = false;      // хоть как-то работает
  bool reduced = false;    // сокращённый режим (отказ в optional)
  uint64_t missing = 0;    // первый невыданный обязательный бит (0 = нет)
  const char *why = "";    // статическая причина (никогда null)
};

// What: решение по карточке (U-16): отказ в необязательном праве —
// сокращённый режим, отказ в обязательном — плагин не грузится с понятным
// текстом. Инвариант optional ⊆ required держит CheckManifest.
// Low-level: битовые маски, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr CardVerdict DecideCard(uint64_t required, uint64_t optional,
                                 uint64_t granted) noexcept {
  CardVerdict v{};
  const uint64_t must = required & ~optional;
  const uint64_t denied_must = must & ~granted;
  if (denied_must != 0) {
    v.loads = false;
    v.reduced = false;
    // Первый (младший) невыданный обязательный бит — для текста отказа.
    for (int i = 0; i < 64; ++i) {
      if ((denied_must & (1ULL << i)) != 0) {
        v.missing = 1ULL << i;
        break;
      }
    }
    v.why = "required capability denied, plugin refuses to load";
    return v;
  }
  v.loads = true;
  v.reduced = (optional & ~granted) != 0;
  v.why = v.reduced ? "optional capability denied, reduced mode"
                    : "all capabilities granted";
  return v;
}

// ==================== Совместимость (U-16, V-17) ====================

// What: вердикт совместимости: версия хоста против версии плагина.
// Low-level: сравнение мажоров ABI, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Compat {
  bool host_ok = false;
  const char *why = ""; // статическая причина (никогда null)
};

// What: совместимость плагина с хостом (V-17: считается автоматически,
// не со слов автора). Чужой мажор — отказ с командой миграции; погрупповой
// гейт по abi_requires остаётся в загрузчике (DecideTableLoad).
// Low-level: AbiMajor обеих версий, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr Compat CheckCompat(uint32_t host_version,
                             uint32_t plugin_version) noexcept {
  Compat c{};
  if (dota::abi::AbiMajor(plugin_version) !=
      dota::abi::AbiMajor(host_version)) {
    c.host_ok = false;
    c.why = "ABI major mismatch, run f3n migrate";
    return c;
  }
  c.host_ok = true;
  c.why = "same ABI major";
  return c;
}

// What: совместимость с учётом манифеста abi_requires: тот же мажор, но
// группа новее хоста (например "Net>=29.1") — host_ok=false, как у
// загрузчика (DecideTableLoad); пустое поле — legacy, грузится тот же мажор.
// Low-level: CheckRequires по индекс-группе ABI, без вербов хоста.
// Cost: разбор короткой строки, без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — разбор короткой строки, без аллокаций.
// Source: —
// Since: —
inline Compat CheckCompat(uint32_t host_version, uint32_t plugin_version,
                          std::string_view abi_requires) noexcept {
  Compat c = CheckCompat(host_version, plugin_version);
  if (!c.host_ok)
    return c;
  if (dota::abi::AbiTrim(abi_requires).empty())
    return c;
  const dota::abi::RequiresVerdict r =
      dota::abi::CheckRequires(dota::abi::kAbiGroupIndex(), abi_requires);
  if (r.malformed || r.decision != dota::abi::LoadDecision::kLoad) {
    c.host_ok = false;
    c.why = "ABI group too new for host, update host";
    return c;
  }
  return c;
}

// ==================== Панель «что делают плагины» (U-18) ====================

// What: состояние плагина для панели и `f3n ps`.
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class PluginState : uint8_t {
  Running = 0,
  Suspended = 1, // вне своих режимов (DotaPluginModes)
  Observed = 2,  // режим «только смотреть» (M-20)
  Off = 3,       // выключен пользователем / kill switch
  Failed = 4,    // лестница восстановления (безопасный сбой U-20)
};

// What: ключ локализации состояния плагина (U-24).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view StateKey(PluginState s) noexcept {
  switch (s) {
  case PluginState::Running:
    return "user.state.running";
  case PluginState::Suspended:
    return "user.state.suspended";
  case PluginState::Observed:
    return "user.state.observed";
  case PluginState::Off:
    return "user.state.off";
  case PluginState::Failed:
    return "user.state.failed";
  }
  return "user.state.running";
}

// What: короткое имя состояния для JSON панели (рядом с флагом observe).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view StateName(PluginState s) noexcept {
  switch (s) {
  case PluginState::Running:
    return "running";
  case PluginState::Suspended:
    return "suspended";
  case PluginState::Observed:
    return "observed";
  case PluginState::Off:
    return "off";
  case PluginState::Failed:
    return "failed";
  }
  return "running";
}

// What: строка панели: активные ордера, кто кого перебил, нагрузка.
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct PluginRow {
  const char *name = "";     // статическое имя (манифест)
  uint32_t id = 0;           // индекс плагина (winner/loser в Conflict)
  uint32_t active_orders = 0;// ордера в полёте за тик
  uint32_t overrides_won = 0;// чужие ордера, перебитые этим
  uint32_t overridden_by = order_pipe::kNoPlugin; // id перебившего
                                                    // (kNoPlugin = никто)
  float load_ms = 0.0f;      // время тика (наблюдение, не бюджет, Q-30)
  PluginState state = PluginState::Running;
  bool observe = false;      // режим «только смотреть» на этом плагине
};

// What: единый предикат/сеттер Observe (M-20): state и флаг не расходятся —
// JSON и `f3n ps` смотрят через IsObserved, включают через NoteObserve.
// Low-level: два поля, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr bool IsObserved(const PluginRow &r) noexcept {
  return r.observe || r.state == PluginState::Observed;
}

// What: включить/выключить Observe одним вызовом (держит state и флаг
// в согласии; выключение Observed возвращает Running, чужие состояния
// не трогает).
// Low-level: два поля, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
inline void NoteObserve(PluginRow &r, bool on) noexcept {
  r.observe = on;
  if (on) {
    r.state = PluginState::Observed;
  } else if (r.state == PluginState::Observed) {
    r.state = PluginState::Running;
  }
}

// Число строк и конфликтов панели (фиксированные массивы, без аллокаций).
inline constexpr uint32_t kMaxPanelPlugins = 16;
inline constexpr uint32_t kMaxPanelConflicts = 32;

// What: снимок панели: строки плагинов + журнал конфликтов M-21.
// Low-level: фиксированные массивы, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: игровой поток (запись), чтение — любой.
struct PanelSnapshot {
  PluginRow rows[kMaxPanelPlugins] = {};
  uint32_t n_rows = 0;
  order_pipe::Conflict conflicts[kMaxPanelConflicts] = {};
  uint32_t n_conflicts = 0;
};

// What: найти строку по id плагина (для счётчиков перебиваний).
// Low-level: линейный поиск по ≤16 строкам, без вербов хоста.
// Cost: O(16), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(16), без аллокаций.
// Source: —
// Since: —
inline PluginRow *FindRow(PanelSnapshot &s, uint32_t id) noexcept {
  for (uint32_t i = 0; i < s.n_rows && i < kMaxPanelPlugins; ++i) {
    if (s.rows[i].id == id)
      return &s.rows[i];
  }
  return nullptr;
}

// What: добавить или заменить строку плагина (по id).
// Low-level: линейный поиск + копия, без вербов хоста.
// Cost: O(16), без аллокаций.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(16), без аллокаций.
// Source: —
// Since: —
inline void UpdateRow(PanelSnapshot &s, const PluginRow &row) noexcept {
  if (PluginRow *f = FindRow(s, row.id)) {
    // Счётчики перебиваний ведёт ApplyConflict, строку ими не затираем.
    const uint32_t won = f->overrides_won;
    const uint32_t by = f->overridden_by;
    *f = row;
    f->overrides_won = won;
    f->overridden_by = by;
    return;
  }
  if (s.n_rows < kMaxPanelPlugins)
    s.rows[s.n_rows++] = row;
}

// What: записать бой из арбитража в панель (U-19): журнал + счётчики
// «кто кого перебил» (решение Q: смена приоритета/выключение — из панели).
// Low-level: кольцо конфликтов + счётчики строк, без вербов хоста.
// Cost: O(16), без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(16), без аллокаций.
// Source: —
// Since: —
inline void ApplyConflict(PanelSnapshot &s,
                           const order_pipe::Conflict &c) noexcept {
  if (s.n_conflicts < kMaxPanelConflicts) {
    s.conflicts[s.n_conflicts++] = c;
  } else {
    for (uint32_t i = 1; i < kMaxPanelConflicts; ++i)
      s.conflicts[i - 1] = s.conflicts[i];
    s.conflicts[kMaxPanelConflicts - 1] = c;
  }
  if (PluginRow *w = FindRow(s, c.winner))
    ++w->overrides_won;
  if (PluginRow *l = FindRow(s, c.loser))
    l->overridden_by = c.winner;
}

// What: ключ локализации строки конфликта (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view ConflictKey() noexcept { return "user.conflict.line"; }

// What: строка конфликта человеческим языком (U-18: «кто кого перебивает
// и по какому приоритету»). Имена — статические строки вызывающего.
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void ConflictLine(const order_pipe::Conflict &c, const char *winner_name,
                  const char *loser_name, ::fn::StrBuf<N> &out,
                  Lang lang = Lang::En) noexcept {
  out.Append(lang == Lang::Ru ? "тик " : "tick ");
  out.AppendUInt(c.tick);
  out.Append(": ");
  out.Append(SafeStr(winner_name));
  out.Append(lang == Lang::Ru ? " перебил " : " overrides ");
  out.Append(SafeStr(loser_name));
  out.Append(" (");
  out.Append(order_pipe::Describe(c.winner_tier));
  out.Append(" vs ");
  out.Append(order_pipe::Describe(c.loser_tier));
  out.Append(", ");
  out.Append(SafeStr(c.why));
  out.Append(")");
}

// What: снимок панели в JSON (тест данных панели, U-18/U-19). Строки
// экранируются (AppendJsonStr), состояние плагина — полем "state".
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void RenderJson(const PanelSnapshot &s, ::fn::StrBuf<N> &out) noexcept {
  out.Append("{\"plugins\":[");
  for (uint32_t i = 0; i < s.n_rows && i < kMaxPanelPlugins; ++i) {
    const PluginRow &r = s.rows[i];
    if (i > 0)
      out.Append(",");
    out.Append("{\"name\":");
    AppendJsonStr(out, SafeStr(r.name));
    out.Append(",\"id\":");
    out.AppendUInt(r.id);
    out.Append(",\"active_orders\":");
    out.AppendUInt(r.active_orders);
    out.Append(",\"overrides_won\":");
    out.AppendUInt(r.overrides_won);
    out.Append(",\"overridden_by\":");
    out.AppendUInt(r.overridden_by);
    out.Append(",\"load_ms\":");
    out.AppendFloat(r.load_ms);
    out.Append(",\"state\":\"");
    out.Append(StateName(r.state));
    out.Append("\",\"observe\":");
    out.Append(IsObserved(r) ? "true" : "false");
    out.Append("}");
  }
  out.Append("],\"conflicts\":[");
  for (uint32_t i = 0; i < s.n_conflicts && i < kMaxPanelConflicts; ++i) {
    const order_pipe::Conflict &c = s.conflicts[i];
    if (i > 0)
      out.Append(",");
    out.Append("{\"tick\":");
    out.AppendUInt(c.tick);
    out.Append(",\"unit\":");
    out.AppendUInt(c.unit_raw);
    out.Append(",\"winner\":");
    out.AppendUInt(c.winner);
    out.Append(",\"loser\":");
    out.AppendUInt(c.loser);
    out.Append(",\"why\":");
    AppendJsonStr(out, SafeStr(c.why));
    out.Append("}");
  }
  out.Append("]}");
}

// ==================== Режимы управления (U-23) ====================

// What: режим управления с панели и по клавишам (U-23).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class ControlMode : uint8_t {
  Normal = 0,   // всё включено
  Observe = 1,  // только смотреть (M-20)
  HaltOrders = 2,// аварийный выключатель приказов
  SafeMode = 3, // хост со всеми выключенными плагинами (U-20)
};

// What: ключ локализации режима управления.
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr std::string_view ModeKey(ControlMode m) noexcept {
  switch (m) {
  case ControlMode::Normal:
    return "user.mode.normal";
  case ControlMode::Observe:
    return "user.mode.observe";
  case ControlMode::HaltOrders:
    return "user.mode.halt_orders";
  case ControlMode::SafeMode:
    return "user.mode.safe";
  }
  return "user.mode.normal";
}

// What: выключатели приказов (U-23): глобальный, на плагин, safe mode.
// Ордера плагина при Observe проходят конвейер и журнал, но в игру не
// уходят — через Ticket::NoteObserveOnly («призраки» M-20).
// Low-level: флаги, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: игровой поток.
struct KillSwitch {
  bool global_halt = false;
  bool halt[kMaxPanelPlugins] = {};
  bool safe_mode = false; // запуск со всеми выключенными (U-20)
};

// What: включить глобальный выключатель приказов.
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void EngageGlobal(KillSwitch &k) noexcept { k.global_halt = true; }

// What: снять глобальный выключатель приказов.
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void ReleaseGlobal(KillSwitch &k) noexcept { k.global_halt = false; }

// What: выключить приказы одного плагина (id < kMaxPanelPlugins).
// Возвращает false, если выключатель не защёлкнулся (чужой id).
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline bool HaltPlugin(KillSwitch &k, uint32_t id) noexcept {
  if (id >= kMaxPanelPlugins)
    return false;
  k.halt[id] = true;
  return true;
}

// What: вернуть приказы одного плагина. Возвращает false при чужом id.
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline bool UnhaltPlugin(KillSwitch &k, uint32_t id) noexcept {
  if (id >= kMaxPanelPlugins)
    return false;
  k.halt[id] = false;
  return true;
}

// What: режим панели из выключателей (связывает ControlMode с KillSwitch:
// safe mode и глобальный стоп видны как режимы, точечный стоп — флагом).
// Low-level: чтение флагов, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr ControlMode ControlModeOf(const KillSwitch &k) noexcept {
  if (k.safe_mode)
    return ControlMode::SafeMode;
  if (k.global_halt)
    return ControlMode::HaltOrders;
  return ControlMode::Normal;
}

// What: заблокированы ли приказы плагина (глобально/точечно/safe mode).
// Low-level: чтение флагов, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
inline bool IsBlocked(const KillSwitch &k, uint32_t id) noexcept {
  if (k.global_halt || k.safe_mode)
    return true;
  return id < kMaxPanelPlugins && k.halt[id];
}

// ==================== Безопасный сбой (U-20) ====================

// What: карточка сбоя для пользователя: короткое сообщение без стека
// (какой плагин выключен и что делать: перезапустить, откатить, отчёт).
// Low-level: копия кода + указателя на статическое сообщение, без вербов.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct SafeFailure {
  const char *plugin = "";   // статическое имя (манифест)
  ::fn::FaultCode code = ::fn::FaultCode::Generic;
  const char *short_msg = ""; // только msg Fault — без файла/стека/трассы
  bool can_restart = true;   // лестница восстановления (R)
  bool can_rollback = true;  // откат версии (U-21)
  bool can_report = true;    // отчёт о проблеме (U-22)
};

// What: собрать карточку сбоя из Fault (стек и файл намеренно не копируем).
// Low-level: два поля Fault, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
inline SafeFailure FromFault(const char *plugin,
                             const ::fn::Fault &f) noexcept {
  SafeFailure s{};
  s.plugin = plugin != nullptr ? plugin : "?";
  s.code = f.code;
  s.short_msg = (f.msg != nullptr && f.msg[0] != '\0') ? f.msg : "plugin fault";
  return s;
}

// What: ключ локализации карточки сбоя (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view FailureKey() noexcept { return "user.failure.line"; }

// What: короткий текст сбоя в буфер («плагин выключен: причина»)
// с доступными действиями из лестницы восстановления.
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void FailureLine(const SafeFailure &s, ::fn::StrBuf<N> &out,
                 Lang lang = Lang::En) noexcept {
  out.Append(SafeStr(s.plugin));
  out.Append(lang == Lang::Ru ? " выключен: " : " off: ");
  out.Append(SafeStr(s.short_msg));
  out.Append(" [actions:");
  if (s.can_restart)
    out.Append(" restart");
  if (s.can_rollback)
    out.Append(" rollback");
  if (s.can_report)
    out.Append(" report");
  out.Append("]");
}

// ==================== Обновления (U-21) ====================

// What: сравнение версий манифеста (major.minor.patch, покомпонентно).
// Low-level: три сравнения, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr int CmpVersions(::fn::ManifestVersion a,
                          ::fn::ManifestVersion b) noexcept {
  if (a.major != b.major)
    return a.major < b.major ? -1 : 1;
  if (a.minor != b.minor)
    return a.minor < b.minor ? -1 : 1;
  if (a.patch != b.patch)
    return a.patch < b.patch ? -1 : 1;
  return 0;
}

// What: предложение обновления плагина/хоста с откатом (U-21).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct UpdateOffer {
  const char *plugin = ""; // статическое имя
  ::fn::ManifestVersion from{};
  ::fn::ManifestVersion to{};
  const char *notes_key = ""; // ключ локализации списка изменений
  ::fn::ManifestVersion rollback{}; // версия для отката (= from)
  bool verb_break = false;    // сломанный глагол: гасится только
  const char *disabled_what = ""; // возможность, а не весь плагин (U-21)
};

// What: есть ли обновление новее текущей версии.
// Low-level: CmpVersions, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr bool NeedsUpdate(::fn::ManifestVersion cur,
                            ::fn::ManifestVersion avail) noexcept {
  return CmpVersions(cur, avail) < 0;
}

// What: ключ локализации строки обновления (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view UpdateKey() noexcept { return "user.update.line"; }

// What: строка обновления в буфер («плагин: a.b.c → x.y.z») с ключом
// списка изменений и версией отката, когда они заданы.
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void UpdateLine(const UpdateOffer &u, ::fn::StrBuf<N> &out,
                Lang lang = Lang::En) noexcept {
  out.Append(SafeStr(u.plugin));
  out.Append(": ");
  out.AppendUInt(u.from.major);
  out.Append(".");
  out.AppendUInt(u.from.minor);
  out.Append(".");
  out.AppendUInt(u.from.patch);
  out.Append(" -> ");
  out.AppendUInt(u.to.major);
  out.Append(".");
  out.AppendUInt(u.to.minor);
  out.Append(".");
  out.AppendUInt(u.to.patch);
  if (u.verb_break) {
    out.Append(lang == Lang::Ru ? " (возможность выключена: " : " (verb off: ");
    out.Append(SafeStr(u.disabled_what));
    out.Append(")");
  }
  if (u.notes_key != nullptr && u.notes_key[0] != '\0') {
    out.Append(" (notes: ");
    out.Append(u.notes_key);
    out.Append(")");
  }
  const ::fn::ManifestVersion kZero{};
  const bool custom_rollback =
      CmpVersions(u.rollback, u.from) != 0 &&
      CmpVersions(u.rollback, kZero) != 0;
  if (custom_rollback) {
    out.Append(" [rollback ");
    out.AppendUInt(u.rollback.major);
    out.Append(".");
    out.AppendUInt(u.rollback.minor);
    out.Append(".");
    out.AppendUInt(u.rollback.patch);
    out.Append("]");
  }
}

// ==================== Отчёт о проблеме (U-22) ====================

// What: сборка пакета для автора (U-22): версии хоста и плагина, Fault,
// размеры журнала ядра и settings.json (сами логи и настройки лежат у
// пользователя и прикладываются хостом только после ConfirmReport, U-26)
// и — только по явному выбору — запись матча. Отправки из модели нет
// (сети нет): SealForSend лишь фиксирует согласие.
// Low-level: флаги + value-поля, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
struct ProblemReport {
  const char *plugin = "";
  ::fn::Fault fault{};
  bool has_fault = false;
  bool with_match = false;   // запись матча: только IncludeMatchRecording
  bool confirmed = false;    // пользователь просмотрел Preview и согласился
  uint32_t host_version = 0; // табличная версия хоста (0 = неизвестно)
  ::fn::ManifestVersion plugin_version{}; // версия плагина из манифеста
  uint32_t core_log_bytes = 0;
  uint32_t settings_bytes = 0;
};

// What: зафиксировать версии хоста и плагина в отчёте.
// Low-level: копия полей, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void SetReportVersions(ProblemReport &r, uint32_t host_version,
                              ::fn::ManifestVersion plugin_version) noexcept {
  r.host_version = host_version;
  r.plugin_version = plugin_version;
}

// What: указать плагин и сбой отчёта.
// Low-level: копия полей, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
inline void SetReportFault(ProblemReport &r, const char *plugin,
                           const ::fn::Fault &f) noexcept {
  r.plugin = plugin != nullptr ? plugin : "?";
  r.fault = f;
  r.has_fault = true;
}

// What: явно приложить запись матча (по умолчанию её нет и она остаётся
// на диске пользователя, U-22). Единственный путь включить матч в пакет.
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void IncludeMatchRecording(ProblemReport &r) noexcept {
  r.with_match = true;
}

// What: пользователь просмотрел Preview и согласился (без этого пакет
// никуда не уходит, U-26). Единственный путь подтвердить отправку.
// Low-level: флаг, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline void ConfirmReport(ProblemReport &r) noexcept { r.confirmed = true; }

// What: ключ локализации просмотра отчёта (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view ReportKey() noexcept { return "user.report.preview"; }

// What: содержимое пакета для просмотра перед отправкой (U-22): версии,
// что внутри и правда ли приложена запись матча.
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void PreviewReport(const ProblemReport &r, ::fn::StrBuf<N> &out,
                   Lang lang = Lang::En) noexcept {
  const bool ru = (lang == Lang::Ru);
  out.Append(ru ? "плагин: " : "plugin: ");
  out.Append(SafeStr(r.plugin));
  out.Append(ru ? "\nсбой: " : "\nfault: ");
  out.Append(r.has_fault ? SafeStr(r.fault.msg) : "(none)");
  out.Append(ru ? "\nверсия хоста: " : "\nhost abi: ");
  if (r.host_version != 0)
    out.AppendUInt(dota::abi::AbiMajor(r.host_version));
  else
    out.Append("?");
  out.Append(ru ? "\nверсия плагина: " : "\nplugin version: ");
  out.AppendUInt(r.plugin_version.major);
  out.Append(".");
  out.AppendUInt(r.plugin_version.minor);
  out.Append(".");
  out.AppendUInt(r.plugin_version.patch);
  out.Append(ru ? "\nжурнал ядра, байт: " : "\ncore log bytes: ");
  out.AppendUInt(r.core_log_bytes);
  out.Append(ru ? "\nнастройки, байт: " : "\nsettings bytes: ");
  out.AppendUInt(r.settings_bytes);
  out.Append(ru ? "\nзапись матча: " : "\nmatch recording: ");
  out.Append(r.with_match ? (ru ? "ПРИЛОЖЕНА (вы прикрепили)"
                                : "INCLUDED (you attached it)")
                          : (ru ? "не приложена (осталась у вас)"
                                : "not included (stays on your disk)"));
  out.Append(ru ? "\nсогласие: " : "\nconsent: ");
  out.Append(r.confirmed ? (ru ? "подтверждено" : "confirmed")
                         : (ru ? "НЕ подтверждено" : "NOT confirmed"));
}

// What: запечатать пакет для отправки: успех только после ConfirmReport
// и при заданном сбое, иначе Fault (ничего никуда не уходит молча).
// Low-level: проверка флагов, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
inline ::fn::Result<bool, ::fn::Fault>
SealForSend(const ProblemReport &r) noexcept {
  if (!r.has_fault)
    return ::fn::Result<bool, ::fn::Fault>::MakeErr(
        ::fn::Fault::Make(::fn::FaultCode::EmptyOption, "no fault in report"));
  if (!r.confirmed)
    return ::fn::Result<bool, ::fn::Fault>::MakeErr(
        ::fn::Fault::Make(::fn::FaultCode::HostDenied, "report not confirmed"));
  return ::fn::Result<bool, ::fn::Fault>::MakeOk(true);
}

// ==================== Телеметрия (U-26) ====================

// What: затвор телеметрии: выключена по умолчанию, отправка только при
// включённой телеметрии И явном согласии (два независимых флага).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
struct TelemetryGate {
  bool enabled = false; // пользователь включил телеметрию (по умолчанию нет)
  bool consent = false; // пользователь видел Preview и согласился
};

// What: событие телеметрии: только своя игра, данных о других игроках нет
// (has_other_players=true seal'ится отказом, никогда не уходит в сеть).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
struct TelemetryEvent {
  const char *category = "";   // статическая категория ("perf", "usage")
  const char *detail = "";     // статическая деталь без имён и id игроков
  bool has_other_players = false; // чужие данные: отправка запрещена
};

// What: можно ли отправлять: оба флага затвора подняты.
// Low-level: конъюнкция флагов, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr bool TelemetryCanSend(const TelemetryGate &g) noexcept {
  return g.enabled && g.consent;
}

// What: ключ локализации заголовка просмотра телеметрии (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view TelemetryPreviewKey() noexcept {
  return "telemetry.preview.title";
}

// What: ключ локализации строки согласия (U-24, B4-7).
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr std::string_view TelemetryConsentKey() noexcept {
  return "telemetry.consent.line";
}

// What: содержимое телеметрии для просмотра перед отправкой (U-26):
// категория, деталь, есть ли чужие данные, состояние согласия.
// Low-level: StrBuf-конкатенация, без вербов хоста.
// Cost: без аллокаций (вместимость буфера вызывающего).
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций (вместимость буфера вызывающего).
// Source: —
// Since: —
template <size_t N>
void PreviewTelemetry(const TelemetryEvent &e, const TelemetryGate &g,
                      ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
  const bool ru = (lang == Lang::Ru);
  out.Append(ru ? "телеметрия: " : "telemetry: ");
  out.Append(SafeStr(e.category));
  out.Append(ru ? "\nдеталь: " : "\ndetail: ");
  out.Append(SafeStr(e.detail));
  out.Append(ru ? "\nчужие данные: " : "\nother players data: ");
  out.Append(e.has_other_players ? (ru ? "ЕСТЬ (отправка запрещена)"
                                        : "PRESENT (send refused)")
                                 : (ru ? "нет" : "none"));
  out.Append(ru ? "\nсогласие: " : "\nconsent: ");
  out.Append(TelemetryCanSend(g) ? (ru ? "дано" : "given")
                                 : (ru ? "НЕ дано" : "NOT given"));
}

// What: запечатать телеметрию для отправки: отказ без затвора согласия
// и всегда отказ при чужих данных (U-26). Сети здесь нет — отправка идёт
// через Http с kCapNet только после успеха Seal.
// Low-level: проверка флагов, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
inline ::fn::Result<bool, ::fn::Fault>
SealTelemetry(const TelemetryGate &g, const TelemetryEvent &e) noexcept {
  if (e.has_other_players)
    return ::fn::Result<bool, ::fn::Fault>::MakeErr(::fn::Fault::Make(
        ::fn::FaultCode::InvalidArg, "telemetry: other players data refused"));
  if (!TelemetryCanSend(g))
    return ::fn::Result<bool, ::fn::Fault>::MakeErr(::fn::Fault::Make(
        ::fn::FaultCode::HostDenied, "telemetry: disabled or not consented"));
  return ::fn::Result<bool, ::fn::Fault>::MakeOk(true);
}

} // namespace dota::user
