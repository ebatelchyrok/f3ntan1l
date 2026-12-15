#!/usr/bin/env python3
"""SAM-160 (plan_v3 V-02): ABI group <-> table-banner consistency gate.

Parses sdk/include/dota/detail/bridge_def.hpp and checks:

  * every DOTA_ABI_GROUPS row has >= 1 [Group:X]-tagged banner section in
    DOTA_SDK_API_TABLE, and every tag names a known row ("one row per
    banner", machine-checked);
  * tagged sections follow the group order (a group may own several
    consecutive sections; interleaving is an error), except that the final
    section may repeat an earlier group as the append-only tail (new verbs
    land at the table end so base-built plugins keep their indices);
  * every group major equals kAbiReleaseMajor (one ABI major);
  * against the base revision (merge-base with origin/master etc., same
    refs as verify_sdk_production.py): a group whose verb count grew must
    have bumped its minor, and no group may lose verbs (removal = major,
    which is frozen). Without a readable base only the in-tree checks run.
  * SAM-158 round-2: trailing `Appendix [Group:X]` lines attribute
    physically-last verbs to their logical group without opening an
    ordered section (physical append-only for legacy same-major plugins
    vs group attribution for minor bumps are tracked separately).

Usage:
  python tools/check_abi_groups.py              # gate over the tree
  python tools/check_abi_groups.py --self-test  # synthetic cases must fail
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BRIDGE = REPO / "sdk" / "include" / "dota" / "detail" / "bridge_def.hpp"

GROUP_RE = re.compile(r"G\(\s*([A-Za-z_]\w*)\s*,\s*(\d+)\s*,\s*(\d+)\s*,"
                      r"\s*(\d+)\s*\)")
TAG_RE = re.compile(r"\[Group:([A-Za-z_]\w*)\]")
VERB_RE = re.compile(r"^\s*X\(")
MAJOR_RE = re.compile(r"kAbiReleaseMajor\s*=\s*(\d+)")

BASE_REFS = ("origin/master", "origin/dev", "master", "dev")


def parse_table(text: str) -> tuple[list[tuple[str, int, int, int]],
                                     list[tuple[str, int]],
                                     dict[str, int]]:
    """Return (group rows, sections, appendix) where sections are
    (group, verb_count) in table order and appendix maps a group to the
    verbs attributed by trailing `Appendix [Group:X]` lines. Only the
    DOTA_SDK_API_TABLE macro body is scanned.

    An Appendix line closes the current ordered section without opening a
    new one: the following verbs count toward the named group (bump
    accounting) but take no position in the group order (they are
    physically last, so legacy same-major indices stay valid). Once an
    Appendix line was seen, a regular banner is an error — appendix verbs
    must stay physically last.
    """
    end = text.find("#define DOTA_ABI_GROUPS")
    if end < 0:
        raise ValueError("bridge_def.hpp: table/group region not found")
    # SAM-158 round-3: scan only the macro body (the #define line plus its
    # backslash-continuation lines, up to and including the first
    # non-continuation line). Explanatory `//` comments between the table
    # end and DOTA_ABI_GROUPS are not table content: a literal `Appendix
    # [Group:X]` placeholder there must not parse as an appendix group.
    lines = text.splitlines()
    start_idx = next(
        (i for i, ln in enumerate(lines) if "#define DOTA_SDK_API_TABLE" in ln),
        -1,
    )
    end_idx = next(
        (i for i, ln in enumerate(lines) if "#define DOTA_ABI_GROUPS" in ln),
        -1,
    )
    if start_idx < 0 or end_idx < 0 or end_idx < start_idx:
        raise ValueError("bridge_def.hpp: table/group region not found")
    body: list[str] = []
    for ln in lines[start_idx:end_idx]:
        body.append(ln)
        if len(body) > 1 and not ln.rstrip().endswith("\\"):
            break
    region = "\n".join(body)
    groups = [(m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4)))
              for m in GROUP_RE.finditer(text[end:])]
    sections: list[tuple[str, int]] = []
    appendix: dict[str, int] = {}
    cur: str | None = None
    count = 0
    app_group: str | None = None
    for line in region.splitlines():
        tag = TAG_RE.search(line)
        if tag:
            if "Appendix" in line:
                if cur is not None:
                    sections.append((cur, count))
                    cur, count = None, 0
                app_group = tag.group(1)
                appendix.setdefault(app_group, 0)
                continue
            if app_group is not None:
                raise ValueError("bridge_def.hpp: [Group:X] banner after an "
                                 "Appendix line (appendix verbs must stay "
                                 "physically last)")
            if cur is not None:
                sections.append((cur, count))
            cur, count = tag.group(1), 0
            continue
        if VERB_RE.match(line):
            if app_group is not None:
                appendix[app_group] += 1
            elif cur is None:
                raise ValueError("bridge_def.hpp: verb before first "
                                 "[Group:X] banner")
            else:
                count += 1
    if cur is not None:
        sections.append((cur, count))
    return groups, sections, appendix


def check_mapping(groups: list[tuple[str, int, int, int]],
                  sections: list[tuple[str, int]],
                  appendix: dict[str, int] | None = None) -> list[str]:
    errors = []
    order = [g[0] for g in groups]
    pos = {name: i for i, name in enumerate(order)}
    for tag, _ in sections:
        if tag not in pos:
            errors.append(f"[Group:{tag}] names no DOTA_ABI_GROUPS row "
                          f"(add the row or fix the banner tag)")
    for name in order:
        if not any(tag == name for tag, _ in sections):
            errors.append(f"group {name} has no [Group:{name}] banner "
                          f"section (one row per banner)")
    for name in (appendix or {}):
        if name not in pos:
            errors.append(f"Appendix [Group:{name}] names no DOTA_ABI_GROUPS "
                          f"row (add the row or fix the appendix tag)")
    # SAM-174 round 2: exactly one trailing append-only repeat is allowed:
    # the final section may repeat an earlier group (new verbs land at the
    # table end so base-built plugins keep their indices; the repeat still
    # names a known group and still grows that group's count, so the
    # minor-bump rule below keeps applying). Anything before the tail must
    # stay consecutive in group order. Coexists with the Jobs appendix above
    # (Merge SAM-174 + SAM-158): the Memory tail is the last ordered section,
    # the appendix stays physically last without taking an order position.
    tail_repeat = (
        len(sections) > 1
        and sections[-1][0] in {tag for tag, _ in sections[:-1]}
    )
    checked = sections[:-1] if tail_repeat else sections
    last = -1
    for tag, _ in checked:
        if tag not in pos:
            continue
        if pos[tag] < last:
            errors.append(f"[Group:{tag}] section interleaves earlier "
                          f"groups (keep each group's sections consecutive "
                          f"in table order; only the final section may "
                          f"repeat an earlier group as the append-only tail)")
            break
        last = pos[tag]
    return errors


def check_major(groups: list[tuple[str, int, int, int]],
                text: str) -> list[str]:
    errors = []
    m = MAJOR_RE.search(text)
    if not m:
        return ["kAbiReleaseMajor literal not found"]
    release = int(m.group(1))
    for name, major, _minor, _patch in groups:
        if major != release:
            errors.append(f"group {name} major {major} != release major "
                          f"{release} (host supports exactly one ABI major)")
    return errors


def group_counts(sections: list[tuple[str, int]],
                 appendix: dict[str, int] | None = None) -> dict[str, int]:
    out: dict[str, int] = {}
    for tag, count in sections:
        out[tag] = out.get(tag, 0) + count
    for tag, count in (appendix or {}).items():
        out[tag] = out.get(tag, 0) + count
    return out


def check_bump(base_groups: list[tuple[str, int, int, int]],
               base_sections: list[tuple[str, int]],
               groups: list[tuple[str, int, int, int]],
               sections: list[tuple[str, int]],
               base_appendix: dict[str, int] | None = None,
               appendix: dict[str, int] | None = None) -> list[str]:
    """A group that gained verbs must have bumped its minor; no group may
    lose verbs (removal = major change, and the release major is frozen).
    Appendix verbs count toward their logical group on both sides."""
    errors = []
    base_count = group_counts(base_sections, base_appendix)
    cur_count = group_counts(sections, appendix)
    base_minor = {g[0]: g[2] for g in base_groups}
    cur_minor = {g[0]: g[2] for g in groups}
    for name, now in sorted(cur_count.items()):
        was = base_count.get(name, 0)
        if now > was and cur_minor.get(name, 0) <= base_minor.get(name, 0):
            errors.append(
                f"group {name} grew {was}->{now} verbs without a minor "
                f"bump (append under its banner + bump {name} minor in "
                f"DOTA_ABI_GROUPS)")
        if now < was:
            errors.append(
                f"group {name} lost verbs ({was}->{now}): removal is a "
                f"major change, and the release major is frozen (append "
                f"only)")
    return errors


def base_text() -> str | None:
    try:
        repo = subprocess.run(
            ["git", "merge-base", "HEAD", *BASE_REFS],
            cwd=REPO, capture_output=True, timeout=30, text=True)
    except (OSError, subprocess.SubprocessError):
        return None
    if repo.returncode != 0:
        return None
    rev = repo.stdout.strip().splitlines()
    if not rev:
        return None
    # merge-base with several refs prints one hash; take the first line.
    try:
        r = subprocess.run(
            ["git", "show", f"{rev[0]}:sdk/include/dota/detail/bridge_def.hpp"],
            cwd=REPO, capture_output=True, timeout=30)
    except (OSError, subprocess.SubprocessError):
        return None
    if r.returncode != 0:
        return None
    return r.stdout.decode("utf-8", errors="replace")


def run_gate() -> int:
    text = BRIDGE.read_text(encoding="utf-8")
    try:
        groups, sections, appendix = parse_table(text)
    except ValueError as e:
        print(f"check-abi-groups FAILED: {e}")
        return 1
    errors = check_mapping(groups, sections, appendix) + check_major(groups,
                                                                     text)
    base = base_text()
    if base is None:
        print("check-abi-groups: no base revision readable, "
              "minor-bump check skipped")
    else:
        try:
            base_groups, base_sections, base_appendix = parse_table(base)
            errors += check_bump(base_groups, base_sections, groups, sections,
                                 base_appendix, appendix)
        except ValueError as e:
            errors.append(f"base revision unparseable: {e}")
    if errors:
        print(f"check-abi-groups FAILED: {len(errors)} problem(s):")
        for e in errors:
            print("  " + e)
        return 1
    verbs = sum(c for _, c in sections) + sum(appendix.values())
    extra = f", appendix {appendix}" if appendix else ""
    print(f"check-abi-groups OK ({len(groups)} groups, {len(sections)} "
          f"tagged sections, {verbs} verbs{extra})")
    return 0


def self_test() -> int:
    failures = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        failures += not cond

    head = "#define DOTA_SDK_API_TABLE(X) \\\n"
    tail = "#define DOTA_ABI_GROUPS(G) \\\n  G(Memory, 29, 0, 0) \\\n  G(Units, 29, 0, 0)\n"

    def table(sections: str) -> str:
        return head + sections + tail

    def rows(text: str):
        return parse_table(text)

    good = table("  /* [Group:Memory] mem */ \\\n"
                 "  X(void *, Mem_Alloc, (size_t n)) \\\n"
                 "  /* [Group:Units] units */ \\\n"
                 "  X(void, Heroes_Foo, ()) \\\n")
    g, s, a = rows(good)
    check(check_mapping(g, s, a) == [], "mapping-good", f"{(g, s, a)}")

    unknown = table("  /* [Group:Nope] x */ \\\n"
                    "  X(void, Foo, ()) \\\n")
    g, s, a = rows(unknown)
    check(any("no DOTA_ABI_GROUPS row" in e for e in check_mapping(g, s, a)),
          "unknown-tag", f"{check_mapping(g, s, a)}")

    missing = table("  /* [Group:Memory] mem */ \\\n"
                    "  X(void *, Mem_Alloc, (size_t n)) \\\n")
    g, s, a = rows(missing)
    check(any("no [Group:Units]" in e for e in check_mapping(g, s, a)),
          "missing-section", f"{check_mapping(g, s, a)}")

    interleaved = table(
        "  /* [Group:Units] u1 */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n"
        "  /* [Group:Memory] m */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] u2 */ \\\n"
        "  X(void, Heroes_Bar, ()) \\\n")
    g, s, a = rows(interleaved)
    check(any("interleaves" in e for e in check_mapping(g, s, a)),
          "order", f"{check_mapping(g, s, a)}")

    appendix_ok = table(
        "  /* [Group:Memory] mem */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n"
        "  /* Appendix [Group:Memory] late verb, physically last */ \\\n"
        "  X(void, Mem_Bar, ()) \\\n")
    g, s, a = rows(appendix_ok)
    check(check_mapping(g, s, a) == [], "appendix-good",
          f"{(g, s, a)} {check_mapping(g, s, a)}")
    check(a == {"Memory": 1}, "appendix-attribution", f"{a}")
    check(group_counts(s, a) == {"Memory": 2, "Units": 1},
          "appendix-counts", f"{group_counts(s, a)}")

    g2, s2, _ = rows(good)
    check(any("no DOTA_ABI_GROUPS row" in e
              for e in check_mapping(g2, s2, {"Nope": 1})),
          "appendix-unknown-tag",
          f"{check_mapping(g2, s2, {'Nope': 1})}")

    banner_after_appendix = table(
        "  /* [Group:Memory] m */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* Appendix [Group:Memory] late */ \\\n"
        "  X(void, Mem_Bar, ()) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n")
    try:
        rows(banner_after_appendix)
        check(False, "banner-after-appendix", "no error raised")
    except ValueError:
        check(True, "banner-after-appendix")

    app_base = ([("Units", 29, 2, 0)], [("Units", 1)])
    app_cur = ([("Units", 29, 2, 0)], [("Units", 1)])
    check(any("without a minor bump" in e
              for e in check_bump(app_base[0], app_base[1], app_cur[0],
                                  app_cur[1], None, {"Units": 1})),
          "appendix-bump-required",
          f"{check_bump(app_base[0], app_base[1], app_cur[0], app_cur[1], None, {'Units': 1})}")
    app_cur_bumped = ([("Units", 29, 3, 0)], [("Units", 1)])
    check(check_bump(app_base[0], app_base[1], app_cur_bumped[0],
                      app_cur_bumped[1], None, {"Units": 1}) == [],
          "appendix-bump-done",
          f"{check_bump(app_base[0], app_base[1], app_cur_bumped[0], app_cur_bumped[1], None, {'Units': 1})}")

    # SAM-158 round-3: an explanatory `//` comment AFTER the macro body
    # (no trailing backslash) containing a literal Appendix placeholder
    # must be ignored — it is not table content.
    outside_comment = table(
        "  /* [Group:Memory] mem */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ())\n"
        "  // a verb whose group banner is not last goes last as "
        "`Appendix [Group:X]` (placeholder, not a banner)\n")
    g, s, a = rows(outside_comment)
    check("X" not in a, "appendix-placeholder-outside-macro-ignored",
          f"{(g, s, a)}")
    check(check_mapping(g, s, a) == [], "outside-comment-mapping-clean",
          f"{check_mapping(g, s, a)}")

    # SAM-158 round-3: the real bridge_def.hpp must parse without a phantom
    # `X` appendix group from its explanatory comment.
    try:
        real_text = BRIDGE.read_text(encoding="utf-8")
        rg, rs, ra = parse_table(real_text)
        check("X" not in ra, "real-file-no-phantom-appendix", f"{ra}")
        check(not any("[Group:X]" in e for e in check_mapping(rg, rs, ra)),
              "real-file-no-X-mapping-error",
              f"{check_mapping(rg, rs, ra)}")
    except OSError as e:
        check(False, "real-file-readable", str(e))

    tail_repeat = table(
        "  /* [Group:Memory] mem */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n"
        "  /* [Group:Memory] tail */ \\\n"
        "  X(void *, Mem_AllocTagged, (size_t n)) \\\n")
    g, s, a = rows(tail_repeat)
    check(check_mapping(g, s, a) == [], "tail-repeat-ok",
          f"{check_mapping(g, s, a)}")

    double_tail = table(
        "  /* [Group:Memory] mem */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n"
        "  /* [Group:Memory] tail1 */ \\\n"
        "  X(void *, Mem_AllocTagged, (size_t n)) \\\n"
        "  /* [Group:Memory] tail2 */ \\\n"
        "  X(void, Mem_FreeGuarded, (void *p)) \\\n")
    g, s, a = rows(double_tail)
    check(any("interleaves" in e for e in check_mapping(g, s, a)),
          "double-tail", f"{check_mapping(g, s, a)}")

    # Merge SAM-174 + SAM-158: Memory tail (ordered repeat) plus a Jobs
    # appendix (physically last, no order position) coexist.
    tail_plus_appendix = table(
        "  /* [Group:Memory] mem */ \\\n"
        "  X(void *, Mem_Alloc, (size_t n)) \\\n"
        "  /* [Group:Units] units */ \\\n"
        "  X(void, Heroes_Foo, ()) \\\n"
        "  /* [Group:Memory] tail */ \\\n"
        "  X(void *, Mem_AllocTagged, (size_t n)) \\\n"
        "  /* Appendix [Group:Units] late verb, physically last */ \\\n"
        "  X(void, Heroes_Bar, ()) \\\n")
    g, s, a = rows(tail_plus_appendix)
    check(check_mapping(g, s, a) == [], "tail-plus-appendix-ok",
          f"{(g, s, a)} {check_mapping(g, s, a)}")
    check(a == {"Units": 1}, "tail-plus-appendix-attribution", f"{a}")

    base = ([("Units", 29, 2, 0)], [("Units", 1)])
    grown_same = ([("Units", 29, 2, 0)], [("Units", 2)])
    grown_bumped = ([("Units", 29, 3, 0)], [("Units", 2)])
    shrunk = ([("Units", 29, 2, 0)], [("Units", 0)])
    check(any("without a minor bump" in e
              for e in check_bump(base[0], base[1], *grown_same)),
          "bump-required", f"{check_bump(base[0], base[1], *grown_same)}")
    check(check_bump(base[0], base[1], *grown_bumped) == [],
          "bump-done", f"{check_bump(base[0], base[1], *grown_bumped)}")
    check(any("lost verbs" in e
              for e in check_bump(base[0], base[1], *shrunk)),
          "removal", f"{check_bump(base[0], base[1], *shrunk)}")

    bad_major = ([("Units", 30, 0, 0)],
                 "inline constexpr std::uint16_t kAbiReleaseMajor = 29;")
    check(any("one ABI major" in e
              for e in check_major(bad_major[0], bad_major[1])),
          "major", f"{check_major(bad_major[0], bad_major[1])}")

    verbs_before_banner = ("#define DOTA_SDK_API_TABLE(X) \\\n"
                           "  X(void, Foo, ()) \\\n"
                           + tail)
    try:
        rows(verbs_before_banner)
        check(False, "verb-before-banner", "no error raised")
    except ValueError:
        check(True, "verb-before-banner")

    print("self-test: " + ("OK" if failures == 0 else f"{failures} FAILED"))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    return run_gate()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
