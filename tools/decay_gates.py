#!/usr/bin/env python3
"""SAM-176 (plan_v3 V-07/V-09/V-12): decay gates over flags, deps, sizes.

Checks three registries that rot silently without a machine reader:

  flags  tools/host_flags.txt      capability flags (off/dev/all) with owner
           and resolve-by date; an expired flag fails the gate (V-07).
  deps   tools/dependencies.txt    every third_party/ entry plus every
           toolchain input, with reason/version/owner/review date; a new
           dependency without a row, or an expired review, fails (V-12).
           `toolchain:` rows name inputs outside third_party/ (no directory
           to match), but still require the full why/owner/review record.
  sizes  tools/module_caps.txt     per-subtree line caps for hand-written
           code (generated/ excluded); an overgrown module fails (V-09).

Every row everywhere needs a reason (why) and no duplicates: a row without
why or a doubled row fails like an expired one.

Warning-first rollout: without flags every finding is a `::warning::` and
the exit is 0. `--enforce` (flipped by the owner) turns findings into
`::error::` with exit 1. CI negative coverage is `--self-test`: synthetic
expired flags, unlisted/stale deps and oversized files must all fail.

Usage:
  python tools/decay_gates.py [--enforce]
  python tools/decay_gates.py --self-test
"""
from __future__ import annotations

import argparse
import datetime
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
FLAGS = REPO / "tools" / "host_flags.txt"
DEPS = REPO / "tools" / "dependencies.txt"
CAPS = REPO / "tools" / "module_caps.txt"
THIRD_PARTY = REPO / "third_party"

FLAG_STATES = {"off", "dev", "all"}


def kv_tail(tail: str) -> dict[str, str]:
    out: dict[str, str] = {}
    for seg in tail.split("|"):
        seg = seg.strip()
        if seg.startswith("owner:"):
            out["owner"] = seg[len("owner:"):].strip()
        elif seg.startswith("until:"):
            out["until"] = seg[len("until:"):].strip()
        elif seg.startswith("review:"):
            out["review"] = seg[len("review:"):].strip()
    return out


KV_RE = re.compile(r"(owner|until|review)\s*:")


def split_why(tail: str) -> tuple[str, dict[str, str]]:
    """Причина (why) — первый `|`-сегмент, если это не kv-пара; иначе её нет.

    Пустой why и строка-дубликат — та же гниль реестра, что просрочка:
    гейт их ловит, а не ревьюер.
    """
    segs = [s.strip() for s in tail.split("|")]
    if segs and not KV_RE.match(segs[0]) and segs[0]:
        return segs[0], kv_tail(tail)
    return "", kv_tail(tail)


def rows(path: Path) -> list[tuple[int, str, str]]:
    """Non-blank, non-comment lines as (lineno, head, tail-comment)."""
    out = []
    for i, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        head, _, tail = s.partition("#")
        out.append((i, head.strip(), tail.strip()))
    return out


def parse_date(value: str) -> datetime.date | None:
    try:
        return datetime.date.fromisoformat(value)
    except ValueError:
        return None


def check_flags(path: Path, today: datetime.date) -> list[str]:
    errors = []
    try:
        lines = rows(path)
    except OSError as e:
        return [f"flags: cannot read {path}: {e}"]
    seen: set[str] = set()
    for lineno, head, tail in lines:
        parts = head.split()
        if len(parts) != 2:
            errors.append(f"flags:{lineno}: want `<name> <off|dev|all>`, got `{head}`")
            continue
        name, state = parts
        if name in seen:
            errors.append(f"flags:{lineno}: flag `{name}` is listed twice "
                          f"(delete the duplicate row)")
        seen.add(name)
        if state not in FLAG_STATES:
            errors.append(f"flags:{lineno}: flag `{name}` has unknown state "
                          f"`{state}` (want off|dev|all)")
        why, kv = split_why(tail)
        if not why:
            errors.append(f"flags:{lineno}: flag `{name}` has no reason "
                          f"(add `# <why> | owner: ...`)")
        if not kv.get("owner"):
            errors.append(f"flags:{lineno}: flag `{name}` has no owner "
                          f"(add `| owner: <area>`)")
        until = parse_date(kv.get("until", ""))
        if until is None:
            errors.append(f"flags:{lineno}: flag `{name}` has no valid until "
                          f"date (add `| until: <YYYY-MM-DD>`)")
        elif until < today:
            errors.append(f"flags:{lineno}: flag `{name}` expired {until} "
                          f"(promote to the next stage or delete the row)")
    return errors


