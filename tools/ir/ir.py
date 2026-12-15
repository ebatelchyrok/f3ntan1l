#!/usr/bin/env python3
"""SAM-169: versioned class-member IR (plan_v3.md D-04, D-26).

One small stdlib-only link: read a member IR document, apply manual
overrides, search it, diff two of them. The IR carries the D-04 member
fields (type, unit, range, thread level, networked, scaling, source);
manual unit/level/range fixes live in ir-overrides/*.json (D-26), never
in generated code. The pipeline applies them at its enrich stage
(`tools/codegen_pipeline.py`, D-26: raw dump -> member IR -> overrides).

One model, two wire encodings (see ir.schema.json next to this file;
CUE #IrMember in tools/codegen-cue/schema.cue is the authoritative
vocabulary, --self-test checks parity Python <-> CUE <-> JSON Schema):
  canonical: {"ir_version": "1.0.0", "classes": [
    {"name": ..., "module": ..., "size": ...,
     "fields": [{"name": ..., "type": ..., "offset": ..., "size": ...,
                 "unit": ..., "range": {"min":..,"max":..}, ...}]}]}
  raw dumper: {"meta": {"format_version": 1, "mode": "live", ...},
    "classes": [{"module":..., "name":..., ...}],
    "fields": [{"module":..., "class_name":..., "name":...,
                "type":..., "offset":..., "size":...}, ...]}
`load_ir` accepts both and normalizes the raw dumper encoding to the
canonical model (`ir from-fenv` materializes it to a file). The version
gate is one: raw `format_version: N` means semver `N.x.y`, so an unknown
major is refused in either encoding; unknown minor/patch and unknown
keys are tolerated (a newer patch may add fields). A `{tables, ...}`
gameIR/api-model document is a different artifact: it is refused with
a pointer to `tools/ir_diff/ir_diff.py` (game tables) instead.

Usage:
  python3 tools/ir/ir.py check <ir.json>
  python3 tools/ir/ir.py find <ir.json> <substr>
  python3 tools/ir/ir.py diff <old.json> <new.json> [--out report.md]
  python3 tools/ir/ir.py from-fenv <fenv-ir.json> [--out members.json]
  python3 tools/ir/ir.py apply-overrides <ir.json> --overrides-dir DIR
      [--out patched.json] [--report report.json]
  python3 tools/ir/ir.py --self-test   # QA: major gate, leniency,
      # overrides + stale warning, golden member diff, schema parity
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


def _is_int(v: object) -> bool:
    return isinstance(v, int) and not isinstance(v, bool)


def _is_num(v: object) -> bool:
    return isinstance(v, (int, float)) and not isinstance(v, bool)


def check_member(member: dict, where: str) -> None:
    for key in REQUIRED_MEMBER_KEYS:
        if key not in member:
            raise IrError("%s: member misses %r" % (where, key))
    for key in ("name", "type"):
        if not isinstance(member[key], str) or not member[key]:
            raise IrError("%s: member %r must be a non-empty string" % (where, key))
    for key in ("offset", "size"):
        if not _is_int(member[key]) or member[key] < 0:
            raise IrError("%s: member %r must be an int >= 0" % (where, key))
    if "unit" in member and member["unit"] not in IR_UNITS:
        raise IrError("%s: bad unit %r" % (where, member["unit"]))
    if "range" in member:
        rng = member["range"]
        if (not isinstance(rng, dict) or not _is_num(rng.get("min"))
                or not _is_num(rng.get("max"))):
            raise IrError("%s: range needs numeric min and max" % where)
        if rng["min"] > rng["max"]:
            raise IrError("%s: range min exceeds max" % where)
    if "networked" in member and not isinstance(member["networked"], bool):
        raise IrError("%s: networked must be a bool" % where)
    if "thread_level" in member and member["thread_level"] not in IR_THREAD_LEVELS:
        raise IrError("%s: bad thread_level %r" % (where, member["thread_level"]))
    if "snapshot_column" in member and not isinstance(member["snapshot_column"], bool):
        raise IrError("%s: snapshot_column must be a bool" % where)
    if "confidence" in member and (
            not _is_num(member["confidence"])
            or not 0 <= member["confidence"] <= 1):
        raise IrError("%s: confidence must be a number in [0, 1]" % where)
    if "source" in member and member["source"] not in IR_SOURCES:
        raise IrError("%s: bad source %r" % (where, member["source"]))
    if "scaling" in member:
        sc = member["scaling"]
        if not isinstance(sc, dict):
            raise IrError("%s: scaling must be an object" % where)
        for key in ("stacks", "aghanim"):
            if key in sc and not isinstance(sc[key], bool):
                raise IrError("%s: scaling.%s must be a bool" % (where, key))


def check_classes(doc: dict, where: object) -> None:
    """Validate the canonical classes[].fields[] model (no tracebacks)."""
    classes = doc.get("classes", [])
    if not isinstance(classes, list):
        raise IrError("%s: classes must be a list" % where)
    for cls in classes:
        if not isinstance(cls, dict):
            raise IrError("%s: class must be an object" % where)
        fields = cls.get("fields", [])
        if not isinstance(fields, list):
            raise IrError("%s: %s fields must be a list"
                          % (where, cls.get("name", "?")))
        for f in fields:
            if not isinstance(f, dict):
                raise IrError("%s: %s field must be an object"
                              % (where, cls.get("name", "?")))
            check_member(f, "%s::%s" % (cls.get("name", "?"), f.get("name", "?")))


def normalize_fenv(doc: dict, where: object) -> dict:
    """Raw dumper encoding -> canonical model (same gate, same checks).

    `meta.format_version: N` means semver `N.x.y`; a static probe dump
    (mode != live) carries no schema and is refused like in codegen-rs.
    Flat `fields[]` rows regroup under their `class_name`; per-class
    meta (module/parent/size) is reattached from `classes[]`.
    """
    meta = doc.get("meta")
    if not isinstance(meta, dict):
        raise IrError("%s: fenv doc needs a meta object" % where)
    fv = meta.get("format_version")
    if not _is_int(fv):
        raise IrError("%s: meta.format_version must be an int" % where)
    if fv != SUPPORTED_MAJOR:
        raise IrError("%s: format_version major %d unsupported (want %d)"
                      % (where, fv, SUPPORTED_MAJOR))
    if meta.get("mode", "live") != "live":
        raise IrError("%s: fenv mode is %r; need a live dump (a static "
                      "probe has no schema)" % (where, meta.get("mode")))
    raw_classes = doc.get("classes", [])
    if not isinstance(raw_classes, list):
        raise IrError("%s: classes must be a list" % where)
    info: dict[str, dict] = {}
    for c in raw_classes:
        if not isinstance(c, dict):
            raise IrError("%s: class must be an object" % where)
        if c.get("name"):
            info[c["name"]] = c
    raw_fields = doc.get("fields", [])
    if not isinstance(raw_fields, list):
        raise IrError("%s: fields must be a list" % where)
    grouped: dict[str, list] = {}
    order: list[str] = []
    for f in raw_fields:
        if not isinstance(f, dict):
            raise IrError("%s: field must be an object" % where)
        for key in REQUIRED_MEMBER_KEYS:
            if key not in f:
                raise IrError("%s: field misses %r" % (where, key))
        cn = f.get("class_name", "")
        if not isinstance(cn, str) or not cn:
            raise IrError("%s: field needs a class_name" % where)
        row = {k: f[k] for k in REQUIRED_MEMBER_KEYS}
        for k in ENRICHMENT_KEYS:
            if k in f:
                row[k] = f[k]
        grouped.setdefault(cn, []).append(row)
        if cn not in order:
            order.append(cn)
    classes = []
    for cn in order:
        c = dict(info.get(cn, {}))
        c["name"] = cn
        c["fields"] = grouped[cn]
        classes.append({k: c[k] for k in c
                        if k in ("name", "module", "parent", "size", "fields")})
    return {"ir_version": "%d.0.0" % SUPPORTED_MAJOR, "classes": classes}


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
    if "ir_version" in doc:
        if not isinstance(doc.get("ir_version"), str):
            raise IrError("%s: bad ir_version %r (want MAJOR.MINOR.PATCH)"
                          % (path, doc.get("ir_version")))
        major, _, _ = parse_version(doc["ir_version"])
        if major != SUPPORTED_MAJOR:
            raise IrError("%s: ir_version major %d unsupported (want %d)"
                          % (path, major, SUPPORTED_MAJOR))
        check_classes(doc, path)
        return doc
    if "meta" in doc:
        doc = normalize_fenv(doc, path)
        check_classes(doc, path)
        return doc
    if "tables" in doc:
        raise IrError("%s: this is a gameIR/api-model document ({tables}), "
                      "not member IR: diff it with "
                      "python3 tools/ir_diff/ir_diff.py" % path)
    raise IrError("%s: bad ir_version %r (want MAJOR.MINOR.PATCH) "
                  "or meta.format_version" % (path, doc.get("ir_version", "")))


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
    # Values carry the same vocabulary as the member itself: a typo'd
    # patch (unit "Banana", range without max) must fail closed here,
    # never silently ship a patched doc that check_member rejects.
    probe = {"name": e["field"], "type": "patched", "offset": 0, "size": 1}
    probe.update(e["patch"])
    try:
        check_member(probe, where)
    except IrError as err:
        raise IrError("%s: bad patch value: %s" % (where, err))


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
        if all(members[key].get(k) == v for k, v in e["patch"].items()):
            # D-26 stale: enrichment already yields the same result, so
            # the manual fix is obsolete even though the field exists.
            unused.append({"class": e["class"], "field": e["field"],
                           "reason": "stale: " + e["reason"],
                           "file": e["_file"]})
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

        # Raw dumper encoding: a real fenv-ir.json shape is accepted and
        # normalized (one model, one gate), not refused as bad ir_version.
        fenv = {"meta": {"format_version": 1, "mode": "live",
                         "build_id": "9", "schema_hash": "aa"},
                "classes": [{"module": "server", "name": "C_DOTA_Unit",
                             "parent": "", "size": 16}],
                "fields": [
                    {"module": "server", "class_name": "C_DOTA_Unit",
                     "name": "m_iHealth", "type": "int32_t", "offset": 8,
                     "size": 4, "metadata": ["MNetworkEnable"]},
                    {"module": "server", "class_name": "C_DOTA_Unit",
                     "name": "m_flMana", "type": "float", "offset": 12,
                     "size": 4, "metadata": []}]}
        (d / "fenv.json").write_text(json.dumps(fenv), encoding="utf-8")
        try:
            fdoc = load_ir(d / "fenv.json")
            fenv_ok = (fdoc["ir_version"] == "1.0.0"
                       and index_members(fdoc)[("C_DOTA_Unit", "m_iHealth")]["offset"] == 8
                       and fdoc["classes"][0]["module"] == "server"
                       and find(fdoc, "mana") == ["C_DOTA_Unit::m_flMana"])
        except IrError:
            fenv_ok = False
        check(fenv_ok, "raw fenv encoding loads as member IR")

        # Raw encoding honors the same gate: bad major, static probe,
        # and missing version are refused, never silently read.
        for tag, bad in (
                ("major", {"meta": {"format_version": 2, "mode": "live"},
                           "classes": [], "fields": []}),
                ("static", {"meta": {"format_version": 1, "mode": "static"},
                            "classes": [{"name": "A"}], "fields": []}),
                ("nover", {"meta": {"mode": "live"},
                           "classes": [], "fields": []})):
            (d / ("fenv-%s.json" % tag)).write_text(json.dumps(bad),
                                                    encoding="utf-8")
            try:
                load_ir(d / ("fenv-%s.json" % tag))
                refused = False
            except IrError:
                refused = True
            check(refused, "raw fenv with %s is refused" % tag)

        # A {tables, ...} gameIR/api-model document is a different
        # artifact: clean IrError pointing at ir_diff, no traceback.
        (d / "tables.json").write_text(
            json.dumps({"version": 1, "tables": {"abilities": {}}}),
            encoding="utf-8")
        try:
            load_ir(d / "tables.json")
            tables_refused = False
        except IrError as err:
            tables_refused = "ir_diff" in str(err)
        check(tables_refused, "tables document refused (points at ir_diff)")

        # Malformed shapes fail closed with IrError, never a traceback.
        for tag, bad in (
                ("fields-str", {"ir_version": "1.0.0",
                                "classes": [{"name": "C", "fields": {}}]}),
                ("field-str", {"ir_version": "1.0.0",
                               "classes": [{"name": "C",
                                            "fields": ["m_iHealth"]}]}),
                ("neg-off", {"ir_version": "1.0.0",
                             "classes": [{"name": "C", "fields": [
                                 {"name": "f", "type": "t",
                                  "offset": -1, "size": 4}]}]}),
                ("range-min", {"ir_version": "1.0.0",
                               "classes": [{"name": "C", "fields": [
                                   {"name": "f", "type": "t", "offset": 0,
                                    "size": 4, "range": {"min": 1}}]}]}),
                ("conf", {"ir_version": "1.0.0",
                          "classes": [{"name": "C", "fields": [
                              {"name": "f", "type": "t", "offset": 0,
                               "size": 4, "confidence": 1.5}]}]})):
            (d / ("bad-%s.json" % tag)).write_text(json.dumps(bad),
                                                   encoding="utf-8")
            try:
                load_ir(d / ("bad-%s.json" % tag))
                bad_refused = False
            except IrError:
                bad_refused = True
            except Exception:
                bad_refused = False
            check(bad_refused, "malformed member %s is an IrError" % tag)

        # Override values use the member vocabulary: a typo'd value
        # fails closed instead of shipping an invalid patched doc.
        ovd2 = d / "ov2"
        ovd2.mkdir()
        for tag, patch in (
                ("unit", {"unit": "Banana"}),
                ("range", {"range": {"min": 0}}),
                ("conf", {"confidence": 2})):
            (ovd2 / ("%s.json" % tag)).write_text(json.dumps({"overrides": [
                {"class": "C_DOTA_Unit", "field": "m_iHealth", "patch": patch,
                 "reason": "typo", "review_by": "7.39"}]}), encoding="utf-8")
            try:
                apply_overrides(load_ir(d / "a.json"),
                                load_overrides(ovd2))
                val_refused = False
            except IrError:
                val_refused = True
            check(val_refused, "override with bad %s value is refused" % tag)
            (ovd2 / ("%s.json" % tag)).unlink()

        # D-26 stale: a patch enrichment already yields is unused.
        (ovd2 / "stale.json").write_text(json.dumps({"overrides": [
            {"class": "C_DOTA_Unit", "field": "m_iHealth",
             "patch": {"unit": "Health"}, "reason": "already enriched",
             "review_by": "7.39"}]}), encoding="utf-8")
        _, rep2 = apply_overrides(load_ir(d / "a.json"),
                                  load_overrides(ovd2))
        check(len(rep2["applied"]) == 0 and len(rep2["unused"]) == 1
              and rep2["unused"][0]["field"] == "m_iHealth",
              "already-equal patch is unused (stale)")

    # JSON Schema parity: both schema files speak the same vocabulary
    # as this reader (Python <-> CUE <-> JSON Schema, no duplicates).
    try:
        schemadef = json.loads(
            (REPO / "tools/ir/ir.schema.json").read_text(encoding="utf-8"))
        ovdef = json.loads((REPO / "tools/ir/ir-overrides.schema.json")
                           .read_text(encoding="utf-8"))
        memberdef = schemadef["$defs"]["member"]
        ovitem = ovdef["properties"]["overrides"]["items"]
        patchdef = ovitem["properties"]["patch"]["properties"]
    except (ValueError, KeyError, TypeError) as e:
        check(False, "schema files parse with the expected layout (%s)" % e)
        memberdef = ovitem = patchdef = None
    if memberdef is not None:
        check(set(memberdef["required"]) == set(REQUIRED_MEMBER_KEYS),
              "ir.schema.json member requires base keys")
        check(set(memberdef["properties"]["unit"]["enum"]) == set(IR_UNITS),
              "ir.schema.json unit matches IR_UNITS")
        check(set(memberdef["properties"]["thread_level"]["enum"])
              == set(IR_THREAD_LEVELS),
              "ir.schema.json thread_level matches IR_THREAD_LEVELS")
        check(set(memberdef["properties"]["source"]["enum"]) == set(IR_SOURCES),
              "ir.schema.json source matches IR_SOURCES")
        check(set(memberdef["properties"]["range"]["required"])
              == {"min", "max"},
              "ir.schema.json range needs min+max")
    if ovitem is not None and patchdef is not None:
        check(set(ovitem["required"])
              == {"class", "field", "patch", "reason", "review_by"},
              "overrides schema requires class/field/patch/reason/review_by")
        check(set(patchdef) == set(ENRICHMENT_KEYS),
              "overrides patch keys are exactly the enrichment keys")
        check(set(patchdef["unit"]["enum"]) == set(IR_UNITS),
              "overrides schema unit matches IR_UNITS")
        check(set(patchdef["thread_level"]["enum"]) == set(IR_THREAD_LEVELS),
              "overrides schema thread_level matches IR_THREAD_LEVELS")
        check(set(patchdef["source"]["enum"]) == set(IR_SOURCES),
              "overrides schema source matches IR_SOURCES")
        check(set(patchdef["range"]["required"]) == {"min", "max"},
              "overrides schema range needs min+max")
        check(set(patchdef["scaling"]["properties"]) == {"stacks", "aghanim"},
              "overrides schema scaling matches the member shape")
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
    mo = re.search(r"#IrOverride: \{(.*?)\n\}", cue, re.S)
    ms = re.search(r"source\?:\s*(.*?)\n", mo.group(1)) if mo else None
    cue_ovr_src = set(re.findall(r'"([^"]+)"', ms.group(1))) if ms else set()
    check(cue_ovr_src == set(IR_SOURCES),
          "CUE #IrOverride patch source matches IR_SOURCES")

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
        elif args.cmd == "from-fenv":
            if not args.a:
                print("ir ERROR: need <fenv-ir.json> [--out members.json]",
                      file=sys.stderr)
                return 2
            doc = load_ir(args.a)
            if args.out:
                Path(args.out).write_text(
                    json.dumps(doc, ensure_ascii=False, sort_keys=True,
                               indent=2) + "\n", encoding="utf-8")
                print("ir: wrote %s" % args.out)
            elif args.report:
                Path(args.report).write_text(
                    json.dumps(doc, ensure_ascii=False, sort_keys=True,
                               indent=2) + "\n", encoding="utf-8")
                print("ir: wrote %s" % args.report)
            else:
                print(json.dumps(doc, ensure_ascii=False, sort_keys=True,
                                 indent=2))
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
