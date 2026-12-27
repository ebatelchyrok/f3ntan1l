#!/usr/bin/env python3
"""SAM-130: API pages generator + completeness gate.

Scans public headers under sdk/include/dota and sdk/include/fn
(skips detail/ and generated/ subtrees) for function declarations,
checks that each is preceded by a doc block with all four fields:

    // What: what it does.
    // Low-level: verb(s) or calls it lowers to.
    // Cost: allocations / locks / verbs per call.
    // Thread: calling thread + tick phase.

Marker matching is case-insensitive; ``lowlevel:`` is accepted too.

SAM-222 (plan_v3 U-12/D-22): pages also carry the codegen fields —
unit, thread level, phase, price class, data source (KV key / schema
field), patch version. ``--annotate-headers`` materializes the six
``Unit:`` / ``Thread level:`` / ``Phase:`` / ``Price:`` / ``Source:`` /
``Since:`` lines into every header doc block (D-22: every member carries them;
allowlist debt included) and ``--check`` gates their freshness
(ANNOTATE findings); clangd shows the header doc block, so the IDE
hint and the page agree by construction for every function.
Source of truth, in priority order: (1) the header doc lines;
(2) ``docs/api/ir_enrichment.json`` (member-IR encoding
from tools/ir/ir.py: unit, thread_level, source, game_ref, since_patch;
``--write-enrichment`` regenerates the mechanical part from function
bodies); (3) inference from the return type (unit only, and only for
real measurement types — raw types like float/bool are never units)
and from the ``Thread:``/``Cost:`` doc lines.
``Since:`` is the IR ``since_patch`` when the enrichment knows it,
"—" otherwise: a per-function build pin would both invent provenance
for old members and rewrite every page on each game update, so the
Dota build pin from ``source2-dump/EXPECTED_REVISION`` only stamps the
index as the generation moment, never a per-function Since.
The gate checks the four SAM-130 fields plus the six-field consistency
(see cmd_check); Unit/Source/Since lines never invent data ("—" means
no unit / no data backing / no known patch).

Modes:
    python tools/api_docs.py --gen               # write docs/api/*.md (+ WHERE.md)
    python tools/api_docs.py --where             # only docs/api/WHERE.md (symbol -> header)
    python tools/api_docs.py --check             # gate: fail on gaps
    python tools/api_docs.py --self-test         # negatives + IR unit-change QA
    python tools/api_docs.py --write-allowlist   # bootstrap allowlist
    python tools/api_docs.py --write-enrichment  # regen mechanical IR classes
    python tools/api_docs.py --annotate-headers # materialize codegen lines

Ratchet rule for the gate: the allowlist must equal the current debt
exactly. A new undocumented function fails the gate (document it);
a stale entry (already documented) fails too (delete the line, so the
list can only shrink).
"""

import importlib.util
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCAN = [ROOT / "sdk" / "include" / "dota", ROOT / "sdk" / "include" / "fn"]
SKIP_PARTS = {"detail", "generated"}
OUT_DIR = ROOT / "docs" / "api"
ALLOWLIST = Path(__file__).resolve().parent / "api_docs_allowlist.txt"
# SAM-222: codegen enrichment input (member-IR encoding, see tools/ir/ir.py).
IR_ENRICHMENT = ROOT / "docs" / "api" / "ir_enrichment.json"
EXPECTED_REVISION = ROOT / "source2-dump" / "EXPECTED_REVISION"
# Measurement units that double as C++ return types (SAM-222, D-22).
# Only these may render as "Unit: X (тип возврата)": the IDE hover shows
# the same signature, so the page unit and the hint cannot drift apart.
# Raw tokens (void/bool/int/float/...) are NOT units: a predicate or a
# counter has no unit of measurement, and the page must say so ("—")
# instead of presenting the return type as a unit.
UNIT_TOKENS = frozenset({
    "Distance", "Duration", "Damage", "Mana", "Health", "Percent",
    "Speed", "Angle", "AngleDeg", "Gold",
})
REF_RE = re.compile(r"\b(FieldId::[A-Za-z_0-9]+|SpecialKey::[A-Za-z_0-9]+|"
                    r"fields::[A-Za-z_0-9]+|"
                    r"Data_[A-Za-z_0-9]+|db::[A-Za-z_0-9:]+)\b")
# Data-backing tokens inside inline function bodies: KV specials and
# schema fields. collect_backing() attributes them to the enclosing
# function; the page Source: line quotes them verbatim.
BACKING_RE = re.compile(r"\b(SpecialKey::[A-Za-z_0-9]+|"
                        r"fields::[A-Za-z_0-9]+|"
                        r"FieldId::[A-Za-z_0-9]+)")
# Semantic unit of a KV special key by name (the C++ return type of the
# accessor is often a bare float; the key itself carries the meaning).
# Keys not listed here have no known unit (predicates, flags, ids).
KEY_UNITS = {
    "SpecialKey::Damage": "Damage",
    "SpecialKey::Radius": "Distance",
    "SpecialKey::AoeRadius": "Distance",
    "SpecialKey::CastRange": "Distance",
    "SpecialKey::HealthCost": "Health",
    "SpecialKey::HealAmount": "Health",
    "SpecialKey::Heal": "Health",
    "SpecialKey::HealthRestore": "Health",
    "SpecialKey::Cooldown": "Duration",
    "SpecialKey::AbilityCooldown": "Duration",
    "SpecialKey::StunDuration": "Duration",
    "SpecialKey::ManaCost": "Mana",
}
# Header doc lines carrying the D-22 codegen fields (also shown by clangd,
# so the IDE hint and the page agree by construction). Since rides the same
# managed block: "—" until the IR carries per-function provenance (the build
# pin is a generation stamp, never provenance), so a future since_patch
# reaches the hint and the page with no gate change.
CODEGEN_FIELDS = ("Unit", "Thread level", "Phase", "Price", "Source", "Since")
CODEGEN_RES = {
    "Unit": re.compile(r"unit\s*:", re.I),
    "Thread level": re.compile(r"thread[\s\-]?level\s*:", re.I),
    "Phase": re.compile(r"phase\s*:", re.I),
    "Price": re.compile(r"price\s*:", re.I),
    "Source": re.compile(r"source\s*:", re.I),
    "Since": re.compile(r"since\s*:", re.I),
}
THREAD_GAME_RE = re.compile(
    r"game[\s\-]?thread|игров|game[\s\-]?(tick|side)\b|\(game\)"
    r"|\bgame\.|кроме Game|на Game|GameCtx", re.I)
THREAD_DRAW_RE = re.compile(
    r"draw[\s\-]?thread|поток отрисовки|^\W*отрисовка", re.I)
PHASE_RE = re.compile(
    r"phase|фаза|tick|тик|\bThink\b|\bOrders\b|\bRead\b|\bDraw\b")

FN_RE = re.compile(
    r"([A-Za-z_~][A-Za-z0-9_:~]*)\s*\(([^;{}]*)\)\s*([^;{}]*?)([;{])",
    re.S,
)
KEYWORDS = {
    "if", "for", "while", "switch", "catch", "return", "sizeof",
    "decltype", "static_assert", "requires", "using", "typedef", "new",
    "delete", "typename", "template", "namespace", "class", "struct",
    "enum", "union", "public", "private", "protected", "constexpr",
    "noexcept", "void", "bool", "int", "auto", "alignas", "alignof",
}
FIELD_RES = {
    "What": re.compile(r"what\s*:", re.I),
    "Low-level": re.compile(r"low[\s\-]?level\s*:", re.I),
    "Cost": re.compile(r"cost\s*:", re.I),
    "Thread": re.compile(r"thread\s*:", re.I),
}
TYPE_RE = re.compile(r"^\s*(template\s*<[^;{}]*>\s*)?(class|struct)\s+(\w+)")
NS_RE = re.compile(r"^\s*namespace\s+([\w:]*)")


def strip_strings(line):
    out = []
    i, n = 0, len(line)
    while i < n:
        c = line[i]
        if c in "\"'":
            q = c
            i += 1
            while i < n and line[i] != q:
                if line[i] == "\\":
                    i += 1
                i += 1
            i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def is_public_fn(match, decl, cls_stack):
    name = match.group(1).split("::")[-1]
    tail = match.group(3)
    if not name or name in KEYWORDS:
        return False
    if name.isupper():
        return False  # MACRO(...)
    if "operator" in decl.split("(", 1)[0]:
        return False
    if decl.lstrip().startswith("friend"):
        return False
    if "=" in tail:
        return False  # = default / = delete / = 0
    short = name.lstrip("~")
    if cls_stack and short == cls_stack[-1][0]:
        return False  # ctor / dtor
    return True


