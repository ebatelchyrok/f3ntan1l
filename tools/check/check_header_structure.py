#!/usr/bin/env python3
"""Verify the generated-header layout keeps compile time flat.

The SDK ships a *split* generated surface, not one unity header:

  dota/generated/heroes/all_heroes.gen.hpp   umbrella (includes only)
  dota/generated/heroes/<hero>.gen.hpp       one hero class per file
  dota/generated/abilities.gen.hpp           umbrella (includes only)
  dota/generated/abilities/<group>.gen.hpp   one wrapper hero folder per file
  dota/generated/schema_enums_<module>.gen.hpp  one module per file

Checks (fail -> exit 1):
  * the two umbrellas contain no class definitions and stay small;
  * every split header stays below the per-file line budget;
  * each hero file declares exactly one `class X : public CHero`;
  * the number of hero files equals the HeroId enum member count;
  * hero/ability class names are unique across the split dirs;
  * no other top-level generated header grows into an unintended registry
    (only the FieldId/domain id/enum registries are allowed to be large).

Report-only: the largest headers are printed so compile-time pressure is
visible in CI logs.

CLI: python tools/check/check_header_structure.py [--root <repo>]
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

UMBRELLA_MAX_LINES = 400
SPLIT_MAX_LINES = 12000
HERO_SPLIT_MAX_LINES = 3000
# Registries that legitimately enumerate every id in one dependency-free
# header (splitting the enum itself would break the ABI/id contract).
LARGE_REGISTRIES = {
    "schema_fields.gen.hpp",
    "domain_ids.gen.hpp",
    "schema_strings.gen.hpp",
    "schema_blobs.gen.hpp",
    "schema_arrays.gen.hpp",
    "protobuf_fields.gen.hpp",
    "special_kinds.gen.hpp",
    "game_database.gen.hpp",
    # One sorted (ability_hash, key_hash) row per VPK AbilityValues entry,
    # pointing into a shared float pool; splitting it would break the
    # binary-search contract on (ability, key).
    "ability_specials.gen.hpp",
    # Engine singleton identity census (17k rows): splitting by module would
    # break the (name, module) identity contract the static_asserts enforce.
    "globals.gen.hpp",
}
REGISTRY_MAX_LINES = 40000

CLASS_RE = re.compile(r"^\s*(?:class|struct)\s+([A-Za-z_]\w*)\b")
HERO_CLASS_RE = re.compile(r"^class\s+([A-Za-z_]\w*)\s*:\s*public\s+CHero\b")
ENUM_MEMBER_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x[0-9A-Fa-f]+u\s*,")


def _lines(path: Path) -> list[str]:
    return path.read_text(encoding="utf-8", errors="ignore").splitlines()


def _hero_id_count(gen_dir: Path) -> int:
    dom = gen_dir / "domain_ids.gen.hpp"
    if not dom.is_file():
        return 0
    members = 0
    inside = False
    for line in _lines(dom):
        if "enum class HeroId" in line:
            inside = True
            continue
        if inside and line.strip() == "};":
            break
        if inside and ENUM_MEMBER_RE.match(line):
            members += 1
    return members


def main() -> int:
    ap = argparse.ArgumentParser(description="Check generated header structure.")
    ap.add_argument("--root", type=Path, default=REPO_ROOT)
    args = ap.parse_args()

    gen_dir = Path(args.root) / "sdk" / "include" / "dota" / "generated"
    if not gen_dir.is_dir():
        print(f"header-structure: missing generated dir {gen_dir} (warn-only)")
        return 0

    errors: list[str] = []
    heroes_dir = gen_dir / "heroes"
    abilities_dir = gen_dir / "abilities"

    # ---- umbrellas ------------------------------------------------------
    for name, split_dir in (
        (heroes_dir / "all_heroes.gen.hpp", heroes_dir),
        (gen_dir / "abilities.gen.hpp", abilities_dir),
    ):
        if not name.is_file():
            errors.append(f"missing umbrella {name.relative_to(gen_dir)}")
            continue
        text = _lines(name)
        if len(text) > UMBRELLA_MAX_LINES:
            errors.append(
                f"{name.relative_to(gen_dir)}: {len(text)} lines "
                f"(umbrella budget {UMBRELLA_MAX_LINES})"
            )
        for line in text:
            if HERO_CLASS_RE.match(line) or line.lstrip().startswith(
                ("class ", "struct ")
            ):
                errors.append(
                    f"{name.relative_to(gen_dir)}: umbrella defines a class "
                    "(unity header regression): "
                    f"{line.strip()[:80]}"
                )
                break
        if split_dir.is_dir():
            included = {
                m.group(1)
                for line in text
                if (m := re.search(r'^#include "([^"]+)"', line))
            }
            for path in sorted(split_dir.glob("*.gen.hpp")):
                if path.name == name.name:
                    continue
                rel = path.relative_to(Path(args.root) / "sdk" / "include")
                if rel.as_posix() not in included:
                    errors.append(
                        f"{path.relative_to(gen_dir)}: split header not included "
                        f"by {name.name}"
                    )

    # ---- per-hero split -------------------------------------------------
    hero_classes: list[str] = []
    hero_files = 0
    for path in sorted(heroes_dir.glob("*.gen.hpp")):
        if path.name == "all_heroes.gen.hpp":
            continue
        hero_files += 1
        text = _lines(path)
        if len(text) > HERO_SPLIT_MAX_LINES:
            errors.append(
                f"heroes/{path.name}: {len(text)} lines "
                f"(split budget {HERO_SPLIT_MAX_LINES})"
            )
        declared = [m.group(1) for line in text if (m := HERO_CLASS_RE.match(line))]
        if len(declared) != 1:
            errors.append(
                f"heroes/{path.name}: expected exactly 1 hero class, found "
                f"{len(declared)} {declared[:3]}"
            )
        hero_classes.extend(declared)
    dupes = sorted({c for c in hero_classes if hero_classes.count(c) > 1})
    if dupes:
        errors.append(f"hero class declared more than once: {dupes[:8]}")
    expected_heroes = _hero_id_count(gen_dir)
    if expected_heroes and hero_files != expected_heroes:
        errors.append(
            f"hero split: {hero_files} files for {expected_heroes} HeroId members"
        )

    # ---- per-ability-group split ---------------------------------------
    ability_classes: list[str] = []
    ability_files = 0
    if abilities_dir.is_dir():
        for path in sorted(abilities_dir.glob("*.gen.hpp")):
            ability_files += 1
            text = _lines(path)
            if len(text) > HERO_SPLIT_MAX_LINES:
                errors.append(
                    f"abilities/{path.name}: {len(text)} lines "
                    f"(split budget {HERO_SPLIT_MAX_LINES})"
                )
            ability_classes.extend(
                m.group(1) for line in text if (m := CLASS_RE.match(line))
            )
        dupes = sorted({c for c in ability_classes if ability_classes.count(c) > 1})
        if dupes:
            errors.append(f"ability class declared more than once: {dupes[:8]}")

    # ---- top-level registries ------------------------------------------
    sizes: list[tuple[int, str]] = []
    for path in sorted(gen_dir.glob("*.gen.hpp")):
        n = len(_lines(path))
        sizes.append((n, path.name))
        if n <= (
            REGISTRY_MAX_LINES if path.name in LARGE_REGISTRIES else SPLIT_MAX_LINES
        ):
            continue
        errors.append(
            f"{path.name}: {n} lines; split it per module/hero or document it "
            f"in LARGE_REGISTRIES (current budget {SPLIT_MAX_LINES})"
        )

    sizes.sort(reverse=True)
    print(
        f"header-structure: {hero_files} hero headers "
        f"({len(hero_classes)} classes), {ability_files} ability headers "
        f"({len(ability_classes)} classes), umbrellas=2"
    )
    print("  largest generated headers:")
    for n, name in sizes[:6]:
        print(f"    {n:>6} lines  {name}")
    if errors:
        print("header-structure check FAILED:", file=sys.stderr)
        for err in errors:
            print(f"  - {err}", file=sys.stderr)
        return 1
    print("header-structure check PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
