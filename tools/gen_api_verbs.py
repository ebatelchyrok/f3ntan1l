#!/usr/bin/env python3
"""SAM-164 (plan_v3 K-05): verb-descriptor generator + snapshot gate.

Single source is sdk/include/dota/detail/bridge_def.hpp: the
DOTA_SDK_API_TABLE X rows (with [Group:X] banners) plus trailing
DOTA_VERB(level, cap, cost) annotations (defaults: Unmarked/None/Normal).
This script merges them into ONE table,
sdk/include/dota/detail/api_verbs_gen.hpp (name, group, level, cap, since,
cost), which is the snapshot: any row change is a visible diff.
--check also enforces the AGENTS.md p.4 bump rule: when the descriptors
differ from the merge-base with the integration branch,
kCurrentApiVersion must differ too (the ABI pin gate in
verify_sdk_production.py only hashes ret|name|args, so it is blind to
level/cap/cost changes — this gate covers them).

  python tools/gen_api_verbs.py              # regenerate the header
  python tools/gen_api_verbs.py --check      # fresh snapshot + bump when changed
  python tools/gen_api_verbs.py --self-test  # synthetic cases must pass
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BRIDGE = REPO / "sdk" / "include" / "dota" / "detail" / "bridge_def.hpp"
AUTO = REPO / "sdk" / "include" / "dota" / "detail" / "abi_autogen.hpp"
OUT = REPO / "sdk" / "include" / "dota" / "detail" / "api_verbs_gen.hpp"

LEVELS = ("Unmarked", "Any", "ReadPhase", "Game", "Draw", "Raw")
COSTS = ("Trivial", "Cheap", "Normal", "Heavy")
CAPS = {
    "None": "0",
    "kCapRaw": "dota::coff::kCapRaw",
    "kCapNet": "dota::coff::kCapNet",
    "kCapServices": "dota::coff::kCapServices",
    "kCapOrders": "dota::coff::kCapOrders",
    "kCapUserOrders": "dota::coff::kCapUserOrders",
    "kCapIntercept": "dota::coff::kCapIntercept",
    "kCapOverride": "dota::coff::kCapOverride",
    "kCapDraw": "dota::coff::kCapDraw",
    "kCapFiles": "dota::coff::kCapFiles",
}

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


def _parse_version(text: str) -> int | None:
    m = re.search(r"kCurrentApiVersion\s*=\s*(0[xX][0-9A-Fa-f']+)", text)
    if not m:
        return None
    return int(m.group(1).replace("'", ""), 16)


_BASE_REFS = ("origin/dev", "origin/master", "dev", "master")


def _git_show(rev: str, rel: str) -> str | None:
    try:
        r = subprocess.run(["git", "show", f"{rev}:{rel}"], cwd=REPO,
                           capture_output=True, timeout=30)
    except (OSError, subprocess.SubprocessError):
        return None
    if r.returncode != 0:
        return None
    return r.stdout.decode("utf-8", errors="replace")


def base_descriptors():
    """(rows, groups, version) from the merge-base with the integration branch.

    Returns (None, None, None, reason) when no base is resolvable or the
    base table does not parse — the bump gate is then skipped (same degrade
    as the ABI pin gate in verify_sdk_production.py).
    """
    base_rev = None
    for ref in _BASE_REFS:
        try:
            b = subprocess.run(["git", "merge-base", "HEAD", ref], cwd=REPO,
                               capture_output=True, timeout=30)
        except (OSError, subprocess.SubprocessError):
            continue
        if b.returncode != 0:
            continue
        base_rev = b.stdout.decode("utf-8", errors="replace").strip()
        if base_rev:
            break
    if not base_rev:
        return None, None, None, "no integration-branch base found"
    bridge_rel = "sdk/include/dota/detail/bridge_def.hpp"
    auto_rel = "sdk/include/dota/detail/abi_autogen.hpp"
    bridge_text = _git_show(base_rev, bridge_rel)
    auto_text = _git_show(base_rev, auto_rel)
    if bridge_text is None or auto_text is None:
        return None, None, None, f"base {base_rev[:12]} lacks the ABI headers"
    try:
        rows, groups = parse_table(bridge_text)
    except ValueError as e:
        return None, None, None, f"base table does not parse ({e})"
    return rows, groups, _parse_version(auto_text), base_rev[:12]


def check_descriptor_bump(cur_rows, cur_groups, cur_ver, base_rows,
                          base_groups, base_ver) -> str | None:
    """None when ok; error text when descriptors changed without a bump."""
    if (cur_rows, cur_groups) == (base_rows, base_groups):
        return None
    if cur_ver is None or base_ver is None:
        return ("verb descriptors changed but kCurrentApiVersion is "
                "unreadable here or at the base — bump kCurrentApiVersion "
                "(AGENTS.md p.4)")
    if cur_ver == base_ver:
        return ("verb descriptors changed without kCurrentApiVersion bump "
                f"(version still 0x{cur_ver:08X}) — bump kCurrentApiVersion "
                "(AGENTS.md p.4)")
    return None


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
    # Merge SAM-174 + SAM-158: 572 (dev, SAM-164) + 10 хвостовых
    # [Group:Memory] вербов SAM-174 + Jobs_PoolStats appendix SAM-158 = 584.
    # SAM-179: +8 Appendix [Group:Runtime] вербов (Io_*/Timer_*) = 592.
    # Merge SAM-163 + SAM-174 + SAM-158: 572 (dev, SAM-164) +
    # Jobs_PoolStats appendix SAM-158 + 11 Memory appendix SAM-174
    # (dev, индексы 573-583) + 3 Jobs appendix SAM-163 (584-586) = 587.
    # Merge SAM-179 + dev SAM-163 (this merge, union): 584 + 3 Jobs (584-586)
    # + 8 Runtime (Io_*/Timer_*, 587-594) = 595.
    # SAM-179 review round 2: +3 хоткей-верба Appendix [Group:Runtime]
    # (Menu_GetHotkeyVk/Mode/SetHotkey, 595-597) = 598.
    # SAM-191: +1 Appendix [Group:Arch] верб (Supervision_ReportComponentFault,
    # 598) = 599.
    # SAM-195: +2 Appendix [Group:Jobs] верба (Exec_EnqueueGame/Pool,
    # 599-600) = 601.
    # SAM-195 round 2: +1 Appendix [Group:Jobs] верб (Exec_EnqueueIdle,
    # 601) = 602.
    # SAM-216: -1 верб Watchdog_SetBudgetUs (понятие бюджетов удалено,
    # Q-30) = 601.
    # SAM-217: +1 Appendix [Group:Inspector] верб (Inspector_PublishTaskStack,
    # 601) = 602.
    # SAM-31: +1 Appendix [Group:Umbrella] верб (Trackers_GetLastDamage,
    # 602) = 603.
    # SAM-34: +4 Appendix [Group:Umbrella] verbs (Events_PostPing/
    # Events_CopyPings/Events_CopySounds/Sound_Play, 603) = 607.
    check(len(rows) == 607, "count", f"{len(rows)}")
    check("Mem_ReadGuarded" in by_name, "unsafe-present")
    r = by_name.get("Mem_ReadGuarded", ("", "", "", "", ""))
    check(r[1] == "Unsafe" and r[2] == "Raw" and r[3] == "kCapRaw"
          and r[4] == "Heavy", "unsafe-meta", f"{r}")
    r = by_name.get("Order_Submit", ("", "", "", "", ""))
    # SAM-175 round-1: Order_Submit is gated on kCapOrders (user refusal
    # must deny the import); Game level unchanged.
    check(r[2] == "Game" and r[3] == "kCapOrders", "order-meta", f"{r}")
    r = by_name.get("Service_Query", ("", "", "", "", ""))
    check(r[3] == "kCapServices", "service-meta", f"{r}")
    r = by_name.get("Net_InterceptPacket", ("", "", "", "", ""))
    check(r[3] == "kCapNet", "intercept-meta", f"{r}")
    r = by_name.get("Hook_Subscribe", ("", "", "", "", ""))
    # SAM-175: Hook_Subscribe is ungated (cap None) — every plugin's own
    # ticks/draw arrive through it; middleware power is denied at subscribe
    # time by topic (IsLifecycleTopic), injection stays gated on
    # Hook_Publish/kCapIntercept. Suite SAM-175 asserts cap_of == 0.
    check(r[3] == "None", "hook-meta", f"{r}")
    # SAM-189 wave-1: Engine_IsInGame is inventoried (Game); the default
    # case now uses a wave-2 remainder verb (Mem_Alloc: per-plugin heap).
    r = by_name.get("Engine_IsInGame", ("", "", "", "", ""))
    check(r[1] == "Engine" and r[2] == "Game" and r[3] == "None",
          "wave1-engine", f"{r}")
    r = by_name.get("Mem_Alloc", ("", "", "", "", ""))
    check(r[2] == "Unmarked" and r[3] == "None" and r[4] == "Normal",
          "defaults", f"{r}")
    r = by_name.get("Unsafe_LedgerCount", ("", "", "", "", ""))
    check(r[2] == "Any" and r[3] == "kCapRaw", "ledger-observer-meta", f"{r}")
    r = by_name.get("Unsafe_LedgerAt", ("", "", "", "", ""))
    check(r[2] == "Any" and r[3] == "kCapRaw", "ledger-at-meta", f"{r}")
    check(all(g in groups for _, g, _, _, _ in rows), "groups-known")
    # Bump gate: any descriptor drift (level/cap/cost/group/since/new verb)
    # without a kCurrentApiVersion change must fail.
    b0_rows = [("A", "G", "Game", "None", "Normal")]
    b0_groups = {"G": (30, 0)}
    b_level = [("A", "G", "Raw", "kCapRaw", "Normal")]
    b_cost = [("A", "G", "Game", "None", "Heavy")]
    b_moved = [("A", "H", "Game", "None", "Normal")]
    b_appended = b0_rows + [("B", "G", "Game", "None", "Normal")]
    b_minor = {"G": (30, 1)}
    cur_ver = _parse_version(AUTO.read_text(encoding="utf-8")) or 0x001E0000
    check(check_descriptor_bump(b0_rows, b0_groups, 0x1E0000,
                                b0_rows, b0_groups, 0x1E0000) is None,
          "bump-same-ok")
    # Real-drift case (not synthetic tuples): flip one real descriptor
    # in-memory; the gate must flag it without a version change.
    drifted = [r for r in rows]
    oi = next(i for i, r in enumerate(drifted) if r[0] == "Order_Submit")
    drifted[oi] = (drifted[oi][0], drifted[oi][1], "Raw", "kCapRaw",
                   drifted[oi][4])
    check(check_descriptor_bump(drifted, groups, cur_ver,
                                rows, groups, cur_ver) is not None,
          "bump-real-drift-without-bump")
    check(check_descriptor_bump(drifted, groups, cur_ver + 0x10000,
                                rows, groups, cur_ver) is None,
          "bump-real-drift-with-bump-ok")
    for what, br, bg in (("bump-level", b_level, b0_groups),
                         ("bump-cost", b_cost, b0_groups),
                         ("bump-group", b_moved, {**b0_groups, "H": (30, 0)}),
                         ("bump-append", b_appended, b0_groups),
                         ("bump-since", b0_rows, b_minor)):
        check(check_descriptor_bump(br, bg, 0x1E0000,
                                    b0_rows, b0_groups, 0x1E0000) is not None,
              what + "-without-bump")
    check(check_descriptor_bump(b_level, b0_groups, 0x1F0000,
                                b0_rows, b0_groups, 0x1E0000) is None,
          "bump-with-bump-ok")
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
        base_rows, base_groups, base_ver, base_note = base_descriptors()
        if base_rows is None:
            print(f"ok api-verbs-check: {len(rows)} verbs, snapshot is fresh "
                  f"({base_note}, bump gate skipped)")
            return 0
        cur_ver = _parse_version(AUTO.read_text(encoding="utf-8"))
        err = check_descriptor_bump(rows, groups, cur_ver, base_rows,
                                    base_groups, base_ver)
        if err is not None:
            print(f"api-verbs-check FAIL: {err} (base {base_note})")
            return 1
        print(f"ok api-verbs-check: {len(rows)} verbs, snapshot is fresh, "
              f"descriptors match base {base_note} or version bumped")
        return 0
    OUT.write_text(rendered, encoding="utf-8", newline="\n")
    print(f"api-verbs: wrote {OUT} ({len(rows)} verbs)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
