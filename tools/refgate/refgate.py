#!/usr/bin/env python3
"""SAM-66 reference-practice bans: CI gates over the hand-written surface.

Every pain of docs/umbrella-script-pains.md (R1) that must never land in the
SDK or the example plugins becomes a check here: structural where the type
system already forbids it, a regex gate otherwise. A gate without a negative
fixture (tools/refgate/negatives/*.bad.hpp, must FAIL the gate) is not a gate.

Usage:
  python tools/refgate/refgate.py                 # green on the current tree
  python tools/refgate/refgate.py --negatives     # every fixture must FAIL

Wiring: `just refgate-check` runs both; SAM-70 plugs that recipe into the
heavy contour (see docs/pain-registry.md, section "SAM-70 hook").

Scope: sdk/include/{dota,fn,sdk}/** (excluding generated/ and detail/ path
segments) + plugins/*.{cpp,hpp}. tests/, host/, tools/, third_party/ and
source2-dump/ are out of scope: tests feed the MockWorld with string names
on purpose, the host OWNS the bridge state (owner model).
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
ALLOWLIST = Path(__file__).with_name("allowlist.txt")
NEG_DIR = Path(__file__).with_name("negatives")
TESTS_FILE = REPO / "tests" / "fentanyl_sdk_tests.cpp"

SCAN_DIRS = [
    REPO / "sdk" / "include" / "dota",
    REPO / "sdk" / "include" / "fn",
    REPO / "sdk" / "include" / "sdk",
    REPO / "plugins",
]
SKIP_SEGMENTS = {"generated", "detail"}
SUFFIXES = {".hpp", ".cpp"}

_STR = re.compile(r"'(?:\\.|[^'\\])*'|\"(?:\\.|[^\"\\])*\"")


def strip_comments(text):
    out = []
    i, n = 0, len(text)
    in_str = None
    while i < n:
        c = text[i]
        if in_str:
            out.append(c)
            if c == "\\" and i + 1 < n:
                out.append(text[i + 1])
                i += 2
                continue
            if c == in_str:
                in_str = None
            i += 1
            continue
        if c in "\"'":
            in_str = c
            out.append(c)
            i += 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                i += 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            i += 2
            while i + 1 < n and not (text[i] == "*" and text[i + 1] == "/"):
                if text[i] == "\n":
                    out.append("\n")
                i += 1
            i += 2
            continue
        out.append(c)
        i += 1
    return "".join(out)


def blank_strings(text):
    return _STR.sub('""', text)


def in_scope(path):
    if path.suffix not in SUFFIXES:
        return False
    return not any(part in SKIP_SEGMENTS for part in path.parts)


def iter_files():
    for base in SCAN_DIRS:
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.is_file() and in_scope(path):
                yield path


def join_declarators(lines):
    """Yield (start_lineno_1based, joined_text) for parenthesised groups."""
    i, n = 0, len(lines)
    while i < n:
        line = lines[i]
        if "(" not in line or "requires" in line:
            i += 1
            continue
        buf = [line]
        depth = line.count("(") - line.count(")")
        j = i
        while depth > 0 and j + 1 < n and (j + 1 - i) < 20:
            j += 1
            buf.append(lines[j])
            depth += lines[j].count("(") - lines[j].count(")")
        if depth == 0:
            yield i + 1, re.sub(r"\s+", " ", " ".join(buf)).strip()
        i = j + 1 if j > i else i + 1


def load_allowlist():
    entries = []
    for raw in ALLOWLIST.read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        # Fields are GATE | path-substring | symbol-regex | reason, but the
        # symbol-regex itself may contain '|' alternations: the gate and the
        # path never do, so the first two and the last '|' are the separators.
        segs = raw.split("|")
        if len(segs) < 4:
            raise SystemExit("bad allowlist line (want 4 |-fields): " + raw)
        gate = segs[0].strip()
        psub = segs[1].strip()
        reason = segs[-1].strip()
        symre = "|".join(segs[2:-1]).strip()
        entries.append((gate, psub, symre, reason))
    return entries


def allowed(entries, gate, path, symbol):
    rel = path.as_posix()
    for g, psub, symre, _reason in entries:
        if g != gate:
            continue
        if psub and psub not in rel:
            continue
        if symre and not re.search(symre, symbol):
            continue
        return True
    return False


MARKERS = (
    "legacy",
    "deprecated",
    "intentional singleton",
    "intentional pool",
    "game thread only",
    "owner: host",
    "owner-model",
    "host-owned",
)


def has_marker(lines, idx0, window=6):
    lo = max(0, idx0 - window)
    blob = "\n".join(lines[lo : idx0 + 1]).lower()
    if "dota_scratch_tls" in blob:
        return True  # owned by the verify-script scratch gate, not this one
    return any(m in blob for m in MARKERS)


CONTROL_KW = {"if", "for", "while", "switch", "catch", "using",
              "return", "typedef", "static_assert", "sizeof"}

ATTR_RE = re.compile(r"\[\[[^\]]*\]\]")
DECL_END_RE = re.compile(
    r"\)\s*(?:const\s+)?(?:noexcept\s*)?(?:->\s*[^{};]+?)?\s*[{;]\s*$")


def decl_symbol(decl):
    """Best-effort declared name of a joined declarator (None = not one)."""
    text = ATTR_RE.sub("", decl)
    m = re.search(r"(\w+)\s*\(", text)
    if not m or m.group(1) in CONTROL_KW:
        lam = re.search(r"\b[\w:<>*&]+\s+(\w+)\s*=[^;]*\[", text)
        if lam and lam.group(1) not in CONTROL_KW:
            return "lambda:" + lam.group(1)
        return None
    if not DECL_END_RE.search(text):
        return None
    return m.group(1)


def track_namespaces(code_lines):
    """Yield (lineno0, namespace_stack) tracking brace depth (best effort)."""
    stack = []
    depth = 0
    for idx, line in enumerate(code_lines):
        m = re.match(r"\s*namespace\s+([A-Za-z_][\w:]*)", line)
        pushed = False
        if m and "{" in line and "=" not in line.split("{")[0]:
            depth += line.count("{") - line.count("}")
            for name in m.group(1).split("::"):
                stack.append((name, depth))
            pushed = True
        if not pushed:
            depth += line.count("{") - line.count("}")
            while stack and stack[-1][1] > depth:
                stack.pop()
        yield idx, [s for s, _ in stack]


G1_SIG_NAMES = (
    "Ability|GetAbility|Item|GetItem|Buff|GetModifier|HasModifier|Special|"
    "GetSpecialValueFor|HasAbility|HasItem|WhoSelectedHero|IsHeroSelected"
)
G1_SIG_RE = re.compile(
    r"\b(?:%s)\s*\(\s*(?:std::string_view|const\s+char\s*\*|char\s*\*|"
    r"fn::Str(?:Buf)?|StringView)" % G1_SIG_NAMES
)
G1_LIT_RE = re.compile(
    r'"((?:npc_dota_[a-z0-9_]+|item_[a-z][a-z0-9_]*|modifier_[a-z][a-z0-9_]*))"'
)

G2_CONSEC_BOOL_RE = re.compile(
    r"\bbool\s+[A-Za-z_]\w*\s*(=\s*[^,()]+)?\s*,\s*bool\b(?!\s*\*)"
)
G2_BOOL_RE = re.compile(r"\bbool\b(?!\s*\*)")
G2_STR_RE = re.compile(r"std::string_view|const\s+char\s*\*|std::string\b")
G2_SKIP_NS = {"detail", "render", "vscript", "test", "tests", "mock"}

G3_NEG_RE = re.compile(r"\breturn\s+(-1(?:\.0)?f?)\s*;")
G3_NULL_RE = re.compile(r"\breturn\s+nullptr\s*;")

G4_SPAN_RE = re.compile(r"std::span\s*<\s*(?!(?:const|void)\b)\s*([^,>]+?)\s*>")

G5_STATIC_RE = re.compile(
    r"^\s*(?:(?:inline|static)\s+)+(?!constexpr\b|const\b|assert\b|cast\b)"
    r"[^()=;{}]*?\b([A-Za-z_]\w*)\s*(\[[^\];]*\])?\s*(\{[^}]*\})?\s*"
    r"(=[^;]*)?;\s*$"
)

G6_CASE_RE = re.compile(
    r"\bcase\s+((?:Ability|Hero|Item|Buff|SpecialKey)Id)::([A-Za-z_0-9]+)"
)
G7_REQ_RE = re.compile(r"requires\s*\(\s*([\w:]+)\s+\w+\s*\)")
G7_HOOK_RE = re.compile(r"instance->On(EntityCreate|NpcSpawned)")

G8_VERB_RE = re.compile(
    r"\bOrder_Submit\b|\bOrders_SubmitTagged\b|"
    r"\bSubmitAbilityOrder\b|\bSubmitUnitOrder\b|"
    r"(?<![\w:])SubmitOrder\s*\("
)

G9_STEMS = (
    r"physic(?!al|s)|seperat|reciev|adress(?!e|able)|modifer|abilty|enitiy|"
    r"succes(?!s|ful)|commited(?!_)|treshold|lenght|widht|heigth|enviroment|"
    r"parametr(?!e)|managment|sequece|dormat\b|occured|exhause(?!t)|"
    r"aquire(?!s)|calulat|responc|priviledge|retreive"
)
G9_WORD_RE = re.compile(r"[A-Za-z_][A-Za-z_0-9]*")

G10_MATH_RE = re.compile(r"(?<![\w.])0\.06(?![\w])")
G10_SCRAPE_RE = re.compile(
    r"(?<![A-Za-z0-9_:])FindChild\s*\(|"
    r"(?<![A-Za-z0-9_:])FindPanel\s*\(|"
    r"(?<![A-Za-z0-9_:])GetByName\s*\(\s*\""
)

# G11: Abi in callback wiring (SAM-63 §4.1). New subscribers take domain
# types (EntityHurtEvent, EntityKilledEvent, KeyEvent,
# events::GameEventView, monitors::*); Abi requires()/doc lines left in the
# tree are legacy and must each carry an allowlist entry.
G11_DOC_RE = re.compile(r"^\s*//\s*void (On[A-Za-z0-9_]+)\(.*Abi")
G11_HOOK_RE = re.compile(r"->On([A-Za-z0-9_]+)\s*\(")

# G12: umbrella_parity.hpp is an include-only compat shim (SAM-63 §4.3).
G12_INC_RE = re.compile(r"#\s*include\b.*umbrella_parity")

# G15: raw Hash32-keyed reads on domain types are gone (SAM-63 §4.1). The
# only raw readers are detail::ReadSchemaFieldByChain/ByHash,
# detail::raw::Get/Set and low::GetField/SetField; domain classes expose
# only typed FieldId wrappers (ReadField/TryRead/Read/Field). The negative
# lookbehind keeps detail::-qualified helpers (ReadSchemaFieldByHash and
# friends have no '<'/'(' right after 'ReadSchemaField' anyway) silent.
G15_RAW_RE = re.compile(r"(?<![A-Za-z0-9_:])ReadSchemaField\s*[<(]")
# G15b (раунд ревью-1): the removed CObject members must not come back —
# Hash32-keyed Get/SetClient and engine-pointer Raw/RawSchema. Bare Raw()
# intentionally also matches event-view Abi accessors (events.hpp and
# friends): those predate the gate and carry dated G15 allowlist entries;
# new Raw() members anywhere else fail.
G15_GET_RE = re.compile(r"(?<![A-Za-z0-9_:])Get\s*\(\s*(?:const\s+)?Hash32")
G15_SET_RE = re.compile(r"(?<![A-Za-z0-9_:])SetClient\s*[<(]")
G15_RAWPTR_RE = re.compile(
    r"(?<![A-Za-z0-9_:])(?:Raw\s*\(\s*\)|RawSchema\s*[<(])")

# G13: removed X()/GetX() coexistence (SAM-63 §4.2). Bare identifiers from
# this list must not come back as definitions or call sites; verb-prefixed
# ABI names (Entity_GetHealth, Modifier_GetAuraOwner, ...) and comments do
# not match by construction (identifier-boundary match on stripped code).
G13_REMOVED = (
    "GetHandle|GetIndex|GetKind|GetUnitName|GetClassName|GetTeamNum|"
    "GetHealth|GetMaxHealth|GetAbsOrigin|GetLevel|GetCooldown|"
    "GetCurrentCharges|GetManaCost|GetCastRange|GetCastPoint|"
    "GetMana|GetMaxMana|GetMoveSpeed|GetAttackRange|GetAuraOwner|"
    "GetPlayerCount|GetGameMode"
)
G13_RE = re.compile(
    r"(?<![A-Za-z0-9_:])(?:%s)(?![A-Za-z0-9_])" % G13_REMOVED)


def ns_excluded(stack):
    return any(s.lower() in G2_SKIP_NS for s in stack)


def check_file(path, entries, gate_filter=""):
    rel = path.relative_to(REPO).as_posix()
    raw = path.read_text(encoding="utf-8", errors="replace")
    nocom = strip_comments(raw)
    nocom_lines = nocom.splitlines()
    code_lines = blank_strings(nocom).splitlines()

    decls = []
    for start, decl in join_declarators(code_lines):
        if "requires" in decl:
            continue
        decls.append((start, decl, decl_symbol(decl)))

    def enclosing(lineno):
        best = "?"
        for start, _decl, sym in decls:
            if start > lineno:
                break
            if sym:
                best = sym
        return best

    ns_of = dict(track_namespaces(code_lines))

    def emit(gate, lineno, symbol, msg):
        if gate_filter and gate != gate_filter:
            return
        if allowed(entries, gate, path, symbol):
            return
        yield "%s:%d: [%s] %s (%s)" % (rel, lineno, gate, msg, symbol)

    # ---- G1b/G10 literals need strings: scan comment-stripped lines ----
    for idx, line in enumerate(nocom_lines, start=1):
        for m in G1_LIT_RE.finditer(line):
            yield from emit("G1b", idx, m.group(1),
                            "hand-written GameIR domain literal, use the "
                            "typed AbilityId/ItemId/BuffId/HeroId")
        if G10_MATH_RE.search(blank_strings(line)):
            yield from emit("G10math", idx, enclosing(idx),
                            "hand-written armor-factor literal, use "
                            "detail::PhysicalDamageMultiplier / "
                            "detail::MagicalDamageMultiplier")
        for m in G10_SCRAPE_RE.finditer(line):
            yield from emit("G10scrape", idx, enclosing(idx),
                            "UI-tree scraping for game state, use the typed "
                            "low-layer reads instead")

    # ---- G9 identifiers (comments and strings stripped) ----
    if not gate_filter or gate_filter == "G9":
        blob = "\n".join(code_lines).lower()
        for m in G9_WORD_RE.finditer(blob):
            if re.search(G9_STEMS, m.group(0)):
                lineno = blob.count("\n", 0, m.start()) + 1
                yield from emit("G9", lineno, m.group(0),
                                "misspelled public identifier: names come "
                                "from codegen, never hand-written")

    # ---- declarator-level gates ----
    for start, decl, symbol in decls:
        if symbol is None:
            continue

        if G1_SIG_RE.search(decl):
            m = G1_SIG_RE.search(decl)
            yield from emit("G1a", start, symbol,
                            "stringly-typed domain lookup, outside the "
                            "deprecated grandfather set: " + m.group(0).strip())

        # G2 boolean tails / long positional option lists.
        if (not gate_filter or gate_filter == "G2") and not ns_excluded(
                ns_of.get(start - 1, [])):
            if G2_CONSEC_BOOL_RE.search(decl):
                yield from emit("G2", start, symbol,
                                "consecutive bool params: options must be a "
                                "named struct / designated-init builder")
            else:
                lp = decl.find("(")
                if lp != -1:
                    depth, end = 0, -1
                    for k in range(lp, len(decl)):
                        if decl[k] == "(":
                            depth += 1
                        elif decl[k] == ")":
                            depth -= 1
                            if depth == 0:
                                end = k
                                break
                    if end != -1:
                        params = decl[lp + 1 : end]
                        top_commas, d2 = 0, 0
                        for ch in params:
                            if ch in "(<":
                                d2 += 1
                            elif ch in ")>":
                                d2 -= 1
                            elif ch == "," and d2 == 0:
                                top_commas += 1
                        nparams = top_commas + 1 if params.strip() else 0
                        nbools = len(G2_BOOL_RE.findall(params))
                        has_str = G2_STR_RE.search(params)
                        if nparams > 4 and (nbools >= 2 or has_str):
                            yield from emit(
                                "G2", start, symbol,
                                "%d positional params with bool/string tail: "
                                "options must be a named struct" % nparams)

        # G4: the return type is the text before the first '('.
        if not gate_filter or gate_filter == "G4":
            ret = decl.split("(", 1)[0]
            m = G4_SPAN_RE.search(ret)
            if m:
                yield from emit("G4", start, symbol,
                                "returns mutable std::span<%s> to internal "
                                "storage: return std::span<const T>, a view, "
                                "or a caller-owned Into/Stream"
                                % m.group(1).strip())

    # ---- G3 sentinel returns (line-based: returns live in bodies) ----
    for idx, line in enumerate(code_lines, start=1):
        if G3_NEG_RE.search(line):
            yield from emit("G3a", idx, enclosing(idx),
                            "sentinel return: fallible public ops return "
                            "fn::Result/fn::Option, not -1")
        if G3_NULL_RE.search(line):
            yield from emit("G3b", idx, enclosing(idx),
                            "nullptr return: fallible public lookups return "
                            "fn::Option, not null")

    # ---- G5 mutable static state ----
    for idx, line in enumerate(nocom_lines, start=1):
        m = G5_STATIC_RE.search(blank_strings(line))
        if not m:
            continue
        if has_marker(nocom_lines, idx - 1):
            continue
        yield from emit("G5", idx, m.group(1),
                        "mutable static state: single-owner model only "
                        "(intentional singleton with a documented owner, or "
                        "host-owned verbs)")

    # ---- G6 handwritten switch tables over codegen IDs ----
    for idx, line in enumerate(code_lines, start=1):
        m = G6_CASE_RE.search(line)
        if m:
            yield from emit("G6case", idx,
                            "%s::%s" % (m.group(1), m.group(2)),
                            "hand-written switch over codegen IDs: entity "
                            "data belongs in GameIR/codegen, not in "
                            "platform code")

    # ---- G7 lifecycle-by-type on creation/spawn hooks ----
    pending = []
    for idx, line in enumerate(nocom_lines, start=1):
        mr = G7_REQ_RE.search(line)
        if mr:
            pending.append((idx, mr.group(1)))
            pending = pending[-8:]
        mh = G7_HOOK_RE.search(line)
        if mh:
            hook = mh.group(1)
            want = "CEntity" if hook == "OnEntityCreate" else "CNPC"
            got = pending[-1][1] if pending else "?"
            if got.split(":")[-1] != want:
                yield from emit("G7", idx, hook,
                                "creation hook must deliver the narrow type "
                                "(OnEntityCreate/CEntity, OnNpcSpawned/CNPC), "
                                "never full access; got " + got)

    # ---- G8a raw order-verb call sites are pinned to reviewed files ----
    for idx, line in enumerate(nocom_lines, start=1):
        if G8_VERB_RE.search(line):
            yield from emit("G8a", idx, rel,
                            "raw order verb outside the reviewed L0 files: "
                            "new code emits via orders::Submit/SubmitGated "
                            "or the typed Cast*/MoveTo wrappers")

    # ---- G11 Abi in callback wiring (SAM-63 §4.1) ----
    if not gate_filter or gate_filter == "G11":
        for idx, line in enumerate(nocom_lines, start=1):
            if "requires(" in line and "Abi" in line:
                hook = "?"
                for k in range(idx - 1, min(len(nocom_lines), idx + 6)):
                    m = G11_HOOK_RE.search(nocom_lines[k])
                    if m:
                        hook = "On" + m.group(1)
                        break
                yield from emit("G11", idx, hook,
                                "Abi-typed callback wiring: new subscribers "
                                "take the domain type, Abi branches are "
                                "legacy-only")
        # Doc lines live in comments: scan the raw text, not the
        # comment-stripped view (pattern is comment-anchored).
        for idx, line in enumerate(raw.splitlines(), start=1):
            m = G11_DOC_RE.match(line)
            if m:
                yield from emit("G11", idx, m.group(1),
                                "Abi-typed callback in author docs: document "
                                "the domain type, keep Abi only as legacy")

    # ---- G12 umbrella_parity include ban (SAM-63 §4.3) ----
    if not gate_filter or gate_filter == "G12":
        for idx, line in enumerate(nocom_lines, start=1):
            if G12_INC_RE.search(line):
                yield from emit("G12", idx, rel,
                                "umbrella_parity is an include-only shim: "
                                "canonical homes include domains directly")

    # ---- G13 removed GetX names stay removed (SAM-63 §4.2) ----
    if not gate_filter or gate_filter == "G13":
        for idx, line in enumerate(code_lines, start=1):
            m = G13_RE.search(line)
            if m:
                yield from emit("G13", idx, m.group(0),
                                "removed GetX name is back: the canonical "
                                "name is the noun, see "
                                "tools/check/canon_names.md")

    # ---- G15 raw Hash32 reads on domain types stay removed (SAM-63 §4.1) ----
    if not gate_filter or gate_filter == "G15":
        for idx, line in enumerate(code_lines, start=1):
            m = G15_RAW_RE.search(line)
            if m:
                yield from emit("G15", idx, "ReadSchemaField",
                                "raw Hash32-keyed read on a domain type: use "
                                "the typed ReadField(FieldId) wrapper, "
                                "low::GetField, or detail::raw::Get")
            for rx, sym in ((G15_GET_RE, "Get"),
                            (G15_SET_RE, "SetClient"),
                            (G15_RAWPTR_RE, "Raw")):
                if rx.search(line):
                    yield from emit("G15", idx, sym,
                                    "removed raw member is back (§4.1): use "
                                    "the typed ReadField(FieldId) wrapper, "
                                    "low::GetField/SetField, or "
                                    "detail::raw::Get/Set/ResolveRaw")


def check_affinity_proof(entries):
    """G8b: the WrongPhase negative-path proof must exist in tests."""
    if not TESTS_FILE.is_file():
        return ["G8b: missing %s" % TESTS_FILE.as_posix()]
    text = TESTS_FILE.read_text(encoding="utf-8", errors="replace")
    problems = []
    if "WrongPhase" not in text:
        problems.append("G8b: no WrongPhase negative-path test in "
                        "tests/fentanyl_sdk_tests.cpp (affinity violation "
                        "must be caught as OrderError, never a crash)")
    if "SubmitGated" not in text:
        problems.append("G8b: no SubmitGated coverage in "
                        "tests/fentanyl_sdk_tests.cpp")
    return problems


NEG_EXPECT = {
    "g1-sig.bad.hpp": "G1a",
    "g1-lit.bad.hpp": "G1b",
    "g2-bool.bad.hpp": "G2",
    "g2-long.bad.hpp": "G2",
    "g3-neg.bad.hpp": "G3a",
    "g3-null.bad.hpp": "G3b",
    "g4-span.bad.hpp": "G4",
    "g5-global.bad.hpp": "G5",
    "g6-case.bad.hpp": "G6case",
    "g6-lit.bad.hpp": "G1b",
    "g7-hook.bad.hpp": "G7",
    "g8-verbs.bad.hpp": "G8a",
    "g9-typo.bad.hpp": "G9",
    "g10-math.bad.hpp": "G10math",
    "g10-scrape.bad.hpp": "G10scrape",
    "g11-abi.bad.hpp": "G11",
    "g12-umbrella.bad.hpp": "G12",
    "g13-getx.bad.hpp": "G13",
    "g15-raw.bad.hpp": "G15",
}


def check_negatives(entries):
    failures = []
    for name, gate in sorted(NEG_EXPECT.items()):
        fx = NEG_DIR / name
        if not fx.is_file():
            failures.append("%s: MISSING fixture" % name)
            continue
        hits = [v for v in check_file(fx, entries, gate)
                if "[%s]" % gate in v]
        if hits:
            print("negatives: %s fails %s as required" % (name, gate))
            for h in hits[:3]:
                print("    " + h)
        else:
            failures.append("%s: gate %s did NOT fire (blind gate)" % (name, gate))
    return failures


def run():
    entries = load_allowlist()
    violations = []
    for path in iter_files():
        violations.extend(check_file(path, entries))
    violations.extend(check_affinity_proof(entries))
    return violations


def main(argv):
    if "--negatives" in argv:
        entries = load_allowlist()
        failures = check_negatives(entries)
        if failures:
            print("refgate negatives FAILED:", file=sys.stderr)
            for f in failures:
                print("  - " + f, file=sys.stderr)
            return 1
        print("refgate negatives ok: every fixture fails its gate")
        return 0
    violations = run()
    if violations:
        print("refgate FAILED:", file=sys.stderr)
        for v in violations:
            print("  - " + v, file=sys.stderr)
        return 1
    print("refgate ok: no banned practices in the hand-written surface")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
