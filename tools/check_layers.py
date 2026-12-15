#!/usr/bin/env python3
"""SAM-160 (plan_v3 V-01): layer dependency gate over the include graph.

Scans sdk/include, host/ and plugins/ (*.hpp/*.cpp/*.h/*.inl), resolves each
include against those roots and fails on a forbidden edge:

  R1 upward   - a file includes a higher layer (fn -> sdk, sdk -> host or
                sdk -> plugins), except allowlisted rows;
  R2 sideways - host <-> plugins includes in either direction (peer layers);
  R3 unsafe   - dota/unsafe.hpp included from anywhere but
                plugins/experimental/ or plugins/unsafe/ (AGENTS.md sect. 6).

Include forms resolved (blind spots closed):

  * anchor-stripped ("dota/x.hpp"), exact repo-relative, tier/basename alias
    ("host/x.hpp" -> "host/include/x.hpp"), and relative ("../dota/x.hpp"
    from the including file's directory);
  * bare basenames resolve only when unique; an ambiguous basename is an
    error (anchor the path instead of silently skipping);
  * computed includes ("#include MACRO") are an error: the gate cannot
    verify them, so they must become literal paths.

Layers (docs/layers.md), bottom to top:

  fn            sdk/include/fn/**
  sdk           sdk/include/dota/** + sdk/include/sdk/** (raw, typed and
                helpers: mutually recursive by codegen design, one tier here)
  host          host/**                     } peers: no edges between them
  plugins       plugins/**                  }

Allowlist (tools/check_layers_allowlist.txt): one edge per line,
`<src fnmatch> -> <dst fnmatch>  # <why> | owner: <who> | until: <date>`.
Debt rows are enforced: malformed rows, rows without owner/until, expired
rows and rows that match nothing all fail the gate.

Usage:
  python tools/check_layers.py              # gate over the tree, seconds
  python tools/check_layers.py --self-test  # synthetic violations must fail
"""
from __future__ import annotations

import datetime
import fnmatch
import posixpath
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
ROOTS = [REPO / "sdk" / "include", REPO / "host", REPO / "plugins"]
SUFFIXES = {".hpp", ".cpp", ".h", ".inl"}
ALLOWLIST = REPO / "tools" / "check_layers_allowlist.txt"

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]')
COMPUTED_RE = re.compile(r"^\s*#\s*include\s+(?![\"<])(\S.*)$")
UNTIL_RE = re.compile(r"until\s*:\s*([^|]+)")
OWNER_RE = re.compile(r"owner\s*:\s*([^|]+)")
DATE_RE = re.compile(r"^(\d{4})-(\d{2})-(\d{2})$")


def tier_of(rel: str) -> str:
    if rel.startswith("sdk/include/fn/"):
        return "fn"
    if rel.startswith("sdk/include/dota/") or rel.startswith("sdk/include/sdk/"):
        return "sdk"
    if rel.startswith("host/"):
        return "host"
    if rel.startswith("plugins/"):
        return "plugins"
    return "external"


RANK = {"external": -1, "fn": 0, "sdk": 1, "host": 2, "plugins": 2}


def is_plugin_unsafe(rel: str) -> bool:
    return rel.startswith("plugins/experimental/") or rel.startswith(
        "plugins/unsafe/"
    )


def short_rel(abs_or_rel: str) -> str:
    # Repo-style path: everything from the first known anchor on.
    for prefix in ("sdk/include/", "host/", "plugins/"):
        if prefix in abs_or_rel:
            return abs_or_rel[abs_or_rel.index(prefix):]
    return abs_or_rel


def build_index(files: list[str]) -> tuple[dict[str, str], dict[str, int]]:
    """Include text -> file. Exact paths and sdk anchor-stripped keys first
    (first sorted file wins); tier/basename aliases and bare basenames only
    when unique per scope, so a shared name never silently picks one file."""
    exact: dict[str, str] = {}
    for rel in files:
        exact.setdefault(rel, rel)
        anchor = "sdk/include/"
        if anchor in rel:
            exact.setdefault(rel[rel.index(anchor) + len(anchor):], rel)
    tier_base_count: dict[tuple[str, str], int] = {}
    base_count: dict[str, int] = {}
    for rel in files:
        base = rel.split("/")[-1]
        base_count[base] = base_count.get(base, 0) + 1
        key = (tier_of(rel), base)
        tier_base_count[key] = tier_base_count.get(key, 0) + 1
    for rel in files:
        base = rel.split("/")[-1]
        tier = tier_of(rel)
        if tier in ("host", "plugins") and tier_base_count.get(
            (tier, base), 0
        ) == 1:
            exact.setdefault(tier + "/" + base, rel)
        if base_count.get(base, 0) == 1:
            exact.setdefault(base, rel)
    return exact, base_count


