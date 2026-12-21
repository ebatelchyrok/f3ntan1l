#!/usr/bin/env python3
"""SAM-206 codemod (plan_v3 B3-23): dota::unsafe -> dota::raw.

Переписывает слой сырого доступа на новое имя:
    #include <dota/unsafe.hpp>  ->  #include <dota/raw.hpp>
    dota::unsafe::X             ->  dota::raw::X
    dota::unsafe                ->  dota::raw     (using namespace, комментарии)
    unsafe::why / unsafe::Peek  ->  raw::why / raw::Peek  (голый префикс, не dota::)
    tools/unsafe_report.py      ->  tools/raw_report.py
    docs/unsafe.md              ->  docs/raw.md
    unsafe_header_test / unsafe_suite / RunSuiteUnsafe /
    SUITE UNSAFE / [Suite UNSAFE] / unsafe-report -> raw- spelling.

ABI не тронута: Unsafe_Guard, UnsafeFault, UnsafeModuleInfo, kUnsafe*,
TrackUnsafeHook и имя ABI-группы Unsafe остаются как есть (проверено
self-test: строки с `Unsafe_` не переписываются).

Scope: plugins/, tests/, sdk/include (кроме generated/ и detail/),
tools/*.py, justfile, .github/workflows/ci.yml, BUCK-файлы и активные доки
(docs/raw.md, docs/layers.md, docs/plugin-authoring.md, docs/errors/,
docs/api/, docs/sdk_next_steps.md, api_docs_allowlist).
Намеренно вне scope (замороженная история, не код): docs/plan_v3.md
и другие исторические разборы цитируют старое имя.

Usage:
    python3 tools/codemod_unsafe_to_raw.py --check   # gate: exit 1, если старое имя осталось
    python3 tools/codemod_unsafe_to_raw.py --apply   # переписать in place
    python3 tools/codemod_unsafe_to_raw.py --self-test
"""

from __future__ import annotations

import argparse
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]

CODE_ROOTS = [REPO / "plugins", REPO / "tests", REPO / "sdk" / "include"]
HOST_ROOT = REPO / "host"
HOST_SUFFIXES = {".hpp", ".cpp", ".inl"}
TOOL_FILES = [REPO / "tools" / "check_layers.py"]
JUSTFILE = REPO / "justfile"
CI_WORKFLOW = REPO / ".github" / "workflows" / "ci.yml"
ALLOWLIST = REPO / "tools" / "api_docs_allowlist.txt"
ACTIVE_DOCS = [
    REPO / "docs" / "raw.md",
    REPO / "docs" / "layers.md",
    REPO / "docs" / "plugin-authoring.md",
    REPO / "docs" / "sdk_next_steps.md",
    REPO / "AGENTS.md",
]
ACTIVE_DOC_DIRS = [REPO / "docs" / "errors", REPO / "docs" / "api"]
SKIP_SEGMENTS = {"generated", "detail"}
SKIP_NAMES = {"codemod_unsafe_to_raw.py"}

# Файлы, которых после миграции быть не должно (удаление — часть задачи).
# unsafe_abi.hpp -> raw_abi.hpp: имена POD/вербов внутри заморожены ABI.
DELETED_FILES = [
    REPO / "sdk" / "include" / "dota" / "unsafe.hpp",
    REPO / "sdk" / "include" / "dota" / "unsafe_abi.hpp",
    REPO / "tools" / "unsafe_report.py",
    REPO / "docs" / "unsafe.md",
    REPO / "tests" / "unsafe_header_test.cpp",
]

# Порядок важен: сначала длинные формы, потом короткие.
REPLACEMENTS = [
    (re.compile(r"dota/unsafe_abi\.hpp"), "dota/raw_abi.hpp"),
    (re.compile(r"dota/unsafe\.hpp"), "dota/raw.hpp"),
    (re.compile(r"dota::unsafe::"), "dota::raw::"),
    (re.compile(r"\bdota::unsafe\b"), "dota::raw"),
    (re.compile(r"(?<![A-Za-z_:])unsafe::"), "raw::"),
    (re.compile(r"tools/unsafe_report\.py"), "tools/raw_report.py"),
    (re.compile(r"docs/unsafe\.md"), "docs/raw.md"),
    (re.compile(r"\bunsafe\.hpp\b"), "raw.hpp"),
    (re.compile(r"unsafe_header_test"), "raw_header_test"),
    (re.compile(r"unsafe_suite"), "raw_suite"),
    (re.compile(r"RunSuiteUnsafe"), "RunSuiteRaw"),
    (re.compile(r"SUITE UNSAFE"), "SUITE RAW"),
    (re.compile(r"\[Suite UNSAFE\]"), "[Suite RAW]"),
    (re.compile(r"Suite UNSAFE"), "Suite RAW"),
    (re.compile(r"\bunsafe-report\b"), "raw-report"),
]

