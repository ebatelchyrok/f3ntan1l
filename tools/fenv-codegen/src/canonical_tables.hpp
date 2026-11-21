#pragma once
#ifndef FENTANYL_CODEGEN_CANONICAL_TABLES_HPP
#define FENTANYL_CODEGEN_CANONICAL_TABLES_HPP

// Canonical pin tables ported from tools/gen_domain_sdk.py.
//
// The reference generator keeps a hand-curated set of ids that it emits before
// any data-derived row: CANONICAL_SPECIAL_KEYS (member name + engine spelling),
// CANONICAL_SPECIAL_TYPE_BY_STR (authoritative SpecialKey value type),
// CANONICAL_ITEMS (class / enumerator / item_* spelling, base class and pinned
// special fields), CANONICAL_BUFFS, CANONICAL_ABILITIES (with the
// CANONICAL_ABILITY_CLASS_MAP renames) and CANONICAL_HEROES.
//
// Every canonical row is emitted first with its pinned spelling, so no
// data-derived discovery step can rename it. The self-test asserts that each
// canonical row survived into the emitted enum; a missing pin is a hard
// failure.
//
// The same file carries the reference's Lua fallback data (FALLBACK_ITEMS /
// FALLBACK_HEROES / FALLBACK_THREATS / FALLBACK_TETHER_RANGES keys) so a
// checkout without the Lua gameplay dumps still derives the same base rows.

#include <cstddef>
#include <span>
#include <string_view>

namespace fentanyl::codegen {

struct CanonicalSpecialKey {
  const char *ident; // pinned enumerator spelling
  const char *raw;   // engine spelling hashed into the id
};

struct CanonicalSpecialType {
  const char *raw;  // engine spelling
  const char *type; // SpecialKind value type ("Distance", "Duration", ...)
};

struct CanonicalItemSpecial {
  const char *name;
  const char *type;
  const char *key; // SpecialKey enumerator
};

struct CanonicalItem {
  const char *cls;   // engine class stem (C_DOTA_Item_* spelling)
  const char *ident; // pinned ItemId enumerator
  const char *iname; // item_* engine spelling hashed into the id
  const char *base;  // item base class (items.gen.hpp)
  const CanonicalItemSpecial *specials;
  std::size_t special_count;
};

struct CanonicalBuff {
  const char *cls;   // modifier class stem
  const char *ident; // pinned BuffId enumerator
  const char *raw;   // modifier_* engine spelling hashed into the id
};

struct CanonicalAbility {
  const char *ident; // pinned AbilityId enumerator
  const char *raw;   // engine spelling hashed into the id
};

struct CanonicalAbilityClass {
  const char *norm; // normalized raw spelling / lowercase class stem
  const char *cls;  // canonical C++ class name
};

struct CanonicalHero {
  const char *cls;   // engine class stem
  const char *ident; // pinned HeroId enumerator
  const char *raw;   // npc_dota_hero_* engine spelling hashed into the id
};

std::span<const CanonicalSpecialKey> CanonicalSpecialKeys() noexcept;
std::span<const CanonicalSpecialType> CanonicalSpecialTypes() noexcept;
std::span<const CanonicalItem> CanonicalItems() noexcept;
std::span<const CanonicalBuff> CanonicalBuffs() noexcept;
std::span<const CanonicalAbility> CanonicalAbilities() noexcept;
std::span<const CanonicalAbilityClass> CanonicalAbilityClasses() noexcept;
std::span<const CanonicalHero> CanonicalHeroes() noexcept;

// Authoritative SpecialKey value type for one raw spelling (nullptr =
// unpinned).
const char *CanonicalSpecialTypeFor(std::string_view raw) noexcept;

// Lua fallback gameplay keys (FALLBACK_ITEMS / FALLBACK_HEROES /
// FALLBACK_THREATS + FALLBACK_TETHER_RANGES).
std::span<const char *const> FallbackLuaItems() noexcept;
std::span<const char *const> FallbackLuaHeroes() noexcept;
std::span<const char *const> FallbackLuaModifiers() noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_CANONICAL_TABLES_HPP
