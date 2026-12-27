#!/usr/bin/env python3
"""Recompute the DOTA_SDK_API_TABLE pin (abi_autogen.hpp kApiPin/kApiCount).

Method mirrors the C++: seed_i = FNV-1a("ret|name|args") with C
stringification whitespace rules (each whitespace run -> one space, ends
stripped), pin = FNV-1a fold over seeds in table order.
Usage: python3 tools/pin_check.py [--expect PIN COUNT]
"""

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]


def fnv1a(data: bytes) -> int:
    h = 2166136261
    for b in data:
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def parse_table(text: str):
    # Line splicing first (backslash-newline removed before anything else).
    text = re.sub(r"\\\n", "", text)
    # Comments become one space (they can sit inside X args).
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    rows = []
    for m in re.finditer(r"(?<![A-Za-z0-9_])X\(", text):
        i = m.end()
        depth = 1
        parts, cur = [], ""
        while depth > 0 and i < len(text):
            c = text[i]
            if c == "(":
                depth += 1
                cur += c
            elif c == ")":
                depth -= 1
                if depth == 0:
                    break
                cur += c
            elif c == "," and depth == 1:
                parts.append(cur)
                cur = ""
            else:
                cur += c
            i += 1
        parts.append(cur)
        if len(parts) != 3:
            raise SystemExit(f"cannot split X row: {text[m.start():m.start()+120]!r}")
        norm = lambda s: re.sub(r"\s+", " ", s).strip()
        rows.append((norm(parts[0]), norm(parts[1]), norm(parts[2])))
    return rows


def main() -> int:
    rows = parse_table(
        (REPO / "sdk/include/dota/detail/bridge_def.hpp").read_text())
    seeds = [fnv1a(f"{r}|{n}|{a}".encode()) for r, n, a in rows]
    pin = 2166136261
    for s in seeds:
        pin ^= s
        pin = (pin * 16777619) & 0xFFFFFFFF
    print(f"pin=0x{pin:08X} count={len(rows)}")
    if "--expect" in sys.argv:
        k = sys.argv.index("--expect")
        want_pin = int(sys.argv[k + 1], 16)
        want_n = int(sys.argv[k + 2])
        if pin != want_pin or len(rows) != want_n:
            print(f"FAIL: want 0x{want_pin:08X}/{want_n}")
            return 1
        print("ok: matches")
    return 0


if __name__ == "__main__":
    sys.exit(main())