def check_deps(path: Path, third_party: Path,
               today: datetime.date) -> list[str]:
    errors = []
    try:
        lines = rows(path)
    except OSError as e:
        return [f"deps: cannot read {path}: {e}"]
    try:
        present = {p.name for p in third_party.iterdir()}
    except OSError as e:
        return [f"deps: cannot list {third_party}: {e}"]
    seen: set[str] = set()
    for lineno, head, tail in lines:
        parts = head.split(None, 1)
        if len(parts) != 2:
            errors.append(f"deps:{lineno}: want `<name> <version>`, got `{head}`")
            continue
        name, _version = parts
        if name in seen:
            errors.append(f"deps:{lineno}: `{name}` is listed twice "
                          f"(delete the duplicate row)")
        seen.add(name)
        why, kv = split_why(tail)
        if not why:
            errors.append(f"deps:{lineno}: `{name}` has no reason "
                          f"(add `# <why> | owner: ...`)")
        if not kv.get("owner"):
            errors.append(f"deps:{lineno}: `{name}` has no owner")
        review = parse_date(kv.get("review", ""))
        if review is None:
            errors.append(f"deps:{lineno}: `{name}` has no valid review date "
                          f"(add `| review: <YYYY-MM-DD>`)")
        elif review < today:
            errors.append(f"deps:{lineno}: `{name}` review expired {review} "
                          f"(re-review on schedule through these same gates)")
    for entry in sorted(present):
        if entry not in seen:
            errors.append(f"deps: `{entry}` is a new dependency without a "
                          f"registry row (add why/version/owner/review to "
                          f"{path.name})")
    for name in sorted(seen):
        # `toolchain:`-строки живут вне third_party/ (компилятор, билд-система):
        # их существование проверяется не каталогом, а метаданными выше
        # (why/owner/review + ре-ревью по расписанию). Пустой суффикс —
        # ошибка формы, а не освобождение от неё.
        if name == "toolchain:":
            errors.append(f"deps: row `{name}` names no toolchain "
                          f"(write `toolchain:<input> <version>`)")
        elif not name.startswith("toolchain:") and name not in present:
            errors.append(f"deps: row `{name}` names nothing in "
                          f"{third_party.name}/ (delete the stale row)")
    return errors


def check_sizes(path: Path, root: Path) -> list[str]:
    errors = []
    try:
        lines = rows(path)
    except OSError as e:
        return [f"sizes: cannot read {path}: {e}"]
    seen: set[str] = set()
    for lineno, head, tail in lines:
        parts = head.split()
        if len(parts) != 2 or not parts[1].isdigit():
            errors.append(f"sizes:{lineno}: want `<glob> <max-lines>`, got `{head}`")
            continue
        glob, cap = parts[0], int(parts[1])
        if glob in seen:
            errors.append(f"sizes:{lineno}: cap `{glob}` is listed twice "
                          f"(delete the duplicate row)")
        seen.add(glob)
        why, kv = split_why(tail)
        if not why:
            errors.append(f"sizes:{lineno}: cap `{glob}` has no reason "
                          f"(add `# <why> | owner: ...`)")
        if not kv.get("owner"):
            errors.append(f"sizes:{lineno}: cap `{glob}` has no owner")
        hits = sorted(p for p in root.glob(glob)
                      if p.is_file() and "generated" not in p.parts)
        if not hits:
            errors.append(f"sizes:{lineno}: cap `{glob}` matches nothing "
                          f"(delete the stale cap)")
            continue
        for hit in hits:
            try:
                count = sum(1 for _ in hit.open(encoding="utf-8",
                                                errors="replace"))
            except OSError:
                continue
            if count > cap:
                errors.append(f"sizes: {hit.relative_to(root)} has {count} "
                              f"lines over cap {cap} (split the module)")
    return errors


def run_gate(enforce: bool) -> int:
    today = datetime.date.today()
    errors = (check_flags(FLAGS, today) + check_deps(DEPS, THIRD_PARTY, today)
              + check_sizes(CAPS, REPO))
    if not errors:
        print("decay-gates OK (flags, deps, sizes)")
        return 0
    mark = "error" if enforce else "warning"
    for e in errors:
        print(f"::{mark}::{e}")
    print(f"decay-gates {'FAILED' if enforce else 'warnings'}: "
          f"{len(errors)} finding(s)")
    return 1 if enforce else 0


