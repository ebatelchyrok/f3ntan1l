#!/usr/bin/env python3
"""SAM-236 (plan_v3 V-05, V-14, O-23): patch-day resilience.

Compares two member-IR dumps (old game build -> new game build, the
`fenv-schema` documents `tools/ir/ir.py` reads) and answers the three
patch-day questions:

* what broke / shifted (breaking vs suspicious vs safe, V-05),
* which verbs the host must disable instead of failing the plugin,
* what codemod to suggest (`f3n migrate`, editions registry).

Verb -> schema-field dependencies (VERB_SCHEMA_DEPS) are curated from
the host readers: `FillHeroInfoFromRawSEH` / `TryReadMockSyntheticField`
in host/src/schema_bridge_probe.cpp and the vendored FIELD declarations
in third_party/internal-sdk/client/structs/. Modules never merge
(`tools/ir/ir.py`): a dep matches by bare class name on any module.

Usage:
  python3 tools/patch_day.py old.json new.json [--report-out build/patch-day-report.md]
      [--verbs-out build/patch-day-verbs.json]
      [--disable-header-out sdk/include/dota/detail/patch_disabled_gen.hpp]
  python3 tools/patch_day.py --check        # hermetic: generated header fresh?
  python3 tools/patch_day.py --self-test    # QA on fixtures/patch_day/

Exit codes: 0 = ok (a report with breaking changes is still 0: report,
not a gate, like tools/ir_diff/ir_diff.py); 1 = red check/self-test;
2 = usage/IO error. Stdlib only.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE / "ir"))
import ir as member_ir  # noqa: E402
import gen_area_docs  # noqa: E402

FIXTURES = HERE / "check" / "fixtures" / "patch_day"
GEN_HEADER = (REPO / "sdk" / "include" / "dota" / "detail" /
              "patch_disabled_gen.hpp")
PIN_FILE = REPO / "source2-dump" / "EXPECTED_REVISION"
DEFAULT_REPORT = REPO / "build" / "patch-day-report.md"

# Verb -> [(class, field)] it reads. Curated from the host readers
# (schema_bridge_probe.cpp snapshot fill + mock synthetic fields) and the
# vendored FIELD owners (C_BaseEntity, C_DOTA_BaseNPC, CGameSceneNode).
# Only verbs with a fixed backing field belong here: Schema_ReadField and
# friends take arbitrary field chains from the plugin, so a dump diff can
# never disable them.
VERB_SCHEMA_DEPS: dict[str, list[tuple[str, str]]] = {
    "Entity_GetHealth": [("C_BaseEntity", "m_iHealth")],
    "Entity_GetMaxHealth": [("C_BaseEntity", "m_iMaxHealth")],
    "Entity_IsAlive": [("C_BaseEntity", "m_lifeState")],
    "Entity_GetTeamNum": [("C_BaseEntity", "m_iTeamNum")],
    "Entity_GetAbsOrigin": [("CGameSceneNode", "m_vecAbsOrigin")],
    "NPC_GetMana": [("C_DOTA_BaseNPC", "m_flMana")],
    "NPC_GetMaxMana": [("C_DOTA_BaseNPC", "m_flMaxMana")],
    "NPC_GetManaRegen": [("C_DOTA_BaseNPC", "m_flManaThinkRegen")],
    "NPC_GetHealthRegen": [("C_DOTA_BaseNPC", "m_flHealthThinkRegen")],
}

REASON_MAX = 110


def bare(display: str) -> str:
    """`module::Name` -> `Name` (deps match by bare class name)."""
    return display.rsplit("::", 1)[-1]


def classify(diff: dict) -> tuple[list, list, list]:
    """(breaking, suspicious, safe) as (display, field, detail) rows."""
    breaking, suspicious, safe = [], [], []
    for display in sorted(diff.get("classes", {})):
        d = diff["classes"][display]
        if d.get("status") == "added":
            for f in d.get("added", []):
                safe.append((display, f, "new class" if not d.get("removed") else "new field"))
            continue
        if d.get("status") == "removed":
            for f in d.get("removed", []):
                breaking.append((display, f, "class removed"))
            continue
        for f in d.get("added", []):
            safe.append((display, f, "new field"))
        for f in d.get("removed", []):
            breaking.append((display, f, "field removed"))
        for c in d.get("type", []):
            suspicious.append((display, c["field"],
                               "type %s -> %s" % (c["was"], c["now"])))
        for c in d.get("unit", []):
            suspicious.append((display, c["field"],
                               "unit %s -> %s" % (c["was"], c["now"])))
        for c in d.get("other", []):
            suspicious.append((display, c["field"],
                               "%s changed" % ", ".join(c["keys"])))
    return breaking, suspicious, safe


def rename_guesses(old: dict, new: dict) -> list[tuple[str, str, str]]:
    """(display, was, now): removed+added same type+size in one class."""
    out = []
    old_c = {member_ir.display_class(c.get("module", ""), c.get("name", "")): c
             for c in old.get("classes", [])}
    new_c = {member_ir.display_class(c.get("module", ""), c.get("name", "")): c
             for c in new.get("classes", [])}
    for display in sorted(set(old_c) & set(new_c)):
        of = {f.get("name", ""): f for f in old_c[display].get("fields", [])}
        nf = {f.get("name", ""): f for f in new_c[display].get("fields", [])}
        for r in sorted(set(of) - set(nf)):
            for a in sorted(set(nf) - set(of)):
                if (of[r].get("type") == nf[a].get("type") and
                        of[r].get("size") == nf[a].get("size")):
                    out.append((display, r, a))
    return out


def disabled_verbs(breaking: list, suspicious: list,
                   old_build: str, new_build: str) -> list[dict]:
    """Verbs whose backing field broke or shifted, with host log reasons."""
    hit: dict[str, dict] = {}
    for display, field, detail in breaking + suspicious:
        for verb, deps in VERB_SCHEMA_DEPS.items():
            if verb in hit:
                continue
            for cls, fld in deps:
                if cls == bare(display) and fld == field:
                    reason = ("schema %s.%s %s (%s->%s); "
                              "see build/patch-day-report.md"
                              % (cls, field, detail, old_build, new_build))
                    hit[verb] = {"verb": verb, "class": cls, "field": field,
                                 "change": detail, "reason": reason[:REASON_MAX]}
    return [hit[v] for v in sorted(hit)]


def catalog_areas(diff: dict, breaking: list, suspicious: list, safe: list,
                  disabled: list[dict]) -> tuple[dict, list[str]]:
    """B5-11/O-27: every catalog area test is present and reruns on new IR.

    Affected areas are matched by class/field/verb tokens against the area
    tables (plan/data/covered). All 40 area suites run in `just test`; the
    manifest names them so owners can rerun the full set on the new IR.
    """
    st = gen_area_docs.catalog_status()
    tokens: set[str] = set()
    for display, field, _detail in breaking + suspicious + safe:
        tokens.add(bare(display))
        tokens.add(field)
    for e in disabled:
        tokens.add(e["verb"])
    affected: list[str] = []
    for area in gen_area_docs.all_areas():
        blob = " ".join(
            [area["title"], area["plan"], area["data"], area["tests"]]
            + [f"{v} {h}" for v, h in area["covered"]]
            + area["missing"])
        if any(t and len(t) >= 4 and t in blob for t in tokens):
            affected.append(area["id"])
    if disabled and "24.37" not in affected:
        affected.append("24.37")  # owns patch::VerbDisabled
    affected.sort(key=gen_area_docs.area_sort_key)
    return st, affected


def areas_manifest(st: dict, affected: list[str], old_build: str,
                   new_build: str) -> dict:
    return {
        "old_build": old_build,
        "new_build": new_build,
        "ok": st["ok"],
        "total": st["total"],
        "pages": st["pages"],
        "tests": st["tests"],
        "missing_gaps": st["missing"],
        "errors": st["errors"],
        "all_rerun": [a["id"] for a in st["areas"]],
        "affected": affected,
        "command": "just test (RunSuiteSam232/238/244/246)",
    }


def render_report(old_name: str, new_name: str, breaking: list,
                  suspicious: list, safe: list, disabled: list[dict],
                  renames: list[tuple[str, str, str]],
                  areas_st: dict | None = None,
                  affected: list[str] | None = None) -> str:
    lines = ["# patch-day: %s -> %s" % (old_name, new_name), ""]
    lines.append("## Что сломалось (breaking: поле/класс пропали)")
    if breaking:
        lines += ["- %s.%s (%s)" % (bare(d), f, x) for d, f, x in breaking]
    else:
        lines.append("- нет")
    lines.append("")
    lines.append("## Что сдвинулось (suspicious: тип/смещение/размер)")
    if suspicious:
        lines += ["- %s.%s (%s)" % (bare(d), f, x) for d, f, x in suspicious]
    else:
        lines.append("- нет")
    lines.append("")
    lines.append("## Безопасно (safe: новые поля/классы)")
    if safe:
        lines += ["- %s.%s (%s)" % (bare(d), f, x) for d, f, x in safe]
    else:
        lines.append("- нет")
    lines.append("")
    lines.append("## Отключённые глаголы (плагин жив, глагол недоступен)")
    if disabled:
        for e in disabled:
            lines.append("- %s: %s.%s %s" % (e["verb"], e["class"],
                                             e["field"], e["change"]))
    else:
        lines.append("- нет: все глаголы таблицы deps на месте")
    lines.append("")
    lines.append("## Codemod-подсказки")
    if renames:
        for display, was, now in renames:
            lines.append("- похоже на переименование: %s.%s -> %s.%s "
                         "(тот же тип/размер); проверьте и добавьте шаг в "
                         "docs/api/editions.json (`f3n migrate`), "
                         "см. docs/api_migration.md" % (bare(display), was,
                                                        bare(display), now))
    if breaking or suspicious:
        lines.append("- нетривиальные места: внесите вручную, затем "
                     "`f3n migrate --dry-run --dir <плагин>` и "
                     "`just test`")
    if not renames and not breaking and not suspicious:
        lines.append("- нечего переписывать")
    lines.append("")
    if areas_st is not None:
        lines.append("## Тесты областей на новом IR (B5-11, O-27)")
        lines.append(
            "- областей: %d, страниц: %d, тестов MockWorld+record: %d, "
            "пробелов с причиной: %d"
            % (areas_st["total"], areas_st["pages"], areas_st["tests"],
               areas_st["missing"]))
        lines.append("- прогон на новом IR: все %d областей — `just test` "
                     "(RunSuiteSam232/238/244/246); манифест: "
                     "build/patch-day-areas.json" % areas_st["total"])
        lines.append("- затронутые области: %s"
                     % (", ".join(affected) if affected else "нет совпадений"))
        if areas_st["errors"]:
            lines.append("- ОШИБКИ полноты каталога:")
            lines += ["  - %s" % e for e in areas_st["errors"]]
        lines.append("")
    return "\n".join(lines)


def render_header(disabled: list[dict], old_build: str,
                  new_build: str) -> str:
    # MSVC rejects zero-size arrays (C2466) and range-for over an unsized
    # array (C3316): an empty disable list still declares one dummy slot,
    # never visited because kPatchDisabledVerbCount is 0.
    count = len(disabled)
    lines = ["#pragma once", "",
             "// Auto-generated by tools/patch_day.py from the IR diff",
             "// (%s -> %s). DO NOT EDIT BY HAND; rerun" % (old_build, new_build),
             "// `python3 tools/f3n.py patch-day <old> <new>` and commit the diff.",
             "// The host nulls exactly these verbs (BuildModuleApiCopy) with",
             "// the reason below in the deny message; the plugin keeps running.",
             "",
             '#include "dota/detail/api_verbs.hpp"', "",
             "namespace dota::abi {", "",
             "// What: verbs whose backing schema field broke or shifted.",
             "// Low-level: none (data for the host import gate).",
             "// Cost: none (load time only).",
             "// Thread: any.",
             "struct PatchDisabledVerb {",
             "  const char *name = \"\";",
             "  const char *reason = \"\";",
             "};", "",
             "inline constexpr const char *kPatchDisabledOldBuild = \"%s\";"
             % old_build,
             "inline constexpr const char *kPatchDisabledNewBuild = \"%s\";"
             % new_build,
             "inline constexpr unsigned kPatchDisabledVerbCount = %d;" % count,
             "inline constexpr PatchDisabledVerb kPatchDisabledVerbs[%d] = {"
             % (count if count else 1)]
    for e in disabled:
        lines.append('    {"%s", "%s"},' % (e["verb"], e["reason"]))
    if not disabled:
        lines.append("    // No disabled verbs for this build pair.")
    lines += ["};", "",
              "inline constexpr const char *FindPatchDisabledReason(",
              "    const char *verb) noexcept {",
              "  if (!verb)",
              "    return nullptr;",
              "  for (unsigned i = 0; i < kPatchDisabledVerbCount; ++i) {",
              "    const PatchDisabledVerb &d = kPatchDisabledVerbs[i];",
              "    const char *a = d.name, *b = verb;",
              "    while (*a && *a == *b) {",
              "      ++a;",
              "      ++b;",
              "    }",
              "    if (*a == *b)",
              "      return d.reason;",
              "  }",
              "  return nullptr;",
              "}", "",
              "}  // namespace dota::abi", ""]
    return "\n".join(lines)


def read_pin() -> str:
    try:
        return PIN_FILE.read_text(encoding="utf-8").strip().split()[0]
    except OSError:
        return "unknown"


def build_id(doc: dict) -> str:
    meta = doc.get("meta", {}) if isinstance(doc.get("meta"), dict) else {}
    return str(meta.get("build_id") or doc.get("build_id") or "unpinned")


def cmd_diff(args: argparse.Namespace) -> int:
    try:
        old = member_ir.load_ir(args.old)
        new = member_ir.load_ir(args.new)
    except member_ir.IrError as e:
        print("patch-day FAIL: %s" % e, file=sys.stderr)
        return 2
    diff = member_ir.diff_docs(old, new)
    breaking, suspicious, safe = classify(diff)
    old_build, new_build = build_id(old), build_id(new)
    if old_build == "unpinned" or new_build == "unpinned":
        pin = read_pin()
        old_build = old_build if old_build != "unpinned" else pin
        new_build = new_build if new_build != "unpinned" else pin
    disabled = disabled_verbs(breaking, suspicious, old_build, new_build)
    renames = rename_guesses(old, new)
    areas_st, affected = catalog_areas(diff, breaking, suspicious, safe, disabled)
    report = render_report(args.old, args.new, breaking, suspicious, safe,
                           disabled, renames, areas_st, affected)
    if not args.json:
        print(report, end="")
    enabled = sorted(set(VERB_SCHEMA_DEPS) - {e["verb"] for e in disabled})
    verbs_doc = {"old_build": old_build, "new_build": new_build,
                 "breaking": len(breaking), "suspicious": len(suspicious),
                 "safe": len(safe), "disabled": disabled,
                 "enabled": enabled, "renames": [
                     {"class": bare(d), "was": w, "now": n}
                     for d, w, n in renames]}
    if args.json:
        print(json.dumps(verbs_doc, ensure_ascii=False, indent=2))
    if args.report_out:
        Path(args.report_out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.report_out).write_text(report, encoding="utf-8")
    if args.verbs_out:
        Path(args.verbs_out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.verbs_out).write_text(json.dumps(
            verbs_doc, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    if args.disable_header_out:
        Path(args.disable_header_out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.disable_header_out).write_text(
            render_header(disabled, old_build, new_build), encoding="utf-8")
    if getattr(args, "areas_out", None):
        Path(args.areas_out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.areas_out).write_text(json.dumps(
            areas_manifest(areas_st, affected, old_build, new_build),
            ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    if not areas_st["ok"]:
        print("patch-day FAIL: catalog areas incomplete (see report)",
              file=sys.stderr)
        return 1
    return 0


def cmd_check(args: argparse.Namespace) -> int:
    """Hermetic CI gate: committed header is fresh and names real verbs."""
    failures = []
    try:
        import gen_api_verbs as gav
        text = (REPO / "sdk" / "include" / "dota" / "detail"
                / "bridge_def.hpp").read_text(encoding="utf-8")
        rows, _ = gav.parse_table(text)
        known = {r[0] for r in rows}
    except (OSError, ValueError) as e:
        print("patch-day-check FAIL: cannot parse X-table (%s)" % e)
        return 2
    try:
        gen = GEN_HEADER.read_text(encoding="utf-8")
    except OSError as e:
        print("patch-day-check FAIL: %s unreadable (%s)" % (GEN_HEADER, e))
        return 1
    for m in re.finditer(r'\{"([A-Za-z_]\w*)",\s*"([^"]*)"\}', gen):
        name, reason = m.group(1), m.group(2)
        if name not in known:
            failures.append("unknown verb %r (X-table drift)" % name)
        if not reason:
            failures.append("empty reason for %s" % name)
        if len(reason) > REASON_MAX:
            failures.append("reason too long for %s (%d)" % (name, len(reason)))
        if "patch-day-report" not in reason:
            failures.append("reason for %s names no report" % name)
    m = re.search(r'kPatchDisabledOldBuild = "([^"]*)"', gen)
    if not m or m.group(1) != read_pin():
        failures.append("stale pin (header %r, want %r: rerun f3n patch-day)"
                        % (m.group(1) if m else "? ", read_pin()))
    areas_st = gen_area_docs.catalog_status()
    for e in areas_st["errors"]:
        failures.append("catalog: %s" % e)
    if getattr(args, "areas_out", None):
        Path(args.areas_out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.areas_out).write_text(json.dumps(
            areas_manifest(areas_st, [], read_pin(), read_pin()),
            ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    if failures:
        if getattr(args, "json", False):
            print(json.dumps({"ok": False, "pin": read_pin(),
                              "failures": failures}, ensure_ascii=False))
        else:
            print("patch-day-check FAIL:")
            for f in failures:
                print("  - %s" % f)
        return 1
    if getattr(args, "report_out", None):
        out = Path(args.report_out)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text("# patch-day-check\n\npin: %s\nheader: %s\n"
                       "verdict: fresh, no disabled verbs\n"
                       % (read_pin(), GEN_HEADER.name), encoding="utf-8")
    if getattr(args, "json", False):
        print(json.dumps({"ok": True, "pin": read_pin()}, ensure_ascii=False))
    else:
        print("ok patch-day-check: header fresh for pin %s" % read_pin())
    return 0


def expect(cond: bool, what: str, failures: list) -> None:
    if not cond:
        failures.append(what)


def self_test() -> int:
    """QA (acceptance): report + disable on the two committed fixtures."""
    failures: list[str] = []
    old = member_ir.load_ir(FIXTURES / "old.json")
    new = member_ir.load_ir(FIXTURES / "new.json")
    diff = member_ir.diff_docs(old, new)
    breaking, suspicious, safe = classify(diff)
    disabled = disabled_verbs(breaking, suspicious, "old", "new")
    renames = rename_guesses(old, new)
    by_verb = {e["verb"]: e for e in disabled}

    flat_b = {(bare(d), f) for d, f, _ in breaking}
    flat_s = {(bare(d), f) for d, f, _ in suspicious}
    flat_f = {(bare(d), f) for d, f, _ in safe}
    expect(("C_BaseEntity", "m_lifeState") in flat_b, "report: removed field", failures)
    expect(("C_DOTA_BaseNPC", "m_flManaThinkRegen") in flat_b, "report: removed regen", failures)
    expect(("C_BaseEntity", "m_iHealth") in flat_s, "report: shifted health", failures)
    expect(("C_BaseEntity", "m_bDormant") in flat_f, "report: added field", failures)
    expect(("C_DOTA_PlayerResource", "m_vecPlayerTeamData") in flat_f, "report: added class", failures)
    expect(("C_BaseEntity", "m_iHealth") not in flat_f, "health is not safe", failures)

    expect("Entity_GetHealth" in by_verb, "changed-field verb disabled", failures)
    expect("Entity_IsAlive" in by_verb, "removed-field verb disabled", failures)
    expect("NPC_GetManaRegen" in by_verb, "removed-regen verb disabled", failures)
    for alive in ("Entity_GetTeamNum", "Entity_GetMaxHealth", "NPC_GetMana"):
        expect(alive not in by_verb, "%s still enabled" % alive, failures)
    for e in disabled:
        expect(len(e["reason"]) <= REASON_MAX, "reason fits deny buffer", failures)
        expect(e["verb"] in VERB_SCHEMA_DEPS, "disabled verb is a table verb", failures)

    report = render_report("old", "new", breaking, suspicious, safe, disabled, renames)
    expect("Entity_GetHealth" in report, "report names disabled verb", failures)
    expect("m_iHealth" in report and "m_lifeState" in report, "report names fields", failures)
    expect(any(w == "m_iTaggedAsVisibleByTeam" for _, w, _ in renames),
           "rename guess for the masked field", failures)
    expect(any("f3n migrate" in line for line in report.splitlines()),
           "report suggests codemod", failures)
    header = render_header(disabled, "old", "new")
    expect('"Entity_GetHealth"' in header, "header carries disabled verb", failures)
    expect("FindPatchDisabledReason" in header, "header carries lookup", failures)
    expect(all('"%s"' % v not in header
               for v in ("Entity_GetTeamNum", "NPC_GetMana")),
           "header keeps live verbs out", failures)
    # MSVC has no zero-size arrays (C2466) or range-for over unsized
    # arrays (C3316): the empty header must stay sized with a zero count.
    empty = render_header([], "old", "new")
    expect("kPatchDisabledVerbCount = 0" in empty,
           "empty header carries zero count", failures)
    expect("kPatchDisabledVerbs[1]" in empty,
           "empty header is MSVC-sized", failures)
    expect("kPatchDisabledVerbs[]" not in empty,
           "empty header has no unsized array", failures)
    expect("for (const auto &d : kPatchDisabledVerbs)" not in empty,
           "empty header has no range-for", failures)

    # B5-11/O-27: every catalog area test runs on the new IR; manifest names all.
    areas_st, affected = catalog_areas({}, breaking, suspicious, safe, disabled)
    expect(areas_st["ok"] and areas_st["total"] == 40,
           "catalog completeness: 40 areas with page+test", failures)
    expect(len(areas_manifest(areas_st, affected, "old", "new")["all_rerun"]) == 40,
           "area manifest lists all 40 rerun areas", failures)
    area_report = render_report("old", "new", breaking, suspicious, safe,
                                disabled, renames, areas_st, affected)
    expect("Тесты областей на новом IR" in area_report,
           "report names the area test section", failures)

    if failures:
        print("patch-day --self-test FAIL:")
        for f in failures:
            print("  - %s" % f)
        return 1
    print("ok patch-day --self-test (%d breaking, %d suspicious, %d safe, "
          "%d disabled)" % (len(breaking), len(suspicious), len(safe), len(disabled)))
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(prog="patch-day",
                                 description="patch resilience: IR diff, "
                                 "verb disable list, codemod hints (SAM-236)")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("old", nargs="?")
    ap.add_argument("new", nargs="?")
    ap.add_argument("--report-out", default=None)
    ap.add_argument("--verbs-out", default=None)
    ap.add_argument("--disable-header-out", default=None)
    ap.add_argument("--areas-out", default=None,
                    help="catalog area test manifest (B5-11)")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if args.check:
        return cmd_check(args)
    if not args.old or not args.new:
        ap.print_usage(sys.stderr)
        return 2
    return cmd_diff(args)


if __name__ == "__main__":
    sys.exit(main())