#pragma once

// Smart damage evaluation facades over existing ABI data.
//
// Uses only already-exposed surfaces: CAbility::RawSpellDamage / DamageTypeOf /
// DealtTo / WillKill, CNPC::ApplyDamage / EstimatedAttackDamageTo / TrueDamage
// / MeasureAttack, NPC_GetBarrier, GetPhysicalArmor / GetMagicalResistance,
// HasLinkensProtected, Health. No new ABI, no invented damage formulas:
// amplification / resist / barrier math lives in CNPC::ApplyDamage.

#include "dota/entities.hpp"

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

inline DamageReport EvalDamage(CNPC src, CAbility spell, CNPC dst) noexcept {
  DamageReport rep{};
  if (!src || !spell || !dst) {
    return rep;
  }
  rep.type = spell.DamageTypeOf();

  bool pierces = false;
  if (const auto *spec =
          db::FindAbility(static_cast<AbilityId>(spell.NameHash()))) {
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
      const int32_t hp = dst.GetHealth();
      const float rest = static_cast<float>(hp) - raw.value;
      rep.hp_after = Health{rest > 0.0f ? static_cast<int32_t>(rest) : 0};
      // Host-side effective value already nets out amp / resist /
      // barrier; per-layer attribution is unknowable here.
      rep.blocked_by_barrier = false;
      rep.valid = true;
      if (spell.WillKill(src, dst)) {
        rep.ttk = Duration{spell.GetCastPoint()};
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
  const int32_t hp = dst.GetHealth();
  const float rest = static_cast<float>(hp) - pkt.dealt.value;
  rep.hp_after = Health{rest > 0.0f ? static_cast<int32_t>(rest) : 0};
  rep.blocked_by_barrier =
      dst.GetBarrier(rep.type) > 0.0f && pkt.dealt.value < pkt.amplified.value;
  rep.valid = true;
  if (spell.WillKill(src, dst)) {
    rep.ttk = Duration{spell.GetCastPoint()};
  } else {
    // Sentinel: this single cast does not kill; see TimeToKill for
    // multi-source estimates.
    rep.ttk = Duration{-1.0f};
  }
  return rep;
}

inline Damage EvalAttackDamage(CNPC src, CNPC dst) noexcept {
  if (!src || !dst || !dst.IsAlive() || dst.IsInvulnerable()) {
    return Damage{0.0f};
  }
  return src.EstimatedAttackDamageTo(dst, true);
}

// Estimate time for src to kill dst with ready spells (from pool) followed by
// attacks. Returns Duration{-1} when the kill is not achievable with the
// given pool + attacks (e.g. target immune or damage is zero).
inline Duration TimeToKill(CNPC src, CNPC dst,
                           std::span<const CAbility> spells) noexcept {
  constexpr float kNoKill = -1.0f;
  if (!src || !dst || !dst.IsAlive() || dst.IsInvulnerable() ||
      dst.IsUnkillable()) {
    return Duration{kNoKill};
  }
  const float hp_pool = static_cast<float>(dst.GetHealth()) +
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
    cast_time += spell.GetCastPoint();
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

} // namespace dota::damage
