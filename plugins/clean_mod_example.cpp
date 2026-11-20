#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

enum class DefenseFlags : uint32_t {
    None      = 0,
    ReadyHex  = 1u << 0,
    TrackPos  = 1u << 1,
    ParseCfg  = 1u << 2,
};

struct DefenseConfig {
    Distance log_scan_radius = 1500_u;
    Distance max_range       = 1000_u;
    Duration log_interval    = 2.0_s;
    Duration cast_throttle   = 80_ms;
    Health   hp_cut          = 1800_hp;
};

} // namespace

class CleanModExample {
    static constexpr size_t kHistoryCapacity = 8;

    DefenseConfig                             cfg_{};
    nx::FlatMap<uint32_t, float>              last_seen_hp_{};
    nx::Sleeper                               cast_throttle_{};
    nx::RingBuffer<Vec3, kHistoryCapacity>    pos_history_{};
    nx::EnumFlags<DefenseFlags>               flags_{DefenseFlags::ReadyHex};

public:
    bool OnLoad() {
        flags_.Set(DefenseFlags::TrackPos);
        flags_.Set(DefenseFlags::ParseCfg);
        return true;
    }

    void OnUpdate() {
        CHero me = World::LocalHero();
        if (!me || !me.IsAlive()) return;

        if (flags_.Has(DefenseFlags::TrackPos)) {
            pos_history_.Push(me.GetAbsOrigin());
        }

        // 1. Periodic diagnostic in ScratchArena
        NX_ONCE_EVERY(cfg_.log_interval) {
            nx::StrBuf<128> msg;
            msg << "Active enemies near: "
                << static_cast<uint32_t>(me.GetHeroesInRadius(cfg_.log_scan_radius).size());
            Log::Info(msg.View());

            auto sv = sdk::FormatTemp("Quota used: %zu bytes",
                                      detail::g_Api && detail::g_Api->Crt_GetQuotaUsedBytes
                                          ? detail::g_Api->Crt_GetQuotaUsedBytes()
                                          : 0);
            Log::Debug(sv);
        }

        // 2. Parse dynamic config into typed DefenseConfig (0 heap allocations)
        if (flags_.Has(DefenseFlags::ParseCfg)) {
            if (auto* parsed = nx::ParseKvOrJson(R"({ "max_range": 1000, "hp_cut": 1800.0 })")) {
                if (auto* r = parsed->Get("max_range")) {
                    cfg_.max_range = Distance{static_cast<float>(r->AsInt(static_cast<int64_t>(cfg_.max_range.units)))};
                }
                if (auto* h = parsed->Get("hp_cut")) {
                    cfg_.hp_cut = Health{static_cast<int32_t>(h->AsFloat(static_cast<double>(cfg_.hp_cut.value)))};
                }
            }
        }

        // 3. Collect temporary waypoints via sdk::TempVector
        sdk::TempVector<Vec3, kHistoryCapacity> trail;
        for (const Vec3& wp : pos_history_) {
            trail.Push(wp);
        }

        // 4. Typed domain query + Sheepstick hex
        if (flags_.Has(DefenseFlags::ReadyHex) && me.CanCastSpells() && me.CanUseItems()) {
            World::Heroes()
                .Enemies()
                .Alive()
                .NotDormant()
                .ExcludeIllusions()
                .InRadiusOf(me, cfg_.max_range)
                .LowestEffectiveHP(Enum::DamageType::Magical)
                .Filter([&](CHero) { return cast_throttle_.TryAcquire(cfg_.cast_throttle); })
                .Tap([&](CHero target) {
                    last_seen_hp_.InsertOrAssign(
                        static_cast<uint32_t>(target.Index()), static_cast<float>(target.Health()));
                    if (auto hex = me.Item<items::Sheepstick>(); hex && hex->CanCastOn(target)) {
                        hex->CastOn(target, Enum::OrderPriority::ComboCast);
                    }
                });
        }
    }
};

DOTA_SCRIPT(CleanModExample)