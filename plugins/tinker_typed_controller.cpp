#include <dota/omni.hpp>

#include <type_traits>

using namespace dota;
using namespace dota::literals;

// Compile-time guarantees: zero vtable overhead, strict cast modes, strict physical units
static_assert(sizeof(items::BlinkDagger) == sizeof(Handle));
static_assert(sizeof(items::Sheepstick) == sizeof(Handle));
static_assert(sizeof(abilities::TinkerRearm) == sizeof(Handle));

template <typename T>
concept HasCastAt = requires(T x, WorldPos p) { x.CastAt(p); };
template <typename T>
concept HasCastOn = requires(T x, CNPC t) { x.CastOn(t); };
template <typename T>
concept HasTrigger = requires(T x) { x.Trigger(); };

static_assert(!HasCastAt<items::Sheepstick>);
static_assert(!HasTrigger<items::Sheepstick>);
static_assert(!HasCastOn<abilities::TinkerRearm>);
static_assert(!HasCastAt<abilities::TinkerRearm>);
static_assert(!HasCastOn<abilities::TinkerMarch>);
static_assert(!HasTrigger<abilities::TinkerMarch>);
static_assert(HasCastAt<abilities::TinkerKeenTeleport>);
static_assert(HasCastOn<abilities::TinkerKeenTeleport>);
static_assert(!std::is_convertible_v<Duration, Distance>);
static_assert(!std::is_convertible_v<Distance, Duration>);

class TinkerTypedController {
    nx::Sleeper order_cooldown_{};

public:
    void OnUpdate(heroes::Tinker me) {
        ::dota::profiler::ScopedZone profile_zone;
        if (!me.IsAlive() || me.IsChanneling()) return;

        // 1. Strongly-typed buffs and bottle trigger (0 string literals)
        if (me.HasBuff<modifiers::FountainAura>() && !me.HasBuff<modifiers::BottleRegen>()) {
            if (auto bottle = me.Item<items::Bottle>(); bottle && bottle->CanTrigger()) {
                bottle->Trigger();
                return;
            }
        }

        // 2. Strongly-typed physical literals (1200_u, 80_ms) + fluent TempVec pipeline
        World::EnemyHeroes()
            .Filter([&](CHero h) { return h.IsAlive() && !h.IsDormant() && me.Dist2D(h) <= 1200_u; })
            .MinBy([](CHero h) { return h.EffectiveHP(Enum::DamageType::Magical); })
            .Filter([&](CHero) { return order_cooldown_.TryAcquire(80_ms); })
            .Map([&](CHero target) {
                ExecuteStep(me, target);
                return true;
            });
    }

private:
    void ExecuteStep(heroes::Tinker me, CHero target) {
        if (auto blink = me.Item<items::BlinkDagger>(); blink && blink->CanCast()) {
            if (me.Dist2D(target) > me.Laser().CastRange()) {
                blink->BlinkTowards(target.Pos().ValueOr(Vector{}));
                return;
            }
        }

        if (!target.IsDisabled()) {
            if (auto hex = me.Item<items::Sheepstick>(); hex && hex->CanCastOn(target)) {
                hex->CastOn(target);
                return;
            }
        }

        if (auto laser = me.Laser(); laser.CanCastOn(target)) {
            laser.CastOn(target);
            return;
        }

        if (auto rearm = me.Rearm(); !me.Laser().IsReady() && rearm.CanTrigger()) {
            rearm.Trigger();
        }
    }
};

DOTA_HERO_SCRIPT(TinkerTypedController, heroes::Tinker)