def parse_file(path, bodies=None):
    """Return list of dicts: name, qual, sig, doc.

    When bodies is a dict, inline definitions also contribute their body
    text: bodies[short_name][qual] gains the set of data-backing tokens
    (``SpecialKey::…``, ``fields::…``, ``FieldId::…``) found in the body.
    Per-qual attribution (never merged across classes): overrides keep
    their own backing; an ambiguous short name never leaks tokens into
    an unrelated same-named function.
    """
    text = path.read_text(encoding="utf-8").replace("\r\n", "\n")
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    funcs = []
    depth = 0
    ns_stack = []   # (name, depth)
    cls_stack = []  # (name, depth)
    buf = ""
    pending_doc = []
    skip_until = None  # body level to skip until depth drops below it
    cap = None  # body lines of the definition being captured (or None)
    cap_key = None

    def in_hidden():
        for name, _ in ns_stack:
            if name in ("detail", "internal", "test", "tests"):
                return True
            if name.startswith("detail"):
                return True
        for name, _ in cls_stack:
            if "Detail" in name or "Internal" in name or "Test" in name:
                return True
        return False

    def record(decl, doc):
        if re.search(r"\bconcept\b", decl):
            return None  # concept definition, not a function
            # `A::kTraits.Has(..)` inside is a call expression, not a
            # declaration (else it misreports as `dota::abilities::Has`
            # and can never be documented)
        # A leading `[[deprecated("Use X")]]` (possibly multi-line) is not
        # the declarator: without stripping, FN_RE latches onto
        # `deprecated(` and reports a phantom `deprecated` member while
        # the real function (and its ctor filter) is missed.
        decl_fn = re.sub(r"\[\[.*?\]\]", "", decl, flags=re.S)
        fm = FN_RE.search(decl_fn)
        if fm and is_public_fn(fm, decl, cls_stack) and not in_hidden():
            short = fm.group(1).split("::")[-1].lstrip("~")
            qual = "::".join(
                [n for n, _ in ns_stack if n]
                + [c for c, _ in cls_stack]
                + [short]
            )
            funcs.append({
                "name": fm.group(1),
                "qual": qual,
                "sig": re.sub(r"\s+", " ", decl)[:240],
                "doc": doc,
                "line": buf_line or 0,
            })
            return (qual, short)
        return None

    buf_line = None
    in_macro = False
    for lineno, raw in enumerate(text.split("\n"), 1):
        line = raw.rstrip()
        code = line.split("//", 1)[0] if "//" in line else line
        stripped = code.strip()
        nos = strip_strings(code)
        if stripped.startswith("#"):
            # Multi-line `#define ... \` bodies are not declarations:
            # without tracking, a function-looking line inside the body
            # (e.g. `DOTA_ITEM_COMMON_METHODS`, `DOTA_SCRIPT`) is recorded
            # and later annotated, and the inserted `//` lines eat the
            # trailing `\` and terminate the macro (MSVC C2270/C2065,
            # f3n redefinition). Track continuation instead.
            in_macro = raw.rstrip().endswith("\\")
            pending_doc = []
            buf = ""
            buf_line = None
            continue
        if in_macro:
            in_macro = raw.rstrip().endswith("\\")
            pending_doc = []
            buf = ""
            buf_line = None
            continue
        if not stripped:
            if not buf.strip():
                if "//" in line:
                    pending_doc.append(line.split("//", 1)[1].strip())
                else:
                    pending_doc = []  # blank line breaks the doc block
            else:
                buf += " "
            continue
        if skip_until is not None:
            if cap is not None:
                cap.append(code)
            depth += nos.count("{") - nos.count("}")
            if depth < skip_until:
                skip_until = None
                if cap is not None and bodies is not None:
                    short, qual = cap_key
                    slot = bodies.setdefault(short, {}).setdefault(qual, set())
                    for tok in BACKING_RE.findall("\n".join(cap)):
                        slot.add(tok)
                cap, cap_key = None, None
                while ns_stack and ns_stack[-1][1] > depth:
                    ns_stack.pop()
                while cls_stack and cls_stack[-1][1] > depth:
                    cls_stack.pop()
                pending_doc = []
            continue
        if re.fullmatch(r"}+", stripped) and "(" not in buf:
            # A lone namespace/scope closer (`} // namespace foo`): it is
            # structural, not declaration text. Without this it glues onto
            # the next declaration and poisons the whole scope (low.hpp
            # lost all 40 functions this way: `} // namespace dota::detail`
            # merged with `namespace dota::low { ...` into one bad decl).
            # Only outside function bodies: inside, the skip_until arm
            # above owns every `}` (a lone `}` there closes the body).
            depth += nos.count("{") - nos.count("}")
            while ns_stack and ns_stack[-1][1] > depth:
                ns_stack.pop()
            while cls_stack and cls_stack[-1][1] > depth:
                cls_stack.pop()
            pending_doc = []
            buf_line = None
            if not buf.strip():
                continue
            buf = ""  # unreachable in valid headers; never carry a closer
            continue
        if not buf.strip():
            buf_line = lineno
        buf += nos + " "
        opens = buf.count("{") - buf.count("}")
        if ";" in nos and opens <= 0:
            decl, buf = buf.strip(), ""
            doc, pending_doc = pending_doc, []
            depth += decl.count("{") - decl.count("}")
            record(decl, doc)
            buf_line = None
            while ns_stack and ns_stack[-1][1] > depth:
                ns_stack.pop()
            while cls_stack and cls_stack[-1][1] > depth:
                cls_stack.pop()
        elif opens > 0:
            # Unmatched '{' in buf: it opens a type, a namespace,
            # or a function body.
            decl, buf = buf.strip(), ""
            doc, pending_doc = pending_doc, []
            depth += decl.count("{") - decl.count("}")
            m = TYPE_RE.match(decl)
            nsm = NS_RE.match(decl)
            if nsm and "operator" not in decl:
                for seg in nsm.group(1).split("::"):
                    ns_stack.append((seg, depth))
            elif m:
                cls_stack.append((m.group(3), depth))
            else:
                got = record(decl, doc)
                skip_until = depth  # body level; stop when depth drops below
                if bodies is not None and got is not None:
                    cap, cap_key = [decl], (got[1], got[0])
            while ns_stack and ns_stack[-1][1] > depth:
                ns_stack.pop()
            while cls_stack and cls_stack[-1][1] > depth:
                cls_stack.pop()
            buf_line = None
    return funcs


def doc_fields(doc_lines):
    joined = "\n".join(doc_lines)
    return {k: (rx.search(joined) is not None) for k, rx in FIELD_RES.items()}


def doc_text(doc_lines, key):
    """First `key:` doc line (without the marker), else ''.

    Anchored to the line start: a What: line that merely mentions the
    word "cost" must never pose as the Cost: line.
    """
    rx = re.compile(r"^\s*%s\s*:" % key, re.I)
    for d in doc_lines:
        if rx.match(d):
            return rx.sub("", d).strip()
    return ""


_FIELD_START_RE = re.compile(r"^\s*[A-Za-zА-Яа-яЁё][\w \-/]*\s*:")


def doc_text_full(doc_lines, key):
    """`key:` doc block (first line + wrapped continuations), else ''.

    A `Cost:`/`Thread:` entry often wraps onto the next doc line(s);
    those continuations belong to the field until a new `Key:` marker
    starts. Without this the generated `Price:`/`Phase:` line is cut
    mid-sentence ("adds one", "on the").
    """
    rx = re.compile(r"^\s*%s\s*:" % re.escape(key), re.I)
    for i, d in enumerate(doc_lines):
        if rx.match(d):
            parts = [rx.sub("", d).strip()]
            for cont in doc_lines[i + 1:]:
                if _FIELD_START_RE.match(cont):
                    break
                if cont.strip():
                    parts.append(cont.strip())
            return " ".join(parts)
    return ""


def ir_match_hit(match, hay):
    """True when the page-join hint names a whole token in the haystack.

    A plain substring is not enough: ``values::At`` must not fire on
    ``values::AtGains``. Fast substring prefilter, then a boundary check.
    """
    if not match or match not in hay:
        return False
    return re.search(r"(?<![\w:])" + re.escape(match) + r"(?![\w])",
                     hay) is not None


def load_enrichment(path=IR_ENRICHMENT):
    """[member] from the committed member IR (SAM-222, D-22).

    Every member is validated with tools/ir/ir.py::check_member, so a bad
    unit or thread_level fails the generation instead of landing on a page.
    A list (not a game_ref map): one backing key may back several
    functions, each with its own page-join `match`.
    """
    if not path.exists():
        return []
    doc = json.loads(path.read_text(encoding="utf-8"))
    spec = importlib.util.spec_from_file_location(
        "fentanyl_ir", ROOT / "tools" / "ir" / "ir.py")
    irmod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(irmod)
    out = []
    for cls in doc.get("classes", []):
        for m in cls.get("fields", []):
            irmod.check_member(m, "%s:%s" % (path.name, cls.get("name")))
            if m.get("game_ref"):
                out.append(m)
    return out


def read_build_pin():
    try:
        return EXPECTED_REVISION.read_text(encoding="utf-8").strip()
    except OSError:
        return "unknown"


