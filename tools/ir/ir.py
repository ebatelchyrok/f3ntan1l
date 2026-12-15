#!/usr/bin/env python3
"""SAM-169: versioned class-member IR (plan_v3.md D-04, D-26).

One small stdlib-only link: read a member IR document, apply manual
overrides, search it, diff two of them. The IR carries the D-04 member
fields (type, unit, range, thread level, networked, scaling, source);
manual unit/level/range fixes live in ir-overrides/*.json (D-26), never
in generated code.

Document shape (see ir.schema.json next to this file):
  {"ir_version": "1.0.0", "classes": [
    {"name": ..., "module": ..., "size": ...,
     "fields": [{"name": ..., "type": ..., "offset": ..., "size": ...,
                 "unit": ..., "range": {"min":..,"max":..}, ...}]}]}

Versioning is semver: an unknown major is refused, unknown minor/patch
and unknown keys are tolerated (a newer patch may add fields).

Usage:
  python3 tools/ir/ir.py check <ir.json>
  python3 tools/ir/ir.py find <ir.json> <substr>
  python3 tools/ir/ir.py diff <old.json> <new.json> [--out report.md]
  python3 tools/ir/ir.py apply-overrides <ir.json> --overrides-dir DIR
      [--out patched.json] [--report report.json]
  python3 tools/ir/ir.py --self-test   # QA: major gate, leniency,
      # overrides + stale warning, golden member diff, CUE parity
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]

SUPPORTED_MAJOR = 1

# Required member keys (D-04 base: name/type/offset/size).
REQUIRED_MEMBER_KEYS = ("name", "type", "offset", "size")

# Optional D-04 enrichment keys a member may carry.
ENRICHMENT_KEYS = ("unit", "range", "networked", "thread_level",
                   "snapshot_column", "confidence", "source", "scaling",
                   "stability", "doc", "game_ref", "since_patch")

# Single vocabulary (D-04 units; CUE #IrUnit in tools/codegen-cue/schema.cue
# is authoritative — --self-test checks parity, no duplicates).
IR_UNITS = ("float", "bool", "Duration", "Distance", "Damage", "Mana",
            "Health", "Percent", "Speed", "Angle", "int32_t")

# R-08 verb thread levels, reused for the member read level.
IR_THREAD_LEVELS = ("Any", "ReadPhase", "Game", "Draw", "Raw")

IR_SOURCES = ("offline", "online", "kv", "manual")


class IrError(Exception):
    pass


def parse_version(text: str) -> tuple[int, int, int]:
    m = re.fullmatch(r"\s*(\d+)\.(\d+)\.(\d+)\s*", text or "")
    if not m:
        raise IrError("bad ir_version %r (want MAJOR.MINOR.PATCH)" % text)
    return int(m.group(1)), int(m.group(2)), int(m.group(3))


def check_member(member: dict, where: str) -> None:
    for key in REQUIRED_MEMBER_KEYS:
        if key not in member:
            raise IrError("%s: member misses %r" % (where, key))
    if "unit" in member and member["unit"] not in IR_UNITS:
        raise IrError("%s: bad unit %r" % (where, member["unit"]))
    if "thread_level" in member and member["thread_level"] not in IR_THREAD_LEVELS:
        raise IrError("%s: bad thread_level %r" % (where, member["thread_level"]))
    if "source" in member and member["source"] not in IR_SOURCES:
        raise IrError("%s: bad source %r" % (where, member["source"]))


def load_ir(path: str | Path) -> dict:
    """Read + validate. Unknown major fails; unknown keys are ignored."""
    try:
        doc = json.loads(Path(path).read_text(encoding="utf-8"))
    except OSError as e:
        raise IrError("cannot read %s: %s" % (path, e))
    except ValueError as e:
        raise IrError("cannot parse %s: %s" % (path, e))
    if not isinstance(doc, dict):
        raise IrError("%s: top level must be an object" % path)
    major, _, _ = parse_version(doc.get("ir_version", ""))
    if major != SUPPORTED_MAJOR:
        raise IrError("%s: ir_version major %d unsupported (want %d)"
                      % (path, major, SUPPORTED_MAJOR))
    classes = doc.get("classes", [])
    if not isinstance(classes, list):
        raise IrError("%s: classes must be a list" % path)
    for cls in classes:
        if not isinstance(cls, dict):
            raise IrError("%s: class must be an object" % path)
        for f in cls.get("fields", []):
            check_member(f, "%s::%s" % (cls.get("name", "?"), f.get("name", "?")))
    return doc


def index_members(doc: dict) -> dict[tuple[str, str], dict]:
    """(class, field) -> member dict."""
    out: dict[tuple[str, str], dict] = {}
    for cls in doc.get("classes", []):
        for f in cls.get("fields", []):
            out[(cls.get("name", ""), f.get("name", ""))] = f
    return out


def load_overrides(overrides_dir: str | Path) -> list[dict]:
    """Read *.json override files (each {"overrides": [...]})."""
    files = sorted(Path(overrides_dir).glob("*.json"))
    entries: list[dict] = []
    for fp in files:
        try:
            doc = json.loads(fp.read_text(encoding="utf-8"))
        except (OSError, ValueError) as e:
            raise IrError("cannot load override %s: %s" % (fp, e))
        for e in doc.get("overrides", []):
            e = dict(e)
            e["_file"] = fp.name
            entries.append(e)
    return entries


def check_override(e: dict) -> None:
    where = "%s %s::%s" % (e.get("_file", "?"), e.get("class", "?"),
                           e.get("field", "?"))
    for key in ("class", "field", "patch", "reason", "review_by"):
        if not e.get(key):
            raise IrError("%s: override needs %r" % (where, key))
    if not isinstance(e["patch"], dict):
        raise IrError("%s: patch must be an object" % where)
    for key in e["patch"]:
        if key not in ENRICHMENT_KEYS:
            raise IrError("%s: patch key %r is not an enrichment field"
                          % (where, key))


def apply_overrides(doc: dict, entries: list[dict]) -> tuple[dict, dict]:
    """Patch members in place; report {applied, unused} (stale = warning)."""
    members = index_members(doc)
    applied, unused = [], []
    for e in entries:
        check_override(e)
        key = (e["class"], e["field"])
        if key not in members:
            unused.append({"class": e["class"], "field": e["field"],
                           "reason": e["reason"], "file": e["_file"]})
            continue
        members[key].update(e["patch"])
        members[key]["source"] = "manual"
        applied.append({"class": e["class"], "field": e["field"],
                        "keys": sorted(e["patch"]), "file": e["_file"]})
    return doc, {"applied": applied, "unused": unused}


def find(doc: dict, substr: str) -> list[str]:
    """Case-insensitive substring over Class::field and class names."""
    needle = substr.lower()
    hits = set()
    for cls in doc.get("classes", []):
        cname = cls.get("name", "")
        if needle in cname.lower():
            hits.add(cname)
        for f in cls.get("fields", []):
            if needle in f.get("name", "").lower():
                hits.add("%s::%s" % (cname, f.get("name", "")))
    return sorted(hits)


def diff_docs(old: dict, new: dict) -> dict:
    """Member diff: added / removed / changed type / changed unit / other."""
    report: dict = {"classes": {}}
    old_c = {c.get("name", ""): c for c in old.get("classes", [])}
    new_c = {c.get("name", ""): c for c in new.get("classes", [])}
    for cname in sorted(set(old_c) | set(new_c)):
        if cname not in old_c:
            fs = [f.get("name", "") for f in new_c[cname].get("fields", [])]
            report["classes"][cname] = {"status": "added", "added": sorted(fs),
                                        "removed": [], "type": [],
                                        "unit": [], "other": []}
        elif cname not in new_c:
            fs = [f.get("name", "") for f in old_c[cname].get("fields", [])]
            report["classes"][cname] = {"status": "removed", "added": [],
                                        "removed": sorted(fs), "type": [],
                                        "unit": [], "other": []}
        else:
            of = {f.get("name", ""): f for f in old_c[cname].get("fields", [])}
            nf = {f.get("name", ""): f for f in new_c[cname].get("fields", [])}
            added = sorted(set(nf) - set(of))
            removed = sorted(set(of) - set(nf))
            tchanged, uchanged, other = [], [], []
            for fname in sorted(set(of) & set(nf)):
                o, n = of[fname], nf[fname]
                if o.get("type") != n.get("type"):
                    tchanged.append({"field": fname, "was": o.get("type"),
                                     "now": n.get("type")})
                if o.get("unit") != n.get("unit"):
                    uchanged.append({"field": fname, "was": o.get("unit"),
                                     "now": n.get("unit")})
                rest = [k for k in set(o) | set(n)
                        if k not in ("type", "unit") and o.get(k) != n.get(k)]
                if rest:
                    other.append({"field": fname, "keys": sorted(rest)})
            if added or removed or tchanged or uchanged or other:
                report["classes"][cname] = {"status": "present",
                                            "added": added, "removed": removed,
                                            "type": tchanged, "unit": uchanged,
                                            "other": other}
    return report


def render_diff(old_name: str, new_name: str, diff: dict) -> str:
    lines = ["# IR diff: %s -> %s" % (old_name, new_name), ""]
    changed = [c for c, d in sorted(diff["classes"].items())
               if d.get("status") != "present" or d["added"] or d["removed"]
               or d["type"] or d["unit"] or d["other"]]
    if not changed:
        return "\n".join(lines + ["No changes.", ""]) + "\n"
    for cname in changed:
        d = diff["classes"][cname]
        if d["status"] != "present":
            lines.append("## %s (%s class)" % (cname, d["status"]))
            for f in d["added"] or d["removed"]:
                lines.append("%s %s" % ("+" if d["status"] == "added" else "-", f))
        else:
            lines.append("## %s" % cname)
            for f in d["added"]:
                lines.append("+ %s" % f)
            for f in d["removed"]:
                lines.append("- %s" % f)
            for c in d["type"]:
                lines.append("~ %s: type %s -> %s" % (c["field"], c["was"], c["now"]))
            for c in d["unit"]:
                lines.append("~ %s: unit %s -> %s" % (c["field"], c["was"], c["now"]))
            for c in d["other"]:
                lines.append("~ %s: %s changed" % (c["field"], ", ".join(c["keys"])))
        lines.append("")
    return "\n".join(lines) + "\n"


def self_test() -> int:
    """QA: major gate, same-major leniency, overrides + stale, golden diff."""
    import tempfile
    failures: list[str] = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        mini_a = {"ir_version": "1.0.0", "classes": [
            {"name": "C_DOTA_Unit", "module": "server", "size": 16, "extra": 1,
             "fields": [
                 {"name": "m_iHealth", "type": "int32_t", "offset": 8,
                  "size": 4, "unit": "Health"},
                 {"name": "m_flGone", "type": "float", "offset": 12,
                  "size": 4, "note": "new-patch key"}]}]}
        mini_b = {"ir_version": "1.2.0", "classes": [
            {"name": "C_DOTA_Unit", "module": "server", "size": 16,
             "fields": [
                 {"name": "m_iHealth", "type": "int32_t", "offset": 8,
                  "size": 4, "unit": "Mana"},
                 {"name": "m_flSpeed", "type": "float", "offset": 12,
                  "size": 4}]}]}
        (d / "a.json").write_text(json.dumps(mini_a), encoding="utf-8")
        (d / "b.json").write_text(json.dumps(mini_b), encoding="utf-8")

        # Unknown major is refused.
        (d / "major.json").write_text(
            json.dumps({"ir_version": "2.0.0", "classes": []}),
            encoding="utf-8")
        try:
            load_ir(d / "major.json")
            major_refused = False
        except IrError:
            major_refused = True
        check(major_refused, "unknown major is refused")

        # Same major with extra keys reads fine.
        try:
            doc_a = load_ir(d / "a.json")
            lenient = doc_a["classes"][0].get("extra") == 1
        except IrError:
            lenient = False
        check(lenient, "same major with extra keys reads")

        # Overrides: one applies, one is stale.
        ovd = d / "ov"
        ovd.mkdir()
        (ovd / "fix.json").write_text(json.dumps({"overrides": [
            {"class": "C_DOTA_Unit", "field": "m_iHealth",
             "patch": {"unit": "Mana"}, "reason": "KV says mana",
             "review_by": "7.39"},
            {"class": "C_DOTA_Unit", "field": "m_flMissing",
             "patch": {"unit": "Distance"}, "reason": "renamed away",
             "review_by": "7.39"}]}), encoding="utf-8")
        doc, rep = apply_overrides(load_ir(d / "a.json"),
                                   load_overrides(ovd))
        check(index_members(doc)[("C_DOTA_Unit", "m_iHealth")]["unit"] == "Mana"
              and index_members(doc)[("C_DOTA_Unit", "m_iHealth")]["source"] == "manual",
              "override patch applies")
        check(len(rep["unused"]) == 1
              and rep["unused"][0]["field"] == "m_flMissing",
              "stale override is reported unused")

        # Override without reason/review is refused.
        (ovd / "bad.json").write_text(json.dumps({"overrides": [
            {"class": "C", "field": "f", "patch": {"unit": "Mana"}}]}),
            encoding="utf-8")
        try:
            apply_overrides(load_ir(d / "a.json"), load_overrides(ovd))
            bad_refused = False
        except IrError:
            bad_refused = True
        check(bad_refused, "override without reason/review is refused")
        (ovd / "bad.json").unlink()

        # Golden member diff.
        got = render_diff("a.json", "b.json",
                          diff_docs(load_ir(d / "a.json"), load_ir(d / "b.json")))
        want = ("# IR diff: a.json -> b.json\n\n## C_DOTA_Unit\n"
                "+ m_flSpeed\n- m_flGone\n"
                "~ m_iHealth: unit Health -> Mana\n\n")
        check(got == want, "golden --diff on two mini IRs")

        # find.
        check(find(load_ir(d / "a.json"), "health") == ["C_DOTA_Unit::m_iHealth"],
              "find matches Class::field")

    # CUE parity: schema.cue #IrMember/#IrUnit stay the single vocabulary.
    cue = (REPO / "tools/codegen-cue/schema.cue").read_text(encoding="utf-8")
    m = re.search(r"#IrMember: \{(.*?)\n\}", cue, re.S)
    cue_fields = set(re.findall(r"^\s*([A-Za-z_]+)\??:", m.group(1), re.M)) \
        if m else set()
    check(set(REQUIRED_MEMBER_KEYS) | set(ENRICHMENT_KEYS) <= cue_fields,
          "CUE #IrMember covers every JSON member key")
    mu = re.search(r"#IrUnit: (.*?)\n", cue)
    cue_units = set(re.findall(r'"([^"]+)"', mu.group(1))) if mu else set()
    check(set(IR_UNITS) == cue_units, "CUE #IrUnit matches IR_UNITS")
    mt = re.search(r"#IrThreadLevel: (.*?)\n", cue)
    cue_levels = set(re.findall(r'"([^"]+)"', mt.group(1))) if mt else set()
    check(set(IR_THREAD_LEVELS) == cue_levels,
          "CUE #IrThreadLevel matches IR_THREAD_LEVELS")

    if failures:
        print("ir self-test FAIL")
        return 1
    print("ok ir self-test")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(prog="ir.py")
    ap.add_argument("cmd", nargs="?", default="check")
    ap.add_argument("a", nargs="?")
    ap.add_argument("b", nargs="?")
    ap.add_argument("--out", default=None)
    ap.add_argument("--overrides-dir", default=None)
    ap.add_argument("--report", default=None)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)

    if args.self_test:
        return self_test()
    try:
        if args.cmd == "check":
            if not args.a:
                print("ir ERROR: need <ir.json>", file=sys.stderr)
                return 2
            doc = load_ir(args.a)
            print("ir: %s ok (%d classes)" % (args.a, len(doc.get("classes", []))))
        elif args.cmd == "find":
            if not args.a or not args.b:
                print("ir ERROR: need <ir.json> <substr>", file=sys.stderr)
                return 2
            for hit in find(load_ir(args.a), args.b):
                print(hit)
        elif args.cmd == "diff":
            if not args.a or not args.b:
                print("ir ERROR: need <old.json> <new.json>", file=sys.stderr)
                return 2
            md = render_diff(args.a, args.b,
                             diff_docs(load_ir(args.a), load_ir(args.b)))
            if args.out:
                Path(args.out).write_text(md, encoding="utf-8")
                print("ir diff: %s" % args.out)
            else:
                print(md, end="")
        elif args.cmd == "apply-overrides":
            if not args.a or not args.overrides_dir:
                print("ir ERROR: need <ir.json> --overrides-dir DIR",
                      file=sys.stderr)
                return 2
            doc, rep = apply_overrides(load_ir(args.a),
                                       load_overrides(args.overrides_dir))
            for u in rep["unused"]:
                print("ir warning: unused override %s::%s (%s: %s)"
                      % (u["class"], u["field"], u["file"], u["reason"]),
                      file=sys.stderr)
            if args.out:
                Path(args.out).write_text(
                    json.dumps(doc, ensure_ascii=False, sort_keys=True,
                               indent=2) + "\n", encoding="utf-8")
                print("ir: patched %s" % args.out)
            if args.report:
                Path(args.report).write_text(
                    json.dumps(rep, ensure_ascii=False, sort_keys=True,
                               indent=2) + "\n", encoding="utf-8")
                print("ir: report %s (%d applied, %d unused)"
                      % (args.report, len(rep["applied"]), len(rep["unused"])))
            if not args.out and not args.report:
                print(json.dumps(rep, ensure_ascii=False, sort_keys=True,
                                 indent=2))
        else:
            print("ir ERROR: unknown command %r" % args.cmd, file=sys.stderr)
            return 2
    except IrError as e:
        print("ir ERROR: %s" % e, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
