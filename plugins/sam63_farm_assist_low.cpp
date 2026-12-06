// SAM-63 эталон (б-low): last-hit целиком на low.
//
// Только low:: : LocalHero/CreepsInto/UnitAlive/UnitTeam/UnitPos/UnitHealth/
// PredictHp + EmitOrder. wait-семантика — та же, что у farm::BestLastHit:
// удар с упреждением бьёт впустую, тик выжидаем (см. sam63_farm_assist.cpp).
// Порог добивания здесь — inline-оценка (75 hp / 200u): точный урон атаки
// считает core farm::EstimatedAttackDamageTo.

#include <dota/low.hpp>

using namespace dota;

class Sam63FarmAssistLow {
public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me))
      return;
    const Vec3 here = low::UnitPos(me);
    const Enum::TeamNum my_team = low::UnitTeam(me);

    Handle buf[64]{};
    const size_t n = low::CreepsInto(std::span<Handle>(buf, 64));
    Handle best{};
    int32_t best_hp = 0;
    bool have = false;
    for (size_t i = 0; i < n; ++i) {
      const Handle c = buf[i];
      if (!low::UnitAlive(c) || low::UnitTeam(c) == my_team)
        continue;
      const Vec3 p = low::UnitPos(c);
      const float dx = p.x - here.x;
      const float dy = p.y - here.y;
      if (dx * dx + dy * dy > 200.0f * 200.0f)
        continue;
      const int32_t hp = low::UnitHealth(c);
      // wait: входящий урон (башня) добьёт сам — удар сейчас лишний.
      const float predicted = low::PredictHp(c, 0.35f);
      if (predicted <= 0.0f && hp > 0)
        continue;
      if (hp > 75)
        continue;
      if (!have || hp < best_hp) {
        best = c;
        best_hp = hp;
        have = true;
      }
    }
    if (!have)
      return;
    low::EmitAbilityOrder(me, Handle{}, OrderType::AttackTarget, best, Vec3{},
                          false, (int32_t)Enum::OrderPriority::StandardCast,
                          250);
  }
};

DOTA_SCRIPT(Sam63FarmAssistLow)
