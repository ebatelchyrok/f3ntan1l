// SAM-56 [1/8]. Эталон Lion-комбо, вариант (б): ЦЕЛИКОМ core.
// Статус: НЕ СОБИРАЕТСЯ (падающий спек). Только тонкие прозрачные доменные
// типы: CHero/CAbility/World::/Distance/Seconds/Result — каждый метод виден
// как обёртка над low-level. Запрещены: сырые verb'ы, exec/parallel/sim,
// high-сахар. COMPILE-GATE: копия файла компилируется как плагин
// с -DSAM56_SPEC_GATE после G-T-01, G-T-04, G-S-02, G-S-04.
//
// Защита от случайного подхвата сборкой — содержимым, а не только
// расположением в docs/ (см. docs/sdk_ideal_gap.md §8): без SAM56_SPEC_GATE
// файл не транслируется.
#ifndef SAM56_SPEC_GATE
#error "SAM-56 ideal spec: not a translation unit (see docs/sdk_ideal_gap.md)"
#endif
//
// Блокеры (см. docs/sdk_ideal_gap.md):
//   B1 (G-T-01): Seconds — alias float; 0.25_s и Speed нет.
//   B2 (G-T-04): нет OrderTag/ExpectedState; CastTarget — boolean-trap.
//   B3 (G-S-02): нет in_radius_of(Distance)/exclude_illusions имён.
//   B4 (G-S-04): спавн без фаз — повторный резолв Finger каждый тик вместо
//      onSpawned.

#include <dota/script.hpp>

using namespace dota;

class LionComboCore {
  CHero me_;
  CAbility finger_;

public:
  void OnLoad() {
    me_ = script::Me();
    // B4: резолв здесь, перепроверка — в OnUpdate (нет onSpawned).
    finger_ = me_.Ability<abilities::LionFingerOfDeath>().value_or(CAbility{});
  }

  void OnUpdate() {
    if (!me_.IsAlive()) return;
    if (!finger_ || !finger_.IsReady()) return;

    // B3: имена желаемые; сегодня — Alive().NotDormant() + ручной радиус.
    const Distance range = finger_.CastRange() + Distance{150.0f};
    for (CHero foe :
         World::Heroes().EnemiesOf(me_).Alive().exclude_illusions().in_radius_of(me_, range)) {
      if (foe.IsMagicImmune() || foe.IsLinkensProtected()) continue;
      // Честная what-if оценка core-уровня, без симуляции: хватит ли урона.
      const Damage need = foe.EffectiveHP(Enum::DamageType::Magical);
      const Damage have =
          finger_.DamageValue(finger_.Level()); // B1: int-уровень, не Level-тип
      if (have.value < need.value) continue;
      // B2: желаемое — Result<_, CastError> с ExpectedState; сегодня — void.
      auto r = finger_.CastTarget(foe, ExpectedState{foe});
      if (r) {
        Humanizer::Confirm(r->tag); // B2: OrderTag нет
        return;
      }
    }
  }
};