def self_test() -> int:
    failures = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        failures += not cond

    day = datetime.date.today()
    past = (day - datetime.timedelta(days=1)).isoformat()
    future = (day + datetime.timedelta(days=365)).isoformat()

    with tempfile.TemporaryDirectory() as tmp:
        tmpd = Path(tmp)
        # flags: one expired, one bad state, one ownerless.
        f = tmpd / "flags.txt"
        f.write_text(f"exp dev # x | owner: sdk | until: {past}\n"
                     f"bad nope # x | owner: sdk | until: {future}\n"
                     f"anon off # x | until: {future}\n"
                     f"good off # x | owner: sdk | until: {future}\n")
        errs = check_flags(f, day)
        check(any("expired" in e and "exp" in e for e in errs), "flag-expired", str(errs))
        check(any("unknown state" in e and "bad" in e for e in errs), "flag-state", str(errs))
        check(any("no owner" in e and "anon" in e for e in errs), "flag-owner", str(errs))
        check(not any("good" in e for e in errs), "flag-good-passes", str(errs))
        exp_errs = [e for e in errs if "expired" in e and "exp" in e]
        check(bool(exp_errs) and all("promote" in e and "delete" in e
                                     for e in exp_errs),
              "flag-text-clear", str(exp_errs))
        # Причина обязательна, дубли ловятся.
        f2 = tmpd / "flags2.txt"
        f2.write_text(f"dup dev # x | owner: sdk | until: {future}\n"
                      f"dup dev # x | owner: sdk | until: {future}\n"
                      f"why-less off # owner: sdk | until: {future}\n")
        errs2 = check_flags(f2, day)
        check(any("listed twice" in e and "dup" in e for e in errs2),
              "flag-dup", str(errs2))
        check(any("no reason" in e and "why-less" in e for e in errs2),
              "flag-why", str(errs2))

        # deps: unlisted entry, stale row, expired review.
        tp = tmpd / "tp"
        tp.mkdir()
        (tp / "newdep").mkdir()
        (tp / "olddep").mkdir()
        d = tmpd / "deps.txt"
        d.write_text(f"olddep 1.0 # x | owner: host | review: {future}\n"
                     f"ghost 2.0 # x | owner: host | review: {future}\n"
                     f"stale 3.0 # x | owner: host | review: {past}\n")
        (tp / "stale").mkdir()
        errs = check_deps(d, tp, day)
        check(any("newdep" in e and "without a registry row" in e for e in errs),
              "dep-new-unlisted", str(errs))
        check(any("ghost" in e and "stale row" in e for e in errs), "dep-stale", str(errs))
        check(any("stale" in e and "review expired" in e for e in errs),
              "dep-review-expired", str(errs))
        # Причина и дубли: toolchain-строка без why падает, как обычная.
        d2 = tmpd / "deps2.txt"
        d2.write_text(f"olddep 1.0 # x | owner: host | review: {future}\n"
                      f"olddep 1.0 # x | owner: host | review: {future}\n"
                      f"toolchain:rustc v1 # | owner: codegen | review: {future}\n"
                      f"toolchain: 1.0 # x | owner: infra | review: {future}\n")
        errs2 = check_deps(d2, tp, day)
        check(any("listed twice" in e and "olddep" in e for e in errs2),
              "dep-dup", str(errs2))
        check(any("no reason" in e and "toolchain:rustc" in e for e in errs2),
              "dep-why-toolchain", str(errs2))
        check(any("names no toolchain" in e for e in errs2),
              "dep-toolchain-empty", str(errs2))

        # sizes: one file over cap, one stale glob.
        src = tmpd / "src"
        src.mkdir()
        (src / "big.cpp").write_text("x\n" * 101)
        (src / "ok.cpp").write_text("x\n" * 10)
        c = tmpd / "caps.txt"
        c.write_text("src/*.cpp 100  # t | owner: sdk\n"
                     "nowhere/*.cpp 10  # t | owner: sdk\n")
        errs = check_sizes(c, tmpd)
        check(any("big.cpp" in e and "over cap 100" in e for e in errs),
              "size-over", str(errs))
        check(not any("ok.cpp" in e for e in errs), "size-ok-passes", str(errs))
        check(any("matches nothing" in e for e in errs), "size-stale", str(errs))
        c2 = tmpd / "caps2.txt"
        c2.write_text("src/*.cpp 100  # t | owner: sdk\n"
                      "src/*.cpp 200  # t | owner: sdk\n"
                      "src/ok.cpp 100  # owner: sdk\n")
        errs2 = check_sizes(c2, tmpd)
        check(any("listed twice" in e and "src/*.cpp" in e for e in errs2),
              "size-dup", str(errs2))
        check(any("no reason" in e and "src/ok.cpp" in e for e in errs2),
              "size-why", str(errs2))

    print("ok decay_gates self-test" if failures == 0
          else f"decay_gates self-test FAILED: {failures} case(s)")
    return 1 if failures else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="decay gates (warn-first)")
    ap.add_argument("--enforce", action="store_true",
                    help="fail on findings instead of warning")
    ap.add_argument("--self-test", action="store_true",
                    help="synthetic negative fixtures must fail")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    return run_gate(args.enforce)


if __name__ == "__main__":
    sys.exit(main())
