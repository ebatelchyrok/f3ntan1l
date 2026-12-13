#!/usr/bin/env python3
"""SAM-95 coverage ratchet: typed-API share only grows, a drop fails CI.

Metrics (all hermetic, from committed generated headers only):
  heroes    CHero facades in generated/heroes/ matching a HeroId enumerator
  abilities AbilityId kId facades in generated/abilities+heroes/ vs AbilityId
  items     ItemId kId facades in generated/items/ vs ItemId
  specials  distinct SpecialKey::K used as ReadSpecial<T != float> vs all keys

"Typed" is defined HERE (fixed regexes), not in the generator: the generator
cannot move the goalposts without changing its output shape, which gen-parity
pins. Denominators come from domain_ids.gen.hpp (the committed snapshot), so
no live game files or cue binary are needed.

Usage:
  python3 tools/coverage/coverage.py [--baseline tools/coverage/baseline.json]
                                     [--out build/coverage.json]
Exit 1 when any metric is below its baseline. Growth passes; re-pin the
baseline to the new actuals to lock the ratchet.

Wiring: `just coverage-check`; CI checks job uploads build/coverage.json.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
GEN = REPO / "sdk" / "include" / "dota" / "generated"
DOMAIN_IDS = GEN / "domain_ids.gen.hpp"
DEFAULT_BASELINE = Path(__file__).with_name("baseline.json")
DEFAULT_OUT = REPO / "build" / "coverage.json"


def enum_idents(text: str, enum: str) -> set[str]:
    m = re.search(r"enum class %s\b.*?\{(.*?)\};" % enum, text, re.S)
    if not m:
        raise ValueError("enum %s not found in domain_ids.gen.hpp" % enum)
    return set(re.findall(r"^\s*(\w+)\s*=", m.group(1), re.M))


def read_many(files: list[Path]) -> str:
    return "\n".join(f.read_text(encoding="utf-8") for f in files)


def compute() -> dict:
    dom = DOMAIN_IDS.read_text(encoding="utf-8")
    hero_ids = enum_idents(dom, "HeroId")
    ab_ids = enum_idents(dom, "AbilityId")
    item_ids = enum_idents(dom, "ItemId")
    for name, s in (("HeroId", hero_ids), ("AbilityId", ab_ids), ("ItemId", item_ids)):
        if not s:
            raise ValueError("non-vacuous: no %s enumerators parsed" % name)

    hero_files = sorted((GEN / "heroes").glob("*.hpp"))
    ab_files = sorted((GEN / "abilities").glob("*.hpp"))
    item_files = sorted((GEN / "items").glob("*.hpp"))
    if not hero_files or not ab_files or not item_files:
        raise ValueError("non-vacuous: a generated facade dir is empty/missing")

    hero_text = read_many(hero_files)
    ab_text = read_many(ab_files + hero_files)
    item_text = read_many(item_files)

    heroes = set(re.findall(r"^class (\w+) : public CHero", hero_text, re.M)) & hero_ids
    abilities = set(re.findall(r"static constexpr AbilityId kId = AbilityId::(\w+)", ab_text)) & ab_ids
    items = set(re.findall(r"static constexpr ItemId kId = ItemId::(\w+)", item_text)) & item_ids

    typed_keys: set[str] = set()
    all_keys: set[str] = set()
    for t, k in re.findall(r"ReadSpecial<([\w:]+)>\(SpecialKey::(\w+)", ab_text + item_text):
        all_keys.add(k)
        if t != "float":
            typed_keys.add(k)
    if not all_keys:
        raise ValueError("non-vacuous: no ReadSpecial accessors parsed")

    def frac(num: int, den: int) -> float:
        return round(num / den, 4) if den else 0.0

    return {
        "heroes": {"num": len(heroes), "den": len(hero_ids), "value": frac(len(heroes), len(hero_ids))},
        "abilities": {"num": len(abilities), "den": len(ab_ids), "value": frac(len(abilities), len(ab_ids))},
        "items": {"num": len(items), "den": len(item_ids), "value": frac(len(items), len(item_ids))},
        "specials": {"num": len(typed_keys), "den": len(all_keys), "value": frac(len(typed_keys), len(all_keys))},
    }


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", default=str(DEFAULT_BASELINE))
    ap.add_argument("--out", default=str(DEFAULT_OUT))
    args = ap.parse_args()

    metrics = compute()
    baseline = json.loads(Path(args.baseline).read_text(encoding="utf-8"))["metrics"]

    drops = []
    grows = []
    for name, m in metrics.items():
        base = baseline[name]["value"]
        if m["value"] < base:
            drops.append("%s: actual %s < baseline %s" % (name, m["value"], base))
        elif m["value"] > base:
            grows.append("%s: %s -> %s (re-pin baseline to lock)" % (name, base, m["value"]))

    for name, m in metrics.items():
        print("coverage.%-9s %4d/%-4d = %.4f (baseline %.4f)" % (name, m["num"], m["den"], m["value"], baseline[name]["value"]))

    out = {"metrics": metrics, "baseline": {k: v["value"] for k, v in baseline.items()},
           "drops": drops, "grows": grows, "ok": not drops}
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps(out, indent=2) + "\n", encoding="utf-8")

    if drops:
        print("coverage-check FAIL: " + "; ".join(drops))
        return 1
    for g in grows:
        print("coverage NOTE: " + g)
    print("ok coverage ratchet: no metric below baseline")
    return 0


if __name__ == "__main__":
    sys.exit(main())
