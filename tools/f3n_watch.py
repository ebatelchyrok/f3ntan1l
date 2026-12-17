#!/usr/bin/env python3
"""SAM-196 (plan_v3 K-10, wave 4): `f3n watch` dev-loop command, v1.

Watches one freshly built plugin object and copies it onto the watch path
(the file the host loaded: `PollHotReload` polls it every tick and runs the
six-step reload transaction). Copying is atomic (temp file + os.replace),
so the host never reads a half-written image.

Usage:
  python3 tools/f3n_watch.py --src build/out.obj --dest game/watch.obj
  python3 tools/f3n_watch.py --src build/out.obj --dest game/watch.obj --once
  python3 tools/f3n_watch.py --self-test   # synthetic cases, no artifacts

Exit codes: 0 synced (or 0 on --once sync), 1 usage/IO error, 2 a change
was seen but the copy failed. KeyboardInterrupt stops the loop with 0.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import sys
import tempfile
import time
from pathlib import Path


def file_hash(path: Path) -> str | None:
    """sha256 of path, or None when the file cannot be read."""
    try:
        h = hashlib.sha256()
        with open(path, "rb") as f:
            for chunk in iter(lambda: f.read(65536), b""):
                h.update(chunk)
        return h.hexdigest()
    except OSError:
        return None


def sync_once(src: Path, dest: Path, known: str | None) -> tuple[str | None, bool, str]:
    """Copy src -> dest when the content hash moved.

    Returns (hash, changed, note). A missing/unreadable src keeps the old
    hash and reports unchanged: the loop must not kill a live watch path
    over a transient build artifact.
    """
    digest = file_hash(src)
    if digest is None:
        return known, False, "src unreadable, keeping watch path"
    if digest == known:
        return known, False, "unchanged"
    tmp = dest.parent / (dest.name + ".watch-tmp")
    try:
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(src, tmp)
        os.replace(tmp, dest)
    except OSError as e:
        try:
            tmp.unlink()
        except OSError:
            pass
        return known, False, f"copy failed: {e}"
    return digest, True, "synced"


def watch(src: Path, dest: Path, poll: float, once: bool) -> int:
    if poll <= 0:
        print("f3n watch: --poll must be positive", file=sys.stderr)
        return 1
    known: str | None = None
    try:
        while True:
            known, changed, note = sync_once(src, dest, known)
            print(f"f3n watch: {note} ({src} -> {dest})", flush=True)
            if once:
                return 0 if known is not None else 1
            if changed:
                pass
            time.sleep(poll)
    except KeyboardInterrupt:
        return 0


def self_test() -> int:
    failures = 0

    def check(name: str, cond: bool) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + name)
        if not cond:
            failures += 1

    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        src = root / "build.obj"
        dest = root / "watch" / "live.obj"

        # Missing src: no crash, no dest, nonzero --once exit.
        h, changed, _ = sync_once(src, dest, None)
        check("missing-src-keeps-hash", h is None and not changed)
        check("missing-src-no-dest", not dest.exists())

        src.write_bytes(b"v1")
        h, changed, _ = sync_once(src, dest, None)
        check("first-sync-copies", changed and dest.read_bytes() == b"v1")

        h2, changed2, _ = sync_once(src, dest, h)
        check("unchanged-no-copy", h2 == h and not changed2)

        src.write_bytes(b"v2")
        h3, changed3, _ = sync_once(src, dest, h2)
        check("change-recopies", changed3 and dest.read_bytes() == b"v2"
              and h3 != h2)

        # No half-written image: the tmp file never survives beside dest.
        leftovers = list(dest.parent.glob("*.watch-tmp"))
        check("no-tmp-leftovers", leftovers == [])

        # Unreadable src (directory in its place) keeps the old hash.
        src.unlink()
        src.mkdir()
        h4, changed4, _ = sync_once(src, dest, h3)
        check("unreadable-keeps-watch", h4 == h3 and not changed4
              and dest.read_bytes() == b"v2")

    print("f3n watch --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(prog="f3n watch")
    ap.add_argument("--src", help="freshly built .obj (buck output)")
    ap.add_argument("--dest", help="watch path the host loaded")
    ap.add_argument("--poll", type=float, default=0.5,
                    help="rescan period in seconds (default 0.5)")
    ap.add_argument("--once", action="store_true",
                    help="sync once and exit")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if not args.src or not args.dest:
        ap.print_usage(sys.stderr)
        return 1
    return watch(Path(args.src), Path(args.dest), args.poll, args.once)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
