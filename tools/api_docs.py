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

Modes:
    python tools/api_docs.py --gen               # write docs/api/*.md (+ WHERE.md)
    python tools/api_docs.py --where             # only docs/api/WHERE.md (symbol -> header)
    python tools/api_docs.py --check             # gate: fail on gaps
    python tools/api_docs.py --write-allowlist   # bootstrap allowlist

Ratchet rule for the gate: the allowlist must equal the current debt
exactly. A new undocumented function fails the gate (document it);
a stale entry (already documented) fails too (delete the line, so the
list can only shrink).
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCAN = [ROOT / "sdk" / "include" / "dota", ROOT / "sdk" / "include" / "fn"]
SKIP_PARTS = {"detail", "generated"}
OUT_DIR = ROOT / "docs" / "api"
ALLOWLIST = Path(__file__).resolve().parent / "api_docs_allowlist.txt"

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


def cmd_gen(all_funcs):
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    total = documented = 0
    rows = []
    for rel, funcs in sorted(all_funcs.items()):
        page = OUT_DIR / Path(rel).name.replace(".hpp", ".md")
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
            lines.append("")
        page.write_text("\n".join(lines), encoding="utf-8")
        rows.append((rel, len(funcs), n_doc))
    index = ["# API index (SAM-130, generated by `tools/api_docs.py`)", ""]
    index.append("Doc-block convention: `What:`, `Low-level:`, `Cost:`, `Thread:`.")
    index.append("Headers under `detail/` and `generated/` are out of scope")
    index.append("(internals / codegen output).")
    index.append("")
    index.append("| header | functions | documented |")
    index.append("|---|---|---|")
    for rel, n, n_doc in rows:
        index.append("| `%s` | %d | %d |" % (rel, n, n_doc))
    index.append("")
    index.append("Total: %d functions, %d documented." % (total, documented))
    index.append("")
    (OUT_DIR / "index.md").write_text("\n".join(index), encoding="utf-8")
    print("api-docs: %d functions, %d documented, %d pages in docs/api/"
          % (total, documented, len(rows)))


def cmd_where(all_funcs):
    """docs/api/WHERE.md: symbol -> header, one line from each `What:` doc."""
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
    (OUT_DIR / "WHERE.md").write_text("\n".join(out), encoding="utf-8", newline="\n")
    print("api-docs: WHERE.md with %d symbols" % len(rows))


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


def main(argv):
    if len(argv) != 2 or argv[1] not in ("--gen", "--where", "--check", "--write-allowlist"):
        print("usage: api_docs.py --gen | --where | --check | --write-allowlist")
        return 2
    all_funcs = collect()
    if argv[1] == "--where":
        cmd_where(all_funcs)
        return 0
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
