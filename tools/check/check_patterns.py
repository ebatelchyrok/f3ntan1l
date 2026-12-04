#!/usr/bin/env python3
"""Pattern-driven resilience check: generated headers vs patterns.json.

Verifies that every pattern key the generated headers actually use is still
present in ``source2-dump/patterns.json`` (and vice versa: every relevant
patterns.json entry made it into the headers). Expectations mirror the
emitters in ``tools/gen/import_schema.py`` exactly -- no offsets or signatures
are hardcoded here, everything is derived from patterns.json plus a textual
scan of the headers:

* ``third_party/internal-sdk/_patterns.hpp`` must declare
  ``namespace <name>`` for every relevant entry, plus the ``resolve_*``
  disp helpers for ``mode: disp`` entries;
* ``third_party/internal-sdk/_globals.hpp`` must define ``resolve_<name>``
  for ``rip`` entries and for ``derived`` entries whose ``resolve`` is not
  ``"none"`` (``view_object_matrix`` included), and must reference
  ``::<name>::`` for ``resolve: none`` setup entries.

"Relevant" uses the same game filter as the generator: entries without a
``game`` field apply to every game, entries with one only to that game
(``--game`` defaults to ``dota2``).

Exit 0 with a summary when everything lines up, exit 1 with the missing
names otherwise -- a missing name after a game patch means the signature
table must be refreshed before the resolvers can be trusted.

CLI:
  python tools/check/check_patterns.py [--game dota2] [--patterns <json>]
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from gen import import_schema

REPO_ROOT = Path(__file__).resolve().parents[2]
PATTERNS_H = REPO_ROOT / "third_party" / "internal-sdk" / "_patterns.hpp"
GLOBALS_H = REPO_ROOT / "third_party" / "internal-sdk" / "_globals.hpp"


def _relevant_entries(game: str, patterns_path: Path) -> list[dict]:
    data = json.loads(patterns_path.read_text(encoding="utf-8"))
    out: list[dict] = []
    for entry in data.get("entries", []):
        owner = entry.get("game")
        if owner and owner != game:
            continue
        out.append(entry)
    return out


def _namespaces(text: str) -> set[str]:
    return set(re.findall(r"namespace\s+([A-Za-z_][A-Za-z0-9_]*)\s*\{", text))


def _resolvers(text: str) -> set[str]:
    return set(re.findall(r"resolve_([A-Za-z_][A-Za-z0-9_]*)\s*\(", text))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--game", default="dota2")
    ap.add_argument(
        "--patterns",
        type=Path,
        default=REPO_ROOT / "source2-dump" / "patterns.json",
    )
    args = ap.parse_args()

    try:
        entries = _relevant_entries(args.game, args.patterns)
    except (OSError, json.JSONDecodeError) as exc:
        print(f"ERROR: cannot read {args.patterns}: {exc}", file=sys.stderr)
        return 1
    try:
        patterns_text = PATTERNS_H.read_text(encoding="utf-8")
        globals_text = GLOBALS_H.read_text(encoding="utf-8")
    except OSError as exc:
        print(f"ERROR: cannot read generated header: {exc}", file=sys.stderr)
        return 1

    have_ns = _namespaces(patterns_text)
    have_pat_resolvers = _resolvers(patterns_text)
    have_glob_resolvers = _resolvers(globals_text)

    missing: list[str] = []
    # Entries the generator would drop entirely (unknown resolve mode)
    # are a generator bug, not drift -- but still worth reporting.
    for entry in entries:
        name = entry.get("name", "?")
        mode = entry.get("mode", "rip")
        if f"namespace {name}" not in patterns_text and name not in have_ns:
            missing.append(f"_patterns.hpp: no `namespace {name}` (module {entry.get('module')})")
        if mode == "disp":
            resolver = entry.get("resolver") or f"resolve_{name}"
            short = resolver[8:] if resolver.startswith("resolve_") else resolver
            if short not in have_pat_resolvers:
                missing.append(f"_patterns.hpp: no `{resolver}()` for disp entry {name}")
        elif mode == "derived":
            resolve = entry.get("resolve", "base_plus_disp")
            if resolve == "none":
                if f"::{name}::" not in globals_text:
                    missing.append(
                        f"_globals.hpp: setup entry {name} not referenced (module {entry.get('module')})"
                    )
            elif resolve in ("base_plus_disp", "view_object_matrix"):
                if name not in have_glob_resolvers:
                    missing.append(f"_globals.hpp: no `resolve_{name}()` (module {entry.get('module')})")
            else:
                missing.append(f"unknown resolve mode {resolve!r} on {name} (generator would fail)")
        else:  # rip (default)
            if name not in have_glob_resolvers:
                missing.append(f"_globals.hpp: no `resolve_{name}()` (module {entry.get('module')})")

    # Reverse direction: namespaces in _patterns.hpp that no longer have a
    # patterns.json entry are stale signatures from before a patch.
    entry_names = {e.get("name") for e in entries}
    module_nss = {import_schema.module_ns(e.get("module", "")) for e in entries if e.get("module")}
    stale = sorted(
        n
        for n in have_ns
        if n not in entry_names and n not in module_nss and n not in ("patterns", "detail")
    )

    print(
        "patterns=%d relevant=%d missing=%d stale=%d (game=%s)"
        % (len(entries), len(entries), len(missing), len(stale), args.game)
    )
    for m in missing:
        print(f"  MISSING {m}")
    for s in stale:
        print(f"  STALE   _patterns.hpp namespace {s} has no patterns.json entry")
    if missing or stale:
        print(
            "ACTION: refresh source2-dump/patterns.json signatures and re-run "
            "`python tools/gen/import_schema.py [--dump-dir ...]`",
            file=sys.stderr,
        )
        return 1
    print("pattern headers OK: all generator-used keys present, no stale namespaces")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
