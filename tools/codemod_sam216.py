#!/usr/bin/env python3
"""SAM-216 codemod (plan_v3 B3-24 wave 3): delete the old API, rewrite callers.

Mechanical, semantics-preserving rewrites from docs/api_migration.md (B3-2):

    World::Heroes()/Creeps()/LaneCreeps()/NeutralCreeps()/Towers()/
    Buildings()/Couriers()/OfClass()/ControllableUnits()
        -> ::dota::Entities::*            (identical bodies, same UnitStream)
    World::LocalHero()/World::Me()  -> ::dota::Heroes::GetLocal()
    World::Snapshot()               -> SnapshotAcquire() (identical body)
    World::Me<T>()                  -> GetLocal().As<T>() (hand-migrated, then deleted)
    World::EnemyHeroes()            -> deleted, had no callers
    nx::Sleeper                     -> fn::Sleeper   (nx is an alias of fn)
    .Health()/.MaxHealth()          -> .Hp()/.MaxHp() (short form calls long;
    Health() is deleted wave-wide, so concept probes such as
    `requires { u.Health(); }` (sdk/include/dota/pred.hpp) are rewritten too:
    no Health-only type can exist against the new SDK)

Everything else the task lists is NOT textual and is only detected, with a
hint printed per site (hand migration, listed in the SAM-216 report):
orders::OrderBuilder (draft::Submit/Ticket verbs; plugins migrated, the
struct stays as the Submit/Draft/Ticket transport core),
IsReady() (plan-canonical Ready() tightens semantics + collides with
Slot::IsReady, so receivers are verified by hand).
dota::dx is canonical opt-in sugar (dx.hpp: part of the typed API, not a
beginner track) and is never flagged. events:: transport stays under
dota::On by design (SAM-200). The World::Trees/Runes/Wards/... lists,
direct detail_q fetches and World::SoA were textual dead ends in earlier
waves; wave 3 finished them with same-type dota::q replacements, so they
moved from hints to DELETED_RES below.

Scope: plugins/, tests/fentanyl_sdk_tests.cpp, sdk/include (excluding
generated/ and detail/), ```cpp fences of docs/cookbook.md and
docs/plugin-authoring.md. Comments and string literals are never rewritten
(same masking discipline as tools/fix_api.py).

Usage:
    python3 tools/codemod_sam216.py --check    # fail on auto-pattern leftovers
    python3 tools/codemod_sam216.py --dry-run  # show diffs, write nothing
    python3 tools/codemod_sam216.py --apply    # rewrite in place
    python3 tools/codemod_sam216.py --self-test

Exit codes mirror tools/ir_diff/ir_diff.py: 0 ok, 1 usage, 2 IO.
"""

from __future__ import annotations

import argparse
import difflib
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]

CODE_ROOTS = [REPO / "plugins", REPO / "tests"]
SDK_ROOT = REPO / "sdk" / "include"
DOC_FILES = [REPO / "docs" / "cookbook.md", REPO / "docs" / "plugin-authoring.md"]
SKIP_SEGMENTS = {"generated", "detail"}
SKIP_FILES = {".selftest_stale.cpp", ".selftest_live.cpp"}

# One lexical pass: raw strings, strings, chars, comments, or plain code.
TOKEN_RE = re.compile(
    r'(?<![A-Za-z0-9_])(?:u8|u|U|L)?R"([^()\s\\]{0,16})\(.*?\)\1"'
    r'|"(?:[^"\\\n]|\\.)*"'
    r"|'(?:[^'\\\n]|\\.)*'"
    r"|//[^\n]*"
    r"|/\*.*?\*/",
    re.S,
)

