// SAM-91: Lion через нативный типизированный API.
//
// Только типизированные ID и доменные типы: Ability(AbilityId),
// HasBuff(BuffId)/BuffRemaining, Special<Key> с типом результата из IR,
// UnitStream-цепочка (враги/в радиусе/видимые), JudgeOn перед Cast.
// Ноль строк-имён игры, ноль static_cast на ID, ноль ручных перечислений
// сущностей. Цели plugins/BUCK подхватывают файл автоматически
// (Direct + COFF без изменений).

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam91LionTyped {
public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;
    if (auto lion = me.As<heroes::Lion>()) {
      // Эталон K6: типизированный класс героя и спешлы без строк и ID.
      abilities::LionFingerOfDeath finger = lion->FingerOfDeath();
      if (!finger)
        return;

      // DamageValue() спешла Impale: Special<Damage> с типом из IR, не float.
      Damage finger_dmg = lion->Impale().DamageValue();

      const Distance range = finger.CastRange() + 150_u;
      for (CHero foe : World::Heroes()
                           .EnemiesOf(me)
                           .Alive()
                           .NotDormant()
                           .ExcludeIllusions()
                           .VisibleToEnemies()
                           .InRadiusOf(me, range)) {
        if (foe.IsMagicImmune() || foe.IsLinkensProtected())
          continue;
        // Уже под нашим Voodoo с запасом длительности — не трогаем.
        if (foe.HasBuff(BuffId::Modifier_LionVoodoo) &&
            foe.BuffRemaining(BuffId::Modifier_LionVoodoo) > 1_s)
          continue;
        // Честная what-if оценка: хватит ли урона без симуляции.
        if (finger_dmg < foe.EffectiveHP(Enum::DamageType::Magical))
          continue;
        // Мана/кулдаун/дальность/статус — до отправки ордера.
        if (!finger.JudgeOn(me, foe).Ok())
          continue;
        finger.CastOn(foe);
        return;
      }
    }
  }
};

DOTA_SCRIPT(Sam91LionTyped)