# Gate-паттерны: остаток старого имени после миграции. Покрывает каждую
# форму из REPLACEMENTS (включая пути удалённых файлов и старое имя
# ABI-заголовка): всё, что переименовывается, тем же списком и ловится.
GATE_RES = [
    re.compile(r"\bdota::unsafe\b"),
    re.compile(r"dota/unsafe\.hpp"),
    re.compile(r"dota/unsafe_abi\.hpp"),
    re.compile(r"(?<![A-Za-z_:])unsafe::"),
    re.compile(r"tools/unsafe_report\.py"),
    re.compile(r"docs/unsafe\.md"),
    re.compile(r"unsafe_header_test"),
    re.compile(r"RunSuiteUnsafe"),
    re.compile(r"SUITE UNSAFE"),
    re.compile(r"\[Suite UNSAFE\]"),
    re.compile(r"Suite UNSAFE"),
    re.compile(r"\bunsafe-report\b"),
]


def iter_targets():
    files: list[Path] = []
    for root in CODE_ROOTS:
        if not root.is_dir():
            continue
        for p in sorted(root.rglob("*")):
            if not p.is_file() or p.suffix not in {".hpp", ".cpp"}:
                continue
            rel = p.relative_to(REPO)
            if any(seg in SKIP_SEGMENTS for seg in rel.parts):
                continue
            if p.name in SKIP_NAMES:
                continue
            files.append(p)
    if HOST_ROOT.is_dir():
        for p in sorted(HOST_ROOT.rglob("*")):
            if p.is_file() and p.suffix in HOST_SUFFIXES:
                files.append(p)
    files.extend(f for f in TOOL_FILES if f.is_file())
    if JUSTFILE.is_file():
        files.append(JUSTFILE)
    if CI_WORKFLOW.is_file():
        files.append(CI_WORKFLOW)
    for buck_root in (REPO / "host", REPO / "plugins", REPO / "tests",
                      REPO / "sdk", REPO / "bzl"):
        if buck_root.is_dir():
            files.extend(sorted(buck_root.rglob("BUCK")))
    if ALLOWLIST.is_file():
        files.append(ALLOWLIST)
    for doc in ACTIVE_DOCS:
        if doc.is_file():
            files.append(doc)
    for d in ACTIVE_DOC_DIRS:
        if d.is_dir():
            files.extend(sorted(p for p in d.rglob("*.md") if p.is_file()))
    return files


def rewrite(text: str) -> str:
    for rx, to in REPLACEMENTS:
        text = rx.sub(to, text)
    return text


def gate_errors() -> list[str]:
    errors: list[str] = []
    for p in iter_targets():
        try:
            text = p.read_text(encoding="utf-8", errors="replace")
        except OSError as e:
            errors.append(f"{p}: cannot read ({e})")
            continue
        rel = p.relative_to(REPO).as_posix()
        for rx in GATE_RES:
            for m in rx.finditer(text):
                line = text.count("\n", 0, m.start()) + 1
                errors.append(f"{rel}:{line}: осталось старое имя: {m.group(0)}")
                break
    for p in DELETED_FILES:
        if p.exists():
            errors.append(f"{p.relative_to(REPO).as_posix()}: файл должен быть удалён")
    return errors


def do_check() -> int:
    errors = gate_errors()
    if errors:
        sys.stderr.write("codemod_unsafe_to_raw --check FAILED:\n")
        for e in errors:
            sys.stderr.write(f"  - {e}\n")
        return 1
    print("codemod_unsafe_to_raw: no dota::unsafe mentions, deleted files gone")
    return 0


