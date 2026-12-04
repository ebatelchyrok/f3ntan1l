#!/usr/bin/env python3
"""
Code generator for Fentanyl Omni-SDK C++20 enums & constants.
Sources:
  1. third_party/internal-sdk schema structs (C_DOTABaseAbility*, C_DOTA_Item*)
  2. source2-dump client.txt (optional, if available on disk)
  3. wrapper-master.zip Enums / dump_mod_names.json (optional)
  4. source2-dump/vscript-api/lua_server_enums.json (versioned gameplay enums)
  5. Built-in fallback definitions for offline reproducibility
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
import zipfile
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

REPO_ROOT = Path(__file__).resolve().parents[2]


from lib.fentanyl_paths import env_path as _env_path
from lib.fentanyl_paths import is_dump_dir as _is_dump_dir
from lib.fentanyl_paths import newest_dump_dir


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

FALLBACK_MODIFIER_FUNCTIONS: list[tuple[str, int]] = [
    ("MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE", 0),
    ("MODIFIER_PROPERTY_BASEATTACK_BONUSDAMAGE", 4),
    ("MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT", 16),
    ("MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE", 20),
    ("MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT", 33),
    ("MODIFIER_PROPERTY_COOLDOWN_REDUCTION_CONSTANT", 35),
    ("MODIFIER_PROPERTY_MANACOST_REDUCTION_CONSTANT", 36),
    ("MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE", 47),
    ("MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE", 63),
    ("MODIFIER_PROPERTY_STATUS_RESISTANCE_STACKING", 70),
    ("MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS", 77),
    ("MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS", 85),
    ("MODIFIER_PROPERTY_HEALTH_BONUS", 96),
    ("MODIFIER_PROPERTY_MANA_BONUS", 97),
    ("MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING", 114),
    ("MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE", 128),
    ("MODIFIER_PROPERTY_MANACOST_PERCENTAGE", 133),
    ("MODIFIER_PROPERTY_MAGICAL_CONSTANT_BLOCK", 145),
    ("MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK", 146),
    ("MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK", 151),
    ("MODIFIER_FUNCTION_LAST", 420),
    ("MODIFIER_FUNCTION_INVALID", 65535),
]

FALLBACK_GAME_ACTIVITIES: list[tuple[str, int]] = [
    ("ACT_DOTA_IDLE", 1500),
    ("ACT_DOTA_IDLE_RARE", 1501),
    ("ACT_DOTA_RUN", 1502),
    ("ACT_DOTA_ATTACK", 1503),
    ("ACT_DOTA_ATTACK2", 1504),
    ("ACT_DOTA_ATTACK_EVENT", 1505),
    ("ACT_DOTA_DIE", 1506),
    ("ACT_DOTA_FLINCH", 1507),
    ("ACT_DOTA_FLAIL", 1508),
    ("ACT_DOTA_DISABLED", 1509),
    ("ACT_DOTA_CAST_ABILITY_1", 1510),
    ("ACT_DOTA_CAST_ABILITY_2", 1511),
    ("ACT_DOTA_CAST_ABILITY_3", 1512),
    ("ACT_DOTA_CAST_ABILITY_4", 1513),
    ("ACT_DOTA_CAST_ABILITY_5", 1514),
    ("ACT_DOTA_CAST_ABILITY_6", 1515),
    ("ACT_DOTA_CHANNEL_ABILITY_1", 1520),
    ("ACT_DOTA_CHANNEL_ABILITY_2", 1521),
    ("ACT_DOTA_CHANNEL_ABILITY_3", 1522),
    ("ACT_DOTA_CHANNEL_ABILITY_4", 1523),
    ("ACT_DOTA_CHANNEL_ABILITY_5", 1524),
    ("ACT_DOTA_CHANNEL_ABILITY_6", 1525),
    ("ACT_DOTA_SPAWN", 1534),
    ("ACT_DOTA_TELEPORT", 1545),
    ("ACT_DOTA_TELEPORT_END", 1546),
]

CURATED_MODIFIERS: list[str] = [
    "modifier_stunned",
    "modifier_silence",
    "modifier_rooted",
    "modifier_disarmed",
    "modifier_hexed",
    "modifier_invisible",
    "modifier_invulnerable",
    "modifier_black_king_bar_immune",
    "modifier_item_sphere_target",
    "modifier_item_lotus_orb_active",
    "modifier_item_aeon_disk_buff",
    "modifier_item_glimmer_cape_fade",
    "modifier_item_solar_crest_armor_addition",
    "modifier_item_crimson_guard_extra",
    "modifier_item_pipe_barrier",
    "modifier_eul_cyclone",
    "modifier_wind_waker",
    "modifier_teleporting",
    "modifier_fountain_aura_buff",
    "modifier_truesight",
    "modifier_smoke_of_deceit",
    "modifier_rune_doubledamage",
    "modifier_rune_haste",
    "modifier_rune_arcane",
    ("modifier_abaddon_aphotic_shield"),
    ("modifier_dazzle_shallow_grave"),
    ("modifier_oracle_false_promise_timer"),
    ("modifier_oracle_fates_edict"),
    ("modifier_obsidian_destroyer_astral_imprisonment_prison"),
    ("modifier_shadow_demon_disruption"),
]

CURATED_ABILITIES: list[str] = [
    "item_blink",
    "item_overwhelming_blink",
    "item_swift_blink",
    "item_arcane_blink",
    "item_force_staff",
    "item_hurricane_pike",
    "item_glimmer_cape",
    "item_cyclone",
    "item_wind_waker",
    "item_lotus_orb",
    "item_black_king_bar",
    "item_sheepstick",
    "item_orchid",
    "item_bloodthorn",
    "item_rod_of_atos",
    "item_gungir",
    "item_abyssal_blade",
    "item_dagon",
    "item_dagon_5",
    "item_ethereal_blade",
    "item_mekansm",
    "item_guardian_greaves",
    "item_pipe",
    "item_crimson_guard",
    "item_solar_crest",
    "item_pavise",
    "item_shivas_guard",
    "item_spirit_vessel",
]


# Reviewed VScript group -> public dota::Enum class mapping.  Keeping this
# explicit avoids guessing how engine acronyms such as DOTA/HUD/XP should case.
VSCRIPT_ENUM_CLASS_NAMES: dict[str, str] = {
    "ABILITY_TYPES": "AbilityTypes",
    "AbilityLearnResult_t": "AbilityLearnResult",
    "AttributeDerivedStats": "AttributeDerivedStats",
    "Attributes": "Attributes",
    "DAMAGE_TYPES": "DamageTypes",
    "DOTAAbilitySpeakTrigger_t": "AbilitySpeakTrigger",
    "DOTADamageFlag_t": "DamageFlag",
    "DOTAHUDVisibility_t": "HudVisibility",
    "DOTAInventoryFlags_t": "InventoryFlags",
    "DOTALimits_t": "Limits",
    "DOTAMinimapEvent_t": "MinimapEvent",
    "DOTAModifierAttribute_t": "ModifierAttribute",
    "DOTAMusicStatus_t": "MusicStatus",
    "DOTAProjectileAttachment_t": "ProjectileAttachment",
    "DOTAScriptInventorySlot_t": "ScriptInventorySlot",
    "DOTASlotType_t": "SlotType",
    "DOTASpeechType_t": "SpeechType",
    "DOTATeam_t": "Team",
    "DOTAUnitAttackCapability_t": "UnitAttackCapability",
    "DOTAUnitMoveCapability_t": "UnitMoveCapability",
    "DOTA_ABILITY_BEHAVIOR": "AbilityBehavior",
    "DOTA_GameState": "GameState",
    "DOTA_HeroPickState": "HeroPickState",
    "DOTA_MOTION_CONTROLLER_PRIORITY": "MotionControllerPriority",
    "DOTA_RUNES": "Runes",
    "DOTA_SHOP_TYPE": "ShopType",
    "DOTA_UNIT_TARGET_FLAGS": "UnitTargetFlags",
    "DOTA_UNIT_TARGET_TEAM": "UnitTargetTeam",
    "DOTA_UNIT_TARGET_TYPE": "UnitTargetType",
    "DamageCategory_t": "DamageCategory",
    "DotaDefaultUIElement_t": "DefaultUiElement",
    "EDOTA_ModifyGold_Reason": "ModifyGoldReason",
    "EDOTA_ModifyXP_Reason": "ModifyXpReason",
    "EShareAbility": "ShareAbility",
    "GameActivity_t": "GameActivity",
    "LuaModifierType": "LuaModifierType",
    "ParticleAttachment_t": "ParticleAttachment",
    "UnitFilterResult": "UnitFilterResult",
    "attackfail": "AttackFail",
    "modifierfunction": "ModifierFunction",
    "modifierpriority": "ModifierPriority",
    "modifierremove": "ModifierRemove",
    "modifierstate": "ModifierState",
    "quest_text_replace_values_t": "QuestTextReplaceValues",
    "subquest_text_replace_values_t": "SubquestTextReplaceValues",
}

# Only these explicitly approved _Unscoped families are gameplay enums.  The
# remaining ACT_*/AE_*/FCVAR_*/DMG_* and miscellaneous Source leftovers stay out.
VSCRIPT_UNSCOPED_RULES: tuple[tuple[str, str, str], ...] = (
    ("DOTA_UNIT_ORDER_*", "DOTA_UNIT_ORDER_", "UnitOrder"),
    ("UF_*", "UF_", "UnitFilterResult"),
    ("DAMAGE_TYPE_*", "DAMAGE_TYPE_", "DamageType"),
    ("DOTA_DAMAGE_FLAG_*", "DOTA_DAMAGE_FLAG_", "DamageFlag"),
    ("OVERHEAD_ALERT_*", "OVERHEAD_ALERT_", "OverheadAlert"),
    ("PATTACH_*", "PATTACH_", "ParticleAttachment"),
)

# Same keyword/macro hygiene as the schema-enum generator.  A suffix is the
# project convention and preserves the Lua spelling as far as C++ permits.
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


@dataclass(frozen=True)
class VScriptGroup:
    source: str
    enum_class: str
    entries: tuple[tuple[str, int], ...]


@dataclass(frozen=True)
class VScriptSelection:
    emitted: tuple[VScriptGroup, ...]
    held: tuple[tuple[str, str], ...]
    covered: tuple[tuple[str, str], ...]
    skipped_unscoped: int


FRIENDLY_MODIFIER_ALIASES: tuple[tuple[str, str], ...] = (
    ("PreAttackBonusDamage", "MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE"),
    ("BaseAttackBonusDamage", "MODIFIER_PROPERTY_BASEATTACK_BONUSDAMAGE"),
    ("MovespeedBonusConstant", "MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT"),
    ("MovespeedBonusPercentage", "MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE"),
    ("AttackSpeedBonusConstant", "MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT"),
    ("CooldownReductionConstant", "MODIFIER_PROPERTY_COOLDOWN_REDUCTION_CONSTANT"),
    ("CooldownPercentage", "MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE"),
    ("ManaCostReductionConstant", "MODIFIER_PROPERTY_MANACOST_REDUCTION_CONSTANT"),
    ("ManaCostPercentage", "MODIFIER_PROPERTY_MANACOST_PERCENTAGE"),
    ("PhysicalArmorBonus", "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS"),
    ("MagicalResistanceBonus", "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS"),
    ("HealthBonus", "MODIFIER_PROPERTY_HEALTH_BONUS"),
    ("ManaBonus", "MODIFIER_PROPERTY_MANA_BONUS"),
    ("SpellAmplifyPercentage", "MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE"),
    ("CastRangeBonusStacking", "MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING"),
    ("StatusResistanceStacking", "MODIFIER_PROPERTY_STATUS_RESISTANCE_STACKING"),
    ("IncomingDamagePercentage", "MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE"),
    ("TotalConstantBlock", "MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK"),
    ("PhysicalConstantBlock", "MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK"),
    ("MagicalConstantBlock", "MODIFIER_PROPERTY_MAGICAL_CONSTANT_BLOCK"),
    ("Invalid", "MODIFIER_FUNCTION_INVALID"),
)

FRIENDLY_ACTIVITY_ALIASES: tuple[tuple[str, str], ...] = (
    ("Idle", "ACT_DOTA_IDLE"),
    ("Run", "ACT_DOTA_RUN"),
    ("Attack", "ACT_DOTA_ATTACK"),
    ("Attack2", "ACT_DOTA_ATTACK2"),
    ("CastAbility1", "ACT_DOTA_CAST_ABILITY_1"),
    ("CastAbility2", "ACT_DOTA_CAST_ABILITY_2"),
    ("CastAbility3", "ACT_DOTA_CAST_ABILITY_3"),
    ("CastAbility4", "ACT_DOTA_CAST_ABILITY_4"),
    ("CastAbility5", "ACT_DOTA_CAST_ABILITY_5"),
    ("CastAbility6", "ACT_DOTA_CAST_ABILITY_6"),
    ("Teleport", "ACT_DOTA_TELEPORT"),
)


def parse_ts_enum(text: str) -> list[tuple[str, int]]:
    out: list[tuple[str, int]] = []
    seen_vals: set[int] = set()
    seen_names: set[str] = set()
    auto_val = 0
    for raw_line in text.splitlines():
        line = re.sub(r"//.*", "", raw_line).strip().rstrip(",")
        if not line or "enum " in line or line in ("{", "}"):
            continue
        m = re.match(
            r"^([A-Za-z_][A-Za-z0-9_]*)\s*(?:=\s*(-?(?:0x[0-9A-Fa-f]+|\d+)))?$", line
        )
        if not m:
            continue
        name = m.group(1)
        if name in seen_names:
            continue
        val = int(m.group(2), 0) if m.group(2) is not None else auto_val
        auto_val = val + 1
        seen_names.add(name)
        seen_vals.add(val)
        out.append((name, val))
    return out


def parse_client_txt_enum(text: str, enum_name: str) -> list[tuple[str, int]]:
    m = re.search(
        rf"enum\s+(?:class\s+)?{re.escape(enum_name)}\b.*?\{{(.*?)\}}", text, re.S
    )
    if not m:
        return []
    return parse_ts_enum(m.group(1))


def parse_dump_enum(dump_dir: Path | None, enum_name: str) -> list[tuple[str, int]]:
    """Read a schema enum from the dump's generated *_enums.hpp, not a fallback table."""
    if not dump_dir:
        return []
    for root_name in ("internal-sdk", "sdk"):
        root = dump_dir / root_name
        if not root.is_dir():
            continue
        for hpp in sorted(root.glob("*/_enums.hpp")):
            text = hpp.read_text(encoding="utf-8", errors="ignore")
            found = parse_client_txt_enum(text, enum_name)
            if found:
                return found
    return []


