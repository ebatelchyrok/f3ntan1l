// SAM-63 эталон (а-low): полное комбо Lion Voodoo->Impale->Finger целиком на low.
//
// Только low:: + кодоген-ID (AbilityId/BuffId/ItemId/db::LinkensPoppers,
// ноль строк-имён): пул — те же три способности, что у core-комбо
// (см. sam63_lion_combo.cpp), опознанные по low::NameHash среди
// low::AbilitiesInto; порядок — Voodoo->Impale->Finger.
// Выдача — low::EmitAbilityOrder напрямую: Voodoo/Finger — CastTarget,
// Impale — CastPosition в предсказанную точку (Point/AoE, у LionImpale
// behavior — Point|UnitTarget, у LionVoodoo/LionFingerOfDeath — UnitTarget,
// см. game_database.gen.hpp).
//
// Паритет с core без потерь (combo::PlanCombo/CommitCombo/Sequencer::Tick,
// см. combo.hpp — каждая строка ниже разворачивается в тот же верб):
//   JudgeOn (готовность/мана/стан/дистанция/Linken) — low::AbilityReady,
//     low::AbilityCost против low::NpcMana, low::HasState
//     (Stunned/Hexed/Silenced кастера), low::UnitAlive цели,
//     low::AbilityRange, Linken-щит цели (low::HasModifier
//     Modifier_ItemSphereTarget или готовая Sphere в активном слоте —
//     тот же критерий, что CNPC::HasLinkensProtected).
//   TryPopLinkens — перебор db::LinkensPoppers среди low::ItemById кастера
//     (готов, хватает маны, цель в радиусе с HullRadius — как
//     CHero::BestLinkensPopper); поппер и шаг уходят в том же тике,
//     как CommitCombo/Sequencer при Linken.
//   PredictPos по cast point — Impale (Point) целится low::PredictPos,
//     как PlanCombo/Sequencer.
// Шаги — по одному в тик (поппер+шаг — один узел комбо, как тик Sequencer
// при Linken); смена или смерть цели перезапускает пул с Voodoo.
// Ноль строк-имён, ноль ручных перечислений сущностей (цель — тот же верб
// HeroesInRadiusInto, что у World::Heroes).

#include "dota/data_host.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include <dota/low.hpp>
#include <dota/menu_and_callbacks.hpp>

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

  // Linken-щит цели 1:1 с CNPC::HasLinkensProtected.
  static bool TargetShielded(Handle target) noexcept {
    if (low::HasModifier(target,
                          static_cast<Hash32>(BuffId::Modifier_ItemSphereTarget)))
      return true;
    const Handle sphere =
        low::ItemById(target, static_cast<Hash32>(ItemId::Sphere), true);
    return sphere.IsValid() && low::AbilityReady(sphere);
  }

  // Поппер из инвентаря кастера 1:1 с CHero::BestLinkensPopper.
  static Handle PickPopper(Handle me, Handle target, float my_mana,
                           float dist2) noexcept {
    // Unknown hull fails closed to 0: no fabricated range padding.
    const float hull = low::HullRadius(target).ValueOr(0.0f);
    for (ItemId id : db::LinkensPoppers()) {
      const Handle it =
          low::ItemById(me, static_cast<Hash32>(id), true);
      if (!it.IsValid() || !low::AbilityReady(it))
        continue;
      if (low::AbilityCost(it) > my_mana + 0.01f)
        continue;
      float cr = low::AbilityRange(it);
      if (cr <= 0.0f) {
        if (const auto *spec = db::FindItem(id);
            spec && spec->cast_range > 0.0f) {
          cr = spec->cast_range;
        } else {
          cr = 600.0f;
        }
      }
      const float eff = cr + hull;
      if (eff * eff >= dist2)
        return it;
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
    // Кастер заглушен станом/хексом/сайленсом — шаги комбо не кастуются,
    // как JudgeOn у core (проверка теми же вербами, что CNPC::CanCastSpells).
    if (low::HasState(me, Enum::ModifierState::Stunned) ||
        low::HasState(me, Enum::ModifierState::Hexed) ||
        low::HasState(me, Enum::ModifierState::Silenced)) {
      return;
    }
    const Vec3 here = low::UnitPos(me).ValueOr(Vec3{});
    const Enum::TeamNum my_team = low::UnitTeam(me);
    const float my_mana = low::NpcMana(me).ValueOr(0.0f);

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
      const Vec3 p = low::UnitPos(buf[i]).ValueOr(Vec3{});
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
    const Vec3 tp = low::UnitPos(target).ValueOr(Vec3{});
    const float dx = tp.x - here.x;
    const float dy = tp.y - here.y;
    const float dist2 = dx * dx + dy * dy;
    const float range = low::AbilityRange(cur);
    // dist2 — квадрат дистанции; сравниваем квадраты без sqrt.
    if (range > 0.0f && range * range < dist2)
      return;

    const bool point_step = (step_ == 1);
    // Unit-target шаги упираются в Linken-щит: сначала поппер тем же тиком,
    // как CommitCombo/Sequencer (TryPopLinkens) у core.
    if (!point_step && TargetShielded(target)) {
      if (low::HasState(me, Enum::ModifierState::Muted))
        return; // предметы недоступны — шаг не кастуется, как у core.
      const Handle popper = PickPopper(me, target, my_mana, dist2);
      if (!popper.IsValid())
        return;
      low::EmitAbilityOrder(me, popper, OrderType::CastTarget, target, Vec3{},
                            false, (int32_t)Enum::OrderPriority::ComboCast,
                            250);
    }

    if (point_step) {
      // Impale — Point/AoE: каст в предсказанную точку, не в цель.
      const Vec3 aim =
          low::PredictPos(target, low::AbilityCastPoint(cur), true);
      low::EmitAbilityOrder(me, cur, OrderType::CastPosition, Handle{}, aim,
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
