#pragma once

#include "dota/detail/abi_layout.hpp"
#include "dota/detail/bridge_def.hpp"
#include "dota/types.hpp"
#include <new>

namespace dota::detail {

// SAM-57: Jobs ABI v2 — новые вербы append-only (AGENTS.md §4: расширение
// таблицы только с инкрементом версии).
// Round-1: +Jobs_ParallelForEx (min_batch-подсказка п.5) → 0x0013.
// SAM-87: +pin/pin-count (ABI-отпечаток из DOTA_SDK_API_TABLE) → 0x0014.
// SAM-119: +Trace_ZoneBegin/Trace_ZoneEnd (зоны fn::Zone в трейс) → 0x0015.
// SAM-121: +Jobs_LastRejectReason (причина отказа Spawn/LaneSubmit) → 0x0015.
// SAM-129: +Reload_StashState/TakeState (перенос состояния при hot reload) →
// 0x0016.
// Merge SAM-119 + SAM-129: обе группы append-only (534 + 2 + 2 = 538) → 0x0017.
// SAM-124: +Snapshot_FilterUnits (fused SoA-фильтр, AVX2/SSE2 по cpuid) → 0x0018.
// Ветка SAM-136: +Data_FindHeroSpec/Data_FindAbilitySpec/Data_FindItemSpec/
// Data_FindGlobalSpec (host-canonical таблицы globals/game_database) → 0x0018.
// Merge SAM-124 + SAM-136: обе группы append-only (538 + 1 + 4 = 543) → 0x0019.
// SAM-136 round-1: +Data_LinkensPoppers/Data_ItemCastRange (тонкий reference
// plugin читает таблицы хоста без парсинга game_database) → 0x001A.
// SAM-136 round-2: +Data_FindThreatSpec/Data_RecipesFor/Data_TalentsFor/
// Data_FacetsFor/Data_FindFacet/Data_GlobalCount (дженерик-lookup'ы тонких TU,
// 555 + 6 = 561) → 0x001C.
// Ветка dev (SAM-127): +8 Inspector_* (инспекторы сущности и плагина) → 0x0018.
// Merge SAM-124 + SAM-127: обе группы append-only (539 + 8 = 547) → 0x0019.
// SAM-136 + SAM-U + dev: union (549 + 12 Data_* + 11 unsafe = 572) -> 0x001D.
// Порядок: Data_* (SAM-136), затем unsafe (SAM-U), оба append-only.
// SAM-174 (B2-8): +7 вербов памяти плагина (Mem_AllocTagged/LeakCount/LeakAt/
// ClassStats/AllocGuarded/FreeGuarded + Entity_CacheStats), 572 + 7 = 579.
// Раунд 1: вербы переехали под баннер [Group:Memory] (Memory 29.0 -> 29.1,
// Unsafe назад 29.0) + 3 новых (Mem_ModuleClassStats/Arena_AllocTagged/
// Entity_CacheStatsArm), 579 + 3 = 582.
// AGENTS.md §4 требует инкремента kCurrentApiVersion при расширении таблицы,
// а режим SAM-160 держит слово таблицы маркером мажора 29: закрыто явно —
// мажор заморожен (AbiMajor им же и проверяется), растёт младшее слово
// (ревизия 0x0000 -> 0x0001); эволюция групп по-прежнему едет их минорами.
// SAM-174 раунд 2: хвост [Group:Memory] (переезд вербов в конец таблицы,
// порядок — часть ABI) → ревизия 0x0002.
// SAM-164 (plan_v3 K-05): import-time cap gate + verb descriptors + dev
// thread-level checks (no signature change) -> 0x001E.
// Merge SAM-164 + SAM-174: мажор dev 0x001E + 10 хвостовых вербов
// [Group:Memory] (572 + 10 = 582) -> 0x001E'0001; мажор 30 совпадает с
// kAbiReleaseMajor, эволюция групп — их минорами (Memory 30.1).
// SAM-158: +Jobs_PoolStats (счётчики исполнителя в профиль) в конец таблицы
// (572 + 1 = 573) -> 0x001D0001. Индексы существующих вербов не сдвинуты.
// Merge с dev (SAM-160, per-group ABI): верб переехал под баннер [Group:Jobs]
// (это его логическая группа), эволюция едет минором Jobs 29.1; слово версии
// таблицы — снова маркер релиз-мажора 29, рост внутри мажора — в младшем
// слове (static_assert ниже требует major == kAbiReleaseMajor,
// пин-гейт — отличие от версии базы).
// SAM-158 round-2 (ревью): вставка под баннером Jobs сдвигала 36 вербов
// Reload/Inspector/Snapshot/Data/Unsafe и ломала legacy-плагины той же
// мажоры (DecideTableLoad: older indices stay valid). Верб физически снова
// последний (Appendix [Group:Jobs]: порядок отдельно, атрибуция группе по
// баннеру, гейт — tools/check_abi_groups.py); индексы существующих вербов
// снова не сдвинуты, версия и minor Jobs неизменны.
// SAM-164 (plan_v3 K-05): import-time cap gate + verb descriptors + dev
// thread-level checks (no signature change) -> 0x001E.
// SAM-175 (plan_v3 K-08): Service_* verbs gated on kCapServices (descriptor
// cap only, no signature change) -> 0x001E.1.
// Merge SAM-158 + SAM-164: релиз-мажор 30 из dev, верб-приложение SAM-158
// едет минором Jobs (30,1,0); слово версии — 0x001E0001 (мажор 30 +
// ревизия таблицы за один добавленный верб).
// SAM-175 K-08: per-verb caps (~170 rows, cap only, no signature) -> 0x001E0002.
// Merge SAM-174 + SAM-158 (оба на 0x001E0001): 582 верба + Jobs_PoolStats
// appendix = 583, обе добавки append-only (индексы базы стабильны) ->
// 0x001E'0002; группы Memory 30.1 + Jobs 30.1.
// SAM-174 round-1 (review): +Mem_AllocGuardedAt как Appendix [Group:Memory]
// (физически последний, индексы базы стабильны) -> 0x001E'0003;
// группа Memory 30.1 -> 30.2.
// Merge SAM-175 + SAM-174: union обеих сторон (584 верба: dev-хвост Memory +
// Jobs_PoolStats, HEAD-аннотации ~170 DOTA_VERB caps поверх общих строк;
// дескрипторы изменились относительно ОБЕИХ баз, сигнатуры хвоста + caps) ->
// 0x001E'0004; группы Memory 30.2 + Jobs 30.1.
// SAM-179 (plan_v3 K-12/K-13): +8 ядерных вербов (Io_Load/Write/Append/Flush
// + Timer_Arm/Cancel/CancelByOwner/AliveCount) как Appendix [Group:Runtime]
// (физический конец таблицы, атрибуция группе по тегу) -> 0x001E'0005;
// группа Runtime 30.0 -> 30.1. Настройки K-14 — поверх Io_*/Menu_* из
// fn/settings.hpp, вербов не требуют.
// SAM-179 review раунд 1: Timer_Arm + уровень колбэка K-13 (Game/Worker)
// в конце сигнатуры (порядок записей стабилен) -> 0x001E'0006.
// SAM-163: +3 верба наследования (Current/Boost/UnboostTask) в конец таблицы,
// minor Jobs 30.1 → 30.2. Итоговая цепочка от релиза 30: dev 0x001E0003 (584:
// Jobs_PoolStats + Memory-хвост SAM-174) -> +~170 DOTA_VERB caps (SAM-164 +
// SAM-175, только метаданные дескрипторов, сигнатуры те же) -> 0x001E0004
// (584; группы Memory 30.2 + Jobs 30.1) -> +3 верба наследования SAM-163 в
// самый конец (584-586, индексы базы стабильны) -> 0x001E0006; группы
// Jobs 30.2 + Memory 30.2 (пин 0x7D542465 при 587: caps — метаданные вне
// троек ret|name|args). Промежуточная попытка поверх 0x001E0003 без caps
// давала 0x001E0005 — superseded вливанием caps (попыткой 2).
// SAM-189 (plan_v3 R-08 wave-1): level inventory for 395 verbs (Any/Game/
// Draw); no signature or layout change — patch bump 0x001E0006 -> 0x001E0007.
// Merge SAM-179 + dev SAM-163 (this merge, union): 584 базы + 3 Jobs
// appendix (584-586) + 8 Runtime appendix (587-594) = 595; состав строк
// отличается от ОБЕИХ родительских 0x001E'0006 -> 0x001E'0007; группы
// Jobs 30.2 + Memory 30.2 + Runtime 30.1.
// Merge SAM-189 + dev SAM-179/SAM-163 (this merge, union): HEAD-уровень
// 0x001E'0007 (только DOTA_VERB-аннотации поверх 587 вербов) + dev-уровень
// 0x001E'0008 (merge 595 + 3 хоткей-верба = 598); состав дескрипторов
// отличается от ОБЕИХ родительских -> 0x001E'0009 (тройки ret|name|args,
// порядок и пин 0x324EB8C6 при 598 — как в dev; от HEAD взяты только
// метаданные-уровни 3 Jobs-вербов).
// SAM-208 (plan_v3 A-19): +uint64_t chain_id в хвост FlightRecordEntry
// (цепочка «событие → решение → ордер»); сигнатуры вербов те же, поэтому
// пин/счётчик не меняются — только ревизия таблицы 0x001E'000A -> 0x001E'000B.
// SAM-195 (plan_v3 R-21/F-24/B2-9): +2 верба Appendix [Group:Jobs]
// (Exec_EnqueueGame/Exec_EnqueuePool, группа Jobs 30.3) -> 0x001E'000B.
// SAM-195 round 2: +1 верб Appendix [Group:Jobs] (Exec_EnqueueIdle,
// группа Jobs 30.3 -> 30.4) -> 0x001E'000C.
// Merge SAM-208 + dev SAM-195 (this merge, union): HEAD chain_id —
// метаданные записи (троек ret|name|args не касается, пин/счётчик те же)
// + dev 3 Exec-верба Appendix [Group:Jobs] (пин 0x768DEC4A при 602 —
// как в dev); состав дерева отличается от ОБЕИХ родительских
// 0x001E'000B/0x001E'000C -> 0x001E'000D; группы Jobs 30.4 +
// Memory 30.2 + Runtime 30.1.
// SAM-216 (plan_v3 B3-24, волна 3): удалены старые имена SDK-поверхности —
// CEntity::Health/MaxHealth (единственные имена Hp()/MaxHp),
// CEntity::GetOwner (единственное имя Owner()),
// CModifier::GetAbility/GetCaster/GetParent/GetName (единственные имена
// Ability()/Caster()/Parent()/Name()), CAbility::IsReady (канон Ready() для
// способностей, IsCastable() для предметов), dota::Clocks::Game/Engine/Real
// (канон GameRules-вербы и вербы часов пула),
// Watchdog::SetBudgetUs (понятие удалено, Q-30),
// orders::SubmitAsync и draft::Draft::SubmitAsync (канон
// Draft::Submit()/Ticket Started()/Done()/dota::Send), ручная сборка
// orders::OrderBuilder в плагинах (канон draft-фабрики; сам struct —
// транспортное ядро Submit/Draft/Ticket::ToBuilder),
// World::LocalHero/Me()/Me<T>/Heroes/Creeps/LaneCreeps/NeutralCreeps/Towers/
// Buildings/OfClass/ControllableUnits/Couriers (канон Entities/GetLocal),
// World::Snapshot (канон SnapshotAcquire, то же тело),
// World::EnemyHeroes (вызовов не было),
// World::Trees/TempTrees/Runes/DroppedItems/Thinkers/Wards/Watchers/
// LotusPools/WisdomShrines/TwinGates/Tormentors и World::detail_q (замены —
// dota::q::Trees()/Wards()/Thinkers()/Watchers()/LotusPools()/WisdomShrines()/
// TwinGates()/Tormentors(), dota::q::Runes()/RuneValues(), dota::q::Items()).
// Верб Watchdog_SetBudgetUs удалён из таблицы (состав и порядок остального —
// те же, новый пин 0x8FAB09BF при 601); слово версии — след ломающего
// удаления -> 0x001E'000F.
// SAM-217 (U-03/R-16): +Inspector_PublishTaskStack Appendix [Group:Inspector]
// (30.1): task async stack reaches the host Tasks window/snapshot -> revision
// 0x000F -> 0x0010 (602 verbs).
// SAM-31: +Trackers_GetLastDamage Appendix [Group:Umbrella] (30.1): attributed
// damage event (attacker/inflictor/damagebits) from entity_hurt -> revision
// 0x0010 -> 0x0011 (603 verbs).
// SAM-34: +Events_PostPing/Events_CopyPings/Events_CopySounds/Sound_Play
// Appendix [Group:Umbrella] (30.2): ping/sound read rings + sound emit ->
// revision 0x0011 -> 0x0012 (607 verbs).
inline constexpr uint32_t kCurrentApiVersion = 0x001E'0012u;

// SAM-160 (plan_v3 V-02): the table version word stays the release major
// marker; per-group evolution rides DOTA_ABI_GROUPS minors in bridge_def.hpp.
static_assert(abi::AbiMajor(kCurrentApiVersion) == abi::kAbiReleaseMajor,
              "SAM-160 V-02: table major and group release major diverged");

// SAM-87: compile-time ABI-отпечаток: FNV-1a по строкам "ret|name|args"
// каждого X-записа в порядке таблицы. Покрывает имена, сигнатуры и порядок;
// любое расширение — только через X-Macro (AGENTS.md п.4).
#define DOTA_API_PIN_ENTRY(ret, name, args) dota::Hash(#ret "|" #name "|" #args),
inline constexpr uint32_t kApiPinSeeds[] = {DOTA_SDK_API_TABLE(DOTA_API_PIN_ENTRY)};
#undef DOTA_API_PIN_ENTRY
constexpr uint32_t ApiPinCombine(const uint32_t *seeds, size_t n) {
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < n; ++i) {
    h ^= seeds[i];
    h *= 16777619u;
  }
  return h;
}
inline constexpr uint32_t kApiPin =
    ApiPinCombine(kApiPinSeeds, sizeof(kApiPinSeeds) / sizeof(kApiPinSeeds[0]));
