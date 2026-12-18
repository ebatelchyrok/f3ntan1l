#pragma once

// fn::Manifest — общий манифест плагина для всех форм (Direct DLL, COFF .obj).
//
// plan_v3 K-03/K-08: манифест `constexpr fn::Manifest kManifest{...}` описывает
// имя, версию, режимы, нужные группы вербов (текст грамматики
// DotaPluginAbiRequires), права и зависимости. Хост читает два uint64-экспорта
// без выполнения кода плагина (см. dota/coff_caps.hpp):
//   DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kManifest.caps_required;
//   DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional = kManifest.caps_optional;
// Пакет .f3p несёт тот же манифест в секции `.f3n.manifest` (tools/f3p.py).
//
// Канон прав — один список: fn::caps::kCap* (K-08). dota::coff держит только
// тонкие алиасы тех же битов. Здесь нет зависимости от dota/ (слои: fn/
// видит только abi_autogen.hpp и units.hpp, этот заголовок — ни того).

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fn::caps {

// Один список прав плагина (plan_v3 K-08, таблица «Возможности и права»).
// kCapNet и kCapRaw делят биты с одноимёнными группами API (dota::coff):
// право открывает свою группу. Остальные права реализуются группами
// (см. RightsToGroups в dota/coff_caps.hpp) или согласием пользователя.
inline constexpr uint64_t kCapNet = 1ULL << 3; // сеть (уже в kCapAll)
inline constexpr uint64_t kCapRaw = 1ULL << 7; // сырые вербы unsafe (вне kCapAll)
inline constexpr uint64_t kCapOrders = 1ULL << 8; // ордеры своему герою/юнитам
inline constexpr uint64_t kCapUserOrders = 1ULL << 9; // видеть/менять ордеры пользователя
inline constexpr uint64_t kCapIntercept = 1ULL << 10; // мидлвари на глаголы/события
inline constexpr uint64_t kCapOverride = 1ULL << 11; // перебивать действия других плагинов
inline constexpr uint64_t kCapDraw = 1ULL << 12; // рисовать в оверлее
inline constexpr uint64_t kCapFiles = 1ULL << 13; // свои файлы в папке плагина
inline constexpr uint64_t kCapServices = 1ULL << 14; // экспортировать сервисы

// Все известные биты прав: чужой бит в манифесте — ошибка (не игнор).
inline constexpr uint64_t kKnownMask =
    kCapNet | kCapRaw | kCapOrders | kCapUserOrders | kCapIntercept |
    kCapOverride | kCapDraw | kCapFiles | kCapServices;

// Безопасные по умолчанию (в kCapAll); остальные (Raw, Intercept,
// Override, UserOrders, Services — K-08: «Нет») — только явно.
inline constexpr uint64_t kBenign = kCapNet | kCapOrders | kCapDraw | kCapFiles;

// What: короткое имя одного бита права для текстов ошибок и журнала.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr std::string_view CapName(uint64_t cap) noexcept {
  switch (cap) {
  case kCapNet:
    return "kCapNet";
  case kCapRaw:
    return "kCapRaw";
  case kCapOrders:
    return "kCapOrders";
  case kCapUserOrders:
    return "kCapUserOrders";
  case kCapIntercept:
    return "kCapIntercept";
  case kCapOverride:
    return "kCapOverride";
  case kCapDraw:
    return "kCapDraw";
  case kCapFiles:
    return "kCapFiles";
  case kCapServices:
    return "kCapServices";
  default:
    break;
  }
  return "unknown-cap";
}

} // namespace fn::caps

namespace fn {

// Режимы игры, в которых работает плагин; kModeAny — в любых.
inline constexpr uint32_t kModeAny = 0xFFFFFFFFu;

// plan_v3 K-15: режимы хоста. Lobby покрывает драфт (в клиенте драфт — часть
// лобби). Хост объявляет режим; плагин вне своих режимов — Suspended
// (см. dota::Topic::OnModeChanged). Отсутствие экспорта DotaPluginModes в
// образе = kModeAny (legacy-плагины работают везде, как раньше).
inline constexpr uint32_t kModeMenu = 1u << 0;     // меню, настройки, статистика
inline constexpr uint32_t kModeLobby = 1u << 1;    // лобби и драфт, мира ещё нет
inline constexpr uint32_t kModeMatch = 1u << 2;    // обычный матч
inline constexpr uint32_t kModeDemo = 1u << 3;     // реплей: мир есть, ордеров нет
inline constexpr uint32_t kModeSpectate = 1u << 4; // наблюдатель: мир есть, ордеров нет
inline constexpr uint32_t kModeTest = 1u << 5;      // записанный/синтетический мир

// Все известные биты режимов: чужой бит в DotaPluginModes — ошибка загрузки.
inline constexpr uint32_t kModeKnownMask = kModeMenu | kModeLobby | kModeMatch |
                                           kModeDemo | kModeSpectate |
                                           kModeTest;

// What: работает ли плагин с маской `modes` в режиме хоста `mode`.
// Low-level: чистая битовая проверка, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr bool ModeAllowed(uint32_t modes, uint32_t mode) noexcept {
  return (modes & mode) != 0;
}