def list_tree_files(tree: Path) -> list[str]:
    """Short (repo-style) rel paths of scannable files under the layer roots."""
    out = []
    for root in ROOTS:
        base = tree / root.relative_to(REPO) if tree != REPO else root
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.is_file() and p.suffix in SUFFIXES:
                try:
                    rel = p.relative_to(REPO).as_posix()
                except ValueError:
                    rel = p.as_posix()
                out.append(short_rel(rel))
    return sorted(set(out))


def resolve_target(src: str, target: str, index: dict[str, str],
                   files_set: set[str]) -> str | None:
    """Resolve include text to a short rel path, or None."""
    hit = index.get(target)
    if hit is not None:
        return hit
    cand = posixpath.normpath(posixpath.join(posixpath.dirname(src), target))
    if cand in files_set:
        return cand
    return None


def load_allowlist() -> tuple[list[tuple[str, str, str, int]], list[str]]:
    """Return ((src, dst, comment, lineno), ...), [errors...]. Format per
    row: `<src> -> <dst>  # <why> | owner: <who> | until: <YYYY-MM-DD|permanent>`.
    Malformed rows, rows without owner/until and expired rows are errors."""
    rows: list[tuple[str, str, str, int]] = []
    errors: list[str] = []
    if not ALLOWLIST.is_file():
        return rows, [f"{ALLOWLIST}: [ALLOWLIST] allowlist file is missing"]
    today = datetime.date.today()
    try:
        al_show = ALLOWLIST.relative_to(REPO).as_posix()
    except ValueError:
        al_show = ALLOWLIST.name
    for lineno, line in enumerate(
        ALLOWLIST.read_text(encoding="utf-8").splitlines(), 1
    ):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        where = f"{al_show}:{lineno}"
        edge, _, comment = stripped.partition("#")
        if "->" not in edge:
            errors.append(f"{where}: [ALLOWLIST] malformed row (want "
                          f"`<src> -> <dst>  # <why> | owner: <who> | "
                          f"until: <YYYY-MM-DD|permanent>`): {stripped}")
            continue
        src, _, dst = edge.partition("->")
        src, dst = src.strip(), dst.strip()
        if not src or not dst:
            errors.append(f"{where}: [ALLOWLIST] malformed row (empty "
                          f"src or dst): {stripped}")
            continue
        owner = OWNER_RE.search(comment)
        until = UNTIL_RE.search(comment)
        if not owner or not owner.group(1).strip():
            errors.append(f"{where}: [ALLOWLIST] row lacks `owner: <who>`: "
                          f"{stripped}")
        if not until or not until.group(1).strip():
            errors.append(f"{where}: [ALLOWLIST] row lacks `until: "
                          f"<YYYY-MM-DD|permanent>`: {stripped}")
            continue
        stamp = until.group(1).strip() if until else ""
        if stamp != "permanent":
            m = DATE_RE.match(stamp)
            if not m:
                errors.append(
                    f"{where}: [ALLOWLIST] bad `until:` date (want "
                    f"YYYY-MM-DD or `permanent`): {stripped}")
                continue
            try:
                if datetime.date(int(m.group(1)), int(m.group(2)),
                                 int(m.group(3))) < today:
                    errors.append(f"{where}: [ALLOWLIST] exception expired "
                                  f"(until {stamp}): {stripped}")
                    continue
            except ValueError:
                errors.append(f"{where}: [ALLOWLIST] bad `until:` date "
                              f"(want YYYY-MM-DD or `permanent`): {stripped}")
                continue
        rows.append((src, dst, comment.strip(), lineno))
    return rows, errors


def violated(src_tier: str, src: str, dst_tier: str, dst: str) -> str | None:
    if dst == "sdk/include/dota/unsafe.hpp" and not (
        src_tier == "plugins" and is_plugin_unsafe(src)
    ) and src != dst:
        return "R3 unsafe-layer"
    if src_tier in ("host", "plugins") and dst_tier in ("host", "plugins"):
        if src_tier != dst_tier:
            return "R2 sideways host<->plugins"
        return None  # intra-layer includes are fine
    if RANK[dst_tier] > RANK[src_tier]:
        return "R1 upward-dependency"
    return None