def do_apply() -> int:
    changed = 0
    for p in iter_targets():
        text = p.read_text(encoding="utf-8", errors="replace")
        new = rewrite(text)
        if new != text:
            p.write_text(new, encoding="utf-8")
            changed += 1
    print(f"codemod_unsafe_to_raw: rewritten {changed} file(s)")
    return do_check()


def do_self_test() -> int:
    failures: list[str] = []

    def check(cond: bool, what: str) -> None:
        if not cond:
            failures.append(what)

    # 1. Переписка старых форм (включая ABI-имена, которые трогать нельзя).
    old = (
        '#include <dota/unsafe.hpp>\n'
        'using namespace dota::unsafe;\n'
        'auto r = dota::unsafe::Peek<int>(unsafe::why<"x">, a);\n'
        '// см. tools/unsafe_report.py и docs/unsafe.md\n'
        'auto t = unsafe_header_test + unsafe_suite + RunSuiteUnsafe;\n'
        '// SUITE UNSAFE [Suite UNSAFE] just unsafe-report\n'
        'bool ok = api->Unsafe_Guard && api->Unsafe_LedgerCount;\n'
        'dota::UnsafeFault f; dota::coff::TrackUnsafeHook;\n'
    )
    new = rewrite(old)
    check("dota/raw.hpp" in new, "include rewritten")
    check("dota::raw::Peek" in new, "qualified rewritten")
    check("dota::raw;" in new, "namespace rewritten")
    check("raw::why" in new, "bare unsafe:: rewritten")
    check("tools/raw_report.py" in new and "docs/raw.md" in new, "tool/doc paths rewritten")
    check("raw_header_test" in new and "raw_suite" in new and "RunSuiteRaw" in new,
          "test symbols rewritten")
    check("SUITE RAW" in new and "[Suite RAW]" in new and "raw-report" in new,
          "labels rewritten")
    check(rewrite('#include "dota/unsafe_abi.hpp"\n') == '#include "dota/raw_abi.hpp"\n',
          "abi header include rewritten")
    check("Unsafe_Guard" in new and "Unsafe_LedgerCount" in new, "ABI verbs kept")
    check("UnsafeFault" in new and "TrackUnsafeHook" in new, "ABI types kept")
    check(rewrite("run tools/unsafe_report.py, see docs/unsafe.md\n") ==
          "run tools/raw_report.py, see docs/raw.md\n",
          "tool/doc paths rewritten")
    check(rewrite('#include "unsafe.hpp"\n') == '#include "raw.hpp"\n',
          "bare header name rewritten")

    # 2. --check на чистом дереве проходит, на грязном падает.
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        (t / "p.cpp").write_text('#include <dota/raw.hpp>\n', encoding="utf-8")
        (t / "q.cpp").write_text('auto x = dota::unsafe::Peek<int>(w, a);\n',
                                 encoding="utf-8")
        (t / "r.cpp").write_text('#include "dota/unsafe_abi.hpp"\n',
                                 encoding="utf-8")
        clean = [e for e in gate_errors_on([t / "p.cpp"], t)]
        dirty = [e for e in gate_errors_on([t / "q.cpp"], t)]
        dirty_abi = [e for e in gate_errors_on([t / "r.cpp"], t)]
        check(not clean, "clean file passes")
        check(len(dirty) == 1 and "q.cpp" in dirty[0], "dirty file fails")
        check(len(dirty_abi) == 1 and "r.cpp" in dirty_abi[0],
              "abi include leftover fails")

    if failures:
        sys.stderr.write("codemod self-test FAILED:\n")
        for f in failures:
            sys.stderr.write(f"  - {f}\n")
        return 1
    print("codemod self-test: ok")
    return 0


def gate_errors_on(files: list[Path], base: Path) -> list[str]:
    errors: list[str] = []
    for p in files:
        text = p.read_text(encoding="utf-8", errors="replace")
        for rx in GATE_RES:
            if rx.search(text):
                errors.append(f"{p.relative_to(base).as_posix()}: leftover")
                break
    return errors


def main() -> int:
    ap = argparse.ArgumentParser()
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--check", action="store_true")
    g.add_argument("--apply", action="store_true")
    g.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return do_self_test()
    if args.apply:
        return do_apply()
    return do_check()


if __name__ == "__main__":
    sys.exit(main())
