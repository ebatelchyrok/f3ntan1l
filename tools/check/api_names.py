#!/usr/bin/env python3
"""SAM-198 (plan_v3 B3-2 §A-25/A-26): API naming linter for sdk/include/dota.

Rules (plan_v3 A-25 as checklist, A-26 removals):

  G1 getters without Get: member definitions named Get[A-Z]* are debt.
     Exact-set allowlist (path:qual, same shape as tools/api_docs_allowlist.txt):
     a new Get* fails, a removed one must delete its entry (list only shrinks).
  G2 canonical booleans/short forms: IsReady/Health/MaxHealth definitions are
     debt (canonical: Ready/Hp/MaxHp). Same exact-set discipline.
  G3 removed namespaces/tokens are forbidden with zero tolerance:
     Mod::, legacy::, fn::on
     (dota::buffs is the canonical generated buff namespace — allowed).
  G4 string domain calls are forbidden with zero tolerance (AGENTS.md sect. 2):
     GetItem(".."), GetAbility(".."), GetModifier(".."), Special("..").
  G5 static world surface in plugins/: World::, Clocks::, FrameArena::,
     Watchdog::, OrderBuilder, SubmitAsync, SetBudgetUs, (void)co_await.
     Count ratchet per (file, pattern): growth fails, shrinkage must re-pin
     the allowlist (no silent accumulation before the V3-24 removal).

Usage:
  python3 tools/check/api_names.py              # gate over the tree
  python3 tools/check/api_names.py --self-test  # the gate must flag its own bad samples
  python3 tools/check/api_names.py --write-allowlist   # re-seed counts after a reviewed change
"""
from __future__ import annotations

import importlib.util
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
SCAN_DOTA = REPO / "sdk" / "include" / "dota"
SCAN_PLUGINS = REPO / "plugins"
ALLOWLIST = Path(__file__).resolve().parent / "api_names_allowlist.json"
SKIP_PARTS = {"detail", "generated"}

_api_docs = None


def api_docs():
    global _api_docs
    if _api_docs is None:
        spec = importlib.util.spec_from_file_location(
            "api_docs_ns", REPO / "tools" / "api_docs.py")
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        _api_docs = mod
    return _api_docs


GET_RE = re.compile(r"::Get[A-Z][A-Za-z0-9_]*$")
BOOL_DEF_RE = re.compile(
    r"^\s*(?:[\w:<>,\s*&~]+?)\b(IsReady|Health|MaxHealth)\s*\([^;{}]*\)"
    r"\s*(?:const\s*)?(?:noexcept\s*)?(?:override\s*)?(?:[{;])")
LEGACY_RES = [
    # NOTE: dota::buffs is the canonical generated buff namespace
    # (sdk/include/dota/generated/buffs.gen.hpp) — allowed, including the
    # bare spelling under `using namespace dota` in plugins/ (a textual
    # gate cannot tell it apart from legacy, so it is not flagged).
    ("Mod::", re.compile(r"(?<![\w])Mod::")),
    ("legacy::", re.compile(r"\blegacy::")),
    ("fn::on", re.compile(r"\bfn::on\b")),
]
STRING_CALL_RES = [
    ("GetItem(\"..\")", re.compile(r"\bGetItem\s*\(\s*\"")),
    ("GetAbility(\"..\")", re.compile(r"\bGetAbility\s*\(\s*\"")),
    ("GetModifier(\"..\")", re.compile(r"\bGetModifier\s*\(\s*\"")),
    ("Special(\"..\")", re.compile(r"\bSpecial\s*\(\s*\"")),
]
STATIC_PATTERNS = [
    "World::", "Clocks::", "FrameArena::", "Watchdog::",
    "OrderBuilder", "SubmitAsync", "SetBudgetUs", "(void)co_await",
]
# Leading \w guard: World:: must not match SimWorld:: (a different, live
# surface: SimWorld::Capture in plugins/arc_warden_micro.cpp).
STATIC_RES = [(p, re.compile(r"(?<![\w])" + re.escape(p)))
              for p in STATIC_PATTERNS]
SUFFIXES = {".hpp", ".cpp"}


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"),
                  text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def dota_headers():
    for p in sorted(SCAN_DOTA.rglob("*.hpp")):
        if not (SKIP_PARTS & set(p.relative_to(SCAN_DOTA).parts)):
            yield p


def plugin_sources():
    for p in sorted(SCAN_PLUGINS.rglob("*")):
        if p.is_file() and p.suffix in SUFFIXES:
            yield p


def collect_get_debt():
    ad = api_docs()
    out = set()
    for path in dota_headers():
        rel = path.relative_to(REPO).as_posix()
        for f in ad.parse_file(path):
            if GET_RE.search(f["qual"]):
                out.add("%s:%s" % (rel, f["qual"]))
    return out


def collect_bool_debt():
    out = set()
    for path in dota_headers():
        rel = path.relative_to(REPO).as_posix()
        for n, line in enumerate(
                strip_comments(path.read_text(encoding="utf-8",
                                             errors="replace")).splitlines(), 1):
            m = BOOL_DEF_RE.match(line)
            if m and "operator" not in line and "friend" not in line:
                out.add("%s:%s" % (rel, m.group(1)))
    return out


def collect_legacy(path: Path):
    text = strip_comments(path.read_text(encoding="utf-8", errors="replace"))
    hits = []
    for name, rx in LEGACY_RES + STRING_CALL_RES:
        for m in rx.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            hits.append("%s:%d: forbidden %s (plan_v3 A-25/A-26, AGENTS.md)"
                        % (path.relative_to(REPO).as_posix(), line, name))
    return hits


