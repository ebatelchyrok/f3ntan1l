// SAM-63 эталон (а-low): полное комбо Lion Voodoo->Impale->Finger целиком на low.
//
// Только low:: + кодоген-ID (AbilityId, ноль строк-имён): пул — те же три
// способности, что у core-комбо (см. sam63_lion_combo.cpp), опознанные по
// low::NameHash среди low::AbilitiesInto; порядок — Voodoo->Impale->Finger.
// Выдача — low::EmitAbilityOrder напрямую: Voodoo/Finger — CastTarget,
// Impale — CastPosition в точку цели (Point/AoE: у LionImpale behavior —
// Point|UnitTarget, у LionVoodoo/LionFingerOfDeath — UnitTarget, см.
// game_database.gen.hpp). Шаги — по одному в тик, как тики core
// combo::Sequencer; смена или смерть цели перезапускает пул с Voodoo.
// Ноль строк-имён, ноль ручных перечислений сущностей (цель — тот же верб
// HeroesInRadiusInto, что у World::Heroes).

#include "dota/generated/domain_ids.gen.hpp"
#include <dota/low.hpp>

using namespace dota;

class Sam63LionComboLow {
  Handle target_{};
  uint8_t step_ = 0; // 0 — Voodoo, 1 — Impale, 2 — Finger of Death.

  static Handle PickById(const Handle *abs, size_t m, AbilityId id) noexcept {
    const Hash32 want = static_cast<Hash32>(id);
    for (size_t i = 0; i < m; ++i) {
      if (abs[i].IsValid() && low::NameHash(abs[i]) == want)
        return abs[i];
    }
    return Handle{};
  }

public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me)) {
      target_ = Handle{};
      step_ = 0;
      return;
    }
    const Vec3 here = low::UnitPos(me);
    const Enum::TeamNum my_team = low::UnitTeam(me);
    const float my_mana = low::NpcMana(me);

    // Ближайший живой враг в 1200: тот же верб, что у World::Heroes().
    Handle buf[32]{};
    const size_t n = low::HeroesInRadiusInto(
        here, 1200.0f, my_team, Enum::TeamType::Enemy,
        std::span<Handle>(buf, 32));
    Handle target{};
    float best_d = 1e9f;
    for (size_t i = 0; i < n; ++i) {
      if (!low::UnitAlive(buf[i]) || low::UnitDormant(buf[i]))
        continue;
      const Vec3 p = low::UnitPos(buf[i]);
      const float dx = p.x - here.x;
      const float dy = p.y - here.y;
      const float d = dx * dx + dy * dy;
      if (d < best_d) {
        best_d = d;
        target = buf[i];
      }
    }
    if (!target.IsValid()) {
      target_ = Handle{};
      step_ = 0;
      return;
    }
    if (!(target == target_)) {
      target_ = target;
      step_ = 0;
    }

    // Пул комбо в порядке автора: Voodoo -> Impale -> Finger.
    Handle abs[8]{};
    const size_t m = low::AbilitiesInto(me, std::span<Handle>(abs, 8));
    const Handle pool[3] = {
        PickById(abs, m, AbilityId::LionVoodoo),
        PickById(abs, m, AbilityId::LionImpale),
        PickById(abs, m, AbilityId::LionFingerOfDeath),
    };
    if (!pool[0].IsValid() || !pool[1].IsValid() || !pool[2].IsValid())
      return; // пул неполон — ждём, не упрощаем.
    if (step_ >= 3)
      step_ = 0;

    const Handle cur = pool[step_];
    if (!low::AbilityReady(cur))
      return;
    if (low::AbilityCost(cur) > my_mana + 0.01f)
      return;
    const Vec3 tp = low::UnitPos(target);
    const float dx = tp.x - here.x;
    const float dy = tp.y - here.y;
    const float dist2 = dx * dx + dy * dy;
    const float range = low::AbilityRange(cur);
    // dist2 — квадрат дистанции; сравниваем квадраты без sqrt.
    if (range > 0.0f && range * range < dist2)
      return;

    if (step_ == 1) {
      // Impale — Point/AoE: каст в точку цели, не в цель.
      low::EmitAbilityOrder(me, cur, OrderType::CastPosition, Handle{}, tp,
                            false, (int32_t)Enum::OrderPriority::ComboCast,
                            250);
    } else {
      // Voodoo / Finger of Death — UnitTarget.
      low::EmitAbilityOrder(me, cur, OrderType::CastTarget, target, Vec3{},
                            false, (int32_t)Enum::OrderPriority::ComboCast,
                            250);
    }
    ++step_; // один шаг в тик; следующий тик — следующий шаг пула.
  }
};

DOTA_SCRIPT(Sam63LionComboLow)