// What: короткое имя одного бита режима для ошибок и журнала.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr std::string_view ModeName(uint32_t mode) noexcept {
  switch (mode) {
  case kModeMenu:
    return "Menu";
  case kModeLobby:
    return "Lobby";
  case kModeMatch:
    return "Match";
  case kModeDemo:
    return "Demo";
  case kModeSpectate:
    return "Spectate";
  case kModeTest:
    return "Test";
  default:
    break;
  }
  return "unknown-mode";
}

// What: версия манифеста плагина (major.minor.patch, сравнение покомпонентно).
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct ManifestVersion {
  uint16_t major = 0;
  uint16_t minor = 0;
  uint16_t patch = 0;
};

// What: стратегия перезапуска компонентов плагина (OTP-супервизия, K-09).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class RestartStrategy : uint8_t {
  OneForOne = 0, // падает только упавший компонент (дефолт)
  OneForAll = 1, // падают все компоненты (общее состояние)
  RestForOne = 2, // упавший и все, что стартовали после него
};

// What: общий манифест плагина; автор объявляет один `constexpr kManifest`.
// Low-level: чистый value-тип (string_view на .rdata плагина), без вербов.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Manifest {
  std::string_view name{};
  ManifestVersion version{};
  // Режимы из DotaPluginModes (план v3 K-15): хост держит плагин вне своих
  // режимов Suspended (без тиков/событий, кроме OnModeChanged) и показывает
  // состояние в `f3n ps`; отсутствие экспорта = kModeAny (legacy везде).
  uint32_t modes = kModeAny;
  // Группы вербов в грамматике DotaPluginAbiRequires ("Net>=29.1,...");
  // пусто — любой хост того же мажора (legacy).
  // NOTE: named `abi_requires`, not `requires` — `requires` is a C++20
  // keyword (MSVC rejects it as a member name, C2059); cf. TableVerdict::req.
  std::string_view abi_requires{};
  // Права: required нужны всегда, optional — те, без которых плагин работает
  // в сокращённом режиме (пользователь вправе их не выдавать, K-08).
  // Инвариант: optional — подмножество required.
  uint64_t caps_required = 0;
  uint64_t caps_optional = 0;
  // Зависимости: "имя[>=major.minor],..." (пусто — нет зависимостей).
  // Хост сортирует загрузку топологически (Kahn) по именам известных
  // модулей; неизвестные имена — внешние сервисы и на порядок не влияют;
  // цикл среди известных отказывает весь батч (E1019). Версии в записях
  // на порядок не влияют (только грамматика).
  std::string_view deps{};
  // Супервизия компонентов (OTP, K-09): кого перезапускает лестница при
  // сбое одного компонента. Лестницу задержек поле не меняет (защита
  // пользователя); дефолт — только упавший.
  // NOTE: тип объявлен выше (до struct), т.к. MSVC отклоняет use-before-decl
  // в default member initializer (C3646/C2653).
  RestartStrategy restart = RestartStrategy::OneForOne;
  // Звенья конвейера приказов (SAM-204 M-01): `name[:scope[/op]]` через
  // запятую в порядке объявления; пусто — звеньев нет. Сырой экспорт
  // DotaPluginOrderLinks обязан повторять (static_assert через
  // ManifestOrderLinksMatch); хост читает его без выполнения кода.
  std::string_view order_links{};
};

// What: короткое имя стратегии перезапуска для журнала и ошибок.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr std::string_view RestartName(RestartStrategy s) noexcept {
  switch (s) {
  case RestartStrategy::OneForOne:
    return "one_for_one";
  case RestartStrategy::OneForAll:
    return "one_for_all";
  case RestartStrategy::RestForOne:
    return "rest_for_one";
  }
  return "unknown-restart-strategy";
}