inline constexpr uint32_t kApiCount = static_cast<uint32_t>(
    sizeof(kApiPinSeeds) / sizeof(kApiPinSeeds[0]));
// SAM-87: hex-пин закреплён литералом (== recomputed 0x85EAC6E4 при 561
// записи: union веток SAM-136 и dev в merged bridge_def.hpp + round-2);
// static_assert сравнивает с литералом и ловит дрейф таблицы. При изменении
// таблицы обновить ОБА литерала, kPinnedApiPin и версию (AGENTS.md п.4);
// `just verify` печатает пересчитанный pin.
// SAM-136 round-2 → 0x85EAC6E4 при 561; merge с dev (SAM-U unsafe +11) → 0xEE02C372 при 572;
// SAM-174 (B2-8, +7 вербов памяти в конце таблицы) → 0x1D51B5FB при 579.
// SAM-174 раунд 1: вербы под [Group:Memory], +Mem_ModuleClassStats/
// Arena_AllocTagged/Entity_CacheStatsArm → 0x19222298 при 582.
// SAM-174 раунд 2: те же 10 вербов памяти переехали в хвостовой
// [Group:Memory] tail (append-only, индексы базы стабильны) → 0xD2E39A08
// при 582 (порядок записей — часть ABI, смена порядка меняет пин).
// Merge SAM-164: DOTA_VERB-аннотации и мажор 30 пин не меняют (метаданные —
// вне троек (ret, name, args)) → 0xD2E39A08 при 582.
// История пинов: 0x2DC326E8 при 536 (SAM-119 Trace_ZoneBegin/End) +
// 0x5E3A71A1 при 536 (SAM-129 Reload_StashState/TakeState) → 0x18D941EA
// при 538 (merge SAM-119 + SAM-129; порядок в конце таблицы: сначала Trace,
// затем Reload); далее ветка SAM-136: 0xFD7EA021 при 543 → 0xCF48B178 при 545
// (round-1, +2 верба Data_* в конце таблицы); ветка dev: 0x484CF6BF при 547
// (SAM-124 + SAM-127) → 0x4955B07B при 549 (SAM-127 round 2,
// +Inspector_GetPluginCount/At); merge обеих веток → 0x7A1C53E9 при 555;
// SAM-136 round-2 (+6 вербов Data_* в конце таблицы) → 0x85EAC6E4 при 561.
// SAM-158 (+Jobs_PoolStats в конец таблицы) → 0x81D59FAB при 573.
// SAM-163 (+Jobs_CurrentTask/Jobs_BoostTask/Jobs_UnboostTask в конец таблицы,
// группа Jobs minor 1 → 2) → 0xD612C9F6 при 576.
// Merge с dev (SAM-160): верб под баннером [Group:Jobs] (порядок сменился) → 0x73D7F017 при 573.
// SAM-158 round-2 (ревью): верб физически снова последний через
// Appendix [Group:Jobs] (тот же порядок, что до merge) → 0x81D59FAB при 573.
// Merge SAM-174 + SAM-158: 10 вербов [Group:Memory] tail + Jobs_PoolStats
// appendix (порядок: Memory tail, затем Jobs последним) → 0x35E3D189 при 583.
// SAM-174 round-1 (review): +Mem_AllocGuardedAt как Appendix [Group:Memory]
// (физически последний) → 0xD2E4181E при 584.
// SAM-174 review раунд 1 (append-only): 10 вербов Memory tail переехали за
// Jobs_PoolStats единым Appendix [Group:Memory] (Jobs_PoolStats снова 572,
// как на базе; порядок записей — часть ABI) → 0xCF39A55A при 584.
// SAM-179 (+8 вербов Appendix [Group:Runtime] в конце таблицы, порядок базы
// стабилен) → 0x62BBB98F при 592.
// SAM-179 review раунд 1 (Timer_Arm + uint8_t level) → 0x1CAD09F2 при 592.
// Merge SAM-163 + SAM-174: Jobs_PoolStats(572) + 11 Memory (573-583) + Jobs_Current/Jobs_Boost/Jobs_Unboost (584-586) -> 0x7D542465 при 587.
// Merge SAM-179 + dev SAM-163 (this merge, union): 3 Jobs (584-586) +
// 8 Runtime (587-594) -> 0xAD26B151 при 595.
// SAM-179 review раунд 2: +3 хоткей-верба Appendix [Group:Runtime]
// (Menu_GetHotkeyVk/Mode/SetHotkey: kind=4 хранит vk/key_mode отдельно от
// ival; физически последние, индексы базы стабильны) -> 0x324EB8C6 при 598;
// группа Runtime 30.1 -> 30.2.
// SAM-191 review раунд 3: +1 верб Appendix [Group:Arch]
// (Supervision_ReportComponentFault: репорт сбоя компонента в лестницу;
// группа Arch 30.0 -> 30.1) -> 0xC06F730A при 599 (пин пересчитан
// скриптом /tmp/pin_check.py: метод сверен — воспроизводит 0x324EB8C6
// на 598 вербах до изменения).
// SAM-195 (plan_v3 R-21/F-24/B2-9): +2 верба Appendix [Group:Jobs]
// (Exec_EnqueueGame/Exec_EnqueuePool: диспетч исполнителей в хосте;
// группа Jobs 30.2 -> 30.3) -> 0x64854A16 при 601 (пин пересчитан тем же
// скриптом: метод воспроизводит 0xC06F730A на 599 вербах до изменения).
// SAM-195 round 2: +1 верб Appendix [Group:Jobs] (Exec_EnqueueIdle,
// группа Jobs 30.3 -> 30.4) -> 0x768DEC4A при 602 (тот же метод:
// воспроизводит 0x64854A16 на 601 вербе до изменения).
// SAM-216 (plan_v3 B3-24, волна 3): -1 верб Watchdog_SetBudgetUs (понятие
// бюджетов удалено, Q-30; удаление mid-table сдвигает индексы хвоста —
// именно поэтому слово версии и пин бампятся, legacy-плагины той же мажоры
// отсекаются пином) -> 0x8FAB09BF при 601 (тот же метод: воспроизводит
// 0x768DEC4A на 602 вербах до изменения).
// SAM-31: +Trackers_GetLastDamage (603 verbs) -> 0x07C27144 (same method:
// reproduces 0x6FAC6FA8 on 602 verbs before the change).
// SAM-34: +Events_PostPing/Events_CopyPings/Events_CopySounds/Sound_Play
// (607 verbs) -> 0x821BAB34 (same method: reproduces 0x07C27144 on 603 verbs
// before the change).
inline constexpr uint32_t kPinnedApiPin = 0x821BAB34u;
inline constexpr uint32_t kPinnedApiCount = 607u;
static_assert(kApiPin == 0x821BAB34u,
              "DOTA_SDK_API_TABLE drifted: refresh kPinnedApiPin and bump "
              "kCurrentApiVersion (AGENTS.md p.4)");
