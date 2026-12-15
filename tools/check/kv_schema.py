#!/usr/bin/env python3
"""SAM-172 (plan_v3 D-05): KV schema gate.

KV files are free-form: an unknown key from a new patch must not silently
drop, and a key that changed type must not silently coerce. This gate owns
the described KV schema (which keys each block kind has, their kinds, which
are required, which reference other keys) and validates KV input against it:

* unknown key  -> warning, recorded as a "new KV field" in the patch report
  and preserved verbatim in the IR JSON (`raw`);
* type change of a known key (vs schema or vs baseline snapshot) -> error,
  "red link", nonzero exit;
* missing required key -> error.

Usage:
  python tools/check/kv_schema.py                    # gate over committed fixtures
  python tools/check/kv_schema.py --self-test        # gate must catch its own bad fixtures
  python tools/check/kv_schema.py FILES...           # validate explicit KV files
  python tools/check/kv_schema.py --vpk-dir DIR      # validate real game KV files
  Options: --baseline F (default: fixtures baseline), --ir-out F, --report-out F.

Stdlib only. Exit 0 = no errors (new-field warnings are fine, they are the
report); exit 1 = red findings; exit 2 = usage/IO error.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
FIXTURES = HERE / "fixtures" / "kv_schema"
DEFAULT_BASELINE = FIXTURES / "baseline.json"
DEFAULT_REPORT = REPO / "build" / "kv-schema-report.md"

# --- KV text model -----------------------------------------------------------
# Mirrors tools/codegen-rs/src/kv.rs: whitespace, `//` comments, `{`/`}`,
# `"..."` quoted strings with `\X` escapes, bare tokens; duplicate keys
# overwrite in place; unclosed frames attach at EOF.


def tokenize(text: str) -> list:
    toks: list = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c in " \t\r\n":
            i += 1
        elif c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                i += 1
        elif c in "{}":
            toks.append(c)
            i += 1
        elif c == '"':
            buf: list = []
            j = i + 1
            while j < n:
                d = text[j]
                if d == "\\" and j + 1 < n:
                    buf.append(text[j + 1])
                    j += 2
                elif d == '"':
                    j += 1
                    break
                else:
                    buf.append(d)
                    j += 1
            toks.append("".join(buf))
            i = j
        else:
            j = i
            while j < n and text[j] not in " \t\r\n{}\"":
                j += 1
            toks.append(text[i:j])
            i = j
    return toks


def parse(text: str) -> dict:
    """Parse KV text into nested dicts (tables) / strings, order-preserving."""
    stack: list = [[None, {}]]
    key = None
    for tok in tokenize(text):
        if tok == "{":
            stack.append([key, {}])
            key = None
        elif tok == "}":
            if len(stack) > 1:
                k, frame = stack.pop()
                if k is not None:
                    stack[-1][1][k] = frame
            key = None
        elif key is not None:
            stack[-1][1][key] = tok
            key = None
        else:
            key = tok
    while len(stack) > 1:
        k, frame = stack.pop()
        if k is not None:
            stack[-1][1][k] = frame
    if key is not None:
        stack[-1][1][key] = key
    return stack[0][1]


# --- Value kinds -------------------------------------------------------------

INT_RE = re.compile(r"^[+-]?\d+$")
FLOAT_RE = re.compile(r"^[+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?$")
NUM_RE = re.compile(r"^[+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?%?$")


def infer_kind(raw: str) -> str:
    """Kind of one scalar KV value: bool01 | int | float | numrun | flags | str."""
    s = raw.strip()
    if s in ("0", "1", "true", "false", "True", "False"):
        # Ambiguous with int ("0"/"1") on purpose: the schema decides which
        # reading is right; inference alone reports bool01 only for spellings
        # an int reading cannot take... except 0/1. Callers treat int/bool01
        # from inference as one numeric-ish family only via the schema.
        return "bool01" if not INT_RE.match(s) else "int"
    if INT_RE.match(s):
        return "int"
    if FLOAT_RE.match(s):
        return "float"
    toks = [t for t in s.replace(",", " ").split() if t]
    if len(toks) >= 2 and all(NUM_RE.match(t) for t in toks):
        return "numrun"
    if "|" in s:
        return "flags"
    return "str"


NUMERIC = {"int", "float", "numrun"}


def is_red_change(old: str, new: str) -> bool:
    """True when kind change must fail the gate (silent coercion risk)."""
    if old == new:
        return False
    if old in NUMERIC and new in NUMERIC:
        # Same value family, new shape: single value gained levels
        # (int->numrun), or precision changed (int->float). The latter is a
        # real type change: a silent float->int read would truncate.
        if {old, new} <= {"int", "numrun"} | {"float", "numrun"} and old != new:
            if "numrun" in (old, new):
                return False
        return True
    return True


# --- Schema (D-05) -----------------------------------------------------------
# kind: expected value kind; required: block invalid without it;
# ref: key value references another KV entity (talent | special | modifier).

# Items are abilities with a price tag: cast keys live in both block kinds.
SHARED_CAST_KEYS = {
    "AbilityBehavior": ("flags", False, None),
    "AbilityManaCost": ("numrun", False, None),
    "AbilityCooldown": ("numrun", False, None),
    "AbilityCastRange": ("numrun", False, None),
    "AbilityCastRangeBuffer": ("numrun", False, None),
    "AbilityCastPoint": ("numrun", False, None),
    "AbilityChannelTime": ("numrun", False, None),
    "AbilityCharges": ("numrun", False, None),
    "AbilityChargeRestoreTime": ("numrun", False, None),
    "MaxLevel": ("int", False, None),
    "AbilityCastAnimation": ("str", False, None),
    "AbilityCastGestureSlot": ("str", False, None),
    "AbilityModifierSupportValue": ("str", False, None),
    "SpellImmunityType": ("str", False, None),
    "SpellDispellableType": ("str", False, None),
    "HasScepterUpgrade": ("bool01", False, None),
    "HasShardUpgrade": ("bool01", False, None),
    "AbilityValues": ("table", False, None),
    "AbilitySpecial": ("table", False, None),
}

ABILITY_KEYS = dict(SHARED_CAST_KEYS)
ABILITY_KEYS.update({
    "AbilityBehavior": ("flags", True, None),
    "AbilityUnitTargetTeam": ("str", False, None),
    "AbilityUnitTargetType": ("flags", False, None),
    "AbilityUnitTargetFlags": ("flags", False, None),
    "AbilityUnitDamageType": ("str", False, None),
    "FightRecapLevel": ("int", False, None),
    "AbilityDraftDisabled": ("bool01", False, None),
    "AbilityDraftIgnoreCount": ("int", False, None),
})

ABILITY_VALUES_ENTRY_KEYS = {
    "value": ("numrun", False, None),
    "var_type": ("str", False, None),
    "dynamic_value": ("str", False, None),
    "LinkedSpecialBonus": ("str", False, "special"),
    "LinkedSpecialBonusField": ("str", False, None),
    "LinkedSpecialBonusOperation": ("str", False, None),
    "RequiresScepter": ("bool01", False, None),
    "RequiresShard": ("bool01", False, None),
}

ITEM_KEYS = dict(SHARED_CAST_KEYS)
ITEM_KEYS.update({
    "ID": ("int", True, None),
    "ItemCost": ("int", False, None),
    "ItemPurchasable": ("bool01", False, None),
    "ItemSellable": ("bool01", False, None),
    "ItemShareable": ("str", False, None),
    "ItemKillable": ("bool01", False, None),
    "ItemCombines": ("bool01", False, None),
    "ItemRecipe": ("bool01", False, None),
    "ItemQuality": ("str", False, None),
    "ItemAliases": ("str", False, None),
    "ItemRequirements": ("table", False, None),
    "ItemResult": ("int", False, "item"),
    "ItemStockMax": ("int", False, None),
    "ItemStockTime": ("int", False, None),
    "ItemInitialCharges": ("int", False, None),
    "ItemDisplayCharges": ("bool01", False, None),
    "ItemCastOnPickup": ("bool01", False, None),
    "ItemNeutralTier": ("int", False, None),
    "Model": ("str", False, None),
    "Effect": ("str", False, None),
})

HERO_KEYS = {
    "HeroID": ("int", True, None),
    "Role": ("str", False, None),
    "Rolelevels": ("numrun", False, None),
    "ArmorPhysical": ("float", False, None),
    "AttackCapabilities": ("str", False, None),
    "AttackDamageMin": ("int", False, None),
    "AttackDamageMax": ("int", False, None),
    "AttributePrimary": ("str", False, None),
    "AttributeBaseStrength": ("float", False, None),
    "AttributeBaseAgility": ("float", False, None),
    "AttributeBaseIntelligence": ("float", False, None),
    "MovementSpeed": ("int", False, None),
    "VisionDaytimeRange": ("int", False, None),
    "VisionNighttimeRange": ("int", False, None),
    "AbilityLayout": ("int", False, None),
}

UNIT_KEYS = {
    "BaseClass": ("str", False, None),
    "Model": ("str", False, None),
    "SoundSet": ("str", False, None),
    "ArmorPhysical": ("float", False, None),
    "AttackCapabilities": ("str", False, None),
    "AttackDamageMin": ("int", False, None),
    "AttackDamageMax": ("int", False, None),
    "BountyXP": ("numrun", False, None),
    "BountyGoldMin": ("int", False, None),
    "BountyGoldMax": ("int", False, None),
    "ModelScale": ("float", False, None),
    "MovementSpeed": ("int", False, None),
}

MODIFIER_KEYS = {
    "Passive": ("bool01", False, None),
    "IsHidden": ("bool01", False, None),
    "IsDebuff": ("bool01", False, None),
    "IsBuff": ("bool01", False, None),
    "IsPurgable": ("bool01", False, None),
    "Attributes": ("str", False, None),
    "TextureName": ("str", False, None),
    "EffectName": ("str", False, None),
    "EffectAttachType": ("str", False, None),
    "States": ("table", False, None),
    "Properties": ("table", False, None),
}

SCHEMAS = {
    "ability": ABILITY_KEYS,
    "item": ITEM_KEYS,
    "hero": HERO_KEYS,
    "unit": UNIT_KEYS,
    "modifier": MODIFIER_KEYS,
}

# Block-kind routing by marker keys (mirrors discover.rs heuristics).
KIND_MARKERS = (
    ("item", ("ItemCost", "ItemRecipe", "ItemQuality")),
    ("hero", ("HeroID",)),
    ("ability", ("AbilityBehavior", "AbilityValues", "AbilitySpecial")),
)


def block_kind(block: dict) -> str:
    for kind, markers in KIND_MARKERS:
        if any(m in block for m in markers):
            return kind
    if any(k in MODIFIER_KEYS for k in block):
        return "modifier"
    if any(k in UNIT_KEYS for k in block):
        return "unit"
    return "ability"


def special_entry_kind(key: str) -> str | None:
    """Kind of a nested AbilityValues entry key (talent/scepter/shard/facet refs)."""
    if key in ABILITY_VALUES_ENTRY_KEYS:
        return ABILITY_VALUES_ENTRY_KEYS[key][0]
    if key.startswith("special_bonus_facet_"):
        return "delta"
    if key.startswith("special_bonus_"):
        return "ref"
    return None


def check_value_kind(declared: str, raw: str) -> bool:
    """True when a raw value reads as the schema-declared kind."""
    if declared == "table":
        return False  # caller handles tables separately
    if declared == "numrun":
        k = infer_kind(raw)
        return k in NUMERIC
    if declared == "flags":
        return infer_kind(raw) in ("flags", "str")
    if declared == "bool01":
        return raw.strip() in ("0", "1", "true", "false", "True", "False")
    if declared == "int":
        return bool(INT_RE.match(raw.strip()))
    if declared == "float":
        return bool(FLOAT_RE.match(raw.strip()))
    if declared == "str":
        # Enum/string keys must read as text: a purely numeric value
        # ("AbilityUnitTargetTeam" "123") is a type change, not a string.
        return infer_kind(raw) in ("str", "flags")
    return True


# --- Validation --------------------------------------------------------------


class Finding:
    def __init__(self, severity: str, where: str, message: str):
        assert severity in ("new-field", "error")
        self.severity = severity
        self.where = where
        self.message = message

    def as_dict(self) -> dict:
        return {"severity": self.severity, "where": self.where, "message": self.message}


def validate_block(name: str, block: dict, baseline_kinds: dict,
                   findings: list, ir: dict) -> None:
    kind = block_kind(block)
    schema = SCHEMAS[kind]
    known: dict = {}
    raw: dict = {}
    for key, val in block.items():
        where = f"{name}.{key}"
        if isinstance(val, dict):
            if key in ("AbilityValues", "AbilitySpecial") and isinstance(val, dict):
                for sub, node in val.items():
                    sub_where = f"{where}.{sub}"
                    if isinstance(node, dict):
                        for ek, ev in node.items():
                            ek_where = f"{sub_where}.{ek}"
                            dk = special_entry_kind(ek)
                            if dk is None:
                                findings.append(Finding(
                                    "new-field", ek_where,
                                    f"новое поле KV: неизвестный ключ '{ek}' "
                                    f"в AbilityValues '{sub}'"))
                                raw[ek_where] = ev if isinstance(ev, str) else dict(ev)
                            elif dk in ("delta", "ref"):
                                # Talent/facet deltas ("special_bonus_*") are
                                # numeric runs ("+250"): prose here is a type
                                # change, not a talent reference.
                                if not isinstance(ev, str) or not check_value_kind(
                                        "numrun", ev):
                                    findings.append(Finding(
                                        "error", ek_where,
                                        f"смена типа ключа: '{ek}' не читается "
                                        f"как числовой ряд"))
                            elif not isinstance(ev, str) or not check_value_kind(dk, ev):
                                findings.append(Finding(
                                    "error", ek_where,
                                    f"смена типа ключа: '{ek}' не читается как {dk}"))
                    elif isinstance(node, str):
                        # Scalar AbilityValues entry ("duration" "2.0 2.4"):
                        # prose here breaks the same contract as a bad "value".
                        if not check_value_kind("numrun", node):
                            findings.append(Finding(
                                "error", sub_where,
                                f"смена типа ключа: '{sub}' не читается "
                                f"как числовой ряд"))
                            known[f"{sub}"] = infer_kind(node)
                        else:
                            known[f"{sub}"] = "numrun"
                known[key] = "table"
                continue
            if key in schema and schema[key][0] == "table":
                known[key] = "table"
                continue
            findings.append(Finding(
                "new-field", where,
                f"новое поле KV: неизвестный ключ '{key}' (таблица)"))
            raw[key] = dict(val)
            continue
        declared = schema.get(key)
        if declared is None:
            findings.append(Finding(
                "new-field", where,
                f"новое поле KV: неизвестный ключ '{key}'"))
            raw[key] = val
            continue
        want = declared[0]
        if not check_value_kind(want, val):
            findings.append(Finding(
                "error", where,
                f"смена типа ключа: '{key}' не читается как {want} "
                f"(значение {val!r})"))
            known[key] = infer_kind(val)
            continue  # one red link per key: skip the baseline diff below
        # Baseline diff: same declared kind, new observed shape.
        cur = infer_kind(val) if want == "numrun" else want
        base = baseline_kinds.get(key)
        if base is not None and is_red_change(base, cur):
            findings.append(Finding(
                "error", where,
                f"смена типа ключа: '{key}' был {base}, стал {cur}"))
        known[key] = cur if want == "numrun" else want
    for key, (want, required, _ref) in schema.items():
        if required and key not in block:
            findings.append(Finding(
                "error", name,
                f"нет обязательного ключа: '{key}' ({kind})"))
    ir[name] = {"kind": kind, "known": known, "raw": raw}


def validate_doc(doc: dict, baseline: dict) -> tuple[list, dict]:
    findings: list = []
    ir: dict = {}
    for name, block in doc.items():
        if not isinstance(block, dict):
            continue
        base = baseline.get(name, {}) if isinstance(baseline, dict) else {}
        validate_block(name, block, base, findings, ir)
    return findings, ir


# --- Patch report (Markdown, CI artifact) ------------------------------------

def render_report(findings: list, sources: list) -> str:
    new = [f for f in findings if f.severity == "new-field"]
    red = [f for f in findings if f.severity == "error"]
    lines = ["# KV patch report (SAM-172, D-05)", "",
             f"Sources: {', '.join(sources) if sources else '—'}", "",
             f"New KV fields: {len(new)}. Changed/broken keys: {len(red)}.", ""]
    lines += ["## Новое поле KV", ""]
    if new:
        for f in sorted(new, key=lambda x: x.where):
            lines.append(f"- `{f.where}` — {f.message}")
    else:
        lines.append("Нет новых ключей.")
    lines += ["", "## Красное звено (смена типа / нет обязательного)", ""]
    if red:
        for f in sorted(red, key=lambda x: x.where):
            lines.append(f"- `{f.where}` — {f.message}")
    else:
        lines.append("Красных звеньев нет.")
    lines.append("")
    return "\n".join(lines)


# --- CLI ---------------------------------------------------------------------

def load_baseline(path: Path) -> dict:
    if not path.is_file():
        return {}
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (ValueError, OSError):
        return {}
    return data if isinstance(data, dict) else {}


def collect_inputs(args: list) -> tuple[list, str | None]:
    files: list = []
    vpk_dir: str | None = None
    i = 0
    while i < len(args):
        if args[i] == "--vpk-dir" and i + 1 < len(args):
            vpk_dir = args[i + 1]
            i += 2
        elif args[i].startswith("--"):
            i += 2 if (i + 1 < len(args) and not args[i + 1].startswith("--")) else 1
        else:
            files.append(args[i])
            i += 1
    return files, vpk_dir


def main(argv: list) -> int:
    if "--self-test" in argv:
        return self_test()
    baseline_path = DEFAULT_BASELINE
    ir_out: str | None = None
    report_out = str(DEFAULT_REPORT)
    rest: list = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--baseline" and i + 1 < len(argv):
            baseline_path = Path(argv[i + 1])
            i += 2
        elif a == "--ir-out" and i + 1 < len(argv):
            ir_out = argv[i + 1]
            i += 2
        elif a == "--report-out" and i + 1 < len(argv):
            report_out = argv[i + 1]
            i += 2
        else:
            rest.append(a)
            i += 1
    files, vpk_dir = collect_inputs(rest)
    if vpk_dir is not None:
        vpk = Path(vpk_dir)
        cands = [vpk / "scripts/npc/npc_abilities.txt",
                 vpk / "scripts/npc/items.txt",
                 vpk / "scripts/npc/npc_heroes.txt"]
        files = [str(p) for p in cands if p.is_file()]
        if not files:
            print(f"kv_schema: no KV files under {vpk_dir} (loud skip, not green)",
                  file=sys.stderr)
            return 2
    if not files:
        files = sorted(str(p) for p in FIXTURES.glob("clean_*.txt"))
    if not files:
        print("kv_schema: no input files", file=sys.stderr)
        return 2
    baseline = load_baseline(baseline_path)
    findings: list = []
    ir: dict = {}
    sources: list = []
    for f in files:
        try:
            doc = parse(Path(f).read_text(encoding="utf-8", errors="replace"))
        except OSError as e:
            print(f"kv_schema: cannot read {f}: {e}", file=sys.stderr)
            return 2
        sources.append(Path(f).name)
        f_find, f_ir = validate_doc(doc, baseline)
        findings.extend(f_find)
        ir.update(f_ir)
    report = render_report(findings, sources)
    try:
        Path(report_out).parent.mkdir(parents=True, exist_ok=True)
        Path(report_out).write_text(report, encoding="utf-8", newline="\n")
    except OSError as e:
        print(f"kv_schema: cannot write report: {e}", file=sys.stderr)
        return 2
    if ir_out is not None:
        try:
            Path(ir_out).write_text(json.dumps(ir, ensure_ascii=False,
                                               indent=2, sort_keys=True),
                                     encoding="utf-8", newline="\n")
        except OSError as e:
            print(f"kv_schema: cannot write IR: {e}", file=sys.stderr)
            return 2
    red = [f for f in findings if f.severity == "error"]
    new = [f for f in findings if f.severity == "new-field"]
    print(f"kv_schema ok: {len(sources)} file(s), "
          f"{len(new)} new field(s), {len(red)} red link(s) -> {report_out}")
    for f in red:
        print(f"kv_schema RED: {f.where}: {f.message}", file=sys.stderr)
    return 1 if red else 0


# --- Self-test (the gate must catch its own bad fixtures) --------------------

def self_test() -> int:
    fails: list = []

    def check(cond: bool, msg: str) -> None:
        if not cond:
            fails.append(msg)
            print(f"kv_schema self-test FAILED: {msg}", file=sys.stderr)

    # Parser mirrors kv.rs: comments, escapes, dup-overwrite, unclosed frames.
    m = parse('// c\n"A" {\n bare 1\n "q\\"q" "v"\n Sub { x y }\n "k" "1" "k" "2"\n')
    check(m["A"]["bare"] == "1", "bare token")
    check(m["A"]['q"q'] == "v", "escape")
    check(m["A"]["Sub"]["x"] == "y", "nested")
    check(m["A"]["k"] == "2", "dup overwrite keeps last")
    check(parse('"a" { "k" "v" ')["a"]["k"] == "v", "unclosed frame attaches")

    # Kind inference.
    check(infer_kind("1") == "int", "int")
    check(infer_kind("14.5") == "float", "float")
    check(infer_kind("100 120 140") == "numrun", "run")
    check(infer_kind("HERO | BASIC") == "flags", "flags")
    check(infer_kind("DOTA_UNIT_TARGET_HERO") == "str", "str")

    # Red rules: silent-coercion shapes fail, level-count growth does not.
    check(is_red_change("int", "str"), "int->str red")
    check(is_red_change("int", "float"), "int->float red")
    check(is_red_change("numrun", "str"), "run->str red")
    check(is_red_change("str", "table"), "str->table red")
    check(not is_red_change("int", "numrun"), "int->run is growth, not red")
    check(not is_red_change("float", "numrun"), "float->run is growth, not red")
    check(not is_red_change("int", "int"), "same kind ok")

    # Schema sanity: every key has a known kind, required sets are minimal.
    for kind, keys in SCHEMAS.items():
        for key, (want, _req, _ref) in keys.items():
            check(want in ("str", "int", "float", "bool01", "numrun", "flags", "table"),
                  f"schema kind known: {kind}.{key}={want}")

    # Fixture: unknown key + type change -> expected report, exit 1.
    patch = FIXTURES / "patch_voodoo.txt"
    check(patch.is_file(), "patch fixture exists")
    if patch.is_file():
        doc = parse(patch.read_text(encoding="utf-8"))
        baseline = load_baseline(DEFAULT_BASELINE)
        findings, ir = validate_doc(doc, baseline)
        red = [f for f in findings if f.severity == "error"]
        new = [f for f in findings if f.severity == "new-field"]
        check(any("AbilityNewfangledHook" in f.where for f in new),
              "unknown key reported as new KV field")
        check(any("AbilityCooldown" in f.where for f in red),
              "type change is a red link")
        check("lion_voodoo" in ir and "AbilityNewfangledHook" in ir["lion_voodoo"]["raw"],
              "unknown key raw value preserved in IR")
        report = render_report(findings, [patch.name])
        check("Новое поле KV" in report and "AbilityNewfangledHook" in report,
              "report lists the new field")
        check("Красное звено" in report and "AbilityCooldown" in report,
              "report lists the red link")

    # Talent/facet deltas and scalar specials are numeric, enum strings are
    # text: prose or digits in the wrong place is a red link, not a skip.
    def doc_with(sub_node, extra_top=None):
        top = {"AbilityBehavior": "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET"}
        if extra_top:
            top.update(extra_top)
        top["AbilityValues"] = {"duration": sub_node}
        return {"probe": top}

    f_delta, _ = validate_doc(
        doc_with({"value": "2.0", "special_bonus_unique_x": "soon"}), {})
    check(any(f.severity == "error" and "special_bonus_unique_x" in f.where
              for f in f_delta),
          "talent delta prose is a red link")
    f_facet, _ = validate_doc(
        doc_with({"value": "2.0", "special_bonus_facet_x": "soon"}), {})
    check(any(f.severity == "error" and "special_bonus_facet_x" in f.where
              for f in f_facet),
          "facet delta prose is a red link")
    f_scalar, _ = validate_doc(doc_with("soon"), {})
    check(any(f.severity == "error" and "duration" in f.where
              for f in f_scalar),
          "scalar special prose is a red link")
    f_enum, _ = validate_doc(
        doc_with("2.0", {"AbilityUnitTargetTeam": "123"}), {})
    check(any(f.severity == "error" and "AbilityUnitTargetTeam" in f.where
              for f in f_enum),
          "numeric enum string is a red link")
    f_ok, _ = validate_doc(
        doc_with({"value": "2.0", "special_bonus_unique_x": "+250"}), {})
    check(not [f for f in f_ok if f.severity == "error"],
          "numeric talent delta stays green")

    # Empty --vpk-dir is a loud skip, not a green pass.
    check(main(["--vpk-dir", "/definitely/missing-kv-dir"]) == 2,
          "empty vpk dir exits nonzero")

    # Clean fixture: no red links, exit path stays 0.
    clean = sorted(FIXTURES.glob("clean_*.txt"))
    check(bool(clean), "clean fixtures exist")
    if clean:
        baseline = load_baseline(DEFAULT_BASELINE)
        all_findings: list = []
        for f in clean:
            doc = parse(f.read_text(encoding="utf-8"))
            ff, _ = validate_doc(doc, baseline)
            all_findings.extend(ff)
        check(not [f for f in all_findings if f.severity == "error"],
              "clean fixtures have no red links")

    if fails:
        return 1
    print("kv_schema self-test ok: parser, kinds, red rules, fixtures green/red as expected")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