def sanitize_ident(s: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", s)
    if s and s[0].isdigit():
        s = "_" + s
    if s in CPP_KEYWORDS_AND_MACROS:
        s += "_"
    return s


def _parse_vscript_entries(
    group: str,
    raw_entries: object,
    selected_prefixes: tuple[str, ...] | None = None,
) -> tuple[tuple[tuple[str, int], ...], int]:
    if not isinstance(raw_entries, list) or not raw_entries:
        raise ValueError(f"VScript group {group!r} must be a non-empty list")

    entries: list[tuple[str, int]] = []
    seen_names: set[str] = set()
    seen_emit_names: set[str] = set()
    skipped = 0
    for index, raw in enumerate(raw_entries):
        where = f"VScript group {group!r} entry {index}"
        if not isinstance(raw, dict):
            raise ValueError(f"{where}: expected an object with key/value")
        keys = set(raw)
        if keys not in ({"key", "value"}, {"description", "key", "value"}):
            raise ValueError(f"{where}: unsupported shape {sorted(keys)}")
        name = raw["key"]
        if not isinstance(name, str) or not name:
            raise ValueError(f"{where}: key must be a non-empty string")
        if name in seen_names:
            raise ValueError(f"{where}: duplicate key {name!r}")
        seen_names.add(name)

        if selected_prefixes is not None and not name.startswith(selected_prefixes):
            skipped += 1
            continue

        raw_value = raw["value"]
        if type(raw_value) is int:
            value = raw_value
        elif (
            isinstance(raw_value, dict)
            and set(raw_value) == {"value"}
            and type(raw_value["value"]) is int
        ):
            value = raw_value["value"]
        else:
            raise ValueError(f'{where}: value must be an int or {{"value": int}}')
        if not -(1 << 31) <= value < (1 << 31):
            raise ValueError(f"{where}: value {value} is outside int32_t")

        emit_name = sanitize_ident(name)
        if not emit_name or emit_name[0].isdigit():
            raise ValueError(f"{where}: key does not produce a C++ identifier")
        if emit_name in seen_emit_names:
            raise ValueError(f"{where}: sanitized enumerator collision {emit_name!r}")

        seen_emit_names.add(emit_name)
        entries.append((name, value))
    return tuple(entries), skipped


def load_vscript_groups(
    repo_root: Path,
) -> tuple[dict[str, tuple[tuple[str, int], ...]], int]:
    manifest_path = repo_root / "source2-dump" / "vscript-api" / "lua_server_enums.json"
    with manifest_path.open("r", encoding="utf-8-sig") as f:
        manifest = json.load(f)
    if not isinstance(manifest, dict) or not manifest:
        raise ValueError(f"{manifest_path}: expected a non-empty group object")

    groups: dict[str, tuple[tuple[str, int], ...]] = {}
    skipped_unscoped = 0
    for group, raw_entries in sorted(manifest.items()):
        if not isinstance(group, str) or not group:
            raise ValueError(f"{manifest_path}: group names must be non-empty strings")
        if group == "_Unscoped":
            prefixes = tuple(prefix for _, prefix, _ in VSCRIPT_UNSCOPED_RULES)
            entries, skipped = _parse_vscript_entries(group, raw_entries, prefixes)
            skipped_unscoped += skipped
            for label, prefix, enum_class in VSCRIPT_UNSCOPED_RULES:
                selected = tuple(
                    (name, value) for name, value in entries if name.startswith(prefix)
                )
                if not selected:
                    continue
                source = f"_Unscoped::{label}"
                groups[source] = selected
            continue

        entries, _ = _parse_vscript_entries(group, raw_entries)
        groups[group] = entries
    return groups, skipped_unscoped


def load_sources(
    repo_root: Path,
    zip_path: Path | None,
    client_txt: Path | None,
    dump_dir: Path | None = None,
):
    mod_funcs: list[tuple[str, int]] = []
    activities: list[tuple[str, int]] = []
    mod_names: list[str] = list(CURATED_MODIFIERS)
    ability_names: list[str] = list(CURATED_ABILITIES)

    if client_txt and client_txt.exists():
        txt = client_txt.read_text(encoding="utf-8", errors="ignore")
        mod_funcs = parse_client_txt_enum(txt, "modifierfunction")
        activities = parse_client_txt_enum(txt, "GameActivity_t")

    resolved_dump_early = dump_dir or newest_dump_dir(repo_root)
    if not mod_funcs:
        mod_funcs = parse_dump_enum(resolved_dump_early, "modifierfunction")
    if not activities:
        activities = parse_dump_enum(resolved_dump_early, "GameActivity_t")

    if zip_path and zip_path.exists():
        with zipfile.ZipFile(zip_path) as zf:
            names = set(zf.namelist())
            if (
                not mod_funcs
                and "wrapper-master/wrapper/Enums/EModifierfunction.ts" in names
            ):
                mod_funcs = parse_ts_enum(
                    zf.read("wrapper-master/wrapper/Enums/EModifierfunction.ts").decode(
                        "utf-8", "ignore"
                    )
                )
            if (
                not activities
                and "wrapper-master/wrapper/Enums/GameActivity.ts" in names
            ):
                activities = parse_ts_enum(
                    zf.read("wrapper-master/wrapper/Enums/GameActivity.ts").decode(
                        "utf-8", "ignore"
                    )
                )
            if "wrapper-master/tools/dumps/dump_mod_names.json" in names:
                try:
                    raw_mods = json.loads(
                        zf.read(
                            "wrapper-master/tools/dumps/dump_mod_names.json"
                        ).decode("utf-8", "ignore")
                    )
                    seen_m = set(mod_names)
                    for entry in raw_mods:
                        if (
                            isinstance(entry, list)
                            and entry
                            and isinstance(entry[0], str)
                        ):
                            mname = entry[0]
                            if (
                                mname.startswith("modifier_")
                                and mname not in seen_m
                                and len(mod_names) < 800
                            ):
                                seen_m.add(mname)
                                mod_names.append(mname)
                except Exception:
                    pass

    resolved_dump = dump_dir or newest_dump_dir(repo_root)
    dump_roots: list[Path] = []
    if resolved_dump:
        dump_roots.append(resolved_dump)
    third_party = repo_root / "third_party"
    if third_party != resolved_dump:
        dump_roots.append(third_party)

    client_dirs: list[Path] = []
    for dump_root in dump_roots:
        for module_name in ("client", "server"):
            c_dir = dump_root / "internal-sdk" / module_name
            if c_dir.exists() and c_dir not in client_dirs:
                client_dirs.append(c_dir)
            elif (dump_root / module_name).exists() and (
                dump_root / module_name
            ) not in client_dirs:
                client_dirs.append(dump_root / module_name)

    seen_a = set(ability_names)
    for c_dir in client_dirs:
        for scan_dir in (c_dir / "structs", c_dir):
            if not scan_dir.exists():
                continue
            for pattern in ("C_DOTA_Ability_*.hpp", "CDOTA_Ability_*.hpp"):
                prefix = (
                    "C_DOTA_Ability_" if pattern.startswith("C_") else "CDOTA_Ability_"
                )
                for p in sorted(scan_dir.glob(pattern)):
                    stem = p.stem[len(prefix) :].lower()
                    if stem and stem not in seen_a:
                        seen_a.add(stem)
                        ability_names.append(stem)

    if not mod_funcs:
        mod_funcs = FALLBACK_MODIFIER_FUNCTIONS
    if not activities:
        activities = FALLBACK_GAME_ACTIVITIES

    return mod_funcs, activities, mod_names, ability_names


def find_alias_target(entries: list[tuple[str, int]], exact_name: str) -> str | None:
    for n, _ in entries:
        if n == exact_name:
            return n
    return None


def _eval_int_expr(expr: str, values: dict[str, int | None]) -> int | None:
    expr = expr.strip()
    expr = re.sub(r"(?<=\d)(?:u|l|ul|lu|ll|ull|llu)\b", "", expr, flags=re.I)
    while expr.startswith("(") and expr.endswith(")"):
        expr = expr[1:-1].strip()
    if expr in values:
        return values[expr]
    if re.fullmatch(r"-?(?:0[xX][0-9A-Fa-f]+|\d+)", expr):
        return int(expr, 0)
    if expr.startswith("-") and re.fullmatch(r"(?:0[xX][0-9A-Fa-f]+|\d+)", expr[1:]):
        return -int(expr[1:], 0)
    if "<<" in expr:
        left, right = expr.split("<<", 1)
        lhs = _eval_int_expr(left, values)
        rhs = _eval_int_expr(right, values)
        if lhs is not None and rhs is not None and rhs >= 0:
            return lhs << rhs
    return None


def _parse_enum_classes(
    text: str, wanted: set[str]
) -> dict[str, dict[str, int | None]]:
    clean = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    clean = re.sub(r"//[^\n]*", "", clean)
    out: dict[str, dict[str, int | None]] = {}
    for match in re.finditer(
        r"enum\s+class\s+([A-Za-z_]\w*)\s*:\s*[^\{]+\{(.*?)\};",
        clean,
        re.S,
    ):
        name = match.group(1)
        if name not in wanted:
            continue
        members: dict[str, int | None] = {}
        next_value = 0
        for member in re.finditer(
            r"([A-Za-z_]\w*)\s*(?:=\s*([^,}\n]+))?\s*(?:,|$)",
            match.group(2),
        ):
            member_name = member.group(1)
            expr = member.group(2)
            value = _eval_int_expr(expr, members) if expr is not None else next_value
            members[member_name] = value
            if value is not None:
                next_value = value + 1
        out[name] = members
    return out


def _load_existing_enum_data(
    repo_root: Path,
    mod_funcs: list[tuple[str, int]],
    activities: list[tuple[str, int]],
) -> tuple[dict[str, dict[str, int | None]], set[str], set[str]]:
    types_text = (repo_root / "sdk" / "include" / "dota" / "types.hpp").read_text(
        encoding="utf-8"
    )
    start = types_text.find("namespace Enum {")
    end = types_text.find("} // namespace Enum", start)
    if start < 0 or end < 0:
        raise ValueError("types.hpp: missing dota::Enum block")
    wanted = {
        "TeamNum",
        "ModifierState",
        "AbilityBehavior",
        "ParticleAttachment",
        "InventorySlot",
        "UnitOrder",
        "GameState",
        "ShopType",
        "RuneType",
        "Attribute",
        "DamageType",
        "AttackCapability",
        "TargetTeam",
        "TargetType",
        "TargetFlags",
    }
    enums = _parse_enum_classes(types_text[start:end], wanted)

    domain_text = (
        repo_root / "sdk" / "include" / "dota" / "generated" / "domain_ids.gen.hpp"
    ).read_text(encoding="utf-8")
    enums.update(_parse_enum_classes(domain_text, {"DamageFlags"}))

    mod_values = {sanitize_ident(name): value for name, value in mod_funcs}
    for alias, target in FRIENDLY_MODIFIER_ALIASES:
        if target in mod_values:
            mod_values[alias] = mod_values[target]
    activity_values = {sanitize_ident(name): value for name, value in activities}
    for alias, target in FRIENDLY_ACTIVITY_ALIASES:
        if target in activity_values:
            activity_values[alias] = activity_values[target]
    enums["ModifierFunction"] = mod_values
    enums["GameActivity"] = activity_values
    enums["ForcedType"] = {
        "None": 0,
        "Minimap": 1,
        "Portrait": 2,
        "OnCursor": 3,
        "Alt": 4,
    }
    enums["RoshanLocation"] = {"TopPit": 0, "BotPit": 1}
    enums["SkillShotType"] = {
        "None": 0,
        "Circle": 1,
        "Line": 2,
        "Cone": 3,
        "AreaOfEffect": 4,
    }
    members = {member for values in enums.values() for member in values}
    return enums, set(enums), members


def _scan_committed_assignments(
    repo_root: Path,
    out_path: Path,
    wanted_names: set[str],
) -> dict[str, dict[int, str]]:
    assignments: dict[str, dict[int, str]] = {}
    out_resolved = out_path.resolve()
    for path in sorted((repo_root / "sdk" / "include" / "dota").rglob("*.hpp")):
        if path.resolve() == out_resolved:
            continue
        text = path.read_text(encoding="utf-8", errors="ignore")
        text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        for match in re.finditer(
            r"^\s*([A-Za-z_]\w*)\s*=\s*(-?(?:0[xX][0-9A-Fa-f]+|\d+))[uUlL]*\s*,?",
            text,
            re.M,
        ):
            name = match.group(1)
            if name not in wanted_names:
                continue
            value = int(match.group(2), 0)
            assignments.setdefault(name, {}).setdefault(
                value, path.relative_to(repo_root).as_posix()
            )
    return assignments


SEMANTIC_PREFIXES: dict[str, tuple[str, str]] = {
    "Attributes": ("Attribute", "DOTA_ATTRIBUTE_"),
    "DAMAGE_TYPES": ("DamageType", "DAMAGE_TYPE_"),
    "DOTADamageFlag_t": ("DamageFlags", "DOTA_DAMAGE_FLAG_"),
    "DOTA_GameState": ("GameState", "DOTA_GAMERULES_STATE_"),
    "DOTA_RUNES": ("RuneType", "DOTA_RUNE_"),
    "DOTA_SHOP_TYPE": ("ShopType", "DOTA_SHOP_"),
    "DOTA_UNIT_TARGET_FLAGS": ("TargetFlags", "DOTA_UNIT_TARGET_FLAG_"),
    "DOTA_UNIT_TARGET_TEAM": ("TargetTeam", "DOTA_UNIT_TARGET_TEAM_"),
    "DOTA_UNIT_TARGET_TYPE": ("TargetType", "DOTA_UNIT_TARGET_"),
    "DOTAUnitAttackCapability_t": ("AttackCapability", "DOTA_UNIT_CAP_"),
    "DOTATeam_t": ("TeamNum", "DOTA_TEAM_"),
    "DOTA_ABILITY_BEHAVIOR": ("AbilityBehavior", "DOTA_ABILITY_BEHAVIOR_"),
    "ParticleAttachment_t": ("ParticleAttachment", "PATTACH_"),
    "modifierstate": ("ModifierState", "MODIFIER_STATE_"),
    "_Unscoped::DOTA_UNIT_ORDER_*": ("UnitOrder", "DOTA_UNIT_ORDER_"),
}

SEMANTIC_ALIASES: dict[str, dict[str, str]] = {
    "DOTADamageFlag_t": {
        "DOTA_DAMAGE_FLAG_BYPASSES_BLOCK": "BypassesPhysicalBlock",
    },
    "DOTAUnitAttackCapability_t": {
        "DOTA_UNIT_CAP_NO_ATTACK": "None",
        "DOTA_UNIT_CAP_MELEE_ATTACK": "Melee",
        "DOTA_UNIT_CAP_RANGED_ATTACK": "Ranged",
        "DOTA_UNIT_CAP_RANGED_ATTACK_DIRECTIONAL": "Directional",
    },
    "DOTATeam_t": {
        "DOTA_TEAM_GOODGUYS": "Radiant",
        "DOTA_TEAM_BADGUYS": "Dire",
        "DOTA_TEAM_NEUTRALS": "Neutral",
    },
    "DOTAScriptInventorySlot_t": {
        **{f"DOTA_ITEM_SLOT_{i}": f"Slot{i}" for i in range(1, 7)},
        "DOTA_ITEM_SLOT_7": "Backpack1",
        "DOTA_ITEM_SLOT_8": "Backpack2",
        **{f"DOTA_STASH_SLOT_{i}": f"Stash{i}" for i in range(1, 7)},
    },
}
SEMANTIC_PREFIXES["DOTAScriptInventorySlot_t"] = ("InventorySlot", "")


def _norm_name(name: str) -> str:
    return re.sub(r"[^A-Za-z0-9]", "", name).lower()


def _identity_conflicts(
    entries: tuple[tuple[str, int], ...],
    committed: list[tuple[str, int]],
) -> list[str]:
    values = dict(committed)
    return [
        f"{name}: manifest={value} committed={values[name]}"
        for name, value in entries
        if name in values and values[name] != value
    ]


def _exact_conflicts(
    entries: tuple[tuple[str, int], ...],
    assignments: dict[str, dict[int, str]],
    repo_root: Path,
) -> list[str]:
    conflicts: list[str] = []
    for name, value in entries:
        for committed_value, location in sorted(assignments.get(name, {}).items()):
            if committed_value == value:
                continue
            try:
                location = Path(location).relative_to(repo_root).as_posix()
            except ValueError:
                pass
            conflicts.append(
                f"{name}: manifest={value} committed={committed_value} ({location})"
            )
    return conflicts


def _semantic_conflicts(
    source: str,
    entries: tuple[tuple[str, int], ...],
    enums: dict[str, dict[str, int | None]],
) -> list[str]:
    if source not in SEMANTIC_PREFIXES:
        return []
    enum_class, prefix = SEMANTIC_PREFIXES[source]
    committed = enums.get(enum_class, {})
    by_norm = {_norm_name(name): (name, value) for name, value in committed.items()}
    aliases = SEMANTIC_ALIASES.get(source, {})
    conflicts: list[str] = []
    for name, value in entries:
        target = aliases.get(name)
        if target is None:
            target = name[len(prefix) :] if prefix and name.startswith(prefix) else name
        match = by_norm.get(_norm_name(target))
        if match is None:
            continue
        target, committed_value = match
        if committed_value is not None and committed_value != value:
            conflicts.append(
                f"{name}: manifest={value} {enum_class}::{target}={committed_value}"
            )
    return conflicts


def _describe_conflicts(conflicts: list[str]) -> str:
    shown = conflicts[:3]
    suffix = (
        f" (+{len(conflicts) - len(shown)} more)" if len(conflicts) > len(shown) else ""
    )
    return "; ".join(shown) + suffix


def select_vscript_groups(
    repo_root: Path,
    out_path: Path,
    mod_funcs: list[tuple[str, int]],
    activities: list[tuple[str, int]],
) -> VScriptSelection:
    raw_groups, skipped_unscoped = load_vscript_groups(repo_root)
    enums, existing_classes, existing_members = _load_existing_enum_data(
        repo_root, mod_funcs, activities
    )
    wanted_names = {name for entries in raw_groups.values() for name, _ in entries}
    assignments = _scan_committed_assignments(repo_root, out_path, wanted_names)
    unscoped_classes = {
        f"_Unscoped::{label}": enum_class
        for label, _, enum_class in VSCRIPT_UNSCOPED_RULES
    }

    held: list[tuple[str, str]] = []
    covered: list[tuple[str, str]] = []
    candidates: list[VScriptGroup] = []
    for source, entries in sorted(raw_groups.items()):
        if source == "modifierfunction":
            conflicts = _identity_conflicts(entries, mod_funcs)
            if conflicts:
                held.append(
                    (
                        source,
                        "already covered by ModifierFunction; manifest drift: "
                        + _describe_conflicts(conflicts),
                    )
                )
            else:
                covered.append((source, "ModifierFunction"))
            continue
        if source == "GameActivity_t":
            conflicts = _identity_conflicts(entries, activities)
            if conflicts:
                held.append(
                    (
                        source,
                        "already covered by GameActivity; manifest drift: "
                        + _describe_conflicts(conflicts),
                    )
                )
            else:
                covered.append((source, "GameActivity"))
            continue

        enum_class = VSCRIPT_ENUM_CLASS_NAMES.get(source) or unscoped_classes.get(
            source
        )
        if enum_class is None:
            held.append((source, "no reviewed group-to-class mapping"))
            continue

        reasons: list[str] = []
        if enum_class in existing_classes:
            reasons.append(f"enum class {enum_class} already exists in dota::Enum")
        exact = _exact_conflicts(entries, assignments, repo_root)
        if exact:
            reasons.append("committed value drift: " + _describe_conflicts(exact))
        semantic = _semantic_conflicts(source, entries, enums)
        if semantic:
            reasons.append("existing constant drift: " + _describe_conflicts(semantic))
        if reasons:
            held.append((source, "; ".join(reasons)))
        else:
            candidates.append(VScriptGroup(source, enum_class, entries))

    # Two sources mapping to one public class are held rather than merged by
    # guesswork.  This also protects against a future scoped/unscoped overlap.
    class_counts: dict[str, int] = {}
    for group in candidates:
        class_counts[group.enum_class] = class_counts.get(group.enum_class, 0) + 1
    unique_candidates: list[VScriptGroup] = []
    for group in candidates:
        if class_counts[group.enum_class] > 1:
            held.append(
                (group.source, f"duplicate enum class mapping {group.enum_class}")
            )
        else:
            unique_candidates.append(group)
    candidates = unique_candidates

    # Scoped enum members are legal in C++, but the SDK contract keeps emitted
    # Lua spellings globally unique.  Cross-group collisions are qualified with
    # their owning class; any remaining collision with a committed member holds
    # the affected group instead of aliasing silently.
    name_counts: dict[str, int] = {}
    for group in candidates:
        for name, _ in group.entries:
            emit_name = sanitize_ident(name)
            name_counts[emit_name] = name_counts.get(emit_name, 0) + 1
    qualified: list[VScriptGroup] = []
    for group in candidates:
        entries = tuple(
            (
                f"{group.enum_class}_{name}"
                if name_counts[sanitize_ident(name)] > 1
                else name,
                value,
            )
            for name, value in group.entries
        )
        qualified.append(VScriptGroup(group.source, group.enum_class, entries))

    while True:
        final_counts: dict[str, list[str]] = {}
        for group in qualified:
            for name, _ in group.entries:
                final_counts.setdefault(sanitize_ident(name), []).append(group.source)
        bad_names = {
            name
            for name, sources in final_counts.items()
            if len(sources) > 1 or name in existing_members
        }
        if not bad_names:
            break
        bad_sources = {source for name in bad_names for source in final_counts[name]}
        for group in qualified:
            if group.source in bad_sources:
                held.append((group.source, "enumerator collision after qualification"))
        qualified = [group for group in qualified if group.source not in bad_sources]

    emitted = tuple(sorted(qualified, key=lambda group: group.enum_class))
    return VScriptSelection(
        emitted, tuple(sorted(held)), tuple(sorted(covered)), skipped_unscoped
    )


def generate_header(
    out_path: Path,
    mod_funcs: list[tuple[str, int]],
    activities: list[tuple[str, int]],
    mod_names: list[str],
    ability_names: list[str],
    vscript_groups: tuple[VScriptGroup, ...],
) -> None:
    out_path.parent.mkdir(parents=True, exist_ok=True)
    lines: list[str] = [
        "#pragma once",
        "",
        "// Auto-generated by tools/gen/generate_omni_types.py — DO NOT EDIT MANUALLY.",
        "// VScript group -> enum class mapping:",
    ]
    for group in sorted(vscript_groups, key=lambda item: item.source):
        lines.append(f"//   {group.source} -> {group.enum_class}")
    lines.extend(
        [
            "",
            "#include <cstdint>",
            "#include <string_view>",
            "",
            "namespace dota::Enum {",
            "",
            "enum class ModifierFunction : int32_t {",
        ]
    )

    for name, val in mod_funcs:
        lines.append(f"    {sanitize_ident(name)} = {val},")

    existing_mod = {n for n, _ in mod_funcs}
    for alias, target in FRIENDLY_MODIFIER_ALIASES:
        if target in existing_mod:
            lines.append(f"    {alias} = {target},")
    lines.append("};")
    lines.append("")

    lines.append("enum class GameActivity : int32_t {")
    lines.append("    Invalid = -1,")
    for name, val in activities:
        lines.append(f"    {sanitize_ident(name)} = {val},")
    existing_act = {n for n, _ in activities}
    for alias, target in FRIENDLY_ACTIVITY_ALIASES:
        if target in existing_act:
            lines.append(f"    {alias} = {target},")
    lines.append("};")
    lines.append("")

    for group in sorted(vscript_groups, key=lambda item: item.enum_class):
        lines.append(f"enum class {group.enum_class} : int32_t {{")
        for name, value in sorted(
            group.entries, key=lambda item: sanitize_ident(item[0])
        ):
            lines.append(f"    {sanitize_ident(name)} = {value},")
        lines.append("};")
        lines.append("")

    lines.extend(
        [
            "enum class ForcedType : uint8_t {",
            "    None     = 0,",
            "    Minimap  = 1,",
            "    Portrait = 2,",
            "    OnCursor = 3,",
            "    Alt      = 4,",
            "};",
            "",
            "enum class RoshanLocation : uint8_t {",
            "    TopPit = 0,",
            "    BotPit = 1,",
            "};",
            "",
            "enum class SkillShotType : uint8_t {",
            "    None         = 0,",
            "    Circle       = 1,",
            "    Line         = 2,",
            "    Cone         = 3,",
            "    AreaOfEffect = 4,",
            "};",
            "",
            "} // namespace dota::Enum",
            "",
            "namespace dota::modifiers {",
        ]
    )

    seen_idents: set[str] = set()
    for mname in mod_names:
        ident = sanitize_ident(mname)
        if not ident or ident in seen_idents:
            continue
        seen_idents.add(ident)
        lines.append(f'inline constexpr std::string_view {ident} = "{mname}";')

    lines.extend(
        [
            "} // namespace dota::modifiers",
            "",
            "namespace dota::abilities {",
        ]
    )
    seen_a_idents: set[str] = set()
    for aname in ability_names:
        ident = sanitize_ident(aname)
        if not ident or ident in seen_a_idents:
            continue
        seen_a_idents.add(ident)
        lines.append(f'inline constexpr std::string_view {ident} = "{aname}";')
    lines.append("} // namespace dota::abilities")
    lines.append("")

    out_path.write_text("\n".join(lines), encoding="utf-8", newline="\n")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate Fentanyl Omni-SDK C++20 enums & constants."
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=None,
        help="Output header path (defaults to sdk/include/dota/generated/omni_enums.hpp)",
    )
    parser.add_argument("--zip", type=Path, default=DEFAULT_ZIP)
    parser.add_argument("--dump-dir", type=Path, default=None)
    parser.add_argument("--client-txt", type=Path, default=None)
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parents[2]
    out_path = (
        args.out
        if args.out
        else (repo_root / "sdk" / "include" / "dota" / "generated" / "omni_enums.hpp")
    )
    dump_dir = (
        args.dump_dir
        if args.dump_dir and args.dump_dir.exists()
        else newest_dump_dir(repo_root)
    )
    client_txt = args.client_txt
    if client_txt is None and dump_dir:
        client_txt = dump_dir / "client.txt"
    print(
        f"[generate_omni_types] dump={dump_dir or 'none'} client_txt={client_txt or 'none'} "
        f"wrapper={'yes' if args.zip and args.zip.exists() else 'no'}"
    )
    mod_funcs, activities, mod_names, ability_names = load_sources(
        repo_root, args.zip, client_txt, dump_dir
    )
    vscript = select_vscript_groups(repo_root, out_path, mod_funcs, activities)
    generate_header(
        out_path,
        mod_funcs,
        activities,
        mod_names,
        ability_names,
        vscript.emitted,
    )
    print(
        f"Generated {out_path} ({len(mod_funcs)} modifier functions, "
        f"{len(activities)} activities, {len(mod_names)} modifiers, {len(ability_names)} abilities)"
    )
    print(
        f"[generate_omni_types] VScript: {len(vscript.emitted)} groups / "
        f"{sum(len(group.entries) for group in vscript.emitted)} enumerators emitted; "
        f"{len(vscript.held)} held; {len(vscript.covered)} already covered; "
        f"{vscript.skipped_unscoped} _Unscoped entries skipped by policy"
    )
    for source, reason in vscript.held:
        print(f"[generate_omni_types] HOLD {source}: {reason}")


if __name__ == "__main__":
    main()
