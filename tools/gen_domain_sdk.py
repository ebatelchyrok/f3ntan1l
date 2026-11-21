#!/usr/bin/env python3
"""
Code generator for Fentanyl 100% Typed Domain SDK (.gen.hpp).
Combines all workspace sources:
  1. source2-dump (depth-5 internal-sdk/{client,server}/{structs,.} & sdk/{client,server}/_protobuf)
  2. dota2dumped-main/hpp (interfaces.hpp, offsets.hpp, buttons.hpp)
  3. wrapper-master.zip (Heroes, Hero Abilities, Items, Modifiers, SpecialValues, Roles)

A person updates data with `just regen` or `just update-offsets`. Do not edit the
headers this script writes. Jump to the writer if a generated shape is wrong:

  write_domain_ids              domain_ids.gen.hpp
  write_items_header            items.gen.hpp
  write_abilities_header        abilities.gen.hpp
  write_buffs_header            buffs.gen.hpp
  write_hero_headers            heroes/*.gen.hpp
  write_units_buildings_header  units_buildings.gen.hpp
  write_schema_fields_header    schema_fields.gen.hpp
  write_script_surface          script_surface.gen.hpp
  write_game_database_header    game_database.gen.hpp
  write_engine_interfaces_header engine_interfaces.gen.hpp
  write_protobuf_fields_header  protobuf_fields.gen.hpp

`just map` prints the same table next to the hand-written headers.

Uses FNV-1a 32-bit compile-time IDs so COFF (.obj) plugins contain 0 string literals
for item/ability/modifier/unit names or schema/special-value keys.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import struct
import sys
import zipfile
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent


def _env_path(name: str) -> Path | None:
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None


def _is_dump_dir(path: Path | None) -> bool:
    return bool(path) and (
        (path / "internal-sdk").is_dir() or (path / "client").is_dir()
    )


def iter_dump_dirs(repo_root: Path) -> list[Path]:
    """Return dump directories in priority order without machine-specific paths."""
    dirs: list[Path] = []
    env_dir = _env_path("FENTANYL_DUMP_DIR")
    if env_dir:
        dirs.append(env_dir)
    schema_root = repo_root / "source2-dump" / "schema-dump"
    if schema_root.is_dir():
        dirs.extend(
            sorted(
                (p for p in schema_root.iterdir() if p.is_dir()), key=lambda p: p.name
            )
        )
    dirs.append(repo_root / "third_party")
    return dirs


def newest_dump_dir(repo_root: Path) -> Path | None:
    """Pick the freshest schema dump, so a refreshed game build is used automatically."""
    candidates = [
        p
        for p in iter_dump_dirs(repo_root)
        if p != repo_root / "third_party" and _is_dump_dir(p)
    ]
    if not candidates:
        fallback = repo_root / "third_party"
        return fallback if _is_dump_dir(fallback) else None
    return max(candidates, key=lambda p: p.stat().st_mtime)


DEFAULT_ZIP_CANDIDATES: tuple[Path, ...] = tuple(
    p
    for p in (
        _env_path("FENTANYL_WRAPPER_ZIP"),
        REPO_ROOT / "third_party" / "wrapper-master.zip",
        REPO_ROOT / "tools" / "wrapper-master.zip",
        REPO_ROOT / "wrapper-master.zip",
    )
    if p is not None
)
DEFAULT_ZIP = (
    DEFAULT_ZIP_CANDIDATES[0]
    if DEFAULT_ZIP_CANDIDATES
    else REPO_ROOT / "wrapper-master.zip"
)


def _steam_library_roots() -> list[Path]:
    roots: list[Path] = []
    if os.name == "nt":
        try:
            import winreg

            with winreg.OpenKey(
                winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam"
            ) as key:
                steam_root = Path(winreg.QueryValueEx(key, "SteamPath")[0])
            roots.append(steam_root)
            library_file = steam_root / "steamapps" / "libraryfolders.vdf"
            if library_file.is_file():
                text = library_file.read_text(encoding="utf-8", errors="ignore")
                roots.extend(Path(m) for m in re.findall(r'"path"\s+"([^"]+)"', text))
        except OSError:
            pass
    return roots


def _vpk_candidates() -> tuple[Path, ...]:
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_VPK_DIR")
    if env_dir:
        candidates.append(env_dir)
    for library in _steam_library_roots():
        candidates.append(
            library / "steamapps" / "common" / "dota 2 beta" / "game" / "dota"
        )
    return tuple(candidates)


# Canonical Source 2 schema scalar -> SDK C++ type map. SINGLE source of truth:
# both the per-class getters (parse_schema_fields) and the FieldTrait<ValueType>
# registry (write_schema_fields_header, SCHEMA_FIELD_CPP_TYPES) resolve through
# this table, so FieldTrait<Id>::ValueType and the generated getter return type
# can never diverge again. Vec3 canonicalizes to WorldPos (layout-identical,
# gameplay-facing); void* (strings, KV blobs, opaque pointers) reads as the
# pointer value via uintptr_t. Anything not listed here is NOT silently
# dropped: parse paths record it in the codegen skip counters (see main()).
_CANONICAL_SCHEMA_CPP_TYPES: dict[str, str] = {
    "bool": "bool",
    "int8_t": "int8_t",
    "uint8_t": "uint8_t",
    "int16_t": "int16_t",
    "uint16_t": "uint16_t",
    "int32_t": "int32_t",
    "uint32_t": "uint32_t",
    "int64_t": "int64_t",
    "uint64_t": "uint64_t",
    "float": "float",
    "double": "double",
    "Vec2": "Vec2",
    "Vec3": "WorldPos",
    "Vec4": "Vec4",
    "QAngle": "QAngle",
    "Color": "Color",
    "CHandle": "Handle",
    "void*": "uintptr_t",
}

# Legacy aliases kept for the two former divergent tables. Do not extend;
# add new scalar types to _CANONICAL_SCHEMA_CPP_TYPES instead.
SCHEMA_TYPE_MAP: dict[str, str] = _CANONICAL_SCHEMA_CPP_TYPES
SCHEMA_FIELD_CPP_TYPES: dict[str, str] = _CANONICAL_SCHEMA_CPP_TYPES

FIELD_PREFIXES: tuple[str, ...] = (
    "m_fl",
    "m_fn",
    "m_vec",
    "m_ang",
    "m_str",
    "m_isz",
    "m_un",
    "m_us",
    "m_ub",
    "m_ul",
    "m_ll",
    "m_ch",
    "m_sz",
    "m_q",
    "m_v",
    "m_f",
    "m_n",
    "m_i",
    "m_b",
    "m_h",
    "m_u",
    "m_e",
    "m_p",
    "m_s",
    "m_c",
    "m_",
)

CPP_KEYWORDS_AND_MACROS: set[str] = {
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "auto",
    "bitand",
    "bitor",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "compl",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "not",
    "not_eq",
    "nullptr",
    "operator",
    "or",
    "or_eq",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
    "xor",
    "xor_eq",
    # Common Windows macros
    "min",
    "max",
    "near",
    "far",
    "interface",
    "IN",
    "OUT",
    "DELETE",
    "VOID",
    "Yield",
    "small",
    "relative",
    "absolute",
    "ignore",
    "ERROR",
    "NULL",
}

SDK_TYPE_NAMES: set[str] = {
    "Duration",
    "Distance",
    "Damage",
    "Mana",
    "Health",
    "AngleDeg",
    "WorldPos",
    "Vec2",
    "Vec3",
    "QAngle",
    "Handle",
}

ABILITY_BASE_RESERVED: set[str] = SDK_TYPE_NAMES | {
    "h_",
    "SubmitOrder",
    "CanCastAtPos",
    "CanCastOnUnit",
    "CastAtPredictedImpl",
    "kDefaultCastBuffer",
    "Id",
    "RawAbility",
    "Behavior",
    "HasBehavior",
    "EffectiveDamage",
    "EffectiveDisable",
    "Level",
    "IsReady",
    "IsCastable",
    "IsChannelling",
    "IsInAbilityPhase",
    "IsHidden",
    "IsToggled",
    "IsAutoCastEnabled",
    "CanUpgrade",
    "Upgrade",
    "Cooldown",
    "ManaCost",
    "CastRange",
    "CastPoint",
    "ChannelTime",
    "Owner",
    "Cast",
    "CastSmart",
    "ReadSchemaField",
    "ReadSpecial",
    "CanTrigger",
    "Trigger",
    "CanCastOn",
    "CastOn",
    "CanCast",
    "CanCastAt",
    "CastAt",
    "CastAtPredicted",
    "CanToggle",
    "Toggle",
    "CanCastVector",
    "CastVector",
    "ToggleAutoCast",
    "kId",
    "kIsNuke",
    "kIsDisable",
    "kIsShield",
    "kIsHealthRestore",
    "kIsManaRestore",
}

ITEM_BASE_RESERVED: set[str] = ABILITY_BASE_RESERVED | {
    "Charges",
    "SecondaryCharges",
    "Slot",
    "InActiveSlot",
    "InBackpack",
    "InStash",
    "IsTPScrollSlot",
    "IsNeutralSlot",
    "IsItemEnabled",
}

HERO_BASE_RESERVED: set[str] = SDK_TYPE_NAMES | {
    "h_",
    "mod_",
    "Id",
    "GetHandle",
    "HandleRaw",
    "IsA",
    "ClassName",
    "Raw",
    "Schema",
    "RawSchema",
    "VCall",
    "CallVFunc",
    "Prop",
    "Field",
    "Get",
    "SetClient",
    "AsTrait",
    "Index",
    "GetIndex",
    "Name",
    "GetClassName",
    "GetUnitName",
    "Team",
    "GetTeamNum",
    "IsSameTeam",
    "IsAlive",
    "IsDormant",
    "Health",
    "GetHealth",
    "MaxHealth",
    "GetMaxHealth",
    "Pos",
    "GetAbsOrigin",
    "Dist2D",
    "GetOwner",
    "SetModel",
    "SetMeshGroupMask",
    "SetArcanaColorGem",
    "SetGlow",
    "GetHeroesInRadius",
    "ReadSchemaField",
    "Mana",
    "GetMana",
    "MaxMana",
    "GetMaxMana",
    "GetManaRegen",
    "GetHealthRegen",
    "GetPhysicalArmor",
    "GetMagicalResistance",
    "GetStatusResistance",
    "GetBarrier",
    "GetModifierProperty",
    "GetModifierPropertyHighest",
    "EffectiveHP",
    "QueryCapabilities",
    "MoveSpeed",
    "GetMoveSpeed",
    "GetAttackRange",
    "GetHealthBarOffset",
    "HasState",
    "IsStunned",
    "IsSilenced",
    "IsHexed",
    "IsInvulnerable",
    "IsAttackImmune",
    "IsDebuffImmune",
    "IsRunning",
    "IsChannellingAbility",
    "IsChanneling",
    "IsDisabled",
    "IsVisibleToEnemies",
    "IsIllusion",
    "IsClone",
    "BonePos",
    "Item",
    "GetItem",
    "GetItemById",
    "GetAbilityById",
    "HasModifierById",
    "GetModifierById",
    "HasBuff",
    "Has",
    "GetBuff",
    "GetAbility",
    "As",
    "GetItemByIndex",
    "Ability",
    "GetAbilityByIndex",
    "GetAbilityInSlot",
    "SpellAmplification",
    "HullRadius",
    "PredictPos",
    "AllActions",
    "Buff",
    "GetModifier",
    "HasModifier",
    "MoveTo",
    "Attack",
    "AttackTarget",
    "HoldPosition",
    "Stop",
    "GetCurrentLevel",
    "GetAbilityPoints",
    "GetStrengthTotal",
    "GetAgilityTotal",
    "GetIntellectTotal",
    "GetRecentDamage",
    "OriginalHero",
    "GetReplicatingOtherHeroModel",
    "GetFacetID",
    "PlayerID",
    "kHeroId",
    # Rich per-hero API emitted by write_hero_headers (Ultimate/Talents/
    # TalentAt/Facets/Facet/Role/Roles/Complexity + kSpec). Schema-derived
    # and ability getters must never claim these names; on a hypothetical
    # collision they are renamed, never the rich API.
    "Ultimate",
    "Talents",
    "TalentAt",
    "Facets",
    "Facet",
    "Role",
    "Roles",
    "Complexity",
}

UNIT_BASE_RESERVED: set[str] = set(HERO_BASE_RESERVED) | {"kClassId"}

MODIFIER_BASE_RESERVED: set[str] = SDK_TYPE_NAMES | {
    "h_",
    "Id",
    "ReadSchemaField",
    "GetName",
    "GetDuration",
    "GetDieTime",
    "GetRemainingTime",
    "GetStackCount",
    "IsDebuff",
    "GetAbility",
    "GetCaster",
    "GetParent",
    "kId",
}

BUILDING_KEYS: set[str] = {
    "barracks",
    "filler",
    "fort",
    "fountain",
    "halloffame",
    "lantern",
    "lotuspool",
    "mangotree",
    "neutralitemstash",
    "watch_tower",
    "shop",
    "healer",
    "tower",
    "twin_gate",
    "underlord_portal",
    "xp_fountain",
    "building",
    "holdouttower",
    "rotatablebuilding",
    "aghsfort_watch_tower",
    "aghsfort_aziyog_underlord_portal",
    "templar_gate",
}


@dataclass
class SchemaFieldDef:
    raw_name: str
    cpp_type: str


@dataclass
class AbilityMeta:
    cpp_cls: str
    enum_ident: str
    raw_name: str
    hero_folder: str = ""
    specials: list[str] = field(default_factory=list)
    schema_fields: list[SchemaFieldDef] = field(default_factory=list)
    behavior_flags: set[str] = field(default_factory=set)
    base_cls: str = "CAbilityBase"
    is_nuke: bool = False
    is_disable: bool = False
    is_shield: bool = False
    is_health_restore: bool = False
    is_mana_restore: bool = False


@dataclass
class UnitClassMeta:
    cpp_cls: str
    enum_ident: str
    engine_name: str
    is_building: bool
    schema_fields: list[SchemaFieldDef] = field(default_factory=list)


def fnv1a_32(text: str) -> int:
    h = 2166136261
    for b in text.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def sanitize_ident(s: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", s)
    if s and s[0].isdigit():
        s = "_" + s
    if s in CPP_KEYWORDS_AND_MACROS:
        s = s + "_"
    return s


def to_pascal(s: str) -> str:
    parts = [p for p in re.split(r"[^A-Za-z0-9]+", s) if p]
    out = "".join(p[0].upper() + p[1:] for p in parts)
    if out and out[0].isdigit():
        out = "_" + out
    return out


def to_snake(s: str) -> str:
    s1 = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", s)
    return re.sub(r"[^A-Za-z0-9]+", "_", s1).strip("_").lower()


def pick_unique_method(
    cand: str, fallback_prefix: str, reserved: set[str], used: set[str], raw_hint: str
) -> str:
    if (
        cand in reserved
        or cand in CPP_KEYWORDS_AND_MACROS
        or cand in used
        or (cand and cand[0].isdigit())
    ):
        stripped = raw_hint[2:] if raw_hint.startswith("m_") else raw_hint
        parts2 = [p for p in re.split(r"_+", stripped) if p]
        cand = fallback_prefix + (
            "".join(p[0].upper() + p[1:] for p in parts2) if parts2 else raw_hint
        )
    base = cand
    idx = 2
    while cand in reserved or cand in CPP_KEYWORDS_AND_MACROS or cand in used:
        cand = f"{base}_{idx}"
        idx += 1
    used.add(cand)
    return cand


def field_to_method_name(
    raw_name: str, extra_reserved: set[str], used: set[str]
) -> str:
    s = raw_name
    for p in FIELD_PREFIXES:
        if s.startswith(p) and len(s) > len(p):
            s = s[len(p) :]
            break
    parts = [p for p in re.split(r"_+", s) if p]
    cand = (
        "".join(p[0].upper() + p[1:] for p in parts) if parts else ("Field_" + raw_name)
    )
    return pick_unique_method(cand, "Field_", extra_reserved, used, raw_name)


BLOB_CPP_TYPE_BY_SIZE: dict[int, str] = {
    1: "uint8_t",
    2: "uint16_t",
    4: "int32_t",
    8: "uint64_t",
}

# FIELD_ARRAY element spellings -> SDK element types. Unlike scalar FIELDs,
# `Vec3` stays Vec3 (arrays hold raw vectors: bone bounds, directions), and
# `char` is a real element type for inline string buffers. `CHandle` maps to
# the 8-byte SDK Handle but keeps its 4-byte wire stride (see
# FIELD_ARRAY_WIRE_SIZES), so handle arrays widen element-by-element.
FIELD_ARRAY_ELEMENT_TYPES: dict[str, str] = {
    "bool": "bool",
    "char": "char",
    "int8_t": "int8_t",
    "uint8_t": "uint8_t",
    "int16_t": "int16_t",
    "uint16_t": "uint16_t",
    "int32_t": "int32_t",
    "uint32_t": "uint32_t",
    "int64_t": "int64_t",
    "uint64_t": "uint64_t",
    "float": "float",
    "double": "double",
    "Vec2": "Vec2",
    "Vec3": "Vec3",
    "Vec4": "Vec4",
    "QAngle": "QAngle",
    "Color": "Color",
    "void*": "uintptr_t",
    "CHandle": "Handle",
}

# Dump comment spellings for engine string/KV carriers -> StringKind.
# `CUtlStringToken` is a 4-byte hash token, not a pointer or inline buffer.
STRING_COMMENT_KINDS: dict[str, str] = {
    "CUtlString": "UtlString",
    "CBufferString": "UtlString",
    "CGameSoundEventName": "UtlString",
    "CPanoramaImageName": "UtlString",
    "CUtlSymbolLarge": "UtlSymbolLarge",
    "CGlobalSymbol": "UtlSymbolLarge",
    "CUtlSymbol": "UtlSymbolSmall",
    "CUtlStringToken": "Token",
    "KeyValues": "KeyValues",
    "KeyValues3": "KeyValues",
}

# Maximum FIELD_ARRAY byte size, used by the generated indexed accessor to
# size its probe buffer. Overwritten during regen; the literal is only a
# conservative floor (largest current array is uint64[256] == 2048).
FIELD_ARRAY_PROBE_FLOOR = 2048


# Codegen skip accounting. Every schema input that does NOT become a typed
# accessor is counted here instead of being silently dropped; main() prints
# the totals so the report shows exactly what was skipped and why.
CODEGEN_STATS: Counter = Counter()


def parse_schema_fields(hpp_path: Path) -> list[SchemaFieldDef]:
    txt = hpp_path.read_text(encoding="utf-8", errors="ignore")
    out: list[SchemaFieldDef] = []
    seen_names: set[str] = set()
    for fname, ftype, comment in re.findall(
        r"\bFIELD\((m_\w+),\s*([^)]+)\)[ \t]*;[ \t]*(?://[ \t]*([^\n]*))?", txt
    ):
        mapped = SCHEMA_TYPE_MAP.get(ftype.strip())
        if fname in seen_names:
            continue
        if _comment_array_shape(comment) is not None:
            # Fixed inline arrays (CHandle[N], ...) are owned by the
            # FieldArrayId registry: a scalar getter would read only the first
            # element (and, for CHandle, at the wrong width).
            seen_names.add(fname)
            CODEGEN_STATS["skip_field_array_scalar"] += 1
            continue
        if not mapped:
            # No scalar mapping (arrays use FIELD_ARRAY, not FIELD) - count it.
            CODEGEN_STATS[f"skip_field_unknown_type:{ftype.strip()}"] += 1
            continue
        seen_names.add(fname)
        out.append(SchemaFieldDef(raw_name=fname, cpp_type=mapped))
    # Newer dumps emit opaque fixed-size fields as FIELD_BLOB(m_name, N).
    # Expose the small ones as raw integer reads so the typed API keeps them.
    for fname, size in re.findall(r"\bFIELD_BLOB\((m_\w+),\s*(\d+)\)", txt):
        if fname in seen_names:
            continue
        mapped = BLOB_CPP_TYPE_BY_SIZE.get(int(size))
        if not mapped:
            # Genuinely irreducible without a field-specific overlay struct
            # (e.g. 24-byte vectors-of-handles, 64-byte order blobs) — count it.
            CODEGEN_STATS[f"skip_blob_size:{size}"] += 1
            continue
        seen_names.add(fname)
        out.append(SchemaFieldDef(raw_name=fname, cpp_type=mapped))
    # Fixed arrays (FIELD_ARRAY) have no per-element typed reader yet — count it.
    for _ in re.findall(r"\bFIELD_ARRAY\((m_\w+),\s*([^,)]+),", txt):
        CODEGEN_STATS["skip_field_array"] += 1
    return out


def merge_fields(dst: list[SchemaFieldDef], src: list[SchemaFieldDef]) -> None:
    seen = {f.raw_name for f in dst}
    for f in src:
        if f.raw_name not in seen:
            seen.add(f.raw_name)
            dst.append(f)


def schema_field_ident(fname: str) -> str:
    """Identifier used for a schema field inside schema::FieldId."""
    return (fname + "_") if fname in CPP_KEYWORDS_AND_WIN_MACROS else fname


def emit_schema_methods(
    fields: list[SchemaFieldDef],
    base_reserved: set[str],
    used: set[str],
    indent: str = "    ",
) -> list[str]:
    lines: list[str] = []
    for f in fields:
        mname = field_to_method_name(f.raw_name, base_reserved, used)
        ident = schema_field_ident(f.raw_name)
        # Typed, compile-time-checked field id instead of a bare FNV literal.
        # FieldTrait<FieldId>::kKnown turns a stale dump into a hard error
        # rather than a silent fallback at runtime.
        lines.append(
            f"{indent}{f.cpp_type} {mname}() const noexcept "
            f"{{ return ReadField<{f.cpp_type}>(schema::FieldId::{ident}); }} "
            f"// {f.raw_name}"
        )
    return lines


SPECIAL_GENERIC_EXCLUDES: set[str] = {
    "pct",
    "percent",
    "percentage",
    "perc",
    "multiplier",
    "mult",
    "factor",
    "count",
    "chance",
    "amp",
    "amplification",
    "amplify",
    "reduction",
    "reduce",
    "steal",
    "share",
    "threshold",
    "stack",
    "stacks",
    "level",
    "levels",
    "armor",
    "speed",
    "movespeed",
    "rate",
    "ratio",
    "scale",
    "per",
    "growth",
    "incoming",
    "does",
    "full",
    "angle",
    "cone",
    "tooltip",
    "pierces",
    "can",
    "is",
    "has",
    "applies",
    "charges",
    "bounces",
    "gold",
    "xp",
    "stats",
    "status",
    "resist",
    "resistance",
    "str",
    "agi",
    "int",
    "strength",
    "agility",
    "intellect",
    "intelligence",
    "evasion",
    "lifesteal",
    "crit",
    "weight",
    "priority",
    "flag",
    "flags",
    "type",
    "mode",
    "index",
    "max_units",
    "vision_cone",
    "bonus_stats",
    "dynamic_value",
    "interval_count",
    "damage_type",
    "aoe_increase",
    "to",
}

SPECIAL_DURATION_NOUNS: set[str] = {
    "duration",
    "cooldown",
    "delay",
    "interval",
    "lifetime",
    "castpoint",
}

SPECIAL_DURATION_PAIRS: set[tuple[str, str]] = {
    ("channel", "time"),
    ("cast", "point"),
    ("restore", "time"),
    ("expire", "time"),
    ("land", "time"),
    ("travel", "time"),
    ("return", "time"),
    ("reincarnate", "time"),
    ("delay", "time"),
    ("think", "interval"),
    ("burn", "time"),
    ("fade", "time"),
    ("lingering", "duration"),
    ("stun", "time"),
    ("lock", "time"),
}

SPECIAL_DISTANCE_NOUNS: set[str] = {
    "radius",
    "aoe",
    "range",
    "distance",
    "dist",
    "width",
    "length",
}

SPECIAL_QUALIFIERS: set[str] = {
    "scepter",
    "shard",
    "hero",
    "creep",
    "base",
    "min",
    "max",
    "bonus",
    "initial",
    "final",
    "start",
    "end",
    "total",
    "flat",
    "instant",
    "self",
    "enemy",
    "ally",
    "target",
    "tooltip",
    "override",
    "ability",
    "2",
    "3",
    "4",
}


SPECIAL_BOOL_PREFIXES: set[str] = {
    "has",
    "is",
    "applies",
    "does",
    "affects",
    "can",
}

# Raw special keys pinned to float even though a generic rule would retype
# them. Populate only with build-breaking or semantically disputed keys;
# every entry must name the reason in a comment.
SPECIAL_FORCE_FLOAT: set[str] = set()


# Previously generated kSpecialKinds table (hash -> rtype string), loaded from
# the existing special_kinds.gen.hpp before codegen. infer_special_type()
# consults it after the canonical pins, so a deliberate type survives
# heuristic refactors: the generated table is authoritative across runs.
_PREV_SPECIAL_KINDS: dict[int, str] = {}

_PREV_KIND_TO_RTYPE: dict[str, str] = {
    "Float": "float",
    "Bool": "bool",
    "Duration": "Duration",
    "Distance": "Distance",
    "Damage": "Damage",
    "Mana": "Mana",
    "Health": "Health",
}


def load_prev_special_kinds(out_dir: Path) -> int:
    """Load hash->rtype from the previously generated header, if present."""
    _PREV_SPECIAL_KINDS.clear()
    fp = out_dir / "special_kinds.gen.hpp"
    if not fp.is_file():
        return 0
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    for hval, kind in re.findall(
        r"\{0x([0-9A-Fa-f]{8})u,\s*SpecialValueKind::(\w+)\}", txt
    ):
        rtype = _PREV_KIND_TO_RTYPE.get(kind)
        if rtype:
            _PREV_SPECIAL_KINDS.setdefault(int(hval, 16), rtype)
    return len(_PREV_SPECIAL_KINDS)


def infer_special_type(key_name: str) -> str:
    # 1. Hand-curated canonical pins (CANONICAL_SPECIAL_TYPE_BY_STR).
    pinned = CANONICAL_SPECIAL_TYPE_BY_STR.get(key_name)
    if pinned is not None:
        return pinned
    # 2. Previously generated table: authoritative across runs.
    prev = _PREV_SPECIAL_KINDS.get(fnv1a_32(key_name))
    if prev is not None:
        return prev
    # 3. Naming heuristic for never-seen keys.
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", key_name)
    toks = [t for t in re.split(r"[^A-Za-z0-9]+", s.lower()) if t]
    if not toks:
        return "float"
    tset = set(toks)
    if key_name in SPECIAL_FORCE_FLOAT:
        return "float"

    # Predicate prefixes (has_/is_/applies_/does_/affects_/can_) are 0/1
    # flags in npc data; ReadSpecial<bool> maps them without precision loss.
    if toks[0] in SPECIAL_BOOL_PREFIXES:
        return "bool"

    qual_tail = [t for t in toks if t not in SPECIAL_QUALIFIERS]
    qlast = qual_tail[-1] if qual_tail else toks[-1]
    qpair = tuple(qual_tail[-2:]) if len(qual_tail) >= 2 else ()

    # Duration-headed keys are times even when they also mention armor,
    # speed, count, chance, reduction, ... (those blanket excludes only
    # apply to non-time-headed keys below). Checked BEFORE the generic
    # excludes so e.g. armor_duration / movespeed_duration keep Duration.
    if qlast in SPECIAL_DURATION_NOUNS or qpair in SPECIAL_DURATION_PAIRS:
        if "regen" not in tset or qlast == "duration":
            return "Duration"
    if (tset & SPECIAL_DURATION_NOUNS) and not (
        tset
        & {
            "damage",
            "dmg",
            "radius",
            "aoe",
            "range",
            "distance",
            "width",
            "length",
            "mana",
            "manacost",
            "health",
            "hp",
            "heal",
            "regen",
        }
    ):
        return "Duration"

    if tset & SPECIAL_GENERIC_EXCLUDES:
        return "float"

    if qlast in SPECIAL_DISTANCE_NOUNS or key_name.lower() == "area_of_effect":
        return "Distance"
    if (tset & SPECIAL_DISTANCE_NOUNS) and not (
        tset
        & {
            "damage",
            "dmg",
            "duration",
            "cooldown",
            "delay",
            "time",
            "interval",
            "mana",
            "manacost",
            "health",
            "hp",
            "heal",
            "regen",
        }
    ):
        return "Distance"

    if (qlast in {"damage", "dmg"} or "damage_absorb" in key_name.lower()) and not (
        tset & {"health", "hp", "heal", "mana", "manacost", "regen", "block"}
    ):
        return "Damage"
    if (tset & {"damage", "dmg"}) and not (
        tset
        & {
            "duration",
            "cooldown",
            "delay",
            "time",
            "interval",
            "radius",
            "aoe",
            "range",
            "distance",
            "width",
            "length",
            "mana",
            "manacost",
            "health",
            "hp",
            "heal",
            "regen",
            "block",
        }
    ):
        return "Damage"

    if (tset & {"mana", "manacost"}) and not (
        tset
        & {
            "damage",
            "dmg",
            "duration",
            "cooldown",
            "delay",
            "time",
            "interval",
            "radius",
            "aoe",
            "range",
            "distance",
            "width",
            "length",
            "health",
            "hp",
            "heal",
            "regen",
            "pool",
            "scepter",
        }
    ):
        if tset & {
            "restore",
            "gain",
            "amount",
            "cost",
            "manacost",
            "burned",
            "burn",
            "replenish",
            "bonus",
            "drain",
        }:
            return "Mana"

    if (tset & {"health", "hp", "heal"}) and not (
        tset
        & {
            "damage",
            "dmg",
            "duration",
            "cooldown",
            "delay",
            "time",
            "interval",
            "radius",
            "aoe",
            "range",
            "distance",
            "width",
            "length",
            "mana",
            "manacost",
            "regen",
            "pool",
        }
    ):
        if tset & {
            "restore",
            "gain",
            "amount",
            "cost",
            "sacrifice",
            "lost",
            "replenish",
            "bonus",
            "heal",
            "additive",
        }:
            return "Health"

    return "float"


def classify_ability_base(behavior_flags: set[str], is_item: bool) -> str:
    if "DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING" in behavior_flags:
        return "CVectorTargetItem" if is_item else "CVectorTargetAbility"
    has_unit = "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET" in behavior_flags
    has_point = "DOTA_ABILITY_BEHAVIOR_POINT" in behavior_flags
    has_auto = "DOTA_ABILITY_BEHAVIOR_AUTOCAST" in behavior_flags
    has_toggle = "DOTA_ABILITY_BEHAVIOR_TOGGLE" in behavior_flags
    has_no_target = "DOTA_ABILITY_BEHAVIOR_NO_TARGET" in behavior_flags
    if has_unit and has_point:
        return "CTargetedPointOrUnitItem" if is_item else "CTargetedPointOrUnitAbility"
    if has_auto and has_unit and not is_item:
        return "CAutoCastAbility"
    if has_unit:
        return "CTargetedUnitItem" if is_item else "CTargetedUnitAbility"
    if has_point:
        return "CTargetedPointItem" if is_item else "CTargetedPointAbility"
    if has_toggle:
        return "CToggleItem" if is_item else "CToggleAbility"
    if has_no_target:
        return "CNoTargetItem" if is_item else "CNoTargetAbility"
    return "CPassiveItem" if is_item else "CAbilityBase"


def emit_special_methods(
    sp_keys: list[str],
    sp_str_to_enum: dict[str, str],
    used: set[str],
    indent: str = "    ",
    base_reserved: set[str] = ABILITY_BASE_RESERVED,
    canonical_by_key: dict[str, tuple[str, str]] | None = None,
) -> list[str]:
    """Emit exactly one canonical typed accessor per SpecialKey in the class.

    canonical_by_key maps SpecialKey enum member -> (name, rtype) for
    hand-written canonicals (CANONICAL_ITEMS / hero headers). Generated
    duplicates of an already-canonical key, and every legacy Special_*
    fallback name, are emitted as [[deprecated]] aliases with the legacy
    name, type and body so existing call sites keep compiling and behaving
    identically. Use special::get<Key>(obj, lvl) for the key-generic path.
    """
    lines: list[str] = []
    key_to_canon: dict[str, tuple[str, str]] = dict(canonical_by_key or {})
    # Shadow set reproducing the legacy naming 1:1 so each historical
    # Special_* name survives as a deprecated alias.
    old_used: set[str] = set(used)
    for sp in sp_keys:
        enum_member = sp_str_to_enum.get(sp)
        if not enum_member:
            continue
        rtype = infer_special_type(sp)
        cand = to_pascal(sp) or ("Special_" + sanitize_ident(sp))
        old_name = pick_unique_method(cand, "Special_", base_reserved, old_used, sp)
        if enum_member in key_to_canon:
            canon_name, _ = key_to_canon[enum_member]
            if old_name != canon_name:
                lines.append(
                    f'{indent}[[deprecated("Use {canon_name}()")]] {rtype} {old_name}(int32_t lvl = -1) const noexcept '
                    f"{{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
                )
                CODEGEN_STATS["special_deprecated_alias"] += 1
            else:
                CODEGEN_STATS["special_canonical_unchanged"] += 1
            continue
        # Canonical name: deterministic Value-suffix on collision, never the
        # ad-hoc Special_ prefix (no random/positional suffixes anywhere).
        new_cand = cand
        if (
            new_cand in base_reserved
            or new_cand in CPP_KEYWORDS_AND_MACROS
            or new_cand in used
            or (new_cand and new_cand[0].isdigit())
        ):
            new_cand = new_cand + "Value"
        new_name = pick_unique_method(new_cand, "Special_", base_reserved, used, sp)
        key_to_canon[enum_member] = (new_name, rtype)
        lines.append(
            f"{indent}{rtype} {new_name}(int32_t lvl = -1) const noexcept "
            f"{{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
        )
        CODEGEN_STATS["special_canonical"] += 1
        if old_name != new_name:
            lines.append(
                f'{indent}[[deprecated("Use {new_name}()")]] {rtype} {old_name}(int32_t lvl = -1) const noexcept '
                f"{{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
            )
            CODEGEN_STATS["special_deprecated_alias"] += 1
    return lines


CANONICAL_SPECIAL_KEYS: list[tuple[str, str]] = [
    ("BlinkRange", "blink_range"),
    ("BlinkRangeClamp", "blink_range_clamp"),
    ("BlinkDamageCooldown", "blink_damage_cooldown"),
    ("SheepDuration", "sheep_duration"),
    ("SheepMovementSpeed", "sheep_movement_speed"),
    ("ManaRestore", "mana_restore"),
    ("HealthRestore", "health_restore"),
    ("LaserDamage", "laser_damage"),
    ("DurationHero", "duration_hero"),
    ("RadiusExplosion", "radius_explosion"),
    ("Radius", "radius"),
    ("SplashRadius", "splash_radius"),
    ("Damage", "damage"),
    ("Duration", "duration"),
    ("OutpostRadius", "outpost_radius"),
    ("FluxDuration", "duration"),
    ("FluxDamagePerSecond", "damage_per_second"),
    ("FluxSearchRadius", "search_radius_scepter"),
    ("SparkDamage", "spark_damage"),
    ("SparkRadius", "radius"),
    ("SparkActivationDelay", "activation_delay"),
    ("TempestDuration", "duration"),
    ("MagneticAttackSpeed", "attack_speed_bonus"),
    ("PushLength", "push_length"),
    ("DamageAbsorb", "damage_absorb"),
    ("ShieldDuration", "buff_duration"),
    # ---- Frequency-pinned extension (top special_str by use count).
    # Each entry reuses the already-emitted Pascal member name, so the
    # SpecialKey enum is byte-identical; the entry only marks the key
    # canonical and pins its value type via CANONICAL_SPECIAL_TYPE_BY_STR.
    # Two high-frequency keys ("movespeed", "bonus_movespeed") own a _2
    # member today (case-collision losers) and are therefore pin-only:
    # they appear in the type map below but NOT here, so no member is
    # ever renamed and no new _2 suffix is created.
    ("AbilityCooldown", "AbilityCooldown"),
    ("BonusDamage", "bonus_damage"),
    ("BonusArmor", "bonus_armor"),
    ("BonusAttackSpeed", "bonus_attack_speed"),
    ("BonusHealth", "bonus_health"),
    ("Speed", "speed"),
    ("BonusIntellect", "bonus_intellect"),
    ("BonusStrength", "bonus_strength"),
    ("BonusManaRegen", "bonus_mana_regen"),
    ("SlowDuration", "slow_duration"),
    ("AbilityCastRange", "AbilityCastRange"),
    ("ProjectileSpeed", "projectile_speed"),
    ("BonusMana", "bonus_mana"),
    ("StunDuration", "stun_duration"),
    ("BonusAllStats", "bonus_all_stats"),
    ("BonusAgility", "bonus_agility"),
    ("AuraRadius", "aura_radius"),
    ("Slow", "slow"),
    ("BonusMovementSpeed", "bonus_movement_speed"),
    ("DebuffDuration", "debuff_duration"),
    ("MovementSlow", "movement_slow"),
    ("AbilityManaCost", "AbilityManaCost"),
    ("MovementSpeed", "movement_speed"),
    ("ManaRegen", "mana_regen"),
    ("VisionRadius", "vision_radius"),
    ("AttackSpeed", "attack_speed"),
    ("AbilityCharges", "AbilityCharges"),
    ("TickInterval", "tick_interval"),
    ("TickRate", "tick_rate"),
    ("KnockbackDuration", "knockback_duration"),
    ("Range", "range"),
    ("NeutralChanceToCast", "neutral_chance_to_cast"),
    ("NeutralCastAttemptCooldown", "neutral_cast_attempt_cooldown"),
    ("SpellAmp", "spell_amp"),
    ("HealthRegen", "health_regen"),
    ("AbilityChargeRestoreTime", "AbilityChargeRestoreTime"),
    ("StatusResistance", "status_resistance"),
    ("HpRegen", "hp_regen"),
    ("BaseDamage", "base_damage"),
    ("KnockbackDistance", "knockback_distance"),
    ("MaxStacks", "max_stacks"),
    ("CastRangeBonus", "cast_range_bonus"),
    ("ModelScale", "model_scale"),
    ("MagicResistance", "magic_resistance"),
    ("LingerDuration", "linger_duration"),
    ("MaxLevel", "max_level"),
    ("MaxCharges", "max_charges"),
    ("MagicResist", "magic_resist"),
    ("BonusAttackRange", "bonus_attack_range"),
    ("Armor", "armor"),
    ("VisionDuration", "vision_duration"),
    ("AttackRangeBonus", "attack_range_bonus"),
    ("MovespeedSlow", "movespeed_slow"),
    ("Delay", "delay"),
    ("DamagePct", "damage_pct"),
    ("IllusionDuration", "illusion_duration"),
    ("DamageInterval", "damage_interval"),
    ("Evasion", "evasion"),
    ("DamageReduction", "damage_reduction"),
    ("FadeTime", "fade_time"),
    ("DamageThreshold", "damage_threshold"),
    ("MaxDistance", "max_distance"),
    ("ImpactRadius", "impact_radius"),
    ("BurnDuration", "burn_duration"),
    ("MoveSpeed", "move_speed"),
    ("CastRange", "cast_range"),
    ("StackDuration", "stack_duration"),
    ("ImpactDamage", "impact_damage"),
    ("CastAnimation", "cast_animation"),
    ("SpellLifesteal", "spell_lifesteal"),
    ("AnimationRate", "animation_rate"),
    ("DamageDelay", "damage_delay"),
    ("MaxDuration", "max_duration"),
    ("ThinkInterval", "think_interval"),
    ("AuraHealthRegen", "aura_health_regen"),
    ("PaintDuration", "paint_duration"),
    ("BurnInterval", "burn_interval"),
    ("CritMultiplier", "crit_multiplier"),
    ("Value", "value"),
    ("BonusSpellAmp", "bonus_spell_amp"),
    ("ArmorReduction", "armor_reduction"),
    ("MaxDamage", "max_damage"),
    ("AreaOfEffect", "area_of_effect"),
    ("TurnRate", "turn_rate"),
    ("SilenceDuration", "silence_duration"),
    ("AttackDamage", "attack_damage"),
    ("DamageBonus", "damage_bonus"),
    ("Count", "count"),
    ("IllusionEffectiveness", "illusion_effectiveness"),
    ("AbilityDuration", "AbilityDuration"),
    ("AttackSlow", "attack_slow"),
    ("HpRegenAmp", "hp_regen_amp"),
    ("SlowPct", "slow_pct"),
    ("Health", "health"),
    ("SlowResistance", "slow_resistance"),
]

# Authoritative SpecialKey value types, keyed by raw special string.
# infer_special_type() consults this map FIRST, then the previously
# generated kSpecialKinds table (cross-run stability), then the
# naming heuristic. Positive task rules (damage/cooldown/range/mana/
# health/duration/...) apply; generic-exclude tokens (pct, regen, pool,
# tooltip, chance, count, reduction, ...) keep float, and conflicting
# quantity tokens (e.g. damage_delay) keep the heuristic float instead
# of a wrong strong type. Entries whose type equals the heuristic are
# pure stability pins; the deliberate upgrades are marked UPGRADE.
CANONICAL_SPECIAL_TYPE_BY_STR: dict[str, str] = {
    "blink_range": "Distance",
    "blink_range_clamp": "Distance",
    "blink_damage_cooldown": "Duration",
    "sheep_duration": "Duration",
    "sheep_movement_speed": "float",
    "mana_restore": "Mana",
    "health_restore": "Health",
    "laser_damage": "Damage",
    "duration_hero": "Duration",
    "radius_explosion": "Distance",
    "radius": "Distance",
    "splash_radius": "Distance",
    "damage": "Damage",
    "duration": "Duration",
    "outpost_radius": "Distance",
    "damage_per_second": "Damage",
    "search_radius_scepter": "Distance",
    "spark_damage": "Damage",
    "activation_delay": "Duration",
    "buff_duration": "Duration",
    "attack_speed_bonus": "float",
    "push_length": "Distance",
    "damage_absorb": "Damage",
    "AbilityCooldown": "Duration",
    "bonus_damage": "Damage",
    "bonus_armor": "float",
    "bonus_attack_speed": "float",
    "bonus_health": "Health",
    "speed": "float",
    "bonus_intellect": "float",
    "bonus_strength": "float",
    "bonus_mana_regen": "float",
    "slow_duration": "Duration",
    "AbilityCastRange": "Distance",
    "projectile_speed": "Distance",  # UPGRADE (was heuristic float)
    "bonus_mana": "Mana",
    "stun_duration": "Duration",
    "bonus_all_stats": "float",
    "bonus_agility": "float",
    "aura_radius": "Distance",
    "slow": "float",
    "bonus_movement_speed": "float",
    "debuff_duration": "Duration",
    "movement_slow": "float",
    "AbilityManaCost": "Mana",  # UPGRADE (was heuristic float)
    "movement_speed": "float",
    "mana_regen": "float",
    "vision_radius": "Distance",
    "attack_speed": "float",
    "AbilityCharges": "float",
    "tick_interval": "Duration",
    "tick_rate": "float",
    "knockback_duration": "Duration",
    "range": "Distance",
    "neutral_chance_to_cast": "float",
    "neutral_cast_attempt_cooldown": "Duration",
    "spell_amp": "float",
    "health_regen": "float",
    "AbilityChargeRestoreTime": "Duration",
    "status_resistance": "float",
    "hp_regen": "float",
    "base_damage": "Damage",
    "knockback_distance": "Distance",
    "max_stacks": "float",
    "cast_range_bonus": "Distance",
    "model_scale": "float",
    "magic_resistance": "float",
    "linger_duration": "Duration",
    "max_level": "float",
    "max_charges": "float",
    "movespeed": "float",
    "magic_resist": "float",
    "bonus_attack_range": "Distance",
    "armor": "float",
    "vision_duration": "Duration",
    "attack_range_bonus": "Distance",
    "movespeed_slow": "float",
    "delay": "Duration",
    "damage_pct": "float",
    "illusion_duration": "Duration",
    "damage_interval": "Duration",
    "evasion": "float",
    "damage_reduction": "float",
    "fade_time": "Duration",
    "damage_threshold": "float",
    "max_distance": "Distance",
    "impact_radius": "Distance",
    "burn_duration": "Duration",
    "move_speed": "float",
    "cast_range": "Distance",
    "stack_duration": "Duration",
    "impact_damage": "Damage",
    "cast_animation": "float",
    "spell_lifesteal": "float",
    "animation_rate": "float",
    "damage_delay": "Duration",
    "max_duration": "Duration",
    "think_interval": "Duration",
    "aura_health_regen": "float",
    "paint_duration": "Duration",
    "burn_interval": "Duration",
    "crit_multiplier": "float",
    "value": "float",
    "bonus_spell_amp": "float",
    "armor_reduction": "float",
    "bonus_movespeed": "float",
    "max_damage": "Damage",
    "area_of_effect": "Distance",
    "turn_rate": "float",
    "silence_duration": "Duration",
    "attack_damage": "Damage",
    "damage_bonus": "Damage",
    "count": "float",
    "illusion_effectiveness": "float",
    "AbilityDuration": "Duration",
    "attack_slow": "float",
    "hp_regen_amp": "float",
    "slow_pct": "float",
    "health": "Health",  # UPGRADE (was heuristic float)
    "slow_resistance": "float",
    "heal": "Health",  # UPGRADE (was heuristic float)
    "mana": "Mana",  # UPGRADE (was heuristic float)
}

CANONICAL_ITEMS: list[tuple[str, str, str, str, list[tuple[str, str, str]]]] = [
    (
        "BlinkDagger",
        "Blink",
        "item_blink",
        "CTargetedPointItem",
        [
            ("MaxBlinkRange", "Distance", "BlinkRange"),
            ("ClampRange", "Distance", "BlinkRangeClamp"),
            ("DamageCooldown", "Duration", "BlinkDamageCooldown"),
        ],
    ),
    (
        "Sheepstick",
        "Sheepstick",
        "item_sheepstick",
        "CTargetedUnitItem",
        [
            ("HexDuration", "Duration", "SheepDuration"),
            ("TargetMoveSpeed", "float", "SheepMovementSpeed"),
        ],
    ),
    (
        "Bottle",
        "Bottle",
        "item_bottle",
        "CNoTargetItem",
        [
            ("ManaPerCharge", "Mana", "ManaRestore"),
            ("HealthPerCharge", "Health", "HealthRestore"),
        ],
    ),
    ("PowerTreads", "PowerTreads", "item_power_treads", "CNoTargetItem", []),
    ("SoulRing", "SoulRing", "item_soul_ring", "CNoTargetItem", []),
    (
        "ArcaneBoots",
        "ArcaneBoots",
        "item_arcane_boots",
        "CNoTargetItem",
        [("ManaPerCast", "Mana", "ManaRestore")],
    ),
    ("PhaseBoots", "PhaseBoots", "item_phase_boots", "CNoTargetItem", []),
    (
        "BlackKingBar",
        "BlackKingBar",
        "item_black_king_bar",
        "CNoTargetItem",
        [("AvatarDuration", "Duration", "Duration")],
    ),
    (
        "ForceStaff",
        "ForceStaff",
        "item_force_staff",
        "CTargetedUnitItem",
        [("PushDistance", "Distance", "PushLength")],
    ),
    (
        "HurricanePike",
        "HurricanePike",
        "item_hurricane_pike",
        "CTargetedUnitItem",
        [("PushDistance", "Distance", "PushLength")],
    ),
    (
        "EulsScepter",
        "EulsScepter",
        "item_cyclone",
        "CTargetedUnitItem",
        [("CycloneDuration", "Duration", "Duration")],
    ),
    (
        "WindWaker",
        "WindWaker",
        "item_wind_waker",
        "CTargetedUnitItem",
        [("CycloneDuration", "Duration", "Duration")],
    ),
    (
        "LotusOrb",
        "LotusOrb",
        "item_lotus_orb",
        "CTargetedUnitItem",
        [("ShellDuration", "Duration", "Duration")],
    ),
    (
        "Orchid",
        "Orchid",
        "item_orchid",
        "CTargetedUnitItem",
        [("SilenceDuration", "Duration", "Duration")],
    ),
    (
        "Bloodthorn",
        "Bloodthorn",
        "item_bloodthorn",
        "CTargetedUnitItem",
        [("SilenceDuration", "Duration", "Duration")],
    ),
    ("AbyssalBlade", "AbyssalBlade", "item_abyssal_blade", "CTargetedUnitItem", []),
    (
        "ShivasGuard",
        "ShivasGuard",
        "item_shivas_guard",
        "CNoTargetItem",
        [("BlastRadius", "Distance", "Radius")],
    ),
    (
        "Dagon",
        "Dagon",
        "item_dagon",
        "CTargetedUnitItem",
        [("BurstDamage", "Damage", "Damage")],
    ),
    (
        "Dagon5",
        "Dagon5",
        "item_dagon_5",
        "CTargetedUnitItem",
        [("BurstDamage", "Damage", "Damage")],
    ),
    (
        "EtherealBlade",
        "EtherealBlade",
        "item_ethereal_blade",
        "CTargetedUnitItem",
        [("EtherDuration", "Duration", "Duration")],
    ),
    (
        "GlimmerCape",
        "GlimmerCape",
        "item_glimmer_cape",
        "CTargetedUnitItem",
        [("BarrierAmount", "Damage", "DamageAbsorb")],
    ),
    ("MantaStyle", "MantaStyle", "item_manta", "CNoTargetItem", []),
    ("LinkensSphere", "LinkensSphere", "item_sphere", "CTargetedUnitItem", []),
    ("MagicWand", "MagicWand", "item_magic_wand", "CNoTargetItem", []),
    ("MagicStick", "MagicStick", "item_magic_stick", "CNoTargetItem", []),
    ("Pipe", "Pipe", "item_pipe", "CNoTargetItem", []),
    ("CrimsonGuard", "CrimsonGuard", "item_crimson_guard", "CNoTargetItem", []),
    ("Mekansm", "Mekansm", "item_mekansm", "CNoTargetItem", []),
    (
        "GuardianGreaves",
        "GuardianGreaves",
        "item_guardian_greaves",
        "CNoTargetItem",
        [],
    ),
    ("RodOfAtos", "RodOfAtos", "item_rod_of_atos", "CTargetedUnitItem", []),
    (
        "Gleipnir",
        "Gleipnir",
        "item_gungir",
        "CTargetedPointItem",
        [("RootRadius", "Distance", "Radius")],
    ),
    ("Nullifier", "Nullifier", "item_nullifier", "CTargetedUnitItem", []),
    ("ShadowBlade", "ShadowBlade", "item_invis_sword", "CNoTargetItem", []),
    ("SilverEdge", "SilverEdge", "item_silver_edge", "CNoTargetItem", []),
]

CANONICAL_BUFFS: list[tuple[str, str, str]] = [
    ("FountainAura", "Modifier_FountainAuraBuff", "modifier_fountain_aura_buff"),
    ("BottleRegen", "Modifier_BottleRegeneration", "modifier_bottle_regeneration"),
    ("SheepstickHex", "Modifier_SheepstickDebuff", "modifier_sheepstick_debuff"),
    ("EulsCyclone", "Modifier_EulCyclone", "modifier_eul_cyclone"),
    (
        "BlackKingBarImmune",
        "Modifier_BlackKingBarImmune",
        "modifier_black_king_bar_immune",
    ),
    ("LinkensSphere", "Modifier_ItemSphereTarget", "modifier_item_sphere_target"),
    ("LotusOrbActive", "Modifier_ItemLotusOrbActive", "modifier_item_lotus_orb_active"),
    ("GlimmerCape", "Modifier_ItemGlimmerCapeFade", "modifier_item_glimmer_cape_fade"),
    ("ShallowGrave", "Modifier_DazzleShallowGrave", "modifier_dazzle_shallow_grave"),
    (
        "FalsePromise",
        "Modifier_OracleFalsePromiseTimer",
        "modifier_oracle_false_promise_timer",
    ),
    (
        "AphoticShield",
        "Modifier_AbaddonAphoticShield",
        "modifier_abaddon_aphotic_shield",
    ),
    ("Teleporting", "Modifier_Teleporting", "modifier_teleporting"),
    ("ArcFluxAlone", "Modifier_ArcWarden_FluxAlone", "modifier_arc_warden_flux_alone"),
    (
        "TempestDouble",
        "Modifier_ArcWarden_TempestDouble",
        "modifier_arc_warden_tempest_double",
    ),
    ("RuneDoubleDamage", "Modifier_RuneDoubleDamage", "modifier_rune_doubledamage"),
    ("RuneHaste", "Modifier_RuneHaste", "modifier_rune_haste"),
    ("RuneArcane", "Modifier_RuneArcane", "modifier_rune_arcane"),
]

CANONICAL_ABILITIES: list[tuple[str, str]] = [
    ("Tinker_Laser", "tinker_laser"),
    ("Tinker_MarchOfTheMachines", "tinker_march_of_the_machines"),
    ("Tinker_Rearm", "tinker_rearm"),
    ("Tinker_KeenTeleport", "tinker_keen_teleport"),
    ("Tinker_DefenseMatrix", "tinker_defense_matrix"),
    ("ArcWarden_Flux", "arc_warden_flux"),
    ("ArcWarden_MagneticField", "arc_warden_magnetic_field"),
    ("ArcWarden_SparkWraith", "arc_warden_spark_wraith"),
    ("ArcWarden_TempestDouble", "arc_warden_tempest_double"),
]

CANONICAL_ABILITY_CLASS_MAP: dict[str, str] = {
    "tinkerlaser": "TinkerLaser",
    "tinkermarchofthemachines": "TinkerMarch",
    "tinkermarch": "TinkerMarch",
    "tinkerrearm": "TinkerRearm",
    "tinkerkeenteleport": "TinkerKeenTeleport",
    "arcwardenflux": "ArcWardenFlux",
    "arcwardenmagneticfield": "ArcWardenMagneticField",
    "arcwardensparkwraith": "ArcWardenSparkWraith",
    "arcwardentempestdouble": "ArcWardenTempestDouble",
}

CANONICAL_HEROES: list[tuple[str, str, str]] = [
    ("Tinker", "Tinker", "npc_dota_hero_tinker"),
    ("ArcWarden", "ArcWarden", "npc_dota_hero_arc_warden"),
]


def resolve_dir(
    repo_root: Path, explicit: Path | None, rel_sub: Path, candidates: tuple[Path, ...]
) -> Path | None:
    if explicit and explicit.exists():
        return explicit
    local = repo_root / rel_sub
    if local.exists():
        return local
    for c in candidates:
        if c.exists():
            return c
    return None


def _dota2dumped_candidates(repo_root: Path) -> tuple[Path, ...]:
    cands: list[Path] = []
    env_dir = _env_path("FENTANYL_DOTA2DUMPED_DIR")
    if env_dir is not None:
        # Accept both the repo root (hpp/interfaces.hpp inside) and the hpp
        # directory itself as FENTANYL_DOTA2DUMPED_DIR.
        if (env_dir / "interfaces.hpp").is_file():
            cands.append(env_dir)
        elif (env_dir / "hpp" / "interfaces.hpp").is_file():
            cands.append(env_dir / "hpp")
        else:
            cands.append(env_dir)
    local_hpp = repo_root / "dota2dumped-main" / "hpp"
    if local_hpp not in cands:
        cands.append(local_hpp)
    return tuple(cands)


def resolve_dump_dir(repo_root: Path, explicit: Path | None) -> Path | None:
    if explicit and explicit.exists():
        return explicit
    return newest_dump_dir(repo_root)


def resolve_vpk_dir(explicit: Path | None) -> Path | None:
    if explicit and (explicit / "pak01_dir.vpk").exists():
        return explicit
    for c in _vpk_candidates():
        if (c / "pak01_dir.vpk").exists():
            return c
    return None


ABILITY_SPECIAL_META_KEYS: set[str] = {
    "var_type",
    "LinkedSpecialBonus",
    "LinkedSpecialBonusOperation",
    "LinkedSpecialBonusField",
    "CalculateSpellDamageTooltip",
    "RequiresScepter",
    "RequiresShard",
    "levelkey",
    "ad_linked_abilities",
    "ad_linked_ability",
}


def _parse_kv_text(text: str) -> dict:
    tokens: list[str] = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in " \t\r\n":
            i += 1
        elif c == "/" and i + 1 < n and text[i + 1] == "/":
            nl = text.find("\n", i)
            i = n if nl == -1 else nl + 1
        elif c in "{}":
            tokens.append(c)
            i += 1
        elif c == '"':
            j = i + 1
            buf: list[str] = []
            while j < n:
                ch = text[j]
                if ch == "\\" and j + 1 < n:
                    buf.append(text[j + 1])
                    j += 2
                elif ch == '"':
                    j += 1
                    break
                else:
                    buf.append(ch)
                    j += 1
            tokens.append("".join(buf))
            i = j
        else:
            j = i
            while j < n and text[j] not in ' \t\r\n{}"':
                j += 1
            tokens.append(text[i:j])
            i = j

    stack: list[dict] = [{}]
    key: str | None = None
    for tok in tokens:
        if tok == "{":
            d: dict = {}
            if key is not None:
                stack[-1][key] = d
                key = None
            stack.append(d)
        elif tok == "}":
            if len(stack) > 1:
                stack.pop()
            key = None
        else:
            if key is None:
                key = tok
            else:
                stack[-1][key] = tok
                key = None
    return stack[0]


def _collect_ability_blocks(d: dict, out: dict[str, dict]) -> None:
    for k, v in d.items():
        if not isinstance(v, dict):
            continue
        is_hero_root = k.startswith("npc_dota_hero_")
        if (
            not is_hero_root
            and k not in ("Version", "ability_base")
            and (
                "AbilityBehavior" in v
                or "AbilityValues" in v
                or "AbilitySpecial" in v
                or "ItemCost" in v
            )
        ):
            out[k] = v
        else:
            _collect_ability_blocks(v, out)


def _extract_kv_special_keys(block: dict) -> list[str]:
    out: list[str] = []
    seen: set[str] = set()
    av = block.get("AbilityValues")
    if isinstance(av, dict):
        for k in av:
            if re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", k) and k not in seen:
                seen.add(k)
                out.append(k)
    aspec = block.get("AbilitySpecial")
    if isinstance(aspec, dict):
        for sub in aspec.values():
            if isinstance(sub, dict):
                for k in sub:
                    if (
                        k not in ABILITY_SPECIAL_META_KEYS
                        and re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", k)
                        and k not in seen
                    ):
                        seen.add(k)
                        out.append(k)
    return out


def parse_vpk_npc_scripts(
    vpk_dir: Path | None,
) -> tuple[
    dict[str, dict], dict[str, dict], dict[str, dict], dict[str, dict], dict[str, str]
]:
    if not vpk_dir or not (vpk_dir / "pak01_dir.vpk").exists():
        return {}, {}, {}, {}, {}
    data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    if len(data) < 12:
        return {}, {}, {}, {}, {}
    sig, ver, tree_size = struct.unpack_from("<III", data, 0)
    if sig != 0x55AA1234:
        return {}, {}, {}, {}, {}
    p = 12 + (16 if ver == 2 else 0)
    tree_end = min(len(data), p + tree_size)

    def read_str(pos: int) -> tuple[str, int]:
        end = data.index(b"\x00", pos)
        return data[pos:end].decode("utf-8", "ignore"), end + 1

    entries: dict[str, tuple[int, int, int, bytes]] = {}
    while p < tree_end:
        ext, p = read_str(p)
        if not ext:
            break
        while p < tree_end:
            path, p = read_str(p)
            if not path:
                break
            while p < tree_end:
                name, p = read_str(p)
                if not name:
                    break
                _, preload, arch, off, length, _ = struct.unpack_from(
                    "<IHHIIH", data, p
                )
                p += 18
                pre = data[p : p + preload] if preload else b""
                p += preload
                full = f"{path}/{name}.{ext}"
                if (
                    full == "scripts/npc/items.txt"
                    or full == "scripts/npc/npc_abilities.txt"
                    or full == "scripts/npc/npc_ability_ids.txt"
                    or full == "scripts/npc/npc_units.txt"
                    or full == "scripts/npc/npc_heroes.txt"
                    or (path == "scripts/npc/heroes" and ext == "txt")
                ):
                    entries[full] = (arch, off, length, pre)

    def read_entry_text(full: str) -> str:
        arch, off, length, pre = entries[full]
        if arch == 0x7FFF:
            return pre.decode("utf-8", "ignore")
        arch_path = vpk_dir / f"pak01_{arch:03d}.vpk"
        if not arch_path.exists():
            return ""
        with arch_path.open("rb") as af:
            af.seek(off)
            return (pre + af.read(length)).decode("utf-8", "ignore")

    items_kv: dict[str, dict] = {}
    abs_kv: dict[str, dict] = {}
    if "scripts/npc/items.txt" in entries:
        _collect_ability_blocks(
            _parse_kv_text(read_entry_text("scripts/npc/items.txt")), items_kv
        )
    if "scripts/npc/npc_abilities.txt" in entries:
        _collect_ability_blocks(
            _parse_kv_text(read_entry_text("scripts/npc/npc_abilities.txt")), abs_kv
        )
    heroes_raw: dict[str, dict] = {}
    for k in sorted(entries):
        if k.startswith("scripts/npc/heroes/"):
            hero_kv = _parse_kv_text(read_entry_text(k))
            _collect_ability_blocks(hero_kv, abs_kv)
            root = hero_kv.get("DOTAHeroes", hero_kv)
            if isinstance(root, dict):
                for hero_name, block in root.items():
                    if isinstance(block, dict):
                        heroes_raw[hero_name] = block

    # Older/alternate VPK layout: one monolithic scripts/npc/npc_heroes.txt.
    # Per-hero split files (above) win; the monolithic file only fills gaps.
    if "scripts/npc/npc_heroes.txt" in entries:
        mono_kv = _parse_kv_text(read_entry_text("scripts/npc/npc_heroes.txt"))
        _collect_ability_blocks(mono_kv, abs_kv)
        mono_root = mono_kv.get("DOTAHeroes", mono_kv)
        if isinstance(mono_root, dict):
            for hero_name, block in mono_root.items():
                if isinstance(block, dict):
                    heroes_raw.setdefault(hero_name, block)

    # Hero-class units outside the hero roster (summons, boss forms). Their
    # Ability/Role/Complexity/Talents/Facets keys share the hero block shape,
    # so resolve_hero_data_block() can use them without inventing data.
    units_raw: dict[str, dict] = {}
    if "scripts/npc/npc_units.txt" in entries:
        units_kv = _parse_kv_text(read_entry_text("scripts/npc/npc_units.txt"))
        units_root = units_kv.get("DOTAUnits", units_kv)
        if isinstance(units_root, dict):
            for unit_name, block in units_root.items():
                if isinstance(block, dict) and (
                    block.get("BaseClass") or str(unit_name).startswith("npc_dota_")
                ):
                    units_raw[unit_name] = block

    # npc_ability_ids.txt enumerates every ability iname (incl. talents that
    # have no dedicated definition block). Used to complete the AbilityId enum.
    ability_ids: dict[str, str] = {}
    if "scripts/npc/npc_ability_ids.txt" in entries:
        ids_kv = _parse_kv_text(read_entry_text("scripts/npc/npc_ability_ids.txt"))

        def _flatten_ids(node: dict) -> None:
            for ik, iv in node.items():
                if isinstance(iv, dict):
                    _flatten_ids(iv)
                elif isinstance(iv, str):
                    ability_ids[ik] = iv

        root_ids = ids_kv.get("DOTAAbilityIDs", ids_kv)
        if isinstance(root_ids, dict):
            _flatten_ids(root_ids)
    return items_kv, abs_kv, heroes_raw, units_raw, ability_ids


@dataclass
class DiscoveryResult:
    special_keys: list[tuple[str, str]] = field(default_factory=list)
    special_str_to_enum: dict[str, str] = field(default_factory=dict)

    extra_items: list[tuple[str, str]] = field(default_factory=list)
    item_fields: dict[str, list[SchemaFieldDef]] = field(default_factory=dict)
    item_specials: dict[str, list[str]] = field(default_factory=dict)
    item_behaviors: dict[str, set[str]] = field(default_factory=dict)
    # (result item iname) -> list of alternative component-name tuples.
    # Each alternative is (components, consumed_mask, recipe_cost): bit i of
    # consumed_mask is set when components[i] carried the '*' suffix in
    # ItemRequirements (consumed on combine); recipe_cost is the ItemCost of
    # the item_recipe_* block itself (gold paid to the recipe, 0 when absent).
    item_recipes: list[tuple[str, list[tuple[tuple[str, ...], int]], int]] = field(
        default_factory=list
    )
    # Neutral tiers observed in VPK items.txt (item_tierN_token TokenTier).
    neutral_tiers: set[int] = field(default_factory=set)

    extra_heroes: list[tuple[str, str]] = field(default_factory=list)
    hero_fields: dict[str, list[SchemaFieldDef]] = field(default_factory=dict)
    hero_abilities: dict[str, list[AbilityMeta]] = field(default_factory=dict)
    # Raw VPK hero block keyed by engine name (e.g. "npc_dota_hero_abaddon"),
    # used for talent (Ability10..17) and facet discovery.
    hero_raw: dict[str, dict] = field(default_factory=dict)
    # Raw VPK unit block keyed by engine name (scripts/npc/npc_units.txt).
    # Hero-class units that live outside the hero roster (Beastmaster's
    # summons: C_DOTA_Unit_Hero_Beastmaster_Boar/Hawk/Thunderhide) have no
    # npc_heroes block, but their unit block still carries Ability slots and
    # (when authored) Role/Complexity/Talents/Facets. Used as a data-source
    # fallback, never as a fabricated hero block.
    unit_raw: dict[str, dict] = field(default_factory=dict)

    extra_abilities: list[tuple[str, str]] = field(default_factory=list)
    # special_bonus_* talent abilities: enum-only (no wrapper class emitted).
    talent_abilities: list[tuple[str, str]] = field(default_factory=list)
    # ability iname -> engine numeric id (from npc_ability_ids.txt).
    ability_numeric_ids: dict[str, str] = field(default_factory=dict)
    ability_map: dict[str, AbilityMeta] = field(default_factory=dict)
    canonical_ability_meta: dict[str, AbilityMeta] = field(default_factory=dict)
    # ability/item iname -> raw VPK ``AbilityValues`` block. Feeds the
    # generated ability_specials.gen.hpp table (base arrays + talent /
    # scepter / shard delta runs); never used for entity class emission.
    ability_values_raw: dict[str, dict] = field(default_factory=dict)

    extra_buffs: list[tuple[str, str]] = field(default_factory=list)
    all_buff_structs: list[tuple[str, str, list[SchemaFieldDef]]] = field(
        default_factory=list
    )
    canonical_buff_fields: dict[str, list[SchemaFieldDef]] = field(default_factory=dict)

    unit_classes: list[UnitClassMeta] = field(default_factory=list)

    # Zero-offset runtime descriptor metadata from dota2dumped-main
    engine_interfaces: list[tuple[str, list[str]]] = field(default_factory=list)
    engine_offsets: list[tuple[str, list[str]]] = field(default_factory=list)
    engine_buttons: list[str] = field(default_factory=list)


def _parse_d2d_nested_symbols(fp: Path, outer_ns: str) -> list[tuple[str, list[str]]]:
    if not fp.exists():
        return []
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    body_m = re.search(
        rf"namespace\s+{re.escape(outer_ns)}\s*\{{(.*)\}}\s*$", txt, re.S
    )
    scope = body_m.group(1) if body_m else txt
    out: list[tuple[str, list[str]]] = []
    for sub_ns, sub_body in re.findall(r"namespace\s+(\w+)\s*\{(.*?)\}", scope, re.S):
        names = re.findall(
            r"constexpr\s+std::ptrdiff_t\s+(\w+)\s*=\s*(?:0x[0-9A-Fa-f]+|-?\d+)\s*;",
            sub_body,
        )
        out.append((sanitize_ident(sub_ns), [sanitize_ident(k) for k in names]))
    return out


def discover_engine_descriptors(res: DiscoveryResult, d2d_dir: Path | None) -> None:
    if not d2d_dir or not d2d_dir.exists():
        return
    res.engine_interfaces = _parse_d2d_nested_symbols(
        d2d_dir / "interfaces.hpp", "interfaces"
    )
    res.engine_offsets = _parse_d2d_nested_symbols(d2d_dir / "offsets.hpp", "offsets")
    btn_fp = d2d_dir / "buttons.hpp"
    if btn_fp.exists():
        txt = btn_fp.read_text(encoding="utf-8", errors="ignore")
        res.engine_buttons = [
            sanitize_ident(k)
            for k in re.findall(
                r"constexpr\s+std::ptrdiff_t\s+(\w+)\s*=\s*(?:0x[0-9A-Fa-f]+|-?\d+)\s*;",
                txt,
            )
        ]


def discover_sources(
    repo_root: Path,
    zip_path: Path | None,
    dump_dir: Path | None,
    vpk_dir: Path | None = None,
) -> DiscoveryResult:
    res = DiscoveryResult()

    seen_sp_enum: set[str] = set()
    for kname, kstr in CANONICAL_SPECIAL_KEYS:
        if kstr in res.special_str_to_enum:
            # Same raw string already canonical (intentional same-hash
            # aliases such as Duration/FluxDuration/TempestDuration).
            if res.special_str_to_enum[kstr] != kname:
                res.special_keys.append((kname, kstr))
            else:
                CODEGEN_STATS["special_canonical_noop"] += 1
            seen_sp_enum.add(kname.lower())
            continue
        if kname.lower() in seen_sp_enum:
            # Name taken by another raw string: keep the type pin only,
            # never invent a positional _2 suffix or rename a member.
            CODEGEN_STATS["special_canonical_name_skipped"] += 1
            continue
        seen_sp_enum.add(kname.lower())
        res.special_keys.append((kname, kstr))
        res.special_str_to_enum[kstr] = kname

    def register_special(sp: str) -> None:
        if sp in res.special_str_to_enum:
            return
        cand = sanitize_ident(to_pascal(sp)) or "SpecialValue"
        ident = cand
        idx = 2
        while ident.lower() in seen_sp_enum:
            ident = f"{cand}_{idx}"
            idx += 1
        seen_sp_enum.add(ident.lower())
        res.special_keys.append((ident, sp))
        res.special_str_to_enum[sp] = ident

    known_item_names = {i[2] for i in CANONICAL_ITEMS}
    known_item_cls_lower = {i[0].lower() for i in CANONICAL_ITEMS}
    known_hero_cls_lower = {h[0].lower() for h in CANONICAL_HEROES}
    known_ab_names = {a[1] for a in CANONICAL_ABILITIES}
    known_ab_enum_lower = {a[0].lower() for a in CANONICAL_ABILITIES}
    known_buff_names = {b[2] for b in CANONICAL_BUFFS}
    known_buff_enum_lower = {b[1].lower() for b in CANONICAL_BUFFS}

    canon_buff_norm_to_cls: dict[str, str] = {
        re.sub(r"[^a-z0-9]", "", b[2][len("modifier_") :].lower()): b[0]
        for b in CANONICAL_BUFFS
    }
    buff_norm_to_meta: dict[str, tuple[str, str, list[SchemaFieldDef]]] = {}

    def ensure_buff(
        enum_ident: str, m_str: str, fields: list[SchemaFieldDef] | None = None
    ) -> None:
        norm = re.sub(
            r"[^a-z0-9]",
            "",
            m_str[len("modifier_") :].lower()
            if m_str.startswith("modifier_")
            else m_str.lower(),
        )
        if norm in canon_buff_norm_to_cls:
            if fields:
                merge_fields(
                    res.canonical_buff_fields.setdefault(
                        canon_buff_norm_to_cls[norm], []
                    ),
                    fields,
                )
            return
        if norm not in buff_norm_to_meta:
            if (
                m_str not in known_buff_names
                and enum_ident.lower() not in known_buff_enum_lower
            ):
                known_buff_names.add(m_str)
                known_buff_enum_lower.add(enum_ident.lower())
                res.extra_buffs.append((enum_ident, m_str))
            buff_norm_to_meta[norm] = (
                enum_ident,
                enum_ident,
                list(fields) if fields else [],
            )
        elif fields:
            merge_fields(buff_norm_to_meta[norm][2], fields)

    def ensure_ability(
        raw_name: str,
        enum_ident: str,
        hero_folder: str = "",
        specials: list[str] | None = None,
        roles: tuple[bool, bool, bool, bool, bool] = (
            False,
            False,
            False,
            False,
            False,
        ),
        fields: list[SchemaFieldDef] | None = None,
        beh_flags: set[str] | None = None,
    ) -> AbilityMeta:
        cpp_cls = sanitize_ident(to_pascal(raw_name))
        k_low = cpp_cls.lower()

        if k_low in CANONICAL_ABILITY_CLASS_MAP:
            canon_cls = CANONICAL_ABILITY_CLASS_MAP[k_low]
            meta = res.canonical_ability_meta.setdefault(
                canon_cls,
                AbilityMeta(
                    cpp_cls=canon_cls,
                    enum_ident=enum_ident,
                    raw_name=raw_name,
                    hero_folder=hero_folder,
                ),
            )
        else:
            if (
                raw_name not in known_ab_names
                and enum_ident.lower() not in known_ab_enum_lower
            ):
                known_ab_names.add(raw_name)
                known_ab_enum_lower.add(enum_ident.lower())
                res.extra_abilities.append((enum_ident, raw_name))
            ab_enum = enum_ident
            for c_enum, c_raw in CANONICAL_ABILITIES:
                if (
                    to_pascal(c_enum).lower() == k_low
                    or c_raw.replace("_", "") == k_low
                ):
                    ab_enum = c_enum
                    break
            meta = res.ability_map.get(k_low)
            if meta is None:
                meta = AbilityMeta(
                    cpp_cls=cpp_cls,
                    enum_ident=ab_enum,
                    raw_name=raw_name,
                    hero_folder=hero_folder,
                )
                res.ability_map[k_low] = meta

        if hero_folder and not meta.hero_folder:
            meta.hero_folder = hero_folder
        if specials:
            seen_s = set(meta.specials)
            for s in specials:
                register_special(s)
                if s not in seen_s:
                    seen_s.add(s)
                    meta.specials.append(s)
        meta.is_nuke = meta.is_nuke or roles[0]
        meta.is_disable = meta.is_disable or roles[1]
        meta.is_shield = meta.is_shield or roles[2]
        meta.is_health_restore = meta.is_health_restore or roles[3]
        meta.is_mana_restore = meta.is_mana_restore or roles[4]
        if fields:
            merge_fields(meta.schema_fields, fields)
        if beh_flags:
            meta.behavior_flags.update(beh_flags)
        return meta

    q = '"'
    # 1. wrapper-master.zip
    if zip_path and zip_path.exists():
        with zipfile.ZipFile(zip_path) as zf:
            names = sorted(zf.namelist())
            for n in names:
                if n.startswith(
                    "wrapper-master/wrapper/Objects/Heroes/"
                ) and n.endswith(".ts"):
                    hname = Path(n).stem
                    if hname.startswith("npc_dota_hero_"):
                        cls = sanitize_ident(to_pascal(hname[len("npc_dota_hero_") :]))
                        if cls and cls.lower() not in known_hero_cls_lower:
                            known_hero_cls_lower.add(cls.lower())
                            res.extra_heroes.append((cls, hname))
                elif n.startswith(
                    "wrapper-master/wrapper/Objects/Items/"
                ) and n.endswith(".ts"):
                    iname = Path(n).stem
                    if not iname.startswith("item_"):
                        continue
                    cls = sanitize_ident(to_pascal(iname[len("item_") :]))
                    if not cls:
                        continue
                    txt = zf.read(n).decode("utf-8", "ignore")
                    sps = re.findall(
                        r"GetSpecialValue\(" + q + r"([A-Za-z0-9_]+)" + q, txt
                    )
                    for sp in sps:
                        register_special(sp)
                    if sps:
                        for key_k in (cls.lower(), iname.lower()):
                            dst = res.item_specials.setdefault(key_k, [])
                            for sp in sps:
                                if sp not in dst:
                                    dst.append(sp)
                    beh_toks = set(
                        re.findall(r"\bDOTA_ABILITY_BEHAVIOR_[A-Z0-9_]+\b", txt)
                    )
                    if beh_toks:
                        res.item_behaviors.setdefault(cls.lower(), set()).update(
                            beh_toks
                        )
                        res.item_behaviors.setdefault(iname.lower(), set()).update(
                            beh_toks
                        )
                    if cls.lower() not in known_item_cls_lower:
                        known_item_names.add(iname)
                        known_item_cls_lower.add(cls.lower())
                        res.extra_items.append((cls, iname))
                elif n.startswith(
                    "wrapper-master/wrapper/Objects/Abilities/"
                ) and n.endswith(".ts"):
                    parts = n.split("/")
                    hfolder = parts[4] if len(parts) > 5 else ""
                    txt = zf.read(n).decode("utf-8", "ignore")
                    wm = re.search(
                        r"@WrapperClass\(" + q + r"([^" + q + r"]+)" + q + r"\)", txt
                    )
                    ab_raw = wm.group(1) if wm else Path(n).stem
                    if hfolder == "Base":
                        continue
                    enum_ident = sanitize_ident(to_pascal(ab_raw))
                    sps = re.findall(
                        r"GetSpecialValue\(" + q + r"([A-Za-z0-9_]+)" + q, txt
                    )
                    roles = (
                        bool(re.search(r"\bINuke\b", txt)),
                        bool(re.search(r"\bIDisable\b", txt)),
                        bool(re.search(r"\bIShield\b", txt)),
                        bool(re.search(r"\bIHealthRestore\b", txt)),
                        bool(re.search(r"\bIManaRestore\b", txt)),
                    )
                    beh_toks = set(
                        re.findall(r"\bDOTA_ABILITY_BEHAVIOR_[A-Z0-9_]+\b", txt)
                    )
                    meta = ensure_ability(
                        ab_raw, enum_ident, hfolder, sps, roles, None, beh_toks or None
                    )
                    if hfolder:
                        h_list = res.hero_abilities.setdefault(hfolder.lower(), [])
                        if all(x.cpp_cls != meta.cpp_cls for x in h_list):
                            h_list.append(meta)

            if "wrapper-master/tools/dumps/dump_mod_names.json" in names:
                try:
                    raw = json.loads(
                        zf.read(
                            "wrapper-master/tools/dumps/dump_mod_names.json"
                        ).decode("utf-8", "ignore")
                    )
                    for entry in raw:
                        if (
                            isinstance(entry, list)
                            and entry
                            and isinstance(entry[0], str)
                        ):
                            m = entry[0]
                            if m.startswith("modifier_"):
                                enum_ident = sanitize_ident(
                                    "Modifier_" + to_pascal(m[len("modifier_") :])
                                )
                                ensure_buff(enum_ident, m, None)
                except Exception:
                    pass

    # 2. Internal-SDK schema headers (client + server, structs + root)
    isdk_roots: list[Path] = []
    if dump_dir:
        base_isdk = (
            (dump_dir / "internal-sdk")
            if (dump_dir / "internal-sdk").exists()
            else dump_dir
        )
        for sub in ("client/structs", "client", "server/structs", "server"):
            p = base_isdk / sub
            if p.exists():
                isdk_roots.append(p)
    tp_structs = repo_root / "third_party" / "internal-sdk" / "client" / "structs"
    if tp_structs.exists() and tp_structs not in isdk_roots:
        isdk_roots.append(tp_structs)

    unit_by_key: dict[str, UnitClassMeta] = {}

    for sdir in isdk_roots:
        is_structs = sdir.name == "structs"
        is_client = sdir.name == "client" or (
            is_structs and sdir.parent.name == "client"
        )

        # Items
        for pat in ("C_DOTA_Item_*.hpp", "CDOTA_Item_*.hpp"):
            for p in sorted(sdir.glob(pat)):
                raw = re.sub(r"^C_?DOTA_Item_", "", p.stem)
                cls = sanitize_ident(to_pascal(raw))
                if not cls:
                    continue
                if is_structs:
                    fields = parse_schema_fields(p)
                    if fields:
                        merge_fields(
                            res.item_fields.setdefault(cls.lower(), []), fields
                        )
                if cls.lower() not in known_item_cls_lower:
                    iname = "item_" + to_snake(raw)
                    known_item_cls_lower.add(cls.lower())
                    if iname not in known_item_names:
                        known_item_names.add(iname)
                    res.extra_items.append((cls, iname))

        # Heroes
        for pat in ("C_DOTA_Unit_Hero_*.hpp", "CDOTA_Unit_Hero_*.hpp"):
            for p in sorted(sdir.glob(pat)):
                raw = re.sub(r"^C_?DOTA_Unit_Hero_", "", p.stem)
                cls = sanitize_ident(to_pascal(raw))
                if not cls:
                    continue
                if is_structs:
                    fields = parse_schema_fields(p)
                    if fields:
                        merge_fields(
                            res.hero_fields.setdefault(cls.lower(), []), fields
                        )
                if cls.lower() not in known_hero_cls_lower:
                    hname = "npc_dota_hero_" + to_snake(raw)
                    known_hero_cls_lower.add(cls.lower())
                    res.extra_heroes.append((cls, hname))

        # Abilities
        for pat in ("C_DOTA_Ability_*.hpp", "CDOTA_Ability_*.hpp"):
            for p in sorted(sdir.glob(pat)):
                raw = re.sub(r"^C_?DOTA_Ability_", "", p.stem)
                aname = raw.lower()
                enum_ident = sanitize_ident(to_pascal(raw))
                if not aname or not enum_ident:
                    continue
                fields = parse_schema_fields(p) if is_structs else None
                ensure_ability(
                    aname,
                    enum_ident,
                    "",
                    None,
                    (False, False, False, False, False),
                    fields,
                )

        # Modifiers
        for p in sorted(sdir.glob("CDOTA_Modifier_*.hpp")):
            raw = p.stem[len("CDOTA_Modifier_") :]
            if not raw:
                continue
            mod_enum_ident = sanitize_ident("Modifier_" + to_pascal(raw))
            m_str = "modifier_" + to_snake(raw)
            fields = parse_schema_fields(p) if is_structs else None
            ensure_buff(mod_enum_ident, m_str, fields)

        # Non-hero Units / Buildings / Wards / Creeps / Objectives
        for pat in (
            "C_DOTA_BaseNPC_*.hpp",
            "CDOTA_BaseNPC_*.hpp",
            "C_DOTA_Unit_*.hpp",
            "CDOTA_Unit_*.hpp",
            "C_DOTA_NPC_*.hpp",
            "CDOTA_NPC_*.hpp",
        ):
            for p in sorted(sdir.glob(pat)):
                if "_Hero_" in p.stem or p.stem.endswith("_Hero"):
                    continue
                raw = re.sub(r"^C_?DOTA_(BaseNPC|Unit|NPC)_", "", p.stem)
                if not raw:
                    continue
                cpp_cls = sanitize_ident(to_pascal(raw))
                k_low = cpp_cls.lower()
                fields = parse_schema_fields(p) if is_structs else []
                is_bld = raw.lower() in BUILDING_KEYS
                if k_low not in unit_by_key:
                    unit_by_key[k_low] = UnitClassMeta(
                        cpp_cls=cpp_cls,
                        enum_ident=cpp_cls,
                        engine_name=p.stem,
                        is_building=is_bld,
                        schema_fields=list(fields),
                    )
                else:
                    if is_client:
                        unit_by_key[k_low].engine_name = p.stem
                    if fields:
                        merge_fields(unit_by_key[k_low].schema_fields, fields)

    # 3. Dota 2 VPK (scripts/npc/items.txt, npc_abilities.txt, heroes/*.txt)
    items_kv, abs_kv, heroes_raw, units_raw, ability_ids = parse_vpk_npc_scripts(
        vpk_dir
    )
    res.hero_raw = heroes_raw
    res.unit_raw = units_raw
    res.ability_numeric_ids = ability_ids
    for av_name, av_block in list(items_kv.items()) + list(abs_kv.items()):
        av_values = av_block.get("AbilityValues")
        if isinstance(av_values, dict):
            res.ability_values_raw.setdefault(av_name, av_values)

    def norm_key(s: str) -> str:
        return re.sub(r"[^a-z0-9]", "", s.lower())

    # Index existing abilities by normalized raw_name & cpp_cls for exact VPK enrichment
    ab_by_norm: dict[str, AbilityMeta] = {}
    for meta in res.ability_map.values():
        ab_by_norm.setdefault(norm_key(meta.raw_name), meta)
        ab_by_norm.setdefault(meta.cpp_cls.lower(), meta)
    for canon_cls, meta in res.canonical_ability_meta.items():
        ab_by_norm.setdefault(norm_key(meta.raw_name), meta)
        ab_by_norm.setdefault(canon_cls.lower(), meta)
    for _, c_raw in CANONICAL_ABILITIES:
        c_cls = CANONICAL_ABILITY_CLASS_MAP.get(norm_key(c_raw))
        if c_cls and c_cls not in res.canonical_ability_meta:
            c_enum = next(
                (e for e, r in CANONICAL_ABILITIES if r == c_raw),
                sanitize_ident(to_pascal(c_raw)),
            )
            meta = res.canonical_ability_meta.setdefault(
                c_cls, AbilityMeta(cpp_cls=c_cls, enum_ident=c_enum, raw_name=c_raw)
            )
            ab_by_norm.setdefault(norm_key(c_raw), meta)
            ab_by_norm.setdefault(c_cls.lower(), meta)

    # Map canonical item short names (e.g., item_blink -> blink, blinkdagger)
    canon_item_aliases: dict[str, str] = {}
    for cls, _, iname, _, _ in CANONICAL_ITEMS:
        short = norm_key(iname[len("item_") :] if iname.startswith("item_") else iname)
        canon_item_aliases[short] = cls.lower()
        canon_item_aliases[iname.lower()] = cls.lower()

    for iname, block in sorted(items_kv.items()):
        if not iname.startswith("item_"):
            continue
        short = norm_key(iname[len("item_") :])
        cls = sanitize_ident(to_pascal(iname[len("item_") :]))
        if not cls:
            continue
        beh_str = block.get("AbilityBehavior", "")
        beh_toks = (
            {t.strip() for t in re.split(r"[|\s]+", beh_str) if t.strip()}
            if isinstance(beh_str, str)
            else set()
        )
        sps = _extract_kv_special_keys(block)
        for sp in sps:
            register_special(sp)

        # Build recipe (component) graph from ItemRequirements. Each key under
        # ItemRequirements is an alternative build path; components suffixed
        # with '*' are consumed on combine. The block itself is the
        # item_recipe_* item, so its ItemCost is the recipe price.
        req = block.get("ItemRequirements")
        result_iname = block.get("ItemResult")
        if (
            isinstance(req, dict)
            and isinstance(result_iname, str)
            and result_iname.startswith("item_")
            and not result_iname.startswith("item_recipe_")
        ):
            try:
                recipe_cost = int(str(block.get("ItemCost", 0)))
            except (TypeError, ValueError):
                recipe_cost = 0
            alts: list[tuple[tuple[str, ...], int]] = []
            for _, alt in sorted(req.items()):
                if not isinstance(alt, str) or not alt.strip():
                    continue
                comps: list[str] = []
                mask = 0
                for p in (part.strip() for part in alt.split(";")):
                    if not p:
                        continue
                    if p.endswith("*"):
                        mask |= 1 << len(comps)
                        p = p[:-1].strip()
                    if p:
                        comps.append(p)
                if comps:
                    alts.append((tuple(comps), mask))
            if alts:
                res.item_recipes.append((result_iname, alts, recipe_cost))

        target_keys = {cls.lower(), short, iname.lower()}
        if short in canon_item_aliases:
            target_keys.add(canon_item_aliases[short])
        for tk in target_keys:
            if beh_toks:
                res.item_behaviors.setdefault(tk, set()).update(beh_toks)
            if sps:
                dst = res.item_specials.setdefault(tk, [])
                for sp in sps:
                    if sp not in dst:
                        dst.append(sp)

        if (
            not iname.startswith("item_recipe_")
            and cls.lower() not in known_item_cls_lower
            and short not in canon_item_aliases
        ):
            known_item_names.add(iname)
            known_item_cls_lower.add(cls.lower())
            res.extra_items.append((cls, iname))

        # Neutral-tier tokens carry the only VPK-side tier signal (TokenTier).
        if iname.startswith("item_tier") and iname.endswith("_token"):
            tok = block.get("TokenTier")
            try:
                tier_val = int(str(tok))
            except (TypeError, ValueError):
                tier_val = -1
            if 0 <= tier_val <= 5:
                res.neutral_tiers.add(tier_val)

    for aname, block in sorted(abs_kv.items()):
        if aname in ("ability_base", "Version"):
            continue
        if aname.startswith("special_bonus_"):
            ident = sanitize_ident(to_pascal(aname))
            if ident:
                res.talent_abilities.append((ident, aname))
            continue
        beh_str = block.get("AbilityBehavior", "")
        beh_toks = (
            {t.strip() for t in re.split(r"[|\s]+", beh_str) if t.strip()}
            if isinstance(beh_str, str)
            else set()
        )
        sps = _extract_kv_special_keys(block)
        nk = norm_key(aname)
        meta = ab_by_norm.get(nk)
        if meta is None:
            enum_ident = sanitize_ident(to_pascal(aname))
            if not enum_ident:
                continue
            meta = ensure_ability(
                aname,
                enum_ident,
                "",
                sps,
                (False, False, False, False, False),
                None,
                beh_toks or None,
            )
            ab_by_norm[nk] = meta
            ab_by_norm[meta.cpp_cls.lower()] = meta
        else:
            if beh_toks:
                meta.behavior_flags.update(beh_toks)
            if sps:
                seen_s = set(meta.specials)
                for sp in sps:
                    register_special(sp)
                    if sp not in seen_s:
                        seen_s.add(sp)
                        meta.specials.append(sp)

    # Complete the talent set from npc_ability_ids.txt (many talents have no
    # definition block but are still referenced by hero talent slots).
    known_talent_hashes = {fnv1a_32(a) for _, a in res.talent_abilities}
    for ab_name in sorted(res.ability_numeric_ids):
        if not ab_name.startswith("special_bonus_"):
            continue
        ah = fnv1a_32(ab_name)
        if ah in known_talent_hashes:
            continue
        ident = sanitize_ident(to_pascal(ab_name))
        if not ident:
            continue
        known_talent_hashes.add(ah)
        res.talent_abilities.append((ident, ab_name))

    for meta in list(res.ability_map.values()) + list(
        res.canonical_ability_meta.values()
    ):
        meta.base_cls = classify_ability_base(meta.behavior_flags, is_item=False)
    if "TinkerKeenTeleport" in res.canonical_ability_meta:
        res.canonical_ability_meta[
            "TinkerKeenTeleport"
        ].base_cls = "CTargetedPointOrUnitAbility"

    seen_struct_low: set[str] = {b[0].lower() for b in CANONICAL_BUFFS}
    for norm in sorted(buff_norm_to_meta):
        s_cls, b_enum, b_fields = buff_norm_to_meta[norm]
        if s_cls.lower() in seen_struct_low:
            continue
        seen_struct_low.add(s_cls.lower())
        res.all_buff_structs.append((s_cls, b_enum, b_fields))

    res.unit_classes = [unit_by_key[k] for k in sorted(unit_by_key)]
    return res


def parse_dotadamage_flags(dump_dir: Path | None) -> list[tuple[str, int]]:
    """Damage flag constants from the dump (server/_enums.hpp DOTADamageFlag_t).

    Returns [(FLAG_SUFFIX, value)] with explicit values; empty when the dump
    has no such enum — callers must not fabricate flags in that case.
    """
    if not dump_dir:
        return []
    base = (
        (dump_dir / "internal-sdk")
        if (dump_dir / "internal-sdk").is_dir()
        else dump_dir
    )
    out: list[tuple[str, int]] = []
    for sub in ("server", "client"):
        fp = base / sub / "_enums.hpp"
        if not fp.is_file():
            continue
        txt = fp.read_text(encoding="utf-8", errors="ignore")
        m = re.search(r"enum class DOTADamageFlag_t\s*:[^{]*\{(.*?)\};", txt, re.S)
        if not m:
            continue
        for name, val in re.findall(
            r"DOTA_DAMAGE_FLAG_([A-Za-z0-9_]+)\s*=\s*(-?\d+)", m.group(1)
        ):
            out.append((name, int(val)))
        if out:
            break
    seen: set[tuple[str, int]] = set()
    uniq: list[tuple[str, int]] = []
    for n, v in out:
        if (n, v) not in seen:
            seen.add((n, v))
            uniq.append((n, v))
    return uniq


def _read_prev_special_members(out_dir: Path) -> set[str] | None:
    """SpecialKey member names from the previously generated header (None if absent)."""
    fp = out_dir / "domain_ids.gen.hpp"
    if not fp.is_file():
        return None
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    m = re.search(r"enum class SpecialKey\s*:\s*uint32_t\s*\{(.*?)\};", txt, re.S)
    if not m:
        return None
    return set(re.findall(r"^\s*([A-Za-z_][\w]*)\s*=", m.group(1), re.M))


def _read_prev_enum_rows(fp: Path, enum_name: str) -> list[str]:
    """Verbatim member rows of a previously generated enum (empty when absent).

    Used to keep optional-input ABI enums (InterfaceId) stable in checkouts
    that lack the dota2dumped submodule instead of silently dropping members.
    """
    if not fp.is_file():
        return []
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    m = re.search(
        rf"enum class {re.escape(enum_name)}\s*:\s*uint32_t\s*\{{(.*?)\}};", txt, re.S
    )
    if not m:
        return []
    return [
        line
        for line in m.group(1).splitlines()
        if line.strip() and not line.strip().startswith("//")
    ]


def _load_loc_texts(repo_root: Path) -> dict[int, str]:
    """Hash -> display text from the host localization table (warn+skip if absent)."""
    fp = repo_root / "host" / "include" / "generated" / "localization.gen.hpp"
    out: dict[int, str] = {}
    if not fp.is_file():
        return out
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    for m in re.finditer(r"\{0x([0-9A-Fa-f]{8})u,\s*\"((?:[^\"\\]|\\.)*)\"\}", txt):
        raw = m.group(2).replace('\\"', '"').replace("\\\\", "\\")
        out.setdefault(int(m.group(1), 16), raw)
    return out


def _loc_doc_comment(text: str | None) -> str | None:
    """Render `/// display - first sentence` (ASCII only, single line, <160 chars)."""
    if not text:
        return None
    t = " ".join(text.split())
    if not t or any(ord(c) >= 128 for c in t):
        return None
    first = re.split(r"[.!?;]\s+", t, maxsplit=1)[0].strip(" -")
    line = first if 0 < len(first) < len(t) else t
    if len(line) > 150:
        line = line[:147].rstrip() + "..."
    line = line.replace("*/", "* /")
    return f"/// {line}" if line else None


def _entity_doc(loc: dict[int, str], kind: str, raw_name: str) -> str | None:
    """Doc comment for one domain id from localization (None = fallback: bare name)."""
    cands: list[str] = []
    if kind == "item":
        cands = [f"DOTA_Tooltip_Ability_{raw_name}", f"DOTA_Tooltip_ability_{raw_name}"]
    elif kind == "ability":
        cands = [f"DOTA_Tooltip_ability_{raw_name}", f"DOTA_Tooltip_Ability_{raw_name}"]
    elif kind == "hero":
        short = (
            raw_name[len("npc_dota_hero_") :]
            if raw_name.startswith("npc_dota_hero_")
            else raw_name
        )
        cands = [f"npc_dota_hero_{short}", f"npc_dota_hero_{short}:n"]
    for cand in cands:
        if cand in (None, ""):
            continue
        hit = loc.get(fnv1a_32(cand))
        if hit:
            return _loc_doc_comment(hit)
    return None


def write_domain_ids(
    out_dir: Path,
    disc: DiscoveryResult,
    lua_db: LuaGameDatabase | None = None,
    dump_dir: Path | None = None,
) -> dict[str, object]:
    repo_root = Path(__file__).resolve().parent.parent
    loc = _load_loc_texts(repo_root)
    if loc:
        print(f"  [domain_ids] localization texts: {len(loc)}")
    else:
        print("  [domain_ids] WARN: no localization.gen.hpp, doc comments skipped")
    prev_special = _read_prev_special_members(out_dir)
    new_special: list[tuple[str, str]] = []
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — 0 runtime strings in COFF modules!",
        "",
        "#include <cstdint>",
        "",
        "namespace dota {",
        "",
        "enum class SpecialKey : uint32_t {",
    ]
    for kname, kstr in disc.special_keys:
        marker = ""
        if prev_special is not None and kname not in prev_special:
            marker = " // NEW: needs canonical review"
            new_special.append((kname, kstr))
        lines.append(f"    {kname} = 0x{fnv1a_32(kstr):08X}u,{marker}")
    lines.extend(["};", "", "enum class ItemId : uint32_t {"])

    seen_item_enum: set[str] = set()
    for _, enum_m, iname, _, _ in CANONICAL_ITEMS:
        seen_item_enum.add(enum_m.lower())
        if (doc := _entity_doc(loc, "item", iname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {enum_m} = 0x{fnv1a_32(iname):08X}u,")
    for cls, iname in disc.extra_items:
        ident = sanitize_ident(cls)
        if ident.lower() in seen_item_enum:
            continue
        seen_item_enum.add(ident.lower())
        if (doc := _entity_doc(loc, "item", iname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {ident} = 0x{fnv1a_32(iname):08X}u,")
    lines.extend(["};", "", "enum class AbilityId : uint32_t {"])

    seen_ab_enum: set[str] = set()
    for enum_m, aname in CANONICAL_ABILITIES:
        seen_ab_enum.add(enum_m.lower())
        if (doc := _entity_doc(loc, "ability", aname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {enum_m} = 0x{fnv1a_32(aname):08X}u,")
    for enum_m, aname in disc.extra_abilities:
        ident = sanitize_ident(enum_m)
        if ident.lower() in seen_ab_enum:
            continue
        seen_ab_enum.add(ident.lower())
        if (doc := _entity_doc(loc, "ability", aname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {ident} = 0x{fnv1a_32(aname):08X}u,")
    seen_ab_hashes = {fnv1a_32(a) for _, a in CANONICAL_ABILITIES} | {
        fnv1a_32(a) for _, a in disc.extra_abilities
    }
    for enum_m, aname in disc.talent_abilities:
        ident = sanitize_ident(enum_m)
        if not ident or ident.lower() in seen_ab_enum:
            continue
        ah = fnv1a_32(aname)
        if ah in seen_ab_hashes:
            continue
        seen_ab_hashes.add(ah)
        seen_ab_enum.add(ident.lower())
        lines.append(f"    {ident} = 0x{ah:08X}u,")
    lines.extend(["};", "", "enum class HeroId : uint32_t {"])

    seen_hero_enum: set[str] = set()
    for _, enum_m, hname in CANONICAL_HEROES:
        seen_hero_enum.add(enum_m.lower())
        if (doc := _entity_doc(loc, "hero", hname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {enum_m} = 0x{fnv1a_32(hname):08X}u,")
    for cls, hname in disc.extra_heroes:
        ident = sanitize_ident(cls)
        if ident.lower() in seen_hero_enum:
            continue
        seen_hero_enum.add(ident.lower())
        if (doc := _entity_doc(loc, "hero", hname)) is not None:
            lines.append(f"    {doc}")
        lines.append(f"    {ident} = 0x{fnv1a_32(hname):08X}u,")
    lines.extend(["};", "", "enum class BuffId : uint32_t {"])

    seen_buff_enum: set[str] = set()
    for _, enum_m, bname in CANONICAL_BUFFS:
        seen_buff_enum.add(enum_m.lower())
        lines.append(f"    {enum_m} = 0x{fnv1a_32(bname):08X}u,")
    for enum_m, bname in disc.extra_buffs:
        ident = sanitize_ident(enum_m)
        if ident.lower() in seen_buff_enum:
            continue
        seen_buff_enum.add(ident.lower())
        lines.append(f"    {ident} = 0x{fnv1a_32(bname):08X}u,")
    lines.extend(["};", "", "enum class UnitClassId : uint32_t {"])

    seen_unit_enum: set[str] = set()
    for um in disc.unit_classes:
        if um.enum_ident.lower() in seen_unit_enum:
            continue
        seen_unit_enum.add(um.enum_ident.lower())
        lines.append(f"    {um.enum_ident} = 0x{fnv1a_32(um.engine_name):08X}u,")
    lines.extend(["};", "", "enum class InterfaceId : uint32_t {"])

    seen_if_enum: set[str] = set()
    for sub_ns, names in disc.engine_interfaces:
        for k in names:
            member = f"{sub_ns}_{k}"
            if member.lower() in seen_if_enum:
                continue
            seen_if_enum.add(member.lower())
            lines.append(f"    {member} = 0x{fnv1a_32(f'{sub_ns}::{k}'):08X}u,")
    if not disc.engine_interfaces:
        # dota2dumped-main is an optional submodule. A checkout without it must
        # not silently delete the ABI enum members (engine_interfaces.gen.hpp
        # is kept untouched for the same reason): reuse the previous rows.
        prev_if_rows = _read_prev_enum_rows(
            out_dir / "domain_ids.gen.hpp", "InterfaceId"
        )
        if prev_if_rows:
            print(
                f"  [domain_ids] WARN: no dota2dumped input; keeping "
                f"{len(prev_if_rows)} InterfaceId members from the previous header"
            )
            lines.extend(prev_if_rows)
    lines.extend(["};", "", "enum class EngineGlobalId : uint32_t {"])

    seen_gl_enum: set[str] = set()
    for sub_ns, names in disc.engine_offsets:
        for k in names:
            member = f"{sub_ns}_{k}"
            if member.lower() in seen_gl_enum:
                continue
            seen_gl_enum.add(member.lower())
            lines.append(f"    {member} = 0x{fnv1a_32(f'{sub_ns}::{k}'):08X}u,")
    if not disc.engine_offsets:
        # Same optional-input rule as InterfaceId: offsets.hpp comes from the
        # dota2dumped submodule, so keep the pinned rows instead of deleting.
        prev_gl_rows = _read_prev_enum_rows(
            out_dir / "domain_ids.gen.hpp", "EngineGlobalId"
        )
        if prev_gl_rows:
            print(
                f"  [domain_ids] WARN: no dota2dumped input; keeping "
                f"{len(prev_gl_rows)} EngineGlobalId members from the previous header"
            )
            lines.extend(prev_gl_rows)
    lines.extend(["};", "", "enum class InButtonId : uint32_t {"])

    seen_btn_enum: set[str] = set()
    for k in disc.engine_buttons:
        if k.lower() in seen_btn_enum:
            continue
        seen_btn_enum.add(k.lower())
        lines.append(f"    {k} = 0x{fnv1a_32(k):08X}u,")
    if not disc.engine_buttons:
        prev_btn_rows = _read_prev_enum_rows(
            out_dir / "domain_ids.gen.hpp", "InButtonId"
        )
        if prev_btn_rows:
            print(
                f"  [domain_ids] WARN: no dota2dumped input; keeping "
                f"{len(prev_btn_rows)} InButtonId members from the previous header"
            )
            lines.extend(prev_btn_rows)
    lines.extend(["};", ""])

    # ---- FacetId: every selectable hero facet from VPK hero/unit blocks
    # (Facets) with the Lua gameplay spec as a secondary source.
    # Value = FNV-1a32(facet_name), matching db::HeroFacetSpec::name_hash.
    facet_name_set: set[str] = set()
    for block in (*disc.hero_raw.values(), *disc.unit_raw.values()):
        facets = block.get("Facets")
        if isinstance(facets, dict):
            facet_name_set.update(f for f in facets if isinstance(f, str))
    if lua_db is not None:
        for _hname in hero_class_engine_names(disc):
            spec = lua_hero_spec(lua_db, _hname)
            facets = spec.get("facets")
            if isinstance(facets, list):
                facet_name_set.update(f for f in facets if isinstance(f, str))
    facet_names = sorted(facet_name_set)
    lines.extend(["enum class FacetId : uint32_t {"])
    seen_facet: set[str] = set()
    for fn in facet_names:
        ident = sanitize_ident(to_pascal(fn)) or "Facet"
        if ident in CPP_KEYWORDS_AND_MACROS:
            ident += "_"
        base, idx = ident, 2
        while ident.lower() in seen_facet:
            ident = f"{base}_{idx}"
            idx += 1
        seen_facet.add(ident.lower())
        lines.append(f"    {ident} = 0x{fnv1a_32(fn):08X}u,")
    lines.extend(["};", ""])

    # ---- TalentSlot: Ability10..Ability17 slots in hero blocks (level 10/15/
    # 20/25 picks, two per level). The dump only guarantees the ordered list,
    # so slots stay positional — no left/right claims are fabricated.
    talent_heroes = len(
        {
            hname
            for hname, block, _src in iter_hero_data_blocks(disc)
            if any(
                isinstance(block.get(f"Ability{i}"), str)
                and block.get(f"Ability{i}") != "generic_hidden"
                for i in range(10, 18)
            )
        }
        | (
            {
                hname
                for hname in hero_class_engine_names(disc)
                if isinstance(lua_hero_spec(lua_db, hname).get("talents"), list)
                and lua_hero_spec(lua_db, hname)["talents"]
            }
            if lua_db is not None
            else set()
        )
    )
    lines.extend(
        [
            "enum class TalentSlot : uint8_t {",
            *[f"    Slot{i} = {i},  // hero block Ability{10 + i}" for i in range(8)],
            "};",
            "",
        ]
    )

    # ---- NeutralTier: TokenTier values from VPK item_tierN_token blocks.
    # None=0 plus every tier actually observed (expected 1..5).
    lines.extend(
        [
            "enum class NeutralTier : uint8_t {",
            "    None = 0,",
            *[f"    Tier{t} = {t}," for t in sorted(disc.neutral_tiers) if 1 <= t <= 5],
            "};",
            "",
        ]
    )

    # ---- DamageFlags: explicit values from the dump (DOTADamageFlag_t).
    # Omitted entirely when the dump has no such enum — never fabricated.
    dmg_flags = parse_dotadamage_flags(dump_dir)
    if dmg_flags:
        lines.extend(["enum class DamageFlags : int32_t {"])
        seen_dmg: set[str] = set()
        for suffix, val in dmg_flags:
            ident = sanitize_ident(to_pascal(suffix.lower())) or "Flag"
            if ident in CPP_KEYWORDS_AND_MACROS:
                ident += "_"
            base, idx = ident, 2
            while ident.lower() in seen_dmg:
                ident = f"{base}_{idx}"
                idx += 1
            seen_dmg.add(ident.lower())
            lines.append(f"    {ident} = {val},")
        lines.extend(
            [
                "};",
                "",
                "constexpr DamageFlags operator|(DamageFlags a, DamageFlags b) noexcept {",
                "    using U = int32_t;",
                "    return static_cast<DamageFlags>(static_cast<U>(a) | static_cast<U>(b));",
                "}",
                "constexpr DamageFlags operator&(DamageFlags a, DamageFlags b) noexcept {",
                "    using U = int32_t;",
                "    return static_cast<DamageFlags>(static_cast<U>(a) & static_cast<U>(b));",
                "}",
                "constexpr bool HasDamageFlag(DamageFlags v, DamageFlags f) noexcept {",
                "    using U = int32_t;",
                "    return (static_cast<U>(v) & static_cast<U>(f)) != 0;",
                "}",
                "",
            ]
        )

    # ---- SingletonId: engine singletons resolved via GameRules_GetSingleton.
    # Numeric hashes only (generated, no runtime strings in COFF modules).
    lines.extend(
        [
            "namespace SingletonId {",
            *[
                f'inline constexpr uint32_t {label} = 0x{fnv1a_32(name):08X}u; // "{name}"'
                for label, name in (
                    ("GameRules", "C_DOTAGamerules"),
                    ("PlayerResource", "C_DOTA_PlayerResource"),
                    ("LocalPlayerController", "C_DOTAPlayerController"),
                    ("LocalHero", "LocalHero"),
                    ("TempestDouble", "TempestDouble"),
                )
            ],
            "} // namespace SingletonId",
            "",
        ]
    )

    # ---- SpecialKind table + SpecialType alias live in their own generated
    # header (write_special_kinds_header): they need the strong value types
    # from dota/units.hpp, while this file must stay dependency-free.
    lines.extend(["", "} // namespace dota", ""])

    (out_dir / "domain_ids.gen.hpp").write_text("\n".join(lines), encoding="utf-8")

    # SpecialKey diff report: new members vs the previous header. New keys
    # default to float until they get a canonical review + type pin.
    diff_lines = [
        "# SpecialKey diff vs previous domain_ids.gen.hpp (generated).",
        "# Lines marked NEW need canonical review + CANONICAL_SPECIAL_TYPE_BY_STR pin.",
        f"# previous_members={len(prev_special) if prev_special is not None else -1} "
        f"current_members={len(disc.special_keys)} new={len(new_special)}",
        "",
    ]
    if prev_special is None:
        diff_lines.append("# no previous header: everything is new, review skipped")
    elif not new_special:
        diff_lines.append("# no new SpecialKey members")
    else:
        for kname, kstr in sorted(new_special):
            diff_lines.append(f'+{kname} = 0x{fnv1a_32(kstr):08X}u // "{kstr}"')
    (repo_root / "tools" / "special_key_diff.txt").write_text(
        "\n".join(diff_lines) + "\n", encoding="utf-8"
    )
    return {
        "facets": len(facet_names),
        "talent_heroes": talent_heroes,
        "neutral_tiers": sorted(disc.neutral_tiers),
        "damage_flags": len(dmg_flags),
    }


def write_special_kinds_header(out_dir: Path, disc: DiscoveryResult) -> int:
    """Compile-time SpecialKey -> C++ value type used by special::get<Key>.

    SpecialKey contains intentional aliases sharing one hash, so the trait is
    a sorted (hash, kind) data table with one tiny kind->type mapper instead
    of one explicit specialization per key. Keeps per-TU parse cost flat.
    """
    kind_member = {
        "float": "Float",
        "bool": "Bool",
        "Duration": "Duration",
        "Distance": "Distance",
        "Damage": "Damage",
        "Mana": "Mana",
        "Health": "Health",
    }
    # Seed cross-run authority before infer_special_type() runs below.
    prev_kinds = load_prev_special_kinds(out_dir)
    if prev_kinds:
        print(f"  [special_kinds] loaded {prev_kinds} pinned rows from previous header")
    kind_rows: dict[int, str] = {}
    for _, kstr in disc.special_keys:
        kind_rows.setdefault(
            fnv1a_32(kstr),
            f"SpecialValueKind::{kind_member[infer_special_type(kstr)]}",
        )
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py - SpecialKey value-type table.",
        "",
        '#include "dota/generated/domain_ids.gen.hpp"',
        '#include "dota/units.hpp"',
        "#include <cstddef>",
        "#include <cstdint>",
        "",
        "namespace dota {",
        "",
        "enum class SpecialValueKind : uint8_t {",
        "    Float = 0,",
        "    Bool,",
        "    Duration,",
        "    Distance,",
        "    Damage,",
        "    Mana,",
        "    Health,",
        "};",
        "",
        "struct SpecialKindEntry {",
        "    uint32_t hash;",
        "    SpecialValueKind kind;",
        "};",
        "",
        "inline constexpr SpecialKindEntry kSpecialKinds[] = {",
    ]
    for hval in sorted(kind_rows):
        lines.append(f"    {{0x{hval:08X}u, {kind_rows[hval]}}},")
    lines.extend(
        [
            "};",
            "",
            "constexpr SpecialValueKind FindSpecialKind(uint32_t h) noexcept {",
            "    size_t lo = 0;",
            "    size_t hi = sizeof(kSpecialKinds) / sizeof(kSpecialKinds[0]);",
            "    while (lo < hi) {",
            "        size_t mid = lo + ((hi - lo) >> 1);",
            "        uint32_t k = kSpecialKinds[mid].hash;",
            "        if (k < h) lo = mid + 1;",
            "        else if (k > h) hi = mid;",
            "        else return kSpecialKinds[mid].kind;",
            "    }",
            "    return SpecialValueKind::Float;",
            "}",
            "",
            "template <SpecialValueKind K>",
            "struct SpecialKindType {};",
            "template <> struct SpecialKindType<SpecialValueKind::Float> { using Type = float; };",
            "template <> struct SpecialKindType<SpecialValueKind::Bool> { using Type = bool; };",
            "template <> struct SpecialKindType<SpecialValueKind::Duration> { using Type = Duration; };",
            "template <> struct SpecialKindType<SpecialValueKind::Distance> { using Type = Distance; };",
            "template <> struct SpecialKindType<SpecialValueKind::Damage> { using Type = Damage; };",
            "template <> struct SpecialKindType<SpecialValueKind::Mana> { using Type = Mana; };",
            "template <> struct SpecialKindType<SpecialValueKind::Health> { using Type = Health; };",
            "",
            "template <SpecialKey Key>",
            "using SpecialType = typename SpecialKindType<FindSpecialKind(static_cast<uint32_t>(Key))>::Type;",
            "",
            "} // namespace dota",
            "",
        ]
    )
    (out_dir / "special_kinds.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    return len(kind_rows)


# AbilityValues node values are decimal KVs: a scalar string ("1200"),
# a level array ("65 125 185 245"), or a node carrying a ``value`` plus
# sibling delta keys (``special_bonus_unique_*`` / ``special_bonus_scepter``
# / ``special_bonus_shard``) with operators (+ - = x, optional %).
_ABILITY_VALUE_NUM_RE = re.compile(r"^[-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?$")
_ABILITY_VALUE_DELTA_RE = re.compile(
    r"^([+\-=xX*])?([-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)(%)?$"
)


def _ability_value_tokens(raw: object) -> list[str]:
    if raw is None:
        return []
    if not isinstance(raw, str):
        raw = str(raw)
    return raw.replace(",", " ").split()


def _ability_value_base(raw: object) -> list[float] | None:
    """Parse a base run; None when the value is a runtime expression."""
    out: list[float] = []
    for tok in _ability_value_tokens(raw):
        # ``=0`` is the KV way of spelling a literal default.
        core = tok[1:] if tok.startswith("=") else tok
        if not _ABILITY_VALUE_NUM_RE.match(core):
            return None
        out.append(float(core))
    return out


def _ability_value_deltas(raw: object, base: list[float]) -> list[float] | None:
    """Normalize a delta run into additive float offsets against ``base``.

    The runtime table stores a flat float pool only, so ``=`` (set),
    ``x`` (multiply) and ``%`` (relative) forms are resolved at generation
    time against the base value of the same level index. ``None`` means the
    run is not statically evaluable and the row is left out.
    """
    out: list[float] = []
    for i, tok in enumerate(_ability_value_tokens(raw)):
        m = _ABILITY_VALUE_DELTA_RE.match(tok)
        if not m:
            return None
        op = (m.group(1) or "").lower()
        val = float(m.group(2))
        pct = bool(m.group(3))
        base_at = base[i if i < len(base) else len(base) - 1] if base else 0.0
        if pct:
            amount = base_at * (abs(val) / 100.0)
            out.append(-amount if op == "-" else amount)
        elif op == "=":
            out.append(val - base_at)
        elif op in ("x", "*"):
            out.append(base_at * val - base_at)
        elif op == "-":
            out.append(-val)
        else:
            out.append(val)
    return out


def _cpp_f32_literal(v: float) -> str:
    text = repr(float(v))
    if "e" in text or "E" in text:
        return text + "f"
    return text + "f" if "." in text else text + ".0f"


def write_ability_specials_header(
    out_dir: Path, disc: DiscoveryResult
) -> tuple[int, int]:
    """Emit the VPK-backed AbilityValues table (host Data_EvalAbilitySpecial).

    Rows are sorted by (ability_hash, key_hash): the ability identity is
    ``Hash(Ability_GetName(handle))`` and the key identity is the compile-time
    ``SpecialKey`` FNV-1a hash, so the host can binary-search the table with
    zero runtime strings. Each row points into one shared ``float`` pool:
    the per-level base run plus the talent / scepter / shard delta runs.
    """
    rows: list[
        tuple[int, int, int, list[float], list[float], list[float], list[float]]
    ] = []
    skipped_dynamic = 0
    skipped_ambiguous = 0
    talent_rows = 0
    scepter_rows = 0
    shard_rows = 0
    for av_name, av in sorted(disc.ability_values_raw.items()):
        ability_hash = fnv1a_32(av_name)
        for key_name, node in av.items():
            base: list[float] = []
            if isinstance(node, dict):
                if node.get("dynamic_value"):
                    skipped_dynamic += 1
                    continue
                if "value" in node:
                    parsed = _ability_value_base(node["value"])
                    if parsed is None:
                        skipped_dynamic += 1
                        continue
                    base = parsed
                deltas: dict[str, tuple[int, list[float]]] = {}
            elif isinstance(node, str):
                parsed = _ability_value_base(node)
                if parsed is None:
                    skipped_dynamic += 1
                    continue
                base = parsed
                deltas = {}
            else:
                skipped_dynamic += 1
                continue

            ambiguous = False
            if isinstance(node, dict):
                for dk, dv in node.items():
                    if not dk.startswith("special_bonus_") or not isinstance(dv, str):
                        continue
                    if dk == "special_bonus_scepter":
                        category = "scepter"
                    elif dk == "special_bonus_shard":
                        category = "shard"
                    elif dk.startswith("special_bonus_facet_"):
                        # Facet-gated delta: owner facet state is not modeled
                        # here, so keep the base run only.
                        continue
                    else:
                        category = "talent"
                    if category in deltas:
                        ambiguous = True
                        break
                    parsed_delta = _ability_value_deltas(dv, base)
                    if parsed_delta is None:
                        ambiguous = True
                        break
                    deltas[category] = (fnv1a_32(dk), parsed_delta)
            if ambiguous:
                skipped_ambiguous += 1
                continue
            if not base and not deltas:
                continue

            talent_hash, talent_run = deltas.get("talent", (0, []))
            _, scepter_run = deltas.get("scepter", (0, []))
            _, shard_run = deltas.get("shard", (0, []))
            if talent_run:
                talent_rows += 1
            if scepter_run:
                scepter_rows += 1
            if shard_run:
                shard_rows += 1
            rows.append(
                (
                    ability_hash,
                    fnv1a_32(key_name),
                    talent_hash,
                    base,
                    talent_run,
                    scepter_run,
                    shard_run,
                )
            )

    rows.sort(key=lambda r: (r[0], r[1]))

    pool: list[float] = []
    spans: list[
        tuple[tuple[int, int], tuple[int, int], tuple[int, int], tuple[int, int]]
    ] = []
    for _, _, _, base, talent_run, scepter_run, shard_run in rows:
        run_spans = []
        for run in (base, talent_run, scepter_run, shard_run):
            if not run:
                run_spans.append((0, 0))
                continue
            off = len(pool)
            pool.extend(run)
            run_spans.append((off, len(run)))
        spans.append((run_spans[0], run_spans[1], run_spans[2], run_spans[3]))

    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py - VPK AbilityValues table.",
        "// Rows are sorted by (ability_hash, key_hash); ability_hash is",
        "// Hash(Ability_GetName(handle)) and key_hash is the SpecialKey FNV-1a hash.",
        "// Each PoolSpan indexes kAbilitySpecialValuePool; count 0 = absent run.",
        "",
        "#include <cstddef>",
        "#include <cstdint>",
        "",
        "namespace dota::ability_specials {",
        "",
        "struct PoolSpan {",
        "    uint32_t offset;",
        "    uint16_t count;",
        "};",
        "",
        "struct AbilitySpecialRow {",
        "    uint32_t ability_hash;",
        "    uint32_t key_hash;",
        "    uint32_t talent_hash;  // 0 = no talent-gated delta",
        "    PoolSpan base;         // per-level base values",
        "    PoolSpan talent;       // additive talent delta (gated by talent_hash)",
        "    PoolSpan scepter;      // additive Aghanim's Scepter delta",
        "    PoolSpan shard;        // additive Aghanim's Shard delta",
        "};",
        "",
        "inline constexpr float kAbilitySpecialValuePool[] = {",
    ]
    for i in range(0, len(pool), 8):
        chunk = ", ".join(_cpp_f32_literal(v) for v in pool[i : i + 8])
        lines.append(f"    {chunk},")
    lines.extend(
        [
            "};",
            "",
            "inline constexpr AbilitySpecialRow kAbilitySpecialRows[] = {",
        ]
    )
    for (ah, kh, th, _b, _t, _s, _sh), (bs, ts, ss, shs) in zip(rows, spans):
        lines.append(
            f"    {{0x{ah:08X}u, 0x{kh:08X}u, 0x{th:08X}u, "
            f"{{{bs[0]}u, {bs[1]}u}}, {{{ts[0]}u, {ts[1]}u}}, "
            f"{{{ss[0]}u, {ss[1]}u}}, {{{shs[0]}u, {shs[1]}u}}}},"
        )
    lines.extend(
        [
            "};",
            "",
            "inline constexpr size_t kAbilitySpecialRowCount =",
            "    sizeof(kAbilitySpecialRows) / sizeof(kAbilitySpecialRows[0]);",
            "",
            "inline constexpr const AbilitySpecialRow *FindAbilitySpecial(",
            "    uint32_t ability_hash, uint32_t key_hash) noexcept {",
            "    size_t lo = 0;",
            "    size_t hi = kAbilitySpecialRowCount;",
            "    while (lo < hi) {",
            "        size_t mid = lo + ((hi - lo) >> 1);",
            "        const AbilitySpecialRow &row = kAbilitySpecialRows[mid];",
            "        if (row.ability_hash < ability_hash ||",
            "            (row.ability_hash == ability_hash && row.key_hash < key_hash)) {",
            "            lo = mid + 1;",
            "        } else if (row.ability_hash == ability_hash &&",
            "                   row.key_hash == key_hash) {",
            "            return &row;",
            "        } else {",
            "            hi = mid;",
            "        }",
            "    }",
            "    return nullptr;",
            "}",
            "",
            "} // namespace dota::ability_specials",
            "",
        ]
    )
    (out_dir / "ability_specials.gen.hpp").write_text(
        "\n".join(lines), encoding="utf-8"
    )
    print(
        f"  [ability_specials] {len(rows)} rows ({len(pool)} floats), "
        f"talent={talent_rows} scepter={scepter_rows} shard={shard_rows}, "
        f"dynamic_skipped={skipped_dynamic} ambiguous_skipped={skipped_ambiguous}"
    )
    return len(rows), len(pool)


def write_items_header(out_dir: Path, disc: DiscoveryResult) -> Counter:
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — all 741+ items with behavioral bases, schema + SpecialKey getters",
        "",
        '#include "dota/core_entities.hpp"',
        '#include "dota/async.hpp"',
        "",
        "namespace dota::items {",
        "",
    ]
    base_counts: Counter = Counter()

    def item_lookup_keys(cls_name: str, iname: str) -> tuple[str, ...]:
        short = re.sub(
            r"[^a-z0-9]",
            "",
            (iname[len("item_") :] if iname.startswith("item_") else iname).lower(),
        )
        return (iname.lower(), cls_name.lower(), short)

    for cls, enum_m, iname, fallback_base, specials in CANONICAL_ITEMS:
        keys = item_lookup_keys(cls, iname)
        beh_flags: set[str] = set()
        for k in keys:
            if k in disc.item_behaviors:
                beh_flags.update(disc.item_behaviors[k])
        base_cls = (
            classify_ability_base(beh_flags, is_item=True)
            if beh_flags
            else fallback_base
        )
        base_counts[base_cls] += 1

        used_names: set[str] = {cls} | {mname for mname, _, _ in specials}
        lines.extend(
            [
                f"class {cls} : public {base_cls} {{",
                "public:",
                f"    static constexpr ItemId kId = ItemId::{enum_m};",
                f"    using {base_cls}::{base_cls};",
            ]
        )
        for mname, rtype, sp_enum in specials:
            lines.append(
                f"    {rtype} {mname}() const noexcept {{ return ReadSpecial<{rtype}>(SpecialKey::{sp_enum}); }}"
            )

        if cls == "BlinkDagger":
            used_names.add("BlinkTowards")
            lines.extend(
                [
                    "",
                    "    bool BlinkTowards(WorldPos target) const noexcept {",
                    "        if (!CanCast()) return false;",
                    "        CNPC owner = Owner();",
                    "        if (!owner) return false;",
                    "        WorldPos cur = owner.GetAbsOrigin();",
                    "        float max_r = MaxBlinkRange().units;",
                    "        if (max_r <= 0.0f) max_r = 1200.0f;",
                    "        float clamp_r = ClampRange().units;",
                    "        if (clamp_r <= 0.0f) clamp_r = 960.0f;",
                    "        float dist = cur.Dist2D(target);",
                    "        WorldPos dest = target;",
                    "        if (dist > max_r && dist > 1.0f) {",
                    "            float k = clamp_r / dist;",
                    "            dest = WorldPos{cur.x + (target.x - cur.x) * k, cur.y + (target.y - cur.y) * k, target.z};",
                    "        }",
                    "        CastAt(dest);",
                    "        return true;",
                    "    }",
                ]
            )
        elif cls == "Bottle":
            used_names.update({"StoredRune", "HasRune"})
            lines.extend(
                [
                    "",
                    "    Enum::RuneType StoredRune() const noexcept {",
                    "        int32_t r = ReadField<int32_t>(schema::FieldId::m_iStoredRuneType, -1);",
                    "        return r >= 0 ? static_cast<Enum::RuneType>(r) : Enum::RuneType::Invalid;",
                    "    }",
                    "    bool HasRune() const noexcept { return StoredRune() != Enum::RuneType::Invalid; }",
                ]
            )
        elif cls == "PowerTreads":
            used_names.update({"ActiveAttribute", "SwitchTo"})
            lines.extend(
                [
                    "",
                    "    Enum::Attribute ActiveAttribute() const noexcept {",
                    "        int32_t s = ReadField<int32_t>(schema::FieldId::m_iStat, 0);",
                    "        return static_cast<Enum::Attribute>(s);",
                    "    }",
                    "    Task<void> SwitchTo(Enum::Attribute desired) const noexcept {",
                    "        for (int i = 0; i < 3 && ActiveAttribute() != desired; ++i) {",
                    "            if (CanTrigger()) Trigger();",
                    "            co_await WaitTicks{1};",
                    "        }",
                    "    }",
                ]
            )

        schema_fields: list[SchemaFieldDef] = []
        for k in (*keys, *(["emptybottle"] if cls == "Bottle" else [])):
            merge_fields(schema_fields, disc.item_fields.get(k, []))
        if schema_fields:
            lines.extend(
                emit_schema_methods(schema_fields, ITEM_BASE_RESERVED, used_names)
            )

        sp_keys: list[str] = []
        seen_sp: set[str] = set()
        for k in keys:
            for sp in disc.item_specials.get(k, []):
                if sp not in seen_sp:
                    seen_sp.add(sp)
                    sp_keys.append(sp)
        if sp_keys:
            canon_seed: dict[str, tuple[str, str]] = {
                sp_enum: (mname, rtype) for mname, rtype, sp_enum in specials
            }
            lines.extend(
                emit_special_methods(
                    sp_keys,
                    disc.special_str_to_enum,
                    used_names,
                    base_reserved=ITEM_BASE_RESERVED,
                    canonical_by_key=canon_seed,
                )
            )

        lines.extend(["};", ""])

    lines.append("using ScytheOfVyse = Sheepstick;")
    lines.append("")

    seen_item_cls = {i[0].lower() for i in CANONICAL_ITEMS}
    for cls, iname in disc.extra_items:
        ident = sanitize_ident(cls)
        if ident.lower() in seen_item_cls:
            continue
        seen_item_cls.add(ident.lower())
        used: set[str] = {ident}
        keys = item_lookup_keys(ident, iname)
        beh_flags = set()
        for k in keys:
            if k in disc.item_behaviors:
                beh_flags.update(disc.item_behaviors[k])
        base_cls = classify_ability_base(beh_flags, is_item=True)
        base_counts[base_cls] += 1

        schema_fields = []
        for k in keys:
            merge_fields(schema_fields, disc.item_fields.get(k, []))
        sp_keys = []
        seen_sp = set()
        for k in keys:
            for sp in disc.item_specials.get(k, []):
                if sp not in seen_sp:
                    seen_sp.add(sp)
                    sp_keys.append(sp)

        lines.extend(
            [
                f"class {ident} : public {base_cls} {{",
                "public:",
                f"    static constexpr ItemId kId = ItemId::{ident};",
                f"    using {base_cls}::{base_cls};",
            ]
        )
        if schema_fields:
            lines.extend(emit_schema_methods(schema_fields, ITEM_BASE_RESERVED, used))
        if sp_keys:
            lines.extend(
                emit_special_methods(
                    sp_keys,
                    disc.special_str_to_enum,
                    used,
                    base_reserved=ITEM_BASE_RESERVED,
                )
            )
        lines.append("};")

    lines.extend(["", "} // namespace dota::items", ""])
    (out_dir / "items.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    return base_counts


def ability_group_key(meta: AbilityMeta) -> str:
    """Group file stem for an ability: wrapper hero folder, else ``_shared``.

    Per-hero ability headers keep a plugin that includes one hero header from
    parsing all ~1900 ability classes (the umbrella still includes every group
    for code that wants the full surface).
    """
    folder = (meta.hero_folder or "").strip()
    if not folder:
        return "_shared"
    return sanitize_ident(to_snake(folder)).lower() or "_shared"


def hero_ability_groups(
    disc: DiscoveryResult,
    abs_list: list[AbilityMeta],
    extra_classes: tuple[str, ...] = (),
    class_stems: dict[str, str] | None = None,
) -> list[str]:
    """Shard/group header stems whose includes a hero header needs."""
    by_cls = {m.cpp_cls.lower(): m for m in disc.ability_map.values()}
    groups: set[str] = set()
    for meta in abs_list:
        hit = by_cls.get(meta.cpp_cls.lower(), meta)
        stem = (class_stems or {}).get(hit.cpp_cls.lower()) or ability_group_key(hit)
        groups.add(stem)
    for cls in extra_classes:
        hit = by_cls.get(cls.lower())
        if hit is not None:
            stem = (class_stems or {}).get(hit.cpp_cls.lower()) or ability_group_key(
                hit
            )
            groups.add(stem)
    return sorted(groups)


def group_include_lines(groups: list[str]) -> list[str]:
    return [f'#include "dota/generated/abilities/{g}.gen.hpp"' for g in sorted(groups)]


def prune_generated_dir(directory: Path, keep: set[str]) -> list[str]:
    """Delete stale ``*.gen.hpp`` from a generated split dir; return removed."""
    removed: list[str] = []
    if not directory.is_dir():
        return removed
    for path in sorted(directory.glob("*.gen.hpp")):
        if path.name not in keep:
            path.unlink()
            removed.append(path.name)
    return removed


ABILITY_SHARD_LINES = 2000


def pack_ability_shards(
    groups: dict[str, list[tuple[str, list[str]]]],
) -> dict[str, list[tuple[str, list[str]]]]:
    """Split oversized ability groups into ``<group>__N`` shards by line budget.

    ``_shared`` (abilities with no wrapper hero folder) is large, so a fixed
    per-group file would still be a compile-time brick. Sharding keeps every
    generated header near ABILITY_SHARD_LINES while preserving the per-hero
    grouping for playable heroes.
    """
    packed: dict[str, list[tuple[str, list[str]]]] = {}
    for gkey in sorted(groups):
        entries = groups[gkey]
        shard: list[tuple[str, list[str]]] = []
        shard_lines = 0
        shard_idx = 1
        for cls_name, body in entries:
            cost = len(body) + 2
            if shard and shard_lines + cost > ABILITY_SHARD_LINES:
                name = gkey if shard_idx == 1 else f"{gkey}__{shard_idx}"
                packed[name] = shard
                shard = []
                shard_lines = 0
                shard_idx += 1
            shard.append((cls_name, body))
            shard_lines += cost
        if shard:
            name = gkey if shard_idx == 1 else f"{gkey}__{shard_idx}"
            packed[name] = shard
    return packed


def write_abilities_header(
    out_dir: Path, disc: DiscoveryResult
) -> tuple[int, Counter, dict[str, str]]:
    ability_dir = out_dir / "abilities"
    ability_dir.mkdir(parents=True, exist_ok=True)

    emitted = 0
    base_counts: Counter = Counter()
    groups: dict[str, list[tuple[str, list[str]]]] = {}
    for k_low in sorted(disc.ability_map):
        meta = disc.ability_map[k_low]
        used: set[str] = {meta.cpp_cls}
        base_cls = meta.base_cls or "CAbilityBase"
        base_counts[base_cls] += 1
        gkey = ability_group_key(meta)
        lines: list[str] = [
            f"class {meta.cpp_cls} : public {base_cls} {{",
            "public:",
            f"    static constexpr AbilityId kId = AbilityId::{meta.enum_ident};",
            f"    static constexpr bool kIsNuke = {'true' if meta.is_nuke else 'false'};",
            f"    static constexpr bool kIsDisable = {'true' if meta.is_disable else 'false'};",
            f"    static constexpr bool kIsShield = {'true' if meta.is_shield else 'false'};",
            f"    static constexpr bool kIsHealthRestore = {'true' if meta.is_health_restore else 'false'};",
            f"    static constexpr bool kIsManaRestore = {'true' if meta.is_mana_restore else 'false'};",
            f"    using {base_cls}::{base_cls};",
        ]
        if meta.schema_fields:
            lines.extend(
                emit_schema_methods(meta.schema_fields, ABILITY_BASE_RESERVED, used)
            )
        if meta.specials:
            lines.extend(
                emit_special_methods(meta.specials, disc.special_str_to_enum, used)
            )
        lines.append("};")
        groups.setdefault(gkey, []).append((meta.cpp_cls, lines))
        emitted += 1

    shards = pack_ability_shards(groups)
    class_stem: dict[str, str] = {}
    for stem in sorted(shards):
        body: list[str] = []
        for cls_name, class_lines in shards[stem]:
            class_stem[cls_name.lower()] = stem
            body.extend(class_lines)
        text = "\n".join(
            [
                "#pragma once",
                "",
                f"// Auto-generated by tools/gen_domain_sdk.py — ability group "
                f"'{stem}' (per-hero split; umbrella: abilities.gen.hpp)",
                "",
                '#include "dota/core_entities.hpp"',
                "",
                "namespace dota::abilities {",
                "",
                *body,
                "",
                "} // namespace dota::abilities",
                "",
            ]
        )
        (ability_dir / f"{stem}.gen.hpp").write_text(text, encoding="utf-8")
    prune_generated_dir(ability_dir, {f"{s}.gen.hpp" for s in shards})

    umbrella = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — ALL abilities with behavioral bases, roles, schema fields & SpecialKeys",
        "//",
        "// Per-hero split: each class lives in abilities/<group>.gen.hpp; this",
        "// umbrella keeps the full surface for code that includes it directly.",
        "",
        *group_include_lines(sorted(shards)),
        "",
    ]
    (out_dir / "abilities.gen.hpp").write_text("\n".join(umbrella), encoding="utf-8")
    return emitted, base_counts, class_stem


def write_buffs_header(out_dir: Path, disc: DiscoveryResult) -> int:
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — all 3697+ buffs & schema modifiers",
        "",
        '#include "dota/entities.hpp"',
        '#include "dota/generated/domain_ids.gen.hpp"',
        "",
        "namespace dota::buffs {",
        "",
    ]
    count = 0
    for cls, enum_m, _ in CANONICAL_BUFFS:
        used: set[str] = {cls}
        lines.extend(
            [
                f"struct {cls} : CModifier {{",
                "    using CModifier::CModifier;",
                f"    static constexpr BuffId kId = BuffId::{enum_m};",
            ]
        )
        if cls == "ArcFluxAlone":
            used.add("IsTargetAlone")
            lines.extend(
                [
                    "    bool IsTargetAlone() const noexcept {",
                    '        return ReadSchemaField<float>(Hash("m_flSoloBonus"), 1.0f) > 0.0f;',
                    "    }",
                ]
            )
        cfields = disc.canonical_buff_fields.get(cls, [])
        if cfields:
            lines.extend(emit_schema_methods(cfields, MODIFIER_BASE_RESERVED, used))
        lines.append("};")
        count += 1

    lines.append("")
    for struct_cls, buff_enum, sfields in disc.all_buff_structs:
        if not sfields:
            lines.append(
                f"struct {struct_cls} : CModifier {{ using CModifier::CModifier; "
                f"static constexpr BuffId kId = BuffId::{buff_enum}; }};"
            )
        else:
            lines.extend(
                [
                    f"struct {struct_cls} : CModifier {{",
                    "    using CModifier::CModifier;",
                    f"    static constexpr BuffId kId = BuffId::{buff_enum};",
                    *emit_schema_methods(sfields, MODIFIER_BASE_RESERVED, {struct_cls}),
                    "};",
                ]
            )
        count += 1

    lines.extend(["", "} // namespace dota::buffs", ""])
    (out_dir / "buffs.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    return count


# Rich per-hero API (write_hero_headers): every hero class exposes a uniform
# data-driven surface generated from the VPK hero block + game DB, without
# hardcoding any hero/ability/facet/role name in the generator:
#   kHeroId / kSpec, Ultimate(), Talents(), TalentAt(level), Facets(),
#   Facet(), Role()/Roles(), Complexity().
# Heroes without a VPK block keep the same API with empty fallbacks
# (roles/facets None, Complexity 0, Ultimate -> CHero::Ultimate heuristic).
# VPK hero blocks behind these engine names are not playable heroes;
# they still get a compiling thin class with empty rich fallbacks.
RICH_HERO_NONPLAYABLE = {
    "npc_dota_hero_base",
    "npc_dota_hero_target_dummy",
}


def hero_class_engine_names(disc: DiscoveryResult) -> list[str]:
    """Every generated hero class engine name (canonical roster + schema extras)."""
    names = [h[2] for h in CANONICAL_HEROES]
    names.extend(h[1] for h in disc.extra_heroes)
    return names


def resolve_hero_data_block(
    hero_engine_name: str, disc: DiscoveryResult
) -> tuple[dict | None, str]:
    """Resolve the VPK data block backing a generated hero class.

    Resolution order (first hit wins, no data is ever fabricated):
      1. npc_heroes block for the exact engine name (playable heroes);
      2. npc_units block for the same engine name;
      3. npc_units block after dropping the synthetic ``hero_`` infix
         (schema hero-units such as C_DOTA_Unit_Hero_Beastmaster_Boar map
         to npc_dota_beastmaster_boar in scripts/npc/npc_units.txt);
      4. none -- the class keeps the rich API shape with empty fallbacks.

    Returns (block, source) where source is "hero", "unit" or "".
    """
    block = disc.hero_raw.get(hero_engine_name)
    if isinstance(block, dict):
        return block, "hero"
    block = disc.unit_raw.get(hero_engine_name)
    if isinstance(block, dict):
        return block, "unit"
    if hero_engine_name.startswith("npc_dota_hero_"):
        unit_name = "npc_dota_" + hero_engine_name[len("npc_dota_hero_") :]
        block = disc.unit_raw.get(unit_name)
        if isinstance(block, dict):
            return block, "unit"
    return None, ""


def iter_hero_data_blocks(disc: DiscoveryResult) -> list[tuple[str, dict, str]]:
    """(hero engine name, data block, source) for every data-backed hero class."""
    out: list[tuple[str, dict, str]] = []
    seen: set[str] = set()
    for hname in hero_class_engine_names(disc):
        if hname in seen:
            continue
        seen.add(hname)
        block, source = resolve_hero_data_block(hname, disc)
        if block is not None:
            out.append((hname, block, source))
    return out


def lua_hero_spec(lua_db: LuaGameDatabase, hero_engine_name: str) -> dict:
    """Gameplay hero spec (role/complexity/talents/facets) from the Lua dump."""
    spec = lua_db.heroes.get(hero_engine_name)
    return spec if isinstance(spec, dict) else {}


def _norm_ability_key(s: str) -> str:
    return re.sub(r"[^a-z0-9]", "", s.lower())


def build_rich_ability_index(disc: DiscoveryResult) -> dict[str, str]:
    """Normalized ability iname -> generated C++ ability class (ret_cls)."""
    idx: dict[str, str] = {}
    metas: list[AbilityMeta] = list(disc.ability_map.values()) + list(
        disc.canonical_ability_meta.values()
    )
    for meta in metas:
        ret = CANONICAL_ABILITY_CLASS_MAP.get(meta.cpp_cls.lower(), meta.cpp_cls)
        idx.setdefault(_norm_ability_key(meta.raw_name), ret)
        idx.setdefault(meta.cpp_cls.lower(), ret)
    return idx


def rich_hero_ultimate_iname(
    hero_engine_name: str,
    hero_block: dict | None,
    lua_db: LuaGameDatabase,
) -> str | None:
    """Ultimate ability iname for a hero from VPK slots + lua type.

    Slot 6 wins when marked ultimate (release/stop/cancel helpers live in
    slot 7 for several heroes); otherwise the lowest-slot ultimate; Ogre
    Multicast (slot 7) is covered by the same rule. When the block carries no
    ultimate-marked slot, fall back to the Lua gameplay hero spec (authoritative
    ability list, same type field) before giving up.
    Returns None when neither source marks an ultimate (fallback:
    CHero::Ultimate runtime heuristic).
    """
    if isinstance(hero_block, dict):
        slots: dict[int, str] = {}
        for slot in range(1, 9):
            aname = hero_block.get(f"Ability{slot}")
            if isinstance(aname, str) and aname and aname != "generic_hidden":
                slots[slot] = aname
        ults = [
            (slot, aname)
            for slot, aname in sorted(slots.items())
            if lua_db.abilities.get(aname, {}).get("type") == "ultimate"
        ]
        if ults:
            for slot, aname in ults:
                if slot == 6:
                    return aname
            return ults[0][1]
    spec = lua_hero_spec(lua_db, hero_engine_name)
    abilities = spec.get("abilities")
    if isinstance(abilities, list):
        for aname in abilities:
            if (
                isinstance(aname, str)
                and lua_db.abilities.get(aname, {}).get("type") == "ultimate"
            ):
                return aname
    return None


def rich_hero_role_data(
    hero_engine_name: str,
    hero_block: dict | None,
    lua_db: LuaGameDatabase,
) -> tuple[list[str], int]:
    """(roles, complexity) from the VPK hero/unit block, Lua spec fallback.

    ([], 0) only when neither source carries the field.
    """
    roles: list[str] = []
    complexity = 0
    if isinstance(hero_block, dict):
        raw_role = hero_block.get("Role")
        if isinstance(raw_role, str) and raw_role.strip():
            for part in raw_role.split(","):
                name = part.strip()
                if name and name not in roles:
                    roles.append(name)
                if len(roles) >= 8:
                    print(
                        f"  [heroes] WARN: {hero_engine_name} has >8 roles, "
                        "truncating Roles() to 8"
                    )
                    break
        raw_cx = hero_block.get("Complexity")
        if raw_cx is not None and (isinstance(raw_cx, (str, int))):
            try:
                complexity = int(str(raw_cx).strip())
            except (TypeError, ValueError):
                print(
                    f"  [heroes] WARN: {hero_engine_name} bad Complexity="
                    f"{raw_cx!r}, using 0"
                )
                complexity = 0
    spec = lua_hero_spec(lua_db, hero_engine_name)
    if not roles:
        raw_role = spec.get("role")
        if isinstance(raw_role, str) and raw_role.strip():
            for part in raw_role.split(","):
                name = part.strip()
                if name and name not in roles:
                    roles.append(name)
                if len(roles) >= 8:
                    break
    if complexity == 0:
        raw_cx = spec.get("complexity")
        if isinstance(raw_cx, (int, str)):
            try:
                complexity = int(str(raw_cx).strip())
            except (TypeError, ValueError):
                complexity = 0
    return roles, complexity


def _cpp_str_literal(s: str) -> str:
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def emit_rich_hero_api(
    roles: list[str],
    complexity: int,
    ult_cls: str | None,
    used: set[str],
) -> list[str]:
    """Rich per-hero method bodies. `used` seeding is done by the caller."""
    for name in (
        "Ultimate",
        "Talents",
        "TalentAt",
        "Facets",
        "Facet",
        "Role",
        "Roles",
        "Complexity",
    ):
        used.add(name)
    lines = [
        "    // ---- Rich hero API (code-generated from the VPK hero block +",
        "    // game DB; same shape on every hero, empty fallbacks when the",
        "    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/",
        "    // Facets with per-hero data-driven versions.",
        "    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);",
    ]
    if ult_cls:
        lines.append(
            f"    CAbility Ultimate() const noexcept {{ return CAbility(GetAbility<abilities::{ult_cls}>().Id()); }}"
        )
    else:
        lines.append(
            "    CAbility Ultimate() const noexcept { return CHero::Ultimate(); }"
        )
    lines.extend(
        [
            "    fn::SmallVec<AbilityId, 8> Talents() const noexcept {",
            "        fn::SmallVec<AbilityId, 8> out;",
            "        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);",
            "        return out;",
            "    }",
            "    fn::Option<AbilityId> TalentAt(int level) const noexcept {",
            "        if (level < 10 || level > 25 || ((level - 10) % 5) != 0) return {};",
            "        const size_t tier = static_cast<size_t>(level - 10) / 5;",
            "        std::span<const AbilityId> list = db::TalentsFor(kHeroId);",
            "        if (list.size() < tier * 2 + 2) return {};",
            "        const AbilityId a = list[tier * 2];",
            "        const AbilityId b = list[tier * 2 + 1];",
            "        if (TalentIsLearned(a)) return a;",
            "        if (TalentIsLearned(b)) return b;",
            "        return {};",
            "    }",
            "    fn::SmallVec<FacetId, 8> Facets() const noexcept {",
            "        fn::SmallVec<FacetId, 8> out;",
            "        for (const db::HeroFacetSpec& f : db::FacetsFor(kHeroId))",
            "            out.Push(static_cast<FacetId>(f.name_hash));",
            "        return out;",
            "    }",
            "    fn::Option<FacetId> Facet() const noexcept {",
            "        const int32_t id = GetFacetID();",
            "        if (id == 0) return {};",
            "        const uint32_t as_hash = static_cast<uint32_t>(id);",
            "        if (db::FindFacet(kHeroId, as_hash))",
            "            return static_cast<FacetId>(as_hash);",
            "        // Live games report a 1-based facet slot; map it positionally.",
            "        std::span<const db::HeroFacetSpec> list = db::FacetsFor(kHeroId);",
            "        if (id > 0 && static_cast<size_t>(id) <= list.size())",
            "            return static_cast<FacetId>(list[static_cast<size_t>(id) - 1].name_hash);",
            "        return {};",
            "    }",
        ]
    )
    if roles:
        primary = _cpp_str_literal(roles[0])
        lines.append(
            f"    fn::Option<std::string_view> Role() const noexcept {{ return std::string_view{{{primary}}}; }}"
        )
        lines.append("    fn::SmallVec<std::string_view, 8> Roles() const noexcept {")
        lines.append("        fn::SmallVec<std::string_view, 8> out;")
        for role in roles:
            lines.append(
                f"        out.Push(std::string_view{{{_cpp_str_literal(role)}}});"
            )
        lines.append("        return out;")
        lines.append("    }")
    else:
        lines.extend(
            [
                "    fn::Option<std::string_view> Role() const noexcept { return {}; }",
                "    fn::SmallVec<std::string_view, 8> Roles() const noexcept {",
                "        return {}; ",
                "    }",
            ]
        )
    lines.append(f"    int Complexity() const noexcept {{ return {complexity}; }}")
    return lines


def hero_ability_method_name(
    hero_cls: str, hero_raw_snake: str, ab_raw: str, used: set[str]
) -> str:
    s = ab_raw.lower()
    for pfx in (hero_raw_snake + "_", hero_cls.lower() + "_"):
        if s.startswith(pfx) and len(s) > len(pfx):
            s = s[len(pfx) :]
            break
    cand = to_pascal(s) or to_pascal(ab_raw)
    return pick_unique_method(cand, "Ability_", HERO_BASE_RESERVED, used, s)


def emit_extra_hero_abilities(
    hero_cls: str,
    hero_snake: str,
    abs_list: list[AbilityMeta],
    used: set[str],
    skip_raw: set[str],
) -> list[str]:
    out: list[str] = []
    for meta in sorted(abs_list, key=lambda m: m.raw_name):
        if meta.raw_name in skip_raw:
            continue
        mname = hero_ability_method_name(hero_cls, hero_snake, meta.raw_name, used)
        ret_cls = CANONICAL_ABILITY_CLASS_MAP.get(meta.cpp_cls.lower(), meta.cpp_cls)
        out.append(
            f"    abilities::{ret_cls} {mname}() const noexcept "
            f"{{ return GetAbility<abilities::{ret_cls}>(); }}"
        )
    return out


def write_hero_headers(
    out_dir: Path,
    disc: DiscoveryResult,
    lua_db: LuaGameDatabase,
    ability_stems: dict[str, str] | None = None,
) -> tuple[int, int, int, Counter]:
    """Emit per-hero headers with the rich data-driven API.

    Returns (hero->ability getter count, rich heroes, thin heroes, source
    counter) where rich = a VPK hero or hero-unit block backs the data-driven
    API (Role / Complexity / Ultimate / Talents / Facets, with the Lua gameplay
    spec as a secondary source), thin = same API shape with empty fallbacks
    because no source carries the hero at all (warn+skip, regen never breaks).
    """
    heroes_dir = out_dir / "heroes"
    heroes_dir.mkdir(parents=True, exist_ok=True)
    ab_idx = build_rich_ability_index(disc)
    rich = 0
    thin = 0
    thin_names: list[str] = []
    rich_sources: dict[str, str] = {}

    def rich_api_for(hname: str, used: set[str]) -> tuple[list[str], str, str | None]:
        block, source = resolve_hero_data_block(hname, disc)
        ult_iname = rich_hero_ultimate_iname(hname, block, lua_db)
        ult_cls = ab_idx.get(_norm_ability_key(ult_iname)) if ult_iname else None
        if ult_iname and not ult_cls:
            print(
                f"  [heroes] WARN: {hname} ultimate {ult_iname} has no "
                "ability class, Ultimate() falls back to CHero::Ultimate()"
            )
        roles, complexity = rich_hero_role_data(hname, block, lua_db)
        return emit_rich_hero_api(roles, complexity, ult_cls, used), source, ult_cls

    def canon_ab_base(cls_name: str, fallback: str) -> str:
        meta = disc.canonical_ability_meta.get(cls_name)
        if meta and meta.behavior_flags:
            return meta.base_cls
        return fallback

    # ---- Tinker ----
    tinker_laser_used = {"TinkerLaser", "LaserDamage", "BlindDuration", "AoERadius"}
    tinker_laser_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("TinkerLaser"):
        tinker_laser_extra.extend(
            emit_schema_methods(
                m.schema_fields, ABILITY_BASE_RESERVED, tinker_laser_used
            )
        )
        tinker_laser_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                tinker_laser_used,
                canonical_by_key={
                    "LaserDamage": ("LaserDamage", "float"),
                    "DurationHero": ("BlindDuration", "Duration"),
                    "RadiusExplosion": ("AoERadius", "Distance"),
                },
            )
        )

    tinker_march_used = {
        "TinkerMarch",
        "Radius",
        "SplashRadius",
        "DamagePerRobot",
        "DurationTime",
    }
    tinker_march_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("TinkerMarch"):
        tinker_march_extra.extend(
            emit_schema_methods(
                m.schema_fields, ABILITY_BASE_RESERVED, tinker_march_used
            )
        )
        tinker_march_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                tinker_march_used,
                canonical_by_key={
                    "Radius": ("Radius", "Distance"),
                    "SplashRadius": ("SplashRadius", "Distance"),
                    "Damage": ("DamagePerRobot", "float"),
                    "Duration": ("DurationTime", "Duration"),
                },
            )
        )

    tinker_rearm_used = {"TinkerRearm", "ChannelDuration"}
    tinker_rearm_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("TinkerRearm"):
        tinker_rearm_extra.extend(
            emit_schema_methods(
                m.schema_fields, ABILITY_BASE_RESERVED, tinker_rearm_used
            )
        )
        tinker_rearm_extra.extend(
            emit_special_methods(
                m.specials, disc.special_str_to_enum, tinker_rearm_used
            )
        )

    tinker_tp_used = {"TinkerKeenTeleport", "OutpostRadius"}
    tinker_tp_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("TinkerKeenTeleport"):
        tinker_tp_extra.extend(
            emit_schema_methods(m.schema_fields, ABILITY_BASE_RESERVED, tinker_tp_used)
        )
        tinker_tp_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                tinker_tp_used,
                canonical_by_key={"OutpostRadius": ("OutpostRadius", "Distance")},
            )
        )

    tinker_hero_used = {
        "Tinker",
        "Laser",
        "March",
        "MarchOfTheMachines",
        "Rearm",
        "KeenConveyance",
        "Ultimate",
        "Talents",
        "TalentAt",
        "Facets",
        "Facet",
        "Role",
        "Roles",
        "Complexity",
    }
    tinker_hero_extra = emit_schema_methods(
        disc.hero_fields.get("tinker", []), HERO_BASE_RESERVED, tinker_hero_used
    )
    tinker_hero_extra.extend(
        emit_extra_hero_abilities(
            "Tinker",
            "tinker",
            disc.hero_abilities.get("tinker", []),
            tinker_hero_used,
            {
                "tinker_laser",
                "tinker_march_of_the_machines",
                "tinker_rearm",
                "tinker_keen_teleport",
            },
        )
    )

    def count_source(hname: str, source: str) -> None:
        nonlocal rich, thin
        if source:
            rich += 1
            rich_sources[hname] = source
        else:
            thin += 1
            thin_names.append(hname)

    tinker_rich_api, tinker_source, tinker_ult = rich_api_for(
        "npc_dota_hero_tinker", tinker_hero_used
    )
    count_source("npc_dota_hero_tinker", tinker_source)

    tl_base = canon_ab_base("TinkerLaser", "CTargetedUnitAbility")
    tm_base = canon_ab_base("TinkerMarch", "CTargetedPointAbility")
    tr_base = canon_ab_base("TinkerRearm", "CNoTargetAbility")
    tk_base = "CTargetedPointOrUnitAbility"

    tinker_hpp = "\n".join(
        [
            "#pragma once",
            "",
            "// Auto-generated by tools/gen_domain_sdk.py",
            "",
            '#include "dota/core_entities.hpp"',
            *group_include_lines(
                hero_ability_groups(
                    disc,
                    disc.hero_abilities.get("tinker", []),
                    tuple(c for c in ("TinkerRearm", tinker_ult) if c),
                    ability_stems,
                )
            ),
            "",
            "namespace dota::abilities {",
            "",
            f"class TinkerLaser : public {tl_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_Laser;",
            f"    using {tl_base}::{tl_base};",
            "",
            "    float    LaserDamage()   const noexcept { return ReadSpecial<float>(SpecialKey::LaserDamage); }",
            "    Duration BlindDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero); }",
            "    Distance AoERadius()     const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion); }",
            *tinker_laser_extra,
            "};",
            "",
            f"class TinkerMarch : public {tm_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_MarchOfTheMachines;",
            f"    using {tm_base}::{tm_base};",
            "",
            "    Distance Radius()         const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }",
            "    Distance SplashRadius()   const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius); }",
            "    float    DamagePerRobot() const noexcept { return ReadSpecial<float>(SpecialKey::Damage); }",
            "    Duration DurationTime()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }",
            *tinker_march_extra,
            "};",
            "using TinkerMarchOfTheMachines = TinkerMarch;",
            "",
            f"class TinkerRearm : public {tr_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_Rearm;",
            f"    using {tr_base}::{tr_base};",
            "",
            "    Duration ChannelDuration() const noexcept { return ChannelTime(); }",
            *tinker_rearm_extra,
            "};",
            "",
            f"class TinkerKeenTeleport : public {tk_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_KeenTeleport;",
            f"    using {tk_base}::{tk_base};",
            "",
            "    Distance OutpostRadius() const noexcept { return ReadSpecial<Distance>(SpecialKey::OutpostRadius); }",
            *tinker_tp_extra,
            "};",
            "",
            "} // namespace dota::abilities",
            "",
            "namespace dota::heroes {",
            "",
            "class Tinker : public CHero {",
            "public:",
            "    static constexpr HeroId kHeroId = HeroId::Tinker;",
            "    using CHero::CHero;",
            "",
            "    abilities::TinkerLaser        Laser()              const noexcept { return GetAbility<abilities::TinkerLaser>(); }",
            "    abilities::TinkerMarch        March()              const noexcept { return GetAbility<abilities::TinkerMarch>(); }",
            "    abilities::TinkerMarch        MarchOfTheMachines() const noexcept { return March(); }",
            "    abilities::TinkerRearm        Rearm()              const noexcept { return GetAbility<abilities::TinkerRearm>(); }",
            "    abilities::TinkerKeenTeleport KeenConveyance()     const noexcept { return GetAbility<abilities::TinkerKeenTeleport>(); }",
            *tinker_hero_extra,
            *tinker_rich_api,
            "};",
            "",
            "} // namespace dota::heroes",
            "",
        ]
    )
    (heroes_dir / "tinker.gen.hpp").write_text(tinker_hpp, encoding="utf-8")

    # ---- Arc Warden ----
    arc_flux_used = {"ArcWardenFlux", "FluxDuration", "DamagePerSecond", "SearchRadius"}
    arc_flux_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("ArcWardenFlux"):
        arc_flux_extra.extend(
            emit_schema_methods(m.schema_fields, ABILITY_BASE_RESERVED, arc_flux_used)
        )
        arc_flux_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                arc_flux_used,
                canonical_by_key={
                    "FluxDuration": ("FluxDuration", "Duration"),
                    "FluxDamagePerSecond": ("DamagePerSecond", "Damage"),
                    "FluxSearchRadius": ("SearchRadius", "Distance"),
                },
            )
        )

    arc_field_used = {
        "ArcWardenMagneticField",
        "Radius",
        "FieldDuration",
        "AttackSpeedBonus",
    }
    arc_field_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("ArcWardenMagneticField"):
        arc_field_extra.extend(
            emit_schema_methods(m.schema_fields, ABILITY_BASE_RESERVED, arc_field_used)
        )
        arc_field_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                arc_field_used,
                canonical_by_key={
                    "Radius": ("Radius", "Distance"),
                    "Duration": ("FieldDuration", "Duration"),
                    "MagneticAttackSpeed": ("AttackSpeedBonus", "float"),
                },
            )
        )

    arc_spark_used = {
        "ArcWardenSparkWraith",
        "SparkDamage",
        "SearchRadius",
        "ActivationDelay",
    }
    arc_spark_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("ArcWardenSparkWraith"):
        arc_spark_extra.extend(
            emit_schema_methods(m.schema_fields, ABILITY_BASE_RESERVED, arc_spark_used)
        )
        arc_spark_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                arc_spark_used,
                canonical_by_key={
                    "SparkDamage": ("SparkDamage", "Damage"),
                    "SparkRadius": ("SearchRadius", "Distance"),
                    "SparkActivationDelay": ("ActivationDelay", "Duration"),
                },
            )
        )

    arc_tempest_used = {"ArcWardenTempestDouble", "CloneDuration"}
    arc_tempest_extra: list[str] = []
    if m := disc.canonical_ability_meta.get("ArcWardenTempestDouble"):
        arc_tempest_extra.extend(
            emit_schema_methods(
                m.schema_fields, ABILITY_BASE_RESERVED, arc_tempest_used
            )
        )
        arc_tempest_extra.extend(
            emit_special_methods(
                m.specials,
                disc.special_str_to_enum,
                arc_tempest_used,
                canonical_by_key={"TempestDuration": ("CloneDuration", "Duration")},
            )
        )

    arc_hero_used = {
        "ArcWarden",
        "Flux",
        "MagneticField",
        "SparkWraith",
        "TempestDouble",
        "ActiveClone",
        "Ultimate",
        "Talents",
        "TalentAt",
        "Facets",
        "Facet",
        "Role",
        "Roles",
        "Complexity",
    }
    arc_hero_extra = emit_schema_methods(
        disc.hero_fields.get("arcwarden", []), HERO_BASE_RESERVED, arc_hero_used
    )
    arc_hero_extra.extend(
        emit_extra_hero_abilities(
            "ArcWarden",
            "arc_warden",
            disc.hero_abilities.get("arcwarden", []),
            arc_hero_used,
            {
                "arc_warden_flux",
                "arc_warden_magnetic_field",
                "arc_warden_spark_wraith",
                "arc_warden_tempest_double",
            },
        )
    )

    arc_rich_api, arc_source, arc_ult = rich_api_for(
        "npc_dota_hero_arc_warden", arc_hero_used
    )
    count_source("npc_dota_hero_arc_warden", arc_source)

    af_base = canon_ab_base("ArcWardenFlux", "CTargetedUnitAbility")
    am_base = canon_ab_base("ArcWardenMagneticField", "CTargetedPointAbility")
    as_base = canon_ab_base("ArcWardenSparkWraith", "CTargetedPointAbility")
    at_base = canon_ab_base("ArcWardenTempestDouble", "CTargetedPointAbility")

    arc_hpp = "\n".join(
        [
            "#pragma once",
            "",
            "// Auto-generated by tools/gen_domain_sdk.py",
            "",
            '#include "dota/core_entities.hpp"',
            *group_include_lines(
                hero_ability_groups(
                    disc,
                    disc.hero_abilities.get("arcwarden", []),
                    tuple(c for c in ("ArcWardenTempestDouble", arc_ult) if c),
                    ability_stems,
                )
            ),
            "",
            "namespace dota::abilities {",
            "",
            f"class ArcWardenFlux : public {af_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_Flux;",
            f"    using {af_base}::{af_base};",
            "",
            "    Duration FluxDuration()    const noexcept { return ReadSpecial<Duration>(SpecialKey::FluxDuration); }",
            "    Damage   DamagePerSecond() const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond); }",
            "    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::FluxSearchRadius); }",
            *arc_flux_extra,
            "};",
            "",
            f"class ArcWardenMagneticField : public {am_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_MagneticField;",
            f"    using {am_base}::{am_base};",
            "",
            "    Distance Radius()          const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }",
            "    Duration FieldDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }",
            "    float    AttackSpeedBonus()const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed); }",
            *arc_field_extra,
            "};",
            "",
            f"class ArcWardenSparkWraith : public {as_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_SparkWraith;",
            f"    using {as_base}::{as_base};",
            "",
            "    Damage   SparkDamage()     const noexcept { return ReadSpecial<Damage>(SpecialKey::SparkDamage); }",
            "    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::SparkRadius); }",
            "    Duration ActivationDelay() const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay); }",
            *arc_spark_extra,
            "};",
            "",
            f"class ArcWardenTempestDouble : public {at_base} {{",
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_TempestDouble;",
            f"    using {at_base}::{at_base};",
            "",
            "    Duration CloneDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::TempestDuration); }",
            *arc_tempest_extra,
            "};",
            "",
            "} // namespace dota::abilities",
            "",
            "namespace dota::heroes {",
            "",
            "class ArcWarden : public CHero {",
            "public:",
            "    static constexpr HeroId kHeroId = HeroId::ArcWarden;",
            "    using CHero::CHero;",
            "",
            "    abilities::ArcWardenFlux          Flux()          const noexcept { return GetAbility<abilities::ArcWardenFlux>(); }",
            "    abilities::ArcWardenMagneticField MagneticField() const noexcept { return GetAbility<abilities::ArcWardenMagneticField>(); }",
            "    abilities::ArcWardenSparkWraith   SparkWraith()   const noexcept { return GetAbility<abilities::ArcWardenSparkWraith>(); }",
            "    abilities::ArcWardenTempestDouble TempestDouble() const noexcept { return GetAbility<abilities::ArcWardenTempestDouble>(); }",
            "",
            "    nx::Option<ArcWarden> ActiveClone() const noexcept {",
            "        if (!detail::g_Api || !detail::g_Api->Heroes_GetTempestDouble) return {};",
            "        Handle td = detail::g_Api->Heroes_GetTempestDouble();",
            "        if (!td.IsValid()) return {};",
            "        return ArcWarden(td);",
            "    }",
            *arc_hero_extra,
            *arc_rich_api,
            "};",
            "",
            "} // namespace dota::heroes",
            "",
        ]
    )
    (heroes_dir / "arc_warden.gen.hpp").write_text(arc_hpp, encoding="utf-8")

    # ---- Remaining heroes: one header per hero class (per-hero split). ----
    # Each file includes only the ability groups its getters reference, so a
    # plugin that includes one hero header does not parse every ability class.
    seen_hero_cls = {"tinker", "arcwarden"}
    emitted_idents: set[str] = {"Tinker", "ArcWarden"}
    hero_ability_links = 0
    hero_stems: list[str] = ["arc_warden", "tinker"]
    used_stems: set[str] = set(hero_stems)
    for cls, hname in disc.extra_heroes:
        ident = sanitize_ident(cls)
        if ident.lower() in seen_hero_cls:
            continue
        seen_hero_cls.add(ident.lower())
        emitted_idents.add(ident)
        used: set[str] = {
            ident,
            "Ultimate",
            "Talents",
            "TalentAt",
            "Facets",
            "Facet",
            "Role",
            "Roles",
            "Complexity",
        }
        hfields = disc.hero_fields.get(ident.lower(), [])
        h_snake = (
            hname[len("npc_dota_hero_") :]
            if hname.startswith("npc_dota_hero_")
            else to_snake(ident)
        )
        h_abs = disc.hero_abilities.get(ident.lower(), [])
        hero_rich_api, hero_source, hero_ult = rich_api_for(hname, used)
        count_source(hname, hero_source)
        body: list[str] = [
            "#pragma once",
            "",
            f"// Auto-generated by tools/gen_domain_sdk.py — hero {ident} "
            "(per-hero split; umbrella: all_heroes.gen.hpp)",
            "",
            '#include "dota/core_entities.hpp"',
            *group_include_lines(
                hero_ability_groups(
                    disc,
                    h_abs,
                    tuple(c for c in (hero_ult,) if c),
                    ability_stems,
                )
            ),
            "",
            "namespace dota::heroes {",
            "",
            f"class {ident} : public CHero {{",
            "public:",
            f"    static constexpr HeroId kHeroId = HeroId::{ident};",
            "    using CHero::CHero;",
        ]
        if hfields:
            body.extend(emit_schema_methods(hfields, HERO_BASE_RESERVED, used))
        if h_abs:
            ab_methods = emit_extra_hero_abilities(ident, h_snake, h_abs, used, set())
            hero_ability_links += len(ab_methods)
            body.extend(ab_methods)
        body.extend(hero_rich_api)
        body.extend(["};", "", "} // namespace dota::heroes", ""])
        stem = h_snake or to_snake(ident)
        if stem in used_stems:
            suffix = 2
            while f"{stem}_{suffix}" in used_stems:
                suffix += 1
            stem = f"{stem}_{suffix}"
        used_stems.add(stem)
        hero_stems.append(stem)
        (heroes_dir / f"{stem}.gen.hpp").write_text("\n".join(body), encoding="utf-8")

    umbrella: list[str] = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — every hero class",
        "//",
        "// Per-hero split: each class lives in heroes/<hero>.gen.hpp; this",
        "// umbrella keeps the full surface for code that includes it directly.",
        "",
        *[
            f'#include "dota/generated/heroes/{stem}.gen.hpp"'
            for stem in sorted(hero_stems)
        ],
        "",
        "namespace dota::heroes {",
        "",
    ]
    for alias, target in (
        ("AntiMage", "Antimage"),
        ("QueenOfPain", "Queenofpain"),
        ("VengefulSpirit", "Vengefulspirit"),
    ):
        if target in emitted_idents and alias not in emitted_idents:
            umbrella.append(f"using {alias} = {target};")
    umbrella.extend(["", "} // namespace dota::heroes", ""])
    (heroes_dir / "all_heroes.gen.hpp").write_text(
        "\n".join(umbrella), encoding="utf-8"
    )
    prune_generated_dir(
        heroes_dir, {f"{stem}.gen.hpp" for stem in hero_stems} | {"all_heroes.gen.hpp"}
    )
    if thin_names:
        print(
            f"  [heroes] WARN: {len(thin_names)} hero classes without any VPK "
            "hero/unit block (thin, empty rich fallbacks): "
            f"{', '.join(sorted(thin_names))}"
        )
    unit_backed = sorted(n for n, s in rich_sources.items() if s == "unit")
    if unit_backed:
        print(
            f"  [heroes] INFO: {len(unit_backed)} hero classes backed by an "
            "npc_units block (no npc_heroes block): "
            f"{', '.join(unit_backed)}"
        )
    return hero_ability_links, rich, thin, Counter(rich_sources.values())


def write_units_buildings_header(
    out_dir: Path, disc: DiscoveryResult
) -> tuple[int, int]:
    unit_lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — typed world units, wards, creeps, buildings & map objectives",
        "",
        '#include "dota/entities.hpp"',
        '#include "dota/generated/domain_ids.gen.hpp"',
        "",
        "namespace dota::units {",
        "",
    ]
    building_lines = [
        "namespace dota::buildings {",
        "",
    ]
    u_cnt = 0
    b_cnt = 0
    u_names: set[str] = set()
    b_names: set[str] = set()

    for um in disc.unit_classes:
        used: set[str] = {um.cpp_cls}
        body = [
            f"class {um.cpp_cls} : public CNPC {{",
            "public:",
            f"    static constexpr UnitClassId kClassId = UnitClassId::{um.enum_ident};",
            "    using CNPC::CNPC;",
            *emit_schema_methods(um.schema_fields, UNIT_BASE_RESERVED, used),
            "};",
        ]
        if um.is_building:
            building_lines.extend(body)
            b_names.add(um.cpp_cls)
            b_cnt += 1
        else:
            unit_lines.extend(body)
            u_names.add(um.cpp_cls)
            u_cnt += 1

    # Ergonomic domain aliases
    for alias, target in (
        ("SentryWard", "ObserverWardTrueSight"),
        ("Tormentor", "Miniboss"),
    ):
        if target in u_names and alias not in u_names:
            unit_lines.append(f"using {alias} = {target};")
    unit_lines.extend(["", "} // namespace dota::units", ""])

    for alias, target in (
        ("WisdomShrine", "XPFountain"),
        ("Outpost", "WatchTower"),
        ("Ancient", "Fort"),
        ("Shrine", "Healer"),
    ):
        if target in b_names and alias not in b_names:
            building_lines.append(f"using {alias} = {target};")
    building_lines.extend(["", "} // namespace dota::buildings", ""])

    (out_dir / "units_buildings.gen.hpp").write_text(
        "\n".join(unit_lines + building_lines), encoding="utf-8"
    )
    return u_cnt, b_cnt


# ---------------------------------------------------------------------------
# Phase 5: Dump-driven Schema Fields & Game Database (dota::schema + dota::db)
# ---------------------------------------------------------------------------

DEFAULT_UMBRELLA_LIB_CANDIDATES: tuple[Path, ...] = (
    Path.home() / "AppData" / "Roaming" / "FolzzVJYm" / "scripts" / "lib",
)

CORE_SCHEMA_STRUCT_STEMS: set[str] = {
    "C_BaseEntity",
    "CEntityInstance",
    "C_BaseModelEntity",
    "CGameSceneNode",
    "C_DOTA_BaseNPC",
    "C_DOTA_BaseNPC_Hero",
    "C_DOTABaseAbility",
    "C_DOTA_Item",
    "CDOTA_Buff",
    "CDOTA_ModifierManager",
    "C_DOTAGamerules",
    "C_DOTAGamerulesProxy",
    "C_DOTA_PlayerResource",
    "C_DOTAPlayerController",
    "C_DOTA_Unit_Courier",
    "C_DOTA_BaseNPC_Building",
    "C_DOTA_BaseNPC_Tower",
}

SCHEMA_FIELD_CPP_TYPES: dict[str, str] = _CANONICAL_SCHEMA_CPP_TYPES
# NOTE: the second historical copy of this table (near
# CORE_SCHEMA_STRUCT_STEMS) was removed; there is exactly one definition now.

CPP_KEYWORDS_AND_WIN_MACROS: set[str] = {
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "auto",
    "bitand",
    "bitor",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "compl",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "not",
    "not_eq",
    "nullptr",
    "operator",
    "or",
    "or_eq",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
    "xor",
    "xor_eq",
    "min",
    "max",
    "near",
    "far",
    "IN",
    "OUT",
    "OPTIONAL",
    "TRUE",
    "FALSE",
    "DELETE",
    "ERROR",
    "interface",
    "small",
    "DOMAIN",
    "STRICT",
    "VOID",
}

LUA_BEHAVIOR_TO_ENUM: dict[str, str] = {
    "hidden": "Hidden",
    "passive": "Passive",
    "no_target": "NoTarget",
    "unit_target": "UnitTarget",
    "point": "Point",
    "aoe": "AoE",
    "channelled": "Channelled",
    "toggle": "Toggle",
    "autocast": "AutoCast",
    "vector_targeting": "VectorTarget",
}

LUA_BEHAVIOR_TO_DOTA_FLAG: dict[str, str] = {
    "hidden": "DOTA_ABILITY_BEHAVIOR_HIDDEN",
    "passive": "DOTA_ABILITY_BEHAVIOR_PASSIVE",
    "no_target": "DOTA_ABILITY_BEHAVIOR_NO_TARGET",
    "unit_target": "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET",
    "point": "DOTA_ABILITY_BEHAVIOR_POINT",
    "aoe": "DOTA_ABILITY_BEHAVIOR_AOE",
    "channelled": "DOTA_ABILITY_BEHAVIOR_CHANNELLED",
    "toggle": "DOTA_ABILITY_BEHAVIOR_TOGGLE",
    "autocast": "DOTA_ABILITY_BEHAVIOR_AUTOCAST",
    "vector_targeting": "DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING",
}

SAVE_KIND_TO_CPP: dict[str, str] = {
    "invuln": "Invuln",
    "dispel_basic": "DispelBasic",
    "dispel_strong": "DispelStrong",
    "magic_immune": "MagicImmune",
    "magic_barrier": "MagicBarrier",
    "magic_resist": "MagicResist",
    "reflect_target": "ReflectTarget",
    "invis": "Invis",
    "damage_block": "DamageBlock",
    "damage_return": "DamageReturn",
    "physical_immune": "PhysicalImmune",
    "displacement_perp": "DisplacementPerp",
    "displacement_far": "DisplacementFar",
    "displacement_blink": "DisplacementBlink",
    "displacement_at_source": "DisplacementAtSource",
    "channel_break": "ChannelBreak",
    "phase": "Phase",
}

LINKENS_POPPER_PRIORITY: dict[str, int] = {
    "item_force_staff": 10,
    "item_hurricane_pike": 11,
    "item_cyclone": 12,
    "item_wind_waker": 13,
    "item_rod_of_atos": 14,
    "item_diffusal_blade": 15,
    "item_heavens_halberd": 16,
    "item_ethereal_blade": 17,
    "item_dagon": 18,
    "item_dagon_2": 19,
    "item_dagon_3": 20,
    "item_dagon_4": 21,
    "item_dagon_5": 22,
    "item_harpoon": 23,
    "item_orchid": 24,
    "item_bloodthorn": 25,
    "item_disperser": 26,
    "item_nullifier": 27,
    "item_abyssal_blade": 28,
    "item_sheepstick": 29,
    "item_phylactery": 30,
    "item_angels_demise": 31,
    "item_spirit_vessel": 32,
    "item_urn_of_shadows": 33,
}

LINKENS_POPPER_EXCLUDED: set[str] = {
    "item_tango",
    "item_tango_single",
    "item_bottle",
    "item_clarity",
    "item_flask",
    "item_enchanted_mango",
    "item_faerie_fire",
    "item_tpscroll",
    "item_courier",
    "item_moon_shard",
    "item_ultimate_scepter",
    "item_ultimate_scepter_2",
    "item_aegis",
    "item_branches",
    "item_ward_observer",
    "item_ward_sentry",
    "item_ward_dispenser",
    "item_bfury",
    "item_quelling_blade",
    "item_royal_jelly",
    "item_tome_of_aghanim",
}

# Offline canonical fallbacks so --regen stays reproducible even without external AppData dumps.
FALLBACK_ITEMS: dict[str, dict] = {
    "item_blink": {
        "id": 1,
        "cost": 2250,
        "active": True,
        "behavior": ["point", "root_disables"],
        "cooldown": 15,
        "cast_range": 1200,
    },
    "item_swift_blink": {
        "id": 603,
        "cost": 6800,
        "active": True,
        "behavior": ["point", "root_disables"],
        "cooldown": 15,
        "cast_range": 1200,
    },
    "item_arcane_blink": {
        "id": 604,
        "cost": 6800,
        "active": True,
        "behavior": ["point", "root_disables"],
        "cooldown": 9,
        "cast_range": 1400,
    },
    "item_overwhelming_blink": {
        "id": 600,
        "cost": 6800,
        "active": True,
        "behavior": ["point", "root_disables"],
        "cooldown": 15,
        "cast_range": 1200,
    },
    "item_force_staff": {
        "id": 102,
        "cost": 2200,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["both"],
        "cooldown": 19,
        "mana": 100,
        "cast_range": 550,
    },
    "item_hurricane_pike": {
        "id": 263,
        "cost": 4450,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["both"],
        "cooldown": 19,
        "mana": 100,
        "cast_range": 650,
    },
    "item_cyclone": {
        "id": 100,
        "cost": 2600,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy", "friendly"],
        "cooldown": 23,
        "mana": 175,
        "cast_range": 550,
    },
    "item_wind_waker": {
        "id": 610,
        "cost": 6825,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy", "friendly"],
        "cooldown": 19,
        "mana": 175,
        "cast_range": 550,
    },
    "item_sheepstick": {
        "id": 96,
        "cost": 5200,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 20,
        "mana": 250,
        "cast_range": 800,
    },
    "item_black_king_bar": {
        "id": 116,
        "cost": 4050,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 95,
        "mana": 50,
    },
    "item_lotus_orb": {
        "id": 226,
        "cost": 3850,
        "active": True,
        "behavior": ["unit_target"],
        "cooldown": 15,
        "mana": 75,
        "cast_range": 900,
    },
    "item_glimmer_cape": {
        "id": 254,
        "cost": 2150,
        "active": True,
        "behavior": ["unit_target"],
        "cooldown": 15,
        "mana": 90,
        "cast_range": 600,
    },
    "item_solar_crest": {
        "id": 229,
        "cost": 2575,
        "active": True,
        "behavior": ["unit_target"],
        "cooldown": 16,
        "mana": 100,
        "cast_range": 1000,
    },
    "item_pipe": {
        "id": 90,
        "cost": 3725,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 60,
        "mana": 100,
        "cast_range": 1200,
    },
    "item_crimson_guard": {
        "id": 242,
        "cost": 3725,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 40,
        "mana": 75,
        "cast_range": 1200,
    },
    "item_blade_mail": {
        "id": 127,
        "cost": 2400,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 25,
        "mana": 25,
    },
    "item_ghost": {
        "id": 37,
        "cost": 1500,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 22,
    },
    "item_satanic": {
        "id": 156,
        "cost": 5050,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 30,
    },
    "item_manta": {
        "id": 147,
        "cost": 4650,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 34,
        "mana": 125,
    },
    "item_disperser": {
        "id": 1097,
        "cost": 6100,
        "active": True,
        "behavior": ["unit_target", "aoe"],
        "target_team": ["both"],
        "cooldown": 15,
        "mana": 75,
        "cast_range": 600,
    },
    "item_diffusal_blade": {
        "id": 174,
        "cost": 2500,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 15,
        "mana": 25,
        "cast_range": 600,
    },
    "item_invis_sword": {
        "id": 152,
        "cost": 3000,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 24,
        "mana": 75,
    },
    "item_silver_edge": {
        "id": 249,
        "cost": 5700,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 20,
        "mana": 75,
    },
    "item_phase_boots": {
        "id": 50,
        "cost": 1500,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 8,
    },
    "item_aeon_disk": {
        "id": 256,
        "cost": 3000,
        "active": False,
        "behavior": ["passive"],
        "cooldown": 105,
    },
    "item_rod_of_atos": {
        "id": 206,
        "cost": 2250,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 18,
        "mana": 100,
        "cast_range": 1100,
    },
    "item_heavens_halberd": {
        "id": 210,
        "cost": 2700,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 18,
        "mana": 25,
        "cast_range": 600,
    },
    "item_ethereal_blade": {
        "id": 176,
        "cost": 5200,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["both"],
        "cooldown": 22,
        "mana": 100,
        "cast_range": 800,
    },
    "item_dagon": {
        "id": 104,
        "cost": 3050,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 27,
        "mana": 120,
        "cast_range": 640,
    },
    "item_dagon_5": {
        "id": 204,
        "cost": 7650,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 15,
        "mana": 200,
        "cast_range": 820,
    },
    "item_orchid": {
        "id": 98,
        "cost": 3275,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 18,
        "mana": 100,
        "cast_range": 900,
    },
    "item_bloodthorn": {
        "id": 250,
        "cost": 6400,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 15,
        "mana": 150,
        "cast_range": 900,
    },
    "item_nullifier": {
        "id": 225,
        "cost": 4375,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 10,
        "mana": 75,
        "cast_range": 900,
    },
    "item_abyssal_blade": {
        "id": 208,
        "cost": 6250,
        "active": True,
        "behavior": ["unit_target"],
        "target_team": ["enemy"],
        "cooldown": 35,
        "mana": 75,
        "cast_range": 150,
    },
    "item_bottle": {
        "id": 41,
        "cost": 675,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 0.5,
        "cast_range": 350,
    },
    "item_power_treads": {
        "id": 63,
        "cost": 1400,
        "active": True,
        "behavior": ["no_target"],
    },
    "item_arcane_boots": {
        "id": 180,
        "cost": 1500,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 55,
    },
    "item_soul_ring": {
        "id": 178,
        "cost": 805,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 25,
    },
    "item_sphere": {
        "id": 123,
        "cost": 4800,
        "active": True,
        "behavior": ["unit_target"],
        "cooldown": 14,
        "cast_range": 700,
    },
    "item_shivas_guard": {
        "id": 119,
        "cost": 4500,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 27,
        "mana": 75,
    },
    "item_gungir": {
        "id": 1466,
        "cost": 3150,
        "active": True,
        "behavior": ["point", "aoe"],
        "cooldown": 22,
        "mana": 125,
        "cast_range": 1100,
    },
    "item_tpscroll": {
        "id": 46,
        "cost": 100,
        "active": True,
        "behavior": ["point", "channelled", "root_disables"],
        "cooldown": 80,
        "mana": 75,
    },
    "item_boots": {"id": 29, "cost": 500, "active": False, "behavior": ["passive"]},
    "item_branches": {
        "id": 16,
        "cost": 55,
        "active": True,
        "behavior": ["point"],
        "cast_range": 400,
    },
    "item_magic_stick": {
        "id": 34,
        "cost": 200,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 13,
    },
    "item_magic_wand": {
        "id": 36,
        "cost": 460,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 13,
    },
    "item_mekansm": {
        "id": 79,
        "cost": 1775,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 50,
        "mana": 100,
    },
    "item_guardian_greaves": {
        "id": 231,
        "cost": 5050,
        "active": True,
        "behavior": ["no_target"],
        "cooldown": 45,
    },
    "item_quelling_blade": {
        "id": 11,
        "cost": 100,
        "active": True,
        "behavior": ["unit_target"],
        "cooldown": 4,
        "cast_range": 350,
    },
}

FALLBACK_SAVE_GEOMETRY: dict[str, dict] = {
    "item_force_staff": {"self_push": 600, "enemy_push": 600, "cast_range": 550},
    "item_hurricane_pike": {"self_push": 600, "enemy_push": 425, "cast_range": 650},
    "item_blink": {"range": 1200, "clamp": 960},
    "item_overwhelming_blink": {"range": 1200, "clamp": 960},
    "item_swift_blink": {"range": 1200, "clamp": 960},
    "item_arcane_blink": {"range": 1400, "clamp": 1120},
}

FALLBACK_SAVE_KINDS: dict[str, list[str]] = {
    "item_cyclone": ["invuln", "dispel_basic"],
    "item_wind_waker": ["invuln", "dispel_basic"],
    "item_aeon_disk": ["invuln", "dispel_strong"],
    "item_lotus_orb": ["reflect_target"],
    "item_glimmer_cape": ["invis", "magic_resist"],
    "item_solar_crest": ["invis", "magic_resist"],
    "item_black_king_bar": ["magic_immune", "dispel_basic"],
    "item_pipe": ["magic_barrier"],
    "item_crimson_guard": ["damage_block"],
    "item_blade_mail": ["damage_return"],
    "item_ghost": ["physical_immune"],
    "item_satanic": ["dispel_basic"],
    "item_manta": ["dispel_basic"],
    "item_disperser": ["dispel_strong"],
    "item_diffusal_blade": ["dispel_basic"],
    "item_invis_sword": ["invis"],
    "item_silver_edge": ["invis"],
    "item_hurricane_pike": ["displacement_far", "displacement_perp"],
    "item_force_staff": ["displacement_far", "displacement_perp"],
    "item_blink": ["displacement_blink"],
    "item_swift_blink": ["displacement_blink"],
    "item_arcane_blink": ["displacement_blink"],
    "item_overwhelming_blink": ["displacement_blink"],
    "item_phase_boots": ["phase"],
}

FALLBACK_TETHER_RANGES: dict[str, float] = {
    "modifier_bane_fiends_grip": 875.0,
    "modifier_pudge_dismember_pull": 200.0,
    "modifier_pudge_dismember": 200.0,
    "modifier_shadow_shaman_shackles": 800.0,
    "modifier_razor_static_link_debuff": 800.0,
    "modifier_lion_mana_drain": 1000.0,
    "modifier_witch_doctor_death_ward": 650.0,
    "modifier_pugna_life_drain": 1100.0,
}

FALLBACK_THREATS: dict[str, dict] = {
    "modifier_bane_nightmare": {
        "school": "magical",
        "damage_type": "none",
        "pierces_spell_immunity": False,
        "dispellable": "basic",
        "delivery": "spell",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "pre_cast",
        "severity": "survivable",
    },
    "modifier_bane_fiends_grip": {
        "school": "pure",
        "damage_type": "pure",
        "pierces_spell_immunity": True,
        "dispellable": "strong",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "severity": "lethal",
    },
    "modifier_pudge_dismember": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": True,
        "dispellable": "strong",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "severity": "lethal",
    },
    "modifier_pudge_dismember_pull": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": True,
        "dispellable": "strong",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "severity": "lethal",
    },
    "modifier_shadow_shaman_shackles": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "strong",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "severity": "lethal",
    },
    "modifier_axe_berserkers_call": {
        "school": "physical",
        "damage_type": "none",
        "pierces_spell_immunity": True,
        "dispellable": "none",
        "delivery": "attack",
        "primary_harm": "disable",
        "timing": "reactive",
        "forced_leash": True,
        "lotus_reflectable": False,
        "severity": "lethal",
        "add_kinds": ["dispel_strong"],
    },
    "modifier_legion_commander_duel": {
        "school": "physical",
        "damage_type": "none",
        "pierces_spell_immunity": True,
        "dispellable": "none",
        "delivery": "attack",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "reactive",
        "forced_leash": True,
        "lotus_reflectable": False,
        "severity": "lethal",
    },
    "modifier_lion_finger_of_death": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "spell",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "pre_cast",
        "severity": "lethal",
    },
    "modifier_lina_laguna_blade": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "spell",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "pre_cast",
        "severity": "lethal",
    },
    "modifier_sniper_assassinate": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "projectile_homing",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "at_impact",
        "severity": "lethal",
        "add_kinds": ["invuln", "invis"],
    },
    "modifier_necrolyte_reapers_scythe": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "spell",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "pre_cast",
        "severity": "lethal",
    },
    "modifier_skywrath_mage_mystic_flare": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "spell",
        "positional": True,
        "primary_harm": "damage",
        "timing": "post_apply",
        "zone_outlasts_cyclone": True,
        "severity": "lethal",
    },
    "modifier_enigma_black_hole": {
        "school": "pure",
        "damage_type": "pure",
        "pierces_spell_immunity": True,
        "dispellable": "none",
        "delivery": "channel",
        "positional": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "forced_leash": True,
        "severity": "lethal",
    },
    "modifier_razor_static_link_debuff": {
        "school": "physical",
        "damage_type": "none",
        "pierces_spell_immunity": True,
        "dispellable": "none",
        "delivery": "spell",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "post_apply",
        "lotus_reflectable": False,
        "severity": "survivable",
        "add_kinds": ["displacement_far"],
    },
    "modifier_pugna_life_drain": {
        "school": "magical",
        "damage_type": "magical",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "damage",
        "timing": "mid_channel",
        "severity": "survivable",
    },
    "modifier_lion_mana_drain": {
        "school": "magical",
        "damage_type": "none",
        "pierces_spell_immunity": False,
        "dispellable": "none",
        "delivery": "channel",
        "targeted": True,
        "primary_harm": "disable",
        "timing": "mid_channel",
        "severity": "survivable",
    },
    "modifier_witch_doctor_death_ward": {
        "school": "physical",
        "damage_type": "physical",
        "pierces_spell_immunity": True,
        "dispellable": "none",
        "delivery": "channel",
        "primary_harm": "damage",
        "timing": "mid_channel",
        "severity": "lethal",
    },
}

FALLBACK_HEROES: dict[str, dict] = {
    "npc_dota_hero_tinker": {
        "id": 34,
        "primary_attribute": "int",
        "attack_type": "ranged",
        "attack_range": 500,
        "move_speed": 290,
        "turn_rate": 0.6,
        "attack_point": 0.35,
        "attack_rate": 1.7,
        "projectile_speed": 900,
    },
    "npc_dota_hero_arc_warden": {
        "id": 113,
        "primary_attribute": "agi",
        "attack_type": "ranged",
        "attack_range": 625,
        "move_speed": 285,
        "turn_rate": 0.7,
        "attack_point": 0.3,
        "attack_rate": 1.7,
        "projectile_speed": 900,
    },
    "npc_dota_hero_axe": {
        "id": 2,
        "primary_attribute": "str",
        "attack_type": "melee",
        "attack_range": 150,
        "move_speed": 315,
        "turn_rate": 0.6,
        "attack_point": 0.4,
        "attack_rate": 1.7,
    },
    "npc_dota_hero_bane": {
        "id": 3,
        "primary_attribute": "all",
        "attack_type": "ranged",
        "attack_range": 400,
        "move_speed": 305,
        "turn_rate": 0.6,
        "attack_point": 0.3,
        "attack_rate": 1.7,
        "projectile_speed": 900,
    },
    "npc_dota_hero_crystal_maiden": {
        "id": 5,
        "primary_attribute": "int",
        "attack_type": "ranged",
        "attack_range": 600,
        "move_speed": 280,
        "turn_rate": 0.6,
        "attack_point": 0.45,
        "attack_rate": 1.7,
        "projectile_speed": 900,
    },
    "npc_dota_hero_dark_willow": {
        "id": 119,
        "primary_attribute": "int",
        "attack_type": "ranged",
        "attack_range": 475,
        "move_speed": 290,
        "turn_rate": 0.7,
        "attack_point": 0.3,
        "attack_rate": 1.5,
        "projectile_speed": 1200,
    },
    "npc_dota_hero_bristleback": {
        "id": 99,
        "primary_attribute": "str",
        "attack_type": "melee",
        "attack_range": 150,
        "move_speed": 295,
        "turn_rate": 0.9,
        "attack_point": 0.3,
        "attack_rate": 1.8,
    },
    "npc_dota_hero_lion": {
        "id": 26,
        "primary_attribute": "int",
        "attack_type": "ranged",
        "attack_range": 600,
        "move_speed": 290,
        "turn_rate": 0.6,
        "attack_point": 0.43,
        "attack_rate": 1.7,
        "projectile_speed": 900,
    },
    "npc_dota_hero_lina": {
        "id": 25,
        "primary_attribute": "int",
        "attack_type": "ranged",
        "attack_range": 670,
        "move_speed": 290,
        "turn_rate": 0.6,
        "attack_point": 0.65,
        "attack_rate": 1.6,
        "projectile_speed": 1000,
    },
    "npc_dota_hero_pudge": {
        "id": 14,
        "primary_attribute": "str",
        "attack_type": "melee",
        "attack_range": 175,
        "move_speed": 280,
        "turn_rate": 0.7,
        "attack_point": 0.5,
        "attack_rate": 1.7,
    },
}


@dataclass
class LuaGameDatabase:
    items: dict[str, dict] = field(default_factory=dict)
    save_geometry: dict[str, dict] = field(default_factory=dict)
    abilities: dict[str, dict] = field(default_factory=dict)
    heroes: dict[str, dict] = field(default_factory=dict)
    save_kinds: dict[str, list[str]] = field(default_factory=dict)
    threat_profiles: dict[str, dict] = field(default_factory=dict)
    tether_ranges: dict[str, float] = field(default_factory=dict)
    threats_on_self: dict[str, dict] = field(default_factory=dict)


def resolve_lua_lib_dir(repo_root: Path, explicit: Path | None = None) -> Path | None:
    if explicit and explicit.exists():
        return explicit
    env_dir = os.environ.get("FENTANYL_LUA_LIB_DIR")
    if env_dir:
        p = Path(env_dir)
        if p.exists():
            return p
    local = repo_root / "third_party" / "lua-lib"
    if local.exists():
        return local
    for c in DEFAULT_UMBRELLA_LIB_CANDIDATES:
        if c.exists():
            return c
    return None


def _extract_lua_table(text: str, var_name: str) -> str | None:
    m = re.search(re.escape(var_name) + r"\s*=\s*\{", text)
    if not m:
        return None
    i = m.end() - 1
    n = len(text)
    depth = 0
    in_str: str | None = None
    while i < n:
        c = text[i]
        if in_str:
            if c == "\\" and i + 1 < n:
                i += 2
                continue
            if c == in_str:
                in_str = None
        else:
            if c == "-" and i + 1 < n and text[i + 1] == "-":
                if text[i + 2 : i + 4] == "[[":
                    end = text.find("]]", i + 4)
                    i = n if end == -1 else end + 2
                    continue
                nl = text.find("\n", i)
                i = n if nl == -1 else nl + 1
                continue
            if c in ('"', "'"):
                in_str = c
            elif c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    return text[m.end() - 1 : i + 1]
        i += 1
    return None


def _parse_lua_table_src(src: str | None):
    if not src:
        return {}
    n = len(src)
    pos = 0

    def skip_ws() -> None:
        nonlocal pos
        while pos < n:
            c = src[pos]
            if c in " \t\r\n,;":
                pos += 1
            elif c == "-" and pos + 1 < n and src[pos + 1] == "-":
                if src[pos + 2 : pos + 4] == "[[":
                    end = src.find("]]", pos + 4)
                    pos = n if end == -1 else end + 2
                else:
                    nl = src.find("\n", pos)
                    pos = n if nl == -1 else nl + 1
            else:
                break

    def parse_str() -> str:
        nonlocal pos
        q = src[pos]
        pos += 1
        out: list[str] = []
        while pos < n:
            c = src[pos]
            if c == "\\" and pos + 1 < n:
                out.append(src[pos + 1])
                pos += 2
            elif c == q:
                pos += 1
                break
            else:
                out.append(c)
                pos += 1
        return "".join(out)

    def parse_val():
        nonlocal pos
        skip_ws()
        if pos >= n:
            return None
        c = src[pos]
        if c == "{":
            pos += 1
            d: dict = {}
            arr: list = []
            while pos < n:
                skip_ws()
                if pos < n and src[pos] == "}":
                    pos += 1
                    break
                if pos < n and src[pos] == "[":
                    pos += 1
                    skip_ws()
                    k = parse_val()
                    skip_ws()
                    if pos < n and src[pos] == "]":
                        pos += 1
                    skip_ws()
                    if pos < n and src[pos] == "=":
                        pos += 1
                    v = parse_val()
                    d[k] = v
                else:
                    m_id = re.match(r"([A-Za-z_][A-Za-z0-9_]*)\s*=", src[pos:])
                    if m_id:
                        k = m_id.group(1)
                        pos += m_id.end()
                        d[k] = parse_val()
                    else:
                        arr.append(parse_val())
            if d:
                if arr:
                    d["_array"] = arr
                return d
            return arr
        if c in ('"', "'"):
            return parse_str()
        m_num = re.match(r"-?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?", src[pos:])
        if m_num:
            pos += m_num.end()
            s = m_num.group(0)
            return float(s) if ("." in s or "e" in s or "E" in s) else int(s)
        m_tok = re.match(r"[A-Za-z_][A-Za-z0-9_.]*", src[pos:])
        if m_tok:
            pos += m_tok.end()
            t = m_tok.group(0)
            if t == "true":
                return True
            if t == "false":
                return False
            if t == "nil":
                return None
            return t
        pos += 1
        return None

    res = parse_val()
    return res if isinstance(res, dict) else {}


def parse_lua_game_dumps(lua_lib_dir: Path | None) -> LuaGameDatabase:
    db = LuaGameDatabase(
        items={k: dict(v) for k, v in FALLBACK_ITEMS.items()},
        save_geometry={k: dict(v) for k, v in FALLBACK_SAVE_GEOMETRY.items()},
        save_kinds={k: list(v) for k, v in FALLBACK_SAVE_KINDS.items()},
        threat_profiles={k: dict(v) for k, v in FALLBACK_THREATS.items()},
        tether_ranges=dict(FALLBACK_TETHER_RANGES),
        heroes={k: dict(v) for k, v in FALLBACK_HEROES.items()},
    )
    if not lua_lib_dir or not lua_lib_dir.exists():
        return db

    def load_tbl(fname: str, var_name: str) -> dict:
        p = lua_lib_dir / fname
        if not p.exists():
            return {}
        txt = p.read_text(encoding="utf-8", errors="ignore")
        tbl = _parse_lua_table_src(_extract_lua_table(txt, var_name))
        return tbl if isinstance(tbl, dict) else {}

    for k, v in load_tbl("item_data.lua", "ItemData.ITEMS").items():
        if isinstance(k, str) and isinstance(v, dict):
            db.items[k] = v
    for k, v in load_tbl("item_data.lua", "ItemData.SAVE_GEOMETRY").items():
        if isinstance(k, str) and isinstance(v, dict):
            db.save_geometry[k] = v
    for k, v in load_tbl("ability_data.lua", "AbilityData.ABILITIES").items():
        if isinstance(k, str) and isinstance(v, dict):
            db.abilities[k] = v
    for k, v in load_tbl("hero_data.lua", "HeroData.HEROES").items():
        if isinstance(k, str) and isinstance(v, dict):
            db.heroes[k] = v

    tp_file = lua_lib_dir / "threat_data.lua"
    if tp_file.exists():
        ttxt = tp_file.read_text(encoding="utf-8", errors="ignore")
        for var, dst in (
            ("ThreatData.SAVE_KIND", db.save_kinds),
            ("ThreatData.THREAT_PROFILE", db.threat_profiles),
            ("ThreatData.THREATS_ON_SELF", db.threats_on_self),
        ):
            parsed = _parse_lua_table_src(_extract_lua_table(ttxt, var))
            if isinstance(parsed, dict):
                for k, v in parsed.items():
                    if isinstance(k, str):
                        dst[k] = v
        tether = _parse_lua_table_src(
            _extract_lua_table(ttxt, "ThreatData.THREAT_TETHER_RANGE")
        )
        if isinstance(tether, dict):
            for k, v in tether.items():
                if isinstance(k, str) and isinstance(v, (int, float)):
                    db.tether_ranges[k] = float(v)
    return db


def derive_threat_counters(p: dict) -> list[str]:
    order: list[str] = []
    present: set[str] = set()

    def add(kind: str) -> None:
        if kind not in present:
            present.add(kind)
            order.append(kind)

    def drop(kind: str) -> None:
        if kind in present:
            present.remove(kind)
            order[:] = [x for x in order if x != kind]

    pierces_full = p.get("pierces_spell_immunity") is True
    delivery = p.get("delivery", "")
    school = p.get("school", "")
    dmg_type = p.get("damage_type", "none")
    primary_harm = p.get("primary_harm", "")
    timing = p.get("timing", "")
    positional = bool(p.get("positional", False))
    targeted = bool(p.get("targeted", False))
    forced_leash = bool(p.get("forced_leash", False))
    severity = p.get("severity", "")
    dispellable = p.get("dispellable", "none")

    spell_set = {
        "spell",
        "channel",
        "projectile_line",
        "projectile_homing",
        "homing_charge",
        "leap",
        "line_charge",
    }
    latched = delivery in ("projectile_homing", "homing_charge")
    zone_outlasts = positional and bool(p.get("zone_outlasts_cyclone", False))
    if timing == "pre_cast" or (timing == "at_impact" and not latched):
        if not zone_outlasts and not forced_leash:
            add("invuln")

    if school == "magical" and delivery in spell_set:
        if not pierces_full and timing != "mid_channel":
            add("magic_immune")
    if dmg_type == "magical" and primary_harm == "damage":
        add("magic_barrier")
        if severity == "survivable":
            add("magic_resist")

    if school == "physical" and delivery == "attack":
        add("physical_immune")
        add("damage_block")
        if not forced_leash and not p.get("already_locked_channel"):
            add("invis")
        if not forced_leash and not p.get("debuff_sticks_to_self"):
            add("displacement_far")
            add("displacement_perp")

    debuff_present = timing in ("mid_channel", "reactive", "post_apply")
    dispel_ok = (
        dispellable not in ("none", None, "")
        and debuff_present
        and primary_harm != "displacement"
        and not p.get("enemy_self_buff")
        and not p.get("attack_enabler")
    )
    if dispel_ok:
        if dispellable == "basic":
            add("dispel_basic")
            add("dispel_strong")
        elif dispellable == "strong":
            add("dispel_strong")

    if (
        targeted
        and p.get("lotus_reflectable", True) is not False
        and delivery == "spell"
        and school in ("magical", "pure")
        and primary_harm in ("damage", "disable")
        and timing == "pre_cast"
    ):
        add("reflect_target")

    if delivery in ("projectile_line", "line_charge"):
        add("displacement_perp")
        add("displacement_far")
        add("displacement_blink")
    elif delivery == "projectile_homing":
        add("displacement_blink")
    elif delivery == "homing_charge":
        add("displacement_at_source")
        add("displacement_perp")
    elif delivery == "leap":
        if not forced_leash:
            add("invuln")
        add("displacement_perp")
        add("displacement_blink")

    if delivery == "channel":
        add("channel_break")
        add("displacement_at_source")
        if not positional:
            add("displacement_far")
            add("displacement_perp")
            add("displacement_blink")

    if delivery in ("spell", "channel") and not targeted and positional:
        add("displacement_perp")
        add("displacement_far")
        if not p.get("blocks_forced_movement"):
            add("displacement_blink")
        else:
            add("displacement_perp")

    for k in p.get("drop_kinds") or []:
        if isinstance(k, str):
            drop(k)
    for k in p.get("add_kinds") or []:
        if isinstance(k, str):
            add(k)
    return order


def augment_discovery_from_lua(disc: DiscoveryResult, lua_db: LuaGameDatabase) -> None:
    def unique_ident(cand: str, used_low: set[str], prefix: str) -> str:
        ident = sanitize_ident(cand) or prefix
        if ident.lower() not in used_low:
            used_low.add(ident.lower())
            return ident
        n = 2
        while f"{ident}_{n}".lower() in used_low:
            n += 1
        out = f"{ident}_{n}"
        used_low.add(out.lower())
        return out

    # Items
    known_item_hashes = {fnv1a_32(x[2]) for x in CANONICAL_ITEMS} | {
        fnv1a_32(x[1]) for x in disc.extra_items
    }
    used_item_low = {x[1].lower() for x in CANONICAL_ITEMS} | {
        sanitize_ident(x[0]).lower() for x in disc.extra_items
    }
    for iname, spec in sorted(lua_db.items.items()):
        if not iname.startswith("item_"):
            continue
        beh_list = spec.get("behavior") or []
        if isinstance(beh_list, list):
            flags = {
                LUA_BEHAVIOR_TO_DOTA_FLAG[b]
                for b in beh_list
                if isinstance(b, str) and b in LUA_BEHAVIOR_TO_DOTA_FLAG
            }
            if flags:
                short = re.sub(r"[^a-z0-9]", "", iname[len("item_") :].lower())
                for k in (iname.lower(), short):
                    disc.item_behaviors.setdefault(k, set()).update(flags)
        h = fnv1a_32(iname)
        if h in known_item_hashes:
            continue
        known_item_hashes.add(h)
        raw = iname[len("item_") :]
        cls = unique_ident(
            to_pascal(raw), used_item_low, "Item_" + re.sub(r"[^A-Za-z0-9]", "_", raw)
        )
        disc.extra_items.append((cls, iname))

    # Heroes
    known_hero_hashes = {fnv1a_32(x[2]) for x in CANONICAL_HEROES} | {
        fnv1a_32(x[1]) for x in disc.extra_heroes
    }
    used_hero_low = {x[1].lower() for x in CANONICAL_HEROES} | {
        sanitize_ident(x[0]).lower() for x in disc.extra_heroes
    }
    for hname in sorted(lua_db.heroes):
        if not hname.startswith("npc_dota_hero_"):
            continue
        h = fnv1a_32(hname)
        if h in known_hero_hashes:
            continue
        known_hero_hashes.add(h)
        raw = hname[len("npc_dota_hero_") :]
        cls = unique_ident(to_pascal(raw), used_hero_low, "Hero_" + raw)
        disc.extra_heroes.append((cls, hname))

    # Abilities
    known_ab_hashes = {fnv1a_32(x[1]) for x in CANONICAL_ABILITIES} | {
        fnv1a_32(x[1]) for x in disc.extra_abilities
    }
    used_ab_enum_low = {x[0].lower() for x in CANONICAL_ABILITIES} | {
        sanitize_ident(x[0]).lower() for x in disc.extra_abilities
    }
    used_ab_cls_low = {m.cpp_cls.lower() for m in disc.ability_map.values()} | set(
        CANONICAL_ABILITY_CLASS_MAP.keys()
    )
    for aname, spec in sorted(lua_db.abilities.items()):
        beh_list = spec.get("behavior") or []
        flags = (
            {
                LUA_BEHAVIOR_TO_DOTA_FLAG[b]
                for b in beh_list
                if isinstance(b, str) and b in LUA_BEHAVIOR_TO_DOTA_FLAG
            }
            if isinstance(beh_list, list)
            else set()
        )
        k_low = aname.lower()
        if (
            k_low in disc.ability_map
            and not disc.ability_map[k_low].behavior_flags
            and flags
        ):
            meta = disc.ability_map[k_low]
            meta.behavior_flags = set(flags)
            meta.base_cls = classify_ability_base(flags, is_item=False)
        h = fnv1a_32(aname)
        if h in known_ab_hashes:
            continue
        known_ab_hashes.add(h)
        enum_ident = unique_ident(to_pascal(aname), used_ab_enum_low, "Ab_" + aname)
        disc.extra_abilities.append((enum_ident, aname))
        if k_low not in disc.ability_map and aname not in (
            "generic_hidden",
            "ability_base",
        ):
            cpp_cls = unique_ident(enum_ident, used_ab_cls_low, enum_ident + "_Cls")
            disc.ability_map[k_low] = AbilityMeta(
                cpp_cls=cpp_cls,
                enum_ident=enum_ident,
                raw_name=aname,
                behavior_flags=flags,
                base_cls=classify_ability_base(flags, is_item=False),
            )

    # Threat & tether modifiers into BuffId (+ empty struct in buffs.gen.hpp if needed)
    known_buff_hashes = {fnv1a_32(x[2]) for x in CANONICAL_BUFFS} | {
        fnv1a_32(x[1]) for x in disc.extra_buffs
    }
    used_buff_enum_low = {x[1].lower() for x in CANONICAL_BUFFS} | {
        sanitize_ident(x[0]).lower() for x in disc.extra_buffs
    }
    used_buff_cls_low = {x[0].lower() for x in disc.all_buff_structs} | {
        x[0].lower() for x in CANONICAL_BUFFS
    }
    all_mod_names = sorted(
        set(lua_db.threat_profiles.keys())
        | set(lua_db.tether_ranges.keys())
        | set(lua_db.threats_on_self.keys())
    )
    for mname in all_mod_names:
        if not mname.startswith("modifier_"):
            continue
        h = fnv1a_32(mname)
        if h in known_buff_hashes:
            continue
        known_buff_hashes.add(h)
        enum_ident = unique_ident(
            "Modifier_" + to_pascal(mname[len("modifier_") :]),
            used_buff_enum_low,
            "Modifier_Custom",
        )
        disc.extra_buffs.append((enum_ident, mname))
        if enum_ident.lower() not in used_buff_cls_low:
            used_buff_cls_low.add(enum_ident.lower())
            disc.all_buff_structs.append((enum_ident, enum_ident, []))


def _read_emitted_enum_hash_map(domain_hpp: Path, enum_name: str) -> dict[int, str]:
    txt = domain_hpp.read_text(encoding="utf-8")
    m = re.search(
        rf"enum class {re.escape(enum_name)}\s*:\s*uint32_t\s*\{{(.*?)\}};", txt, re.S
    )
    if not m:
        return {}
    out: dict[int, str] = {}
    for em, hx in re.findall(
        r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9A-Fa-f]{8})u", m.group(1), re.M
    ):
        val = int(hx, 16)
        if val not in out:
            out[val] = em
    return out


def _schema_struct_tier(p: Path) -> int:
    mod = p.parent.parent.name.lower()
    if mod == "client":
        return 0 if p.stem in CORE_SCHEMA_STRUCT_STEMS else 1
    if mod == "server":
        return 2
    return 3


def _cpp_scalar_norm(cpp_ty: str) -> str:
    """Normalize a scalar C++ type for comparison with dump comment types."""
    return re.sub(r"\d+$", "", cpp_ty.lower().removesuffix("_t"))


def _looks_like_enum_alias(comment: str, cpp_ty: str) -> bool:
    """True when a FIELD comment names a type alias that is not the scalar itself.

    Engine convention is a _t-suffixed alias (DOTATeam_t, HeroID_t, ...);
    scalar spellings (int32, float32, Vector, CUtlString, ...) return False.
    """
    if not re.fullmatch(r"[A-Za-z_]\w*(?:::\w+)?", comment):
        return False
    if _cpp_scalar_norm(comment) == _cpp_scalar_norm(cpp_ty):
        return False
    return comment.endswith(("_t", "_T"))


# Engine type aliases whose `_t` suffix looks enum-ish but which are plain
# scalar typedefs in the dumps (verified against every FIELD that names them:
# the observed wire type is listed here and mismatch keeps the field
# unlinked, never silently re-typed). Binding them as engine enums would be
# wrong; they get FieldAliasTrait<Id> identity instead so the alias survives
# compile-time checks without pretending to be an enum.
SCHEMA_SCALAR_ALIAS_TYPES: dict[str, str] = {
    "GameTime_t": "float",  # engine time in seconds (float)
    "GameTick_t": "int32_t",  # tick counter
    "HeroID_t": "int32_t",  # hero id, not a dump enum
    "AttachmentHandle_t": "uint8_t",  # attachment index handle
    "WorldGroupId_t": "int32_t",  # world group id
    "ModelConfigHandle_t": "uint16_t",  # model config handle
    "PulseDocNodeID_t": "int32_t",  # pulse graph node id
    "PulseRuntimeChunkIndex_t": "int32_t",  # pulse runtime chunk index
    # Opaque pointer aliases: FIELD_PTR targets, stored as uintptr_t.
    "DOTALevelingAbilityBonus_t": "uintptr_t",
    "DOTASpecialAbilityBonus_t": "uintptr_t",
    "DOTASpecialAbility_t": "uintptr_t",
    "DebugSnapshotBaseStructuredData_t": "uintptr_t",
}


def _bind_scalar_alias(comment: str | None, cpp_ty: str) -> int | None:
    """FNV-1a of a curated scalar alias named by the FIELD comment, else None.

    Returns None when the comment is unknown or its annotated wire type drifts
    from the observed field type (drift is counted by the caller).
    """
    if not comment:
        return None
    want = SCHEMA_SCALAR_ALIAS_TYPES.get(comment)
    if want is None or want != cpp_ty:
        return None
    return fnv1a_32(comment)


def _bind_field_enum(comment: str | None, cpp_ty: str) -> str | None:
    """Map a FIELD trailing-comment type to a dota::schema_enum FQN.

    Only 32-bit scalar fields bind (generated schema enums normalize to
    uint32_t/int32_t); other widths never bind. Returns None when the dump
    names no known schema enum.
    """
    if not comment or not _looks_like_enum_alias(comment, cpp_ty):
        return None
    for variant in _schema_enum_norm_variants(comment):
        hit = SCHEMA_ENUM_INDEX.get(variant)
        if hit is not None:
            return hit[0]
    return None


def write_schema_fields_header(
    out_dir: Path, repo_root: Path, dump_dir: Path | None
) -> int:
    roots: list[Path] = []
    if dump_dir:
        cand = (
            (dump_dir / "internal-sdk")
            if (dump_dir / "internal-sdk").exists()
            else dump_dir
        )
        if cand.exists():
            roots.append(cand)
    tp = repo_root / "third_party" / "internal-sdk"
    if tp.exists() and tp not in roots:
        roots.append(tp)

    field_candidates: dict[str, dict[tuple[int, str], int]] = {}
    first_seen_order: dict[str, dict[str, int]] = {}
    # Trailing-comment engine types per field (e.g. DOTATeam_t on an
    # int32_t FIELD): name -> {comment -> count}. Drives enum binding.
    field_comment_hints: dict[str, Counter] = {}
    # Dump-declared scalar widths per (field, chosen SDK type), from the
    # trailing ` (N)` of the FIELD comment. Pins FieldTrait at compile time.
    field_dump_sizes: dict[tuple[str, str], Counter] = {}
    # Opaque BLOB fields without a scalar mapping: name -> {size -> count}.
    blob_size_by_name: dict[str, dict[int, int]] = {}
    # Dump-annotated type per BLOB name (e.g. CUtlVector< ... >), used to
    # classify overlays as vector/string/KV instead of raw bytes only.
    blob_comment_by_name: dict[str, Counter] = {}
    # Fixed inline arrays: name -> {(tier, element, count, dump bytes): count}.
    field_array_candidates: dict[str, dict[tuple[int, str, int, int], int]] = {}
    field_array_first_seen: dict[str, int] = {}
    order_seq = 0
    array_seq = 0

    for root in roots:
        struct_files = sorted(
            root.glob("*/structs/*.hpp"), key=lambda x: (_schema_struct_tier(x), str(x))
        )
        # Root-level headers (client/*.hpp, server/*.hpp) carry server-only
        # fields (e.g. C_DOTA_BaseNPC::m_hAttackTarget, m_CurrentQueuedOrder)
        # absent from structs/. Tiered below structs, so same-name conflicts
        # keep resolving to the structs copy; only genuinely new names are
        # added. Additive by construction.
        root_files = sorted(
            [p for sub in ("client", "server") for p in (root / sub).glob("*.hpp")],
            key=lambda x: (_schema_struct_tier(x), str(x)),
        )
        for p in struct_files + root_files:
            tier = _schema_struct_tier(p)
            txt = p.read_text(encoding="utf-8", errors="ignore")

            def _record_field(
                fname: str,
                cpp_ty: str,
                comment: str | None = None,
                dump_size: int | None = None,
            ) -> None:
                nonlocal order_seq
                counts = field_candidates.setdefault(fname, {})
                counts[(tier, cpp_ty)] = counts.get((tier, cpp_ty), 0) + 1
                seen_map = first_seen_order.setdefault(fname, {})
                if cpp_ty not in seen_map:
                    seen_map[cpp_ty] = order_seq
                    order_seq += 1
                if comment:
                    field_comment_hints.setdefault(fname, Counter())[comment] += 1
                if dump_size is not None:
                    field_dump_sizes.setdefault((fname, cpp_ty), Counter())[
                        dump_size
                    ] += 1

            # Fixed CHandle[N] arrays are dumped as a scalar FIELD plus an
            # array-shaped comment (`FIELD(m_hControlPointEnts, CHandle);
            # // CHandle< CBaseEntity >[64] (256)`). Register them as
            # 4-byte-stride handle arrays and keep them out of the scalar
            # registry: an 8-byte Handle read would truncate the wire value.
            handle_array_names: set[str] = set()
            for m in re.finditer(
                r"\bFIELD\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*CHandle\s*\)\s*;"
                r"[ \t]*(?://[ \t]*([^\n]*))?",
                txt,
            ):
                fname = m.group(1)
                shape = _comment_array_shape(m.group(2))
                if shape is None:
                    continue
                count, dump_bytes = shape
                wire = FIELD_ARRAY_WIRE_SIZES["Handle"]
                if count * wire != dump_bytes:
                    raise SystemExit(
                        f"{p.name}: CHandle array {fname} declares {count} "
                        f"elements x {wire} bytes but a {dump_bytes}-byte field"
                    )
                handle_array_names.add(fname)
                counts = field_array_candidates.setdefault(fname, {})
                key = (tier, "Handle", count, dump_bytes)
                counts[key] = counts.get(key, 0) + 1
                if fname not in field_array_first_seen:
                    field_array_first_seen[fname] = array_seq
                    array_seq += 1

            for m in re.finditer(
                r"\bFIELD(?:_PTR)?\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*([^)]+?)\s*\)\s*;"
                r"[ \t]*(?://[ \t]*([^\n]*))?",
                txt,
            ):
                raw_ty = m.group(2).strip()
                cpp_ty = SCHEMA_FIELD_CPP_TYPES.get(raw_ty)
                if not cpp_ty:
                    CODEGEN_STATS[f"skip_registry_unknown_type:{raw_ty}"] += 1
                    continue
                if m.group(1) in handle_array_names:
                    CODEGEN_STATS["field_handle_array"] += 1
                    continue
                comment = (m.group(3) or "").strip()
                head = _comment_head(comment) if comment else None
                _record_field(m.group(1), cpp_ty, head or None, _comment_size(comment))

            # Opaque fixed-size fields (newer dumps) must also reach the typed
            # registry, otherwise generated getters would emit a bare FNV
            # literal with no compile-time verification.
            for m in re.finditer(
                r"\bFIELD_BLOB\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(\d+)\s*\)"
                r"\s*;\s*(?://\s*(.*))?$",
                txt,
                re.M,
            ):
                if m.group(3):
                    blob_comment_by_name.setdefault(m.group(1), Counter())[
                        m.group(3).strip()
                    ] += 1
                cpp_ty = BLOB_CPP_TYPE_BY_SIZE.get(int(m.group(2)))
                if not cpp_ty:
                    CODEGEN_STATS[f"skip_registry_blob_size:{m.group(2)}"] += 1
                    blob_sizes = blob_size_by_name.setdefault(m.group(1), {})
                    blob_sizes[int(m.group(2))] = blob_sizes.get(int(m.group(2)), 0) + 1
                    continue
                _record_field(m.group(1), cpp_ty, None, int(m.group(2)))

            # Fixed inline arrays: typed as their own registry so indexed and
            # span reads never collide with scalar Field<Id>() accessors.
            for m in re.finditer(
                r"\bFIELD_ARRAY\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*([^,]+?)\s*,"
                r"\s*(\d+)\s*\)\s*;\s*(?://\s*(.*))?$",
                txt,
                re.M,
            ):
                fname = m.group(1)
                raw_elem = m.group(2).strip()
                count = int(m.group(3))
                elem = FIELD_ARRAY_ELEMENT_TYPES.get(raw_elem)
                if elem is None or count <= 0:
                    CODEGEN_STATS[f"skip_registry_field_array_elem:{raw_elem}"] += 1
                    continue
                wire = FIELD_ARRAY_WIRE_SIZES[elem]
                dump_bytes = _comment_size(m.group(4))
                if dump_bytes is None:
                    CODEGEN_STATS["field_array_size_unknown"] += 1
                    dump_bytes = count * wire
                elif dump_bytes != count * wire:
                    raise SystemExit(
                        f"{p.name}: FIELD_ARRAY {fname} declares {count} x "
                        f"{elem} ({wire} bytes) but a {dump_bytes}-byte field"
                    )
                key = (tier, elem, count, dump_bytes)
                counts = field_array_candidates.setdefault(fname, {})
                counts[key] = counts.get(key, 0) + 1
                if fname not in field_array_first_seen:
                    field_array_first_seen[fname] = array_seq
                    array_seq += 1

    array_resolved: list[tuple[str, str, int, int, int]] = []
    used_array_names: set[str] = set()
    for fname in sorted(field_array_candidates):
        counts = field_array_candidates[fname]
        min_tier = min(t for (t, _, _, _) in counts)
        choices = [
            (cnt, -field_array_first_seen[fname], elem, count, dump_bytes)
            for (t, elem, count, dump_bytes), cnt in counts.items()
            if t == min_tier
        ]
        choices.sort(reverse=True)
        _, _, elem, count, dump_bytes = choices[0]
        base = schema_field_ident(fname)
        ident = base
        suffix = 2
        while ident in used_array_names:
            ident = f"{base}_{suffix}"
            suffix += 1
        used_array_names.add(ident)
        array_resolved.append((ident, elem, count, fnv1a_32(fname), dump_bytes))

    resolved: list[tuple[str, int, str, str, str | None]] = []
    alias_bound: list[tuple[str, int, str]] = []  # (ident, alias hash, alias name)
    # ident -> (dump-declared width, assertable). Widths that disagree with
    # sizeof(ValueType) are still documented on the trait but never asserted:
    # they are dump/alias drift (e.g. a *_t alias declared uint16_t with a
    # 4-byte field) and must stay visible in the codegen stats instead of
    # breaking the build.
    dump_size_by_ident: dict[str, tuple[int, bool]] = {}
    used_enum_names: set[str] = set()
    for fname in sorted(field_candidates):
        counts = field_candidates[fname]
        min_tier = min(t for (t, _) in counts)
        tier_choices = [
            (cnt, -first_seen_order[fname][ty], ty)
            for (t, ty), cnt in counts.items()
            if t == min_tier
        ]
        tier_choices.sort(reverse=True)
        chosen_ty = tier_choices[0][2]
        enum_ident = schema_field_ident(fname)
        if enum_ident in used_enum_names:
            continue
        used_enum_names.add(enum_ident)
        comment = None
        if hints := field_comment_hints.get(fname):
            comment = hints.most_common(1)[0][0]
        fqn = _bind_field_enum(comment, chosen_ty)
        alias_hash = None
        if fqn is not None:
            CODEGEN_STATS["field_enum_linked"] += 1
        elif (alias_hash := _bind_scalar_alias(comment, chosen_ty)) is not None:
            CODEGEN_STATS["field_scalar_alias_linked"] += 1
            alias_bound.append((enum_ident, alias_hash, comment))
        elif comment is not None and _looks_like_enum_alias(comment, chosen_ty):
            if comment in SCHEMA_SCALAR_ALIAS_TYPES:
                # Curated alias, but the dump changed its wire width: loud.
                CODEGEN_STATS[f"field_alias_type_mismatch:{comment}"] += 1
            CODEGEN_STATS["field_enum_unlinked"] += 1
        resolved.append((enum_ident, fnv1a_32(fname), chosen_ty, fname, fqn))
        sizes = field_dump_sizes.get((fname, chosen_ty))
        if not sizes:
            CODEGEN_STATS["field_dump_size_unknown"] += 1
            continue
        dump_size = sizes.most_common(1)[0][0]
        if len(sizes) > 1:
            # Same field name dumped with two widths: pin nothing, stay loud.
            CODEGEN_STATS[f"field_dump_size_ambiguous:{chosen_ty}"] += 1
            dump_size_by_ident[enum_ident] = (dump_size, False)
        elif chosen_ty == "Handle":
            if dump_size == FIELD_ARRAY_WIRE_SIZES["Handle"]:
                dump_size_by_ident[enum_ident] = (dump_size, True)
            else:
                CODEGEN_STATS["field_dump_width_mismatch:Handle"] += 1
                dump_size_by_ident[enum_ident] = (dump_size, False)
        elif dump_size == _CANONICAL_CPP_SIZES[chosen_ty]:
            dump_size_by_ident[enum_ident] = (dump_size, True)
        else:
            CODEGEN_STATS[f"field_dump_width_mismatch:{chosen_ty}"] += 1
            dump_size_by_ident[enum_ident] = (dump_size, False)

    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — typed Source 2 schema field registry",
        "// FieldTrait primary lives in dota/field_traits.hpp; Raw/kIsEnum bind",
        "// enum-typed fields to dota::schema_enum::* (see field_traits.hpp).",
        "",
        '#include "dota/field_traits.hpp"',
        '#include "dota/types.hpp"',
        "#include <cstdint>",
        "",
        "namespace dota::schema {",
        "",
        "enum class FieldId : uint32_t {",
    ]
    for ident, hval, _, _, _ in resolved:
        lines.append(f"    {ident} = 0x{hval:08X}u,")
    lines.extend(
        [
            "};",
            "",
        ]
    )

    # Forward declarations of enum-bound value types. Complete definitions
    # live in dota/generated/schema_enums.gen.hpp (opt-in include): enough
    # for `using Raw` aliases below, while ReadEnum<Id>() callers include
    # the umbrella for the complete type.
    fwd_by_mod: dict[str, list[tuple[str, str]]] = {}
    for _, _, _, _, fqn in resolved:
        if fqn is None:
            continue
        mod, name = fqn.split("::")[2], fqn.rsplit("::", 1)[-1]
        width = SCHEMA_ENUM_WIDTHS.get(fqn, "uint32_t")
        bucket = fwd_by_mod.setdefault(mod, [])
        if (name, width) not in bucket:
            bucket.append((name, width))
    if fwd_by_mod:
        lines.append("} // namespace dota::schema")
        lines.append("")
        lines.append("// Enum-bound Raw types (forward-declared; see above).")
        for mod in sorted(fwd_by_mod):
            lines.append(f"namespace dota::schema_enum::{mod} {{")
            for name, width in sorted(fwd_by_mod[mod]):
                lines.append(f"enum class {name} : {width};")
            lines.append(f"}} // namespace dota::schema_enum::{mod}")
        lines.append("")
        lines.append("namespace dota::schema {")
        lines.append("")
    for ident, hval, cpp_ty, _, fqn in resolved:
        if fqn is not None:
            raw_ty, is_enum = fqn, "true"
        else:
            raw_ty, is_enum = cpp_ty, "false"
        dump = dump_size_by_ident.get(ident)
        dump_field = (
            f" static constexpr uint32_t kDumpSize = {dump[0]};" if dump else ""
        )
        # Dump-width pin. Emitted inside the trait body (one line per field) so
        # the FieldId registry stays within the header-structure budget, and
        # only where the wire width can actually differ from the SDK type:
        # Handle is 4 bytes on the wire but 8 in the SDK. Every other type is
        # dump-derived and its width drift is reported by the
        # field_dump_width_mismatch counters (MSVC runs out of heap if 14k
        # extra in-class static_asserts are emitted in this header).
        check = ""
        note = ""
        if dump and dump[1] and cpp_ty == "Handle":
            check = (
                " static_assert(kDumpSize == sizeof(CHandle),"
                ' "Handle field wire size drifted from the 4-byte CHandle");'
            )
        elif dump and not dump[1]:
            note = (
                f" // dump width {dump[0]} != sizeof({cpp_ty}): counted as"
                " field_dump_width_mismatch, not asserted"
            )
        lines.append(
            f"template <> struct FieldTrait<FieldId::{ident}> {{ "
            f"using ValueType = {cpp_ty}; using Raw = {raw_ty}; "
            f"static constexpr Hash32 kHash = 0x{hval:08X}u;"
            f"{dump_field} "
            f"static constexpr bool kKnown = true; "
            f"static constexpr bool kIsEnum = {is_enum};{check} }};{note}"
        )
    if alias_bound:
        lines.extend(
            [
                "",
                "// Engine aliases that look like enums (`*_t`) but are scalar",
                "// typedefs: identity only, never a schema_enum cast. kAliasHash is",
                "// FNV-1a 32 of the dump spelling (e.g. GameTime_t).",
            ]
        )
        for ident, ahash, aname in alias_bound:
            lines.append(
                f"template <> struct FieldAliasTrait<FieldId::{ident}> {{ "
                f"static constexpr Hash32 kAliasHash = 0x{ahash:08X}u; "
                f"static constexpr bool kIsScalarAlias = true; }}; // {aname}"
            )
    lines.extend(["", "} // namespace dota::schema", ""])

    # Opaque fixed-size fields without a scalar FieldTrait: typed hash
    # constants for explicit overlay-struct reads (e.g. QueuedOrder over
    # m_CurrentQueuedOrder). Names already covered by FieldId are skipped.
    resolved_names = {ident for ident, _, _, _, _ in resolved}
    blob_entries: list[tuple[str, int, int]] = []
    for fname in sorted(blob_size_by_name):
        ident = schema_field_ident(fname)
        if ident in resolved_names:
            continue
        size = max(blob_size_by_name[fname], key=lambda s: blob_size_by_name[fname][s])
        blob_entries.append((ident, fnv1a_32(fname), size))
    if blob_entries:
        lines.extend(
            [
                "",
                "namespace dota::schema::blob {",
                "",
                "// Opaque BLOB field hashes (no scalar FieldTrait). Read with an",
                "// explicit overlay struct sized as annotated.",
            ]
        )
        for ident, hval, size in blob_entries:
            lines.append(
                f"inline constexpr Hash32 {ident} = 0x{hval:08X}u; // BLOB size {size}"
            )
        lines.extend(["", "} // namespace dota::schema::blob", ""])

    (out_dir / "schema_fields.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    write_script_surface(out_dir, repo_root, resolved)
    write_blob_surface(out_dir, blob_size_by_name)
    write_schema_arrays_header(out_dir, array_resolved)
    write_schema_blobs_header(
        out_dir,
        blob_size_by_name,
        blob_comment_by_name,
        {ident for ident, _, _, _, _ in resolved},
    )
    write_schema_strings_header(
        out_dir,
        array_resolved,
        resolved,
        field_comment_hints,
        blob_size_by_name,
        blob_comment_by_name,
    )
    bound: dict[str, list[str]] = {}
    for _, _, _, fname, fqn in resolved:
        if fqn is not None:
            bound.setdefault(fqn, []).append(fname)
    return len(resolved), bound


FIELD_ARRAY_ELEMENT_SIZES: dict[str, int] = {
    "bool": 1,
    "char": 1,
    "int8_t": 1,
    "uint8_t": 1,
    "int16_t": 2,
    "uint16_t": 2,
    "int32_t": 4,
    "uint32_t": 4,
    "int64_t": 8,
    "uint64_t": 8,
    "float": 4,
    "double": 8,
    "Vec2": 8,
    "Vec3": 12,
    "Vec4": 16,
    "QAngle": 12,
    "Color": 4,
    "uintptr_t": 8,
}

# Wire (dump) element stride. Identical to the SDK element size except for
# Handle: the element is the 8-byte SDK Handle while the dump field stores
# 4-byte CHandles, so arrays must be read/widened at a 4-byte stride.
FIELD_ARRAY_WIRE_SIZES: dict[str, int] = {
    **FIELD_ARRAY_ELEMENT_SIZES,
    "Handle": 4,
}

# sizeof() of every canonical scalar SDK type, used to pin FieldTrait dump
# widths at compile time (see write_schema_fields_header).
_CANONICAL_CPP_SIZES: dict[str, int] = {
    "bool": 1,
    "int8_t": 1,
    "uint8_t": 1,
    "int16_t": 2,
    "uint16_t": 2,
    "int32_t": 4,
    "uint32_t": 4,
    "int64_t": 8,
    "uint64_t": 8,
    "float": 4,
    "double": 8,
    "Vec2": 8,
    "WorldPos": 12,
    "Vec4": 16,
    "QAngle": 12,
    "Color": 4,
    "uintptr_t": 8,
    "Handle": 8,
}


def _comment_size(comment: str | None) -> int | None:
    """Dump-declared field size: the trailing ` (N)` of a FIELD comment."""
    if not comment:
        return None
    m = re.search(r"\((\d+)\)\s*$", comment)
    return int(m.group(1)) if m else None


def _comment_array_shape(comment: str | None) -> tuple[int, int] | None:
    """Inline-array comment shape -> (element count, dump total bytes).

    The dump spells fixed arrays as a scalar FIELD plus an array-shaped
    comment, e.g. `// CHandle< CBaseEntity >[8][4] (128)`: dimensions multiply
    to the element count and the trailing size is the whole field.
    """
    size = _comment_size(comment)
    dims = re.search(r"((?:\[\d+\])+)\s*\(\d+\)\s*$", comment or "")
    if size is None or not dims:
        return None
    count = 1
    for dim in re.findall(r"\[(\d+)\]", dims.group(1)):
        count *= int(dim)
    return count, size


def write_schema_arrays_header(
    out_dir: Path, arrays: list[tuple[str, str, int, int, int]]
) -> int:
    """Emit FieldArrayId + FieldArrayTrait for every fixed inline array."""
    probe = max(
        (count * FIELD_ARRAY_WIRE_SIZES[elem] for _, elem, count, _, _ in arrays),
        default=0,
    )
    probe = max(probe, FIELD_ARRAY_PROBE_FLOOR)
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — fixed inline FIELD_ARRAY",
        "// registry (element type + dump count + FNV-1a 32 field hash).",
        "// Read with CObject::ReadArrayInto / ArrayAt / ReadArray; sizes are",
        "// pinned by static_asserts so a dump drift breaks the build.",
        "",
        '#include "dota/field_traits.hpp"',
        '#include "dota/types.hpp"',
        "#include <cstdint>",
        "",
        "namespace dota::schema {",
        "",
        "enum class FieldArrayId : uint32_t {",
    ]
    seen_array_hashes: dict[int, str] = {}
    for ident, _, _, hval, _ in arrays:
        if hval in seen_array_hashes:
            raise SystemExit(
                "FieldArrayId FNV-1a collision: "
                f"{seen_array_hashes[hval]} and {ident} share 0x{hval:08x}"
            )
        seen_array_hashes[hval] = ident
        lines.append(f"    {ident} = 0x{hval:08X}u,")
    lines.extend(
        [
            "};",
            "",
            f"inline constexpr uint32_t kFieldArrayProbeBytes = {probe}u;",
            "",
        ]
    )
    for ident, elem, count, hval, dump_bytes in arrays:
        stride = FIELD_ARRAY_WIRE_SIZES[elem]
        is_char = "true" if elem == "char" else "false"
        is_handle = "true" if elem == "Handle" else "false"
        if count * stride != dump_bytes:
            raise SystemExit(
                f"field array {ident}: {count} x {stride} bytes != dump-declared "
                f"{dump_bytes} bytes"
            )
        lines.append(
            f"template <> struct FieldArrayTrait<FieldArrayId::{ident}> {{ "
            f"using Element = {elem}; "
            f"static constexpr uint32_t kCount = {count}; "
            f"static constexpr uint32_t kStride = {stride}; "
            f"static constexpr uint32_t kBytes = {count * stride}; "
            f"static constexpr uint32_t kDumpBytes = {dump_bytes}; "
            f"static constexpr uint32_t kHash = 0x{hval:08X}u; "
            f"static constexpr bool kKnown = true; "
            f"static constexpr bool kIsCharArray = {is_char}; "
            f"static constexpr bool kHandleWire = {is_handle}; }};"
        )
        # Dump size pin: a stride/count drift (or a changed wire size table)
        # breaks the build instead of silently reading the wrong element.
        lines.append(
            f"static_assert(FieldArrayTrait<FieldArrayId::{ident}>::kCount * "
            f"FieldArrayTrait<FieldArrayId::{ident}>::kStride == "
            f"FieldArrayTrait<FieldArrayId::{ident}>::kDumpBytes,"
            f' "field array size drifted from the dump");'
        )
        if elem == "Handle":
            lines.append(
                f"static_assert(FieldArrayTrait<FieldArrayId::{ident}>::kStride == "
                f"sizeof(CHandle) && "
                f"sizeof(FieldArrayTrait<FieldArrayId::{ident}>::Element) == "
                f"sizeof(Handle),"
                f' "CHandle[N] must keep a 4-byte wire stride");'
            )
        else:
            lines.append(
                f"static_assert(sizeof(FieldArrayTrait<FieldArrayId::{ident}>::Element)"
                f" == FieldArrayTrait<FieldArrayId::{ident}>::kStride);"
            )
    lines.extend(["", "} // namespace dota::schema", ""])
    (out_dir / "schema_arrays.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    CODEGEN_STATS["field_array_emitted"] = len(arrays)
    return len(arrays)


def _comment_head(comment: str) -> str:
    """First token of a dump trailing comment (strips `*` and ` (size)`)."""
    return re.split(r"[\s(<]", comment.strip(), 1)[0].rstrip("*")


def _blob_kind(comment: str) -> str:
    head = _comment_head(comment)
    if head in ("CUtlVector", "CNetworkUtlVectorBase"):
        return "UtlVector"
    if head in STRING_COMMENT_KINDS:
        return "String"
    if head.startswith("KeyValues"):
        return "KeyValues"
    return "Opaque"


def write_schema_blobs_header(
    out_dir: Path,
    blob_size_by_name: dict[str, dict[int, int]],
    blob_comment_by_name: dict[str, Counter],
    scalar_idents: set[str],
) -> int:
    """Emit BlobTrait (exact size + kind) for every opaque BLOB > 8 bytes.

    Only names that also got a `dota::schema::blob::<name>` constant are
    emitted (a name can appear as an 8-byte scalar FIELD elsewhere; that one
    is already covered by FieldId and has no blob constant).
    """
    entries: list[tuple[str, int, str]] = []
    for fname in sorted(blob_size_by_name):
        ident = schema_field_ident(fname)
        if ident in scalar_idents:
            continue
        sizes = blob_size_by_name[fname]
        size = max(sizes, key=lambda s: sizes[s])
        comment = ""
        if hints := blob_comment_by_name.get(fname):
            comment = hints.most_common(1)[0][0]
        entries.append((ident, size, _blob_kind(comment)))
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — opaque FIELD_BLOB overlays.",
        "// Every BLOB > 8 bytes gets an exact-size byte overlay (BlobBytes<Name>)",
        "// and a coarse kind (vector / string / KeyValues / opaque) so plugins",
        "// never hardcode a byte count. CUtlVector headers decode to",
        "// schema::UtlVectorHeader (data pointer + counts).",
        "",
        '#include "dota/field_traits.hpp"',
        '#include "dota/generated/schema_fields.gen.hpp"',
        "#include <cstdint>",
        "",
        "namespace dota::schema {",
        "",
    ]
    for ident, size, kind in entries:
        lines.append(
            f"template <> struct BlobTrait<blob::{ident}> {{ "
            f"static constexpr uint32_t kSize = {size}; "
            f"static constexpr bool kKnown = true; "
            f"static constexpr BlobKind kKind = BlobKind::{kind}; }};"
        )
    lines.extend(["", "} // namespace dota::schema", ""])
    (out_dir / "schema_blobs.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    CODEGEN_STATS["blob_trait_emitted"] = len(entries)
    return len(entries)


def write_schema_strings_header(
    out_dir: Path,
    arrays: list[tuple[str, str, int, int, int]],
    resolved: list[tuple[str, int, str, str, str | None]],
    field_comment_hints: dict[str, Counter],
    blob_size_by_name: dict[str, dict[int, int]],
    blob_comment_by_name: dict[str, Counter],
) -> int:
    """Emit StringFieldTrait for inline char arrays and pointer-backed strings."""
    entries: dict[int, tuple[str, str, int, bool, str]] = {}

    def _add(hval: int, kind: str, cap: int, inline: bool, name: str) -> None:
        # `cap` is overloaded on purpose, mirroring StringFieldTrait::kCapacity:
        # inline -> authored char[N] byte size; pointer-backed -> largest blob
        # byte size seen in the dump (informational), 0 when unknown.
        if hval in entries:
            prev = entries[hval][4]
            if prev != name:
                raise SystemExit(
                    f"string-field hash collision: {prev} and {name} share 0x{hval:08x}"
                )
            return
        entries[hval] = (kind, "true" if inline else "false", cap, inline, name)

    for ident, elem, count, hval, _dump_bytes in arrays:
        if elem == "char":
            _add(hval, "CharArray", count, True, ident)

    for fname in sorted(blob_size_by_name):
        hints = blob_comment_by_name.get(fname)
        if not hints:
            continue
        kind = STRING_COMMENT_KINDS.get(_comment_head(hints.most_common(1)[0][0]))
        if kind is None:
            continue
        sizes = blob_size_by_name[fname]
        _add(fnv1a_32(fname), kind, max(sizes), False, schema_field_ident(fname))

    for _ident, hval, _cpp_ty, fname, _fqn in resolved:
        hints = field_comment_hints.get(fname)
        if not hints:
            continue
        kind = STRING_COMMENT_KINDS.get(_comment_head(hints.most_common(1)[0][0]))
        if kind is None:
            continue
        sizes = blob_size_by_name.get(fname, {})
        _add(hval, kind, max(sizes) if sizes else 0, False, schema_field_ident(fname))

    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — engine string/KV field",
        "// identity. Keyed by schema field hash (uint32_t), so it works for",
        "// FieldId, FieldArrayId and blob::* names alike.",
        "//",
        "// Inline `char[N]` arrays (m_sz/m_isz/m_str) are readable through",
        "// CObject::ReadStringInto / ReadStringArrayInto. Pointer-backed engine",
        "// strings (CUtlSymbolLarge, CUtlString, KeyValues, ...) keep the",
        "// uintptr_t fallback: StringPointer() returns the raw pointer, the",
        "// engine-side dereference stays outside this header-only facade.",
        "//",
        "// kCapacity semantics (two distinct meanings, see field_traits.hpp):",
        "//   kInline == true  -> byte size of the inline char[N] buffer as",
        "//                       authored in the dump (includes the NUL byte).",
        "//                       ReadStringInto() allocates exactly this many",
        "//                       bytes on its stack scratch and bounds the copy.",
        "//   kInline == false -> largest blob byte size the dump observed for",
        "//                       this field's carrier (CUtlString/CUtlSymbolLarge/",
        "//                       KeyValues/...). Informational only: it is NOT a",
        "//                       string length and NOT a storage guarantee; the",
        "//                       dereferenced string lives in engine memory.",
        "//   0 means the dump reported no size (either kind); never treat 0 as",
        '//   "unbounded string" - inline buffers always carry a non-zero N or',
        "//   they would not be emitted as CharArray.",
        "",
        '#include "dota/field_traits.hpp"',
        "#include <cstdint>",
        "",
        "namespace dota::schema {",
        "",
    ]
    for hval in sorted(entries):
        kind, inline_s, cap, _inline, name = entries[hval]
        lines.append(
            f"template <> struct StringFieldTrait<0x{hval:08X}u> {{ "
            f"static constexpr bool kKnown = true; "
            f"static constexpr StringKind kKind = StringKind::{kind}; "
            f"static constexpr uint32_t kCapacity = {cap}; "
            f"static constexpr uint32_t kHash = 0x{hval:08X}u; "
            f"static constexpr bool kInline = {inline_s}; }}; // {name}"
        )
    lines.extend(["", "} // namespace dota::schema", ""])
    (out_dir / "schema_strings.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    CODEGEN_STATS["string_field_emitted"] = len(entries)
    return len(entries)


# ---------------------------------------------------------------------------
# Data-driven script-visible field surface (dota::fields).
#
# No alias list lives here any more. The generator:
#   1. scans hand-written SDK / host / plugin / test sources for
#      `fields::<Alias>` references;
#   2. derives the default alias for every schema field from its dump name
#      with the same prefix-stripping rules generated entity accessors use
#      (m_flAttackPoint -> AttackPoint);
#   3. applies the ergonomic/disambiguating overrides in
#      tools/script_surface_aliases.json (data, not code);
#   4. fails regen when a referenced alias has no backing schema field.
#
# A removed/renamed dump field therefore breaks generation instead of
# silently reading 0 at runtime, and the surface cannot drift from the code
# that actually uses it.
SCRIPT_SURFACE_OVERRIDES = Path("tools") / "script_surface_aliases.json"
SCRIPT_SURFACE_SCAN_ROOTS: tuple[str, ...] = (
    "sdk/include",
    "host/src",
    "plugins",
    "tests",
)
SCRIPT_SURFACE_SOURCE_SUFFIXES: tuple[str, ...] = (".hpp", ".h", ".cpp", ".inl")
SCRIPT_SURFACE_REF_RE = re.compile(r"\bfields::([A-Za-z_][A-Za-z0-9_]*)")
# The generated header itself exposes this API inside dota::fields; references
# to it are not schema-field aliases and must not be resolved as such.
SCRIPT_SURFACE_API_SYMBOLS: frozenset[str] = frozenset(
    {
        "Read",
        "TryRead",
        "Write",
        "FindSurfaceField",
        "IsScriptVisible",
        "SurfaceFieldInfo",
        "kSurfaceFields",
        "kSurfaceFieldCount",
    }
)


def load_script_surface_overrides(repo_root: Path) -> dict[str, str]:
    """Raw dump field name -> preferred alias. Empty when no deviations."""
    path = repo_root / SCRIPT_SURFACE_OVERRIDES
    if not path.is_file():
        raise SystemExit(f"missing script surface alias data: {path}")
    data = json.loads(path.read_text(encoding="utf-8"))
    aliases = data.get("aliases", {})
    if not isinstance(aliases, dict):
        raise SystemExit(f"{path}: 'aliases' must be a JSON object")
    out: dict[str, str] = {}
    for raw, alias in aliases.items():
        if not isinstance(raw, str) or not isinstance(alias, str):
            raise SystemExit(f"{path}: aliases must map strings to strings")
        out[raw] = alias
    return out


def iter_script_surface_sources(repo_root: Path):
    for root_name in SCRIPT_SURFACE_SCAN_ROOTS:
        root = repo_root / root_name
        if not root.is_dir():
            continue
        for path in sorted(root.rglob("*")):
            if not path.is_file() or path.suffix not in SCRIPT_SURFACE_SOURCE_SUFFIXES:
                continue
            if "generated" in path.parts:
                continue
            yield path


def collect_script_surface_aliases(
    repo_root: Path,
    resolved: list[tuple[str, int, str, str, str | None]],
) -> list[tuple[str, str, str]]:
    """Return [(alias, field_ident, raw_name)] for every referenced alias."""
    ident_by_raw = {fname: ident for ident, _, _, fname, _ in resolved}
    overrides = load_script_surface_overrides(repo_root)
    lost = sorted(raw for raw in overrides if raw not in ident_by_raw)
    if lost:
        raise SystemExit(
            f"{SCRIPT_SURFACE_OVERRIDES} references fields missing from this dump: "
            + ", ".join(lost)
        )

    derived: dict[str, list[str]] = {}
    for raw in ident_by_raw:
        alias = field_to_method_name(raw, set(), set())
        derived.setdefault(alias, []).append(raw)

    alias_to_raw: dict[str, str] = {
        alias: raws[0] for alias, raws in derived.items() if len(raws) == 1
    }
    for raw, alias in overrides.items():
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", alias):
            raise SystemExit(
                f"{SCRIPT_SURFACE_OVERRIDES}: alias is not a C++ identifier: {alias}"
            )
        if alias in SCRIPT_SURFACE_API_SYMBOLS:
            raise SystemExit(
                f"{SCRIPT_SURFACE_OVERRIDES}: alias collides with generated API: {alias}"
            )
        occupied = alias_to_raw.get(alias)
        if occupied is not None and occupied != raw:
            raise SystemExit(
                f"{SCRIPT_SURFACE_OVERRIDES}: alias {alias} already names {occupied}"
            )
        for derived_alias, raws in derived.items():
            if raw in raws:
                alias_to_raw.pop(derived_alias, None)
        alias_to_raw[alias] = raw

    used: set[str] = set()
    for path in iter_script_surface_sources(repo_root):
        used.update(
            SCRIPT_SURFACE_REF_RE.findall(
                path.read_text(encoding="utf-8", errors="ignore")
            )
        )
    used.difference_update(SCRIPT_SURFACE_API_SYMBOLS)
    unresolved = sorted(alias for alias in used if alias not in alias_to_raw)
    if unresolved:
        raise SystemExit(
            "script surface aliases have no backing schema field: "
            + ", ".join(unresolved)
        )

    entries: list[tuple[str, str, str]] = []
    raw_owner: dict[str, str] = {}
    for alias in sorted(used):
        raw = alias_to_raw[alias]
        if raw in raw_owner:
            raise SystemExit(
                "script surface aliases share one schema field: "
                f"{raw_owner[raw]} and {alias} -> {raw}"
            )
        raw_owner[raw] = alias
        entries.append((alias, ident_by_raw[raw], raw))
    return entries


def write_script_surface(
    out_dir: Path,
    repo_root: Path,
    resolved: list[tuple[str, int, str, str, str | None]],
) -> int:
    entries = collect_script_surface_aliases(repo_root, resolved)
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — script-visible schema fields.",
        "//",
        "// The alias set is data-driven: names are derived from the dump field",
        "// names with the ergonomic overrides in tools/script_surface_aliases.json,",
        "// and only aliases referenced by hand-written sources are emitted. A",
        "// dump that drops a referenced field fails regen instead of silently",
        "// reading 0 at runtime.",
        "",
        '#include "dota/generated/schema_fields.gen.hpp"',
        '#include "dota/field_traits.hpp"',
        "#include <optional>",
        "",
        "namespace dota::fields {",
        "",
    ]
    for alias, ident, _raw in entries:
        lines.append(
            f"inline constexpr schema::FieldId {alias} = schema::FieldId::{ident};"
        )
        lines.append(f"static_assert(schema::FieldTrait<{alias}>::kKnown);")

    lines.extend(
        [
            "",
            "// ---- compile-time registry -------------------------------------------",
            "// Every script-visible alias with its field hash, id, enum flag and",
            "// dump spelling. Intended for menus, debug HUDs and tooling that must",
            "// enumerate the typed surface without re-hardcoding names.",
            "struct SurfaceFieldInfo {",
            "  Hash32 hash;",
            "  schema::FieldId id;",
            "  bool is_enum;",
            "  const char *raw_name;",
            "};",
            "",
            "inline constexpr SurfaceFieldInfo kSurfaceFields[] = {",
        ]
    )
    for alias, _ident, raw in entries:
        lines.append(
            f"    {{schema::FieldTrait<{alias}>::kHash, {alias}, "
            f'schema::FieldTrait<{alias}>::kIsEnum, "{raw}"}},'
        )
    lines.extend(
        [
            "};",
            "inline constexpr uint32_t kSurfaceFieldCount =",
            "    static_cast<uint32_t>(sizeof(kSurfaceFields) / sizeof(kSurfaceFields[0]));",
            "",
            "[[nodiscard]] inline constexpr const SurfaceFieldInfo *",
            "FindSurfaceField(Hash32 name_hash) noexcept {",
            "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {",
            "    if (kSurfaceFields[i].hash == name_hash)",
            "      return kSurfaceFields + i;",
            "  }",
            "  return nullptr;",
            "}",
            "",
            "// True when Id is part of the generated script surface. Compile-time",
            "// friendly: usable in static_assert and if constexpr.",
            "template <schema::FieldId Id>",
            "[[nodiscard]] inline constexpr bool IsScriptVisible() noexcept {",
            "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {",
            "    if (kSurfaceFields[i].id == Id)",
            "      return true;",
            "  }",
            "  return false;",
            "}",
            "",
            "// ---- ergonomic typed accessors ---------------------------------------",
            "// Compile-time safe: FieldTrait<Id> fixes the return type and rejects",
            "// stale ids. ObjectT is normally CEntity/CNPC/CHero or any CObject.",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline typename schema::FieldTrait<Id>::ValueType",
            "Read(const ObjectT &object) noexcept {",
            '  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");',
            "  return object.template Read<Id>();",
            "}",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline std::optional<typename schema::FieldTrait<Id>::ValueType>",
            "TryRead(const ObjectT &object) noexcept {",
            '  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");',
            "  return object.template TryRead<Id>();",
            "}",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline bool",
            "Write(const ObjectT &object,",
            "      const typename schema::FieldTrait<Id>::ValueType &value) noexcept {",
            '  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");',
            "  return object.template WriteClientField<Id>(value);",
            "}",
            "",
            "} // namespace dota::fields",
            "",
        ]
    )
    (out_dir / "script_surface.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    CODEGEN_STATS["script_surface_emitted"] = len(entries)
    return len(entries)


# Opaque BLOB fields the static SDK surface reads via overlay structs.
# A patch that renames one of these, or changes its size, fails regen here
# instead of silently reading garbage at runtime. (alias, raw name, bytes)
BLOB_SURFACE_FIELDS: list[tuple[str, str, int]] = [
    ("CurrentQueuedOrder", "m_CurrentQueuedOrder", 64),
]


def write_blob_surface(
    out_dir: Path, blob_size_by_name: dict[str, dict[int, int]]
) -> None:
    missing = [
        f"{alias} ({raw}, {size}B)"
        for alias, raw, size in BLOB_SURFACE_FIELDS
        if size not in blob_size_by_name.get(raw, {})
    ]
    if missing:
        raise SystemExit(
            "blob surface lost schema fields after this dump: " + ", ".join(missing)
        )
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — opaque BLOB fields the static surface reads.",
        "",
        '#include "dota/generated/schema_fields.gen.hpp"',
        "",
        "namespace dota::blobs {",
        "",
    ]
    for alias, raw, size in BLOB_SURFACE_FIELDS:
        lines.append(f"// {size}B overlay struct (see CNPC::CurrentOrder).")
        lines.append(f"inline constexpr Hash32 k{alias} = schema::blob::{raw};")
    lines.extend(["", "} // namespace dota::blobs", ""])
    (out_dir / "blob_surface.gen.hpp").write_text("\n".join(lines), encoding="utf-8")


def _num_first(v, default: float = 0.0) -> float:
    if isinstance(v, bool):
        return default
    if isinstance(v, (int, float)):
        return float(v)
    if isinstance(v, list):
        nums = [
            float(x)
            for x in v
            if not isinstance(x, bool) and isinstance(x, (int, float))
        ]
        if nums:
            return nums[0]
    return default


def _num_max(v, default: float = 0.0) -> float:
    if isinstance(v, bool):
        return default
    if isinstance(v, (int, float)):
        return float(v)
    if isinstance(v, list):
        nums = [
            float(x)
            for x in v
            if not isinstance(x, bool) and isinstance(x, (int, float))
        ]
        if nums:
            return max(nums)
    return default


def _format_bitmask(names: list[str], prefix: str, zero_expr: str) -> str:
    if not names:
        return zero_expr
    return " | ".join(f"{prefix}::{n}" for n in names)


def write_game_database_header(
    out_dir: Path, disc: DiscoveryResult, lua_db: LuaGameDatabase
) -> str:
    dom_path = out_dir / "domain_ids.gen.hpp"
    item_enum_map = _read_emitted_enum_hash_map(dom_path, "ItemId")
    ab_enum_map = _read_emitted_enum_hash_map(dom_path, "AbilityId")
    hero_enum_map = _read_emitted_enum_hash_map(dom_path, "HeroId")
    buff_enum_map = _read_emitted_enum_hash_map(dom_path, "BuffId")

    def behavior_expr(beh_list, is_item: bool = False) -> tuple[str, bool, bool]:
        flags: list[str] = []
        if is_item:
            flags.append("Item")
        is_chan = False
        is_root_dis = False
        if isinstance(beh_list, list):
            for b in beh_list:
                if b == "channelled":
                    is_chan = True
                elif b == "root_disables":
                    is_root_dis = True
                en = LUA_BEHAVIOR_TO_ENUM.get(b)
                if en and en not in flags:
                    flags.append(en)
        return (
            _format_bitmask(
                flags, "Enum::AbilityBehavior", "Enum::AbilityBehavior::None"
            ),
            is_chan,
            is_root_dis,
        )

    def dmg_type_expr(dt: str | None) -> str:
        if dt == "physical":
            return "Enum::DamageType::Physical"
        if dt == "magical":
            return "Enum::DamageType::Magical"
        if dt == "pure":
            return "Enum::DamageType::Pure"
        return "static_cast<Enum::DamageType>(0)"

    # 1. Items table
    item_rows: dict[int, tuple[str, dict]] = {}
    for iname, spec in lua_db.items.items():
        if not iname.startswith("item_"):
            continue
        h = fnv1a_32(iname)
        if h not in item_enum_map:
            continue
        item_rows[h] = (iname, spec)
    sorted_items = sorted(item_rows.items(), key=lambda kv: kv[0])

    # Linken's poppers ordered by strategic priority then cost ascending
    popper_candidates: list[tuple[int, int, str]] = []
    for h, (iname, spec) in sorted_items:
        if iname in LINKENS_POPPER_EXCLUDED or iname.startswith("item_recipe_"):
            continue
        beh = spec.get("behavior") or []
        tt = spec.get("target_team") or []
        active = bool(spec.get("active", False))
        if not active or not isinstance(beh, list) or "unit_target" not in beh:
            continue
        is_enemy_target = (
            isinstance(tt, list) and ("enemy" in tt or "both" in tt)
        ) or iname in LINKENS_POPPER_PRIORITY
        if not is_enemy_target:
            continue
        prio = LINKENS_POPPER_PRIORITY.get(
            iname, 1000 + int(_num_first(spec.get("cost"), 0.0))
        )
        popper_candidates.append(
            (prio, int(_num_first(spec.get("cost"), 0.0)), item_enum_map[h])
        )
    popper_candidates.sort(key=lambda x: (x[0], x[1], x[2]))

    # 2. Abilities table
    ab_rows: dict[int, tuple[str, dict]] = {}
    for aname, spec in lua_db.abilities.items():
        h = fnv1a_32(aname)
        if h in ab_enum_map:
            ab_rows[h] = (aname, spec)
    sorted_abilities = sorted(ab_rows.items(), key=lambda kv: kv[0])

    # Pre-index disables from threat_profiles / threats_on_self
    disable_ab_hints: set[str] = set()
    for mod, prof in lua_db.threat_profiles.items():
        if prof.get("primary_harm") == "disable":
            disable_ab_hints.add(mod.removeprefix("modifier_"))
    for mod, entry in lua_db.threats_on_self.items():
        if isinstance(entry, dict) and entry.get("breaks_channel"):
            disable_ab_hints.add(mod.removeprefix("modifier_"))

    # 3. Heroes table
    hero_rows: dict[int, tuple[str, dict]] = {}
    for hname, spec in lua_db.heroes.items():
        h = fnv1a_32(hname)
        if h in hero_enum_map:
            hero_rows[h] = (hname, spec)
    sorted_heroes = sorted(hero_rows.items(), key=lambda kv: kv[0])

    # 4. Threats table
    threat_rows: dict[int, tuple[str, dict, list[str], float, bool]] = {}
    all_threat_mods = (
        set(lua_db.threat_profiles)
        | set(lua_db.tether_ranges)
        | set(lua_db.threats_on_self)
    )
    for mname in all_threat_mods:
        h = fnv1a_32(mname)
        if h not in buff_enum_map:
            continue
        prof = lua_db.threat_profiles.get(mname, {})
        counters = derive_threat_counters(prof) if prof else []
        tether = float(lua_db.tether_ranges.get(mname, 0.0))
        if tether <= 0.0 and mname == "modifier_pudge_dismember":
            tether = float(
                lua_db.tether_ranges.get("modifier_pudge_dismember_pull", 0.0)
            )
        self_entry = lua_db.threats_on_self.get(mname)
        breaks_chan = bool(
            isinstance(self_entry, dict) and self_entry.get("breaks_channel")
        )
        threat_rows[h] = (mname, prof, counters, tether, breaks_chan)
    sorted_threats = sorted(threat_rows.items(), key=lambda kv: kv[0])

    # Recipe graph: one row per alternative component set, sorted by result
    # hash so RecipesFor() can return a contiguous span.
    recipe_rows: list[tuple[int, tuple[str, ...], str, int, int]] = []
    recipe_max_components = 4
    for result_iname, alts, recipe_cost in disc.item_recipes:
        rh = fnv1a_32(result_iname)
        result_enum = item_enum_map.get(rh)
        if not result_enum:
            continue
        for comps, mask in alts:
            names: list[str] = []
            valid = True
            for comp in comps:
                ch = fnv1a_32(comp)
                cname = item_enum_map.get(ch)
                if not cname:
                    valid = False
                    break
                names.append(cname)
            if not valid or not names:
                continue
            if mask >= 1 << 16:
                CODEGEN_STATS["recipe_consumed_mask_truncated"] += 1
                mask &= 0xFFFF
            recipe_max_components = max(recipe_max_components, len(names))
            recipe_rows.append((rh, tuple(names), result_enum, mask, recipe_cost))
    recipe_rows.sort(key=lambda row: (row[0], row[1]))

    # Hero talents (Ability10..17) and facets from raw VPK hero blocks.
    talent_rows: list[tuple[int, tuple[str, ...]]] = []
    facet_rows: list[tuple[int, str]] = []
    for hname, hblock, _source in iter_hero_data_blocks(disc):
        hh = fnv1a_32(hname)
        if hh not in hero_enum_map:
            continue
        talents_found: list[str] = []
        for slot in range(10, 18):
            ab_raw = hblock.get(f"Ability{slot}")
            if not isinstance(ab_raw, str) or not ab_raw or ab_raw == "generic_hidden":
                continue
            enum_name = ab_enum_map.get(fnv1a_32(ab_raw))
            if enum_name:
                talents_found.append(enum_name)
        facets_block = hblock.get("Facets")
        facets_found: list[str] = []
        if isinstance(facets_block, dict):
            for facet_name in facets_block.keys():
                if isinstance(facet_name, str) and facet_name:
                    facets_found.append(facet_name)
        # Lua gameplay spec fills gaps only (VPK block order wins).
        spec = lua_hero_spec(lua_db, hname)
        if not talents_found:
            for ab_raw in spec.get("talents") or []:
                if not isinstance(ab_raw, str):
                    continue
                enum_name = ab_enum_map.get(fnv1a_32(ab_raw))
                if enum_name:
                    talents_found.append(enum_name)
        if not facets_found:
            for facet_name in spec.get("facets") or []:
                if isinstance(facet_name, str) and facet_name:
                    facets_found.append(facet_name)
        if talents_found:
            talent_rows.append((hh, tuple(talents_found)))
        for facet_name in facets_found:
            facet_rows.append((hh, facet_name))
    talent_rows.sort(key=lambda row: row[0])
    facet_rows.sort(key=lambda row: (row[0], fnv1a_32(row[1])))

    lines: list[str] = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — data-driven game DB (zero CRT / zero heap)",
        "",
        '#include "dota/types.hpp"',
        '#include "dota/units.hpp"',
        '#include "dota/generated/domain_ids.gen.hpp"',
        "#include <array>",
        "#include <cstdint>",
        "#include <span>",
        "",
        "namespace dota::db {",
        "",
        "enum class HeroAttr : uint8_t {",
        "    Unknown = 0,",
        "    Strength = 1,",
        "    Agility = 2,",
        "    Intelligence = 3,",
        "    Universal = 4,",
        "};",
        "",
        "enum class ThreatTiming : uint8_t {",
        "    Unknown = 0,",
        "    PreCast = 1,",
        "    AtImpact = 2,",
        "    MidChannel = 3,",
        "    Reactive = 4,",
        "    PostApply = 5,",
        "};",
        "",
        "enum class ThreatDelivery : uint8_t {",
        "    Unknown = 0,",
        "    Spell = 1,",
        "    Channel = 2,",
        "    ProjectileLine = 3,",
        "    ProjectileHoming = 4,",
        "    HomingCharge = 5,",
        "    Leap = 6,",
        "    LineCharge = 7,",
        "    Attack = 8,",
        "};",
        "",
        "struct ItemSpec {",
        "    ItemId id{};",
        "    uint16_t numeric_id = 0;",
        "    uint16_t cost = 0;",
        "    uint8_t neutral_tier = 0;",
        "    bool purchasable = true;",
        "    bool active = false;",
        "    bool is_channel = false;",
        "    bool is_root_disabled = false;",
        "    Enum::SaveKind save_kinds = Enum::SaveKind::None;",
        "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;",
        "    float cast_range = 0.0f;",
        "    float cast_point = 0.0f;",
        "    float cooldown = 0.0f;",
        "    float mana_cost = 0.0f;",
        "    float push_distance = 0.0f;",
        "    float self_push_distance = 0.0f;",
        "};",
        "",
        "// One alternative ingredient set that combines into `result`.",
        "struct RecipeSpec {",
        "    ItemId result{};",
        f"    ItemId components[{recipe_max_components}]{{}};",
        "    uint8_t component_count = 0;",
        "    // Bit i set => components[i] carried '*' in ItemRequirements",
        "    // (consumed on combine, e.g. the boots in Arcane Boots).",
        "    uint16_t consumed_mask = 0;",
        "    // ItemCost of the item_recipe_* item itself (gold paid upfront).",
        "    uint16_t recipe_cost = 0;",
        "};",
        "",
        "// Level 10..25 talent choices (Ability10..17) for a hero.",
        "struct HeroTalentSpec {",
        "    HeroId hero{};",
        "    AbilityId talents[8]{};",
        "    uint8_t talent_count = 0;",
        "};",
        "",
        "// A selectable hero facet (name only; runtime id via CHero::GetFacetID).",
        "struct HeroFacetSpec {",
        "    HeroId hero{};",
        "    uint32_t name_hash = 0;",
        "    const char *name = nullptr;",
        "};",
        "",
        "struct AbilitySpec {",
        "    AbilityId id{};",
        "    uint16_t numeric_id = 0;",
        "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;",
        "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);",
        "    uint8_t max_level = 4;",
        "    bool is_ultimate = false;",
        "    bool is_active = false;",
        "    bool is_channel = false;",
        "    bool pierces_immunity = false;",
        "    bool has_scepter = false;",
        "    bool has_shard = false;",
        "    bool is_innate = false;",
        "    bool is_stun_or_disable = false;",
        "    bool is_nuke = false;",
        "    bool is_shield = false;",
        "    bool is_heal = false;",
        "    bool is_mana_restore = false;",
        "    float cast_range = 0.0f;",
        "    float cast_range_max = 0.0f;",
        "    float cast_point = 0.0f;",
        "    float cooldown = 0.0f;",
        "    float cooldown_max = 0.0f;",
        "    float mana_cost = 0.0f;",
        "    float channel_time = 0.0f;",
        "    float damage = 0.0f;",
        "    float radius = 0.0f;",
        "    float projectile_speed = 0.0f;",
        "    float stun_duration = 0.0f;",
        "};",
        "",
        "struct HeroSpec {",
        "    HeroId id{};",
        "    uint16_t numeric_id = 0;",
        "    HeroAttr primary_attr = HeroAttr::Universal;",
        "    bool is_melee = false;",
        "    uint16_t attack_range = 150;",
        "    uint16_t move_speed = 300;",
        "    uint16_t attack_speed_base = 100;",
        "    uint16_t projectile_speed = 0;",
        "    uint16_t vision_day = 1800;",
        "    uint16_t vision_night = 800;",
        "    float attack_point = 0.4f;",
        "    float attack_rate = 1.7f;",
        "    float turn_rate = 0.6f;",
        "    float armor_base = 0.0f;",
        "    float attack_min = 25.0f;",
        "    float attack_max = 35.0f;",
        "    float str_base = 20.0f;",
        "    float str_gain = 2.5f;",
        "    float agi_base = 20.0f;",
        "    float agi_gain = 2.5f;",
        "    float int_base = 20.0f;",
        "    float int_gain = 2.5f;",
        "};",
        "",
        "struct ThreatSpec {",
        "    BuffId buff_id{};",
        "    Enum::SaveKind counter_mask = Enum::SaveKind::None;",
        "    ThreatTiming timing = ThreatTiming::Unknown;",
        "    ThreatDelivery delivery = ThreatDelivery::Unknown;",
        "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);",
        "    float tether_break_range = 0.0f;",
        "    bool pierces_immunity = false;",
        "    bool is_lethal = false;",
        "    bool is_positional = false;",
        "    bool is_targeted = false;",
        "    bool lotus_reflectable = false;",
        "    bool breaks_channel = false;",
        "};",
        "",
    ]

    # Emit kItems
    lines.append(
        f"inline constexpr std::array<ItemSpec, {len(sorted_items)}> kItems = {{{{"
    )
    for h, (iname, spec) in sorted_items:
        enum_m = item_enum_map[h]
        beh_expr, is_chan, is_root_dis = behavior_expr(
            spec.get("behavior"), is_item=True
        )
        sk_list = [
            SAVE_KIND_TO_CPP[k]
            for k in lua_db.save_kinds.get(iname, [])
            if k in SAVE_KIND_TO_CPP
        ]
        sk_expr = _format_bitmask(sk_list, "Enum::SaveKind", "Enum::SaveKind::None")
        sg = lua_db.save_geometry.get(iname, {})
        push_dist = float(sg.get("enemy_push", sg.get("range", 0.0)) or 0.0)
        self_push = float(sg.get("self_push", sg.get("range", 0.0)) or 0.0)
        if iname.endswith("_blink") and push_dist <= 0.0:
            push_dist = 1400.0 if iname == "item_arcane_blink" else 1200.0
            self_push = push_dist
        nid = int(_num_first(spec.get("id"), 0.0))
        cost = int(_num_first(spec.get("cost"), 0.0))
        ntier = int(_num_first(spec.get("neutral_tier"), 0.0))
        purch = "true" if spec.get("purchasable", True) is not False else "false"
        active = "true" if spec.get("active", False) else "false"
        cr = _num_max(spec.get("cast_range"), 0.0)
        cp = _num_first(spec.get("cast_point"), 0.0)
        cd = _num_max(spec.get("cooldown"), 0.0)
        mc = _num_max(spec.get("mana"), 0.0)
        lines.append(
            f"    {{ItemId::{enum_m}, {nid}u, {cost}u, {ntier}u, {purch}, {active}, "
            f"{'true' if is_chan else 'false'}, {'true' if is_root_dis else 'false'}, "
            f"{sk_expr}, {beh_expr}, {cr:.3f}f, {cp:.3f}f, {cd:.3f}f, {mc:.3f}f, {push_dist:.3f}f, {self_push:.3f}f}},"
        )
    lines.extend(["}};", ""])

    # Emit kLinkensPoppers
    lines.append(
        f"inline constexpr std::array<ItemId, {len(popper_candidates)}> kLinkensPoppers = {{"
    )
    for _, _, enum_m in popper_candidates:
        lines.append(f"    ItemId::{enum_m},")
    lines.extend(["};", ""])

    # Emit kRecipes (component graph)
    lines.append(
        f"inline constexpr std::array<RecipeSpec, {len(recipe_rows)}> kRecipes = {{{{"
    )
    for _, names, result_enum, mask, cost in recipe_rows:
        padded = [f"ItemId::{n}" for n in names]
        padded += ["ItemId{}"] * (recipe_max_components - len(names))
        comp_expr = ", ".join(padded)
        lines.append(
            f"    {{ItemId::{result_enum}, {{{comp_expr}}}, {len(names)}, 0x{mask:04X}u, {cost}u}},"
        )
    lines.extend(["}};", ""])

    # Emit kHeroTalents
    lines.append(
        f"inline constexpr std::array<HeroTalentSpec, {len(talent_rows)}> kHeroTalents = {{{{"
    )
    for hh, talents in talent_rows:
        enum_name = hero_enum_map[hh]
        padded = [f"AbilityId::{t}" for t in talents]
        padded += ["AbilityId{}"] * (8 - len(talents))
        lines.append(
            f"    {{HeroId::{enum_name}, {{{', '.join(padded)}}}, {len(talents)}}},"
        )
    lines.extend(["}};", ""])

    # Emit kHeroFacets
    lines.append(
        f"inline constexpr std::array<HeroFacetSpec, {len(facet_rows)}> kHeroFacets = {{{{"
    )
    for hh, facet_name in facet_rows:
        enum_name = hero_enum_map[hh]
        lines.append(
            f'    {{HeroId::{enum_name}, 0x{fnv1a_32(facet_name):08X}u, "{facet_name}"}},'
        )
    lines.extend(["}};", ""])

    # Emit kAbilities
    lines.append(
        f"inline constexpr std::array<AbilitySpec, {len(sorted_abilities)}> kAbilities = {{{{"
    )
    for h, (aname, spec) in sorted_abilities:
        enum_m = ab_enum_map[h]
        beh_expr, is_chan, _ = behavior_expr(spec.get("behavior"), is_item=False)
        dt_expr = dmg_type_expr(spec.get("damage_type"))
        vals = spec.get("values") if isinstance(spec.get("values"), dict) else {}
        meta = disc.ability_map.get(aname.lower())
        is_ult = spec.get("type") == "ultimate"
        is_act = bool(spec.get("active", False))
        pierce = spec.get("spell_immunity") == "enemies_yes"
        scep = bool(spec.get("has_scepter", False))
        shard = bool(spec.get("has_shard", False))
        inn = bool(spec.get("innate", False))
        max_lvl = int(_num_first(spec.get("max_level"), 3.0 if is_ult else 4.0))
        stun_dur = 0.0
        for sk in ("stun_duration", "max_stun", "ministun_duration"):
            stun_dur = max(stun_dur, _num_max(vals.get(sk), 0.0))
        has_disable_val = stun_dur > 0.0 or any(
            _num_max(vals.get(sk), 0.0) > 0.0
            for sk in (
                "hex_duration",
                "root_duration",
                "ensnare_duration",
                "cyclone_duration",
                "silence_duration",
                "sleep_duration",
                "shackle_duration",
            )
        )
        is_dis = (
            has_disable_val
            or (meta.is_disable if meta else False)
            or (aname in disable_ab_hints)
        )
        dmg = _num_max(spec.get("damage"), 0.0)
        if dmg <= 0.0:
            for dk in (
                "damage",
                "ability_damage",
                "laser_damage",
                "spark_damage_base",
                "brain_sap_damage",
                "wave_damage",
                "max_damage",
            ):
                dmg = max(dmg, _num_max(vals.get(dk), 0.0))
        is_nk = (dmg > 0.0) or (meta.is_nuke if meta else False)
        is_sh = (meta.is_shield if meta else False) or any(
            k in vals for k in ("damage_absorb", "shield_absorb", "barrier_amount")
        )
        is_hl = (meta.is_health_restore if meta else False) or any(
            k in vals for k in ("heal", "heal_amount", "health_restore")
        )
        is_mn = (meta.is_mana_restore if meta else False) or any(
            k in vals for k in ("mana_restore", "mana_gain")
        )
        cr_min = _num_first(spec.get("cast_range"), 0.0)
        cr_max = _num_max(spec.get("cast_range"), 0.0)
        cp = _num_first(spec.get("cast_point"), 0.0)
        cd_min = _num_first(spec.get("cooldown"), 0.0)
        cd_max = _num_max(spec.get("cooldown"), 0.0)
        mc = _num_max(spec.get("mana"), 0.0)
        ct = _num_max(spec.get("channel_time"), 0.0)
        rad = max(
            _num_max(vals.get("radius"), 0.0),
            _num_max(vals.get("area_of_effect"), 0.0),
            _num_max(vals.get("aoe_radius"), 0.0),
        )
        pspd = max(
            _num_max(vals.get("projectile_speed"), 0.0),
            _num_max(vals.get("speed"), 0.0),
            _num_max(vals.get("missile_speed"), 0.0),
        )
        nid = int(_num_first(spec.get("id"), 0.0))
        lines.append(
            f"    {{AbilityId::{enum_m}, {nid}u, {beh_expr}, {dt_expr}, {max_lvl}u, "
            f"{'true' if is_ult else 'false'}, {'true' if is_act else 'false'}, {'true' if is_chan else 'false'}, "
            f"{'true' if pierce else 'false'}, {'true' if scep else 'false'}, {'true' if shard else 'false'}, "
            f"{'true' if inn else 'false'}, {'true' if is_dis else 'false'}, {'true' if is_nk else 'false'}, "
            f"{'true' if is_sh else 'false'}, {'true' if is_hl else 'false'}, {'true' if is_mn else 'false'}, "
            f"{cr_min:.3f}f, {cr_max:.3f}f, {cp:.3f}f, {cd_min:.3f}f, {cd_max:.3f}f, {mc:.3f}f, "
            f"{ct:.3f}f, {dmg:.3f}f, {rad:.3f}f, {pspd:.3f}f, {stun_dur:.3f}f}},"
        )
    lines.extend(["}};", ""])

    # Emit kHeroes
    attr_map = {
        "str": "HeroAttr::Strength",
        "agi": "HeroAttr::Agility",
        "int": "HeroAttr::Intelligence",
        "all": "HeroAttr::Universal",
    }
    lines.append(
        f"inline constexpr std::array<HeroSpec, {len(sorted_heroes)}> kHeroes = {{{{"
    )
    for h, (hname, spec) in sorted_heroes:
        enum_m = hero_enum_map[h]
        nid = int(_num_first(spec.get("id"), 0.0))
        attr = attr_map.get(
            str(spec.get("primary_attribute", "all")), "HeroAttr::Universal"
        )
        melee = "true" if spec.get("attack_type") == "melee" else "false"
        ar = int(_num_first(spec.get("attack_range"), 150.0))
        ms = int(_num_first(spec.get("move_speed"), 300.0))
        as_base = int(_num_first(spec.get("attack_speed"), 100.0))
        ps = int(_num_first(spec.get("projectile_speed"), 0.0))
        vd = int(_num_first(spec.get("vision_day"), 1800.0))
        vn = int(_num_first(spec.get("vision_night"), 800.0))
        ap = _num_first(spec.get("attack_point"), 0.4)
        arate = _num_first(spec.get("attack_rate"), 1.7)
        trate = _num_first(spec.get("turn_rate"), 0.6)
        arm = _num_first(spec.get("armor"), 0.0)
        amin = _num_first(spec.get("attack_min"), 25.0)
        amax = _num_first(spec.get("attack_max"), 35.0)
        sb = _num_first(spec.get("str_base"), 20.0)
        sgain = _num_first(spec.get("str_gain"), 2.5)
        ab = _num_first(spec.get("agi_base"), 20.0)
        again = _num_first(spec.get("agi_gain"), 2.5)
        ib = _num_first(spec.get("int_base"), 20.0)
        igain = _num_first(spec.get("int_gain"), 2.5)
        lines.append(
            f"    {{HeroId::{enum_m}, {nid}u, {attr}, {melee}, {ar}u, {ms}u, {as_base}u, {ps}u, {vd}u, {vn}u, "
            f"{ap:.3f}f, {arate:.3f}f, {trate:.3f}f, {arm:.2f}f, {amin:.1f}f, {amax:.1f}f, "
            f"{sb:.1f}f, {sgain:.2f}f, {ab:.1f}f, {again:.2f}f, {ib:.1f}f, {igain:.2f}f}},"
        )
    lines.extend(["}};", ""])

    # Emit kThreats
    timing_map = {
        "pre_cast": "ThreatTiming::PreCast",
        "at_impact": "ThreatTiming::AtImpact",
        "mid_channel": "ThreatTiming::MidChannel",
        "reactive": "ThreatTiming::Reactive",
        "post_apply": "ThreatTiming::PostApply",
    }
    deliv_map = {
        "spell": "ThreatDelivery::Spell",
        "channel": "ThreatDelivery::Channel",
        "projectile_line": "ThreatDelivery::ProjectileLine",
        "projectile_homing": "ThreatDelivery::ProjectileHoming",
        "homing_charge": "ThreatDelivery::HomingCharge",
        "leap": "ThreatDelivery::Leap",
        "line_charge": "ThreatDelivery::LineCharge",
        "attack": "ThreatDelivery::Attack",
    }
    lines.append(
        f"inline constexpr std::array<ThreatSpec, {len(sorted_threats)}> kThreats = {{{{"
    )
    for h, (mname, prof, counters, tether, breaks_chan) in sorted_threats:
        enum_m = buff_enum_map[h]
        sk_names = [SAVE_KIND_TO_CPP[c] for c in counters if c in SAVE_KIND_TO_CPP]
        mask_expr = _format_bitmask(sk_names, "Enum::SaveKind", "Enum::SaveKind::None")
        tim_expr = timing_map.get(str(prof.get("timing", "")), "ThreatTiming::Unknown")
        del_expr = deliv_map.get(
            str(prof.get("delivery", "")), "ThreatDelivery::Unknown"
        )
        dt_expr = dmg_type_expr(prof.get("damage_type"))
        pierce = "true" if prof.get("pierces_spell_immunity") is True else "false"
        lethal = "true" if prof.get("severity") == "lethal" else "false"
        pos = "true" if prof.get("positional") else "false"
        tgt = "true" if prof.get("targeted") else "false"
        lotus = (
            "true"
            if (prof and prof.get("lotus_reflectable", True) is not False)
            else "false"
        )
        bc = "true" if breaks_chan else "false"
        lines.append(
            f"    {{BuffId::{enum_m}, {mask_expr}, {tim_expr}, {del_expr}, {dt_expr}, {tether:.1f}f, "
            f"{pierce}, {lethal}, {pos}, {tgt}, {lotus}, {bc}}},"
        )
    lines.extend(["}};", ""])

    lines.extend(
        [
            "namespace detail {",
            "",
            "template <typename EntryT, size_t N, typename KeyFn>",
            "constexpr const EntryT* BinaryFind(const std::array<EntryT, N>& arr, uint32_t key, KeyFn&& key_fn) noexcept {",
            "    size_t lo = 0;",
            "    size_t hi = N;",
            "    while (lo < hi) {",
            "        size_t mid = lo + ((hi - lo) >> 1);",
            "        uint32_t k = static_cast<uint32_t>(key_fn(arr[mid]));",
            "        if (k < key) lo = mid + 1;",
            "        else if (k > key) hi = mid;",
            "        else return &arr[mid];",
            "    }",
            "    return nullptr;",
            "}",
            "",
            "} // namespace detail",
            "",
            "constexpr const ItemSpec* FindItem(ItemId id) noexcept {",
            "    return detail::BinaryFind(kItems, static_cast<uint32_t>(id), [](const ItemSpec& s) noexcept { return s.id; });",
            "}",
            "",
            "// All alternative ingredient sets that combine into `result`.",
            "constexpr std::span<const RecipeSpec> RecipesFor(ItemId result) noexcept {",
            "    size_t first = 0;",
            "    while (first < kRecipes.size() && kRecipes[first].result < result)",
            "        ++first;",
            "    size_t last = first;",
            "    while (last < kRecipes.size() && kRecipes[last].result == result)",
            "        ++last;",
            "    return {kRecipes.data() + first, last - first};",
            "}",
            "",
            "constexpr bool HasRecipe(ItemId result) noexcept {",
            "    return !RecipesFor(result).empty();",
            "}",
            "",
            "// Level 10..25 talent choices for a hero (may be empty).",
            "constexpr std::span<const AbilityId> TalentsFor(HeroId hero) noexcept {",
            "    for (const HeroTalentSpec& t : kHeroTalents) {",
            "        if (t.hero == hero)",
            "            return {t.talents, t.talent_count};",
            "    }",
            "    return {};",
            "}",
            "",
            "constexpr bool HasTalent(HeroId hero, AbilityId talent) noexcept {",
            "    for (AbilityId id : TalentsFor(hero))",
            "        if (id == talent) return true;",
            "    return false;",
            "}",
            "",
            "// Selectable facets declared for a hero (name only).",
            "constexpr std::span<const HeroFacetSpec> FacetsFor(HeroId hero) noexcept {",
            "    size_t first = 0;",
            "    while (first < kHeroFacets.size() && kHeroFacets[first].hero < hero)",
            "        ++first;",
            "    size_t last = first;",
            "    while (last < kHeroFacets.size() && kHeroFacets[last].hero == hero)",
            "        ++last;",
            "    return {kHeroFacets.data() + first, last - first};",
            "}",
            "",
            "constexpr const HeroFacetSpec* FindFacet(HeroId hero, uint32_t name_hash) noexcept {",
            "    for (const HeroFacetSpec& f : FacetsFor(hero))",
            "        if (f.name_hash == name_hash) return &f;",
            "    return nullptr;",
            "}",
            "",
            "constexpr const AbilitySpec* FindAbility(AbilityId id) noexcept {",
            "    return detail::BinaryFind(kAbilities, static_cast<uint32_t>(id), [](const AbilitySpec& s) noexcept { return s.id; });",
            "}",
            "",
            "constexpr const HeroSpec* FindHero(HeroId id) noexcept {",
            "    return detail::BinaryFind(kHeroes, static_cast<uint32_t>(id), [](const HeroSpec& s) noexcept { return s.id; });",
            "}",
            "",
            "constexpr const ThreatSpec* FindThreat(BuffId id) noexcept {",
            "    return detail::BinaryFind(kThreats, static_cast<uint32_t>(id), [](const ThreatSpec& s) noexcept { return s.buff_id; });",
            "}",
            "",
            "constexpr int32_t ItemCost(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return s ? static_cast<int32_t>(s->cost) : 0;",
            "}",
            "",
            "// Recipe gold paid upfront (ItemCost of the item_recipe_* item).",
            "constexpr uint16_t RecipeCost(ItemId result) noexcept {",
            "    for (const RecipeSpec& r : kRecipes)",
            "        if (r.result == result) return r.recipe_cost;",
            "    return 0;",
            "}",
            "",
            "// Components of the first recipe alternative (lexicographically",
            "// smallest); use RecipesFor() to enumerate all alternatives.",
            "constexpr std::span<const ItemId> ComponentsOf(ItemId result) noexcept {",
            "    for (const RecipeSpec& r : kRecipes)",
            "        if (r.result == result) return {r.components, r.component_count};",
            "    return {};",
            "}",
            "",
            "// Cheapest full build price: recipe gold + cheapest alternative.",
            "constexpr int32_t BuildCost(ItemId result) noexcept {",
            "    int32_t best = -1;",
            "    for (const RecipeSpec& r : kRecipes) {",
            "        if (r.result != result) continue;",
            "        int32_t total = static_cast<int32_t>(r.recipe_cost);",
            "        for (uint8_t i = 0; i < r.component_count; ++i)",
            "            total += ItemCost(r.components[i]);",
            "        if (best < 0 || total < best) best = total;",
            "    }",
            "    return best < 0 ? 0 : best;",
            "}",
            "",
            "constexpr Enum::SaveKind ItemSaveKinds(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return s ? s->save_kinds : Enum::SaveKind::None;",
            "}",
            "",
            "constexpr Distance ItemPushDistance(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return Distance{s ? s->push_distance : 0.0f};",
            "}",
            "",
            "constexpr Distance ItemSelfPushDistance(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return Distance{s ? s->self_push_distance : 0.0f};",
            "}",
            "",
            "constexpr Enum::SaveKind ThreatCounterMask(BuffId id) noexcept {",
            "    const ThreatSpec* t = FindThreat(id);",
            "    return t ? t->counter_mask : Enum::SaveKind::None;",
            "}",
            "",
            "constexpr Distance TetherBreakRange(BuffId id) noexcept {",
            "    const ThreatSpec* t = FindThreat(id);",
            "    return Distance{t ? t->tether_break_range : 0.0f};",
            "}",
            "",
            "constexpr std::span<const ItemId> LinkensPoppers() noexcept {",
            "    return {kLinkensPoppers.data(), kLinkensPoppers.size()};",
            "}",
            "",
            "constexpr bool IsNuke(const AbilitySpec& spec) noexcept {",
            "    return spec.is_nuke || spec.damage > 0.0f;",
            "}",
            "constexpr bool IsDisable(const AbilitySpec& spec) noexcept {",
            "    return spec.is_stun_or_disable;",
            "}",
            "constexpr bool IsSave(const AbilitySpec& spec) noexcept {",
            "    return spec.is_heal || spec.is_shield || spec.is_mana_restore;",
            "}",
            "constexpr bool IsNuke(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsNuke(*spec);",
            "}",
            "constexpr bool IsDisable(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsDisable(*spec);",
            "}",
            "constexpr bool IsSave(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsSave(*spec);",
            "}",
            "constexpr bool IsNeutralItem(ItemId id) noexcept {",
            "    const ItemSpec* spec = FindItem(id);",
            "    return spec && spec->neutral_tier > 0;",
            "}",
            "constexpr uint8_t NeutralTier(ItemId id) noexcept {",
            "    const ItemSpec* spec = FindItem(id);",
            "    return spec ? spec->neutral_tier : 0u;",
            "}",
            "",
            "} // namespace dota::db",
            "",
        ]
    )

    (out_dir / "game_database.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    return f"items={len(sorted_items)}, abilities={len(sorted_abilities)}, heroes={len(sorted_heroes)}, threats={len(sorted_threats)}, poppers={len(popper_candidates)}"


def write_engine_interfaces_header(
    out_dir: Path, disc: DiscoveryResult
) -> tuple[int, int, int]:
    # Missing dota2dumped input (uninitialized submodule) is warn+skip:
    # never clobber the committed descriptors with an empty file.
    if (
        not disc.engine_interfaces
        and not disc.engine_offsets
        and not disc.engine_buttons
    ):
        fp = out_dir / "engine_interfaces.gen.hpp"
        if fp.is_file():
            print(
                "  [engine_interfaces] WARN: no dota2dumped input, leaving existing header untouched"
            )
            return 0, 0, 0
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — zero hardcoded RVAs/offsets (hash-based descriptors)",
        "",
        '#include "dota/generated/domain_ids.gen.hpp"',
        "#include <cstdint>",
        "",
        "namespace dota::engine {",
        "",
        "template <InterfaceId Id, uint32_t ModuleHash, uint32_t VersionHash>",
        "struct InterfaceDescriptor {",
        "    static constexpr InterfaceId kId = Id;",
        "    static constexpr uint32_t kModuleHash = ModuleHash;",
        "    static constexpr uint32_t kVersionHash = VersionHash;",
        "};",
        "",
        "template <EngineGlobalId Id, uint32_t ModuleHash, uint32_t SymbolHash>",
        "struct GlobalDescriptor {",
        "    static constexpr EngineGlobalId kId = Id;",
        "    static constexpr uint32_t kModuleHash = ModuleHash;",
        "    static constexpr uint32_t kSymbolHash = SymbolHash;",
        "};",
        "",
        "template <InButtonId Id>",
        "struct ButtonDescriptor {",
        "    static constexpr InButtonId kId = Id;",
        "};",
        "",
    ]

    def emit_descriptor_group(
        wrap_ns: str,
        enum_cls: str,
        desc_tpl: str,
        groups: list[tuple[str, list[str]]],
    ) -> int:
        cnt = 0
        lines.append(f"namespace {wrap_ns} {{")
        for sub_ns, names in groups:
            mod_dll = re.sub(r"_dll$", ".dll", sub_ns)
            mod_h = fnv1a_32(mod_dll)
            lines.append(f"    namespace {sub_ns} {{")
            for k in names:
                sym_h = fnv1a_32(k)
                lines.append(
                    f"        using {k} = {desc_tpl}<{enum_cls}::{sub_ns}_{k}, 0x{mod_h:08X}u, 0x{sym_h:08X}u>;"
                )
                cnt += 1
            lines.append(f"    }} // namespace {sub_ns}")
        lines.append(f"}} // namespace {wrap_ns}")
        lines.append("")
        return cnt

    if_cnt = emit_descriptor_group(
        "interfaces", "InterfaceId", "InterfaceDescriptor", disc.engine_interfaces
    )
    off_cnt = emit_descriptor_group(
        "offsets", "EngineGlobalId", "GlobalDescriptor", disc.engine_offsets
    )

    btn_cnt = 0
    if disc.engine_buttons:
        lines.append("namespace buttons {")
        for k in disc.engine_buttons:
            lines.append(f"    using {k} = ButtonDescriptor<InButtonId::{k}>;")
            btn_cnt += 1
        lines.append("} // namespace buttons")
        lines.append("")

    lines.extend(["} // namespace dota::engine", ""])
    (out_dir / "engine_interfaces.gen.hpp").write_text(
        "\n".join(lines), encoding="utf-8"
    )
    return if_cnt, off_cnt, btn_cnt


def write_protobuf_fields_header(
    out_dir: Path, dump_dir: Path | None
) -> tuple[int, int]:
    pb_dirs: list[Path] = []
    if dump_dir:
        for sub in ("sdk/client/_protobuf", "sdk/server/_protobuf"):
            p = dump_dir / sub
            if p.exists():
                pb_dirs.append(p)
    # Missing dump input (fresh worktree without schema-dump/<game>) is
    # warn+skip: never clobber the committed descriptors with an empty file.
    if not pb_dirs:
        fp = out_dir / "protobuf_fields.gen.hpp"
        if fp.is_file():
            print(
                "  [protobuf] WARN: no _protobuf input, leaving existing header untouched"
            )
            return 0, 0
    lines = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py — ALL protobuf message field constants",
        "",
        "namespace dota::proto {",
        "",
    ]

    target_files: dict[str, Path] = {}
    for d in pb_dirs:
        for fp in sorted(d.glob("*.hpp")):
            if fp.name not in target_files:
                target_files[fp.name] = fp

    msg_count = 0
    const_count = 0
    seen_namespaces: set[str] = set()
    for fn in sorted(target_files):
        txt = target_files[fn].read_text(encoding="utf-8", errors="ignore")
        for ns_name, body in re.findall(
            r"namespace\s+(\w+_fields)\s*\{(.*?)\}", txt, re.S
        ):
            if ns_name in seen_namespaces:
                continue
            consts = re.findall(r"constexpr\s+int\s+(\w+)\s*=\s*(-?\d+)\s*;", body)
            if not consts:
                continue
            seen_namespaces.add(ns_name)
            msg_count += 1
            lines.append(f"namespace {ns_name} {{")
            used_c: set[str] = set()
            for cname, cval in consts:
                safe_c = sanitize_ident(cname)
                while safe_c in used_c:
                    safe_c += "_"
                used_c.add(safe_c)
                lines.append(f"    inline constexpr int {safe_c} = {cval};")
                const_count += 1
            lines.append(f"}} // namespace {ns_name}")
            lines.append("")

    lines.extend(["} // namespace dota::proto", ""])
    (out_dir / "protobuf_fields.gen.hpp").write_text("\n".join(lines), encoding="utf-8")
    return msg_count, const_count


# ---------------------------------------------------------------------------
# Schema enum codegen (P0: all domain-useful engine enums, no bloat).
#
# Parses third_party/internal-sdk/**/_enums.jsx (874-875 enums) and emits
# dota::schema_enum::<module>::<Enum> plus a shared:: namespace for enums
# that are member-identical on client and server (suffixed _Client/_Server
# when they differ -- never positional _2). No automatic `using` into
# dota::Enum is generated; tools/schema_enum_aliases.suggested.txt lists
# every FQN with its binding reason for manual curation into
# sdk/include/dota/enum_aliases.hpp.
# ---------------------------------------------------------------------------

# Exact sanitized enum names that must never be emitted, with rationale.
#
# Triage note (codegen increment B1): the engine net-message id enums
# (CLC_Messages / NET_Messages / SVC_Messages / SVC_Messages_LowFrequency)
# were previously denied as "no gameplay use". They are now emitted because
# Net_InterceptPacket / Net_SpoofRecvPacket expose the raw packet stream, so
# plugins need the typed message ids to decode it. They still never
# auto-alias into dota::Enum, so engine naming cannot leak into gameplay code.
# The rows below stay denied with an explicit reason.
SCHEMA_ENUM_DENY_EXACT: dict[str, str] = {
    "PulseTestEnumColor_t": "pulse test fixture, no gameplay meaning",
    "PulseTestEnumFlags_t": "pulse test fixture, no gameplay meaning",
    "PulseTestEnumFlagsAlt_t": "pulse test fixture, no gameplay meaning",
    "PulseTestEnumShape_t": "pulse test fixture, no gameplay meaning",
    "TestInputOutputCombinationsEnum_t": "particles test fixture",
    "DOTA_2013PassportSelectionIndices": "historical event junk, single use",
}

# Sanitized-name prefixes that are never emitted, with rationale.
SCHEMA_ENUM_DENY_PREFIXES: dict[str, str] = {
    "CMsg": "protobuf GC message ids/values (field tables live in protobuf_fields.gen.hpp)",
    "DOTAVisualNovel": "visual-novel presentation glue, no gameplay binding",
}


def sanitize_schema_enum_name(name: str) -> str:
    out = name.replace("::", "_")
    out = re.sub(r"[^A-Za-z0-9_]", "_", out)
    if out and out[0].isdigit():
        out = "_" + out
    if out in CPP_KEYWORDS_AND_MACROS:
        out = out + "_"
    return out


def _parse_schema_enums_file(fp: Path) -> list[tuple[str, str, list[tuple[str, int]]]]:
    """Parse one _enums.hpp. Returns [(name, underlying, [(member, value)])]."""
    txt = fp.read_text(encoding="utf-8", errors="ignore")
    out: list[tuple[str, str, list[tuple[str, int]]]] = []
    for m in re.finditer(
        r"enum\s+(?:class\s+)?([\w:]+)\s*:\s*(\w+)\s*\{(.*?)\};", txt, re.S
    ):
        raw_name, underlying, body = m.group(1), m.group(2), m.group(3)
        members: list[tuple[str, int]] = []
        cur = -1
        seen: set[str] = set()
        for line in body.splitlines():
            line = re.sub(r"//.*$", "", line).strip().rstrip(",").strip()
            if not line:
                continue
            mm = re.match(
                r"^([A-Za-z_]\w*)\s*(?:=\s*(-?(?:0x[0-9A-Fa-f]+|\d+)))?$", line
            )
            if not mm:
                CODEGEN_STATS["skip_schema_enum_member_line"] += 1
                continue
            mname = mm.group(1)
            if mname in seen:
                continue
            seen.add(mname)
            if mm.group(2) is not None:
                cur = int(mm.group(2), 0)
            else:
                cur += 1  # C++ implicit increment (first defaults to 0)
            members.append((mname, cur))
        out.append((raw_name, underlying, members))
    return out


# Normalized emission width: uint32_t when every value fits, else int32_t.
# Falls back to the dump's original width for out-of-32-bit values.
def _schema_enum_width(members: list[tuple[str, int]], original: str) -> str:
    if not members:
        return "uint32_t"
    vals = [v for _, v in members]
    if min(vals) < 0:
        if min(vals) >= -(2**31):
            return "int32_t"
        return original
    if max(vals) <= 0xFFFFFFFF:
        return "uint32_t"
    return original


# Normalized lookup variants for FieldId -> enum binding (strip _t,
# E-prefix, :: / _ separators; case-insensitive).
#
# Separators must normalize identically on both sides: dump comments spell
# nested enums as `CFuncMover::Move_t` while sanitized emission names them
# `CFuncMover_Move_t`. Removing every non-alphanumeric character makes the
# two spellings collide by construction (and keeps plain names stable).
def _schema_enum_norm_variants(name: str) -> list[str]:
    raw = name.replace("::", "_").lower()
    base = re.sub(r"[^a-z0-9]", "", raw)
    out = [base]
    if raw.endswith("_t") and base.endswith("t"):
        out.append(base[:-1])
    if base.startswith("e") and len(base) > 2:
        out.append(base[1:])
        if raw.endswith("_t") and base.endswith("t"):
            out.append(base[1:-1])
    return out


# FQN index for FieldId -> enum binding, built by write_schema_enums().
# norm name -> (FQN, emit_width). Module priority: server, client, shared,
# then the rest alphabetically, so gameplay comments bind gameplay enums.
SCHEMA_ENUM_INDEX: dict[str, tuple[str, str]] = {}
# FQN -> emission width, filled by write_schema_enums() for forward
# declarations in schema_fields.gen.hpp (keeps the umbrella opt-in).
SCHEMA_ENUM_WIDTHS: dict[str, str] = {}


def parse_all_schema_enums(
    repo_root: Path,
) -> tuple[dict[str, list[tuple[str, str, list[tuple[str, int]]]]], Counter]:
    """Parse every third_party/internal-sdk/**/_enums.jsx. Returns module -> enums."""
    modules: dict[str, list[tuple[str, str, list[tuple[str, int]]]]] = {}
    reasons: Counter = Counter()
    for fp in sorted((repo_root / "third_party" / "internal-sdk").glob("*/_enums.hpp")):
        mod = sanitize_ident(fp.parent.name)
        for raw_name, underlying, members in _parse_schema_enums_file(fp):
            name = sanitize_schema_enum_name(raw_name)
            if not members:
                CODEGEN_STATS["schema_enum_denied:empty"] += 1
                reasons["empty"] += 1
                continue
            if name in SCHEMA_ENUM_DENY_EXACT:
                CODEGEN_STATS["schema_enum_denied:exact"] += 1
                reasons["exact:" + name] += 1
                continue
            if any(name.startswith(p) for p in SCHEMA_ENUM_DENY_PREFIXES):
                CODEGEN_STATS["schema_enum_denied:prefix"] += 1
                reasons["prefix"] += 1
                continue
            modules.setdefault(mod, []).append((name, underlying, members))
    return modules, reasons


def write_schema_enums(out_dir: Path, repo_root: Path) -> dict[str, int]:
    """Emit schema_enums_<module>.gen.hpp + umbrella + suggested aliases."""
    global SCHEMA_ENUM_INDEX
    SCHEMA_ENUM_INDEX = {}
    modules, _ = parse_all_schema_enums(repo_root)

    client = {n: (u, m) for n, u, m in modules.get("client", [])}
    server = {n: (u, m) for n, u, m in modules.get("server", [])}
    shared: dict[str, tuple[str, list[tuple[str, int]]]] = {}
    for name in sorted(set(client) & set(server)):
        _, cm = client[name]
        _, sm = server[name]
        if cm == sm:
            shared[name] = (client[name][0], cm)

    per_module: dict[str, list[tuple[str, str, list[tuple[str, int]]]]] = {}
    for mod, enums in modules.items():
        for name, underlying, members in enums:
            if mod == "client" and name in shared:
                continue
            if mod == "server" and name in shared:
                continue
            emit_name = name
            if mod in ("client", "server") and name in client and name in server:
                emit_name = name + ("_Client" if mod == "client" else "_Server")
            width = _schema_enum_width(members, underlying)
            per_module.setdefault(mod, []).append((emit_name, width, members))
    for name in sorted(shared):
        underlying, members = shared[name]
        per_module.setdefault("shared", []).append(
            (name, _schema_enum_width(members, underlying), members)
        )

    # FQN uniqueness is structural (namespace per module); fail loudly on
    # any same-namespace collision instead of emitting broken headers.
    for mod, enums in per_module.items():
        seen_names: set[str] = set()
        for emit_name, _, _ in enums:
            assert emit_name not in seen_names, (
                f"duplicate schema enum {mod}::{emit_name}"
            )
            seen_names.add(emit_name)

    emitted = 0
    umbrella: list[str] = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen_domain_sdk.py - domain-useful engine schema enums.",
        "// No automatic `using` into dota::Enum: curate aliases by hand in",
        "// sdk/include/dota/enum_aliases.hpp (see tools/schema_enum_aliases.suggested.txt).",
        "",
    ]
    for mod in sorted(per_module):
        enums = per_module[mod]
        lines = [
            "#pragma once",
            "",
            f"// Auto-generated by tools/gen_domain_sdk.py - schema enums ({mod}).",
            "",
            "#include <cstdint>",
            "",
            f"namespace dota::schema_enum::{mod} {{",
            "",
        ]
        for emit_name, width, members in sorted(enums):
            lines.append(f"enum class {emit_name} : {width} {{")
            for mname, mval in members:
                lines.append(f"    {mname} = {mval},")
            lines.append("};")
            lines.append(
                f"inline constexpr size_t k{emit_name}MemberCount = {len(members)};"
            )
            lines.append(
                f'static_assert(sizeof({emit_name}) == sizeof({width}), "{emit_name} width");'
            )
            lines.append("")
            emitted += 1
        lines.append(f"}} // namespace dota::schema_enum::{mod}")
        lines.append("")
        (out_dir / f"schema_enums_{mod}.gen.hpp").write_text(
            "\n".join(lines), encoding="utf-8"
        )
        umbrella.append(f'#include "dota/generated/schema_enums_{mod}.gen.hpp"')
    umbrella.extend(["", ""])
    (out_dir / "schema_enums.gen.hpp").write_text("\n".join(umbrella), encoding="utf-8")

    # Binding index (priority order) for write_schema_fields_header().
    ordered_fqns: list[tuple[str, str, str]] = []
    for mod in ["server", "client", "shared"] + sorted(
        m for m in per_module if m not in ("server", "client", "shared")
    ):
        for emit_name, width, _ in sorted(per_module.get(mod, [])):
            ordered_fqns.append((mod, emit_name, width))
    global SCHEMA_ENUM_WIDTHS
    SCHEMA_ENUM_WIDTHS = {}
    for mod, emit_name, width in ordered_fqns:
        fqn = f"dota::schema_enum::{mod}::{emit_name}"
        SCHEMA_ENUM_WIDTHS.setdefault(fqn, width)
        for variant in _schema_enum_norm_variants(emit_name):
            SCHEMA_ENUM_INDEX.setdefault(variant, (fqn, width))

    CODEGEN_STATS["schema_enum_emitted"] = emitted
    denied = sum(
        v for k, v in CODEGEN_STATS.items() if k.startswith("schema_enum_denied")
    )
    CODEGEN_STATS["schema_enum_denied"] = denied

    # Suggested aliases for manual curation (FQN + reason, never auto-used).
    alias_lines = [
        "# Suggested dota::Enum aliases for manual curation into",
        "# sdk/include/dota/enum_aliases.hpp. This file is NEVER included",
        "# by codegen output; promote a line only after human review.",
        "# Format: <FQN>  # <reason>",
        "",
    ]
    for mod in sorted(per_module):
        for emit_name, width, members in sorted(per_module[mod]):
            fqn = f"dota::schema_enum::{mod}::{emit_name}"
            if mod in ("server", "client", "shared"):
                reason = f"gameplay schema enum, {len(members)} members"
            else:
                reason = f"{mod} module enum, {len(members)} members"
            alias_lines.append(f"{fqn}  # {reason}")
    (repo_root / "tools" / "schema_enum_aliases.suggested.txt").write_text(
        "\n".join(alias_lines) + "\n", encoding="utf-8"
    )
    fqns = [
        f"dota::schema_enum::{mod}::{emit_name}"
        for mod in sorted(per_module)
        for emit_name, _, _ in sorted(per_module[mod])
    ]
    return {"emitted": emitted, "denied": denied, "fqns": fqns}


# Keys that must never regress below the committed baseline.
BASELINE_LOWER_KEYS: tuple[str, ...] = (
    "schema_enum_emitted",
    "field_enum_linked",
    "special_canonical",
    "special_deprecated_alias",
    "special_keys_total",
    "schema_fields_total",
    "hero_rich",
)


def collect_baseline_counts(
    disc: DiscoveryResult,
    sch_cnt: int,
    hero_rich: int,
    hero_thin: int,
    enum_stats: dict[str, int],
    hero_sources: Counter | None = None,
) -> dict[str, int]:
    sources = hero_sources or Counter()
    alias_per_alias = {
        k: v
        for k, v in CODEGEN_STATS.items()
        if k.startswith("field_alias_type_mismatch:")
    }
    return {
        "schema_enum_emitted": enum_stats.get("emitted", 0),
        "schema_enum_denied": enum_stats.get("denied", 0),
        "field_enum_linked": CODEGEN_STATS.get("field_enum_linked", 0),
        "field_enum_unlinked": CODEGEN_STATS.get("field_enum_unlinked", 0),
        "field_scalar_alias_linked": CODEGEN_STATS.get("field_scalar_alias_linked", 0),
        "field_array_emitted": CODEGEN_STATS.get("field_array_emitted", 0),
        "blob_trait_emitted": CODEGEN_STATS.get("blob_trait_emitted", 0),
        "string_field_emitted": CODEGEN_STATS.get("string_field_emitted", 0),
        "special_canonical": CODEGEN_STATS.get("special_canonical", 0),
        "special_canonical_noop": CODEGEN_STATS.get("special_canonical_noop", 0),
        "special_canonical_name_skipped": CODEGEN_STATS.get(
            "special_canonical_name_skipped", 0
        ),
        "special_deprecated_alias": CODEGEN_STATS.get("special_deprecated_alias", 0),
        "special_keys_total": len(disc.special_keys),
        "schema_fields_total": sch_cnt,
        "hero_rich": hero_rich,
        "hero_thin": hero_thin,
        # Rich-data provenance: VPK npc_heroes block vs npc_units block
        # (hero-class units outside the playable roster).
        "hero_hero_backed": sources.get("hero", 0),
        "hero_unit_backed": sources.get("unit", 0),
        # Curated scalar-alias fields whose dump wire width changed. Total +
        # per-alias rows; 0 means every curated alias still matches the dump.
        "field_alias_type_mismatch": sum(alias_per_alias.values()),
        **alias_per_alias,
    }


def enrich_schema_enum_aliases(repo_root: Path, bound: dict[str, list[str]]) -> int:
    """Rewrite suggested-alias reasons with FieldId binding info (FQN + reason)."""
    fp = repo_root / "tools" / "schema_enum_aliases.suggested.txt"
    if not fp.is_file():
        return 0
    header = [
        "# Suggested dota::Enum aliases for manual curation into",
        "# sdk/include/dota/enum_aliases.hpp. This file is NEVER included",
        "# by codegen output; promote a line only after human review.",
        "# Format: <FQN>  # <reason>",
        "",
    ]
    fqns: list[str] = []
    for ln in fp.read_text(encoding="utf-8", errors="ignore").splitlines():
        s = ln.strip()
        if s and not s.startswith("#"):
            fqns.append(s.split("#")[0].strip())
    lines = list(header)
    for fqn in sorted(set(fqns)):
        fields = sorted(bound.get(fqn, []))
        if fields:
            shown = ", ".join(fields[:5])
            extra = f" +{len(fields) - 5} more" if len(fields) > 5 else ""
            reason = f"bound by {len(fields)} FieldIds ({shown}{extra})"
        elif ".schema_enum::server::" in fqn or ".schema_enum::shared::" in fqn:
            reason = "gameplay schema enum, no FieldId bound yet"
        elif ".schema_enum::client::" in fqn:
            reason = "client schema enum, no FieldId bound yet"
        else:
            reason = "engine module enum, no FieldId bound yet"
        lines.append(f"{fqn}  # {reason}")
    fp.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return len(fqns)


def write_baseline_files(
    repo_root: Path,
    counts: dict[str, int],
    schema_fqns: list[str],
    update: bool,
) -> None:
    """Seed or refresh codegen baselines; always snapshot the last run."""
    baseline_fp = repo_root / "tools" / "codegen_baseline.json"
    if update or not baseline_fp.is_file():
        baseline_fp.write_text(
            json.dumps(counts, indent=2, sort_keys=True) + "\n", encoding="utf-8"
        )
        print(
            f"  [baseline] {'updated' if update else 'seeded'} "
            f"{baseline_fp.name} ({len(counts)} keys)"
        )
    (repo_root / "tools" / "codegen_last_run.json").write_text(
        json.dumps(counts, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )
    enum_fp = repo_root / "tools" / "schema_enum_baseline.txt"
    if update or not enum_fp.is_file():
        lines = [
            "# Schema enum baseline: every FQN below must keep being emitted.",
            "# New FQNs are reported (not fatal); missing FQNs fail the check.",
            "# Regenerate deliberately with: python tools/gen_domain_sdk.py --update-baseline",
            "",
            *[f for f in sorted(schema_fqns)],
        ]
        enum_fp.write_text("\n".join(lines) + "\n", encoding="utf-8")
        print(f"  [baseline] {'updated' if update else 'seeded'} {enum_fp.name}")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate typed domain classes for Fentanyl SDK."
    )
    parser.add_argument("--out-dir", type=Path, default=None)
    parser.add_argument("--zip", type=Path, default=DEFAULT_ZIP)
    parser.add_argument("--dump-dir", type=Path, default=None)
    parser.add_argument("--dota2dumped-dir", type=Path, default=None)
    parser.add_argument("--vpk-dir", type=Path, default=None)
    parser.add_argument("--lua-lib-dir", type=Path, default=None)
    parser.add_argument(
        "--update-baseline",
        action="store_true",
        help="refresh tools/codegen_baseline.json and tools/schema_enum_baseline.txt",
    )
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    out_dir = (
        args.out_dir
        if args.out_dir
        else (repo_root / "sdk" / "include" / "dota" / "generated")
    )
    out_dir.mkdir(parents=True, exist_ok=True)

    dump_dir = resolve_dump_dir(repo_root, args.dump_dir)
    d2d_dir = resolve_dir(
        repo_root,
        args.dota2dumped_dir,
        Path("dota2dumped-main/hpp"),
        _dota2dumped_candidates(repo_root),
    )
    vpk_dir = resolve_vpk_dir(args.vpk_dir)
    print(
        f"[gen_domain_sdk] dump={dump_dir or 'none'} dota2dumped={d2d_dir or 'none'} "
        f"vpk={vpk_dir or 'none'} wrapper={'yes' if args.zip and args.zip.exists() else 'no'}"
    )
    disc = discover_sources(repo_root, args.zip, dump_dir, vpk_dir)
    discover_engine_descriptors(disc, d2d_dir)

    lua_lib_dir = resolve_lua_lib_dir(repo_root, args.lua_lib_dir)
    lua_db = parse_lua_game_dumps(lua_lib_dir)
    augment_discovery_from_lua(disc, lua_db)
    ids_stats = write_domain_ids(out_dir, disc, lua_db, dump_dir)
    kinds_count = write_special_kinds_header(out_dir, disc)
    enum_stats = write_schema_enums(out_dir, repo_root)
    sch_cnt, field_bound = write_schema_fields_header(out_dir, repo_root, dump_dir)
    enrich_schema_enum_aliases(repo_root, field_bound)
    db_summary = write_game_database_header(out_dir, disc, lua_db)
    item_bases = write_items_header(out_dir, disc)
    ab_cls_cnt, ab_bases, ability_stems = write_abilities_header(out_dir, disc)
    spec_rows, spec_pool = write_ability_specials_header(out_dir, disc)
    buff_cnt = write_buffs_header(out_dir, disc)
    hero_ab_cnt, hero_rich, hero_thin, hero_sources = write_hero_headers(
        out_dir, disc, lua_db, ability_stems
    )
    u_cnt, b_cnt = write_units_buildings_header(out_dir, disc)
    if_cnt, off_cnt, btn_cnt = write_engine_interfaces_header(out_dir, disc)
    pb_msgs, pb_consts = write_protobuf_fields_header(out_dir, dump_dir)
    print(
        f"  + lua_lib={lua_lib_dir or 'fallback'}, schema_fields={sch_cnt}, game_db=({db_summary})"
    )

    hero_engine_names = [h[2] for h in CANONICAL_HEROES] + [
        h[1] for h in disc.extra_heroes
    ]
    if len(hero_engine_names) != hero_rich + hero_thin:
        print(
            "  [heroes] WARN: rich+thin "
            f"({hero_rich}+{hero_thin}) != class count ({len(hero_engine_names)})"
        )

    counts = collect_baseline_counts(
        disc, sch_cnt, hero_rich, hero_thin, enum_stats, hero_sources
    )
    counts["ability_special_rows"] = spec_rows
    counts["ability_special_pool"] = spec_pool
    write_baseline_files(
        repo_root, counts, enum_stats.get("fqns", []), args.update_baseline
    )

    print(
        f"Generated full-game Fentanyl domain SDK in {out_dir}:\n"
        f"  SpecialKeys:    {len(disc.special_keys)} "
        f"(canonical={CODEGEN_STATS['special_canonical']}, "
        f"deprecated_aliases={CODEGEN_STATS['special_deprecated_alias']}, "
        f"unchanged={CODEGEN_STATS['special_canonical_unchanged']}, "
        f"noop={CODEGEN_STATS.get('special_canonical_noop', 0)}, "
        f"name_skipped={CODEGEN_STATS.get('special_canonical_name_skipped', 0)})\n"
        f"  SpecialKinds:   {kinds_count} hashed rows\n"
        f"  AbilitySpecials:{spec_rows} rows / {spec_pool} floats\n"
        f"  SchemaEnums:    {enum_stats.get('emitted', 0)} emitted, "
        f"{enum_stats.get('denied', 0)} denied\n"
        f"  FieldEnumLink:  {counts['field_enum_linked']} linked, "
        f"{counts['field_enum_unlinked']} unlinked, "
        f"{counts['field_scalar_alias_linked']} scalar-alias\n"
        f"  FieldArrays:    {counts['field_array_emitted']} typed "
        f"(indexed/span accessors)\n"
        f"  BlobOverlays:   {counts['blob_trait_emitted']} traits "
        f"(>8B byte overlays)\n"
        f"  StringFields:   {counts['string_field_emitted']} classified\n"
        f"  New enums:      FacetId={ids_stats['facets']} "
        f"(talent_heroes={ids_stats['talent_heroes']}), "
        f"TalentSlot=8, NeutralTier={ids_stats['neutral_tiers']}, "
        f"DamageFlags={ids_stats['damage_flags']}\n"
        f"  Items:          {len(CANONICAL_ITEMS) + len(disc.extra_items)} ({dict(item_bases)})\n"
        f"  Abilities:      {len(CANONICAL_ABILITIES) + len(disc.extra_abilities)} IDs, {ab_cls_cnt + 8} C++ classes ({dict(ab_bases)})\n"
        f"  Heroes:         {len(CANONICAL_HEROES) + len(disc.extra_heroes)} classes (+{hero_ab_cnt} hero->ability getters, rich={hero_rich} thin={hero_thin})\n"
        f"  HeroData:       hero_block={hero_sources.get('hero', 0)} unit_block={hero_sources.get('unit', 0)} no_data={hero_thin}\n"
        f"  Buffs/Modifiers:{buff_cnt} structs / {len(CANONICAL_BUFFS) + len(disc.extra_buffs)} BuffIds\n"
        f"  Units/Buildings:{u_cnt} units + {b_cnt} buildings\n"
        f"  Engine/Dumped:  {if_cnt} interfaces, {off_cnt} offsets, {btn_cnt} buttons\n"
        f"  Protobufs:      {pb_msgs} messages ({pb_consts} field constants)"
    )
    if CODEGEN_STATS:
        print("  Skipped schema inputs (no silent drops - counted here):")
        for key in sorted(CODEGEN_STATS):
            if key.startswith(("skip_", "recipe_", "field_dump")):
                print(f"    {key}: {CODEGEN_STATS[key]}")


if __name__ == "__main__":
    main()