# (pattern, replacement): applied in order, code spans only. Every rule maps
# to a body-identical canonical spelling (see module docstring).
AUTO_RULES: list[tuple[re.Pattern, str]] = [
    (re.compile(r"(?<![\w])World::Heroes\(\)"), "::dota::Entities::Heroes()"),
    (re.compile(r"(?<![\w])World::Creeps\(\)"), "::dota::Entities::Creeps()"),
    (re.compile(r"(?<![\w])World::LaneCreeps\(\)"), "::dota::Entities::LaneCreeps()"),
    (re.compile(r"(?<![\w])World::NeutralCreeps\(\)"),
     "::dota::Entities::NeutralCreeps()"),
    (re.compile(r"(?<![\w])World::Towers\(\)"), "::dota::Entities::Towers()"),
    (re.compile(r"(?<![\w])World::Buildings\(\)"), "::dota::Entities::Buildings()"),
    (re.compile(r"(?<![\w])World::Couriers\(\)"), "::dota::Entities::Couriers()"),
    (re.compile(r"(?<![\w])World::OfClass"), "::dota::Entities::OfClass"),
    (re.compile(r"(?<![\w])World::ControllableUnits\("),
     "::dota::Entities::ControllableUnits("),
    (re.compile(r"(?<![\w])World::LocalHero\(\)"), "::dota::Heroes::GetLocal()"),
    (re.compile(r"(?<![\w])World::Me\(\)"), "::dota::Heroes::GetLocal()"),
    # SnapshotAcquire holds the identical capture body (the oracle suite
    # 16447 proves it); the World:: spelling is deleted with it.
    (re.compile(r"(?<![\w])World::Snapshot\(\)"), "SnapshotAcquire()"),
    (re.compile(r"(?<![\w])World_SnapshotAcquire\(\)"), "SnapshotAcquire()"),
    (re.compile(r"(?<![\w])nx::Sleeper"), "fn::Sleeper"),
    (re.compile(r"([.>])Health\(\)"), r"\1Hp()"),
    (re.compile(r"([.>])MaxHealth\(\)"), r"\1MaxHp()"),
]

# Deleted in this wave: any remaining mention fails --check (the build would
# fail too, but the grep gate names the file before compiling anything).
# Get* patterns catch calls AND definitions (zero-arg shape): C++ verbs
# always take handle args, so `GetOwner()` with empty parens can only be
# the deleted domain spelling. GetAbility keeps the call shapes plus the
# qualified definition shape (the bare shape would hit the legitimate
# CNPC::GetAbility<T> template declaration); CModifier::GetName is guarded
# by its qualified name only, because CAbility::GetName stays.
DELETED_RES: list[tuple[str, re.Pattern]] = [
    ("SubmitAsync", re.compile(r"(?<![\w])SubmitAsync\b")),
    ("CModifier::GetName", re.compile(r"CModifier::GetName")),
    ("World::Heroes()", re.compile(r"(?<![\w])World::Heroes\(\)")),
    ("World::Creeps()", re.compile(r"(?<![\w])World::Creeps\(\)")),
    ("World::LaneCreeps()", re.compile(r"(?<![\w])World::LaneCreeps\(\)")),
    ("World::NeutralCreeps()", re.compile(r"(?<![\w])World::NeutralCreeps\(\)")),
    ("World::Towers()", re.compile(r"(?<![\w])World::Towers\(\)")),
    ("World::Buildings()", re.compile(r"(?<![\w])World::Buildings\(\)")),
    ("World::Couriers()", re.compile(r"(?<![\w])World::Couriers\(\)")),
    ("World::LocalHero()", re.compile(r"(?<![\w])World::LocalHero\(\)")),
    ("World::Me()", re.compile(r"(?<![\w])World::Me\(\)")),
    # Deleted with a same-type replacement in V3-24 (see AUTO_RULES for
    # Snapshot; Me<T> inlines GetLocal().As<T>, EnemyHeroes had no callers).
    ("World::Me<T>", re.compile(r"(?<![\w])World::Me<")),
    ("World::EnemyHeroes()", re.compile(r"(?<![\w])World::EnemyHeroes\(\)")),
    ("World::Snapshot()", re.compile(r"(?<![\w])World::Snapshot\(\)")),
    ("World::Trees()", re.compile(r"(?<![\w])World::Trees\(\)")),
    ("World::TempTrees()", re.compile(r"(?<![\w])World::TempTrees\(\)")),
    ("World::Runes()", re.compile(r"(?<![\w])World::Runes\(\)")),
    ("World::DroppedItems()", re.compile(r"(?<![\w])World::DroppedItems\(\)")),
    ("World::Thinkers()", re.compile(r"(?<![\w])World::Thinkers\(\)")),
    ("World::Wards()", re.compile(r"(?<![\w])World::Wards\(\)")),
    ("World::Watchers()", re.compile(r"(?<![\w])World::Watchers\(\)")),
    ("World::LotusPools()", re.compile(r"(?<![\w])World::LotusPools\(\)")),
    ("World::WisdomShrines()", re.compile(r"(?<![\w])World::WisdomShrines\(\)")),
    ("World::TwinGates()", re.compile(r"(?<![\w])World::TwinGates\(\)")),
    ("World::Tormentors()", re.compile(r"(?<![\w])World::Tormentors\(\)")),
    ("World::detail_q", re.compile(r"World::detail_q")),
    ("World::SoA", re.compile(r"(?<![\w])World::SoA\b")),
    ("World_SnapshotAcquire", re.compile(r"World_SnapshotAcquire")),
    ("Watchdog::SetBudgetUs", re.compile(r"Watchdog::SetBudgetUs")),
    ("Clocks::", re.compile(r"(?<![\w])Clocks::")),
    ("CEntity::GetOwner", re.compile(r"(?<![\w])GetOwner\(\)")),
    ("CModifier::GetAbility",
     re.compile(r"\.GetAbility\(\)|->GetAbility\(\)|::GetAbility\(\)")),
    ("CModifier::GetCaster", re.compile(r"(?<![\w])GetCaster\(\)")),
    ("CModifier::GetParent", re.compile(r"(?<![\w])GetParent\(\)")),
    # Deleted static per-frame surface (SAM-216, A-26): AllocSpan/Reset have
    # no fn::-level twins, so the bare spellings are precise; the qualified
    # dota::FrameArena covers UsedBytes-style oracles. fn::FrameArena::Alloc
    # and fn::mem::FrameArena::Alloc are the canonical allocator and stay.
    ("FrameArena::AllocSpan", re.compile(r"FrameArena::AllocSpan")),
    ("FrameArena::Reset", re.compile(r"FrameArena::Reset")),
    ("dota::FrameArena", re.compile(r"dota::FrameArena")),
]

