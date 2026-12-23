// Clean .obj/.dll plugin example: fn::-only, DIRECT+COFF, Zero-Hardcode.
//
// Shows the canonical building blocks in one place:
//   typed config (Distance/Duration/Health) parsed once via fn::ParseKvOrJson,
//   periodic diagnostics throttled by fn::Sleeper on scratch memory,
//   fn::FlatMap / fn::RingBuffer / fn::EnumFlags state, no std containers,
//   typed domain query (World::Heroes chain) + items::Sheepstick hex.
// No syntactic macros, no exceptions/RTTI, no host internals, no magic strings.

#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

enum class DefenseFlags : uint32_t {
  None = 0,
  ReadyHex = 1u << 0,
  TrackPos = 1u << 1,
  ParseCfg = 1u << 2,
};

struct DefenseConfig {
  Distance log_scan_radius = 1500_u;
  Distance max_range = 1000_u;
  Duration log_interval = 2.0_s;
  Duration cast_throttle = 80_ms;
  Health hp_cut = 1800_hp;
};

} // namespace

class CleanModExample {
  static constexpr size_t kHistoryCapacity = 8;

  DefenseConfig cfg_{};
  fn::FlatMap<uint32_t, float> last_seen_hp_{};
  fn::Sleeper cast_throttle_{};
  fn::Sleeper log_throttle_{};
  fn::RingBuffer<Vec3, kHistoryCapacity> pos_history_{};
  fn::EnumFlags<DefenseFlags> flags_{DefenseFlags::ReadyHex};

  void ApplyStaticConfig() {
    if (!flags_.Has(DefenseFlags::ParseCfg))
      return;
    flags_.Remove(DefenseFlags::ParseCfg);
    // Parsed once; values are copied out, the scratch nodes are not stored.
    constexpr std::string_view kCfg = R"({ "max_range": 1000, "hp_cut": 1800 })";
    fn::KvNode *root = fn::ParseKvOrJson(kCfg);
    if (!root)
      return;
    if (const fn::KvNode *r = root->Get("max_range"))
      cfg_.max_range = Distance{r->AsFloat(cfg_.max_range.units)};
    if (const fn::KvNode *h = root->Get("hp_cut"))
      cfg_.hp_cut =
          Health{static_cast<int32_t>(h->AsFloat(static_cast<float>(cfg_.hp_cut.value)))};
  }

public:
  bool OnLoad() {
    flags_.Set(DefenseFlags::TrackPos);
    flags_.Set(DefenseFlags::ParseCfg);
    ApplyStaticConfig();
    return true;
  }

  void OnUnload() {
    // FlatMap/RingBuffer/Sleepers clean themselves up; the host sweeps
    // subscriptions and owner jobs. Nothing manual to release here.
    flags_.Clear();
  }

  void OnUpdate() {
    if (!script::Playing())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;

    if (flags_.Has(DefenseFlags::TrackPos))
      pos_history_.Push(me.Pos().ValueOr(Vector{}));

    // 1. Periodic diagnostic on scratch memory, no heap allocations.
    if (log_throttle_.TryAcquire(cfg_.log_interval)) {
      fn::TempVec<Vec3, kHistoryCapacity> trail;
      for (const Vec3 &wp : pos_history_)
        trail.Push(wp);

      const size_t nearby_count = ::dota::Entities::Heroes()
                              .EnemiesOf(me)
                              .Alive()
                              .NotDormant()
                              .ExcludeIllusions()
                              .InRadiusOf(me, cfg_.log_scan_radius)
                              .Size();

      fn::StrBuf<128> msg;
      msg << "Active enemies near: " << static_cast<uint32_t>(nearby_count)
          << " trail=" << static_cast<uint32_t>(trail.Size());
      Log::Info(msg.View());
    }

    // 2. Typed domain query + Sheepstick hex on the softest target in range.
    if (!flags_.Has(DefenseFlags::ReadyHex))
      return;
    if (!me.CanCastSpells() || !me.CanUseItems())
      return;

    auto enemies = ::dota::Entities::Heroes()
                       .EnemiesOf(me)
                       .Alive()
                       .NotDormant()
                       .ExcludeIllusions()
                       .InRadiusOf(me, cfg_.max_range);
    auto pick = enemies.LowestEffectiveHP(Enum::DamageType::Magical);
    if (!pick.HasValue())
      return;
    if (!cast_throttle_.TryAcquire(cfg_.cast_throttle))
      return;

    CHero target = *pick;
    last_seen_hp_.InsertOrAssign(static_cast<uint32_t>(target.Index()),
                                 static_cast<float>(target.Hp().ValueOr(0)));
    if (target.Hp().ValueOr(0) > cfg_.hp_cut.value)
      return;
    if (auto hex = me.Item<items::Sheepstick>()) {
      if (hex->CanCastOn(target))
        hex->CastOn(target, {.prio = Enum::OrderPriority::ComboCast});
    }
  }
};

DOTA_SCRIPT(CleanModExample)
