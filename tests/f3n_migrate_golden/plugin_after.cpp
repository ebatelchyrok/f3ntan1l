// migrate_probe (f3n migrate golden fixture, SAM-230 / plan_v3 V-03/V-04).
// Edition 1 input, edition 2 output; the codemod keeps comments and strings.
// AGENTS.md: typed ids, typed units, no std containers, no exceptions/RTTI.
#include <dota/omni.hpp>

#include <dota/systems.hpp>
#include <fn/test.hpp>

using namespace dota;
using namespace dota::literals;

struct MigrateProbe {
  struct Config {
    config::Toggle enabled{true};
    config::Slider<Distance> search_radius{900_u, 300_u, 1500_u};
  } cfg;

  // Отложенный ордер из Think: однослотный stash из тривиалов.
  // fn::Vec здесь запрещён: состояние с cfg проходит
  // WireReloadedState/reflect, а kFieldInstance<T> требует literal
  // (у fn::Vec не-constexpr деструктор; Limit CarryStashedBranches
  // в dota/reload.hpp — очереди не carried).
  OrderEvent pending_ev_{};
  bool has_pending_ = false;

  size_t PendingSize() const noexcept { return has_pending_ ? 1 : 0; }

  void StageOrder(const OrderEvent &ev) noexcept {
    pending_ev_ = ev;
    has_pending_ = true;
  }

  void Think(dota::Tick<dota::TickPhase::Think>, dota::WorldView &w) {
    if (!cfg.enabled.Get()) return;
    dota::CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return;
    fn::Sleeper gate;
    (void)gate;
    for (dota::CHero foe : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {
      (void)foe;
    }
    auto snap = SnapshotAcquire();
    (void)snap;
    auto hp = me.Hp().ValueOr(0) + me.MaxHp().ValueOr(0);
    (void)hp;
    (void)w;
    // World::Heroes() in a comment stays.
    const char *s = "World::Heroes() in a string stays.";
    (void)s;
  }

  void FormOnKill(const ev::Killed &e) {
    (void)e;
  }
  dota::On<ev::Killed, &MigrateProbe::FormOnKill, dota::policy::Latest> form_on_kill_{};
  bool FormInit() { return true; }
  void FormShutdown() { }

  void Orders(Tick<TickPhase::Orders>, WorldView &) {
    if (!has_pending_) return;
    has_pending_ = false;
    // Маяк уже Orders: SubmitPhased выдаёт сразу, очередь не нужна.
    fn::Vec<OrderEvent, 4> sink{};
    PhaseGate::SubmitPhased(pending_ev_, sink);
  }

  bool OnLoad() { return FormInit(); }
  void OnUnload() {
    FormShutdown();
    has_pending_ = false;
  }
};

inline constexpr auto kPluginDesc = Plugin<MigrateProbe>{.name = "migrate_probe", .lane_weight = 1};

// Манифест плагина (SAM-175, plan_v3 K-03/K-08): имя, версия, права.
// Хост читает DotaPluginCaps/DotaPluginCapsOptional без выполнения кода;
// caps_optional — права, без которых плагин работает в сокращённом режиме.
inline constexpr fn::Manifest kPluginManifest{
    .name = "migrate_probe",
    .version = {0, 1, 0},
    .caps_required = fn::caps::kCapOrders,
    .caps_optional = 0,
    .edition = 2,
};
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kPluginManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kPluginManifest.caps_optional;
// Single-source (fn/manifest.hpp): сырые экспорты повторяют kPluginManifest.
DOTA_EXPORT_ATTR const char DotaPluginName[] = "migrate_probe";
DOTA_EXPORT_ATTR const char DotaPluginDeps[] = "";
static_assert(fn::ManifestExportsMatch("migrate_probe", "", kPluginManifest),
              "manifest/name drift: keep DotaPluginName/Deps in sync");
// SAM-230 (plan_v3 V-03): издание API из манифеста; хост сверяет до
// выполнения кода и отказывает чужому с командой `f3n migrate`.
DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 2;
static_assert(fn::ManifestEditionMatch(2, kPluginManifest.edition),
              "manifest/edition drift: keep DotaPluginEdition in sync");

DOTA_EXPORT_ATTR bool DotaPluginEntry(const dota::detail::CoreApiTable *api,
                                      dota::PluginCallbacks *out_cb) {
  return dota::PluginEntry(api, out_cb, kPluginDesc);
}

// SAM-160: группы вербов образа (DOTA_SCRIPT* ставит то же самое макросом).
DOTA_EXPORT_ATTR const char
    DotaPluginAbiRequires[] = DOTA_ABI_REQUIRES_DEFAULT_LITERAL;

namespace {
void SmokeEnabled(fn::test::Ctx &ctx) {
  fn::test::Expect(ctx, true);
}
inline constexpr fn::test::Case kPluginCases[] = {
    fn::test::MakeCase<SmokeEnabled>("smoke enabled"),
};
}  // namespace

inline constexpr fn::test::Suite kTests{"migrate_probe", kPluginCases};