# Not textual: reported with a hint, never rewritten.
# (FrameArena:: left MANUAL_RES for DELETED_RES in SAM-216: the static surface
# is deleted, only the fn::FrameArena allocator primitive stays — and the
# DELETED_RES spellings above never match it.)
MANUAL_RES: list[tuple[str, re.Pattern, str]] = [
    ("Clocks::",
     re.compile(r"(?<![\w])Clocks::"),
     "GameRules::GetGameTime()/pool clock verbs"),
    ("Watchdog::SetBudgetUs",
     re.compile(r"Watchdog::SetBudgetUs|SetBudgetUs"),
     "deleted: no time budgets (Q-30), drop the call"),
    ("orders::OrderBuilder",
     re.compile(r"OrderBuilder|\(void\)co_await"),
     "orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()"),
    ("IsReady()",
     re.compile(r"(?<![\w:])IsReady\(\)"),
     "plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)"),
]

CPP_SUFFIXES = {".hpp", ".cpp"}


def mask_spans(text: str) -> list[tuple[int, int]]:
    return [m.span() for m in TOKEN_RE.finditer(text)]


def _compile_combined() -> tuple[re.Pattern, dict[str, str]]:
    # Rules with \1 backreferences cannot share one match namespace with the
    # others (group numbers shift), so they run as their own C-speed passes.
    parts: list[str] = []
    reps: dict[str, str] = {}
    for i, (rx, rep) in enumerate(AUTO_RULES):
        if "\\1" in rep:
            continue
        name = f"R{i}"
        parts.append(f"(?P<{name}>{rx.pattern})")
        reps[name] = rep
    return re.compile("|".join(parts)), reps


COMBINED_RX, COMBINED_REPS = _compile_combined()
BACKREF_RULES = [(rx, rep) for rx, rep in AUTO_RULES if "\\1" in rep]


def apply_rules(text: str) -> tuple[str, int]:
    spans = mask_spans(text)
    out: list[str] = []
    count = 0
    pos = 0
    # Walk masked spans in order; rewrite code between them with one C-speed
    # pass per segment (a char-by-char Python loop is too slow on 45k-line TU).
    bounds = [(s, e) for s, e in spans] + [(len(text), len(text))]

    def repl(m: re.Match) -> str:
        nonlocal count
        count += 1
        name = m.lastgroup or ""
        return m.expand(COMBINED_REPS[name])

    for s, e in bounds:
        if pos < s:
            seg = COMBINED_RX.sub(repl, text[pos:s])
            for rx, rep in BACKREF_RULES:
                seg, n = rx.subn(lambda m: m.group(1) + rep[2:], seg)
                count += n
            out.append(seg)
        if s < e:
            out.append(text[s:e])
        pos = e
    return "".join(out), count


def code_only(text: str) -> str:
    """Text with strings/comments blanked (positions kept for line numbers)."""
    chars = list(text)
    for s, e in mask_spans(text):
        for i in range(s, e):
            if chars[i] != "\n":
                chars[i] = " "
    return "".join(chars)


