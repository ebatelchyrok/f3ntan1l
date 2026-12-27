#pragma once

// Fentanyl COFF controlled-environment capability & external-category ABI.
//
// Pure compile-time constants shared by the host DLL and the headless tests.
// Adding values here does NOT change CoreApiTable layout, so no ABI bump
// (kCurrentApiVersion) is required. (SAM-U: kCapRaw добавлен вместе с bump
// ABI из-за новых вербов, сам бит таблицу не меняет.)

#include <cstdint>

#include "fn/manifest.hpp"

namespace dota::coff {

// Per-module API capability groups. A module receives a private copy of
// CoreApiTable with every function pointer outside its capability set nulled.
// Core is always forced on: memory, engine, schema, entities, hooks, HotState
// and the micro-CRT stay available so operator new/delete keeps working.
inline constexpr uint64_t kCapCore = 1ULL << 0;
inline constexpr uint64_t kCapUI = 1ULL
                                   << 1; // Menu_*, Ui_*, Render_*, Particle_*,
                                         // Scene_*, Gfx_*, Gui_*, MiniMap_*
inline constexpr uint64_t kCapPanorama = 1ULL << 2; // Panorama_*
inline constexpr uint64_t kCapNet = 1ULL << 3;      // Net_*, Http_*, Chat_*
inline constexpr uint64_t kCapJobs = 1ULL << 4;     // Jobs_*, Planner_*
inline constexpr uint64_t kCapConfig = 1ULL << 5;   // Config_*, Storage_*
inline constexpr uint64_t kCapDebug =
    1ULL << 6; // Profiler_*, DevTools_*, Watchdog_*, Recorder_*, Log_Write

// SAM-206: сырой доступ эксперта (dota::raw, <dota/raw.hpp>): Mem_*Guarded,
// Unsafe_Guard, Pattern_Resolve, Module_Info, Detour_*, VmtHook_*,
// Unsafe_Ledger*. Модуль получает вербы, только если (1) хост выдал бит
// (политика: kCapDefault) И (2) плагин объявил потребность в манифесте —
// экспортируемой константой DotaPluginCaps (см. dota::raw::kManifestCaps).
// Самоповышение невозможно: бит нельзя запросить вербом, только объявить.
inline constexpr uint64_t kCapRaw = 1ULL << 7;

// SAM-175: единый список прав пользователя (plan_v3 K-08) — канон в
// fn::caps, здесь тонкие алиасы тех же битов. kCapNet/kCapRaw делят биты с
// одноимёнными группами API: право открывает свою группу.
inline constexpr uint64_t kCapOrders = ::fn::caps::kCapOrders;
inline constexpr uint64_t kCapUserOrders = ::fn::caps::kCapUserOrders;
inline constexpr uint64_t kCapIntercept = ::fn::caps::kCapIntercept;
inline constexpr uint64_t kCapOverride = ::fn::caps::kCapOverride;
inline constexpr uint64_t kCapDraw = ::fn::caps::kCapDraw;
inline constexpr uint64_t kCapFiles = ::fn::caps::kCapFiles;
inline constexpr uint64_t kCapServices = ::fn::caps::kCapServices;
// K-08 benign-default rights: alias of fn::caps::kBenign.
inline constexpr uint64_t kCapBenign = ::fn::caps::kBenign;
// Маска всех известных прав: чужой бит в манифесте — ошибка загрузки, не игнор.
inline constexpr uint64_t kCapKnownMask = ::fn::caps::kKnownMask;
static_assert(kCapNet == ::fn::caps::kCapNet, "kCapNet must share the bit");
static_assert(kCapRaw == ::fn::caps::kCapRaw, "kCapRaw must share the bit");

// Легаси групповые биты манифеста (до K-08 права и группы делили одно поле):
// в DotaPluginCaps их терпят и маскируют (эффективные права — только
// kCapKnownMask), группы по-прежнему выдаёт только маска хоста.
inline constexpr uint64_t kCapLegacyGroupMask = kCapCore | kCapUI | kCapPanorama |
                                                kCapNet | kCapJobs | kCapConfig |
                                                kCapDebug;

// Легаси-набор «всё безопасное» + безопасные права (fn::caps::kBenign):
// kCapRaw/kCapIntercept/kCapOverride/kCapUserOrders/kCapServices в него
// НЕ входят (plan_v3 K-08: по умолчанию «Нет») — чувствительные права и
// сервисы выдаются только явно. Старые вызовы
// LoadPluginEx(path, kCapAll, ..) меняют поведение только там, где K-08
// вводит права: Service_* требуют kCapServices явно, Net_InterceptPacket —
// kCapNet (бит уже в kCapAll, см. ниже), а мидлварь-подписки отклоняются
// в Hook_Subscribe без kCapIntercept. Тики/отрисовка едут через
// lifecycle-топики и на kCapAll-загрузках работают, как раньше.
inline constexpr uint64_t kCapAll = kCapCore | kCapUI | kCapPanorama | kCapNet |
                                    kCapJobs | kCapConfig | kCapDebug |
                                    ::fn::caps::kCapOrders | ::fn::caps::kCapDraw |
                                    ::fn::caps::kCapFiles;
static_assert((kCapAll & kCapRaw) == 0, "kCapAll must not grant kCapRaw");
static_assert((kCapAll & kCapIntercept) == 0, "kCapAll must not grant kCapIntercept");
static_assert((kCapAll & kCapOverride) == 0, "kCapAll must not grant kCapOverride");
static_assert((kCapAll & kCapUserOrders) == 0, "kCapAll must not grant kCapUserOrders");
static_assert((kCapAll & kCapServices) == 0, "kCapAll must not grant kCapServices");
static_assert((kCapAll & ::fn::caps::kBenign) == ::fn::caps::kBenign,
              "kCapAll must carry every benign right");

// Все биты, включая kCapRaw (локальная разработка, подписанные владельцем).
inline constexpr uint64_t kCapAllRaw = kCapAll | kCapRaw;

// Политика по умолчанию для ModuleManager::LoadPlugin: kCapRaw включён в
// локальных и dev-сборках, выключен в релизных (FENTANYL_RELEASE_BUILD).
#if defined(FENTANYL_RELEASE_BUILD)
inline constexpr uint64_t kCapDefault = kCapAll;
#else
inline constexpr uint64_t kCapDefault = kCapAllRaw;
#endif

// Имя экспортируемого символа манифеста: `const uint64_t DotaPluginCaps`.
// Ноль/отсутствие = плагин сырых вербов не просит.
inline constexpr char kManifestSymbol[] = "DotaPluginCaps";

// SAM-175: `const uint64_t DotaPluginCapsOptional` — подмножество
// DotaPluginCaps, без которого плагин работает в сокращённом режиме
// (пользователь вправе его не выдавать, K-08). Отсутствие = всё required.
inline constexpr char kManifestOptionalSymbol[] = "DotaPluginCapsOptional";

// SAM-178 (plan_v3 K-15): `const uint32_t DotaPluginModes` — биты fn::kMode*
// из манифеста. Отсутствие экспорта = fn::kModeAny (legacy работает везде).
inline constexpr char kManifestModesSymbol[] = "DotaPluginModes";

// SAM-178 (plan_v3 K-01): `const char DotaPluginName[]` — имя плагина для
// dep-порядка загрузки. Отсутствие = stem имени файла (legacy без переимен).
inline constexpr char kManifestNameSymbol[] = "DotaPluginName";

// SAM-178 (plan_v3 K-01): `const char DotaPluginDeps[]` — зависимости
// "имя[>=версия],..." (грамматика fn::CheckManifest). Отсутствие/пусто =
// зависимостей нет. Все записи жёсткие (Need); неизвестные хосту имена —
// внешние сервисы, на порядок не влияют; цикл среди известных — отказ
// загрузки участников (E1019).
// Single-source rule: когда у плагина есть constexpr fn::Manifest,
// оба сырых экспорта обязаны повторять kManifest.name/kManifest.deps —
// зафиксировать через static_assert рядом с экспортами СТРОКОВЫМИ
// ЛИТЕРАЛАМИ: static_assert(fn::ManifestExportsMatch("<имя>", "<deps>",
// kManifest)). Читать сами dllexport-переменные (DotaPluginName,
// DotaPluginDeps) в static_assert нельзя: переменная с dllexport не
// является константным выражением (MSVC C2131) — дрейф литералов от
// экспортов ловит ревью, а не компилятор.
inline constexpr char kManifestDepsSymbol[] = "DotaPluginDeps";

// SAM-204 (plan_v3 M-01/M-18): `const char DotaPluginOrderLinks[]` — звенья
// конвейера приказов в порядке объявления (грамматика fn::CheckManifest:
// `name[:scope[/op]][:stage=S][:prio=N][:before=X][:after=Y],...`).
// Отсутствие/пусто = звеньев нет. Хост читает экспорт до выполнения кода
// (PreRead + LoadInto): битый текст — E1019, копия — в env, права и порядок —
// через CheckManifestLinks при загрузке (AuthorizeOrderLinks по выданным
// caps + ResolveOrder: дубликаты/рёбра/циклы). Single-source rule, как у
// имени/зависимостей: экспорт обязан повторять kManifest.order_links —
// зафиксировать через static_assert рядом с экспортом СТРОКОВЫМ ЛИТЕРАЛОМ:
// static_assert(fn::ManifestOrderLinksMatch("<links>", kManifest)).
inline constexpr char kManifestOrderLinksSymbol[] = "DotaPluginOrderLinks";

// What: предикат ошибки загрузки E1019 для экспорта звеньев — тот же код, что
// хост выполняет в LoadInto/PreRead: текст вне грамматики записей звеньев
// (см. fn::detail_manifest::IsOrderLinksList).
// Пустой текст (отсутствие звеньев, legacy без конвейера) — валиден.
// Возвращает текст ошибки или nullptr, когда экспорт чист.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *
ValidateManifestOrderLinks(std::string_view text) noexcept {
  if (text.empty())
    return nullptr;
  if (!::fn::detail_manifest::IsOrderLinksList(text))
    return "bad order link entry in plugin manifest (DotaPluginOrderLinks): "
           "want name[:scope[/op]][:stage=S][:prio=N][:before=X][:after=Y],...";
  return nullptr;
}

// What: предикат ошибки загрузки E1019 для бит режимов — тот же код, что
// хост выполняет в MapAndProtect: чужой бит в DotaPluginModes.
// fn::kModeAny (дефолт отсутствующего экспорта, legacy без переимен) —
// валидный wildcard, а не чужой бит.
// Возвращает текст ошибки или nullptr, когда маска чиста.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *ValidateManifestModes(uint32_t modes) noexcept {
  if (modes == ::fn::kModeAny)
    return nullptr;
  // modes 0 не разрешает ни один режим: модуль грузился бы вечно Suspended
  // без диагностики — это отказ загрузки, а не рабочий wildcard.
  if (modes == 0)
    return "empty mode mask in plugin manifest (DotaPluginModes): "
           "no host mode allowed, the module would stay Suspended forever";
  if ((modes & ~::fn::kModeKnownMask) != 0)
    return "unknown mode bit in plugin manifest (DotaPluginModes)";
  return nullptr;
}

