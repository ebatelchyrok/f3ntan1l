#include <dota/omni.hpp>

using namespace dota;

class UniversalGuardian {
public:
    void OnFocusFire(const monitors::FocusFireAlert& alert) {
        ::dota::profiler::ScopedZone profile_zone;
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive() || !alert.victim || !alert.victim.IsSameTeam(me)) return;

        const auto guard_saves = me.QueryCapabilitiesVec<traits::IShieldOrSave>(true);
        for (const traits::IShieldOrSave& save : guard_saves) {
            if (me.Dist2D(alert.victim) <= save.ability.CastRange()) {
                if (save.grants_invulnerability || save.AbsorbCapacity() >= alert.incoming_lethal_damage_in_1s) {
                    save.ability.Cast(alert.victim);
                    return;
                }
            }
        }

        if (alert.victim == me) {
            const auto guard_escapes = me.QueryCapabilitiesVec<traits::IDisplacement>(true);
            for (const traits::IDisplacement& esc : guard_escapes) {
                Vector safe_pos = Spatial::FindSafestPointInDisc(me.Pos().ValueOr(Vector{}), esc.MaxReach());
                esc.ability.Cast(safe_pos);
                return;
            }
        }
    }
};

DOTA_SCRIPT(UniversalGuardian)
