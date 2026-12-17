#!/usr/bin/env python3
"""SAM-193 (plan_v3 R-15/U-05): единый индекс ошибок как CI-гейт.

Проверяет docs/errors/registry.json против страниц docs/errors/E*.md
и текстов в коде:

  * схема реестра (code/kind/title/sdk/page, уникальность, retired-массив);
  * у каждого активного кода есть страница с заголовком `# <CODE>`,
    разделами `## До` / `## После` и ссылкой на раздел SDK из реестра;
  * нет страниц-сирот вне реестра;
  * текст каждого кода живёт в коде (E10xx и виды abi/rights —
    host LoadErrorText, E12xx — human_errors.hpp, E20xx — fn::FaultECode);
  * удалённый код не переиспользуется: retired ∩ active пуст,
    каждый retired встречался активным в git-истории реестра, удаление
    кода без записи в retired запрещено
    (ever_active − active − retired = ∅), retired append-only
    (ever_retired ⊆ retired) и никогда не оживает
    (ever_retired ∩ active = ∅) — всё по git-истории реестра.

Usage:
  python tools/check/check_errors.py              # гейт над репозиторием
  python tools/check/check_errors.py --self-test  # мета-проверка гейта
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
REGISTRY = REPO / "docs" / "errors" / "registry.json"
PAGES_DIR = REPO / "docs" / "errors"
KERNEL = REPO / "host" / "include" / "kernel_process.hpp"
HUMAN = REPO / "sdk" / "include" / "dota" / "human_errors.hpp"
FAULT = REPO / "sdk" / "include" / "fn" / "fault.hpp"

CODE_RE = re.compile(r"^E\d{4}$")
PAGE_RE = re.compile(r"^E\d{4}\.md$")
KINDS = {"loader", "abi", "rights", "compile", "runtime"}


def load_registry(path: Path = REGISTRY) -> dict:
    try:
        doc = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        raise ValueError(f"missing registry: {path}")
    except json.JSONDecodeError as e:
        raise ValueError(f"registry is not valid JSON: {e}")
    if not isinstance(doc, dict):
        raise ValueError("registry top object must be a dict")
    return doc


def check_schema(doc: dict) -> list[str]:
    problems = []
    if doc.get("version") != 1:
        problems.append("registry: version must be 1")
    retired = doc.get("retired")
    if not isinstance(retired, list) or any(not isinstance(c, str) for c in retired):
        problems.append("registry: retired must be a list of strings")
        retired = []
    codes = doc.get("codes")
    if not isinstance(codes, list):
        return problems + ["registry: codes must be a list"]
    seen: set[str] = set()
    for i, e in enumerate(codes):
        where = f"registry.codes[{i}]"
        if not isinstance(e, dict):
            problems.append(f"{where}: entry must be a dict")
            continue
        for k in ("code", "kind", "title", "sdk", "page"):
            if not isinstance(e.get(k), str) or not e[k]:
                problems.append(f"{where}: {k} must be a non-empty string")
        code = e.get("code", "")
        if code in seen:
            problems.append(f"{where}: duplicate code {code}")
        seen.add(code)
        if isinstance(code, str) and not CODE_RE.match(code):
            problems.append(f"{where}: bad code format {code!r}")
        if e.get("kind") not in KINDS:
            problems.append(f"{where}: kind must be one of {sorted(KINDS)}")
        if isinstance(e.get("title"), str) and len(e["title"]) > 80:
            problems.append(f"{where}: title names the cause, keep it <= 80 chars")
        if isinstance(e.get("code"), str) and isinstance(e.get("page"), str):
            if e["page"] != f"docs/errors/{e['code']}.md":
                problems.append(f"{where}: page must be docs/errors/{e['code']}.md")
    for c in retired:
        if not CODE_RE.match(c):
            problems.append(f"registry.retired: bad code format {c!r}")
        if c in seen:
            problems.append(f"registry.retired: {c} is still active (never reuse removed codes)")
    return problems


def check_pages(doc: dict, pages_dir: Path = PAGES_DIR) -> list[str]:
    problems = []
    for e in doc.get("codes", []):
        if not isinstance(e, dict):
            continue
        code, sdk, page = e.get("code", ""), e.get("sdk", ""), e.get("page", "")
        p = REPO / page if pages_dir == PAGES_DIR else pages_dir / Path(page).name
        if not p.is_file():
            problems.append(f"{code}: missing page {page}")
            continue
        text = p.read_text(encoding="utf-8")
        if not text.startswith(f"# {code}"):
            problems.append(f"{code}: page must start with `# {code}`")
        if code not in text:
            problems.append(f"{code}: page never mentions its own code")
        if "## До" not in text:
            problems.append(f"{code}: page needs a `## До` section")
        if "## После" not in text:
            problems.append(f"{code}: page needs a `## После` section")
        if sdk and sdk not in text:
            problems.append(f"{code}: page must link its SDK section ({sdk})")
    listed = {e["page"] for e in doc.get("codes", []) if isinstance(e, dict) and "page" in e}
    for f in sorted(pages_dir.glob("E*.md")):
        if not PAGE_RE.match(f.name):
            continue
        rel = f.relative_to(REPO).as_posix() if pages_dir == PAGES_DIR else f.name
        want = rel if pages_dir == PAGES_DIR else f"docs/errors/{f.name}"
        if want not in listed:
            problems.append(f"{f.name}: orphan page, register it or delete it")
    return problems


def check_texts(doc: dict, kernel: Path = KERNEL, human: Path = HUMAN,
                fault: Path = FAULT) -> list[str]:
    problems = []
    try:
        ktext = kernel.read_text(encoding="utf-8")
        htext = human.read_text(encoding="utf-8")
        ftext = fault.read_text(encoding="utf-8")
    except FileNotFoundError as e:
        return [f"code source missing: {e.filename}"]
    for e in doc.get("codes", []):
        if not isinstance(e, dict):
            continue
        code, kind = e.get("code", ""), e.get("kind", "")
        if kind in ("loader", "abi", "rights"):
            # abi/rights reuse the loader audit path: their text lives in
            # host LoadErrorText next to the loader codes.
            if f'"{code}"' not in ktext:
                problems.append(f"{code}: no {code} text in host LoadErrorText")
        elif kind == "compile":
            if f"[{code}]" not in htext:
                problems.append(f"{code}: no [{code}] hint in human_errors.hpp")
        elif kind == "runtime":
            if f'"{code}"' not in ftext:
                problems.append(f"{code}: no {code} in fn::FaultECode")
    return problems


def history_sets(repo: Path = REPO,
                 rel: str = "docs/errors/registry.json") -> tuple[set[str], set[str]]:
    """(ever_active, ever_retired) over every committed revision of the registry."""
    ever_active: set[str] = set()
    ever_retired: set[str] = set()
    log = subprocess.run(["git", "-C", str(repo), "log", "--format=%H", "--", rel],
                         capture_output=True, text=True)
    if log.returncode != 0:
        raise ValueError(f"git log failed for {rel}: {log.stderr.strip()}")
    for rev in log.stdout.split():
        show = subprocess.run(["git", "-C", str(repo), "show", f"{rev}:{rel}"],
                              capture_output=True, text=True)
        if show.returncode != 0:
            continue
        try:
            doc = json.loads(show.stdout)
        except json.JSONDecodeError:
            continue
        for e in doc.get("codes", []):
            if isinstance(e, dict) and isinstance(e.get("code"), str):
                ever_active.add(e["code"])
        for c in doc.get("retired", []):
            if isinstance(c, str):
                ever_retired.add(c)
    return ever_active, ever_retired


def check_no_reuse(doc: dict, repo: Path = REPO) -> list[str]:
    active = {e["code"] for e in doc.get("codes", [])
              if isinstance(e, dict) and isinstance(e.get("code"), str)}
    retired = {c for c in doc.get("retired", []) if isinstance(c, str)}
    try:
        ever_active, ever_retired = history_sets(repo)
    except ValueError as e:
        return [str(e)]
    problems = [f"registry.retired: {c} was never an active code"
                for c in sorted(retired) if c not in ever_active]
    # A code that was active and now is neither active nor retired was
    # deleted without a retired entry: its reuse would pass unnoticed.
    problems += [f"registry: {c} was removed without a retired entry "
                 f"(deleted codes stay retired, never reused)"
                 for c in sorted(ever_active - active - retired)]
    # retired is append-only: dropping the entry must not free the code.
    problems += [f"registry.retired: entry for {c} was deleted "
                 f"(retired is append-only)"
                 for c in sorted(ever_retired - retired)]
    # A retired code must never become active again, even if its retired
    # entry was deleted first.
    problems += [f"registry: {c} reuses a retired code (never reuse removed codes)"
                 for c in sorted(ever_retired & active)]
    return problems


def run() -> list[str]:
    try:
        doc = load_registry()
    except ValueError as e:
        return [str(e)]
    problems = check_schema(doc)
    problems += check_pages(doc)
    problems += check_texts(doc)
    problems += check_no_reuse(doc, REPO)
    return problems


def _write(path: Path, text: str) -> None:
    path.write_text(text, encoding="utf-8")


def self_test() -> None:
    """Gate must catch: missing page, bad section, orphan, text gap, reuse."""
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        pages = root / "pages"
        pages.mkdir()
        reg = root / "registry.json"
        good = {"version": 1, "retired": [],
                "codes": [{"code": "E1001", "kind": "loader", "title": "t",
                           "sdk": "K", "page": "docs/errors/E1001.md"}]}
        _write(reg, json.dumps(good))
        _write(pages / "E1001.md", "# E1001\nK\n## До\n## После\n")
        kernel = root / "k.hpp"
        human = root / "h.hpp"
        fault = root / "f.hpp"
        _write(kernel, '"E1001"')
        _write(human, "")
        _write(fault, "")
        doc = load_registry(reg)
        assert check_schema(doc) == [], check_schema(doc)
        assert check_pages(doc, pages) == [], check_pages(doc, pages)
        assert check_texts(doc, kernel, human, fault) == [], \
            check_texts(doc, kernel, human, fault)
        # Missing page.
        (pages / "E1001.md").unlink()
        assert any("missing page" in p for p in check_pages(doc, pages))
        _write(pages / "E1001.md", "# E1001\nno sections here\n")
        ps = check_pages(doc, pages)
        assert any("## До" in p for p in ps) and any("K" in p for p in ps), ps
        # Orphan page.
        _write(pages / "E1001.md", "# E1001\nK\n## До\n## После\n")
        _write(pages / "E1999.md", "# E1999\n")
        assert any("orphan" in p for p in check_pages(doc, pages))
        (pages / "E1999.md").unlink()
        # Text gap.
        _write(kernel, "nothing here")
        assert any("LoadErrorText" in p for p in check_texts(doc, kernel, human, fault))
        # abi/rights kinds need host text too: a future ABI/rights code
        # without LoadErrorText must fail the gate.
        _write(kernel, '"E1001"')
        abidoc = {"version": 1, "retired": [],
                  "codes": [{"code": "E1101", "kind": "abi", "title": "t",
                             "sdk": "K", "page": "docs/errors/E1001.md"},
                            {"code": "E1001", "kind": "loader", "title": "t",
                             "sdk": "K", "page": "docs/errors/E1001.md"}]}
        _write(pages / "E1101.md", "# E1101\nK\n## До\n## После\n")
        assert any("E1101" in p for p in check_texts(abidoc, kernel, human, fault)), \
            check_texts(abidoc, kernel, human, fault)
        (pages / "E1101.md").unlink()
        # Retired overlap + never-active retired.
        bad = {"version": 1, "retired": ["E1001"],
               "codes": [{"code": "E1001", "kind": "loader", "title": "t",
                          "sdk": "K", "page": "docs/errors/E1001.md"}]}
        assert any("still active" in p for p in check_schema(bad))
        bad2 = {"version": 1, "retired": ["E0000"], "codes": []}
        assert check_schema(bad2) == []
    # No-reuse against git history: retired E9001 was active, E0000 never was.
    with tempfile.TemporaryDirectory() as td:
        repo = Path(td)
        docs = repo / "docs" / "errors"
        docs.mkdir(parents=True)
        env = {"GIT_CONFIG_NOSYSTEM": "1", "HOME": td,
               "GIT_AUTHOR_NAME": "t", "GIT_AUTHOR_EMAIL": "t@t",
               "GIT_COMMITTER_NAME": "t", "GIT_COMMITTER_EMAIL": "t@t"}
        import os
        full = dict(os.environ)
        full.update(env)
        subprocess.run(["git", "init", "-q", str(repo)], check=True, env=full)
        reg = docs / "registry.json"
        live = {"version": 1, "retired": [],
                "codes": [{"code": "E9001", "kind": "loader", "title": "t",
                           "sdk": "K", "page": "docs/errors/E9001.md"}]}
        _write(reg, json.dumps(live))
        subprocess.run(["git", "-C", str(repo), "add", "."], check=True, env=full)
        subprocess.run(["git", "-C", str(repo), "commit", "-qm", "live"], check=True, env=full)
        global REPO
        old_repo = REPO
        try:
            REPO = repo
            assert check_no_reuse(live, repo) == [], check_no_reuse(live, repo)
            retired = {"version": 1, "retired": ["E9001"], "codes": []}
            assert check_no_reuse(retired, repo) == [], check_no_reuse(retired, repo)
            never = {"version": 1, "retired": ["E0000"], "codes": []}
            assert any("never" in p for p in check_no_reuse(never, repo)), \
                check_no_reuse(never, repo)
            # Removal without a retired entry: E9001 was active in rev1,
            # now it is neither active nor retired.
            gone = {"version": 1, "retired": [], "codes": []}
            assert any("without a retired entry" in p
                       for p in check_no_reuse(gone, repo)), \
                check_no_reuse(gone, repo)
        finally:
            REPO = old_repo
        # Retired entry deleted, then the code reused: rev2 retires E9001,
        # the working copy drops the retired entry and reactivates it.
        _write(reg, json.dumps({"version": 1, "retired": ["E9001"], "codes": []}))
        subprocess.run(["git", "-C", str(repo), "add", "."], check=True, env=full)
        subprocess.run(["git", "-C", str(repo), "commit", "-qm", "retire"], check=True, env=full)
        try:
            REPO = repo
            dropped = {"version": 1, "retired": [],
                       "codes": [{"code": "E9001", "kind": "loader", "title": "t",
                                  "sdk": "K", "page": "docs/errors/E9001.md"}]}
            ps = check_no_reuse(dropped, repo)
            assert any("retired is append-only" in p for p in ps), ps
            assert any("reuses a retired code" in p for p in ps), ps
        finally:
            REPO = old_repo
    print("check_errors self-test: ok")


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        self_test()
        return 0
    problems = run()
    for p in problems:
        print(f"check_errors FAIL: {p}")
    if problems:
        return 1
    print(f"check_errors: ok ({len(load_registry()['codes'])} codes)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
