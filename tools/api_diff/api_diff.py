#!/usr/bin/env python3
"""SAM-170 (plan_v3 B1-7/D-11): generated API-surface diff.

Compares the public surface of sdk/include/dota/generated headers between
two revisions: classes (qualified name + base) and member accessors plus
namespace-scope free functions (qualified scope, name, return type,
params, deprecated flag; overloads share one key and compare as a set).
Reports added / removed / changed (return type or signature, base-class
changes separately), flagging return-type changes that touch a
unit of measurement (Distance/Duration/Damage/...) separately from plain
type changes.

A breaking item (removed class/method, changed return/params) without
codemod coverage prints a ``::warning::`` annotation (PR-visible, does
not fail: report, not a gate — same philosophy as tools/ir_diff).
Covered = the name maps through a docs/api/renames-*.json entry whose new
name exists in the new surface, or the new tree keeps a [[deprecated]]
mention of the old name.

Usage:
  python3 tools/api_diff/api_diff.py <old_dir> <new_dir> [--out build/api-diff.md]
  python3 tools/api_diff/api_diff.py --base <rev|auto> [--out build/api-diff.md]
  python3 tools/api_diff/api_diff.py --self-test
Exit 0 in all report cases (even with differences); exit 2 on IO/usage
errors. Vacuous runs (no headers on either side) exit 2.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
GEN_REL = Path("sdk") / "include" / "dota" / "generated"
RENAMES_GLOB = "docs/api/renames-*.json"
BASE_REFS = ("origin/dev", "origin/master", "dev", "master")

UNIT_TYPES = {"Distance", "Duration", "Speed", "AngleDeg", "Mana", "Health",
              "Damage", "Percent", "Gold", "Stacks"}

CLASS_RE = re.compile(
    r"^(?:class|struct)\s+(\w+)\s*(?::\s*([A-Za-z_][\w:<>,\s]*?))?\s*[{;]")
NS_OPEN_RE = re.compile(r"^\s*namespace\s+([A-Za-z_][\w:]*)\s*\{")
METHOD_RE = re.compile(
    r"^(?:\[\[(?P<depr>[^\]]*)\]\]\s*)?"
    r"(?P<ret>.+?)\s+(?P<name>\w+)\s*\((?P<params>[^;{}]*)\)"
    r"\s*(?:const\s*)?(?:noexcept\s*)?(?:=\s*(?:default|delete)\s*)?[{;]")
SKIP_LEAD = ("using ", "typedef ", "static_assert", "return ", "if ", "if(",
             "for ", "for(", "while ", "switch ", "case ", "catch", "#",
             "template", "}", "*", "//", ":",
             "public:", "private:", "protected:")
# NOTE: `static constexpr` variables need no SKIP_LEAD entry: without
# `(...)` they never match METHOD_RE, while `static constexpr View
# From(...)` factories must parse.
MAX_WARN = 20

STR_RE = re.compile(r'"(?:\\.|[^"\\])*"')


def mask_line(line: str) -> str:
    """Blank out `"..."` literals so braces/parens inside messages
    (e.g. ``[[deprecated("f(x)")]]``) do not disturb structure counting."""
    return STR_RE.sub('""', line)


def bare(t: str) -> str:
    t = re.sub(r"\s+", "", t)
    for suf in ("const", "&", "*", "&&"):
        t = t.replace(suf, "")
    return t.split("<")[0].split(":")[-1]


def logical_lines(text: str) -> list[str]:
    """Join physical lines while parens are unbalanced, so multi-line
    signatures form one logical line. A following line starting with `:`
    (ctor init-list, base clause) continues the declaration too. `//`
    comments are cut and string literals are blanked on the mask used
    for balancing; the code part keeps literals (they carry
    `[[deprecated(...)]]` messages)."""
    out: list[str] = []
    buf = ""
    bdepth = 0
    physical = text.splitlines()
    for i, raw in enumerate(physical):
        code = raw.split("//", 1)[0].rstrip()
        if not code.strip() and not buf:
            continue
        buf = code if not buf else buf + " " + code.strip()
        bdepth += mask_line(code).count("(") - mask_line(code).count(")")
        if bdepth > 0:
            continue
        nxt = physical[i + 1].strip() if i + 1 < len(physical) else ""
        if nxt.startswith(":"):
            # `: raw_(x) {}` / `: public Base {`: declaration continues.
            continue
        out.append(buf)
        buf = ""
        bdepth = 0
    if buf:
        out.append(buf)
    return out


def parse_surface(root: Path) -> tuple[dict[str, str], dict[str, dict], str]:
    """Return (classes, methods, depr_blob).

    classes: qualified ``ns::Class`` -> base. methods: qualified
    ``ns::Class::method`` (or ``ns::func`` for namespace-scope free
    functions) -> {sigs: [(ret, params, depr)], file, cls, ns}.
    Overloads share one key; their signature sets are compared as a set.

    Scope is tracked by brace depth (a `}` only closes the construct
    opened at that depth), so multi-line method bodies cannot truncate
    the enclosing class, and identical class names in different
    namespaces/files stay distinct.
    """
    classes: dict[str, str] = {}
    methods: dict[str, dict] = {}
    depr_blob: list[str] = []
    files = sorted(root.rglob("*.gen.hpp"))
    if (root / "omni_enums.hpp").is_file():
        files.append(root / "omni_enums.hpp")
    for f in files:
        try:
            text = f.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        ns_stack: list = []   # [name, body_depth]
        cls_stack: list = []  # [qualified name, body_depth]
        depth = 0
        for line in logical_lines(text):
            s = line.strip()
            if not s:
                continue
            masked = mask_line(s.split("//", 1)[0])
            net = masked.count("{") - masked.count("}")
            m_ns = NS_OPEN_RE.match(s)
            if m_ns and net > 0:
                ns_stack.append([m_ns.group(1), depth + net])
            else:
                m = CLASS_RE.match(s)
                if m and "{" in masked:
                    ns = "".join(n + "::" for n, _ in ns_stack)
                    qual = ns + m.group(1)
                    base = re.sub(r"\s+", " ", (m.group(2) or "").strip())
                    if qual not in classes:
                        classes[qual] = base
                    if net > 0:
                        # Multi-line body: track scope until its close.
                        cls_stack.append([qual, depth + net])
                    # One-liners (`struct M : C { ... };`, net == 0) open
                    # and close on this line: recorded, no scope pushed.
                elif not s.startswith(SKIP_LEAD):
                    scope: str | None = None
                    cls = ""
                    if cls_stack and depth == cls_stack[-1][1]:
                        cls = cls_stack[-1][0]
                        scope = cls + "::"
                    elif not cls_stack:
                        ns = "".join(n + "::" for n, _ in ns_stack)
                        if (ns_stack and depth == ns_stack[-1][1]
                                or not ns_stack and depth == 0):
                            scope = ns
                    if scope is not None:
                        mm = METHOD_RE.match(s)
                        if mm:
                            ret = re.sub(r"\s+", " ",
                                         mm.group("ret").strip())
                            if not re.search(r"[()]", ret):
                                name = mm.group("name")
                                if name not in ("if", "for", "while",
                                                "switch", "return"):
                                    params = re.sub(
                                        r"\s+", " ",
                                        mm.group("params").strip())
                                    depr = (mm.group("depr")
                                            or "").strip()
                                    if depr:
                                        depr_blob.append(depr)
                                    key = scope + name
                                    rec = methods.setdefault(
                                        key, {"sigs": [], "file": f.name,
                                              "cls": cls,
                                              "ns": scope})
                                    sig = (ret, params, depr)
                                    if sig not in rec["sigs"]:
                                        rec["sigs"].append(sig)
            depth += net
            while ns_stack and ns_stack[-1][1] > depth:
                ns_stack.pop()
            while cls_stack and cls_stack[-1][1] > depth:
                cls_stack.pop()
    return classes, methods, "\n".join(depr_blob)


def load_renames() -> dict[str, str]:
    out: dict[str, str] = {}
    for p in sorted(REPO.glob(RENAMES_GLOB)):
        try:
            data = json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        entries = data.get("renames", data) if isinstance(data, dict) else data
        if isinstance(entries, dict):
            entries = [{"old": k, "new": v} for k, v in entries.items()]
        for e in entries or []:
            if isinstance(e, dict) and e.get("old") and e.get("new"):
                out[str(e["old"])] = str(e["new"])
    return out


def to_pascal(key: str) -> str:
    return "".join(p[:1].upper() + p[1:]
                   for p in re.split(r"[^0-9A-Za-z]+", key) if p)


def sig_text(sig: tuple) -> str:
    return "%s(%s)" % (sig[0], sig[1])


def diff_surfaces(old_c: dict, old_m: dict, new_c: dict, new_m: dict) -> dict:
    d: dict = {"added_classes": sorted(set(new_c) - set(old_c)),
               "removed_classes": sorted(set(old_c) - set(new_c)),
               "added_methods": sorted(set(new_m) - set(old_m)),
               "removed_methods": sorted(set(old_m) - set(new_m)),
               "changed": [],
               "changed_base": []}
    for n in sorted(set(old_c) & set(new_c)):
        if old_c[n] != new_c[n]:
            d["changed_base"].append({"name": n,
                                     "old": old_c[n], "new": new_c[n]})
    for k in sorted(set(old_m) & set(new_m)):
        o = sorted(set(old_m[k]["sigs"]))
        n = sorted(set(new_m[k]["sigs"]))
        if o == n:
            continue
        kind = "signature"
        o_rets = {s[0] for s in o}
        n_rets = {s[0] for s in n}
        if o_rets != n_rets:
            kind = ("unit" if any(bare(r) in UNIT_TYPES for r in o_rets | n_rets)
                    else "type")
        d["changed"].append({"key": k, "kind": kind,
                             "old": "; ".join(map(sig_text, o)),
                             "new": "; ".join(map(sig_text, n))})
    d["changed"].sort(key=lambda e: e["key"])
    return d


def depr_tokens(blob: str) -> set[str]:
    """Identifier tokens of the collected `[[deprecated(...)]]` messages.
    Substring search on the raw blob falsely covers short names (`ag`
    matches "Tag"); token membership does not."""
    return set(re.findall(r"[A-Za-z_]\w*", blob))


def bare_name(key: str) -> str:
    return key.split("::")[-1]


def codemod_covers(name: str, renames: dict[str, str],
                   new_names: set[str], depr_blob: str) -> str | None:
    for old, new in renames.items():
        if bare_name(old) == name or to_pascal(bare_name(old)) == name:
            # tools/changelog.py normalizes renames to the bare
            # `Class`/`Method` tail; qualified `A::B` entries must match
            # the bare new-surface name the same way.
            new_bare = bare_name(new)
            if (new in new_names or new_bare in new_names
                    or to_pascal(new_bare) in new_names):
                return "renames %s -> %s" % (old, new)
    if name in depr_tokens(depr_blob):
        return "deprecated alias mentions %s" % name
    return None


def breaking(diff: dict, renames: dict[str, str],
             new_names: set[str], depr_blob: str) -> list[dict]:
    out = []
    items = ([(c, "class removed") for c in diff["removed_classes"]] +
             [(m, "method removed") for m in diff["removed_methods"]] +
             [("%s: %s -> %s [%s]" % (c["key"], c["old"], c["new"], c["kind"]),
                "return/signature changed")
              for c in diff["changed"]] +
             [("%s: %s -> %s [base]" % (c["name"], c["old"] or "(none)",
                                       c["new"] or "(none)"),
                "base class changed")
              for c in diff["changed_base"]])
    for label, why in items:
        short = label.split("::")[-1].split(":")[0].split()[0]
        link = (codemod_covers(short, renames, new_names, depr_blob)
                or codemod_covers(label, renames, new_names, depr_blob))
        out.append({"item": label, "why": why, "codemod": link})
    return out


def render(old_name: str, new_name: str, diff: dict,
           broken: list[dict]) -> str:
    units = sum(1 for c in diff["changed"] if c["kind"] == "unit")
    types = sum(1 for c in diff["changed"] if c["kind"] == "type")
    sigs = len(diff["changed"]) - units - types
    lines = ["# API surface diff: %s -> %s" % (old_name, new_name), "",
             "Classes: +%d -%d; methods: +%d -%d; changed: %d "
             "(unit %d, type %d, signature %d)." % (
                 len(diff["added_classes"]), len(diff["removed_classes"]),
                 len(diff["added_methods"]), len(diff["removed_methods"]),
                 len(diff["changed"]), units, types, sigs), ""]
    for title, keys in (("Added classes", diff["added_classes"]),
                        ("Removed classes", diff["removed_classes"]),
                        ("Added methods", diff["added_methods"]),
                        ("Removed methods", diff["removed_methods"])):
        lines.append("## %s (%d)" % (title, len(keys)))
        lines.append("")
        lines += ["- none", ""] if not keys else \
            (["- `%s`" % k for k in keys] + [""])
    lines.append("## Changed signatures (%d)" % len(diff["changed"]))
    lines.append("")
    if not diff["changed"]:
        lines.append("- none")
    for c in diff["changed"]:
        lines.append("- `%s` [%s]: `%s` -> `%s`"
                     % (c["key"], c["kind"], c["old"], c["new"]))
    lines.append("")
    lines.append("## Changed base classes (%d)" % len(diff["changed_base"]))
    lines.append("")
    if not diff["changed_base"]:
        lines.append("- none")
    for c in diff["changed_base"]:
        lines.append("- `%s`: `%s` -> `%s`"
                     % (c["name"], c["old"] or "(none)",
                        c["new"] or "(none)"))
    lines.append("")
    uncovered = [b for b in broken if not b["codemod"]]
    lines.append("## Breaking without codemod (%d)" % len(uncovered))
    lines.append("")
    if not uncovered:
        lines.append("- none")
    for b in uncovered:
        lines.append("- `%s` (%s)" % (b["item"], b["why"]))
    return "\n".join(lines) + "\n"


def git_show_tree(rev: str, dest: Path) -> bool:
    try:
        r = subprocess.run(["git", "ls-tree", "-r", "--name-only", rev, "--",
                            GEN_REL.as_posix()], cwd=REPO, capture_output=True,
                           text=True, timeout=120)
    except (OSError, subprocess.SubprocessError):
        return False
    if r.returncode != 0:
        return False
    ok = False
    for rel in r.stdout.splitlines():
        rel = rel.strip()
        if not rel or not rel.endswith((".gen.hpp", "omni_enums.hpp")):
            continue
        try:
            s = subprocess.run(["git", "show", "%s:%s" % (rev, rel)], cwd=REPO,
                               capture_output=True, timeout=60)
        except (OSError, subprocess.SubprocessError):
            continue
        if s.returncode != 0:
            continue
        # Keep the layout under generated/ (shard basenames like
        # _shared.gen.hpp repeat across areas; flattening would collide).
        out = dest / Path(rel).relative_to(GEN_REL)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(s.stdout)
        ok = True
    return ok


def merge_base() -> str | None:
    # One ref at a time: a single unknown ref must not sink the rest
    # (shallow or single-branch checkouts often lack origin/dev).
    for ref in BASE_REFS:
        try:
            r = subprocess.run(["git", "merge-base", "HEAD", ref],
                               cwd=REPO, capture_output=True, text=True,
                               timeout=30)
        except (OSError, subprocess.SubprocessError):
            continue
        if r.returncode != 0:
            continue
        line = r.stdout.strip().splitlines()
        if line:
            return line[0]
    return None


def self_test() -> int:
    failures = 0

    def check(cond: bool, what: str) -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + " self-test " + what)
        failures += not cond

    old_h = ("#pragma once\n// Auto-generated by fenv-codegen --emit x. DO NOT EDIT.\n"
             "class Lion : public HeroOf<Lion, HeroId::Lion> {\n"
             "Distance BlinkRange() const noexcept { return Distance{0}; }\n"
             "float ManaCost() const noexcept { return 0.0f; }\n"
             "int Potency(int lvl = -1) const noexcept { return lvl; }\n"
             "void Gone() const noexcept {}\n"
             "void Vanished() const noexcept {}\n"
             "};\n"
             "class Kept : public CNPC {\n"
             "int A() const noexcept { return 0; }\n"
             "};\n")
    new_h = ("#pragma once\n// Auto-generated by fenv-codegen --emit x. DO NOT EDIT.\n"
             "class Lion : public HeroOf<Lion, HeroId::Lion> {\n"
             "Duration BlinkRange() const noexcept { return Duration{0}; }\n"
             "bool ManaCost() const noexcept { return false; }\n"
             "int Potency(int lvl = -1, bool s = false) const noexcept { return lvl; }\n"
             "[[deprecated(\"Vanished() moved, use Potency()\")]] int OldPotency() const noexcept { return 0; }\n"
             "};\n"
             "class Fresh : public CNPC {\n"
             "int B() const noexcept { return 0; }\n"
             "};\n")
    import tempfile as tf
    with tf.TemporaryDirectory() as td:
        d = Path(td)
        (d / "old").mkdir()
        (d / "new").mkdir()
        (d / "old" / "x.gen.hpp").write_text(old_h, encoding="utf-8")
        (d / "new" / "x.gen.hpp").write_text(new_h, encoding="utf-8")
        oc, om, _ = parse_surface(d / "old")
        nc, nm, blob = parse_surface(d / "new")
        check("Lion" in oc and "Lion::BlinkRange" in om, "parse")
        diff = diff_surfaces(oc, om, nc, nm)
        check(diff["added_classes"] == ["Fresh"], "added-class")
        check(diff["removed_classes"] == ["Kept"], "removed-class")
        check("Lion::OldPotency" in diff["added_methods"], "added-method")
        check("Lion::Gone" in diff["removed_methods"]
              and "Lion::Vanished" in diff["removed_methods"], "removed-method")
        kinds = {c["key"]: c["kind"] for c in diff["changed"]}
        check(kinds.get("Lion::BlinkRange") == "unit", "unit-change")
        check(kinds.get("Lion::ManaCost") == "type", "type-change")
        check(kinds.get("Lion::Potency") == "signature", "sig-change")
        renames = {"gone": "OldPotency"}
        new_names = set(nc) | {k.split("::")[-1] for k in nm}
        broken = breaking(diff, renames, new_names, blob)
        by_item = {b["item"]: b for b in broken}
        check(by_item["Kept"]["codemod"] is None, "uncovered-class")
        check(by_item["Lion::Gone"]["codemod"] is not None, "covered-method")
        check("deprecated alias" in (by_item["Lion::Vanished"]["codemod"] or ""),
              "covered-via-deprecated")
        md = render("old", "new", diff, broken)
        check("`Lion::BlinkRange` [unit]" in md, "render-unit")
        check("Breaking without codemod (4)" in md, "render-breaking")
        (d / "empty").mkdir(exist_ok=True)
        check(bool(parse_surface(d / "old")[0])
              and not parse_surface(d / "empty")[0], "parse-empty")
        one = ("struct Modifier_X : CModifier { using CModifier::CModifier; };\n"
               "namespace ns {\n"
               "class After : public CNPC {\n"
               "int B() const noexcept { return 0; }\n"
               "};\n"
               "} // namespace ns\n"
               "class Tail : public CNPC {\n"
               "int T() const noexcept { return 0; }\n"
               "};\n")
        (d / "one").mkdir(exist_ok=True)
        (d / "one" / "o.gen.hpp").write_text(one, encoding="utf-8")
        oc1, om1, _ = parse_surface(d / "one")
        check("Modifier_X" in oc1 and "ns::After" in oc1
              and "ns::After::B" in om1 and "Tail::T" in om1,
              "parse-oneliner-namespace")

        # Multi-line bodies must not truncate the class (round-1 finding:
        # game_event_payloads.gen.hpp parsed as 1 class / 1 method).
        ml_old = ("namespace outer {\n"
                  "struct View {\n"
                  "int Frozen() const noexcept {\n"
                  "return 1;\n"
                  "}\n"
                  "int First() const noexcept { return 1; }\n"
                  "int Second() const noexcept {\n"
                  "return 2;\n"
                  "}\n"
                  "int Third() const noexcept { return 3; }\n"
                  "};\n"
                  "} // namespace outer\n")
        ml_new = ml_old.replace("int Second()", "float Second()")
        (d / "ml_old").mkdir(exist_ok=True)
        (d / "ml_new").mkdir(exist_ok=True)
        (d / "ml_old" / "v.gen.hpp").write_text(ml_old, encoding="utf-8")
        (d / "ml_new" / "v.gen.hpp").write_text(ml_new, encoding="utf-8")
        oc2, om2, _ = parse_surface(d / "ml_old")
        nc2, nm2, _ = parse_surface(d / "ml_new")
        check("outer::View" in oc2, "parse-multiline-class")
        check(all("outer::View::" + n in om2
                  for n in ("Frozen", "First", "Second", "Third")),
              "parse-multiline-survives-bodies")
        d2 = diff_surfaces(oc2, om2, nc2, nm2)
        check([c["key"] for c in d2["changed"]]
              == ["outer::View::Second"], "parse-multiline-diff")

        # Two-line `: init` ctors and `= default` join the surface.
        ct = ("struct V {\n"
              "constexpr V() noexcept = default;\n"
              "constexpr explicit V(int r) noexcept\n"
              ": r_(r) {}\n"
              "int r_ = 0;\n"
              "};\n")
        (d / "ct").mkdir(exist_ok=True)
        (d / "ct" / "c.gen.hpp").write_text(ct, encoding="utf-8")
        _, omct, _ = parse_surface(d / "ct")
        check(len(omct.get("V::V", {}).get("sigs", [])) == 2,
              "parse-ctor-forms")

        # Same class name in two namespaces must not collide; a base
        # change must diff.
        ns_old = ("namespace a {\n"
                  "class LionVoodoo : public CTargetedUnitAbility {\n"
                  "int FX() const noexcept { return 0; }\n"
                  "};\n"
                  "} // namespace a\n"
                  "namespace b {\n"
                  "struct LionVoodoo : BuffOf<LionVoodoo> {\n"
                  "int FX() const noexcept { return 0; }\n"
                  "};\n"
                  "} // namespace b\n")
        ns_new = ns_old.replace("public CTargetedUnitAbility",
                                "public CNoTargetAbility")
        (d / "ns_old").mkdir(exist_ok=True)
        (d / "ns_new").mkdir(exist_ok=True)
        (d / "ns_old" / "n.gen.hpp").write_text(ns_old, encoding="utf-8")
        (d / "ns_new" / "n.gen.hpp").write_text(ns_new, encoding="utf-8")
        oc3, om3, _ = parse_surface(d / "ns_old")
        nc3, nm3, _ = parse_surface(d / "ns_new")
        check("a::LionVoodoo" in oc3 and "b::LionVoodoo" in oc3,
              "parse-ns-distinct-classes")
        check("a::LionVoodoo::FX" in om3 and "b::LionVoodoo::FX" in om3,
              "parse-ns-distinct-methods")
        d3 = diff_surfaces(oc3, om3, nc3, nm3)
        check([c["name"] for c in d3["changed_base"]]
              == ["a::LionVoodoo"], "diff-base-change")
        check(not d3["changed"], "diff-base-no-sig-noise")

        # Free functions are surface too (orders_issue.gen.hpp has no
        # classes); overloads share a key and compare as a set.
        fn_old = ("namespace ord {\n"
                  "bool None(int x) noexcept { return true; }\n"
                  "bool None(int x, int y) noexcept { return true; }\n"
                  "} // namespace ord\n")
        fn_new = ("namespace ord {\n"
                  "bool None(int x) noexcept { return true; }\n"
                  "bool None(int x, bool y) noexcept { return true; }\n"
                  "} // namespace ord\n")
        (d / "fn_old").mkdir(exist_ok=True)
        (d / "fn_new").mkdir(exist_ok=True)
        (d / "fn_old" / "f.gen.hpp").write_text(fn_old, encoding="utf-8")
        (d / "fn_new" / "f.gen.hpp").write_text(fn_new, encoding="utf-8")
        _, om4, _ = parse_surface(d / "fn_old")
        _, nm4, _ = parse_surface(d / "fn_new")
        check(len(om4.get("ord::None", {}).get("sigs", [])) == 2,
              "parse-free-overloads")
        d4 = diff_surfaces({}, om4, {}, nm4)
        check(len(d4["changed"]) == 1
              and d4["changed"][0]["kind"] == "signature",
              "diff-overload-change")

        # Coverage: substring matching on the deprecated blob falsely
        # covers short names; qualified renames must match bare names.
        check(codemod_covers("ag", {}, {"X"}, "use Tag") is None,
              "cover-no-substring")
        check(codemod_covers("Gone", {"gone": "n::Potency"},
                             {"Potency"}, "") is not None,
              "cover-qualified-rename")
    print("self-test: " + ("OK" if failures == 0 else "%d FAILED" % failures))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description="generated API-surface diff")
    ap.add_argument("old", nargs="?", default=None)
    ap.add_argument("new", nargs="?", default=None)
    ap.add_argument("--base", default=None,
                    help="git rev both trees compare against (worktree=new); "
                         "'auto' uses merge-base with origin/dev etc.")
    ap.add_argument("--out", default=str(REPO / "build" / "api-diff.md"))
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)

    if args.self_test:
        return self_test()

    if args.base is not None:
        rev = merge_base() if args.base == "auto" else args.base
        old_name = "base"
        if rev is None:
            note = ("api-diff: no base revision readable, nothing to compare; "
                    "pass two dirs or --base <rev>")
            print(note)
            Path(args.out).parent.mkdir(parents=True, exist_ok=True)
            Path(args.out).write_text("# API surface diff\n\n%s\n" % note,
                                      encoding="utf-8")
            return 0
        with tempfile.TemporaryDirectory() as td:
            dest = Path(td) / "old"
            dest.mkdir()
            if not git_show_tree(rev, dest):
                print("api-diff ERROR: cannot export %s" % rev, file=sys.stderr)
                return 2
            old_c, old_m, _ = parse_surface(dest)
        new_c, new_m, depr_blob = parse_surface(REPO / GEN_REL)
        old_name, new_name = rev[:12], "worktree"
    else:
        if not args.old or not args.new:
            print("api-diff ERROR: need <old> <new> or --base", file=sys.stderr)
            return 2
        old_c, old_m, _ = parse_surface(Path(args.old))
        new_c, new_m, depr_blob = parse_surface(Path(args.new))
        old_name, new_name = args.old, args.new

    if not old_c and not new_c and not old_m and not new_m:
        print("api-diff ERROR: vacuous, no headers on either side",
              file=sys.stderr)
        return 2

    diff = diff_surfaces(old_c, old_m, new_c, new_m)
    new_names = (set(new_c) | {c.split("::")[-1] for c in new_c}
                 | {k.split("::")[-1] for k in new_m})
    broken = breaking(diff, load_renames(), new_names, depr_blob)
    md = render(old_name, new_name, diff, broken)
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(md, encoding="utf-8")

    n_add = len(diff["added_classes"]) + len(diff["added_methods"])
    n_rm = len(diff["removed_classes"]) + len(diff["removed_methods"])
    n_ch = len(diff["changed"])
    uncovered = [b for b in broken if not b["codemod"]]
    print("api-diff: %d added, %d removed, %d changed (%s -> %s); "
          "breaking without codemod: %d; report: %s"
          % (n_add, n_rm, n_ch, old_name, new_name, len(uncovered), args.out))
    for b in uncovered[:MAX_WARN]:
        print("::warning::api-diff breaking `%s` (%s) has no codemod "
              "(docs/api/renames-*.json or deprecated alias)" % (b["item"], b["why"]))
    if len(uncovered) > MAX_WARN:
        print("::warning::api-diff ... and %d more uncovered breaking items"
              % (len(uncovered) - MAX_WARN))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