def check_tree(
    tree: Path,
    rows: list[tuple[str, str, str, int]],
    used: set[int] | None = None,
) -> list[str]:
    shorts = list_tree_files(tree)
    index, base_count = build_index(shorts)
    files_set = set(shorts)
    errors: list[str] = []
    scan = sorted(
        p for p in tree.rglob("*") if p.is_file() and p.suffix in SUFFIXES
    )
    for path in scan:
        try:
            rel = short_rel(path.relative_to(REPO).as_posix())
        except ValueError:
            rel = short_rel(path.as_posix())
        src_tier = tier_of(rel)
        if src_tier == "external":
            continue
        try:
            text = path.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for lineno, line in enumerate(text.splitlines(), 1):
            m = INCLUDE_RE.match(line)
            if not m:
                cm = COMPUTED_RE.match(line)
                stripped = line.strip()
                if (cm and not stripped.startswith("//")
                        and not stripped.startswith("/*")
                        and not stripped.startswith("*")):
                    errors.append(
                        f"{rel}:{lineno}: [R-unresolvable] computed include "
                        f"'{cm.group(1).strip()}' cannot be layer-checked "
                        f"(use a literal path)")
                continue
            target = m.group(1).strip()
            dst = resolve_target(rel, target, index, files_set)
            if dst is None:
                base = target.split("/")[-1]
                if base_count.get(base, 0) > 1:
                    errors.append(
                        f"{rel}:{lineno}: [R-ambiguous] include '{target}' "
                        f"matches {base_count[base]} files by basename "
                        f"(anchor the path: {sorted(k for k, v in index.items() if v.split('/')[-1] == base and '/' in k)[:4]})")
                continue  # system / third-party / generated-out-of-tree
            dst_tier = tier_of(dst)
            if dst_tier == "external":
                continue
            allowed_here = False
            for i, (s, d, _c, _l) in enumerate(rows):
                if fnmatch.fnmatchcase(rel, s) and fnmatch.fnmatchcase(dst, d):
                    allowed_here = True
                    if used is not None:
                        used.add(i)
            if allowed_here:
                continue
            rule = violated(src_tier, rel, dst_tier, dst)
            if rule:
                errors.append(f"{rel}:{lineno}: [{rule}] forbids {rel}"
                              f" -> {dst}")
    return errors


def unused_rows(rows: list[tuple[str, str, str, int]],
                used: set[int]) -> list[str]:
    out = []
    for i, (s, d, _c, lineno) in enumerate(rows):
        if i not in used:
            out.append(
                f"{ALLOWLIST.relative_to(REPO).as_posix()}:{lineno}: "
                f"[ALLOWLIST] exception matches nothing ({s} -> {d}): "
                f"delete it (exceptions must be minimal and live)")
    return out