def collect_static_counts():
    counts = {}
    for path in plugin_sources():
        rel = path.relative_to(REPO).as_posix()
        text = strip_comments(path.read_text(encoding="utf-8",
                                            errors="replace"))
        row = {}
        for name, rx in STATIC_RES:
            n = len(rx.findall(text))
            if n:
                row[name] = n
        if row:
            counts[rel] = row
    return counts


def read_allowlist():
    if not ALLOWLIST.exists():
        return {"get_debt": [], "bool_debt": [], "plugin_static_counts": {}}
    return json.loads(ALLOWLIST.read_text(encoding="utf-8"))


def run_gate():
    problems = []
    allowed = read_allowlist()

    get_now = collect_get_debt()
    get_want = set(allowed.get("get_debt", []))
    for e in sorted(get_now - get_want):
        problems.append("NEW Get* debt %s (A-25: name it without Get)" % e)
    for e in sorted(get_want - get_now):
        problems.append("STALE get_debt entry %s (already renamed, delete it)"
                        % e)

    bool_now = collect_bool_debt()
    bool_want = set(allowed.get("bool_debt", []))
    for e in sorted(bool_now - bool_want):
        problems.append("NEW boolean/short-form debt %s "
                        "(A-25: Ready/Hp/MaxHp)" % e)
    for e in sorted(bool_want - bool_now):
        problems.append("STALE bool_debt entry %s (already renamed, delete it)"
                        % e)

    for path in list(dota_headers()) + list(plugin_sources()):
        problems.extend(collect_legacy(path))

    counts_now = collect_static_counts()
    counts_want = allowed.get("plugin_static_counts", {})
    for rel in sorted(set(counts_now) | set(counts_want)):
        for pat in STATIC_PATTERNS:
            now = counts_now.get(rel, {}).get(pat, 0)
            want = counts_want.get(rel, {}).get(pat, 0)
            if now > want:
                problems.append(
                    "NEW static use %s:%s count %d > pinned %d "
                    "(A-02: take GameCtx/InitCtx instead, see "
                    "docs/api_migration.md)" % (rel, pat, now, want))
            elif now < want:
                problems.append(
                    "STALE plugin_static_counts %s:%s pinned %d but tree "
                    "has %d (re-pin with --write-allowlist)" %
                    (rel, pat, want, now))

    if problems:
        print("api-names FAIL: %d problem(s):" % len(problems))
        for p in problems:
            print("  " + p)
        return 1
    print("ok api-names: Get*=%d bool=%d plugin-static-files=%d" %
          (len(get_now), len(bool_now), len(counts_now)))
    return 0


def write_allowlist():
    data = {
        "get_debt": sorted(collect_get_debt()),
        "bool_debt": sorted(collect_bool_debt()),
        "plugin_static_counts": collect_static_counts(),
    }
    ALLOWLIST.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    print("api-names: allowlist re-pinned (%d get, %d bool, %d files)" %
          (len(data["get_debt"]), len(data["bool_debt"]),
           len(data["plugin_static_counts"])))


def self_test():
    fails = []

    def check(name, cond):
        if not cond:
            fails.append(name)

    check("get-re", GET_RE.search("dota::CEntity::GetOwner") is not None)
    check("get-re-neg", GET_RE.search("dota::CEntity::Owner") is None)
    check("bool-re",
          BOOL_DEF_RE.match("  bool IsReady() const noexcept {") is not None)
    check("bool-re-neg",
          BOOL_DEF_RE.match("      if (!it || !it.InActiveSlot() || !it.IsReady())") is None)
    check("bool-re-neg2",
          BOOL_DEF_RE.match("  fn::Option<int32_t> Hp() const noexcept { return Health(); }") is None)
    sample = 'auto x = me.GetItem("item_blink");\n'
    check("str-re", STRING_CALL_RES[0][1].search(sample) is not None)
    mod_rx = dict(LEGACY_RES)["Mod::"]
    check("legacy-re", mod_rx.search("Mod::Foo") is not None)
    check("legacy-re-qualified", mod_rx.search("dota::Mod::Foo") is not None)
    check("legacy-re-neg", mod_rx.search("Modifier::Foo") is None)
    check("legacy-re-neg2", mod_rx.search("dota::buffs::LionVoodoo") is None)
    text = "World::Me(); World::Me(); Clocks::Game();"
    check("static-count",
          len(STATIC_RES[0][1].findall(text)) == 2
          and len(STATIC_RES[1][1].findall(text)) == 1)
    sim_text = "SimWorld sim = SimWorld::Capture(me, r); World::Me();"
    check("static-simworld",
          len(STATIC_RES[0][1].findall(sim_text)) == 1)
    stripped = strip_comments("// World::Me();\nWorld::Me(); /* Clocks::Game(); */")
    check("strip", STATIC_RES[0][1].findall(stripped) == ["World::"]
          and len(STATIC_RES[1][1].findall(stripped)) == 0)
    if fails:
        print("api-names SELF-TEST FAIL: %s" % ", ".join(fails))
        return 1
    print("ok api-names self-test")
    return 0


def main(argv):
    if len(argv) == 2 and argv[1] == "--self-test":
        return self_test()
    if len(argv) == 2 and argv[1] == "--write-allowlist":
        write_allowlist()
        return 0
    if len(argv) != 1:
        print("usage: api_names.py [--self-test|--write-allowlist]")
        return 2
    return run_gate()


if __name__ == "__main__":
    sys.exit(main(sys.argv))
