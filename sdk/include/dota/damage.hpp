#pragma once

// Smart damage evaluation facades over existing ABI data.
//
// Uses only already-exposed surfaces: CAbility::RawSpellDamage / DamageTypeOf /
// DealtTo / WillKill, CNPC::ApplyDamage / EstimatedAttackDamageTo / TrueDamage
// / MeasureAttack, NPC_GetBarrier, GetPhysicalArmor / GetMagicalResistance,
// HasLinkensProtected, Health. No new ABI, no invented damage formulas:
// amplification / resist / barrier math lives in CNPC::ApplyDamage.

#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/forecast.hpp"
#include "dota/prediction.hpp"
#include "fn/estimate.hpp"

#include <span>

namespace dota::damage {

enum class DamageFail : uint8_t {
  None = 0,
  Invalid = 1,
  Immune = 2,
  MagicImmune = 3,
  NoDamage = 4,
  Linkens = 5,
};

struct DamageReport {
  Damage raw{};
  Damage dealt{};
  Health hp_after{};
  Duration ttk{};
  Duration ttd{};
  Enum::DamageType type = Enum::DamageType::Magical;
  bool blocked_by_immunity = false;
  bool blocked_by_barrier = false;
  bool blocked_by_linkens = false;
  bool valid = false;

  constexpr bool operator==(const DamageReport &) const noexcept = default;
};

// Input view for one damage event. Complements DamageReport (which stays the
// evaluated output): fill an instance from an attacker/victim pair plus an
// optional ability, then run EvalDamageInstance. `flags` carries
// caller-visible traits (e.g. db::AbilitySpec::pierces_immunity, echoed by
// MakeDamageInstance); EvalDamageInstance honors PiercesImmunity in the
// magic-immunity gate and otherwise uses the established CNPC::ApplyDamage
// math — no new damage formulas, no new ABI.
struct DamageInstance {
  Damage amount{};
  Enum::DamageType type = Enum::DamageType::Magical;
  DamageFlags flags = DamageFlags::None;
  CNPC attacker{};
  CNPC victim{};
  CAbility ability{};

  constexpr bool operator==(const DamageInstance &) const noexcept = default;
};

// Build an instance from a live ability (amount/type from the spell's
// RawSpellDamage/DamageTypeOf). Flags stay caller-provided (default None);
// the ability path below re-derives spell-immunity piercing from the DB spec
// exactly like EvalDamage does.
// Unit: Damage
// Thread level: Game
// Phase: —
// Price: —
// Source: kv SpecialKey::Damage; offline fields::DamageType
// Since: —
inline DamageInstance MakeDamageInstance(CNPC attacker, CAbility ability,
                                         CNPC victim) noexcept {
  DamageInstance in{};
  in.attacker = attacker;
  in.victim = victim;
  in.ability = ability;
  if (!ability)
    return in;
  in.amount = ability.RawSpellDamage();
  in.type = ability.DamageTypeOf();
  return in;
}

// Forward declaration (MSVC C3861): Predict() below calls it before its
// definition; the single definition stays at the end of this header.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline DamageReport EvalDamage(CNPC src, CAbility spell, CNPC dst) noexcept {
  DamageReport rep{};
  if (!src || !spell || !dst) {
    return rep;
  }
  rep.type = spell.DamageTypeOf();

  bool pierces = false;
  if (const auto *spec =
          host_data::FindAbility(static_cast<AbilityId>(spell.NameHash()))) {
    pierces = spec->pierces_immunity;
  }

  if (!dst.IsAlive() || dst.IsInvulnerable() || dst.IsUnkillable()) {
    rep.blocked_by_immunity = true;
    return rep;
  }
  if (rep.type == Enum::DamageType::Magical && dst.IsMagicImmune() &&
      !pierces) {
    rep.blocked_by_immunity = true;
    return rep;
  }
  if (spell.IsUnitTarget() && dst.HasLinkensProtected()) {
    rep.blocked_by_linkens = true;
    return rep;
  }

  Damage raw = spell.RawSpellDamage();
  if (!(raw.value > 0.0f) && detail::g_Api &&
      detail::g_Api->Traits_CalcEffectiveDamage) {
    // Fallback for nukes whose damage lives behind a non-standard
    // special key: host-side effective damage already accounts for
    // amp / resist / barrier.
    raw =
        Damage{detail::g_Api->Traits_CalcEffectiveDamage(spell.Id(), dst.Id())};
    if (raw.value > 0.0f) {
      rep.raw = raw;
      rep.dealt = raw;
      const int32_t hp = dst.Hp().ValueOr(0);
      const float rest = static_cast<float>(hp) - raw.value;
      rep.hp_after = Health{rest > 0.0f ? static_cast<int32_t>(rest) : 0};
      // Host-side effective value already nets out amp / resist /
      // barrier; per-layer attribution is unknowable here.
      rep.blocked_by_barrier = false;
      rep.valid = true;
      if (spell.WillKill(src, dst)) {
        rep.ttk = Duration{spell.CastPoint()};
      } else {
        rep.ttk = Duration{-1.0f};
      }
      return rep;
    }
    return rep;
  }
  if (!(raw.value > 0.0f)) {
    return rep;
  }
  rep.raw = raw;