static_assert(kApiCount == 607u,
              "DOTA_SDK_API_TABLE drifted: refresh kPinnedApiCount and bump "
              "kCurrentApiVersion (AGENTS.md p.4)");

struct CoreApiTable {
  uint32_t version = kCurrentApiVersion;
  uint32_t pin = kApiPin;
#define DOTA_GEN_API_FIELD(ret, name, args) ret(*name) args = nullptr;
  DOTA_SDK_API_TABLE(DOTA_GEN_API_FIELD)
#undef DOTA_GEN_API_FIELD
};

inline const CoreApiTable *g_Api = nullptr;
inline uint64_t g_PluginOwnerToken = 0;

} // namespace dota::detail

namespace dota {

inline ScreenPoint Vec3::ToScreen() const noexcept {
  if (!detail::g_Api || !detail::g_Api->Render_WorldToScreen)
    return {};
  return detail::g_Api->Render_WorldToScreen(*this);
}

// Compatibility reflection/data/event interfaces built directly over
// CoreApiTable
struct IReflectionApi {
  bool (*IsA)(Handle obj, Hash32 module_hash, Hash32 class_hash) = nullptr;
  bool (*ReadPath)(Handle root, Hash32 module_hash,
                   std::span<const Hash32> field_chain, void *out_bytes,
                   size_t expected_size) = nullptr;
  bool (*WriteClientPath)(Handle root, Hash32 module_hash,
                          std::span<const Hash32> field_chain,
                          const void *src_bytes, size_t size) = nullptr;
  size_t (*GetContainerSize)(Handle root, Hash32 module_hash,
                             std::span<const Hash32> field_chain) = nullptr;
  bool (*ReadContainerElement)(Handle root, Hash32 module_hash,
                               std::span<const Hash32> field_chain,
                               size_t index, void *out_bytes,
                               size_t elem_size) = nullptr;
};

struct IDataDrivenApi {
  float (*EvalAbilitySpecial)(Handle ability_or_item, Hash32 key_hash,
                              int32_t level_override) = nullptr;
  Hash32 (*GetRuntimeNameHash)(Handle obj) = nullptr;
  std::string_view (*GetRuntimeName)(Handle obj) = nullptr;
};

using EventCallback = Enum::Flow (*)(void *user_ctx, const void *event_payload,
                                     size_t payload_size);

struct IEventBusApi {
  uint64_t (*Subscribe)(TopicId topic, EventCallback cb, void *user_ctx,
                        int32_t priority) = nullptr;
  void (*Unsubscribe)(uint64_t sub_id) = nullptr;
  Enum::Flow (*Publish)(TopicId topic, const void *payload,
                        size_t payload_size) = nullptr;
};

struct HostContext {
  uint32_t abi_version = detail::kCurrentApiVersion;
  const IReflectionApi *reflect = nullptr;
  const IDataDrivenApi *data = nullptr;
  const IEventBusApi *events = nullptr;