def self_test() -> int:
    import tempfile

    failures = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        failures += not cond

    def write(tree: Path, rel: str, content: str) -> None:
        p = tree / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="utf-8")

    # Case 1: synthetic upward edges must be caught with file:line:rule.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "sdk/include/fn/a.hpp",
              '#pragma once\n#include "dota/typed.hpp"\n')
        write(t, "sdk/include/dota/typed.hpp", "#pragma once\n")
        write(t, "sdk/include/dota/up.hpp",
              '#pragma once\n#include "host/host_core.hpp"\n')
        write(t, "host/host_core.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        got = sorted(e.split(":")[0] for e in errs)
        want = sorted(["sdk/include/dota/up.hpp", "sdk/include/fn/a.hpp"])
        check(len(errs) == 2 and got == want
              and all("R1 upward-dependency" in e for e in errs)
              and all(re.search(r":\d+: \[", e) for e in errs),
              "upward", f"{errs}")

    # Case 2: sideways host<->plugins must be caught.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/p.cpp", '#include "host/x.hpp"\n')
        write(t, "host/x.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R2 sideways host<->plugins" in errs[0],
              "sideways", f"{errs}")

    # Case 3: unsafe header outside experimental/unsafe must be caught.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/core/p.cpp", '#include "dota/unsafe.hpp"\n')
        write(t, "sdk/include/dota/unsafe.hpp", "#pragma once\n")
        write(t, "plugins/experimental/ok.cpp",
              '#include "dota/unsafe.hpp"\n')
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R3 unsafe-layer" in errs[0]
              and "core/p.cpp" in errs[0],
              "unsafe", f"{errs}")

    # Case 4: clean tree passes (downward + intra-layer only).
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "sdk/include/fn/a.hpp", "#pragma once\n")
        write(t, "sdk/include/dota/b.hpp", '#include "fn/a.hpp"\n')
        write(t, "host/h.cpp", '#include "dota/b.hpp"\n')
        write(t, "plugins/p.cpp", '#include "dota/b.hpp"\n')
        errs = check_tree(t, [])
        check(not errs, "clean", f"{errs}")

    # Case 5: relative upward include must be caught, not skipped.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "sdk/include/fn/a.hpp",
              '#pragma once\n#include "../dota/typed.hpp"\n')
        write(t, "sdk/include/dota/typed.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R1 upward-dependency" in errs[0],
              "relative-upward", f"{errs}")

    # Case 6: tier/basename alias resolves (host/x.hpp -> host/sub/x.hpp).
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/p.cpp", '#include "host/x.hpp"\n')
        write(t, "host/sub/x.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R2 sideways host<->plugins" in errs[0],
              "tier-alias", f"{errs}")

    # Case 7: ambiguous basename is an error, never a silent skip.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/p.cpp", '#include "dup.hpp"\n')
        write(t, "host/a/dup.hpp", "#pragma once\n")
        write(t, "host/b/dup.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R-ambiguous" in errs[0],
              "ambiguous", f"{errs}")

    # Case 8: computed include is an error, never a silent skip.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/p.cpp", "#include PLUGIN_CONFIG_HEADER\n")
        errs = check_tree(t, [])
        check(len(errs) == 1 and "R-unresolvable" in errs[0],
              "computed", f"{errs}")

    # Case 9: allowlist rows are enforced (format, owner/until, expiry).
    bad_rows = [
        "sdk/include/fn/* -> sdk/include/dota/x.hpp  # no owner or until",
        "this line has no arrow at all",
        "a/* -> b/*  # why | owner: sdk | until: 2000-01-01",
        "a/* -> b/*  # why | owner: sdk | until: next friday",
    ]
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        (t / "allow.txt").write_text("\n".join(bad_rows), encoding="utf-8")
        global ALLOWLIST
        saved, ALLOWLIST = ALLOWLIST, t / "allow.txt"
        try:
            rows, errs = load_allowlist()
        finally:
            ALLOWLIST = saved
        check(len(rows) == 0 and len(errs) == 5
              and sum("allow.txt:1" in e for e in errs) == 2
              and sum("allow.txt:2" in e for e in errs) == 1
              and sum("allow.txt:3" in e for e in errs) == 1
              and sum("allow.txt:4" in e for e in errs) == 1,
              "allowlist-format", f"rows={rows} errs={errs}")
        good = ("sdk/include/fn/* -> sdk/include/dota/x.hpp  # why | "
                "owner: sdk | until: permanent")
        (t / "allow.txt").write_text(good, encoding="utf-8")
        saved, ALLOWLIST = ALLOWLIST, t / "allow.txt"
        try:
            rows, errs = load_allowlist()
        finally:
            ALLOWLIST = saved
        check(len(rows) == 1 and not errs, "allowlist-good",
              f"rows={rows} errs={errs}")

    # Case 10: allowlist rows that match nothing are an error.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "sdk/include/fn/a.hpp", "#pragma once\n")
        rows = [("sdk/include/fn/*", "sdk/include/dota/ghost.hpp",
                 "why | owner: sdk | until: permanent", 1)]
        used: set[int] = set()
        errs = check_tree(t, rows, used)
        check(not errs and unused_rows(rows, used) != [],
              "allowlist-unused", f"{errs} {unused_rows(rows, used)}")

    print("self-test: " + ("OK" if failures == 0 else f"{failures} FAILED"))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    rows, al_errors = load_allowlist()
    for e in al_errors:
        print(e)
    used: set[int] = set()
    errors = check_tree(REPO, rows, used)
    for e in errors:
        print(e)
    un_errors = unused_rows(rows, used)
    for e in un_errors:
        print(e)
    errors = al_errors + errors + un_errors
    if errors:
        print(f"check-layers FAILED: {len(errors)} problem(s); see "
              "docs/layers.md (allowlist: tools/check_layers_allowlist.txt)")
        return 1
    print(f"check-layers OK ({len(rows)} allowlist rows)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