def infer_unit(sig):
    """D-22 unit from the C++ return type (what the IDE hover shows)."""
    head = sig.split("(", 1)[0]
    toks = re.findall(r"[A-Za-z_][A-Za-z_0-9]*", head)
    skip = {"static", "constexpr", "const", "inline", "virtual",
            "friend", "explicit", "noexcept", "typename"}
    toks = [t for t in toks if t not in skip]
    if len(toks) >= 2 and toks[-2] in UNIT_TOKENS:
        return toks[-2]
    return ""


def codegen_field(doc_lines, key):
    """Header `Key:` doc line for a D-22 codegen field ('' when absent).

    Unlike doc_text, this matches only the marker at the start of the
    doc line, so `Thread:` and `Thread level:` never read each other.
    """
    rx = CODEGEN_RES[key]
    for d in doc_lines:
        if rx.match(d.strip()):
            return rx.sub("", d.strip()).strip()
    return ""


def map_thread_level(thread_doc):
    """Thread: doc line -> IR thread level ('' when the doc says nothing)."""
    if not thread_doc:
        return ""
    if THREAD_GAME_RE.search(thread_doc):
        return "Game"
    if THREAD_DRAW_RE.search(thread_doc):
        return "Draw"
    return "Any"


def map_phase(thread_doc):
    """Thread: doc line -> quoted phase constraint ('' when not mentioned)."""
    if thread_doc and PHASE_RE.search(thread_doc):
        return thread_doc
    return ""


def _negated(lower, word_rx):
    """True when `word_rx` occurs only under a no/without/без negation."""
    for m in word_rx.finditer(lower):
        before = lower[max(0, m.start() - 12):m.start()]
        if re.search(r"(no|without|без|не\s)\s*$", before):
            continue
        return False
    return True


def map_price_class(cost_doc):
    """Cost: doc block -> R-20 price class ('' when no signal to classify).

    R-20: `Free` from the snapshot (or const-evaluated work that is free
    at runtime), `Cheap` one bridge crossing, `Costly` a schema walk or
    search, `Heavy` an allocation or syscall. The class is a stable
    token; the verbatim cost detail rides along after an em dash on the
    page (and in the header line). No recognized signal means no class
    (''), never an invented one: the page then shows the raw Cost: text.
    """
    if not cost_doc:
        return ""
    lower = cost_doc.lower()
    alloc_rx = re.compile(r"alloc|heap|куч|new\s+\w+\s*\[")
    if alloc_rx.search(lower) and not _negated(lower, alloc_rx):
        return "Heavy"
    if re.search(r"syscall|system call|системный вызов", lower):
        return "Heavy"
    const_rx = re.compile(r"constexpr|consteval|const-eval|конст")
    free_rx = re.compile(r"free at runtime|no runtime|zero-?cost|нулев")
    if const_rx.search(lower) and free_rx.search(lower):
        return "Free"
    walk_rx = re.compile(
        r"schema|проход|поиск|search|walk|lookup|перебор|таблиц|"
        r"per-modifier|per active|candidate|кандидат")
    if walk_rx.search(lower) and not _negated(lower, walk_rx):
        return "Costly"
    verb_rx = re.compile(r"verb|глагол|вызов|переход")
    if verb_rx.search(lower):
        if re.search(r"\bone\b|\bsingle\b|единствен|\bодин\b|\b1\b",
                     lower):
            return "Cheap"
        return "Costly"
    snap_rx = re.compile(r"snapshot|снимок|снэпшот|cache|кэш")
    if snap_rx.search(lower):
        return "Free"
    noalloc_rx = re.compile(
        r"no alloc|without alloc|без аллока|нет аллока|no locks?|"
        r"without locks?|без блокировок|lock-?free")
    if noalloc_rx.search(lower):
        return "Cheap"
    return ""


def func_backing_tokens(func, backing):
    """Sorted data-backing tokens for a function (body scan + doc).

    Body tokens come from this exact qual only: same-named functions in
    other scopes never share a backing (the old single-owner fallback
    attributed e.g. `FieldId::m_bIsAncient` to the unrelated
    `CCamp::IsAncient`, whose body only compares `Tier()`).
    """
    short = func["qual"].split("::")[-1]
    per_qual = backing.get(short, {})
    if func["qual"] in per_qual:
        toks = set(per_qual[func["qual"]])
    else:
        toks = set()
    hay = "%s %s %s" % (func["qual"], func["sig"],
                        "\n".join(func["doc"]))
    toks.update(REF_RE.findall(hay))
    return sorted(toks)


def m_source(m):
    """D-22 source cell: backing kind + file/module + key or schema field."""
    base = "%s %s" % (m.get("source", "?"), m.get("game_ref", "?"))
    mod = (m.get("module") or "").strip()
    return "%s (%s)" % (base, mod) if mod else base


def clean_unit(value):
    """A raw return type is not a unit: only measurement units survive.

    UNIT_TOKENS (Distance/Duration/...) render as-is, including the
    generator's own "<U> (тип возврата)" spelling; everything else
    ("float", "bool", hand-written raw types) means no unit ("").
    """
    if not value or value == "—":
        return value
    m = re.fullmatch(r"(.+?)\s*\(тип возврата\)", value.strip())
    base = (m.group(1).strip() if m else value.strip())
    return value.strip() if base in UNIT_TOKENS else ""


def enrich_lines(func, enrichment, build, backing=None):
    """Render the six D-22 codegen lines for one function page entry.

    Priority per field: header `Unit:`/`Thread level:`/`Phase:`/`Price:`
    /`Source:` doc line (the same text clangd shows) > IR enrichment >
    inference from the return type / `Thread:` / `Cost:` doc lines.
    Raw types are never units (see clean_unit): a "float"/"bool" unit from
    IR or from a header line falls back to return-type inference ("—"
    when the return type is not a measurement unit either).
    """
    sig = func["sig"]
    hay = "%s %s %s" % (func["qual"], sig, "\n".join(func["doc"]))
    hits = [m for m in enrichment
            if ir_match_hit(m.get("match", m.get("game_ref", "")), hay)]
    backing_toks = func_backing_tokens(func, backing or {})
    header_unit = clean_unit(codegen_field(func["doc"], "Unit"))
    units = sorted({m["unit"] for m in hits if m.get("unit") in UNIT_TOKENS})
    if header_unit:
        unit = header_unit
    elif len(units) == 1:
        unit = units[0]
    elif infer_unit(sig):
        unit = "%s (тип возврата)" % infer_unit(sig)
    else:
        unit = "—"
    header_level = codegen_field(func["doc"], "Thread level")
    levels = sorted({m["thread_level"] for m in hits
                     if m.get("thread_level")})
    thread_doc = doc_text_full(func["doc"], "thread")
    if header_level:
        level = header_level
    elif len(levels) == 1:
        level = levels[0]
    elif map_thread_level(thread_doc):
        level = map_thread_level(thread_doc)
    else:
        level = "—"
    header_phase = codegen_field(func["doc"], "Phase")
    if header_phase:
        phase = header_phase
    elif map_phase(thread_doc):
        phase = map_phase(thread_doc)
    else:
        phase = "—"
    header_price = codegen_field(func["doc"], "Price")
    cost_doc = doc_text_full(func["doc"], "cost")
    if header_price:
        price = header_price
    elif cost_doc:
        cls = map_price_class(cost_doc)
        price = "%s — %s" % (cls, cost_doc) if cls else cost_doc
    else:
        price = "—"
    header_source = codegen_field(func["doc"], "Source")
    if header_source:
        source = header_source
    elif hits:
        # One row per game_ref: hand-written and generated hits for the
        # same key (e.g. `SpecialKey::Radius` with and without a module)
        # collapse, preferring the module-qualified (longer) spelling.
        by_ref: dict[str, str] = {}
        for m in hits:
            ref = m.get("game_ref", "?")
            cell = m_source(m)
            if ref not in by_ref or len(cell) > len(by_ref[ref]):
                by_ref[ref] = cell
        src = "; ".join(sorted(by_ref.values()))
        extra = sorted(set(backing_toks)
                       - {m.get("game_ref", "?") for m in hits})
        source = src + ("; " + " ".join(extra) if extra else "")
    elif backing_toks:
        source = " ".join(backing_toks)
    else:
        source = "—"
    since = "; ".join(sorted({m["since_patch"] for m in hits
                               if m.get("since_patch")}))
    since_v = since if since else "—"
    return ["- **Unit:** %s" % unit,
            "- **Thread level:** %s" % level,
            "- **Phase:** %s" % phase,
            "- **Price:** %s" % price,
            "- **Source:** %s" % source,
            "- **Since:** %s" % since_v]


def collect():
    """Return {relpath: [func, ...]} for all scanned headers."""
    all_funcs = {}
    for base in SCAN:
        for path in sorted(base.rglob("*.hpp")):
            rel = path.relative_to(ROOT).as_posix()
            if any(part in SKIP_PARTS for part in path.relative_to(base).parts):
                continue
            funcs = parse_file(path)
            if funcs:
                all_funcs[rel] = funcs
    return all_funcs


def collect_backing(all_funcs=None):
    """{short_name: {qual: {backing tokens}}} from inline function bodies."""
    bodies = {}
    for base in SCAN:
        for path in sorted(base.rglob("*.hpp")):
            if any(part in SKIP_PARTS for part in path.relative_to(base).parts):
                continue
            parse_file(path, bodies)
    return bodies