// What: разрешены ли глаголы ордеров в режиме хоста (plan_v3 K-15, SAM-220):
// allow-list Match|Test — только там ордера имеют смысл (Test собирает их,
// не отправляя). Menu (мира нет) и Lobby (только выбор/бан через интерфейс,
// не глаголы ордеров), Demo и Spectate — отказ: Orders_SubmitTagged кодом,
// void-вербы дропаются молча. Ноль, kModeAny и мультибиты — тоже отказ
// (fail closed: хост хранит один бит, SetHostMode мультибиты режет).
// Единое правило для хоста и плагинов (обработчик OnModeChanged гасит
// подачу сам).
// Low-level: чистое сравнение битов, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr bool ModeAllowsOrders(uint32_t mode) noexcept {
  return mode == ::fn::kModeMatch || mode == ::fn::kModeTest;
}

// SAM-191 (plan_v3 K-09): `const uint32_t DotaPluginRestart` — сырое значение
// fn::RestartStrategy из манифеста (one_for_one/rest_for_one/one_for_all).
// Отсутствие экспорта = OneForOne (дефолт). Чужое значение — E1019.
inline constexpr char kManifestRestartSymbol[] = "DotaPluginRestart";

// SAM-230 (plan_v3 V-03): `const uint32_t DotaPluginEdition` — издание API
// из манифеста (fn::kCurrentEdition у новых плагинов). Отсутствие экспорта =
// legacy (0): грузится как раньше, без гейта изданий. Хост сверяет значение
// до выполнения кода: старое — отказ с командой `f3n migrate`, из будущего —
// отказ с требованием нового хоста. Single-source rule, как у имени:
// экспорт обязан повторять kManifest.edition — зафиксировать через
// static_assert(fn::ManifestEditionMatch(<литерал>, kManifest.edition)).
inline constexpr char kManifestEditionSymbol[] = "DotaPluginEdition";

