// SAM-63 эталон (а-low): один шаг комбо Lion целиком на low.
//
// Только low:: + fn::par: чтение героя/врагов/способностей — low-вербами
// 1:1 (LocalHero/HeroesInRadiusInto/AbilitiesInto/AbilityReady/Cost/Range),
// выдача — low::EmitAbilityOrder. Без core/high, ноль строк-имён
// (только Hash32-ID из кодогена через NameHash-сравнение тут нет —
// выбор первого готового заклинания в радиусе),
// ноль ручных перечислений. Полный пул Voodoo->Impale->Finger и pacing —
// работа core combo::Sequencer (см. sam63_lion_combo.cpp); здесь показан
// один low-эквивалентный шаг.

#include <dota/low.hpp>

using namespace dota;

class Sam63LionComboLow {
public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me))
      return;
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
    if (!target.IsValid())
      return;

    // Первое готовое заклинание, достающее до цели и по мане.
    Handle abs[8]{};
    const size_t m = low::AbilitiesInto(me, std::span<Handle>(abs, 8));
    const float dist =
        (best_d > 0.0f) ? best_d : 0.0f;
    for (size_t i = 0; i < m; ++i) {
      if (!low::AbilityReady(abs[i]))
        continue;
      if (low::AbilityCost(abs[i]) > my_mana + 0.01f)
        continue;
      const float range = low::AbilityRange(abs[i]);
      // dist — квадрат дистанции; сравниваем квадраты без sqrt.
      if (range > 0.0f && range * range < dist)
        continue;
      low::EmitAbilityOrder(me, abs[i], OrderType::CastTarget, target, Vec3{},
                            false, (int32_t)Enum::OrderPriority::ComboCast,
                            250);
      return; // один шаг в тик
    }
  }
};

DOTA_SCRIPT(Sam63LionComboLow)