ENRICHMENT_GENERATED_MARK = "tools/api_docs.py --write-enrichment"


def return_type_head(sig):
    """Informational member type: the C++ return type without qualifiers."""
    head = re.sub(r"\[\[.*?\]\]", "", sig.split("(", 1)[0])
    toks = re.findall(r"[A-Za-z_][A-Za-z_0-9:]*|\*", head)
    skip = {"static", "constexpr", "const", "inline", "virtual",
            "friend", "explicit", "noexcept", "typename", "constexpr",
            "nodiscard", "namespace", "template", "concept", "requires",
            "decltype"}
    toks = [t for t in toks if t not in skip]
    if len(toks) >= 2:
        toks = toks[:-1]  # last head token is the function name
    return " ".join(toks) or "auto"


def build_enrichment(all_funcs, backing):
    """Two generated classes: KV-backed and schema-backed accessors.

    One member per (function, backing-key) pair: unit from the key
    semantics (KEY_UNITS) or the typed return, thread_level omitted (the
    per-function Thread: doc mapping in enrich_lines is more precise),
    source kv for SpecialKey:: / offline for schema fields, match = the
    function qual (page-join hint), doc = traceability to the header.
    """
    kv_fields, schema_fields = [], []
    for rel, funcs in sorted(all_funcs.items()):
        for f in funcs:
            short = f["qual"].split("::")[-1]
            per_qual = backing.get(short, {})
            # Exact qual only (see func_backing_tokens): no single-owner
            # fallback, it fabricates backings for unrelated same-named
            # functions.
            if f["qual"] in per_qual:
                toks = per_qual[f["qual"]]
            else:
                toks = set()
            for tok in sorted(toks):
                member = {"name": short, "type": return_type_head(f["sig"]),
                          "offset": 0, "size": 0,
                          "game_ref": tok, "match": f["qual"],
                          "module": ("scripts/npc/npc_abilities.txt + "
                                     "npc_items.txt")
                          if tok.startswith("SpecialKey::") else "server",
                          "doc": "backed by %s in %s" % (tok, rel)}
                if tok.startswith("SpecialKey::"):
                    member["source"] = "kv"
                    unit = KEY_UNITS.get(tok) or infer_unit(f["sig"])
                    if unit:
                        member["unit"] = unit
                    kv_fields.append(member)
                else:
                    member["source"] = "offline"
                    unit = infer_unit(f["sig"])
                    if unit:
                        member["unit"] = unit
                    schema_fields.append(member)
    kv_fields.sort(key=lambda m: (m["match"], m["game_ref"]))
    schema_fields.sort(key=lambda m: (m["match"], m["game_ref"]))
    kv_fields = _dedupe_members(kv_fields)
    schema_fields = _dedupe_members(schema_fields)
    return [
        {"name": "kv_special_backed",
         "module": "scripts/npc/npc_abilities.txt + npc_items.txt",
         "generated_by": ENRICHMENT_GENERATED_MARK,
         "fields": kv_fields},
        {"name": "schema_field_backed",
         "module": "server",
         "generated_by": ENRICHMENT_GENERATED_MARK,
         "fields": schema_fields},
    ]


def _dedupe_members(fields):
    """Drop byte-identical member rows (same backing seen twice)."""
    seen, out = set(), []
    for m in fields:
        key = json.dumps(m, sort_keys=True)
        if key not in seen:
            seen.add(key)
            out.append(m)
    return out


def cmd_write_enrichment(all_funcs, backing):
    """Regenerate the mechanical classes of ir_enrichment.json in place.

    Hand-written classes are preserved; generated ones (marked
    `generated_by`) are replaced. Output stays valid per
    tools/ir/ir.py::check_member (load_enrichment re-validates on read).
    """
    generated = build_enrichment(all_funcs, backing)
    try:
        doc = json.loads(IR_ENRICHMENT.read_text(encoding="utf-8"))
    except OSError:
        doc = {"ir_version": "1.0.0", "note": "", "classes": []}
    kept = [c for c in doc.get("classes", [])
            if c.get("generated_by") != ENRICHMENT_GENERATED_MARK]
    doc["classes"] = kept + generated
    IR_ENRICHMENT.write_text(json.dumps(doc, indent=2,
                                        ensure_ascii=False) + "\n",
                             encoding="utf-8")
    n = sum(len(c["fields"]) for c in generated)
    print("enrichment: %d generated fields in %d classes (+%d hand-written) -> %s"
          % (n, len(generated), sum(len(c.get("fields", [])) for c in kept),
             IR_ENRICHMENT))
    return 0


def header_codegen_block(func, enrichment, build, backing):
    """The six `// Key: value` lines for a function (D-22: every member)."""
    stripped = [d for d in func["doc"]
                if not re.match(r"\s*(?:" + "|".join(CODEGEN_FIELDS) + r")\s*:",
                                d, re.I)]
    probe = dict(func)
    probe["doc"] = stripped
    lines = enrich_lines(probe, enrichment, build, backing)
    vals = {}
    for ln in lines:
        m = re.match(r"- \*\*(\w[\w ]*):\*\* (.*)", ln)
        if m:
            vals[m.group(1)] = m.group(2)
    return ["// %s: %s" % (k, vals.get(k, "—")) for k in CODEGEN_FIELDS]


def _doc_span(lines, decl_idx):
    """(end, doc_lines): the `//` block above the declaration line."""
    end = decl_idx - 1
    while end >= 0 and re.match(r"^\s*//", lines[end]):
        end -= 1
    return end, lines[end + 1:decl_idx]


def _managed_kv(line):
    """(key, value) for a tool-owned codegen doc line, else None.

    Accepts both shapes: raw header lines (`// Unit: X`) and parsed doc
    entries (`Unit: X`, `//` already stripped by parse_file).
    """
    m = re.match(r"^\s*(?://\s*)?(Unit|Thread level|Phase|Price|Source|Since)"
                 r"\s*:(.*)$", line, re.I)
    if not m:
        return None
    return (m.group(1).lower(), m.group(2).strip())


def _managed_want(func, enrichment, build, backing):
    """Expected tool-owned (key, value) pairs for a doc block."""
    out = []
    for b in header_codegen_block(func, enrichment, build, backing):
        kv = _managed_kv(b)
        if kv is not None:
            out.append(kv)
    return out


def _managed_have(doc_lines):
    """Tool-owned (key, value) pairs already present in a doc block."""
    return [kv for kv in (_managed_kv(d) for d in doc_lines)
            if kv is not None]


def _managed_re():
    return re.compile(r"^\s*//\s*(?:" + "|".join(CODEGEN_FIELDS) +
                      r")\s*:", re.I)


def _doc_indent(doc_lines, decl_line):
    kept = [d for d in doc_lines if _managed_kv(d) is None]
    return re.match(r"\s*", (kept or [decl_line] or [""])[0]).group(0)


def _macro_body_lines(lines):
    r"""1-based line numbers inside multi-line `#define ... \` bodies."""
    out = set()
    in_macro = False
    for i, raw in enumerate(lines, 1):
        s = raw.strip()
        if s.startswith("#"):
            in_macro = raw.rstrip().endswith("\\")
            continue
        if in_macro:
            out.add(i)
            if not raw.rstrip().endswith("\\"):
                in_macro = False
    return out


def cmd_annotate_headers(all_funcs, enrichment, build, backing):
    """Materialize codegen lines into every header doc block (D-22).

    Every function is annotated (Thread:/Cost:/return type map to
    unit/level/phase/price; Source: names the backing or "—"): the six
    `// Unit:`…`// Source:` markers are tool-owned, hand-written text
    around them is preserved. The same text renders on the page, so the
    IDE hint (clangd shows the header doc block) and the page agree by
    construction — including allowlist-debt functions, which gain a
    tool-owned block above the declaration (inference/"—" until they
    are documented). Idempotent: re-running changes nothing when
    headers and inference agree.
    """
    targets = {}  # path -> [(line, [codegen lines])]
    for rel, funcs in sorted(all_funcs.items()):
        for f in funcs:
            if not f.get("line"):
                continue
            targets.setdefault(rel, []).append(
                (f["line"], header_codegen_block(f, enrichment, build,
                                                 backing)))
    changed_files, changed_blocks = 0, 0
    for rel, items in sorted(targets.items()):
        path = ROOT / rel
        lines = path.read_text(encoding="utf-8").split("\n")
        macro_lines = _macro_body_lines(lines)
        file_changed = False
        for lineno, block in sorted(items, reverse=True):
            if lineno in macro_lines:
                continue
            decl_idx = lineno - 1  # 0-based declaration line
            end, doc_lines = _doc_span(lines, decl_idx)
            kept = [d for d in doc_lines if not _managed_re().match(d)]
            indent = _doc_indent(doc_lines, lines[decl_idx]
                                 if decl_idx < len(lines) else "")
            block = [indent + b for b in block]
            new_block = kept + block
            if new_block != doc_lines:
                lines[end + 1:decl_idx] = new_block
                file_changed = True
                changed_blocks += 1
        if file_changed:
            path.write_text("\n".join(lines), encoding="utf-8")
            changed_files += 1
    print("annotate-headers: %d blocks in %d headers" %
          (changed_blocks, changed_files))
    return 0


