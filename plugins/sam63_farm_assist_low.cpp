// SAM-63 эталон (б-low): last-hit целиком на low. Намеренно синхронен:
// маленький серийный перебор (десятки крипов) дешевле распараллеливания,
// параллелизм набора покрывает core-вариант (б) par-скорингом; см. §13.
//
// Только low:: + кодоген-ID (поля схемы, ноль строк-имён, ноль detail::):
// LocalHero/CreepsInto/UnitAlive/UnitTeam/UnitPos/UnitHealth/PredictHp +
// EmitOrder. wait-семантика — та же, что у farm::BestLastHit:
// удар с упреждением бьёт впустую, тик выжидаем (см. sam63_farm_assist.cpp).
// Порог добивания — та же оценка, что core EstimatedAttackDamageTo:
// min+bonus через low::GetField (хэши полей из кодогена, имён нет),
// броня через low::NpcArmor, множитель — low::PhysicalDamageMultiplier
// (каноническая формула, гейт G10math).

#include "dota/generated/schema_fields.gen.hpp"
#include <dota/low.hpp>
#include <dota/menu_and_callbacks.hpp>

using namespace dota;

class Sam63FarmAssistLow {
  // Оценка урона атаки 1:1 с CNPC::EstimatedAttackDamageTo(use_min_damage).
  static float EstimatedAttackDamage(Handle me, Handle creep) noexcept {
    const Hash32 mod = low::kClientMod();
    const int32_t dmin =
        low::GetField<int32_t>(
            me, mod,
            schema::FieldTrait<schema::FieldId::m_iDamageMin>::kHash)
            .ValueOr(0);
    const int32_t bonus =
        low::GetField<int32_t>(
            me, mod,
            schema::FieldTrait<schema::FieldId::m_iDamageBonus>::kHash)
            .ValueOr(0);
    const float raw = static_cast<float>(dmin + bonus);
    if (raw <= 0.0f)
      return 0.0f;
    const float mult =
        low::PhysicalDamageMultiplier(low::NpcArmor(creep));
    return raw * mult;
  }

public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me))
      return;
    const Vec3 here = low::UnitPos(me).ValueOr(Vec3{});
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
      const Vec3 p = low::UnitPos(c).ValueOr(Vec3{});
      const float dx = p.x - here.x;
      const float dy = p.y - here.y;
      if (dx * dx + dy * dy > 200.0f * 200.0f)
        continue;
      const int32_t hp = low::UnitHealth(c).ValueOr(0);
      // wait: входящий урон (башня) добьёт сам — удар сейчас лишний.
      const float predicted = low::PredictHp(c, 0.35f);
      if (predicted <= 0.0f && hp > 0)
        continue;
      // Добиваем, только если оценка урона покрывает HP — как core.
      if (static_cast<float>(hp) > EstimatedAttackDamage(me, c))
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
