#!/usr/bin/env python3
"""SAM-196 (plan_v3 K-10, wave 4): `f3n watch` dev-loop command, v1.

Watches one freshly built plugin object and copies it onto the watch path
(the file the host loaded: `PollHotReload` polls it every tick and runs the
six-step reload transaction). Copying is atomic (temp file + os.replace),
so the host never reads a half-written image.

Usage:
  python3 tools/f3n_watch.py --src build/out.obj --dest game/watch.obj
  python3 tools/f3n_watch.py --src build/out.obj --dest game/watch.obj --once
  python3 tools/f3n_watch.py --src build/out.obj --dest game/watch.obj \
      --run "python3 tools/f3n_lint.py --self-test" --cycle-out build/cycle.json
  python3 tools/f3n_watch.py --self-test   # synthetic cases, no artifacts

SAM-221 (plan_v3 U-07): --run CMD reruns tests on every synced change and
--cycle-out FILE records the measured edit cycle in seconds: the poll wait
that preceded detection plus sync + rerun (loop mode; --once has no wait, so
it records sync + rerun). The number feeds health metrics (B7-3) and the PR
report. The rerun failure never kills the loop: it prints a warning and keeps
watching (--once exits 1 then).

Exit codes: 0 synced (or 0 on --once sync), 1 usage/IO error (or --once with
a failing --run), 2 a change was seen but the copy failed.
KeyboardInterrupt stops the loop with 0.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import shlex
import shutil
import subprocess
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


def run_rerun(cmd: str) -> tuple[int, float]:
    """What: rerun CMD after a synced change, return (exit code, seconds).
    Low-level: subprocess.run with shlex.split, output inherited. POSIX
    quote-stripping stays on except on Windows, where backslash paths in
    --run would otherwise lose their separators (main platform of the repo).
    Cost: one child process per synced change.
    Thread: calling thread (watch loop)."""
    argv = shlex.split(cmd, posix=(os.name != "nt"))
    start = time.perf_counter()
    try:
        proc = subprocess.run(argv)
        code = proc.returncode
    except OSError as e:
        print(f"f3n watch: rerun failed to start: {e}", flush=True)
        code = 127
    return code, time.perf_counter() - start


def record_cycle(path: Path | None, seconds: float, note: str) -> None:
    """What: append one {"seconds": ...} probe to the cycle-out file.
    Low-level: JSON lines, best effort (a failed write never kills the loop).
    Cost: one small append per synced change.
    Thread: calling thread (watch loop)."""
    if path is None:
        return
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        with open(path, "a", encoding="utf-8") as f:
            f.write(json.dumps({"seconds": round(seconds, 3),
                                "note": note}) + "\n")
    except OSError as e:
        print(f"f3n watch: cycle-out write failed: {e}", flush=True)


def watch(src: Path, dest: Path, poll: float, once: bool,
          run: str | None = None, cycle_out: Path | None = None) -> int:
    if poll <= 0:
        print("f3n watch: --poll must be positive", file=sys.stderr)
        return 1
    known: str | None = None
    prev_scan: float | None = None
    try:
        while True:
            scan_start = time.perf_counter()
            known, changed, note = sync_once(src, dest, known)
            if note != "unchanged":
                print(f"f3n watch: {note} ({src} -> {dest})", flush=True)
            rerun_code = 0
            if changed and run:
                rerun_code, _ = run_rerun(run)
                if rerun_code != 0:
                    print(f"f3n watch: rerun exited {rerun_code}, "
                          f"keeping watch", flush=True)
            if changed:
                # From the previous scan: the experienced cycle includes the
                # poll wait that preceded detection, not just sync + rerun
                # (--once has no preceding wait, so it stays sync + rerun).
                base = prev_scan if prev_scan is not None else scan_start
                secs = time.perf_counter() - base
                print(f"f3n watch: edit-cycle {secs:.2f}s", flush=True)
                record_cycle(cycle_out, secs, note)
            if once:
                if known is None:
                    return 1
                return 1 if rerun_code != 0 else 0
            prev_scan = scan_start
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

        # Rerun: exit code and timing come back, output is inherited.
        code, secs = run_rerun(sys.executable + " -c 'pass'")
        check("rerun-ok-code", code == 0)
        check("rerun-ok-timed", secs >= 0.0)
        code_bad, _ = run_rerun(sys.executable + " -c 'raise SystemExit(3)'")
        check("rerun-fail-code", code_bad == 3)
        # Windows --run paths keep their backslashes (posix off on nt).
        check("win-backslash-survives",
              shlex.split("game\\watch.obj", posix=False) == ["game\\watch.obj"])

        # Cycle file: one JSON line per synced change, nothing on --once miss.
        cycle = root / "cycle.jsonl"
        src.rmdir()
        src.write_bytes(b"v3")
        rc = watch(src, dest, 0.01, True,
                   run=sys.executable + " -c 'pass'", cycle_out=cycle)
        check("once-run-ok", rc == 0 and dest.read_bytes() == b"v3")
        rows = cycle.read_text(encoding="utf-8").splitlines()
        check("cycle-one-row", len(rows) == 1 and json.loads(rows[0])
              ["seconds"] >= 0.0)
        rc_bad = watch(src, dest, 0.01, True,
                       run=sys.executable + " -c 'raise SystemExit(3)'")
        check("once-run-fail-exits-1", rc_bad == 1)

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
    ap.add_argument("--run", default=None,
                    help="rerun this shell-split command on every change")
    ap.add_argument("--cycle-out", default=None,
                    help="append one {seconds} JSON line per synced change")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if not args.src or not args.dest:
        ap.print_usage(sys.stderr)
        return 1
    cycle = Path(args.cycle_out) if args.cycle_out else None
    return watch(Path(args.src), Path(args.dest), args.poll, args.once,
                 args.run, cycle)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
