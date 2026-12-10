#!/usr/bin/env python3
"""SAM-133: field-name collision table over the schema IR.

Mirrors how tools/codegen-rs aggregates FIELD/FIELD_PTR/FIELD_BLOB/FIELD_ARRAY
entries into one shared `schema::FieldId` registry keyed by bare field name
(FNV-1a of the name only, no class): for every field name it builds the set
of (class, type-kind) pairs seen in the dump and reports names declared with
more than one type.

Roots scanned mirror the generator inputs (`render_schema_fields` in
tools/codegen-rs/src/schema.rs): the committed third_party/internal-sdk plus
an optional game dump dir (--dump-dir <dir>, its `internal-sdk` subdir when
present).

Usage:
  python3 tools/codegen-rs/field_collisions.py [--dump-dir DIR] [--check]

  default mode prints the QA report (counts + per-name table).
  --check compares the colliding-name set against the checked-in baseline
  (tools/codegen-rs/field_collisions.baseline.txt) and fails non-zero with
  the added/removed lists when the game update changes collisions.

Stdlib only, no network, no build.
"""

import os
import re
import sys

REPO = os.path.dirname(
    os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BASELINE = os.path.join(REPO, "tools", "codegen-rs",
                         "field_collisions.baseline.txt")

FIELD_RE = re.compile(
    r"\bFIELD(?P<kind>_PTR|_BLOB|_ARRAY)?"
    r"\s*\(\s*(?P<name>[A-Za-z_][A-Za-z0-9_]*)"
    r"\s*(?:,\s*(?P<args>[^)]*))?\)"
)
STRUCT_RE = re.compile(r"^\s*struct\s+(?P<cls>[A-Za-z_][A-Za-z0-9_:]*)\b")


def scan_roots(roots):
    """Return {field_name: {(class, type_key)}}. type_key mirrors the
    generator's per-name candidate key: raw scalar type, blob byte size,
    or array signature."""
    occ = {}
    files = 0
    for root in roots:
        if not os.path.isdir(root):
            continue
        for dirpath, _, filenames in os.walk(root):
            for fn in filenames:
                if not fn.endswith(".hpp"):
                    continue
                path = os.path.join(dirpath, fn)
                try:
                    with open(path, encoding="utf-8", errors="ignore") as f:
                        text = f.read()
                except OSError:
                    continue
                files += 1
                cur = os.path.splitext(fn)[0]
                for line in text.splitlines():
                    m = STRUCT_RE.match(line)
                    if m:
                        cur = m.group("cls")
                        continue
                    for fm in FIELD_RE.finditer(line):
                        kind = fm.group("kind") or ""
                        name = fm.group("name")
                        args = re.sub(r"\s+", " ",
                                      (fm.group("args") or "").strip())
                        if kind == "_BLOB":
                            tkey = "blob:%s" % args
                        elif kind == "_ARRAY":
                            tkey = "array:%s" % args
                        else:
                            tkey = args if args else "?"
                        occ.setdefault(name, set()).add((cur, tkey))
    return occ, files


def main(argv):
    roots = [os.path.join(REPO, "third_party", "internal-sdk")]
    check = False
    i = 0
    while i < len(argv):
        if argv[i] == "--dump-dir" and i + 1 < len(argv):
            d = argv[i + 1]
            cand = os.path.join(d, "internal-sdk")
            roots.insert(0, cand if os.path.isdir(cand) else d)
            i += 2
        elif argv[i] == "--check":
            check = True
            i += 1
        else:
            print("unknown arg: %s" % argv[i], file=sys.stderr)
            return 2

    occ, files = scan_roots(roots)
    multi = {k: v for k, v in occ.items()
             if len({c for c, _ in v}) > 1}
    # Type collision: >1 distinct type key. (Same-size float/int32 pairs are
    # still collisions: FieldTrait<ValueType> can only be one of them.)
    coll = {k: v for k, v in occ.items()
            if len({t for _, t in v}) > 1}

    if check:
        try:
            with open(BASELINE, encoding="utf-8") as f:
                base = {l.strip() for l in f if l.strip()}
        except OSError:
            print("baseline missing: %s" % BASELINE, file=sys.stderr)
            return 2
        now = set(coll)
        added = sorted(now - base)
        removed = sorted(base - now)
        print("names=%d multi-class=%d type-collisions=%d "
              "baseline=%d added=%d removed=%d"
              % (len(occ), len(multi), len(now), len(base),
                 len(added), len(removed)))
        if added or removed:
            for n in added:
                print("NEW-COLLISION %s: %s" % (n, sorted(coll[n])))
            for n in removed:
                print("RESOLVED %s" % n)
            return 1
        print("ok: collision set matches baseline")
        return 0

    print("files scanned: %d" % files)
    print("distinct field names: %d" % len(occ))
    print("names in >1 class: %d" % len(multi))
    print("names with >1 distinct type: %d" % len(coll))
    print()
    print("name | nclasses | types | example classes")
    for name in sorted(coll):
        pairs = coll[name]
        types = sorted({t for _, t in pairs})
        classes = sorted({c for c, _ in pairs})
        print("%s | %d | %s" % (name, len(classes), " ; ".join(types)))
        for t in types:
            ex = sorted(c for c, tt in pairs if tt == t)[:4]
            more = "" if len([c for c, tt in pairs if tt == t]) <= 4 \
                else " ..."
            print("    [%s] %s%s" % (t, ", ".join(ex), more))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
