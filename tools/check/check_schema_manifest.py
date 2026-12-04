#!/usr/bin/env python3
"""Fail loudly when the live schema dump drifted from the committed manifest.

Compares the current dezlock dump (``_all-modules.json``) against the
committed ``third_party/internal-sdk/_schema_manifest.hpp``:

* parses ``kSchemaDumpId`` / ``kDumpTimestamp`` / totals / module rows
  out of the header with regexes (no C++ parsing, no hardcoded offsets);
* recomputes the same fingerprint from the dump via
  ``tools/lib/schema_manifest.py``;
* exits 1 with a module-level diff table when anything disagrees --
  that means a new game patch landed and the generated SDK must be
  re-synced (``just regen``) before the old offsets/patterns are trusted.

A missing or unreadable dump, including a missing/unreadable
``_all-modules.json``, is an error (exit 1): without live evidence schema
drift cannot be ruled out. A missing manifest header is also an error
(exit 1) -- without the pinned fingerprint there is nothing to compare against.

CLI:
  python tools/check/check_schema_manifest.py [--dump-dir <dir>]
                                        [--manifest <header>]
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from lib import schema_manifest

REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_MANIFEST = REPO_ROOT / "third_party" / "internal-sdk" / "_schema_manifest.hpp"

_HEX_RE = r"kSchemaDumpId\s*=\s*0x([0-9a-fA-F]{1,8})u"
_TS_RE = r"kDumpTimestamp\[\]\s*=\s*\"([^\"]*)\""
_UINT_RE = r"k(TotalClasses|TotalEnums|TotalFields|ModuleCount)\s*=\s*(\d+)u"
_MODULE_RE = r'\{\s*"([^"]+)"\s*,\s*(\d+)u\s*,\s*(\d+)u\s*\}'


def parse_manifest_header(path: Path) -> dict | None:
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as exc:
        print(f"ERROR: cannot read manifest header {path}: {exc}", file=sys.stderr)
        return None
    m_id = re.search(_HEX_RE, text)
    m_ts = re.search(_TS_RE, text)
    if not m_id:
        print(f"ERROR: {path} has no kSchemaDumpId; regenerate it", file=sys.stderr)
        return None
    totals = dict(re.findall(_UINT_RE, text))
    modules = [
        {"name": name, "classes": int(c), "enums": int(e)}
        for name, c, e in re.findall(_MODULE_RE, text)
    ]
    return {
        "dump_id": int(m_id.group(1), 16),
        "timestamp": m_ts.group(1) if m_ts else "",
        "modules": modules,
        "total_classes": int(totals.get("TotalClasses", -1)),
        "total_enums": int(totals.get("TotalEnums", -1)),
        "total_fields": int(totals.get("TotalFields", -1)),
    }


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--dump-dir", type=Path, default=None)
    ap.add_argument("--manifest", type=Path, default=DEFAULT_MANIFEST)
    args = ap.parse_args()

    pinned = parse_manifest_header(args.manifest)
    if pinned is None:
        print(
            "HINT: emit it with "
            "`python tools/lib/schema_manifest.py --dump-dir <schema-dump/<game>>`",
            file=sys.stderr,
        )
        return 1

    dump_dir = args.dump_dir if args.dump_dir else schema_manifest.newest_dump_dir(REPO_ROOT)
    if dump_dir is None or not schema_manifest._is_dump_dir(dump_dir):
        print(
            "ERROR: no schema dump found (source2-dump/schema-dump/); "
            "cannot verify the committed manifest",
            file=sys.stderr,
        )
        return 1
    data = schema_manifest.load_all_modules(dump_dir)
    if data is None:
        print(
            f"ERROR: cannot read {dump_dir / '_all-modules.json'}; "
            "cannot verify the committed manifest",
            file=sys.stderr,
        )
        return 1
    live = schema_manifest.compute_manifest(dump_dir.resolve(), data)

    errors: list[str] = []
    if live["dump_id"] != pinned["dump_id"]:
        errors.append(
            "kSchemaDumpId mismatch: pinned=0x%08x live=0x%08x"
            % (pinned["dump_id"], live["dump_id"])
        )
    if live["timestamp"] != pinned["timestamp"]:
        errors.append(
            "timestamp mismatch: pinned=%r live=%r"
            % (pinned["timestamp"], live["timestamp"])
        )
    for key in ("total_classes", "total_enums", "total_fields"):
        if live[key] != pinned[key]:
            errors.append(f"{key} mismatch: pinned={pinned[key]} live={live[key]}")

    pinned_mods = {m["name"]: m for m in pinned["modules"]}
    live_mods = {m["name"]: m for m in live["modules"]}
    for name in sorted(set(pinned_mods) | set(live_mods)):
        p, lv = pinned_mods.get(name), live_mods.get(name)
        if p is None:
            errors.append(f"module added: {name} (classes={lv['classes']} enums={lv['enums']})")
        elif lv is None:
            errors.append(f"module removed: {name}")
        elif p["classes"] != lv["classes"] or p["enums"] != lv["enums"]:
            errors.append(
                "module changed: %s classes %d->%d enums %d->%d"
                % (name, p["classes"], lv["classes"], p["enums"], lv["enums"])
            )

    if errors:
        print("SCHEMA DRIFT DETECTED -- game patch changed the schema dump:", file=sys.stderr)
        for e in errors:
            print(f"  - {e}", file=sys.stderr)
        print(
            "ACTION: re-run `just regen` (or "
            "`python tools/gen/import_schema.py --dump-dir <schema-dump/<game>>`) "
            "and review the diff before trusting offsets/patterns.",
            file=sys.stderr,
        )
        return 1

    print(
        "schema manifest OK: dump_id=0x%08x timestamp=%s modules=%d classes=%d enums=%d"
        % (
            live["dump_id"],
            live["timestamp"] or "?",
            len(live["modules"]),
            live["total_classes"],
            live["total_enums"],
        )
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
