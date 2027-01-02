#!/usr/bin/env python3
"""SAM-180: fn/ tier sizes as JSON (plan v3 F-03/B0-8 gate input).

Parses the tier lists from the justfile fn-budget-check block (no duplicated
lists), sums on-disk bytes per tier and writes docs/fn_tiers.json:

  {"t0_lean": N, "t1": N, "all": N, "files": {"vec": N, ...}}

Usage: python3 tools/fn_tier_size.py [--check] [--json PATH]
  --json PATH  write the JSON report (default docs/fn_tiers.json)
  --check      verify the checked-in JSON matches the measured facts
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
JUSTFILE = REPO / "justfile"
FN_DIR = REPO / "sdk" / "include" / "fn"
DEFAULT_JSON = REPO / "docs" / "fn_tiers.json"


def tier_list(name: str) -> list[str]:
    text = JUSTFILE.read_text(encoding="utf-8")
    m = re.search(r"\$" + name + r"\s*=\s*@\(([^)]*)\)", text)
    if not m:
        raise SystemExit(f"fn_tier_size: tier list ${name} not found in justfile")
    return re.findall(r"'([A-Za-z0-9_/]+)'", m.group(1))


def measure() -> dict:
    sizes = {
        p.relative_to(FN_DIR).with_suffix("").as_posix(): p.stat().st_size
        for p in FN_DIR.rglob("*.hpp")
    }
    t0lean = tier_list("t0lean")
    t1 = tier_list("t1")
    missing = [h for h in t0lean + t1 if h not in sizes]
    if missing:
        raise SystemExit(f"fn_tier_size: missing headers: {missing}")
    return {
        "t0_lean": sum(sizes[h] for h in t0lean),
        "t1": sum(sizes[h] for h in t1),
        "all": sum(sizes.values()),
        "files": {k: sizes[k] for k in sorted(sizes)},
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", default=str(DEFAULT_JSON))
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    got = measure()
    if args.check:
        want = json.loads(Path(args.json).read_text(encoding="utf-8"))
        if want != got:
            print("fn_tier_size FAIL: checked-in JSON differs from measured facts")
            for k in ("t0_lean", "t1", "all"):
                if want.get(k) != got[k]:
                    print(f"  {k}: json={want.get(k)} measured={got[k]}")
            return 1
        print(f"ok fn tiers: T0lean={got['t0_lean']} T1={got['t1']} all={got['all']}")
        return 0
    Path(args.json).write_text(json.dumps(got, indent=2) + "\n", encoding="utf-8")
    print(
        f"fn_tier_size: wrote {args.json} "
        f"(T0lean={got['t0_lean']} T1={got['t1']} all={got['all']})"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