def iter_targets() -> list[Path]:
    files: list[Path] = []
    for root in CODE_ROOTS:
        if not root.is_dir():
            continue
        for p in sorted(root.rglob("*")):
            if not p.is_file() or p.suffix not in CPP_SUFFIXES:
                continue
            if p.name in SKIP_FILES or ".selftest_" in p.name:
                continue
            # Golden fixtures for --self-test (tests/codemod_sam216_golden/):
            # they intentionally hold old spellings, never rewrite them.
            if "codemod_sam216_golden" in p.parts:
                continue
            # SAM-230: f3n migrate golden input intentionally holds
            # edition-1 spellings (the golden test migrates it to
            # plugin_after.cpp); never rewrite it here. plugin_after.cpp
            # stays scanned (must be clean, like any migrated result).
            if "f3n_migrate_golden" in p.parts and \
                    p.name == "plugin_before.cpp":
                continue
            files.append(p)
    if SDK_ROOT.is_dir():
        for p in sorted(SDK_ROOT.rglob("*")):
            if not p.is_file() or p.suffix not in CPP_SUFFIXES:
                continue
            rel = p.relative_to(SDK_ROOT)
            if SKIP_SEGMENTS & set(rel.parts):
                continue
            files.append(p)
    for p in DOC_FILES:
        if p.is_file():
            files.append(p)
    return files


def split_fences(text: str) -> list[tuple[bool, str]]:
    """Split markdown into (is_code, chunk); non-md files are all code."""
    parts = text.split("```")
    return [(i % 2 == 1, chunk) for i, chunk in enumerate(parts)]


def process_text(text: str, is_md: bool) -> tuple[str, int]:
    if not is_md:
        return apply_rules(text)
    chunks = split_fences(text)
    total = 0
    out: list[str] = []
    for is_code, chunk in chunks:
        # Only rewrite ```cpp fences: an odd chunk opens with the language tag.
        if is_code and chunk.startswith("cpp"):
            new_chunk, n = apply_rules(chunk)
            total += n
            out.append(new_chunk)
        else:
            out.append(chunk)
    return "```".join(out), total


def findings(text: str, is_md: bool) -> tuple[list[str], list[str]]:
    """(deleted-name hits, manual-remainder hints) as file:line strings."""
    body = text
    if is_md:
        # Scan code fences only for deleted names; prose may quote history.
        # Non-fence chunks are blanked (never dropped) so reported lines are
        # file lines, matching the stored source line in the SAM-216 report.
        parts: list[str] = []
        for is_code, chunk in split_fences(text):
            if is_code:
                parts.append(chunk)
            else:
                parts.append(re.sub(r"[^\n]", " ", chunk))
        body = "".join(parts)
    code = code_only(body)
    deleted: list[str] = []
    manual: list[str] = []
    for name, rx in DELETED_RES:
        for hit in rx.finditer(code):
            lineno = code.count("\n", 0, hit.start()) + 1
            deleted.append(f"{lineno}: {name}")
    for name, rx, hint in MANUAL_RES:
        for hit in rx.finditer(code):
            lineno = code.count("\n", 0, hit.start()) + 1
            manual.append(f"{lineno}: {name} — {hint}")
    return deleted, manual


def run_check() -> int:
    auto_left = 0
    for p in iter_targets():
        try:
            text = p.read_text(encoding="utf-8")
        except OSError as exc:
            print(f"codemod-216 FAIL: cannot read {p}: {exc}")
            return 2
        is_md = p.suffix == ".md"
        new_text, _ = process_text(text, is_md)
        rel = p.relative_to(REPO).as_posix()
        if new_text != text:
            # A leftover the codemod itself would rewrite: gate fails.
            _, n = process_text(text, is_md)
            print(f"codemod-216 FAIL: {rel}: {n} auto-rewritable site(s) left")
            auto_left += 1
        deleted, _ = findings(text, is_md)
        for d in deleted:
            print(f"codemod-216 FAIL: {rel}:{d} (deleted in V3-24)")
            auto_left += 1
    if auto_left:
        print(f"codemod-216 FAIL: {auto_left} file(s) with old names")
        return 1
    print("ok codemod-216: no auto-rewritable or deleted names left")
    return 0


