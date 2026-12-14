#!/usr/bin/env python3
"""SAM-160 (plan_v3 V-01): layer dependency gate over the include graph.

Scans sdk/include, host/ and plugins/ (*.hpp/*.cpp/*.h/*.inl), resolves each
quoted/angle include against those roots and fails on a forbidden edge:

  R1 upward   - a file includes a higher layer (fn -> sdk, sdk -> host or
                sdk -> plugins), except allowlisted rows;
  R2 sideways - host <-> plugins includes in either direction (peer layers);
  R3 unsafe   - dota/unsafe.hpp included from anywhere but
                plugins/experimental/ or plugins/unsafe/ (AGENTS.md sect. 6).

Layers (docs/layers.md), bottom to top:

  fn            sdk/include/fn/**
  sdk           sdk/include/dota/** + sdk/include/sdk/** (raw, typed and
                helpers: mutually recursive by codegen design, one tier here)
  host          host/**                     } peers: no edges between them
  plugins       plugins/**                  }

Usage:
  python tools/check_layers.py              # gate over the tree, seconds
  python tools/check_layers.py --self-test  # synthetic violations must fail
"""
from __future__ import annotations

import fnmatch
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
ROOTS = [REPO / "sdk" / "include", REPO / "host", REPO / "plugins"]
SUFFIXES = {".hpp", ".cpp", ".h", ".inl"}
ALLOWLIST = REPO / "tools" / "check_layers_allowlist.txt"

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]')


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


def load_allowlist() -> list[tuple[str, str, str]]:
    rows = []
    if not ALLOWLIST.is_file():
        return rows
    for line in ALLOWLIST.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        edge, _, _comment = line.partition("#")
        if "->" not in edge:
            continue
        src, _, dst = edge.partition("->")
        rows.append((src.strip(), dst.strip(), _comment.strip()))
    return rows


def allowed(src: str, dst: str, rows: list[tuple[str, str, str]]) -> bool:
    return any(
        fnmatch.fnmatchcase(src, s) and fnmatch.fnmatchcase(dst, d)
        for s, d, _ in rows
    )


def candidate_keys(rel: str) -> list[str]:
    """Include-text forms that can name this file: anchor-stripped path first
    (e.g. "dota/omni.hpp"), then the bare basename ("host_core.hpp")."""
    keys = [rel]
    if rel.startswith("sdk/include/"):
        keys.append(rel[len("sdk/include/"):])
    keys.append(rel.split("/")[-1])
    return keys


def build_index(files: list[str]) -> dict[str, str]:
    """Include text -> file path. First sorted file wins; an ambiguous
    basename (two files, one name) never matches by basename, so no false
    edge is ever reported — only the exact anchor-stripped path resolves."""
    exact: dict[str, str] = {}
    base_count: dict[str, int] = {}
    for rel in files:
        base_count[rel.split("/")[-1]] = base_count.get(
            rel.split("/")[-1], 0) + 1
    for rel in files:
        for key in candidate_keys(rel):
            if key == rel or "/" in key:
                exact.setdefault(key, rel)
            elif base_count[key] == 1:
                exact.setdefault(key, rel)
    return exact


def resolve_index() -> dict[str, str]:
    files: list[str] = []
    for root in ROOTS:
        if not root.is_dir():
            continue
        for p in sorted(root.rglob("*")):
            if p.is_file() and p.suffix in SUFFIXES:
                files.append(p.relative_to(REPO).as_posix())
    return build_index(sorted(files))