// What: код проверки манифеста (машина + текст, без исключений).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class ManifestError : uint8_t {
  Ok = 0,
  EmptyName,        // name пусто
  BadVersion,       // версия 0.0.0 (не задана)
  UnknownCaps,      // бит вне fn::caps::kKnownMask
  OptionalNotSubset, // optional вне required
  BadDeps,          // deps не в грамматике "имя[>=версия],..."
  BadModes,         // modes 0 (вечный Suspended) или чужой бит
  BadOrderLinks,    // order_links не в грамматике "name[:scope[/op]],..."
};

// What: текст кода проверки манифеста для ошибок и журнала.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr std::string_view ManifestErrorName(ManifestError e) noexcept {
  switch (e) {
  case ManifestError::Ok:
    return "ok";
  case ManifestError::EmptyName:
    return "empty plugin name";
  case ManifestError::BadVersion:
    return "version 0.0.0 (unset)";
  case ManifestError::UnknownCaps:
    return "unknown capability bit (outside fn::caps::kKnownMask)";
  case ManifestError::OptionalNotSubset:
    return "caps_optional is not a subset of caps_required";
  case ManifestError::BadDeps:
    return "malformed deps entry (want name[>=major.minor[.patch]],...)";
  case ManifestError::BadModes:
    return "bad modes mask (0 suspends forever, unknown bits rejected)";
  case ManifestError::BadOrderLinks:
    return "bad order_links entry (want name[:scope[/op]],...)";
  }
  return "unknown manifest error";
}

namespace detail_manifest {

constexpr bool IsDepNameChar(char c) noexcept {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
         (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-' ||
         c == '+';
}

constexpr bool IsDigits(std::string_view s) noexcept {
  if (s.empty())
    return false;
  for (char c : s)
    if (c < '0' || c > '9')
      return false;
  return true;
}

// Одна запись версии: N[.N[.N]], всё цифры.
constexpr bool IsDepVersion(std::string_view s) noexcept {
  size_t dots = 0;
  size_t start = 0;
  for (size_t i = 0; i <= s.size(); ++i) {
    if (i == s.size() || s[i] == '.') {
      if (!IsDigits(s.substr(start, i - start)))
        return false;
      if (i != s.size()) {
        ++dots;
        if (dots > 2)
          return false;
        start = i + 1;
      }
    }
  }
  return true;
}

constexpr std::string_view Trim(std::string_view s) noexcept {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t'))
    s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t'))
    s.remove_suffix(1);
  return s;
}

// What: имя цели одной зависимости ("evade" из "evade[>=2.1]" или "evade").
// Low-level: чистый constexpr поверх Trim, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr std::string_view DepEntryTarget(std::string_view s) noexcept {
  s = Trim(s);
  const size_t ge = s.find(">=");
  return Trim(ge == std::string_view::npos ? s : s.substr(0, ge));
}

// Область звена SAM-204 M-01/M-13 в экспорте DotaPluginOrderLinks.
constexpr bool IsOrderLinkScope(std::string_view s) noexcept {
  return s == "global" || s == "plugin" || s == "unit";
}

// Операция звена SAM-204 M-12 в экспорте DotaPluginOrderLinks.
constexpr bool IsOrderLinkOp(std::string_view s) noexcept {
  return s == "observe" || s == "filter" || s == "mutate" ||
         s == "replace" || s == "guard";
}

// Одна запись звена `name[:scope[/op]]` (та же грамматика, что разбирает
// dota::order_pipe::ParseOrderLinks: без trim внутри записи, пустые
// сегменты пропускает вызывающий список, дубли ловит ResolveOrder).
constexpr bool IsOrderLinkEntry(std::string_view s) noexcept {
  if (s.empty())
    return false;
  const size_t colon = s.find(':');
  const std::string_view name =
      (colon == std::string_view::npos) ? s : s.substr(0, colon);
  if (name.empty())
    return false;
  for (char c : name)
    if (!IsDepNameChar(c))
      return false;
  if (colon == std::string_view::npos)
    return true;
  const std::string_view rest = s.substr(colon + 1);
  if (rest.find(':') != std::string_view::npos)
    return false;
  const size_t slash = rest.find('/');
  const std::string_view scope =
      (slash == std::string_view::npos) ? rest : rest.substr(0, slash);
  if (!IsOrderLinkScope(scope))
    return false;
  if (slash == std::string_view::npos)
    return true;
  const std::string_view op = rest.substr(slash + 1);
  if (op.find('/') != std::string_view::npos)
    return false;
  return IsOrderLinkOp(op);
}

// Весь экспорт DotaPluginOrderLinks: записи через запятую, пустые сегменты
// пропускаются (висячая запятая — не ошибка, как в IsDepEntry выше).
// Пустой текст — звеньев нет, это валидно.
constexpr bool IsOrderLinksList(std::string_view text) noexcept {
  size_t pos = 0;
  while (pos <= text.size()) {
    size_t comma = text.find(',', pos);
    if (comma == std::string_view::npos)
      comma = text.size();
    const std::string_view seg = Trim(text.substr(pos, comma - pos));
    if (!seg.empty() && !IsOrderLinkEntry(seg))
      return false;
    pos = comma + 1;
  }
  return true;
}

// Одна зависимость: имя[>=версия].
constexpr bool IsDepEntry(std::string_view s) noexcept {
  s = Trim(s);
  if (s.empty())
    return false;
  const size_t ge = s.find(">=");
  std::string_view name = Trim(ge == std::string_view::npos ? s : s.substr(0, ge));
  if (name.empty())
    return false;
  for (char c : name)
    if (!IsDepNameChar(c))
      return false;
  if (ge != std::string_view::npos && !IsDepVersion(Trim(s.substr(ge + 2))))
    return false;
  return true;
}

} // namespace detail_manifest