  const DamagePacket pkt = src.ApplyDamage(dst, raw, rep.type);
  rep.dealt = pkt.dealt;
  const int32_t hp = dst.Hp().ValueOr(0);
  const float rest = static_cast<float>(hp) - pkt.dealt.value;
  rep.hp_after = Health{rest > 0.0f ? static_cast<int32_t>(rest) : 0};
  rep.blocked_by_barrier =
      dst.GetBarrier(rep.type) > 0.0f && pkt.dealt.value < pkt.amplified.value;
  rep.valid = true;
  if (spell.WillKill(src, dst)) {
    rep.ttk = Duration{spell.CastPoint()};
  } else {
    // Sentinel: this single cast does not kill; see TimeToKill for
    // multi-source estimates.
    rep.ttk = Duration{-1.0f};
  }
  return rep;
}

// Unit: Damage (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Damage EvalAttackDamage(CNPC src, CNPC dst) noexcept {
  if (!src || !dst || !dst.IsAlive() || dst.IsInvulnerable()) {
    return Damage{0.0f};
  }
  return src.EstimatedAttackDamageTo(dst, true);
}

// Estimate time for src to kill dst with ready spells (from pool) followed by
// attacks. Returns Duration{-1} when the kill is not achievable with the
// given pool + attacks (e.g. target immune or damage is zero).
// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration TimeToKill(CNPC src, CNPC dst,
                           std::span<const CAbility> spells) noexcept {
  constexpr float kNoKill = -1.0f;
  if (!src || !dst || !dst.IsAlive() || dst.IsInvulnerable() ||
      dst.IsUnkillable()) {
    return Duration{kNoKill};
  }
  const float hp_pool = static_cast<float>(dst.Hp().ValueOr(0)) +
                        dst.GetBarrier(Enum::DamageType::Physical);

  float spell_total = 0.0f;
  float cast_time = 0.0f;
  for (const CAbility &spell : spells) {
    if (!spell) {
      continue;
    }
    if (!spell.JudgeOn(src, dst)) {
      continue;
    }
    spell_total += spell.DealtTo(src, dst).dealt.value;
    cast_time += spell.CastPoint();
  }

  const float remaining = hp_pool - spell_total;
  if (remaining <= 0.0f) {
    return Duration{cast_time};
  }
  const float per_hit = EvalAttackDamage(src, dst).value;
  if (!(per_hit > 0.0f)) {
    return Duration{kNoKill};
  }
  int32_t hits = static_cast<int32_t>((remaining + per_hit - 0.01f) / per_hit);
  if (hits < 1) {
    hits = 1;
  }
  const float interval = src.SecondsPerAttack().seconds;
  return Duration{cast_time + src.AttackPoint().seconds +
                  interval * static_cast<float>(hits - 1)};
}

// Evaluate one DamageInstance without duplicating DamageReport: ability-backed
// instances delegate to EvalDamage; ability-less instances run the same gates
// (invulnerable / magic-immune, the latter bypassed only by the caller's
// DamageFlags::BypassesInvulnerability trait) and the same CNPC::ApplyDamage
// math. `ttk` is the {-1} single-cast sentinel (no cast point is known here).
// What: прогноз урона как значение с доверием (план v3 O-07): итог
// EvalDamageInstance плюс честность. Доверие 1.0 — детерминированный исход,
// 0.0 — невалидный вход; модель — predict::kModelFormula (статика формул,
// не позиционный трекинг).
// Low-level: EvalDamageInstance, без новых вербов и формул.
// Cost: как один EvalDamage; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Damage (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как один EvalDamage; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Damage> Predict(CNPC src, CAbility spell,
                                    CNPC dst) noexcept {
  const DamageReport rep = EvalDamage(src, spell, dst);
  if (!rep.valid)
    return fn::Estimate<Damage>{Damage{0.0f}, 0.0f, predict::kModelFormula};
  return fn::Estimate<Damage>{rep.dealt, 1.0f, predict::kModelFormula};
}

// What: то же для безабилочного инстанса (чистый/физ/маг урон, снятие здоровья).
// Low-level: EvalDamageInstance, без новых вербов и формул.
// Cost: как один EvalDamageInstance; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Damage (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как один EvalDamageInstance; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Damage> Predict(CNPC src, const DamageInstance &in,
                                    CNPC dst) noexcept {
  DamageInstance full = in;
  full.attacker = src;
  full.victim = dst;
  const DamageReport rep = EvalDamageInstance(full);
  if (!rep.valid)
    return fn::Estimate<Damage>{Damage{0.0f}, 0.0f, predict::kModelFormula};
  return fn::Estimate<Damage>{rep.dealt, 1.0f, predict::kModelFormula};
}

