#!/usr/bin/env python3
"""Input-layer helpers for codegen probes (NOT codegen).

Verbatim extraction from the retired tools/gen/gen_domain_sdk.py: workspace
path resolution, Lua game-DB parsing (with offline FALLBACK_* tables),
KeyValues parsing and raw VPK byte reading. Probes (`lua_*_probe.py`,
`vpk_probe.py`) and just recipes import from here. Nothing in this module
emits SDK headers; generation lives solely in tools/codegen-rs.
"""

from __future__ import annotations

import os
import re
import struct
from dataclasses import dataclass, field
from pathlib import Path

from lib.fentanyl_paths import env_path as _env_path
from lib.fentanyl_paths import is_dump_dir as _is_dump_dir
from lib.fentanyl_paths import iter_dump_dirs, newest_dump_dir

REPO_ROOT = Path(__file__).resolve().parents[2]


def fnv1a_32(text: str) -> int:
    h = 2166136261
    for b in text.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def to_pascal(s: str) -> str:
    parts = [p for p in re.split(r"[^A-Za-z0-9]+", s) if p]
    out = "".join(p[0].upper() + p[1:] for p in parts)
    if out and out[0].isdigit():
        out = "_" + out
    return out


def to_snake(s: str) -> str:
    s1 = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", s)
    return re.sub(r"[^A-Za-z0-9]+", "_", s1).strip("_").lower()


def hero_roster_names(
    canonical_names: list[str],
    canonical_clses: list[str],
    wrapper_zip: Path | None,
    roots: list[Path],
    lua_hnames: list[str],
) -> list[str]:
    """Generated hero engine names (canonical + wrapper/schema/lua extras).

    Class-identity dedup mirrors discover_extra_heroes; only engine names
    are returned (facets union needs names, not idents). sanitize_ident()
    only alters leading-digit/keyword idents, which never occur for hero
    class names, so plain to_pascal().lower() keys are exact here.
    """
    names: list[str] = list(canonical_names)
    seen: set[str] = {c.lower() for c in canonical_clses}
    known_hashes: set[int] = {fnv1a_32(n) for n in canonical_names}
    extra_inames: list[str] = []

    if wrapper_zip and wrapper_zip.exists():
        import zipfile

        with zipfile.ZipFile(wrapper_zip) as zf:
            for n in sorted(zf.namelist()):
                if n.startswith("wrapper-master/wrapper/Objects/Heroes/") and n.endswith(".ts"):
                    stem = n.rsplit("/", 1)[-1][: -len(".ts")]
                    if not stem.startswith("npc_dota_hero_"):
                        continue
                    cls = to_pascal(stem[len("npc_dota_hero_"):]).lower()
                    if cls and cls not in seen:
                        seen.add(cls)
                        extra_inames.append(stem)
                        known_hashes.add(fnv1a_32(stem))

    # Schema hero headers: per root, patterns outer / files inner, with
    # case-insensitive file order (mirrors schema_stem_pairs).
    for root in roots:
        try:
            files = sorted(
                (e.name for e in root.iterdir() if e.is_file() and e.suffix == ".hpp"),
                key=str.lower,
            )
        except OSError:
            continue
        raws: list[str] = []
        for marker in ("C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"):
            for f in files:
                if f.startswith(marker) and f.endswith(".hpp"):
                    raws.append(f[: -len(".hpp")][len(marker):])
        for raw in raws:
            if not raw:
                continue
            cls = to_pascal(raw).lower()
            if cls and cls not in seen:
                seen.add(cls)
                iname = "npc_dota_hero_" + to_snake(raw)
                extra_inames.append(iname)
                known_hashes.add(fnv1a_32(iname))

    for hname in sorted(lua_hnames):
        if not hname.startswith("npc_dota_hero_"):
            continue
        h = fnv1a_32(hname)
        if h in known_hashes:
            continue
        known_hashes.add(h)
        extra_inames.append(hname)

    names.extend(extra_inames)
    return names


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


def read_vpk_bytes(vpk_dir: Path, vpk_path: str) -> bytes | None:
    """Raw payload of one VPK file (preload prefix + archive body).

    Returns None when the entry or its archive is missing. Mirrors the
    read_entry_text logic of parse_vpk_npc_scripts byte for byte.
    """
    data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    if len(data) < 12:
        return None
    sig, ver, tree_size = struct.unpack_from("<III", data, 0)
    if sig != 0x55AA1234:
        return None
    p = 12 + (16 if ver == 2 else 0)
    found: tuple[int, int, int, bytes] | None = None
    tree_end = min(len(data), p + tree_size)

    def read_str(pos: int) -> tuple[str, int]:
        end = data.index(b"\x00", pos)
        return data[pos:end].decode("utf-8", "ignore"), end + 1

    while p < tree_end and found is None:
        ext, p = read_str(p)
        if not ext:
            break
        while p < tree_end and found is None:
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
                if f"{path}/{name}.{ext}" == vpk_path:
                    found = (arch, off, length, pre)
                    break
    if found is None:
        return None
    arch, off, length, pre = found
    if arch == 0x7FFF:
        return pre
    arch_path = vpk_dir / f"pak01_{arch:03d}.vpk"
    if not arch_path.exists():
        return None
    with arch_path.open("rb") as af:
        af.seek(off)
        return pre + af.read(length)


def lua_hero_spec(lua_db: LuaGameDatabase, hero_engine_name: str) -> dict:
    """Gameplay hero spec (role/complexity/talents/facets) from the Lua dump."""
    spec = lua_db.heroes.get(hero_engine_name)
    return spec if isinstance(spec, dict) else {}


DEFAULT_UMBRELLA_LIB_CANDIDATES: tuple[Path, ...] = (
    Path.home() / "AppData" / "Roaming" / "FolzzVJYm" / "scripts" / "lib",
)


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
