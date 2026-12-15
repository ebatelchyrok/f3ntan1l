#!/usr/bin/env python3
"""SAM-164 (plan_v3 K-05): verb-descriptor generator + snapshot gate.

Single source is sdk/include/dota/detail/bridge_def.hpp: the
DOTA_SDK_API_TABLE X rows (with [Group:X] banners) plus trailing
DOTA_VERB(level, cap, cost) annotations (defaults: Unmarked/None/Normal).
This script merges them into ONE table,
sdk/include/dota/detail/api_verbs_gen.hpp (name, group, level, cap, since,
cost), which is the snapshot: any row change is a visible diff.

  python tools/gen_api_verbs.py              # regenerate the header
  python tools/gen_api_verbs.py --check      # fail when the header is stale
  python tools/gen_api_verbs.py --self-test  # synthetic cases must pass
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BRIDGE = REPO / "sdk" / "include" / "dota" / "detail" / "bridge_def.hpp"
OUT = REPO / "sdk" / "include" / "dota" / "detail" / "api_verbs_gen.hpp"

LEVELS = ("Unmarked", "Any", "ReadPhase", "Game", "Draw", "Raw")
COSTS = ("Trivial", "Cheap", "Normal", "Heavy")
CAPS = {"None": "0", "kCapRaw": "dota::coff::kCapRaw"}

TAG_RE = re.compile(r"\[Group:([A-Za-z_]\w*)\]")
GROUP_RE = re.compile(
    r"G\(\s*([A-Za-z_]\w*)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\)")
META_RE = re.compile(r"DOTA_VERB\s*\(\s*([A-Za-z_]\w*)\s*,"
                     r"\s*([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\)")


def parse_table(text: str):
    """Return (rows, groups): rows are (name, group, level, cap, cost)."""
    start = text.find("#define DOTA_SDK_API_TABLE")
    end = text.find("#define DOTA_ABI_GROUPS")
    if start < 0 or end < 0 or end < start:
        raise ValueError("bridge_def.hpp: table/group region not found")
    region = text[start:end]
    groups = {m.group(1): (int(m.group(2)), int(m.group(3)))
              for m in GROUP_RE.finditer(text[end:])}
    # First pass: rows in order with their DOTA_VERB annotation (if any).
    rows: list[tuple[str, str, str, str]] = []  # (name, level, cap, cost)
    for m in re.finditer(r"(?m)^[ \t]*X\(", region):
        i = m.end() - 1
        depth = 0
        j = i
        while j < len(region):
            ch = region[j]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if depth != 0:
            raise ValueError("unbalanced X(...) entry")
        inner = region[i + 1:j].replace("\\\r\n", "").replace("\\\n", "")
        parts: list[str] = []
        paren = angle = 0
        buf: list[str] = []
        for ch in inner:
            if ch == "(":
                paren += 1
            elif ch == ")":
                paren -= 1
            elif ch == "<":
                angle += 1
            elif ch == ">":
                angle -= 1
            if ch == "," and paren == 0 and angle == 0:
                parts.append("".join(buf))
                buf = []
            else:
                buf.append(ch)
        parts.append("".join(buf))
        if len(parts) != 3:
            raise ValueError("X(...) entry is not a (ret, name, args) triple: "
                             + inner.strip()[:80])
        name = re.sub(r"\s+", " ", parts[1]).strip()
        level, cap, cost = "Unmarked", "None", "Normal"
        # The annotation trails the row on the same line; stop at the next
        # X row and ignore //-comments (the DOTA_VERB doc comment below the
        # table mentions the macro with placeholder args).
        tail = region[j:j + 400]
        nxt = re.search(r"(?m)^[ \t]*X\(", tail[1:])
        tail = tail[: 1 + nxt.start()] if nxt else tail
        tail = re.sub(r"//[^\n]*", "", tail)
        mm = META_RE.search(tail)
        if mm:
            level, cap, cost = mm.group(1), mm.group(2), mm.group(3)
            if level not in LEVELS:
                raise ValueError(f"{name}: unknown level {level}")
            if cap not in CAPS:
                raise ValueError(f"{name}: unknown cap {cap}")
            if cost not in COSTS:
                raise ValueError(f"{name}: unknown cost {cost}")
        rows.append((name, level, cap, cost))
    # Second pass: groups in order ([Group:] banner sets the group).
    order: list[str] = []
    by_line_group: list[str] = []
    cur: str | None = None
    for ln in region.splitlines():
        m = TAG_RE.search(ln)
        if m:
            cur = m.group(1)
            continue
        m2 = re.match(r"^[ \t]*X\(\s*[^,]+,\s*([A-Za-z_]\w*)\s*,", ln)
        if m2 and cur is not None:
            order.append(m2.group(1))
            by_line_group.append(cur)
    if len(order) != len(rows):
        raise ValueError(f"row count mismatch: {len(order)} vs {len(rows)}")
    if [n for n, _, _, _ in rows] != order:
        raise ValueError("row order mismatch between passes")
    group_of = dict(zip(order, by_line_group))
    merged = [(n, group_of[n], lv, cp, co) for (n, lv, cp, co) in rows]
    for n, g, _lv, _cp, _co in merged:
        if not g:
            raise ValueError(f"verb {n} has no [Group:] banner")
        if g not in groups:
            raise ValueError(f"verb {n}: unknown group {g}")
    return merged, groups


def render(rows, groups) -> str:
    n_annot = sum(1 for r in rows if r[2] != "Unmarked" or r[3] != "None")
    out = []
    out.append("#pragma once")
    out.append("")
    out.append("// Auto-generated by tools/gen_api_verbs.py from")
    out.append("// sdk/include/dota/detail/bridge_def.hpp (X rows + [Group:]")
    out.append("// banners + DOTA_VERB annotations). DO NOT EDIT BY HAND; run")
    out.append("// `python tools/gen_api_verbs.py` and commit the diff. This")
    out.append(f"// file is the descriptor snapshot: {len(rows)} verbs,")
    out.append(f"// {n_annot} annotated, the rest defaults")
    out.append("// (level=Unmarked, cap=None, cost=Normal).")
    out.append("")
    out.append('#include "dota/detail/abi_autogen.hpp"')
    out.append('#include "dota/detail/api_verbs.hpp"')
    out.append("")
    out.append("namespace dota::abi {")
    out.append("")
    out.append("// One row per DOTA_SDK_API_TABLE entry, in table order.")
    out.append("inline constexpr ApiVerbDesc kApiVerbs[] = {")
    for name, group, level, cap, cost in rows:
        major, minor = groups[group]
        out.append(f'    {{"{name}", "{group}", '
                   f"ApiVerbLevel::{level}, {CAPS[cap]}, "
                   f"{major}, {minor}, ApiVerbCost::{cost}}},")
    out.append("};")
    out.append("")
    out.append("inline constexpr std::uint32_t kApiVerbCount =")
    out.append("    static_cast<std::uint32_t>(sizeof(kApiVerbs) / "
               "sizeof(kApiVerbs[0]));")
    out.append("static_assert(kApiVerbCount == ::dota::detail::kApiCount,")
    out.append('              "api_verbs_gen.hpp is stale: regenerate with '
               'tools/gen_api_verbs.py");')
    out.append("")
    out.append("// What: descriptor by verb name (import gate + diagnostics).")
    out.append("// Low-level: none. Cost: linear in verb count, load time only.")
    out.append("// Thread: any.")
    out.append("inline constexpr const ApiVerbDesc *FindVerbDesc(")
    out.append("    std::string_view name) noexcept {")
    out.append("  for (const ApiVerbDesc &d : kApiVerbs) {")
    out.append("    if (d.name == name)")
    out.append("      return &d;")
    out.append("  }")
    out.append("  return nullptr;")
    out.append("}")
    out.append("")
    out.append("} // namespace dota::abi")
    out.append("")
    return "\n".join(out)


def self_test() -> int:
    fails = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal fails
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        fails += not cond

    text = BRIDGE.read_text(encoding="utf-8")
    try:
        rows, groups = parse_table(text)
    except ValueError as e:
        print(f"FAIL self-test parse: {e}")
        return 1
    by_name = {r[0]: r for r in rows}
    check(len(rows) == 572, "count", f"{len(rows)}")
    check("Mem_ReadGuarded" in by_name, "unsafe-present")
    r = by_name.get("Mem_ReadGuarded", ("", "", "", "", ""))
    check(r[1] == "Unsafe" and r[2] == "Raw" and r[3] == "kCapRaw"
          and r[4] == "Heavy", "unsafe-meta", f"{r}")
    r = by_name.get("Order_Submit", ("", "", "", "", ""))
    check(r[2] == "Game" and r[3] == "None", "order-meta", f"{r}")
    r = by_name.get("Engine_IsInGame", ("", "", "", "", ""))
    check(r[2] == "Unmarked" and r[3] == "None" and r[4] == "Normal",
          "defaults", f"{r}")
    check(all(g in groups for _, g, _, _, _ in rows), "groups-known")
    try:
        parse_table(text.replace("DOTA_VERB(Raw, kCapRaw, Heavy)",
                                 "DOTA_VERB(Raw, kCapNope, Heavy)"))
        check(False, "bad-cap-rejected")
    except ValueError:
        check(True, "bad-cap-rejected")
    print("self-test: " + ("OK" if fails == 0 else f"{fails} FAILED"))
    return 1 if fails else 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    rows, groups = parse_table(BRIDGE.read_text(encoding="utf-8"))
    rendered = render(rows, groups)
    if "--check" in argv:
        if not OUT.is_file():
            print("api-verbs-check FAIL: header is missing, run "
                  "tools/gen_api_verbs.py")
            return 1
        cur = OUT.read_text(encoding="utf-8").replace("\r\n", "\n")
        if cur != rendered:
            print("api-verbs-check FAIL: descriptor snapshot drifted, run "
                  "tools/gen_api_verbs.py and commit the diff")
            return 1
        print(f"ok api-verbs-check: {len(rows)} verbs, snapshot is fresh")
        return 0
    OUT.write_text(rendered, encoding="utf-8", newline="\n")
    print(f"api-verbs: wrote {OUT} ({len(rows)} verbs)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
