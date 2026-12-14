#!/usr/bin/env python3
"""G-macro: AGENTS.md section 5 (Zero Syntactic User Macros) as a CI gate.

Scope: sdk/include/{dota,fn,sdk}/** (without generated/ and detail/ segments:
the ABI X-macro registry lives in detail/) and plugins/*.{cpp,hpp}.

Fails when
  * a NEW function-like `#define NAME(` appears outside ALLOWLIST;
  * a removed syntax macro (DOTA_ZONE_*, FN_ONCE_EVERY, NX_ONCE_EVERY, FN_CAT,
    FN_TRY, FN_LET, FN_DEFER, DOTA_CONCAT) is defined or used again;
  * an ALLOWLIST entry no longer matches anything (stale debt must be deleted).

Usage:
  python tools/check/macro_gate.py              # gate over the tree
  python tools/check/macro_gate.py --self-test  # the gate must flag its own bad samples
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
SCAN_DIRS = [REPO / "sdk/include/dota", REPO / "sdk/include/fn", REPO / "sdk/include/sdk", REPO / "plugins"]
SKIP_SEGMENTS = {"generated", "detail"}
SUFFIXES = {".hpp", ".cpp"}

# (path, macro) -> reason. Debt entries carry the task that removes them.
ALLOWLIST = {
    ("sdk/include/fn/crt.hpp", "FN_ASSERT"): "diagnostic assert (AGENTS.md section 5)",
    ("sdk/include/fn/crt.hpp", "NX_ASSERT"): "legacy alias of FN_ASSERT",
    ("sdk/include/dota/menu_and_callbacks.hpp", "DOTA_SCRIPT"): "plugin registration",
    ("sdk/include/dota/menu_and_callbacks.hpp", "DOTA_HERO_SCRIPT"): "plugin registration",
    ("sdk/include/dota/menu_and_callbacks.hpp", "DOTA_DECLARE_PLUGIN"): "plugin registration",
    ("sdk/include/sdk/foundation.hpp", "SDK_ENSURE"): "debt P1-D4: replace with FN_ASSERT",
    ("sdk/include/dota/entities.hpp", "DOTA_NPC_SCHEMA_READ_ID"): "debt P1-D4: template ReadNpc<T, Member, Id>",
    ("sdk/include/dota/core_entities.hpp", "DOTA_ITEM_COMMON_METHODS"): "debt P1-D4: CRTP ItemCommon<D>",
}

DEFINE_FN = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\(")
REMOVED = re.compile(r"\b(DOTA_ZONE_\w+|FN_ONCE_EVERY|NX_ONCE_EVERY|FN_CAT|FN_TRY|FN_LET|FN_DEFER|DOTA_CONCAT\w*)\b")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def files():
    for base in SCAN_DIRS:
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.is_file() and p.suffix in SUFFIXES and not (SKIP_SEGMENTS & set(p.relative_to(REPO).parts)):
                yield p


def scan(rel: str, text: str, used: set):
    out = []
    for n, line in enumerate(strip_comments(text).splitlines(), 1):
        m = DEFINE_FN.match(line)
        if m:
            key = (rel, m.group(1))
            if key in ALLOWLIST:
                used.add(key)
            else:
                out.append(f"{rel}:{n}: function-like macro {m.group(1)}(): use constexpr/template/"
                           "std::source_location/fn::Defer (AGENTS.md section 5) or add a reviewed ALLOWLIST entry")
        r = REMOVED.search(line)
        if r:
            out.append(f"{rel}:{n}: removed syntax macro {r.group(1)} is back (AGENTS.md section 5)")
    return out


def run() -> list:
    used: set = set()
    problems = []
    for p in files():
        problems += scan(p.relative_to(REPO).as_posix(), p.read_text(encoding="utf-8", errors="replace"), used)
    for key in sorted(set(ALLOWLIST) - used):
        problems.append(f"{key[0]}: stale ALLOWLIST entry {key[1]} (macro is gone: delete the entry)")
    return problems


def self_test() -> int:
    bad = [
        "#define PROFILE_ZONE(name) ::dota::profiler::ScopedZone z(name)\n",
        "void f() { DOTA_ZONE_SCOPED(); }\n",
        "#define FN_ONCE_EVERY(sec) static int x\n",
    ]
    for i, text in enumerate(bad):
        if not scan(f"selftest/{i}.hpp", text, set()):
            print(f"macro_gate self-test FAILED: sample {i} was not flagged (blind gate)", file=sys.stderr)
            return 1
    if scan("selftest/ok.hpp", "#define SDK_TYPES_DEFINED 1\n// #define FOO(x) x\n", set()):
        print("macro_gate self-test FAILED: object-like macro / comment flagged", file=sys.stderr)
        return 1
    print("macro_gate self-test ok: bad samples fail, clean sample passes")
    return 0


def main(argv) -> int:
    if "--self-test" in argv:
        return self_test()
    problems = run()
    if problems:
        print("macro_gate FAILED:", file=sys.stderr)
        for p in problems:
            print("  - " + p, file=sys.stderr)
        return 1
    print("macro_gate ok: no new function-like or removed syntax macros")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
