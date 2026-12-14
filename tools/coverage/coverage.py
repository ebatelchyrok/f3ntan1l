#!/usr/bin/env python3
"""SAM-95 + SAM-142 coverage ratchet: semantic share only grows, a drop fails CI.

Metrics (all hermetic, from committed files only: generated headers plus the
committed CUE text — no cue binary, no game files):

  SAM-95 (typed-API share, unchanged):
  heroes    CHero facades in generated/heroes/ matching a HeroId enumerator
  abilities AbilityId kId facades in generated/abilities+heroes/ vs AbilityId
  items     ItemId kId facades in generated/items/ vs ItemId
  specials  distinct SpecialKey::K used as ReadSpecial<T != float> vs all keys

  SAM-142 (semantic share, one fraction each):
  hero_abilities hero-ability facades with a role (any kIs* true) AND a live
            effect accessor (non-deprecated method reading ReadSpecial<);
            stubs returning 0 carry no ReadSpecial and never count
  active_items   active item facades (any ReadSpecial< use) with role AND
            effect, same predicate; 0 today — item headers carry no kIs*
            role flags (K4 open work), so the pin records the debt
  buffs     buff structs carrying kStates + kKind + kSource vs all BuffId;
            0 today — buffs are plain CModifier structs (K7 open work)
  talents   talent AbilityIds (specialbonus|talent, same def as the K1
            report) linked to a special; 0 today — linkage facts come
            from the live VPK oracle (report "Special upgrades", K5),
            hermetic pin is 0 until then
  events    curated event fields (tools/codegen-cue/canonical_event_fields.cue
            eventFields block) with a semantic `as` type vs all curated
            fields; raw scalars (int32_t/int64_t/float/bool/...) do not count

"Typed"/"semantic" is defined HERE (fixed regexes), not in the generator: the
generator cannot move the goalposts without changing its output shape, which
gen-parity pins. Denominators come from domain_ids.gen.hpp (the committed
snapshot), so no live game files or cue binary are needed.

Ratchet: `just coverage-check` exits 1 when any metric is below its pin in
tools/coverage/baseline.json. Growth passes; re-pin the baseline to lock the
new level. A sanctioned drop needs an owner waiver IN THE PIN FILE:
"waivers": {"<metric>": {"floor": 0.0, "owner": "<name>", "comment": "<link>"}}
— actuals at or above floor pass with a warning, below floor (or with no
waiver) fail. No second mechanism: this file is the SAM-95 ratchet extended.

Usage:
  python3 tools/coverage/coverage.py [--baseline tools/coverage/baseline.json]
                                     [--out build/coverage.json]
  python3 tools/coverage/coverage.py --self-test   # synthetic tree + drop test
Exit 1 when any metric is below its baseline. Growth passes; re-pin the
baseline to lock the ratchet.

Wiring: `just coverage-check`; CI checks job uploads build/coverage.json.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
GEN = REPO / "sdk" / "include" / "dota" / "generated"
DOMAIN_IDS = GEN / "domain_ids.gen.hpp"
EVENT_FIELDS_CUE = REPO / "tools" / "codegen-cue" / "canonical_event_fields.cue"
DEFAULT_BASELINE = Path(__file__).with_name("baseline.json")
DEFAULT_OUT = REPO / "build" / "coverage.json"

RAW_AS = {"int32_t", "int64_t", "uint32_t", "int16_t", "float", "double",
          "bool", "String", "Hash32"}


def enum_idents(text: str, enum: str) -> set[str]:
    m = re.search(r"enum class %s\b.*?\{(.*?)\};" % enum, text, re.S)
    if not m:
        raise ValueError("enum %s not found in domain_ids.gen.hpp" % enum)
    return set(re.findall(r"^\s*(\w+)\s*=", m.group(1), re.M))


def read_many(files: list[Path]) -> str:
    return "\n".join(f.read_text(encoding="utf-8") for f in files)


def class_chunks(text: str, kw: str) -> list[str]:
    """Split concatenated single-class headers; no brace matching needed."""
    return re.split(r"^%s " % kw, text, flags=re.M)[1:]


def kid_of(chunk: str, kind: str) -> str | None:
    m = re.search(r"static constexpr %sId kId = %sId::(\w+)" % (kind, kind), chunk)
    return m.group(1) if m else None


def has_role(chunk: str) -> bool:
    return bool(re.search(r"kIs\w+ = true", chunk))


def live_effect_lines(chunk: str) -> list[str]:
    """Non-deprecated methods backed by game data (ReadSpecial<).

    Deprecated Special_* aliases duplicate a live spelling, and stubs
    (`return 0.0f`) carry no ReadSpecial, so both are excluded here.
    """
    out = []
    for line in chunk.splitlines():
        if "ReadSpecial<" not in line or "[[deprecated" in line:
            continue
        if re.search(r"ReadSpecial<\s*float\s*>", line):
            continue  # float fallback is untyped: no derived effect
        mm = re.search(r"(\w+)\s*\([^;{}]*\)\s*const noexcept", line)
        if mm and mm.group(1).startswith("Special_"):
            continue
        out.append(line)
    return out


def frac(num: int, den: int) -> float:
    return round(num / den, 4) if den else 0.0


def compute(root: Path = REPO) -> dict:
    gen = root / "sdk" / "include" / "dota" / "generated"
    dom = (gen / "domain_ids.gen.hpp").read_text(encoding="utf-8")
    hero_ids = enum_idents(dom, "HeroId")
    ab_ids = enum_idents(dom, "AbilityId")
    item_ids = enum_idents(dom, "ItemId")
    buff_ids = enum_idents(dom, "BuffId")
    for name, s in (("HeroId", hero_ids), ("AbilityId", ab_ids),
                    ("ItemId", item_ids), ("BuffId", buff_ids)):
        if not s:
            raise ValueError("non-vacuous: no %s enumerators parsed" % name)

    hero_files = sorted((gen / "heroes").glob("*.hpp"))
    ab_files = sorted((gen / "abilities").glob("*.hpp"))
    item_files = sorted((gen / "items").glob("*.hpp"))
    if not hero_files or not ab_files or not item_files:
        raise ValueError("non-vacuous: a generated facade dir is empty/missing")

    hero_text = read_many(hero_files)
    ab_text = read_many(ab_files + hero_files)
    item_text = read_many(item_files)

    heroes = set(re.findall(r"^class (\w+) : public (?:CHero|HeroOf<)", hero_text, re.M)) & hero_ids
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

    ha_num = ha_den = 0
    seen_ab: set[str] = set()
    for c in class_chunks(read_many(ab_files), "class"):
        kid = kid_of(c, "Ability")
        if not kid or kid not in ab_ids or kid in seen_ab:
            continue
        seen_ab.add(kid)
        ha_den += 1
        if has_role(c) and live_effect_lines(c):
            ha_num += 1

    ai_num = ai_den = 0
    seen_it: set[str] = set()
    for c in class_chunks(item_text, "class"):
        kid = kid_of(c, "Item")
        if not kid or kid not in item_ids or kid in seen_it:
            continue
        seen_it.add(kid)
        if "ReadSpecial<" not in c:
            continue  # passive item: out of the active scope
        ai_den += 1
        if has_role(c) and live_effect_lines(c):
            ai_num += 1

    buff_text = (gen / "buffs.gen.hpp").read_text(encoding="utf-8")
    bu_num = 0
    for c in class_chunks(buff_text, "struct"):
        if kid_of(c, "Buff") is None:
            continue
        if "kStates" in c and "kKind" in c and "kSource" in c:
            bu_num += 1

    talents = {i for i in ab_ids if "specialbonus" in i.lower() or "talent" in i.lower()}
    if not talents:
        raise ValueError("non-vacuous: no talent AbilityIds parsed")
    ta_num = 0  # linkage facts are VPK-live (K5); hermetic pin stays 0

    cue = (root / "tools" / "codegen-cue" / "canonical_event_fields.cue").read_text(encoding="utf-8")
    ev_body = cue.split("eventFields: {", 1)[1]
    depth, ev_lines = 1, []
    for ln in ev_body.splitlines():
        depth += ln.count("{") - ln.count("}")
        ev_lines.append(ln)
        if depth == 0:
            break
    ev_text = "\n".join(ev_lines)
    ev_den = len(re.findall(r"\w+:\s*\{key:", ev_text))
    if not ev_den:
        raise ValueError("non-vacuous: no curated event fields parsed")
    ev_num = sum(1 for a in re.findall(r"as:\s*\"?([^,\"}]+)", ev_text)
                if a.strip().strip('"') not in RAW_AS)

    return {
        "heroes": {"num": len(heroes), "den": len(hero_ids),
                   "value": frac(len(heroes), len(hero_ids))},
        "abilities": {"num": len(abilities), "den": len(ab_ids),
                      "value": frac(len(abilities), len(ab_ids))},
        "items": {"num": len(items), "den": len(item_ids),
                  "value": frac(len(items), len(item_ids))},
        "specials": {"num": len(typed_keys), "den": len(all_keys),
                     "value": frac(len(typed_keys), len(all_keys))},
        "hero_abilities": {"num": ha_num, "den": ha_den, "value": frac(ha_num, ha_den)},
        "active_items": {"num": ai_num, "den": ai_den, "value": frac(ai_num, ai_den)},
        "buffs": {"num": bu_num, "den": len(buff_ids), "value": frac(bu_num, len(buff_ids))},
        "talents": {"num": ta_num, "den": len(talents), "value": frac(ta_num, len(talents))},
        "events": {"num": ev_num, "den": ev_den, "value": frac(ev_num, ev_den)},
    }


def compare(metrics: dict, baseline: dict, waivers: dict) -> tuple[list, list, list]:
    """(drops, waived, grows) against pins; a waived drop names its sanction."""
    drops, waived, grows = [], [], []
    for name, m in metrics.items():
        base = baseline[name]["value"]
        if m["value"] < base:
            w = waivers.get(name)
            if w and m["value"] >= w["floor"]:
                waived.append("%s: actual %s < baseline %s (waived by %s: %s)"
                              % (name, m["value"], base, w["owner"], w["comment"]))
            else:
                drops.append("%s: actual %s < baseline %s" % (name, m["value"], base))
        elif m["value"] > base:
            grows.append("%s: %s -> %s (re-pin baseline to lock)" % (name, base, m["value"]))
    return drops, waived, grows


def self_test() -> int:
    """QA: synthetic drop of a typed fact fails naming the metric; waiver works."""
    failures = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        gen = root / "sdk" / "include" / "dota" / "generated"
        (gen / "heroes").mkdir(parents=True)
        (gen / "abilities").mkdir(parents=True)
        (gen / "items").mkdir(parents=True)
        (gen / "domain_ids.gen.hpp").write_text(
            "enum class HeroId : uint32_t {\n    Lion = 0x1u,\n};\n"
            "enum class AbilityId : uint32_t {\n    LionImpale = 0x1u,\n"
            "    SpecialBonusUniqueLion3 = 0x2u,\n};\n"
            "enum class ItemId : uint32_t {\n    Blink = 0x1u,\n};\n"
            "enum class BuffId : uint32_t {\n    Modifier_SheepstickDebuff = 0x1u,\n};\n"
            "enum class SpecialKey : uint32_t {\n    Width = 0x1u,\n};\n", encoding="utf-8")
        hero = ("#pragma once\nclass Lion : public CHero {\npublic:\n"
                "    static constexpr HeroId kId = HeroId::Lion;\n};\n")
        (gen / "heroes" / "lion.gen.hpp").write_text(hero, encoding="utf-8")
        good = ("#pragma once\nclass LionImpale : public CTargetedUnitAbility {\npublic:\n"
                "    static constexpr AbilityId kId = AbilityId::LionImpale;\n"
                "    static constexpr bool kIsDisable = true;\n"
                "    Distance Width(int32_t lvl = -1) const noexcept "
                "{ return ReadSpecial<Distance>(SpecialKey::Width, lvl); }\n};\n")
        ab_file = gen / "abilities" / "lion.gen.hpp"
        ab_file.write_text(good, encoding="utf-8")
        item = ("#pragma once\nclass BlinkDagger : public CTargetedPointItem {\npublic:\n"
                "    static constexpr ItemId kId = ItemId::Blink;\n"
                "    static constexpr bool kIsNuke = true;\n"
                "    Distance MaxBlinkRange() const noexcept "
                "{ return ReadSpecial<Distance>(SpecialKey::Width); }\n};\n")
        (gen / "items" / "items.gen.hpp").write_text(
            item.replace("SpecialKey::Width", "SpecialKey::BlinkRange"), encoding="utf-8")
        (gen / "buffs.gen.hpp").write_text(
            "#pragma once\nstruct SheepstickHex : CModifier {\n"
            "    static constexpr BuffId kId = BuffId::Modifier_SheepstickDebuff;\n};\n",
            encoding="utf-8")
        cue_dir = root / "tools" / "codegen-cue"
        cue_dir.mkdir(parents=True)
        (cue_dir / "canonical_event_fields.cue").write_text(
            "package codegen\neventFields: {\n\tev: {\n\t\tevent: \"ev\"\n\t\tfields: {\n"
            "\t\t\tf: {key: \"damage\", name: \"Amount\", as: \"Damage\", "
            "required: true, note: \"x\"}\n\t\t}\n\t}\n}\n", encoding="utf-8")

        full = compute(root)
        check(full["specials"]["value"] == 1.0, "synthetic specials start at 1.0")
        check(full["hero_abilities"]["value"] == 1.0, "synthetic hero ability starts covered")

        # Artificial coverage drop: the typed fact loses its source type.
        ab_file.write_text(good.replace("ReadSpecial<Distance>", "ReadSpecial<float>"),
                           encoding="utf-8")
        dropped = compute(root)
        base = {k: {"value": v["value"]} for k, v in full.items()}
        drops, waived, _ = compare(dropped, base, {})
        check(any(d.startswith("specials:") for d in drops),
              "drop names the specials metric: %s" % drops)
        check(any(d.startswith("hero_abilities:") for d in drops),
              "drop names the hero_abilities metric: %s" % drops)
        check(not waived, "no waiver recorded")

        w = {"specials": {"floor": 0.0, "owner": "o", "comment": "c"},
             "hero_abilities": {"floor": 0.0, "owner": "o", "comment": "c"}}
        drops2, waived2, _ = compare(dropped, base, w)
        check(not drops2 and len(waived2) == 2, "owner waiver sanctions the drop")
    if failures:
        print("coverage self-test FAIL")
        return 1
    print("ok coverage self-test")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", default=str(DEFAULT_BASELINE))
    ap.add_argument("--out", default=str(DEFAULT_OUT))
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.self_test:
        return self_test()

    metrics = compute()
    raw = json.loads(Path(args.baseline).read_text(encoding="utf-8"))
    baseline = raw["metrics"]
    waivers = raw.get("waivers", {})

    drops, waived, grows = compare(metrics, baseline, waivers)

    for name, m in metrics.items():
        print("coverage.%-14s %4d/%-4d = %.4f (baseline %.4f)"
              % (name, m["num"], m["den"], m["value"], baseline[name]["value"]))

    out = {"metrics": metrics, "baseline": {k: v["value"] for k, v in baseline.items()},
           "drops": drops, "waived": waived, "grows": grows, "ok": not drops}
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps(out, indent=2) + "\n", encoding="utf-8")

    for w in waived:
        print("coverage WAIVED: " + w)
    if drops:
        print("coverage-check FAIL: " + "; ".join(drops))
        return 1
    for g in grows:
        print("coverage NOTE: " + g)
    print("ok coverage ratchet: no metric below baseline")
    return 0


if __name__ == "__main__":
    sys.exit(main())