def check_tree(
    tree: Path, rows: list[tuple[str, str, str]]
) -> list[str]:
    index = resolve_index() if tree == REPO else _resolve_under(tree)
    errors: list[str] = []
    files = sorted(
        p
        for p in tree.rglob("*")
        if p.is_file() and p.suffix in SUFFIXES
    )
    for path in files:
        try:
            rel = path.relative_to(REPO).as_posix()
        except ValueError:
            rel = path.as_posix()
        src_tier = tier_of(_short(rel))
        if src_tier == "external":
            continue
        for lineno, line in enumerate(
            path.read_text(encoding="utf-8", errors="replace").splitlines(), 1
        ):
            m = INCLUDE_RE.match(line)
            if not m:
                continue
            target = index.get(m.group(1).strip())
            if target is None:
                continue  # system / third-party / generated-out-of-tree
            dst_tier = tier_of(_short(target))
            if dst_tier == "external":
                continue
            if allowed(_short(rel), _short(target), rows):
                continue
            rule = violated(src_tier, _short(rel), dst_tier, _short(target))
            if rule:
                errors.append(f"{rel}:{lineno}: [{rule}] forbids {_short(rel)}"
                              f" -> {_short(target)}")
    return errors


def _short(rel: str) -> str:
    # Self-test trees live under tmp; their files already use repo-style
    # relative paths (sdk/include/..., host/..., plugins/...).
    for prefix in ("sdk/include/", "host/", "plugins/"):
        if prefix in rel:
            return rel[rel.index(prefix):]
    return rel


def _resolve_under(tree: Path) -> dict[str, str]:
    files = sorted(
        p.relative_to(tree).as_posix()
        for p in tree.rglob("*")
        if p.is_file() and p.suffix in SUFFIXES
    )
    return build_index(files)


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


def self_test() -> int:
    import tempfile

    failures = 0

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
        want = {"fn/a.hpp", "dota/up.hpp"}
        got = {e.split(":")[0].split("/")[-2] + "/" + e.split(":")[0].split("/")[-1]
               for e in errs}
        ok = (
            len(errs) == 2
            and any("R1 upward-dependency" in e for e in errs)
            and all(":" in e for e in errs)
        )
        print(("PASS" if ok else "FAIL")
              + f" self-test upward: {errs if not ok else '2 edges flagged'}")
        failures += not ok

    # Case 2: sideways host<->plugins must be caught.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/p.cpp", '#include "host/x.hpp"\n')
        write(t, "host/x.hpp", "#pragma once\n")
        errs = check_tree(t, [])
        ok = len(errs) == 1 and "R2 sideways host<->plugins" in errs[0]
        print(("PASS" if ok else "FAIL")
              + f" self-test sideways: {errs if not ok else 'flagged'}")
        failures += not ok

    # Case 3: unsafe header outside experimental/unsafe must be caught.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "plugins/core/p.cpp", '#include "dota/unsafe.hpp"\n')
        write(t, "sdk/include/dota/unsafe.hpp", "#pragma once\n")
        write(t, "plugins/experimental/ok.cpp",
              '#include "dota/unsafe.hpp"\n')
        errs = check_tree(t, [])
        ok = (len(errs) == 1 and "R3 unsafe-layer" in errs[0]
              and "core/p.cpp" in errs[0])
        print(("PASS" if ok else "FAIL")
              + f" self-test unsafe: {errs if not ok else 'flagged'}")
        failures += not ok

    # Case 4: clean tree passes (downward + intra-layer only).
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        write(t, "sdk/include/fn/a.hpp", "#pragma once\n")
        write(t, "sdk/include/dota/b.hpp", '#include "fn/a.hpp"\n')
        write(t, "host/h.cpp", '#include "dota/b.hpp"\n')
        write(t, "plugins/p.cpp", '#include "dota/b.hpp"\n')
        errs = check_tree(t, [])
        ok = not errs
        print(("PASS" if ok else "FAIL")
              + f" self-test clean: {errs if not ok else 'no errors'}")
        failures += not ok

    print("self-test: " + ("OK" if failures == 0 else f"{failures} FAILED"))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    rows = load_allowlist()
    errors = check_tree(REPO, rows)
    for e in errors:
        print(e)
    if errors:
        print(f"check-layers FAILED: {len(errors)} forbidden edge(s); see "
              "docs/layers.md (allowlist: tools/check_layers_allowlist.txt)")
        return 1
    print(f"check-layers OK ({len(rows)} allowlist rows)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