def run_report() -> int:
    """List manual-remainder sites with code + hint (the SAM-216 report input)."""
    n = 0
    for p in iter_targets():
        try:
            text = p.read_text(encoding="utf-8")
        except OSError:
            continue
        is_md = p.suffix == ".md"
        _, manual = findings(text, is_md)
        if not manual:
            continue
        rel = p.relative_to(REPO).as_posix()
        for m in manual:
            print(f"manual: {rel}:{m}")
            n += 1
    print(f"manual remainder: {n} site(s)")
    return 0


def run_apply_on(files: list[Path], dry_run: bool) -> int:
    """Rewrite the given files (the --dry-run/--apply core, unit-testable)."""
    changed = 0
    for p in files:
        try:
            text = p.read_text(encoding="utf-8")
        except OSError as exc:
            print(f"codemod-216 FAIL: cannot read {p}: {exc}")
            return 2
        is_md = p.suffix == ".md"
        new_text, n = process_text(text, is_md)
        if n:
            try:
                rel = p.relative_to(REPO).as_posix()
            except ValueError:
                rel = p.name
            print(f"{'would rewrite' if dry_run else 'rewrote'} "
                  f"{rel}: {n} site(s)")
            for line in difflib.unified_diff(
                    text.splitlines(), new_text.splitlines(),
                    fromfile=rel, tofile=rel, lineterm=""):
                print(line)
            if not dry_run:
                # Keep the input's LF/CRLF style (fix_api.py precedent).
                if "\r\n" in text and "\n" in new_text:
                    new_text = new_text.replace("\n", "\r\n")
                p.write_text(new_text, encoding="utf-8")
            changed += 1
    print(f"codemod-216 {'dry-run' if dry_run else 'apply'}: "
          f"{changed} file(s) touched")
    return 0


def run_apply(dry_run: bool) -> int:
    return run_apply_on(iter_targets(), dry_run)