def check_annotate_headers(all_funcs, enrichment, build, backing):
    """Header codegen lines drifted from the generator (empty = fresh).

    Read-only mirror of cmd_annotate_headers: for every function the
    six tool-owned `// Unit:`…`// Since:` lines must equal what the
    generator would write. Fix with --annotate-headers.
    """
    findings = []
    for rel, funcs in sorted(all_funcs.items()):
        documented = [f for f in funcs if f.get("line")]
        if not documented:
            continue
        try:
            lines = (ROOT / rel).read_text(encoding="utf-8").split("\n")
        except OSError as e:
            findings.append("%s: unreadable (%s)" % (rel, e))
            continue
        macro_lines = _macro_body_lines(lines)
        for f in documented:
            if f["line"] in macro_lines:
                continue
            decl_idx = f["line"] - 1
            _end, doc_lines = _doc_span(lines, decl_idx)
            want = _managed_want(f, enrichment, build, backing)
            if _managed_have(doc_lines) != want:
                findings.append(
                    "%s:%s: codegen lines drift, run python "
                    "tools/api_docs.py --annotate-headers" % (rel, f["qual"]))
    return findings


def page_name(rel):
    """Unique page file for a header relpath (no basename collisions).

    Dotted sdk-relative path: sdk/include/dota/units.hpp -> dota.units.md,
    sdk/include/dota/items/pipe.hpp -> dota.items.pipe.md. Two headers
    never share a page again (dota/fn bricks+units used to overwrite
    each other, silently dropping e.g. dota::Distance).
    """
    stem = Path(rel).relative_to("sdk/include").with_suffix("")
    return ".".join(stem.parts) + ".md"


def undocumented_set(all_funcs):
    missing = set()
    for rel, funcs in all_funcs.items():
        for f in funcs:
            fields = doc_fields(f["doc"])
            if not all(fields.values()):
                missing.add("%s:%s" % (rel, f["qual"]))
    return missing


def read_allowlist():
    if not ALLOWLIST.exists():
        return set()
    out = set()
    for line in ALLOWLIST.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            out.add(line)
    return out


def page_footer():
    # Unconditional: docs/api/CHANGES.md is committed (V-11), so the footer
    # never depends on an untracked workspace file (that used to flip every
    # page to "stale" right after a local `decay-gates` run).
    return ("---\n"
            "*См. также: [справочник ошибок](../errors/README.md) · "
            "[как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). "
            "Сгенерировано `tools/api_docs.py --gen` из заголовков + "
            "`docs/api/ir_enrichment.json` (SAM-222).")


def render_all(all_funcs, enrichment=None, build=None, backing=None):
    """{out_name: markdown} for every generated file (no writes)."""
    if enrichment is None:
        enrichment = load_enrichment()
    if build is None:
        build = read_build_pin()
    if backing is None:
        backing = collect_backing()
    rendered = {}
    total = documented = 0
    rows = []
    footer = page_footer()
    for rel, funcs in sorted(all_funcs.items()):
        name = page_name(rel)
        lines = ["# API: `%s`" % rel, ""]
        n_doc = 0
        for f in funcs:
            total += 1
            fields = doc_fields(f["doc"])
            ok = all(fields.values())
            n_doc += ok
            if ok:
                documented += 1
            lines.append("## `%s`" % f["qual"])
            lines.append("")
            lines.append("```cpp")
            lines.append(f["sig"])
            lines.append("```")
            lines.append("")
            for key in ("What", "Low-level", "Cost", "Thread"):
                if fields[key]:
                    # Full field text with the marker stripped
                    # (doc_text_full): printing the raw doc line keeps its
                    # own "What:" prefix and renders "- **What:** What: …".
                    lines.append("- **%s:** %s"
                                 % (key, doc_text_full(f["doc"], key)))
                else:
                    lines.append("- **%s:** TODO" % key)
            lines.extend(enrich_lines(f, enrichment, build, backing))
            lines.append("")
        lines.append(footer)
        rendered[name] = "\n".join(lines)
        rows.append((rel, len(funcs), n_doc))
    index = ["# API index (SAM-130, generated by `tools/api_docs.py`)", ""]
    index.append("Doc-block convention: `What:`, `Low-level:`, `Cost:`, `Thread:`.")
    index.append("Headers under `detail/` and `generated/` are out of scope")
    index.append("(internals / codegen output).")
    index.append("")
    index.append("## Поля кодогена (SAM-222, план v3 §D-22) — приоритет источников")
    index.append("")
    index.append("1. строка `Unit:`/`Thread level:`/`Phase:`/`Price:`/`Source:` "
                 "в док-блоке заголовка — `tools/api_docs.py --annotate-headers` "
                 "материализует её в каждую функцию (D-22: и в allowlist-долг), "
                 "`--check` гейтит свежесть (ту же строку показывает clangd "
                 "в подсказке IDE);")
    index.append("2. `docs/api/ir_enrichment.json` "
                 "(`--write-enrichment` собирает её из тел функций);")
    index.append("3. вывод: единица — из типа возврата (только настоящие единицы "
                 "измерения: `Distance`/`Duration`/`Damage`/`Mana`/`Health`/`Gold`/…; "
                 "сырые типы вроде `float`/`bool` единицей не считаются); уровень/фаза — из строки "
                 "`Thread:` (включая русские, с учётом продолжений); цена — класс R-20 "
                 "(`Free`/`Cheap`/`Costly`/`Heavy`) по строке `Cost:`, детали — там же; источник — "
                 "токены `SpecialKey::…`/`FieldId::…`/`fields::…` из тела и дока с файлом/модулем. "
                 "Пункт 3 виден на странице всегда; подсказка IDE берёт пункт 1, "
                 "поэтому совпадает со страницей по построению.")
    index.append("- версия патча — `Since:`: IR `since_patch`, если известен, иначе «—» "
                 "(сборка Dota %s — штамп генерации индекса, не провенанс функции)." % build)
    index.append("- «—» означает отсутствие данных (нет единицы / нет бэкинга / "
                 "функция без док-блока из allowlist-долга), а не пропуск генератора.")
    index.append("")
    index.append("## См. также")
    index.append("")
    index.append("- [Справочник ошибок](../errors/README.md) (`docs/errors/registry.json`, "
                 "коды E-xxxx; explain: `python tools/f3n.py explain E1203`).")
    index.append("- [Как выбрать стиль](../choose-style.md) (план v3 §Y-26: Chart/Script/On/Rx/"
                 "Systems/Utility/Rules — `f3n new --style …`).")
    index.append("- [Изменения](CHANGES.md) (`python tools/changelog.py "
                 "--docs-out docs/api/CHANGES.md`; публикуется вместе с доками, V-11).")
    index.append("- Поточечные diff патча — `CHANGES-<build>.md` "
                 "(`just gameir-changes`).")
    for c in changes_entries():
        index.append("- [%s](%s)" % (c, c))
    index.append("")
    index.append("| header | functions | documented |")
    index.append("|---|---|---|")
    for rel, n, n_doc in rows:
        index.append("| `%s` | %d | %d |" % (rel, n, n_doc))
    index.append("")
    index.append("Total: %d functions, %d documented." % (total, documented))
    index.append("")
    rendered["index.md"] = "\n".join(index)
    rendered["WHERE.md"] = render_where(all_funcs)
    return rendered


def changes_entries(root=OUT_DIR):
    """Tracked `CHANGES-<build>.md` names for the index (no globs).

    A local `just gameir-changes` writes an untracked copy; listing the
    filesystem would flip a committed index.md to stale before the file
    is even staged. `git ls-files` lists only tracked entries (empty when
    none are tracked); outside a git tree fall back to the directory glob.
    """
    try:
        r = subprocess.run(["git", "-C", str(root), "ls-files",
                            "CHANGES-*.md"],
                           capture_output=True, text=True, timeout=30)
        if r.returncode == 0:
            return sorted(r.stdout.split())
    except (OSError, ValueError):
        pass
    return sorted(p.name for p in root.glob("CHANGES-*.md"))


def render_where(all_funcs):
    """WHERE.md text (shared by --where writes and freshness checks)."""
    rows = []
    for rel, funcs in all_funcs.items():
        for f in funcs:
            what = ""
            for d in f["doc"]:
                m = re.search(r"what\s*:\s*(.*)", d, re.I)
                if m:
                    what = m.group(1).strip().replace("|", "\\|")
                    break
            if what:
                rows.append((f["qual"], rel, what))
    rows.sort()
    out = ["# Where is it? (generated by `tools/api_docs.py --where`)", "",
           "Symbol to header, from the `What:` lines of documented public functions",
           "(headers under `detail/` and `generated/` are out of scope). Per-header",
           "pages with signatures: `docs/api/<path-with-dots>.md` "
           "(e.g. `sdk/include/dota/units.hpp` -> `dota.units.md`).", "",
           "| symbol | header | what |", "|---|---|---|"]
    for qual, rel, what in rows:
        out.append("| `%s` | `%s` | %s |" % (qual, rel, what))
    out.append("")
    return "\n".join(out)


