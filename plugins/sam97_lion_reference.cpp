// SAM-97: эталонный Lion из docs/sdk_native_api_design.md §2.1 как CI-таргет.
//
// Плагин собирается в обоих бэкендах (Direct DLL и CRT-free COFF .obj):
// цели plugins/BUCK подхватывают файл автоматически, just verify строит
// всё дерево, аудитит каждый *_obj и гоняет гигиену. Любая регрессия
// типизированного API (heroes::Lion, спешлы с типом из IR, UnitStream,
// JudgeOn, HasBuff<>/BuffRemaining) ломает сборку этого таргета.
//
// Ноль строк-имён игры, ноль офсетов и сырых сдвигов указателей, ноль
// исключений/RTTI/CRT STL, ноль GetX("...") и прямых вербов ордеров.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam97LionReference {
 public:
  void OnUpdate(heroes::Lion me) {
    if (!me.IsAlive()) return;

    // Эталон §2.1: типизированная абилка и спешл с типом из IR, не float.
    abilities::LionFingerOfDeath finger = me.FingerOfDeath();
    if (!finger) return;

    const Damage finger_dmg = finger.DamageValue();
    const Distance range = finger.CastRange() + 150_u;
    for (CHero foe : World::Heroes()
                          .EnemiesOf(me)
                          .Alive()
                          .NotDormant()
                          .ExcludeIllusions()
                          .VisibleToEnemies()
                          .InRadiusOf(me, range)) {
      if (foe.IsMagicImmune() || foe.IsLinkensProtected()) continue;
      // Под нашим Voodoo с запасом длительности — не перекрывать свой хекс.
      if (foe.HasBuff<buffs::Modifier_LionVoodoo>() &&
          foe.BuffRemaining(BuffId::Modifier_LionVoodoo) > 1_s)
        continue;
      // Честная what-if оценка: хватит ли урона без симуляции.
      if (finger_dmg < foe.EffectiveHP(Enum::DamageType::Magical)) continue;
      // Мана/кулдаун/дальность/статус — до отправки ордера.
      if (!finger.JudgeOn(me, foe).Ok()) continue;
      finger.CastOn(foe);

      fn::StrBuf<48> msg;
      msg << "sam97: finger committed";
      Log::Info(msg.View());
      return;
    }
  }
};

DOTA_HERO_SCRIPT(Sam97LionReference, heroes::Lion)
