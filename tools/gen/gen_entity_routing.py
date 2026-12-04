#!/usr/bin/env python3
"""Emit sdk/include/dota/generated/entity_scan_families.gen.hpp from data.

The host entity scan (ScanLiveEntityChunksLocked) matches live entities by
ancestor-name hash. This script verifies class names against dump evidence
and renders the constants the host includes. No class name is typed in host
code. Two input shapes are accepted (verified identically):

  * legacy ``tools/codegen/entity_families.json`` (list shape);
  * CUE-exported routing IR (``--ir``; map shape, the production input).

Verification (fail-closed):
  1. every family class must exist in the dump-derived census
     (sdk/include/dota/generated/entities_roles.gen.hpp, committed);
  2. when a fresh schema dump is available (FENTANYL_DUMP_DIR or
     source2-dump/schema-dump/*), every name must also resolve in the dump
     module files (families) or the census+dump union (pins); a mismatch is
     a patch-drift RED naming the exact next command (just patch-check).

Usage:
  python tools/gen/gen_entity_routing.py [--check]
  python tools/gen/gen_entity_routing.py --ir .tmp/routing-ir.json [--check]
  python tools/gen/gen_entity_routing.py --ir .tmp/routing-ir.json --verify-only
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "tools"))

from lib.fentanyl_paths import newest_dump_dir  # noqa: E402

FAMILIES_JSON = REPO_ROOT / "tools" / "codegen" / "entity_families.json"
CENSUS = REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "entities_roles.gen.hpp"
OUT = REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "entity_scan_families.gen.hpp"

_ROW_RE = re.compile(r'^\s*\{"([A-Za-z_][A-Za-z0-9_]*)",\s*0x[0-9a-fA-F]+u,')


def census_classes() -> set[str]:
    names: set[str] = set()
    try:
        text = CENSUS.read_text(encoding="utf-8")
    except OSError as exc:
        raise SystemExit(f"ERROR: cannot read census {CENSUS}: {exc}") from exc
    for line in text.splitlines():
        match = _ROW_RE.match(line)
        if match:
            names.add(match.group(1))
    if not names:
        raise SystemExit(f"ERROR: census has no rows: {CENSUS}")
    return names


def dump_classes(dump_dir: Path) -> set[str] | None:
    """Class names from a fresh dump's rendered module files (None = no dump)."""
    names: set[str] = set()
    found = False
    for module in ("client.txt", "server.txt"):
        path = dump_dir / module
        if not path.is_file():
            continue
        found = True
        with path.open(encoding="utf-8", errors="replace") as handle:
            for line in handle:
                if line.startswith("# --- "):
                    names.add(line[6:].split(" ", 1)[0].strip())
    return names if found else None


def _config_from_ir(config: dict, label: str) -> tuple[list, list]:
    """Normalize legacy list-shape and CUE map-shape configs to wanted lists."""
    families_raw = config.get("families", [])
    if isinstance(families_raw, dict):
        families_raw = [
            {"family": value.get("family", key) if isinstance(value, dict) else key,
             "var": key,
             "class": value.get("class", "") if isinstance(value, dict) else ""}
            for key, value in families_raw.items()
        ]
    pins_raw = config.get("pins", [])
    if isinstance(pins_raw, dict):
        pins_raw = [
            {"name": value.get("name", "") if isinstance(value, dict) else "",
             "var": key,
             "class": value.get("class", "") if isinstance(value, dict) else ""}
            for key, value in pins_raw.items()
        ]
    wanted = [(f["class"], f.get("var", "")) for f in families_raw]
    if not wanted or any(not name or not var for name, var in wanted):
        raise SystemExit(
            f"ERROR: {label} needs families[].class + .var")
    pins = [(p["class"], p.get("var", "")) for p in pins_raw]
    if any(not name or not var for name, var in pins):
        raise SystemExit(f"ERROR: {label} needs pins[].class + .var")
    return wanted, pins


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dump-dir", type=Path, default=None)
    parser.add_argument("--check", action="store_true",
                        help="fail when the header differs (no write)")
    parser.add_argument("--families", type=Path, default=FAMILIES_JSON)
    parser.add_argument("--ir", type=Path, default=None,
                        help="CUE-exported routing IR (map shape); when given, "
                        "it replaces --families as the verified source")
    parser.add_argument("--verify-only", action="store_true",
                        help="run census/dump verification without rendering")
    parser.add_argument("--out", type=Path, default=OUT)
    args = parser.parse_args()

    ir_source = args.ir if args.ir is not None else args.families
    try:
        config = json.loads(ir_source.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"ERROR: cannot read {ir_source}: {exc}", file=sys.stderr)
        return 1
    wanted, pins = _config_from_ir(config, str(ir_source))
    wanted += pins

    families_total = len(wanted) - len(pins)
    family_names = [name for name, _ in wanted[:families_total]]
    census = census_classes()
    missing = sorted(name for name in family_names if name not in census)
    if missing:
        # Families are Dota gameplay classes: the dump-derived census is
        # authoritative for them.
        print("ERROR: scan families absent from dump census "
              f"{CENSUS.name}: {', '.join(missing)}", file=sys.stderr)
        print("NEXT: just patch-check  (census is older than the patch?)", file=sys.stderr)
        return 1

    dump_dir = args.dump_dir
    if dump_dir is None:
        dump_dir = newest_dump_dir(REPO_ROOT)
    fresh: set[str] | None = None
    if dump_dir is not None:
        fresh = dump_classes(dump_dir)
        if fresh is None:
            print(f"WARN: no client.txt/server.txt in {dump_dir}; census-only check",
                  file=sys.stderr)
    else:
        print("WARN: no schema dump found; census-only check", file=sys.stderr)

    # Pins are engine-level names (bases, singletons): the full schema dump
    # is authoritative, the committed census only covers the Dota subset.
    known = set(census) | (fresh if fresh is not None else set())
    unproven = sorted(name for name, _ in wanted if name not in known)
    if unproven:
        where = "census+dump" if fresh is not None else "census (no dump found)"
        print(f"ERROR: scan pins absent from {where}: {', '.join(unproven)}",
              file=sys.stderr)
        print(f"NEXT: just dump && just regen  (or fix {ir_source})",
              file=sys.stderr)
        return 1

    if fresh is not None:
        stale = sorted(name for name, _ in wanted if name not in fresh)
        if stale:
            print(f"ERROR: scan names missing in fresh dump {dump_dir.name}: "
                  f"{', '.join(stale)}", file=sys.stderr)
            print("NEXT: just patch-check  (patch renamed/removed the class?)",
                  file=sys.stderr)
            return 1
        print(f"dump check ok: {families_total} families + {len(pins)} pins "
              f"in {dump_dir.name}")

    if args.verify_only:
        print(f"verify ok: {families_total} families + {len(pins)} pins "
              f"from {ir_source.name}")
        return 0

    cmd = [sys.executable, "tools/codegen/render_jinja.py",
           "--context", "entity_scan_families",
           "--template", "entity_scan_families.hpp.j2",
           "--ir", str(ir_source),
           "--out", str(args.out),
           "--strict"]
    if args.check:
        cmd.append("--check")
    proc = subprocess.run(cmd, cwd=REPO_ROOT)
    return proc.returncode


if __name__ == "__main__":
    raise SystemExit(main())