def write_all(rendered, root=OUT_DIR):
    root.mkdir(parents=True, exist_ok=True)
    for name, text in rendered.items():
        (root / name).write_text(text, encoding="utf-8")


HANDWRITTEN_PAGES = {"README.md", "CHANGES.md"}


def check_fresh(all_funcs, root=OUT_DIR):
    """Names whose committed page differs from the generator (empty = fresh).

    Orphan pages (committed `*.md` no header renders) also fail: a
    removed/renamed header must not leave a dead page behind. Only
    hand-written pages (`README.md`, the changelog copy) and per-patch
    `CHANGES-<build>.md` diffs are exempt.
    """
    rendered = render_all(all_funcs)
    stale = []
    for name, text in rendered.items():
        path = root / name
        try:
            if path.read_text(encoding="utf-8") != text:
                stale.append(name)
        except OSError:
            stale.append(name)
    for path in sorted(root.glob("*.md")):
        if path.name in rendered or path.name in HANDWRITTEN_PAGES:
            continue
        if path.name.startswith("CHANGES-"):
            continue
        stale.append("%s: orphan page, no header renders it "
                     "(delete it)" % path.name)
    return stale


def count_documented(all_funcs):
    """Per-function documented count (same basis as --gen; the gate set
    may collapse overloads sharing one `rel:qual` allowlist entry)."""
    return sum(1 for v in all_funcs.values() for f in v
               if all(doc_fields(f["doc"]).values()))


def cmd_gen(all_funcs):
    rendered = render_all(all_funcs)
    write_all(rendered)
    total = sum(len(v) for v in all_funcs.values())
    documented = count_documented(all_funcs)
    pages = sum(1 for n in rendered if n not in ("index.md", "WHERE.md"))
    print("api-docs: %d functions, %d documented, %d pages in docs/api/"
          % (total, documented, pages))


def cmd_where(all_funcs):
    """docs/api/WHERE.md: symbol -> header, one line from each `What:` doc."""
    (OUT_DIR / "WHERE.md").write_text(render_where(all_funcs),
                                        encoding="utf-8", newline="\n")
    print("api-docs: WHERE.md refreshed")


def check_codegen(all_funcs, enrichment, build, backing):
    """Six-field consistency findings (SAM-222, D-22).

    For every page entry: a typed-unit return must show that unit (never
    "void (тип возврата)"); a documented entry must show thread level and
    price (its Thread:/Cost: lines map there); an entry with data-backing
    tokens (body or doc) must show a source. Page names must be unique:
    two headers must never render into one page again.
    """
    findings = []
    names = {}
    for rel in all_funcs:
        name = page_name(rel)
        if name in names:
            findings.append("page collision: %s and %s both render as %s"
                            % (names[name], rel, name))
        names[name] = rel
    for rel, funcs in sorted(all_funcs.items()):
        for f in funcs:
            where = "%s:%s" % (rel, f["qual"])
            lines = enrich_lines(f, enrichment, build, backing)
            vals = {}
            for ln in lines:
                m = re.match(r"- \*\*(\w[\w ]*):\*\* (.*)", ln)
                if m:
                    vals[m.group(1)] = m.group(2)
            typed = infer_unit(f["sig"])
            if typed and typed not in vals.get("Unit", ""):
                findings.append("%s: typed return %s missing from Unit (%s)"
                                % (where, typed, vals.get("Unit", "")))
            toks = func_backing_tokens(f, backing)
            if toks and vals.get("Source", "—") == "—":
                findings.append("%s: backing %s without Source"
                                % (where, " ".join(toks)))
            if all(doc_fields(f["doc"]).values()):
                if vals.get("Thread level", "—") == "—":
                    findings.append("%s: documented without Thread level"
                                    % where)
                if vals.get("Price", "—") == "—":
                    findings.append("%s: documented without Price" % where)
                if map_phase(doc_text_full(f["doc"], "thread")) and \
                        vals.get("Phase", "—") == "—":
                    findings.append(
                        "%s: Thread: names a phase but Phase is — "
                        "(a header Phase: line suppresses it)" % where)
    return findings


def cmd_check(all_funcs):
    missing = undocumented_set(all_funcs)
    allowed = read_allowlist()
    new = sorted(missing - allowed)
    stale = sorted(allowed - missing)
    if new:
        print("docs-check FAIL: %d public function(s) without full doc block:"
              % len(new))
        for e in new:
            print("  MISSING " + e)
        print("Document them (What:/Low-level:/Cost:/Thread:) — "
              "do not extend the allowlist.")
    if stale:
        print("docs-check FAIL: %d allowlist entr(ies) already documented, "
              "remove them (the list can only shrink):" % len(stale))
        for e in stale:
            print("  STALE " + e)
    if new or stale:
        return 1
    codegen = check_codegen(all_funcs, load_enrichment(), read_build_pin(),
                            collect_backing())
    if codegen:
        print("docs-check FAIL: %d codegen field(s) inconsistent:" % len(codegen))
        for e in codegen:
            print("  CODEGEN " + e)
        return 1
    annotate = check_annotate_headers(all_funcs, load_enrichment(),
                                      read_build_pin(), collect_backing())
    if annotate:
        print("docs-check FAIL: %d function(s) with stale "
              "header codegen lines:" % len(annotate))
        for e in annotate[:20]:
            print("  ANNOTATE " + e)
        if len(annotate) > 20:
            print("  ... and %d more" % (len(annotate) - 20))
        print("Run python tools/api_docs.py --annotate-headers and commit "
              "the headers (the IDE hint and the page must agree).")
        return 1
    total = sum(len(v) for v in all_funcs.values())
    print("ok docs-check: %d/%d functions fully documented "
          "(per-function count); allowlist holds %d known-debt "
          "`rel:qual` entries (overloads of one entry count once there)"
          % (count_documented(all_funcs), total, len(allowed)))
    return 0