// What: предикат ошибки загрузки E1019 для стратегии супервизии из манифеста.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *ValidateManifestRestart(uint32_t v) noexcept {
  if (v > 2)
    return "unknown restart strategy in plugin manifest (DotaPluginRestart): "
           "want 0 (one_for_one), 1 (one_for_all) or 2 (rest_for_one)";
  return nullptr;
}

// What: сырой экспорт DotaPluginRestart обязан повторять kManifest.restart.
// Хост читает стратегию только из экспорта (без выполнения кода плагина),
// поэтому экспорт инициализируется из манифеста:
//   DOTA_EXPORT_ATTR const uint32_t DotaPluginRestart =
//       static_cast<uint32_t>(kManifest.restart);
// Иначе объявленная стратегия и исполняемая молча расходятся (дефолт
// OneForOne). Сверка — static_assert у экспорта, как ManifestExportsMatch
// для имени/зависимостей (dllexport-переменная — не константное выражение,
// сравнить саму переменную нельзя, только литерал инициализатора).
// Low-level: чистое constexpr-сравнение, без вербов хоста.
// Cost: compile time only.
// Thread: compile time.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only.
// Source: —
// Since: —
constexpr bool ManifestRestartMatches(uint32_t restart_export,
                                      const ::fn::Manifest &m) noexcept {
  return restart_export == static_cast<uint32_t>(m.restart);
}

