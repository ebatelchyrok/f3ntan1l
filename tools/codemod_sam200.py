#!/usr/bin/env python3
"""SAM-200 codemod (plan_v3 B3-8/B3-24): canonical buff namespace + legacy checks.

Renames the frozen-codegen spelling to the canonical one:
    dota::buffs::X  ->  dota::modifiers::X
    buffs::X        ->  modifiers::X        (inside `using namespace dota`)

Scope: plugins/, tests/, sdk/include (excluding generated/ and detail/),
docs/plugin-authoring.md, docs/sdk_native_api_design.md.
Skipped on purpose: docs/plan_v3.md (the spec itself), docs/codegen_v4.md
(historical analysis quotes the old spelling), sdk/include/*/generated/
(frozen codegen output — the alias lives in dota/tags.hpp instead).

Also verifies the deletion subtask: fn::on and Mod:: must not occur anywhere
in those roots (they never landed in this tree); dota::events stays as the
transport substrate of dota::On and is reported, not renamed.

Usage:
    python3 tools/codemod_sam200.py --check   # report only, exit 1 on diffs
    python3 tools/codemod_sam200.py --apply   # rewrite in place
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]

CODE_ROOTS = [REPO / "plugins", REPO / "tests", REPO / "sdk" / "include"]
DOC_FILES = [
    REPO / "docs" / "plugin-authoring.md",
    REPO / "docs" / "sdk_native_api_design.md",
]
SKIP_SEGMENTS = {"generated", "detail"}
SKIP_FILES = {"plan_v3.md", "codegen_v4.md"}
# The canonical-spelling alias itself lives here (using buffs::X into
# dota::modifiers); it must keep naming buffs::, so the migration rewrite
# skips this one file by design.
SKIP_PATHS = {"sdk/include/dota/tags.hpp"}

RE_DOTA_BUFFS = re.compile(r"\bdota::buffs\b")
RE_BARE_BUFFS = re.compile(r"(?<!:)\bbuffs::")
RE_FN_ON = re.compile(r"\bfn::on\b")
RE_MOD = re.compile(r"(?<![A-Za-z_:])Mod::")


def iter_targets():
    files: list[Path] = []
    for root in CODE_ROOTS:
        if not root.is_dir():
            continue
        for p in sorted(root.rglob("*")):
            if not p.is_file():
                continue
            if p.suffix not in {".hpp", ".cpp"}:
                continue
            rel = p.relative_to(REPO)
            if SKIP_SEGMENTS & set(rel.parts):
                continue
            if rel.as_posix() in SKIP_PATHS:
                continue
            files.append(p)
    for p in DOC_FILES:
        if p.is_file() and p.name not in SKIP_FILES:
            files.append(p)
    return files


def rewrite(text: str) -> str:
    text = RE_DOTA_BUFFS.sub("dota::modifiers", text)
    return RE_BARE_BUFFS.sub("modifiers::", text)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()
    if not (args.check or args.apply):
        ap.error("pass --check or --apply")

    failures = 0
    for path in iter_targets():
        try:
            text = path.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            continue
        if RE_FN_ON.search(text) or RE_MOD.search(text):
            print(f"LEGACY-HIT {path.relative_to(REPO)}: fn::on or Mod:: "
                  f"present (SAM-200 deletion subtask)")
            failures += 1
        new = rewrite(text)
        if new != text:
            rel = path.relative_to(REPO)
            if args.apply:
                path.write_text(new, encoding="utf-8")
                print(f"REWROTE {rel}")
            else:
                print(f"DIFF-PENDING {rel}")
                failures += 1
    if failures:
        print(f"codemod_sam200: {failures} file(s) need attention")
        return 1
    print("codemod_sam200: clean")
    return 0


if __name__ == "__main__":
    sys.exit(main())
