#!/usr/bin/env python3
"""Byte-compare Rust vs Python VPK extraction (used by `just vpk-check`).

For every py_<name>.bin / py_<name>.json in --dir, requires the matching
rs_<name>.* file with byte-identical content. Any difference (including a
missing file) is a RED with the exact path.
"""

from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dir", required=True, type=Path)
    parser.add_argument("--expect", required=True, type=int,
                        help="expected number of compared pairs")
    args = parser.parse_args()

    compared = 0
    failures: list[str] = []
    for py_path in sorted(args.dir.glob("py_*")):
        stem = py_path.name[len("py_"):]
        rs_path = args.dir / ("rs_" + stem)
        if not rs_path.is_file():
            failures.append(f"missing Rust output for {py_path.name}")
            continue
        if sha(py_path) != sha(rs_path):
            failures.append(
                f"MISMATCH {py_path.name} "
                f"(py={py_path.stat().st_size}B rs={rs_path.stat().st_size}B)")
            continue
        compared += 1
        print(f"ok {stem} ({py_path.stat().st_size} bytes, byte-identical)")
    if compared != args.expect:
        failures.append(f"expected {args.expect} pairs, compared {compared}")
    if failures:
        print("VPK CHECK FAILED:", file=sys.stderr)
        for failure in failures:
            print(f"  - {failure}", file=sys.stderr)
        return 1
    print(f"vpk-check: {compared} files byte-identical")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
