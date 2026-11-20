#include <dota/omni.hpp>

using namespace dota;

class UniversalGuardian {
public:
    void OnFocusFire(const monitors::FocusFireAlert& alert) {
        DOTA_ZONE_SCOPED();
        CHero me = World::LocalHero();
        if (!me || !me.IsAlive() || !alert.victim || !alert.victim.IsSameTeam(me)) return;

        for (const traits::IShieldOrSave& save : me.QueryCapabilities<traits::IShieldOrSave>(true)) {
            if (me.Dist2D(alert.victim) <= save.ability.CastRange()) {
                if (save.grants_invulnerability || save.AbsorbCapacity() >= alert.incoming_lethal_damage_in_1s) {
                    save.ability.Cast(alert.victim);
                    return;
                }
            }
        }

        if (alert.victim == me) {
            for (const traits::IDisplacement& esc : me.QueryCapabilities<traits::IDisplacement>(true)) {
                Vector safe_pos = Spatial::FindSafestPointInDisc(me.Pos(), esc.MaxReach());
                esc.ability.Cast(safe_pos);
                return;
            }
        }
    }
};

DOTA_SCRIPT(UniversalGuardian)