def self_test():
    """QA: gate negatives, IR unit-change reflection, freshness negatives."""
    failures = 0

    def check(name, cond, extra=""):
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + name +
              (" (%s)" % extra if extra and not cond else ""))
        if not cond:
            failures += 1

    fake = {"sdk/include/dota/probe.hpp": [{
        "name": "Probe", "qual": "dota::Probe",
        "sig": "Damage ProbeValue(int32_t lvl = -1) const noexcept",
        "doc": ["What: probe.", "Low-level: SpecialKey::Damage.",
                  "Cost: no allocation.", "Thread: any."]}]}
    bare = {"sdk/include/dota/probe.hpp": [{
        "name": "Probe", "qual": "dota::Probe",
        "sig": "void Probe() noexcept", "doc": []}]}
    check("undocumented-empty-when-full", undocumented_set(fake) == set())
    check("undocumented-set", undocumented_set(bare) ==
          {"sdk/include/dota/probe.hpp:dota::Probe"})
    # Gate logic (same sets cmd_check uses): an unknown missing entry fails.
    check("gate-new-missing",
          len(sorted(undocumented_set(bare) - set())) > 0)
    check("infer-unit-return", infer_unit(
        "Distance SplashRadiusScepter(int32_t lvl = -1) const noexcept")
        == "Distance")
    check("infer-unit-none", infer_unit(
        "const db::HeroSpec *FindHero(HeroId hero) noexcept") == "")
    # U-13/QA: a unit change in the IR reaches the rendered page.
    en_a = [{"unit": "Damage", "source": "kv",
             "game_ref": "SpecialKey::Damage",
             "thread_level": "Game",
             "since_patch": "7.38"}]
    en_b = [{"unit": "Duration", "source": "kv",
             "game_ref": "SpecialKey::Damage",
             "thread_level": "Game",
             "since_patch": "7.38"}]
    la = "\n".join(enrich_lines(fake["sdk/include/dota/probe.hpp"][0],
                                en_a, "11300839"))
    lb = "\n".join(enrich_lines(fake["sdk/include/dota/probe.hpp"][0],
                                en_b, "11300839"))
    check("ir-unit-reflects", la != lb and "Damage" in la and
          "Duration" in lb, "enrich_lines must follow the IR unit")
    check("ir-source-since", "kv SpecialKey::Damage" in la and
          "7.38" in la)
    # Honest Since: no IR hit -> "—", never the build pin as provenance.
    ln = "\n".join(enrich_lines(fake["sdk/include/dota/probe.hpp"][0],
                                [], "11300839"))
    check("since-honest-empty", "- **Since:** —" in ln, ln)
    check("since-no-pin-invent", "11300839" not in ln, ln)
    check("since-ir-known", "- **Since:** 7.38" in la, la)
    # R-20 price classes from the Cost: doc block (not verbatim text).
    for cost, cls in (
            ("one NPC_GetModifiers verb; no allocation.", "Cheap"),
            ("up to nine verbs on the fast path.", "Costly"),
            ("no allocation; snapshot read.", "Free"),
            ("allocates a staging buffer per call.", "Heavy"),
            ("no allocation.", "Cheap")):
        check("price-class-%s" % cls,
              map_price_class(cost) == cls, repr(map_price_class(cost)))
    # Wrapped Cost:/Thread: continuations belong to the field.
    wrapped = ["Cost: up to nine verbs on the fast path; the table path",
               "adds one NPC_GetModifiers verb plus per-modifier work.",
               "Thread: game thread."]
    check("cost-multiline",
          doc_text_full(wrapped, "cost") ==
          "up to nine verbs on the fast path; the table path "
          "adds one NPC_GetModifiers verb plus per-modifier work.",
          repr(doc_text_full(wrapped, "cost")))
    check("cost-multiline-price",
          "Costly" in "\n".join(enrich_lines(
              {"name": "P", "qual": "dota::P",
               "sig": "void P() noexcept", "doc": ["What: p.",
               "Low-level: x."] + wrapped}, [], "1")),
          "wrapped Cost must drive the Price class")
    check("m-source-module",
          m_source({"source": "kv", "game_ref": "SpecialKey::Damage",
                    "module": "scripts/npc/npc_abilities.txt"}) ==
          "kv SpecialKey::Damage (scripts/npc/npc_abilities.txt)")
    check("dedupe-members",
          _dedupe_members([{"a": 1}, {"a": 1}, {"a": 2}]) ==
          [{"a": 1}, {"a": 2}])
    # Raw return types are not units (SAM-222 round 2: no more
    # "Unit: void (тип возврата)" / "Unit: bool (тип возврата)").
    for sig in ("void Probe() noexcept",
                "bool IsAlive() const noexcept",
                "float CastRange() const noexcept",
                "int32_t Charges() const noexcept",
                "int Get() const noexcept"):
        check("infer-unit-none-%s" % sig.split()[0],
              infer_unit(sig) == "", sig)
    check("infer-unit-typed", infer_unit(
        "Gold Bounty() const noexcept") == "Gold")
    # Bilingual Thread: mapping (EN + RU).
    check("thread-ru-game",
          map_thread_level("игровой.") == "Game")
    check("thread-ru-draw",
          map_thread_level("отрисовка.") == "Draw")
    check("thread-en-any",
          map_thread_level("any (no shared state).") == "Any")
    check("thread-en-mixed",
          map_thread_level("any (poll on game/draw tick).") == "Any")
    check("thread-worker-pool",
          map_thread_level("worker pool; cmp must be read-only "
                           "w.r.t. game state.") == "Any")
    check("phase-quoted",
          map_phase("любой поток, любая фаза тика.") ==
          "любой поток, любая фаза тика.")
    check("phase-empty", map_phase("any (no shared state).") == "")
    check("match-boundary",
          ir_match_hit("values::At", "table math as values::AtGains") is
          False)
    check("match-exact",
          ir_match_hit("values::At", "table math as values::At, chained") is
          True)
    # Header doc lines win over IR and inference (single source: the same
    # text clangd shows in the IDE hint).
    hdr = {"name": "Probe", "qual": "dota::Probe",
           "sig": "float ProbeValue(int32_t lvl = -1) const noexcept",
           "doc": ["What: probe.", "Low-level: SpecialKey::Damage.",
                   "Cost: no allocation.", "Thread: игровой.",
                   "Unit: Damage", "Thread level: Game",
                   "Phase: любая фаза тика.", "Price: no allocation.",
                   "Source: SpecialKey::Damage"]}
    lh = "\n".join(enrich_lines(hdr, en_b, "11300839"))
    check("header-beats-ir", "- **Unit:** Damage" in lh and
          "- **Thread level:** Game" in lh and
          "- **Source:** SpecialKey::Damage" in lh, lh)
    check("header-unit-beats-return", "- **Unit:** Damage" in lh,
          "a header Unit: line wins over the float return type")
    # Same game_ref from two hits collapses to one Source row,
    # preferring the module-qualified spelling (no `Radius; Radius (…)`).
    dup_hits = [{"game_ref": "SpecialKey::Radius", "source": "kv",
                 "module": "", "match": "dota::Probe"},
                {"game_ref": "SpecialKey::Radius", "source": "kv",
                 "module": "scripts/npc/npc_abilities.txt",
                 "match": "dota::Probe"}]
    dup_probe = dict(hdr)
    dup_probe["doc"] = [d for d in hdr["doc"]
                        if not d.startswith("Source:")]
    dup_src = "\n".join(enrich_lines(dup_probe, dup_hits, "11300839"))
    check("source-dedupe-by-ref",
          dup_src.count("SpecialKey::Radius") == 1 and
          "scripts/npc/npc_abilities.txt" in dup_src, dup_src)
    # Raw return types are never units, from IR or from headers
    # (SAM-222 round 3: no more "Unit: float" on pages).
    for raw, want in (("float", ""), ("bool", ""), ("int32_t", ""),
                      ("", ""), ("—", "—"), ("Distance", "Distance"),
                      ("Health", "Health"),
                      ("Distance (тип возврата)",
                       "Distance (тип возврата)")):
        check("clean-unit-%s" % (raw or "empty"),
              clean_unit(raw) == want, repr(clean_unit(raw)))
    flt = {"name": "Probe", "qual": "dota::Probe",
           "sig": "float ProbeValue(int32_t lvl = -1) const noexcept",
           "doc": ["What: probe.", "Low-level: nothing.",
                   "Cost: no allocation.", "Thread: игровой.",
                   "Unit: float"]}
    lf = "\n".join(enrich_lines(flt, [], "11300839"))
    check("float-unit-falls-back",
          "- **Unit:** —" in lf and "float" not in lf.split("**Unit:**")[1]
          .split("\n")[0], lf)
    # Header/page mirror: managed lines equal the generator output.
    base_doc = ["What: probe.", "Low-level: nothing.",
                "Cost: no allocation.", "Thread: игровой."]
    probe = {"name": "Probe", "qual": "dota::Probe",
             "sig": "float ProbeValue(int32_t lvl = -1) const noexcept",
             "doc": base_doc}
    want = [("unit", "—"), ("thread level", "Game"), ("phase", "—"),
            ("price", "Cheap — no allocation."), ("source", "—"),
            ("since", "—")]
    full_doc = base_doc + ["Unit: —", "Thread level: Game", "Phase: —",
                           "Price: Cheap — no allocation.", "Source: —",
                           "Since: —"]
    check("managed-want",
          _managed_want(probe, [], "1", {}) == want,
          str(_managed_want(probe, [], "1", {})))
    check("managed-have", _managed_have(full_doc) == want, str(full_doc))
    drifted = [d.replace("Price: Cheap — no allocation.",
                         "Price: cheap") for d in full_doc]
    check("managed-drift", _managed_have(drifted) != want, str(drifted))
    # Phase gate: a header Phase: line suppressing a Thread:-named phase.
    phase_doc = ["What: probe.", "Low-level: x.", "Cost: no allocation.",
                 "Thread: игровой тик.", "Phase: —"]
    cg_phase = check_codegen(
        {"sdk/include/dota/a.hpp": [{
            "name": "Probe", "qual": "dota::Probe",
            "sig": "void Probe() noexcept", "doc": phase_doc}]},
        [], "1", {})
    check("codegen-gate-phase", len(cg_phase) == 1 and
          "Phase" in cg_phase[0], str(cg_phase))
    cg_nophase = check_codegen(
        {"sdk/include/dota/a.hpp": [{
            "name": "Probe", "qual": "dota::Probe",
            "sig": "void Probe() noexcept",
            "doc": [d for d in phase_doc if not d.startswith("Phase:")]}]},
        [], "1", {})
    check("codegen-gate-phase-quiet", cg_nophase == [], str(cg_nophase))
    # Index change entries: tracked-only under git, glob fallback outside.
    with tempfile.TemporaryDirectory() as td:
        tdp = Path(td)
        (tdp / "CHANGES-9.md").write_text("x", encoding="utf-8")
        (tdp / "other.md").write_text("x", encoding="utf-8")
        check("changes-fallback",
              changes_entries(tdp) == ["CHANGES-9.md"],
              str(changes_entries(tdp)))
    check("changes-tracked", isinstance(changes_entries(), list))
    # Page names are unique per header (no basename collisions:
    # dota/ and fn/ bricks+units used to overwrite each other).
    check("page-name-unique",
          page_name("sdk/include/dota/units.hpp") == "dota.units.md" and
          page_name("sdk/include/fn/units.hpp") == "fn.units.md" and
          page_name("sdk/include/dota/items/pipe.hpp") ==
          "dota.items.pipe.md")
    # Six-field gate on fake data: a typed return missing from Unit
    # fires; a fully consistent entry stays silent.
    probe_doc = ["What: probe.", "Low-level: SpecialKey::Damage.",
                 "Cost: no allocation.", "Thread: игровой."]
    cg_bad = check_codegen(
        {"sdk/include/dota/a.hpp": [{
            "name": "Probe", "qual": "dota::Probe",
            "sig": "Damage ProbeValue(int32_t lvl = -1) const noexcept",
            "doc": probe_doc}]},
        [{"unit": "Mana", "source": "kv", "game_ref": "SpecialKey::Damage",
          "thread_level": "Game", "since_patch": "7.38",
          "match": "dota::Probe"}],
        "11300839", {})
    check("codegen-gate-unit", len(cg_bad) == 1 and
          "typed return Damage" in cg_bad[0], str(cg_bad))
    cg_ok = check_codegen(
        {"sdk/include/dota/a.hpp": [{
            "name": "Probe", "qual": "dota::Probe",
            "sig": "Damage ProbeValue(int32_t lvl = -1) const noexcept",
            "doc": probe_doc}]},
        [{"unit": "Damage", "source": "kv", "game_ref": "SpecialKey::Damage",
          "thread_level": "Game", "since_patch": "7.38",
          "match": "dota::Probe"}],
        "11300839", {})
    check("codegen-gate-quiet", cg_ok == [], str(cg_ok))
    # Committed enrichment loads and validates (tools/ir/ir.py rules).
    en = load_enrichment()
    check("enrichment-loads", len(en) > 0,
          "docs/api/ir_enrichment.json empty or missing")
    check("enrichment-multi-class",
          len({m.get("game_ref") for m in en}) > 5,
          "enrichment must cover more than the 5 hand-written keys")
    # Freshness: a one-line drift in a scratch tree is reported.
    rendered = render_all(fake, enrichment=[], build="1", backing={})
    # Major round-1: Low-level is a hyphenated field key; the page must
    # carry its text (never a bare "- **Low-level:** " line).
    page = rendered.get("dota.probe.md", "")
    check("render-low-level-text",
          "- **Low-level:** SpecialKey::Damage." in page
          and "- **Low-level:** \n" not in page
          and "- **Low-level:** TODO" not in page, page[:300])
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        write_all(rendered, root)
        ok = all((root / n).read_text(encoding="utf-8") == t
                 for n, t in rendered.items())
        (root / "index.md").write_text(
            (root / "index.md").read_text(encoding="utf-8") + "drift\n",
            encoding="utf-8")
        drift = [n for n, t in rendered.items()
                 if (root / n).read_text(encoding="utf-8") != t]
        check("freshness-clean-then-drift", ok and drift == ["index.md"],
              str(drift))
        got = [n for n in rendered
               if n in ("dota.probe.md", "index.md", "WHERE.md")]
        check("freshness-page-names", len(got) == 3, str(sorted(rendered)))
        # Orphan pages fail freshness; hand-written ones do not.
        (root / "dead.md").write_text("dead", encoding="utf-8")
        (root / "README.md").write_text("hand-written", encoding="utf-8")
        (root / "CHANGES.md").write_text("hand-written", encoding="utf-8")
        orphans = check_fresh(fake, root)
        check("freshness-orphan",
              any(n.startswith("dead.md:") for n in orphans), str(orphans))
        check("freshness-handwritten-kept",
              not any(n.startswith(("README.md", "CHANGES.md"))
                      for n in orphans), str(orphans))
    # Lone-brace parse: a `} // namespace` closer must not glue onto
    # the next declaration (low.hpp lost its whole scope this way).
    with tempfile.TemporaryDirectory() as td:
        hp = Path(td) / "low.hpp"
        hp.write_text(
            "namespace dota::detail {\n"
            "inline float F(float a) noexcept { return a; }\n"
            "} // namespace dota::detail\n"
            "\n"
            "namespace dota::low {\n"
            "// What: probe.\n"
            "// Low-level: none.\n"
            "// Cost: no allocation.\n"
            "// Thread: any.\n"
            "inline int32_t Offset() noexcept { return 0; }\n"
            "} // namespace dota::low\n", encoding="utf-8")
        parsed = parse_file(hp)
        check("parse-lone-brace",
              [f["qual"] for f in parsed] == ["dota::low::Offset"],
              str([f["qual"] for f in parsed]))
        hp2 = Path(td) / "attr.hpp"
        hp2.write_text(
            "namespace dota {\n"
            "[[deprecated(\"Use New()\")]]\n"
            "inline int Old(int x) noexcept { return x; }\n"
            "} // namespace dota\n", encoding="utf-8")
        got2 = parse_file(hp2)
        check("parse-attribute-name",
              [f["qual"] for f in got2] == ["dota::Old"],
              str([f["qual"] for f in got2]))
    # D-22: codegen lines materialize for EVERY function, allowlist debt
    # included (the IDE hint carries Unit:/Thread level:/Phase:/Price:/
    # Source:/Since: for documented and undocumented alike).
    bare_probe = {"name": "Bare", "qual": "dota::Bare",
                  "sig": "Damage BareValue() noexcept", "doc": [],
                  "line": 3}
    bare_block = header_codegen_block(bare_probe, [], "1", {})
    check("annotate-undocumented-block",
          bare_block == ["// Unit: Damage (тип возврата)",
                         "// Thread level: —", "// Phase: —",
                         "// Price: —", "// Source: —", "// Since: —"],
          str(bare_block))
    check("annotate-undocumented-not-documented",
          not all(doc_fields(bare_probe["doc"]).values()),
          "codegen lines must not flip the documented count")
    check("count-parity",
          count_documented(fake) == 1 and count_documented(bare) == 0,
          "--check and --gen count documented per function")
    # Round-trip on a scratch header: annotate writes the block for an
    # undocumented function too, the mirror stays silent afterwards.
    with tempfile.TemporaryDirectory() as td:
        hp3 = Path(td) / "bare.hpp"
        hp3.write_text(
            "namespace dota {\n"
            "// Just a note.\n"
            "inline Damage BareValue() noexcept;\n"
            "} // namespace dota\n", encoding="utf-8")
        parsed3 = parse_file(hp3)
        got3 = [f["qual"] for f in parsed3]
        check("annotate-parse-bare", got3 == ["dota::BareValue"], str(got3))
        if parsed3:
            blk = header_codegen_block(parsed3[0], [], "1", {})
            want_pairs = _managed_want(parsed3[0], [], "1", {})
            check("annotate-bare-want",
                  [kv for kv in want_pairs if kv[1] != "—"] ==
                  [("unit", "Damage (тип возврата)")],
                  str(want_pairs))
            check("annotate-bare-shape",
                  blk[0].startswith("// Unit: Damage") and len(blk) == 6,
                  str(blk))
    # Macro bodies are not declarations: `//` lines inside `#define ... \`
    # would eat the continuation `\` and break the build (MSVC C2270,
    # f3n DotaPluginEntry redefinition). Parser skips them, annotate
    # and check ignore decls on macro lines.
    with tempfile.TemporaryDirectory() as td:
        hp4 = Path(td) / "macro.hpp"
        hp4.write_text(
            "namespace dota {\n"
            "#define DOTA_ITEM_COMMON_METHODS() \\\n"
            "  int32_t Charges() const noexcept { return 0; } \\\n"
            "  int32_t Slot() const noexcept { return 0; }\n"
            "inline int32_t Real() noexcept { return 0; }\n"
            "} // namespace dota\n", encoding="utf-8")
        parsed4 = parse_file(hp4)
        check("parse-macro-skip",
              [f["qual"] for f in parsed4] == ["dota::Real"],
              str([f["qual"] for f in parsed4]))
        macro_lines = _macro_body_lines(
            hp4.read_text(encoding="utf-8").split("\n"))
        check("macro-lines-cover-body", 3 in macro_lines and
              4 in macro_lines and 5 not in macro_lines,
              str(sorted(macro_lines)))
    print("api-docs --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def main(argv):
    if len(argv) != 2 or argv[1] not in ("--gen", "--where", "--check",
                                         "--self-test", "--write-allowlist",
                                         "--write-enrichment",
                                         "--annotate-headers"):
        print("usage: api_docs.py --gen | --where | --check | --self-test |"
              " --write-allowlist | --write-enrichment | --annotate-headers")
        return 2
    all_funcs = collect()
    if argv[1] == "--where":
        cmd_where(all_funcs)
        return 0
    if argv[1] == "--self-test":
        return self_test()
    if argv[1] == "--gen":
        cmd_gen(all_funcs)
        cmd_where(all_funcs)
        return 0
    if argv[1] == "--write-enrichment":
        return cmd_write_enrichment(all_funcs, collect_backing())
    if argv[1] == "--annotate-headers":
        return cmd_annotate_headers(all_funcs, load_enrichment(),
                                    read_build_pin(), collect_backing())
    if argv[1] == "--write-allowlist":
        missing = sorted(undocumented_set(all_funcs))
        ALLOWLIST.write_text(
            "# SAM-130 API docs debt (ratchet: this list can only shrink).\n"
            "# One `path:Qualified::name` per line. Do not add entries;\n"
            "# document the function instead.\n"
            + "".join(m + "\n" for m in missing),
            encoding="utf-8",
        )
        print("allowlist: %d entries" % len(missing))
        return 0
    return cmd_check(all_funcs)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
