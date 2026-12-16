#!/usr/bin/env python3
"""SAM-177 (plan_v3 D-14/D-21): schema-name -> SDK-name map (docs/naming_map.md).

Reads the committed headers and codegen inputs (no cue, no game files) and
emits the doc table every literal/suffix convention points at:
  script name | SDK enum spelling | SDK class | hash.

Every row is verified: FNV-1a(script) must equal the enumerator value, so a
renamed script (item_cyclone for EulsScepter) or an alias (FluxDuration for
"duration") can never drift. Rows that do not verify land in the Unmapped
section instead of silently getting a wrong script name.

Hermetic stdlib-only. Usage:
  python3 tools/gen_naming_map.py            # regenerate docs/naming_map.md
  python3 tools/gen_naming_map.py --check    # fail if the tree differs
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
SDK = REPO / "sdk" / "include"
CUE = REPO / "tools" / "codegen-cue"
OUT = REPO / "docs" / "naming_map.md"

DOMAIN_IDS = SDK / "dota" / "generated" / "domain_ids.gen.hpp"

# family, enum name, literal suffix, script-name rule for the doc table.
FAMILIES = [
    ("ability", "AbilityId", "_ability", "bare snake_case ability name"),
    ("item", "ItemId", "_item", '"item_" + snake_case item name'),
    ("mod", "BuffId", "_mod", '"modifier_" + snake_case modifier name'),
    ("hero", "HeroId", "_hero", '"npc_dota_hero_" + snake_case hero name'),
    ("unit", "UnitClassId", "_unit", "schema C++ class name (C_DOTA_...)"),
    ("special", "SpecialKey", None, "bare snake_case special key"),
]


def fnv1a32(s: str) -> int:
    h = 2166136261
    for ch in s.encode("utf-8"):
        h ^= ch
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def snake(name: str) -> str:
    out: list[str] = []
    for i, ch in enumerate(name):
        if ch == "_":
            out.append("_")
            continue
        if ch.isdigit() and i > 0 and (out and out[-1] != "_" and not name[i - 1].isdigit()):
            out.append("_")
        if ch.isupper() and i > 0:
            prev = name[i - 1]
            nxt = name[i + 1] if i + 1 < len(name) else "A"
            if prev.islower() or prev.isdigit() or nxt.islower():
                if out and out[-1] != "_":
                    out.append("_")
        out.append(ch.lower())
    return "".join(out).replace("__", "_")


def rule_script(fam: str, name: str) -> str | None:
    if fam == "ability":
        return snake(name)
    if fam == "item":
        return "item_" + snake(name)
    if fam == "mod":
        body = name[len("Modifier_"):] if name.startswith("Modifier_") else name
        return "modifier_" + snake(body)
    if fam == "hero":
        return "npc_dota_hero_" + snake(name)
    if fam == "special":
        return snake(name)
    return None


def candidates(fam: str, name: str) -> list[str]:
    """Hash-verified script guesses: the game is inconsistent at digit
    boundaries (lvl10_l vs dagon_5, upgraded2 vs chakram_2) and keeps
    rank aliases (BackdoorProtection_2 for "backdoor_protection"), so try
    the bounded variants; every one still has to hash exactly."""
    out: list[str] = []
    primary = rule_script(fam, name)
    if primary is None:
        return out
    if fam == "special":
        # Engine KV keys keep capitals ("AbilityCastPoint"); the SDK enum
        # mirrors them, so the raw spelling (and its rank-stripped form)
        # are candidates too, hash-verified like everything else.
        out.append(name)
        stripped = re.sub(r"_\d+$", "", name)
        if stripped != name:
            out.append(stripped)
    out.append(primary)
    glued = re.sub(r"_([a-z]{2})_", r"_\1", primary)
    for variant in (
        re.sub(r"_(\d)", r"\1", re.sub(r"(\d)_", r"\1", primary)),
        re.sub(r"_(\d)", r"\1", primary),
        re.sub(r"(\d)_", r"\1", primary),
        glued,
    ):
        if variant != primary and variant not in out:
            out.append(variant)
    m = re.match(r"^(.*)_\d+$", primary)
    if m and m.group(1) not in out:
        out.append(m.group(1))
    return out


def parse_domain_ids():
    text = DOMAIN_IDS.read_text(encoding="utf-8")
    out: dict[str, list[tuple[str, int]]] = {}
    for _, ename, _, _ in FAMILIES:
        m = re.search(r"enum class " + ename + r"\s*:\s*\w+\s*\{(.*?)\n\};", text, re.S)
        members: list[tuple[str, int]] = []
        for part in m.group(1).split(","):
            code = " ".join(
                line for line in part.splitlines()
                if not line.strip().startswith("///")
            )
            mm = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)", code)
            if mm:
                members.append((mm.group(1), int(mm.group(2), 16)))
        out[ename] = members
    return out


def script_pool() -> dict[int, list[str]]:
    """All quoted script-name candidates in committed sources, by FNV hash.

    Includes bare fragments too ("aghsfort_reward_hpaura"): the mod family
    retries them with the "modifier_" prefix, every form hash-verified."""
    pool: set[str] = set()
    omni = (SDK / "dota" / "generated" / "omni_enums.hpp").read_text(encoding="utf-8")
    for m in re.finditer(r'std::string_view\s+(\w+)\s*=\s*"([^"]+)"', omni):
        if m.group(1) == m.group(2):
            pool.add(m.group(2))
    for cue in sorted(CUE.glob("*.cue")):
        for m in re.finditer(r'"((?:item|modifier|npc_dota_hero)_[a-z0-9_]+)"',
                             cue.read_text(encoding="utf-8")):
            pool.add(m.group(1))
    byhash: dict[int, list[str]] = {}
    for s in pool:
        byhash.setdefault(fnv1a32(s), []).append(s)
        if not s.startswith("modifier_"):
            mod = "modifier_" + s
            byhash.setdefault(fnv1a32(mod), []).append(mod)
    return byhash


def special_cue() -> dict[str, str]:
    """CuratedSpecial name -> script value (covers aliases like FluxDuration)."""
    text = (CUE / "canonical_special_keys.cue").read_text(encoding="utf-8")
    return dict(re.findall(r'\{\s*name:\s*"(\w+)",\s*value:\s*"([^"]+)"', text))


def class_index() -> dict[str, str]:
    """SDK enum spelling -> SDK class (abilities/items/heroes/buffs/units)."""
    idx: dict[str, str] = {}
    pats = [
        (SDK / "dota" / "generated" / "abilities", r"static constexpr AbilityId kId = AbilityId::(\w+);", r"(?:class|struct)\s+(\w+)\s*:[^{]*\{"),
        (SDK / "dota" / "generated" / "items", r"ItemId::(\w+)", r"class\s+(\w+)\s*:\s*public\s+ItemOf<"),
        (SDK / "dota" / "generated" / "heroes", r"HeroId::(\w+)", r"class\s+(\w+)\s*:\s*public\s+HeroOf<"),
    ]
    for root, id_re, cls_re in pats:
        for path in sorted(root.glob("*.gen.hpp")):
            text = path.read_text(encoding="utf-8")
            for m in re.finditer(cls_re + r"(.*?)" + id_re, text, re.S):
                idx.setdefault(m.group(2), m.group(1))
    buffs = (SDK / "dota" / "generated" / "buffs.gen.hpp").read_text(encoding="utf-8")
    for m in re.finditer(r"struct\s+(\w+)\s*:[^{]*BuffOf<[^}]*?BuffId kId = BuffId::(\w+);", buffs, re.S):
        idx.setdefault(m.group(2), m.group(1))
    units = (SDK / "dota" / "generated" / "units_buildings.gen.hpp").read_text(encoding="utf-8")
    for m in re.finditer(r"class\s+(\w+)\s*:[^{]*?UnitClassId kClassId = UnitClassId::(\w+);", units, re.S):
        idx.setdefault(m.group(2), m.group(1))
    return idx


def unit_registry() -> dict[int, str]:
    """Schema class name by hash from the entity census (exact, no guessing)."""
    text = (SDK / "dota" / "generated" / "entities_roles.gen.hpp").read_text(encoding="utf-8")
    return {int(h, 16): name
            for name, h in re.findall(r'\{"([A-Za-z_][\w:]*\w)",\s*(0x[0-9a-fA-F]+)u?,', text)}


CONVENTIONS = [
    ("_ability", "bare snake_case ability name", "lion_finger_of_death",
     "AbilityId::LionFingerOfDeath", "0x7178E586"),
    ("_item", '"item_" + snake_case item name', "item_blink",
     "ItemId::Blink (class items::BlinkDagger, alias items::Blink)", "0x8D18B05F"),
    ("_mod", '"modifier_" + snake_case modifier name', "modifier_lion_finger_of_death",
     "BuffId::Modifier_LionFingerOfDeath", "0x1A12D0EE"),
    ("_hero", '"npc_dota_hero_" + snake_case hero name', "npc_dota_hero_lion",
     "HeroId::Lion (class heroes::Lion)", "0xE8E99C2B"),
    ("_unit", "schema C++ class name", "C_DOTA_BaseNPC_Creep_Lane",
     "UnitClassId::CreepLane", "0xC84FA6BB"),
    ("(SpecialKey)", "bare snake_case special key (aliases share the hash)", "blink_range",
     "SpecialKey::BlinkRange", "0xDA0CDCEF"),
]


def render() -> str:
    enums = parse_domain_ids()
    pool = script_pool()
    cue_special = special_cue()
    classes = class_index()
    registry = unit_registry()
    lines = [
        "# Naming map: script name -> SDK name (SAM-177)",
        "",
        "<!-- Auto-generated by tools/gen_naming_map.py — DO NOT EDIT.",
        "     Rerun: python3 tools/gen_naming_map.py (SAM-177, plan_v3 D-14/D-21). -->",
        "",
        "Every row below is hash-verified: FNV-1a(script name) equals the enum",
        "value, so renames (`item_cyclone` for `EulsScepter`) and aliases",
        "(`FluxDuration` for `\"duration\"`) cannot drift. Rows no source can",
        "verify live in the Unmapped section instead of guessing a script name.",
        "",
        "## Literal conventions (the `_x` prefix trap)",
        "",
        "The literal suffix does NOT take the SDK spelling: it takes the script",
        "name form from this table, or the `static_assert` fails ([SAM177-E01]).",
        "`EnumNameOf` prints the short SDK spelling (`Blink`), never the script name.",
        "",
        "| suffix | script-name form | example literal | SDK spelling |",
        "| --- | --- | --- | --- |",
    ]
    for suffix, form, example, sdk, _ in CONVENTIONS:
        assert fnv1a32(example) == int(
            next(h for _, _, ex, _, h in CONVENTIONS if ex == example), 16), \
            f"convention example broke: {example}"
        lines.append(f"| `{suffix}` | {form} | `{example}` | `{sdk}` |")
    lines += ["", "## Families", ""]
    total = 0
    unmapped_total = 0
    for fam, ename, _, _ in FAMILIES:
        members = enums[ename]
        rows: list[str] = []
        unmapped: list[str] = []
        byvalue: dict[int, list[str]] = {}
        for n, v in members:
            byvalue.setdefault(v, []).append(n)
        resolved: dict[str, str] = {}
        for n, v in members:
            script: str | None = None
            if fam == "special" and n in cue_special:
                cand = cue_special[n]
                if fnv1a32(cand) == v:
                    script = cand
            if script is None and v in pool and len(pool[v]) == 1:
                script = pool[v][0]
            if script is None and fam == "unit" and v in registry:
                script = registry[v]
            if script is None:
                for cand in candidates(fam, n):
                    if fnv1a32(cand) == v:
                        script = cand
                        break
            if script is not None:
                resolved[n] = script
        for n, v in members:
            if n not in resolved:
                for sib in byvalue[v]:
                    if sib in resolved:
                        resolved[n] = resolved[sib] + "  (alias)"
                        break
        for n, v in sorted(members):
            total += 1
            if n in resolved:
                cls = classes.get(n, "—")
                rows.append(f"| `{resolved[n]}` | `{ename}::{n}` | `{cls}` | `0x{v:08X}` |")
            else:
                unmapped.append(n)
                unmapped_total += 1
        lines.append(f"### {ename} ({len(members)} members, {len(unmapped)} unmapped)")
        lines.append("")
        lines.append("| script name | SDK enum | SDK class | hash |")
        lines.append("| --- | --- | --- | --- |")
        lines.extend(rows)
        lines.append("")
        if unmapped:
            lines.append("Unmapped (no committed source verifies the script name):")
            lines.append("")
            for n in unmapped:
                v = next(v for m, v in members if m == n)
                lines.append(f"- `{ename}::{n}` (`0x{v:08X}`)")
            lines.append("")
    lines.append(f"Total rows: {total}, unmapped: {unmapped_total}.")
    lines.append("")
    return "\n".join(lines)


def main(argv: list[str]) -> int:
    text = render()
    if "--check" in argv:
        cur = OUT.read_text(encoding="utf-8") if OUT.exists() else ""
        if cur != text:
            print(f"naming_map CHECK FAIL: {OUT} differs, rerun without --check")
            return 1
        print(f"ok naming_map: {OUT} in sync")
        return 0
    OUT.write_text(text, encoding="utf-8")
    print(f"ok naming_map: -> {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