// SAM-175: право -> группы API (проверка при загрузке модуля).
//   kCapDraw -> kCapUI, kCapFiles -> kCapConfig (группы уже есть);
//   kCapNet/kCapRaw -> сами себе (общий бит);
//   остальные права -> 0: своей группы нет, их глаголы гейтятся битом
//     напрямую по дескриптору (nulling в LoadInto + import gate):
//     Order_Submit/Orders_SubmitTagged/Net_IssueStructuredOrder — kCapOrders;
//     Net_GetCurrentUserCmd/Orders_IsUnderManualOverride — kCapUserOrders;
//     Hook_Publish — kCapIntercept (инъекция чужих событий);
//     Hook_Subscribe открыт (cap 0): свои lifecycle-топики разрешены всем,
//       чужие отклоняются в вербе без kCapIntercept (IsLifecycleTopic);
//     Orders_ClaimUnit/Orders_IsUnitClaimedByOther — kCapOverride;
//     Service_Register*/Service_Query* — kCapServices (плюс declared);
//     Net_InterceptPacket — kCapNet (своя группа).
// What: группы API, которые открывает набор прав.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr uint64_t RightsToGroups(uint64_t rights) noexcept {
  uint64_t groups = 0;
  if ((rights & kCapDraw) != 0)
    groups |= kCapUI;
  if ((rights & kCapFiles) != 0)
    groups |= kCapConfig;
  if ((rights & kCapNet) != 0)
    groups |= kCapNet;
  if ((rights & kCapRaw) != 0)
    groups |= kCapRaw;
  return groups;
}

// What: предикат ошибки загрузки E1019 — тот же код, что хост выполняет в
// MapAndProtect: чужой бит в манифесте или optional вне required. Легаси
// групповые биты терпят и маскируют до подмножества (группы выдаёт только
// маска хоста), поэтому subset-проверка идёт по маскированным правам.
// Возвращает текст ошибки или nullptr, когда манифест чист.
// Low-level: чистый constexpr, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *ValidateManifestCaps(uint64_t required,
                                           uint64_t optional) noexcept {
  if (((required | optional) & ~(kCapKnownMask | kCapLegacyGroupMask)) != 0)
    return "unknown capability bit in plugin manifest "
           "(DotaPluginCaps/DotaPluginCapsOptional)";
  const uint64_t req = required & kCapKnownMask;
  const uint64_t opt = optional & kCapKnownMask;
  if ((opt & ~req) != 0)
    return "DotaPluginCapsOptional has bits outside DotaPluginCaps";
  return nullptr;
}

// Default quota for a freshly loaded COFF module (16 MiB, matches the
// historical global quota heap default in the host).
inline constexpr uint64_t kDefaultModuleQuotaBytes = 16ULL * 1024ULL * 1024ULL;

// Categories for the LookupSafeCoffExternal whitelist. Used for load-time
// logging, FentanylCoffCheckExternal diagnostics and Suite 21 coverage.
enum class ExternalCategory : uint32_t {
  Memory = 0,   // memcpy/memmove/memset/memcmp
  String = 1,   // strlen/strnlen/strcmp/strncmp
  Math = 2,     // hypotf/sqrtf/cosf/sinf/... (*f float math)
  Format = 3,   // snprintf/vsnprintf/_vsnprintf/__stdio_common_vsprintf
  Sentinel = 4, // _fltused/__std_terminate/_Xout_of_range/_Xlength_error/
                // _invalid_parameter_noinfo_noreturn/_invoke_watson/__chkstk/
                // atexit/__std_min_element_1/__std_min_1u
  CAlloc = 5,   // malloc/calloc/realloc/free + operator new/delete shims routed
                // through the owning module's quota heap
};

} // namespace dota::coff
