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
Report, not a gate: exit 0 even with differences (every real patch changes
the game). Exit 2 on IO/usage errors.

Wiring: `just gameir-diff <old> <new>` writes build/ir-diff.md; patch flow is
`just gameir-export` before/after the game update, then this diff.
"""
from __future__ import annotations

import argparse
import json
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


def render_markdown(old_name: str, new_name: str, old: dict, new: dict, diff: dict) -> str:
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


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("old")
    ap.add_argument("new")
    ap.add_argument("--out", default=None)
    args = ap.parse_args()

    try:
        old = json.loads(Path(args.old).read_text(encoding="utf-8"))
        new = json.loads(Path(args.new).read_text(encoding="utf-8"))
    except OSError as e:
        print("ir-diff ERROR: %s" % e, file=sys.stderr)
        return 2

    old_t = old["tables"] if isinstance(old, dict) and isinstance(old.get("tables"), dict) else old
    new_t = new["tables"] if isinstance(new, dict) and isinstance(new.get("tables"), dict) else new
    diff = diff_tables(old_t if isinstance(old_t, dict) else {}, new_t if isinstance(new_t, dict) else {})
    md = render_markdown(args.old, args.new, old, new, diff)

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
    return 0


if __name__ == "__main__":
    sys.exit(main())