  Handle (*GetSingleton)(Hash32 singleton_name_hash) = nullptr;
  size_t (*FindEntitiesByClass)(Hash32 module_hash, Hash32 base_class_hash,
                                std::span<Handle> out_handles) = nullptr;
  bool (*RegisterService)(Hash64 service_id, const void *api_table) = nullptr;
  const void *(*QueryService)(Hash64 service_id) = nullptr;
};

inline const HostContext *g_Host = nullptr;

namespace detail {

inline IReflectionApi g_CompatReflect{};
inline IDataDrivenApi g_CompatData{};
inline IEventBusApi g_CompatEvents{};
inline HostContext g_CompatHost{};

inline void InitCompatHost(const CoreApiTable *api) noexcept {
  g_Api = api;
  g_PluginOwnerToken =
      api ? reinterpret_cast<uint64_t>(&g_PluginOwnerToken) : 0ULL;
  if (!api) {
    g_Host = nullptr;
    return;
  }
  g_CompatReflect.IsA = api->Schema_IsA;
  g_CompatReflect.ReadPath = api->Schema_ReadField;
  g_CompatReflect.WriteClientPath = api->Schema_WriteClientField;
  g_CompatReflect.GetContainerSize = api->Schema_GetContainerSize;
  g_CompatReflect.ReadContainerElement = api->Schema_ReadContainerElem;

  g_CompatData.EvalAbilitySpecial = api->Data_EvalAbilitySpecial;
  g_CompatData.GetRuntimeNameHash = api->Data_GetRuntimeNameHash;
  g_CompatData.GetRuntimeName = api->Entity_GetUnitName;

  g_CompatEvents.Subscribe = api->Hook_Subscribe;
  g_CompatEvents.Unsubscribe = api->Hook_Unsubscribe;
  g_CompatEvents.Publish = api->Hook_Publish;

  g_CompatHost.abi_version = api->version;
  g_CompatHost.reflect = &g_CompatReflect;
  g_CompatHost.data = &g_CompatData;
  g_CompatHost.events = &g_CompatEvents;
  g_CompatHost.GetSingleton = api->GameRules_GetSingleton;
  g_CompatHost.FindEntitiesByClass = api->Schema_FindEntitiesByClass;
  g_CompatHost.RegisterService = api->Service_Register;
  g_CompatHost.QueryService = api->Service_Query;

  g_Host = &g_CompatHost;
}

} // namespace detail
} // namespace dota