// What: проверить манифест плагина (имя, версия, биты прав, зависимости).
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr ManifestError CheckManifest(const Manifest &m) noexcept {
  if (m.name.empty())
    return ManifestError::EmptyName;
  if (m.version.major == 0 && m.version.minor == 0 && m.version.patch == 0)
    return ManifestError::BadVersion;
  // modes 0 = ни один режим не разрешён (вечный Suspended без диагностики),
  // чужой бит = отказ загрузки; kModeAny — валидный wildcard по построению.
  if (m.modes != kModeAny &&
      (m.modes == 0 || (m.modes & ~kModeKnownMask) != 0))
    return ManifestError::BadModes;
  if (((m.caps_required | m.caps_optional) & ~caps::kKnownMask) != 0)
    return ManifestError::UnknownCaps;
  if ((m.caps_optional & ~m.caps_required) != 0)
    return ManifestError::OptionalNotSubset;
  if (!m.deps.empty()) {
    size_t pos = 0;
    while (pos <= m.deps.size()) {
      size_t comma = m.deps.find(',', pos);
      if (comma == std::string_view::npos)
        comma = m.deps.size();
      // Пустые сегменты пропускаются, как в CheckRequires (bridge_def):
      // висячая запятая — не ошибка.
      const std::string_view seg =
          detail_manifest::Trim(m.deps.substr(pos, comma - pos));
      if (!seg.empty() && !detail_manifest::IsDepEntry(seg))
        return ManifestError::BadDeps;
      pos = comma + 1;
    }
  }
  // SAM-204: звенья конвейера приказов — та же грамматика, что разбирает
  // dota::order_pipe::ParseOrderLinks; пусто — звеньев нет (валидно).
  if (!detail_manifest::IsOrderLinksList(m.order_links))
    return ManifestError::BadOrderLinks;
  return ManifestError::Ok;
}

// What: tie the raw pre-load exports (DotaPluginName/DotaPluginDeps, read by
// the host without executing code) to the single-source fn::Manifest: both
// strings must equal kManifest.name/deps, else the dep graph and the
// declared manifest silently diverge. Enforce with static_assert at the
// export site (see dota/coff_caps.hpp).
// Low-level: чистое constexpr-сравнение строк, без вербов хоста.
// Cost: compile time only.
// Thread: compile time.
constexpr bool ManifestExportsMatch(std::string_view name_export,
                                    std::string_view deps_export,
                                    const Manifest &m) noexcept {
  return name_export == m.name && deps_export == m.deps;
}

// What: tie the raw pre-load export (DotaPluginOrderLinks, read by the host
// without executing code) to the single-source fn::Manifest: the export text
// must equal kManifest.order_links, else the declared link order and the
// executed chain silently diverge. Enforce with static_assert at the export
// site, like ManifestExportsMatch for name/deps (a dllexport variable is not
// a constant expression, so compare the initializer literal).
// Low-level: чистое constexpr-сравнение строк, без вербов хоста.
// Cost: compile time only.
// Thread: compile time.
constexpr bool ManifestOrderLinksMatch(std::string_view order_links_export,
                                       const Manifest &m) noexcept {
  return order_links_export == m.order_links;
}

} // namespace fn
