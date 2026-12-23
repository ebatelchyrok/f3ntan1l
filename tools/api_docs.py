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
unit, thread level, price class, data source (KV key / schema field),
patch version — rendered from ``docs/api/ir_enrichment.json`` (member-IR
encoding from tools/ir/ir.py: unit, thread_level, source, game_ref,
since_patch) with a return-type fallback for the unit. The same header
text feeds clangd hovers, so the IDE hint and the page agree by
construction. The gate still checks only the four SAM-130 fields;
Unit/Source/Since lines are informational and never fail --check.

Modes:
    python tools/api_docs.py --gen               # write docs/api/*.md (+ WHERE.md)
    python tools/api_docs.py --where             # only docs/api/WHERE.md (symbol -> header)
    python tools/api_docs.py --check             # gate: fail on gaps
    python tools/api_docs.py --self-test         # negatives + IR unit-change QA
    python tools/api_docs.py --write-allowlist   # bootstrap allowlist

Ratchet rule for the gate: the allowlist must equal the current debt
exactly. A new undocumented function fails the gate (document it);
a stale entry (already documented) fails too (delete the line, so the
list can only shrink).
"""

import importlib.util
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCAN = [ROOT / "sdk" / "include" / "dota", ROOT / "sdk" / "include" / "fn"]
SKIP_PARTS = {"detail", "generated"}
OUT_DIR = ROOT / "docs" / "api"
ALLOWLIST = Path(__file__).resolve().parent / "api_docs_allowlist.txt"
# SAM-222: codegen enrichment input (member-IR encoding, see tools/ir/ir.py).
IR_ENRICHMENT = ROOT / "docs" / "api" / "ir_enrichment.json"
EXPECTED_REVISION = ROOT / "source2-dump" / "EXPECTED_REVISION"
# Return-type tokens that already carry the D-22 unit (IDE hover shows the
# same signature, so the page unit and the hint cannot drift apart).
UNIT_TOKENS = frozenset({
    "Distance", "Duration", "Damage", "Mana", "Health", "Percent",
    "Speed", "Angle", "AngleDeg", "Gold", "float", "double", "bool",
    "int32_t", "uint32_t", "int64_t", "uint64_t", "int", "void",
})
REF_RE = re.compile(r"\b(FieldId::[A-Za-z_0-9]+|SpecialKey::[A-Za-z_0-9]+|"
                    r"Data_[A-Za-z_0-9]+|db::[A-Za-z_0-9:]+)\b")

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


def parse_file(path):
    """Return list of dicts: name, qual, sig, doc."""
    text = path.read_text(encoding="utf-8").replace("\r\n", "\n")
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    funcs = []
    depth = 0
    ns_stack = []   # (name, depth)
    cls_stack = []  # (name, depth)
    buf = ""
    pending_doc = []
    skip_until = None  # body level to skip until depth drops below it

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
            return  # concept definition, not a function: `A::kTraits.Has(..)`
            # inside is a call expression, not a declaration (else it
            # misreports as `dota::abilities::Has` and can never be documented)
        fm = FN_RE.search(decl)
        if fm and is_public_fn(fm, decl, cls_stack) and not in_hidden():
            qual = "::".join(
                [n for n, _ in ns_stack if n]
                + [c for c, _ in cls_stack]
                + [fm.group(1).split("::")[-1].lstrip("~")]
            )
            funcs.append({
                "name": fm.group(1),
                "qual": qual,
                "sig": re.sub(r"\s+", " ", decl)[:240],
                "doc": doc,
            })

    for raw in text.split("\n"):
        line = raw.rstrip()
        code = line.split("//", 1)[0] if "//" in line else line
        stripped = code.strip()
        nos = strip_strings(code)
        if stripped.startswith("#"):
            pending_doc = []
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
            depth += nos.count("{") - nos.count("}")
            if depth < skip_until:
                skip_until = None
                while ns_stack and ns_stack[-1][1] > depth:
                    ns_stack.pop()
                while cls_stack and cls_stack[-1][1] > depth:
                    cls_stack.pop()
                pending_doc = []
            continue
        buf += nos + " "
        opens = buf.count("{") - buf.count("}")
        if ";" in nos and opens <= 0:
            decl, buf = buf.strip(), ""
            doc, pending_doc = pending_doc, []
            depth += decl.count("{") - decl.count("}")
            record(decl, doc)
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
                record(decl, doc)
                skip_until = depth  # body level; stop when depth drops below
            while ns_stack and ns_stack[-1][1] > depth:
                ns_stack.pop()
            while cls_stack and cls_stack[-1][1] > depth:
                cls_stack.pop()
    return funcs


def doc_fields(doc_lines):
    joined = "\n".join(doc_lines)
    return {k: (rx.search(joined) is not None) for k, rx in FIELD_RES.items()}


def doc_text(doc_lines, key):
    """First doc line mentioning key (without the marker), else ''."""
    for d in doc_lines:
        if re.search(key, d, re.I):
            return re.sub(r"^\s*\S+\s*:\s*", "", d).strip()
    return ""


def load_enrichment(path=IR_ENRICHMENT):
    """{game_ref: member} from the committed member IR (SAM-222, D-22).

    Every member is validated with tools/ir/ir.py::check_member, so a bad
    unit or thread_level fails the generation instead of landing on a page.
    """
    if not path.exists():
        return {}
    doc = json.loads(path.read_text(encoding="utf-8"))
    spec = importlib.util.spec_from_file_location(
        "fentanyl_ir", ROOT / "tools" / "ir" / "ir.py")
    irmod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(irmod)
    out = {}
    for cls in doc.get("classes", []):
        for m in cls.get("fields", []):
            irmod.check_member(m, "%s:%s" % (path.name, cls.get("name")))
            ref = m.get("game_ref")
            if ref:
                out.setdefault(ref, m)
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


def enrich_lines(func, enrichment, build):
    """Render the five D-22 codegen lines for one function page entry."""
    sig = func["sig"]
    hay = "%s %s %s" % (func["qual"], sig, "\n".join(func["doc"]))
    hits = [m for ref, m in enrichment.items()
            if m.get("match", ref) in hay]
    units = sorted({m["unit"] for m in hits if m.get("unit")})
    if len(units) == 1:
        unit = units[0]
    elif infer_unit(sig):
        unit = "%s (тип возврата)" % infer_unit(sig)
    else:
        unit = "—"
    levels = sorted({m["thread_level"] for m in hits
                     if m.get("thread_level")})
    thread_doc = doc_text(func["doc"], "thread")
    if len(levels) == 1:
        level = levels[0]
    elif "game thread" in thread_doc.lower():
        level = "Game"
    elif "draw" in thread_doc.lower():
        level = "Draw"
    elif thread_doc:
        level = "Any"
    else:
        level = "—"
    phase = thread_doc if "phase" in thread_doc.lower() else "—"
    cost_doc = doc_text(func["doc"], "cost")
    price = cost_doc if cost_doc else "—"
    if hits:
        src = "; ".join(sorted({"%s %s" % (m.get("source", "?"),
                                          m.get("game_ref", "?"))
                                 for m in hits}))
        since = "; ".join(sorted({m["since_patch"] for m in hits
                                   if m.get("since_patch")}))
        source = src
        since_v = "%s (build %s)" % (since, build) if since else \
            "build %s" % build
    else:
        refs = sorted(set(REF_RE.findall(hay)))
        source = " ".join(refs) if refs else "—"
        since_v = "build %s" % build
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


def page_footer(changes_link):
    return ("---\n"
            "*См. также: [справочник ошибок](../errors/README.md) · "
            "[как выбрать стиль](../paradigms.md) · %s. "
            "Сгенерировано `tools/api_docs.py --gen` из заголовков + "
            "`docs/api/ir_enrichment.json` (SAM-222).*" % changes_link)


def render_all(all_funcs, enrichment=None, build=None):
    """{out_name: markdown} for every generated file (no writes)."""
    if enrichment is None:
        enrichment = load_enrichment()
    if build is None:
        build = read_build_pin()
    rendered = {}
    total = documented = 0
    rows = []
    if (OUT_DIR / "CHANGES.md").exists():
        changes_link = "[изменения](CHANGES.md)"
    else:
        changes_link = "изменения (`python tools/changelog.py --docs-out " \
            "docs/api/CHANGES.md`)"
    footer = page_footer(changes_link)
    for rel, funcs in sorted(all_funcs.items()):
        name = Path(rel).name.replace(".hpp", ".md")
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
                    # print the matching doc line(s)
                    got = [d for d in f["doc"]
                           if re.search(key.split("-")[0], d, re.I)]
                    lines.append("- **%s:** %s" % (key, " ".join(got)))
                else:
                    lines.append("- **%s:** TODO" % key)
            lines.extend(enrich_lines(f, enrichment, build))
            lines.append("")
        lines.append(footer)
        rendered[name] = "\n".join(lines)
        rows.append((rel, len(funcs), n_doc))
    index = ["# API index (SAM-130, generated by `tools/api_docs.py`)", ""]
    index.append("Doc-block convention: `What:`, `Low-level:`, `Cost:`, `Thread:`.")
    index.append("Headers under `detail/` and `generated/` are out of scope")
    index.append("(internals / codegen output).")
    index.append("")
    index.append("## Поля кодогена (SAM-222, план v3 §D-22) — откуда что на странице")
    index.append("")
    index.append("- единица — `Unit:` (IR `unit`, иначе тип возврата: та же сигнатура, "
                 "что в подсказке IDE);")
    index.append("- уровень потока и фаза — `Thread level:`/`Phase:` (IR `thread_level`, "
                 "иначе строка `Thread:`);")
    index.append("- класс цены — `Price:` (строка `Cost:`: аллокации/вербы за вызов);")
    index.append("- источник данных — `Source:` (IR `source` + `game_ref`: KV-ключ "
                 "`SpecialKey::…` или поле схемы `FieldId::…`, иначе токены из `Low-level:`);")
    index.append("- версия патча — `Since:` (IR `since_patch` + Dota build из "
                 "`source2-dump/EXPECTED_REVISION`: сейчас build %s)." % build)
    index.append("")
    index.append("## См. также")
    index.append("")
    index.append("- [Справочник ошибок](../errors/README.md) (`docs/errors/registry.json`, "
                 "коды E-xxxx; explain: `python tools/f3n.py explain E1203`).")
    index.append("- [Как выбрать стиль](../paradigms.md) (план v3 §Y-26: Chart/Script/On/Rx/"
                 "Systems/Utility/Rules — `f3n new --style …`).")
    if (OUT_DIR / "CHANGES.md").exists():
        index.append("- [Изменения](CHANGES.md) (`python tools/changelog.py "
                     "--docs-out docs/api/CHANGES.md`).")
    else:
        index.append("- Изменения: `python tools/changelog.py --docs-out "
                     "docs/api/CHANGES.md` (публикуется вместе с доками, "
                     "V-11).")
    index.append("- Поточечные diff патча — `CHANGES-<build>.md` "
                 "(`just gameir-changes`).")
    changes = sorted(p.name for p in OUT_DIR.glob("CHANGES-*.md"))
    for c in changes:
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
           "pages with signatures: `docs/api/<header>.md`.", "",
           "| symbol | header | what |", "|---|---|---|"]
    for qual, rel, what in rows:
        out.append("| `%s` | `%s` | %s |" % (qual, rel, what))
    out.append("")
    return "\n".join(out)


def write_all(rendered, root=OUT_DIR):
    root.mkdir(parents=True, exist_ok=True)
    for name, text in rendered.items():
        (root / name).write_text(text, encoding="utf-8")


def check_fresh(all_funcs, root=OUT_DIR):
    """Names whose committed page differs from the generator (empty = fresh)."""
    rendered = render_all(all_funcs)
    stale = []
    for name, text in rendered.items():
        path = root / name
        try:
            if path.read_text(encoding="utf-8") != text:
                stale.append(name)
        except OSError:
            stale.append(name)
    return stale


def cmd_gen(all_funcs):
    rendered = render_all(all_funcs)
    write_all(rendered)
    total = sum(len(v) for v in all_funcs.values())
    documented = sum(1 for v in all_funcs.values() for f in v
                     if all(doc_fields(f["doc"]).values()))
    pages = sum(1 for n in rendered if n not in ("index.md", "WHERE.md"))
    print("api-docs: %d functions, %d documented, %d pages in docs/api/"
          % (total, documented, pages))


def cmd_where(all_funcs):
    """docs/api/WHERE.md: symbol -> header, one line from each `What:` doc."""
    (OUT_DIR / "WHERE.md").write_text(render_where(all_funcs),
                                        encoding="utf-8", newline="\n")
    print("api-docs: WHERE.md refreshed")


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
    total = sum(len(v) for v in all_funcs.values())
    print("ok docs-check: %d/%d functions fully documented, "
          "allowlist holds %d known-debt entries"
          % (total - len(missing), total, len(allowed)))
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
    en_a = {"SpecialKey::Damage": {"unit": "Damage", "source": "kv",
                                     "game_ref": "SpecialKey::Damage",
                                     "thread_level": "Game",
                                     "since_patch": "7.38"}}
    en_b = {"SpecialKey::Damage": {"unit": "Duration", "source": "kv",
                                     "game_ref": "SpecialKey::Damage",
                                     "thread_level": "Game",
                                     "since_patch": "7.38"}}
    la = "\n".join(enrich_lines(fake["sdk/include/dota/probe.hpp"][0],
                                  en_a, "11300839"))
    lb = "\n".join(enrich_lines(fake["sdk/include/dota/probe.hpp"][0],
                                  en_b, "11300839"))
    check("ir-unit-reflects", la != lb and "Damage" in la and
          "Duration" in lb, "enrich_lines must follow the IR unit")
    check("ir-source-since", "kv SpecialKey::Damage" in la and
          "7.38" in la)
    # Committed enrichment loads and validates (tools/ir/ir.py rules).
    en = load_enrichment()
    check("enrichment-loads", len(en) > 0,
          "docs/api/ir_enrichment.json empty or missing")
    # Freshness: a one-line drift in a scratch tree is reported.
    import tempfile
    rendered = render_all(fake, enrichment={}, build="1")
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
    print("api-docs --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def main(argv):
    if len(argv) != 2 or argv[1] not in ("--gen", "--where", "--check",
                                         "--self-test", "--write-allowlist"):
        print("usage: api_docs.py --gen | --where | --check | --self-test |"
              " --write-allowlist")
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