def run_self_test() -> int:
    fails: list[str] = []

    def check(name: str, cond: bool) -> None:
        if not cond:
            fails.append(name)

    # Golden: every auto rule, byte-exact.
    cases = [
        ("auto heroes",
         "for (CHero e : World::Heroes().EnemiesOf(me).Alive()) {}\n",
         "for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {}\n"),
        ("auto creeps/lane/neutral/towers/buildings/couriers",
         "World::Creeps(); World::LaneCreeps(); World::NeutralCreeps();\n"
         "World::Towers(); World::Buildings(); World::Couriers();\n",
         "::dota::Entities::Creeps(); ::dota::Entities::LaneCreeps(); "
         "::dota::Entities::NeutralCreeps();\n"
         "::dota::Entities::Towers(); ::dota::Entities::Buildings(); "
         "::dota::Entities::Couriers();\n"),
        ("auto ofclass/controllable",
         "World::OfClass<CNPC>(); World::ControllableUnits(mask);\n",
         "::dota::Entities::OfClass<CNPC>(); "
         "::dota::Entities::ControllableUnits(mask);\n"),
        ("auto local/me",
         "CHero me = World::LocalHero(); CHero me2 = World::Me();\n",
         "CHero me = ::dota::Heroes::GetLocal(); "
         "CHero me2 = ::dota::Heroes::GetLocal();\n"),
        ("auto snapshot",
         "auto a = World::Snapshot(); auto b = dota::World::Snapshot();\n",
         "auto a = SnapshotAcquire(); auto b = dota::SnapshotAcquire();\n"),
        ("auto sleeper", "nx::Sleeper s;\n", "fn::Sleeper s;\n"),
        ("auto health",
         "hp = me.Health().ValueOr(0) + p->MaxHealth().ValueOr(0);\n",
         "hp = me.Hp().ValueOr(0) + p->MaxHp().ValueOr(0);\n"),
        ("concept health (intentional: Health is deleted wave-wide)",
         "} else if constexpr (requires { u.Health(); }) {\n",
         "} else if constexpr (requires { u.Hp(); }) {\n"),
        ("keep simworld", "SimWorld sim = SimWorld::Capture(me, r);\n",
         "SimWorld sim = SimWorld::Capture(me, r);\n"),
        ("keep wardspots", "for (auto s : World::WardSpots()) {}\n",
         "for (auto s : World::WardSpots()) {}\n"),
        ("keep fountain", "p = World::AlliedFountainPos(me);\n",
         "p = World::AlliedFountainPos(me);\n"),
        ("keep comment", "// World::Heroes() was here\nWorld::Heroes();\n",
         "// World::Heroes() was here\n::dota::Entities::Heroes();\n"),
        ("keep string", 'x = "World::Heroes()"; World::Heroes();\n',
         'x = "World::Heroes()"; ::dota::Entities::Heroes();\n'),
        ("keep block comment", "/* World::Heroes() */ World::Heroes();\n",
         "/* World::Heroes() */ ::dota::Entities::Heroes();\n"),
        ("keep slot isready", "CHECK(slot.IsReady());\n",
         "CHECK(slot.IsReady());\n"),
        ("keep snapshot-acquire", "auto a = SnapshotAcquire();\n",
         "auto a = SnapshotAcquire();\n"),
        ("auto world-snapshot-acquire", "auto a = World_SnapshotAcquire();\n",
         "auto a = SnapshotAcquire();\n"),
        ("keep getbase", "x = me.GetBaseMaxHealth();\n",
         "x = me.GetBaseMaxHealth();\n"),
    ]
    for name, before, after in cases:
        got, _ = apply_rules(before)
        check(name, got == after)

    # Detectors: manual remainder is found, keep-set is quiet.
    # (FrameArena::Reset() is DELETED_RES since SAM-216, not manual.)
    _, manual = findings("Clocks::Game();\n"
                         "orders::OrderBuilder b{}; dx::MyHero();\n", False)
    check("manual-found", len(manual) == 2)
    _, manual = findings("for (auto s : World::WardSpots()) {}\n"
                         "SimWorld::Capture(me, r);\n", False)
    check("manual-quiet", not manual)
    deleted, _ = findings("World::Heroes();\nClocks::Game();\n"
                            "World::Snapshot();\nWorld::EnemyHeroes();\n"
                            "World::Trees();\nWorld::Wards();\n"
                            "World::SoA();\nWorld_SnapshotAcquire();\n"
                            "FrameArena::AllocSpan<int>(4);\n"
                            "dota::FrameArena::UsedBytes();\n"
                            "::dota::World::detail_q::FetchAbiObjects"
                            "<CRune>(nullptr);\n"
                            "auto lion = World::Me<heroes::Lion>();\n", False)
    check("deleted-found", len(deleted) == 12)
    # The fn:: allocator primitive is canonical, never a deleted name.
    deleted_fn, _ = findings("fn::FrameArena::Alloc(64, 8);\n"
                             "fn::mem::FrameArena::Alloc(64, 8);\n", False)
    check("deleted-quiet-fn-arena", not deleted_fn)
    # Markdown: fences scan, prose is quiet, lines are file lines.
    md = ("# note: World::Heroes() quoted in prose\n\n```cpp\n"
          "auto a = World::Snapshot();\n```\n")
    deleted_md, _ = findings(md, True)
    check("md-file-lines", deleted_md == ["4: World::Snapshot()"])

    # File fixtures "before" -> "after", byte-exact (task acceptance).
    golden_dir = REPO / "tests" / "codemod_sam216_golden"
    try:
        golden_before = (golden_dir / "before.cpp").read_text(encoding="utf-8")
        golden_after = (golden_dir / "after.cpp").read_text(encoding="utf-8")
    except OSError:
        golden_before = golden_after = ""
    if golden_before:
        golden_got, _ = apply_rules(golden_before)
        check("golden-files", golden_got == golden_after)
    else:
        check("golden-files", False)

    # --dry-run writes nothing (task acceptance): drive the real CLI path
    # (run_apply), not process_text, which never writes by construction.
    with tempfile.TemporaryDirectory() as td:
        sample = Path(td) / "s.cpp"
        sample.write_text("World::Heroes();\n", encoding="utf-8")
        check("dryrun-exit", run_apply_on([sample], dry_run=True) == 0)
        check("dryrun-clean", sample.read_text(encoding="utf-8") ==
              "World::Heroes();\n")
        check("apply-exit", run_apply_on([sample], dry_run=False) == 0)
        check("apply-writes", sample.read_text(encoding="utf-8") ==
              "::dota::Entities::Heroes();\n")

    if fails:
        print("codemod-216 SELF-TEST FAIL: %s" % ", ".join(fails))
        return 1
    print("ok codemod-216 self-test (%d golden cases)" % len(cases))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--report", action="store_true")
    args = ap.parse_args(argv)
    if args.self_test:
        return run_self_test()
    if args.check:
        return run_check()
    if args.report:
        return run_report()
    if args.dry_run:
        return run_apply(dry_run=True)
    if args.apply:
        return run_apply(dry_run=False)
    ap.print_usage(sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