// What: плоская величина лечения способности (план v3 A-06, heal-сторона
// Predict): первый положительный спец-ключ из Heal/HealAmount/HealthRestore.
// Процентные ключи (HealPct и подобные) — другая семантика, не читаются.
// Low-level: CAbility::Special, без новых вербов и формул.
// Cost: до трёх чтений спецов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Health
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до трёх чтений спецов; без аллокаций.
// Source: kv SpecialKey::Heal (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HealAmount (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HealthRestore (scripts/npc/npc_abilities.txt + npc_items.txt)
// Since: —
inline Health RawHealAmount(CAbility spell) noexcept {
  if (!spell)
    return Health{0};
  float amount = spell.Special(SpecialKey::Heal);
  if (!(amount > 0.0f))
    amount = spell.Special(SpecialKey::HealAmount);
  if (!(amount > 0.0f))
    amount = spell.Special(SpecialKey::HealthRestore);
  return Health{amount > 0.0f ? static_cast<int32_t>(amount) : 0};
}

// What: прогноз лечения как значение с доверием — симметрия Predict
// для урона: оценка восстановленного HP. Перегрев (цель почти полна)
// не вычитается, как Predict не вычитает избыток урона из dealt.
// Доверие 1.0 — валидный вход, 0.0 — невалидный; модель —
// predict::kModelFormula.
// Low-level: RawHealAmount, без новых вербов и формул.
// Cost: как RawHealAmount; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Health (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как RawHealAmount; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Health> PredictHeal(CNPC src, CAbility spell,
                                        CNPC dst) noexcept {
  if (!src || !spell || !dst || !dst.IsAlive())
    return fn::Estimate<Health>{Health{0}, 0.0f, predict::kModelFormula};
  const Health amount = RawHealAmount(spell);
  if (!(amount.value > 0))
    return fn::Estimate<Health>{Health{0}, 0.0f, predict::kModelFormula};
  return fn::Estimate<Health>{amount, 1.0f, predict::kModelFormula};
}

// Допуск границы убийства: HP целые, урон дробный — добивание в пределах
// пол-единицы HP считается убийством (округление дробного урона в int-HP).
inline constexpr float kKillHpTolerance = 0.5f;

// What: убьёт ли каст с учётом регена цели до попадания
// (план v3 A-06: finger.Kills(target)).
// Low-level: EvalDamage + HealthPrediction::PredictHP на DeliveryDelay кастера.
// Cost: один EvalDamage плюс прогноз HP; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — один EvalDamage плюс прогноз HP; без аллокаций.
// Source: —
// Since: —
inline bool Kills(CNPC src, CAbility spell, CNPC dst) noexcept {
  if (!src || !spell || !dst || !dst.IsAlive() || dst.IsUnkillable() ||
      dst.IsInvulnerable())
    return false;
  const DamageReport rep = EvalDamage(src, spell, dst);
  if (!rep.valid)
    return false;
  const Duration delay =
      spell.DeliveryDelay(src, dst.Pos()
                                   .Map([](const Vector &v) noexcept {
                                     return WorldPos{v.x, v.y, v.z};
                                   })
                                   .ValueOr(WorldPos{}));
  const float hp_at_hit = HealthPrediction::PredictHP(dst, delay);
  return rep.dealt.value + kKillHpTolerance >= hp_at_hit;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept {
  DamageReport rep{};
  if (!in.attacker || !in.victim)
    return rep;
  if (in.ability)
    return EvalDamage(in.attacker, in.ability, in.victim);
  rep.type = in.type;
  const bool bypasses =
      HasDamageFlag(in.flags, DamageFlags::BypassesInvulnerability);
  if (!in.victim.IsAlive() || in.victim.IsUnkillable() ||
      (in.victim.IsInvulnerable() && !bypasses)) {
    rep.blocked_by_immunity = true;
    return rep;
  }
  if (rep.type == Enum::DamageType::Magical && in.victim.IsMagicImmune() &&
      !bypasses) {
    rep.blocked_by_immunity = true;
    return rep;
  }
  if (!(in.amount.value > 0.0f))
    return rep;
  rep.raw = in.amount;
  const DamagePacket pkt =
      in.attacker.ApplyDamage(in.victim, in.amount, in.type);
  rep.dealt = pkt.dealt;
  const int32_t hp = in.victim.Hp().ValueOr(0);
  const float rest = static_cast<float>(hp) - pkt.dealt.value;
  rep.hp_after = Health{rest > 0.0f ? static_cast<int32_t>(rest) : 0};
  rep.blocked_by_barrier = in.victim.GetBarrier(in.type) > 0.0f &&
                           pkt.dealt.value < pkt.amplified.value;
  rep.valid = true;
  rep.ttk = Duration{-1.0f};
  return rep;
}

} // namespace dota::damage

namespace dota {
// Канонический короткий спеллинг из плана v3 (dmg.Predict / dmg::Kills).
namespace dmg = damage;
} // namespace dota
