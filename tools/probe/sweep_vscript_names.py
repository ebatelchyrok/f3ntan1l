#!/usr/bin/env python3
"""Sweep 6996 game binaries for VScript binding-name evidence.

Input: text file with one binding name per line (or JSON list).
Output: TSV `name, server, client, engine, vscript, total` with raw byte
occurrence counts per module. Presence in the running build's binary is the
existence gate for the bulk-bind program: a name absent from all modules is
either dropped/renamed in 6996 or never a native binding (e.g. pure-Lua
helpers like CreateTimer) and must NOT get a native facade.

Usage:
  python tools/probe/sweep_vscript_names.py --names vscript_names.txt [--out report.tsv]
"""

from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from lib.fentanyl_paths import dota_bin_dir as _dota_bin_dir
from lib.fentanyl_paths import dota_game_bin_dir as _dota_game_bin_dir

MODULES = ("server.dll", "client.dll", "engine2.dll", "vscript.dll")
GAME_SUBDIR = {"server.dll": "game", "client.dll": "game"}


def _search_dirs(explicit: Path | None) -> list[Path]:
    if explicit is not None:
        return [explicit]
    env = os.environ.get("FENTANYL_GAME_BIN_DIR")
    if env and Path(env).is_dir():
        return [Path(env)]
    dirs: list[Path] = []
    game_bin = _dota_game_bin_dir()
    if game_bin is not None:
        dirs.append(game_bin)
    bin_root = _dota_bin_dir()
    if bin_root is not None and bin_root not in dirs:
        dirs.append(bin_root)
    return dirs


BIN_DIRS: list[Path] = []

_cache: dict[str, bytes] = {}
_strings: dict[str, set[bytes]] = {}


def blob(module: str) -> bytes:
    if module not in _cache:
        found = b""
        for directory in BIN_DIRS:
            candidate = directory / module
            if candidate.is_file():
                found = candidate.read_bytes()
                break
        _cache[module] = found
    return _cache[module]


def string_table(module: str) -> set[bytes]:
    # One linear pass per module: all NUL-terminated printable runs.
    # Membership replaces 2000 full-blob scans with 2000 set lookups.
    import re

    if module not in _strings:
        _strings[module] = set(re.findall(rb"[\x20-\x7e]{2,}\x00", blob(module)))
    return _strings[module]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--names", type=Path, required=True)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument(
        "--bin-dir",
        type=Path,
        default=None,
        help="game bin dir (default: FENTANYL_GAME_BIN_DIR, Steam registry/vdf)",
    )
    args = ap.parse_args()
    global BIN_DIRS
    BIN_DIRS = _search_dirs(args.bin_dir)
    if not BIN_DIRS:
        print(
            "ERROR: no game bin dir resolved "
            "(set --bin-dir, FENTANYL_GAME_BIN_DIR, FENTANYL_STEAM_DOTA_DIR "
            "or FENTANYL_DOTA2_BIN_DIR)",
            file=sys.stderr,
        )
        return 2

    raw = args.names.read_text(encoding="utf-8")
    try:
        names = json.loads(raw)
        if isinstance(names, dict):
            names = list(names.keys())
    except json.JSONDecodeError:
        names = [
            ln.strip()
            for ln in raw.splitlines()
            if ln.strip() and not ln.startswith("#")
        ]
    names = [n for n in names if n]

    rows = []
    tables = [string_table(m) for m in MODULES]
    for name in names:
        # Exact binding-name evidence: the name NUL-terminated, as it sits
        # in the binary string table next to its help text. Plain substring
        # counts (e.g. "Say" inside "SayText") are not existence proof.
        needle = name.encode("utf-8") + b"\x00"
        counts = [1 if needle in t else 0 for t in tables]
        rows.append((name, *counts, sum(counts)))

    header = "name\t" + "\t".join(m.split(".")[0] for m in MODULES) + "\ttotal"
    lines = [header]
    for r in rows:
        lines.append("\t".join(str(c) for c in r))
    text = "\n".join(lines) + "\n"
    if args.out:
        args.out.write_text(text, encoding="utf-8")
    else:
        sys.stdout.write(text)
    missing = sum(1 for r in rows if r[-1] == 0)
    print(f"names={len(rows)} missing-everywhere={missing}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
