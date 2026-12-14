#!/usr/bin/env python3
"""SAM-95 ir-diff: GameIR snapshot comparison between game patches.

Compares two `cue export -e gameIR` JSON snapshots (old patch vs new patch)
and reports added/removed/changed entities and fields per table. Entity keys
follow docs/sdk_native_api_design.md SS3.4: (ability,special,level),
(proto,msg,field_no), (event,key) — generalized: dict tables key by entry
name, list tables by their name-like field. Change classes: added / removed /
changed; offset-only leaf changes are reported as information only.

Usage:
  python3 tools/ir_diff/ir_diff.py <old.json> <new.json> [--out build/ir-diff.md]
  python3 tools/ir_diff/ir_diff.py <old.json> <new.json> --changes-out
      docs/api/CHANGES-<build>.md --renames-out docs/api/renames-<build>.json
      [--build N] [--old-build M]
  python3 tools/ir_diff/ir_diff.py --self-test   # rename + CHANGES QA
Report, not a gate: exit 0 even with differences (every real patch changes
the game). Exit 2 on IO/usage errors.

SAM-142/K13: rename detection + CHANGES-<build>.md + rename map. A removed
key and an added key with the same value fingerprint (same leaves ignoring
the entity key and offset-only leaves) is a RENAME, not add+remove: the old
name stays one patch as a [[deprecated("переименовано в …")]] alias, and the
rename map (JSON, same fingerprint) is the fix-api (K12) codemod input.

Wiring: `just gameir-diff <old> <new>` writes build/ir-diff.md; patch flow is
`just gameir-export` before/after the game update, then this diff.
`just gameir-changes <old> <new>` adds the CHANGES + renames pair.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

KEY_FIELDS = ("name", "id", "key", "cls", "enumIdent", "topic", "msg", "class")
MAX_FIELDS_PER_ENTITY = 30
MAX_VALUE_LEN = 120
OFFSET_HINTS = ("offset", "Offset", "rva", "RVA", "address", "Address")


def short(v) -> str:
    s = json.dumps(v, ensure_ascii=False)
    return s if len(s) <= MAX_VALUE_LEN else s[:MAX_VALUE_LEN] + "..."


def flatten(v, prefix: str = "") -> dict[str, object]:
    """Nested JSON value -> {leaf path: scalar} with /-separated paths."""
    if isinstance(v, dict):
        out: dict[str, object] = {}
        for k in sorted(v):
            out.update(flatten(v[k], "%s/%s" % (prefix, k)))
        return out
    if isinstance(v, (list, tuple)):
        out = {}
        for i, e in enumerate(v):
            out.update(flatten(e, "%s/%d" % (prefix, i)))
        return out
    return {prefix: v}


def entities(table) -> tuple[dict[str, object], str]:
    """Table value -> ({entity key: entity value}, key-source note)."""
    if isinstance(table, dict):
        return dict(table), "key"
    if isinstance(table, list):
        if table and isinstance(table[0], dict):
            for field in KEY_FIELDS:
                if any(field in e for e in table):
                    ents: dict[str, object] = {}
                    for i, e in enumerate(table):
                        k = str(e.get(field, "#%d" % i))
                        if k in ents:
                            k = "%s#%d" % (k, i)
                        ents[k] = e
                    return ents, field
        return {"#%d" % i: e for i, e in enumerate(table)}, "index"
    return {"": table}, "scalar"


def diff_tables(old: dict, new: dict) -> dict:
    report: dict = {"tables": {}}
    for t in sorted(set(old) | set(new)):
        if t not in old:
            ents, _ = entities(new[t])
            report["tables"][t] = {"status": "added", "added": sorted(ents), "removed": [], "changed": {}}
        elif t not in new:
            ents, _ = entities(old[t])
            report["tables"][t] = {"status": "removed", "added": [], "removed": sorted(ents), "changed": {}}
        else:
            report["tables"][t] = diff_entities(*entities(old[t]), *entities(new[t]))
            report["tables"][t]["status"] = "present"
    return report


def diff_entities(old_e: dict, old_how: str, new_e: dict, new_how: str) -> dict:
    added = sorted(set(new_e) - set(old_e))
    removed = sorted(set(old_e) - set(new_e))
    changed: dict[str, dict] = {}
    for k in sorted(set(old_e) & set(new_e)):
        fo, fn = flatten(old_e[k]), flatten(new_e[k])
        leaf_add = sorted(set(fn) - set(fo))
        leaf_del = sorted(set(fo) - set(fn))
        leaf_chg = sorted(p for p in set(fo) & set(fn) if fo[p] != fn[p])
        if leaf_add or leaf_del or leaf_chg:
            off = [p for p in leaf_chg if p.split("/")[-1].startswith(OFFSET_HINTS)]
            chg = [p for p in leaf_chg if p not in off]
            changed[k] = {"added": {p: fn[p] for p in leaf_add},
                          "removed": {p: fo[p] for p in leaf_del},
                          "changed": chg, "offset_only": off,
                          "old": {p: fo[p] for p in leaf_chg},
                          "new": {p: fn[p] for p in leaf_chg}}
    return {"added": added, "removed": removed, "changed": changed,
            "key_by": old_how if old_how == new_how else "%s->%s" % (old_how, new_how)}


def fingerprint(value, key_field: str | None) -> str:
    """Identity of an entity ignoring its own key and offset-only leaves."""
    flat = flatten(value)
    items = []
    for path, leaf in flat.items():
        if key_field and (path == "/" + key_field or path.startswith("/" + key_field + "/")):
            continue
        if path.split("/")[-1].startswith(OFFSET_HINTS):
            continue
        items.append((path, leaf))
    items.sort(key=lambda kv: kv[0])
    return json.dumps(items, ensure_ascii=False)


def match_renames(old_t: dict, new_t: dict, diff: dict) -> list[dict]:
    """Pair removed<->added keys with equal fingerprints; 1:1, deterministic.

    Greedy over sorted keys; an added/removed key claimed by an earlier pair
    stays claimed (ambiguous twins keep the second twin listed as added).
    Dict tables fingerprint the value; list tables drop the entity-key field.
    """
    renames = []
    for t in sorted(diff["tables"]):
        d = diff["tables"][t]
        if d["status"] != "present" or "->" in d.get("key_by", ""):
            continue
        if not d["added"] or not d["removed"]:
            continue
        key_field = None if d["key_by"] == "key" else d["key_by"]
        old_e, _ = entities(old_t[t])
        new_e, _ = entities(new_t[t])
        by_fp: dict[str, list[str]] = {}
        for k in d["added"]:
            by_fp.setdefault(fingerprint(new_e[k], key_field), []).append(k)
        for k in sorted(by_fp):
            by_fp[k].sort()
        taken: set[str] = set()
        for r in sorted(d["removed"]):
            fp = fingerprint(old_e[r], key_field)
            cands = [a for a in by_fp.get(fp, []) if a not in taken]
            if not cands:
                continue
            a = cands[0]
            taken.add(a)
            d["added"].remove(a)
            d["removed"].remove(r)
            renames.append({"table": t, "old": r, "new": a, "fingerprint": fp})
    renames.sort(key=lambda e: (e["table"], e["old"]))
    return renames


def to_pascal(key: str) -> str:
    return "".join(p[:1].upper() + p[1:] for p in re.split(r"[^0-9A-Za-z]+", key) if p)


ENUM_BY_TABLE = {"special": "SpecialKey", "abilities": "AbilityId",
                 "items": "ItemId", "buffs": "BuffId", "heroes": "HeroId"}


def alias_cpp(table: str, old: str, new: str) -> str:
    """One-patch deprecated alias text for a rename (generator/CUE pin input)."""
    enum = next((e for need, e in ENUM_BY_TABLE.items() if need in table), None)
    old_id, new_id = to_pascal(old), to_pascal(new)
    if enum is None:
        return ("// [[deprecated(\"переименовано в %s\")]] %s — ручной пин "
                "(таблица %s)" % (new, old, table))
    return ("[[deprecated(\"переименовано в %s\")]] "
            "static constexpr %s %s = %s::%s; // game key %s"
            % (new_id, enum, old_id, enum, new_id, old))


def spec_type_changes(diff: dict, old_t: dict, new_t: dict) -> list[str]:
    """Plugin-author lines for changed special types (Float -> Distance...)."""
    out = []
    for t in sorted(diff["tables"]):
        d = diff["tables"][t]
        if d["status"] != "present" or ("special" not in t and "kind" not in t):
            continue
        for e in sorted(d["changed"]):
            chg = d["changed"][e]
            for p in sorted(chg["changed"]):
                leaf = p.split("/")[-1]
                if leaf not in ("kind", "rtype", "type"):
                    continue
                out.append("`%s` (%s): было %s, стало %s" % (e, leaf, chg["old"][p], chg["new"][p]))
    out.sort()
    return out


def render_changes(old_build: str, new_build: str, diff: dict,
                   renames: list[dict], type_changes: list[str]) -> str:
    """docs/api/CHANGES-<build>.md in plugin-author language; deterministic."""
    lines = ["# CHANGES — Dota build %s (было %s)" % (new_build, old_build), "",
             "Что изменилось в API для авторов плагинов. Старые имена живут "
             "один патч как `[[deprecated(\"переименовано в …\")]]` алиасы, "
             "затем удаляются.", ""]
    lines.append("## Переименования (%d)" % len(renames))
    lines.append("")
    if not renames:
        lines.append("- none")
    for r in renames:
        lines.append("- `%s` → `%s` (таблица %s)." % (r["old"], r["new"], r["table"]))
        lines.append("  Алиас на один патч: %s" % alias_cpp(r["table"], r["old"], r["new"]))
    lines.append("")
    for t in sorted(diff["tables"]):
        d = diff["tables"][t]
        if d["status"] != "present":
            continue
        if not d["added"] and not d["removed"]:
            continue
        lines.append("## %s: +%d -%d" % (t, len(d["added"]), len(d["removed"])))
        lines.append("")
        for e in d["added"]:
            lines.append("+ %s" % e)
        for e in d["removed"]:
            lines.append("- %s" % e)
        lines.append("")
    lines.append("## Изменённые типы спешлов (%d)" % len(type_changes))
    lines.append("")
    if not type_changes:
        lines.append("- none")
    for c in type_changes:
        lines.append("- %s" % c)
    lines.append("")
    lines.append("Карта переименований для codemod fix-api (К12): "
                 "renames-%s.json рядом с этим файлом." % new_build)
    return "\n".join(lines) + "\n"


def render_markdown(old_name: str, new_name: str, old: dict, new: dict, diff: dict,
                    renames: list[dict] = ()) -> str:
    ov = old.get("version", "?") if isinstance(old, dict) else "?"
    nv = new.get("version", "?") if isinstance(new, dict) else "?"
    lines = ["# GameIR diff: %s -> %s" % (old_name, new_name),
             "", "gameIR version: %s -> %s" % (ov, nv), "",
             "| table | added | removed | changed |",
             "|---|---|---|---|"]
    total = [0, 0, 0]
    for t in sorted(diff["tables"]):
        d = diff["tables"][t]
        if d["status"] != "present":
            n = len(d["added"] or d["removed"])
            row = (t, n if d["status"] == "added" else 0, n if d["status"] == "removed" else 0, 0)
            lines.append("| %s | %s (table %s) | | |" % (t, n, d["status"]))
            total[0 if d["status"] == "added" else 1] += n
            continue
        a, r, c = len(d["added"]), len(d["removed"]), len(d["changed"])
        total[0] += a
        total[1] += r
        total[2] += c
        lines.append("| %s | %d | %d | %d |" % (t, a, r, c))
    lines += ["", "Total: %d added, %d removed, %d changed entities." % tuple(total), ""]
    if renames:
        lines += ["Renamed (same values, new key): %d." % len(renames)]
        for r in renames:
            lines += ["~ %s -> %s (%s)" % (r["old"], r["new"], r["table"])]
        lines += [""]
    for t in sorted(diff["tables"]):
        d = diff["tables"][t]
        if d["status"] != "present":
            lines += ["## %s (table %s)" % (t, d["status"]),
                      *((("  - " + e) for e in (d["added"] or d["removed"]))), ""]
            continue
        if not d["added"] and not d["removed"] and not d["changed"]:
            continue
        lines.append("## %s" % t)
        for e in d["added"]:
            lines.append("+ %s" % e)
        for e in d["removed"]:
            lines.append("- %s" % e)
        for e in sorted(d["changed"]):
            c = d["changed"][e]
            lines.append("~ %s" % e)
            shown = 0
            for p in sorted(c["added"])[:MAX_FIELDS_PER_ENTITY]:
                lines.append("    + %s = %s" % (p, short(c["added"][p])))
            shown += min(len(c["added"]), MAX_FIELDS_PER_ENTITY)
            for p in sorted(c["removed"])[:MAX_FIELDS_PER_ENTITY]:
                lines.append("    - %s (was %s)" % (p, short(c["removed"][p])))
            shown += min(len(c["removed"]), MAX_FIELDS_PER_ENTITY)
            for p in c["changed"][:MAX_FIELDS_PER_ENTITY]:
                lines.append("    ~ %s: %s -> %s" % (p or "(value)", short(c["old"][p]), short(c["new"][p])))
            shown += min(len(c["changed"]), MAX_FIELDS_PER_ENTITY)
            for p in c["offset_only"][:MAX_FIELDS_PER_ENTITY]:
                lines.append("    ~ %s (offset-only, informational): %s -> %s" % (p or "(value)", short(c["old"][p]), short(c["new"][p])))
            shown += min(len(c["offset_only"]), MAX_FIELDS_PER_ENTITY)
            n_more = (len(c["added"]) + len(c["removed"]) + len(c["changed"]) + len(c["offset_only"]) - shown)
            if n_more > 0:
                lines.append("    ... and %d more field changes" % n_more)
        lines.append("")
    if total == [0, 0, 0] and all(d["status"] == "present" for d in diff["tables"].values()):
        lines.append("No changes.")
    return "\n".join(lines) + "\n"


def read_build_pin() -> str:
    try:
        return (Path(__file__).resolve().parents[2] / "source2-dump" / "EXPECTED_REVISION"
                ).read_text(encoding="utf-8").strip()
    except OSError:
        return "unknown"


def self_test() -> int:
    """QA: renamed key -> CHANGES rename + deprecated alias + renames map."""
    import tempfile
    failures = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    old = {"version": 2, "tables": {
        "specialKindTables": {
            "blink_range": {"kind": "Distance", "source": "kv", "offset": 8},
            "damage": {"kind": "Float", "source": "heuristic"}},
        "abilities": {"lion_impale": {"damage": [80, 140], "offset": 4}}}}
    new = {"version": 2, "tables": {
        "specialKindTables": {
            "blink_distance": {"kind": "Distance", "source": "kv", "offset": 16},
            "damage": {"kind": "Damage", "source": "kv"}},
        "abilities": {
            "lion_impale": {"damage": [80, 140], "offset": 4},
            "lion_foo": {"damage": [10], "offset": 4}}}}
    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        (d / "old.json").write_text(json.dumps(old), encoding="utf-8")
        (d / "new.json").write_text(json.dumps(new), encoding="utf-8")
        argv = sys.argv
        try:
            sys.argv = ["ir_diff.py", str(d / "old.json"), str(d / "new.json"),
                        "--out", str(d / "ir-diff.md"),
                        "--changes-out", str(d / "CHANGES-2.md"),
                        "--renames-out", str(d / "renames-2.json"),
                        "--build", "2", "--old-build", "1"]
            check(main() == 0, "diff run exits 0")
        finally:
            sys.argv = argv
        changes = (d / "CHANGES-2.md").read_text(encoding="utf-8")
        check("`blink_range` → `blink_distance`" in changes, "CHANGES names the rename")
        check("переименовано в" in changes and "[[deprecated(" in changes,
              "CHANGES carries the deprecated alias")
        check("было Float, стало Damage" in changes, "CHANGES phrases the type change")
        check("lion_foo" in changes, "CHANGES lists the new entity")
        renmap = json.loads((d / "renames-2.json").read_text(encoding="utf-8"))
        check(len(renmap["renames"]) == 1 and renmap["renames"][0]["old"] == "blink_range"
              and renmap["renames"][0]["new"] == "blink_distance",
              "renames map pairs the keys: %s" % renmap["renames"])
        check(renmap["renames"][0]["alias_cpp"].startswith("[[deprecated("),
              "renames map carries the alias for fix-api")
        md = (d / "ir-diff.md").read_text(encoding="utf-8")
        check("blink_range -> blink_distance" in md, "ir-diff.md lists the rename")
    if failures:
        print("ir-diff self-test FAIL")
        return 1
    print("ok ir-diff self-test")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("old", nargs="?")
    ap.add_argument("new", nargs="?")
    ap.add_argument("--out", default=None)
    ap.add_argument("--changes-out", default=None)
    ap.add_argument("--renames-out", default=None)
    ap.add_argument("--build", default=None)
    ap.add_argument("--old-build", default=None)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.self_test:
        return self_test()
    if not args.old or not args.new:
        print("ir-diff ERROR: need <old.json> <new.json>", file=sys.stderr)
        return 2

    try:
        old = json.loads(Path(args.old).read_text(encoding="utf-8"))
        new = json.loads(Path(args.new).read_text(encoding="utf-8"))
    except OSError as e:
        print("ir-diff ERROR: %s" % e, file=sys.stderr)
        return 2

    old_t = old["tables"] if isinstance(old, dict) and isinstance(old.get("tables"), dict) else old
    new_t = new["tables"] if isinstance(new, dict) and isinstance(new.get("tables"), dict) else new
    if not isinstance(old_t, dict):
        old_t = {}
    if not isinstance(new_t, dict):
        new_t = {}
    diff = diff_tables(old_t, new_t)
    renames = match_renames(old_t, new_t, diff)
    md = render_markdown(args.old, args.new, old, new, diff, renames)

    totals = [(t, len(d["added"]), len(d["removed"]), len(d["changed"]))
              for t, d in sorted(diff["tables"].items()) if d["status"] == "present"]
    changed_tables = [t[0] for t in totals if t[1:] != (0, 0, 0)]
    added_tables = [t for t, d in diff["tables"].items() if d["status"] == "added"]
    removed_tables = [t for t, d in diff["tables"].items() if d["status"] == "removed"]
    na = sum(t[1] for t in totals) + sum(len(diff["tables"][t]["added"]) for t in added_tables)
    nr = sum(t[2] for t in totals) + sum(len(diff["tables"][t]["removed"]) for t in removed_tables)
    nc = sum(t[3] for t in totals)
    print("ir-diff: %d added, %d removed, %d changed entities (%s)" %
          (na, nr, nc, ", ".join(changed_tables + added_tables + removed_tables) or "identical"))

    if args.out:
        Path(args.out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.out).write_text(md, encoding="utf-8")
        print("ir-diff report: %s" % args.out)
    else:
        print(md)

    if args.changes_out or args.renames_out:
        new_build = args.build or read_build_pin()
        old_build = args.old_build or "prev"
        type_changes = spec_type_changes(diff, old_t, new_t)
        if args.changes_out:
            Path(args.changes_out).parent.mkdir(parents=True, exist_ok=True)
            Path(args.changes_out).write_text(
                render_changes(old_build, new_build, diff, renames, type_changes),
                encoding="utf-8")
            print("ir-diff CHANGES: %s" % args.changes_out)
        if args.renames_out:
            Path(args.renames_out).parent.mkdir(parents=True, exist_ok=True)
            renmap = {"build": new_build, "old_build": old_build, "renames": [
                {"table": r["table"], "old": r["old"], "new": r["new"],
                 "fingerprint": r["fingerprint"],
                 "alias_cpp": alias_cpp(r["table"], r["old"], r["new"])}
                for r in renames]}
            Path(args.renames_out).write_text(
                json.dumps(renmap, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
            print("ir-diff renames: %s" % args.renames_out)
    if renames:
        print("ir-diff: %d renamed (deprecated alias, one patch)" % len(renames))
    return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
