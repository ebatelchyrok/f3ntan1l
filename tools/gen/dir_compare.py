"""Byte-exact directory comparison for sharded codegen parity gates.

Compares two directory trees: same relative file set, LF-normalized
identical contents (CRLF in committed checkouts is ignored, mirroring
the single-file gates' `-replace "`r`n","`n"` normalization).
Exits nonzero with a diff summary on mismatch.
"""

import argparse
import sys
from pathlib import Path


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--left", type=Path, required=True)
    ap.add_argument("--right", type=Path, required=True)
    args = ap.parse_args()

    left_files = {
        str(p.relative_to(args.left)): p
        for p in sorted(args.left.rglob("*"))
        if p.is_file()
    }
    right_files = {
        str(p.relative_to(args.right)): p
        for p in sorted(args.right.rglob("*"))
        if p.is_file()
    }
    ok = True
    only_left = sorted(set(left_files) - set(right_files))
    only_right = sorted(set(right_files) - set(left_files))
    if only_left:
        print(f"only in {args.left}: {only_left[:20]}")
        ok = False
    if only_right:
        print(f"only in {args.right}: {only_right[:20]}")
        ok = False
    diffs = []
    for rel in sorted(set(left_files) & set(right_files)):
        a = left_files[rel].read_bytes().replace(b"\r\n", b"\n")
        b = right_files[rel].read_bytes().replace(b"\r\n", b"\n")
        if a != b:
            diffs.append(rel)
    if diffs:
        print(f"content differs ({len(diffs)} files): {diffs[:20]}")
        ok = False
    if ok:
        print(
            f"ok directories byte-identical "
            f"({len(left_files)} files, {args.left} == {args.right})"
        )
        return
    sys.exit(1)


if __name__ == "__main__":
    main()