#if defined(DOTA_BUILD_COFF) || defined(DOTA_TARGET_COFF)

inline void *CoffAllocImpl(std::size_t sz, std::size_t al) noexcept {
  if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaAlloc) {
    return ::dota::detail::g_Api->Crt_QuotaAlloc(sz, al);
  }
  return ::dota::detail::g_Api ? ::dota::detail::g_Api->Mem_Alloc(sz, al)
                               : nullptr;
}
inline void CoffFreeImpl(void *p, std::size_t sz, std::size_t al) noexcept {
  if (!p || !::dota::detail::g_Api)
    return;
  if (::dota::detail::g_Api->Crt_QuotaFree) {
    ::dota::detail::g_Api->Crt_QuotaFree(p, sz, al);
  } else if (::dota::detail::g_Api->Mem_Free) {
    ::dota::detail::g_Api->Mem_Free(p);
  }
}

// Default new must honour __STDCPP_DEFAULT_NEW_ALIGNMENT__ (16 on x64);
// MSVC max_align_t is 8, which broke cmpxchg16b members (fn::AtomicCell).
inline void *operator new(std::size_t sz) {
  return CoffAllocImpl(sz, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void *operator new(std::size_t sz, std::align_val_t al) {
  return CoffAllocImpl(sz, static_cast<std::size_t>(al));
}
inline void *operator new[](std::size_t sz) {
  return CoffAllocImpl(sz, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void *operator new[](std::size_t sz, std::align_val_t al) {
  return CoffAllocImpl(sz, static_cast<std::size_t>(al));
}
inline void operator delete(void *p) noexcept {
  CoffFreeImpl(p, 0, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void operator delete(void *p, std::size_t sz) noexcept {
  CoffFreeImpl(p, sz, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void operator delete(void *p, std::align_val_t al) noexcept {
  CoffFreeImpl(p, 0, static_cast<std::size_t>(al));
}
inline void operator delete[](void *p) noexcept {
  CoffFreeImpl(p, 0, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void operator delete[](void *p, std::size_t sz) noexcept {
  CoffFreeImpl(p, sz, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
inline void operator delete[](void *p, std::align_val_t al) noexcept {
  CoffFreeImpl(p, 0, static_cast<std::size_t>(al));
}

#endif
