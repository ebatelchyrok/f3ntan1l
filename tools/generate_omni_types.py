#!/usr/bin/env python3
"""
Code generator for Fentanyl Omni-SDK C++20 enums & constants.
Sources:
  1. third_party/internal-sdk schema structs (C_DOTABaseAbility*, C_DOTA_Item*)
  2. source2-dump client.txt (optional, if available on disk)
  3. wrapper-master.zip Enums / dump_mod_names.json (optional)
  4. Built-in fallback definitions for offline reproducibility
"""

from __future__ import annotations

import argparse
import json
import os
import re
import zipfile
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


def newest_dump_dir(repo_root: Path) -> Path | None:
    """Pick the freshest schema dump instead of a fixed/backup path."""
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_DUMP_DIR")
    if env_dir and _is_dump_dir(env_dir):
        candidates.append(env_dir)
    schema_root = repo_root / "source2-dump" / "schema-dump"
    if schema_root.is_dir():
        candidates.extend(
            p
            for p in sorted(schema_root.iterdir(), key=lambda p: p.name)
            if _is_dump_dir(p)
        )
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
    m = re.search(rf"enum\s+(?:class\s+)?{re.escape(enum_name)}\b.*?\{{(.*?)\}}", text, re.S)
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
    return s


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
                prefix = "C_DOTA_Ability_" if pattern.startswith("C_") else "CDOTA_Ability_"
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


def generate_header(
    out_path: Path,
    mod_funcs: list[tuple[str, int]],
    activities: list[tuple[str, int]],
    mod_names: list[str],
    ability_names: list[str],
) -> None:
    out_path.parent.mkdir(parents=True, exist_ok=True)
    lines: list[str] = [
        "#pragma once",
        "",
        "// Auto-generated by tools/generate_omni_types.py — DO NOT EDIT MANUALLY.",
        "",
        "#include <cstdint>",
        "#include <string_view>",
        "",
        "namespace dota::Enum {",
        "",
        "enum class ModifierFunction : int32_t {",
    ]

    for name, val in mod_funcs:
        lines.append(f"    {sanitize_ident(name)} = {val},")

    friendly_mod_aliases = [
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
    ]
    existing_mod = {n for n, _ in mod_funcs}
    for alias, target in friendly_mod_aliases:
        if target in existing_mod:
            lines.append(f"    {alias} = {target},")
    lines.append("};")
    lines.append("")

    lines.append("enum class GameActivity : int32_t {")
    lines.append("    Invalid = -1,")
    for name, val in activities:
        lines.append(f"    {sanitize_ident(name)} = {val},")
    existing_act = {n for n, _ in activities}
    for alias, target in [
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
    ]:
        if target in existing_act:
            lines.append(f"    {alias} = {target},")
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

    out_path.write_text("\n".join(lines), encoding="utf-8")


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

    repo_root = Path(__file__).resolve().parent.parent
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
    generate_header(out_path, mod_funcs, activities, mod_names, ability_names)
    print(
        f"Generated {out_path} ({len(mod_funcs)} modifier functions, "
        f"{len(activities)} activities, {len(mod_names)} modifiers, {len(ability_names)} abilities)"
    )


if __name__ == "__main__":
    main()
