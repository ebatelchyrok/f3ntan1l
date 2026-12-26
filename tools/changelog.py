#!/usr/bin/env python3
"""SAM-176 (plan_v3 V-09/V-11): changelog from commits + API diff.

Generates the release notes from what actually changed instead of memory:

  commits  `git log <base>..HEAD` subjects (base = merge-base with
           origin/master etc., same refs as check_abi_groups.py);
  api diff added/removed/signature-changed verbs of DOTA_SDK_API_TABLE in
           sdk/include/dota/detail/bridge_def.hpp, base vs HEAD;
  removed  the removed-verb list ships in every release (V-18), `none`
           when empty.

Breaking gate (V-09): a removed or signature-changed verb without a codemod
fails `--check`. A codemod is a `docs/api/renames-*.json` entry (the
gameir-changes output fix-api consumes) or a `[[deprecated("Use X")]]`
alias kept in the tree. Warning-first like the other V3 gates: `--check`
warns, `--check --enforce` (owner flip) fails. `--self-test` proves the
negatives: an uncovered breaking verb fails with a message naming the
verb and the codemod file to add.

Published copy gate (SAM-222, plan_v3 V-11): the generated
`docs/api/CHANGES.md` must be committed next to the docs and equal the
generator output modulo the `# Changelog (DATE)` line (the date would
otherwise flake the gate daily). `--check` fails hard on a stale or
missing copy; regenerate with `--out build/CHANGES.md --docs-out
docs/api/CHANGES.md` and commit. No readable base (shallow clone without
origin/dev) fails closed: freshness is unverifiable without a base (CI
guarantees fetch-depth 0, locally you need the full clone).
Carrier commits touching only the published copy are excluded from the
commit list: they carry no changelog signal, and listing them would make
regenerate→commit→check unsatisfiable (fresh output would always name
its own carrier commit).

Usage:
  python tools/changelog.py [--out build/CHANGES.md]
  python tools/changelog.py --check [--enforce]
  python tools/changelog.py --self-test
"""
from __future__ import annotations

import argparse
import datetime
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BRIDGE = REPO / "sdk" / "include" / "dota" / "detail" / "bridge_def.hpp"
API_DIR = REPO / "docs" / "api"
# PR живут против dev: dev-ветки идут первыми, иначе базой для PR в dev
# становится древний merge-base с master и diff пухнет чужими коммитами.
BASE_REFS = ("origin/dev", "origin/master", "dev", "master")

# Любой [[deprecated(...)]]-алиас (сообщение любое: английское, русское,
# qualified `Camps::AllInto(out)`, с переносом строк): покрытием считается
# declared-имя функции сразу за атрибутом, а не слова из текста сообщения.
ATTR_RE = re.compile(r"\[\[deprecated\(.*?\)\]\]", re.DOTALL)
# Хвост за `]]` (матчится с позиции конца атрибута): возвращаемый
# тип/декораторы без скобок/`;`/`=`, затем имя + `(`. `[^();=]` отсекает
# using-алиасы (`using X [[deprecated]] = ...;`): там до ближайшей скобки
# стоят `=`/`;`, совпадения нет.
DECL_RE = re.compile(r"\s*([^();=]*?)\b([A-Za-z_][A-Za-z0-9_]*)\s*\(",
                     re.DOTALL)


def table_region(text: str) -> str:
    start = text.find("#define DOTA_SDK_API_TABLE")
    end = text.find("#define DOTA_ABI_GROUPS")
    return text[start:end] if 0 <= start < end else text


def split_top_commas(body: str) -> list[str]:
    """Split an X(...) body on top-level commas (args keep their parens)."""
    parts, depth, cur = [], 0, ""
    for ch in body:
        if ch in "(<":
            depth += 1
        elif ch in ")>":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    return parts


def parse_verbs(text: str) -> dict[str, str]:
    """verb name -> normalized signature for the table region."""
    region = table_region(text)
    verbs = {}
    for m in re.finditer(r"(?<![A-Za-z_0-9])X\(", region):
        depth, i = 1, m.end()
        while i < len(region) and depth:
            if region[i] == "(":
                depth += 1
            elif region[i] == ")":
                depth -= 1
            i += 1
        parts = split_top_commas(region[m.end():i - 1])
        if len(parts) < 3:
            continue
        name = parts[1].strip()
        if not re.fullmatch(r"[A-Za-z_]\w*", name):
            continue
        sig = re.sub(r"\s+", " ", " ".join(p.strip() for p in parts)).strip()
        verbs[name] = sig
    return verbs


def git(args: list[str]) -> str | None:
    try:
        r = subprocess.run(["git", *args], cwd=REPO, capture_output=True,
                           timeout=60, text=True)
    except (OSError, subprocess.SubprocessError):
        return None
    return r.stdout if r.returncode == 0 else None


def pick_base(run) -> str | None:
    """First resolving ref wins (one bad ref must not hide the rest)."""
    for ref in BASE_REFS:
        out = run(["merge-base", "HEAD", ref])
        if out and out.strip():
            return out.strip().splitlines()[0]
    return None


def base_rev() -> str | None:
    return pick_base(git)


def base_bridge_text(rev: str) -> str | None:
    out = git(["show", f"{rev}:{BRIDGE.relative_to(REPO).as_posix()}"])
    return out


def deprecated_old_names(text: str) -> set[str]:
    """Declared names of functions kept as deprecated aliases.

    One name per [[deprecated(...)]] attribute: the declarator right after
    `]]` (single- or multi-line, any message). Return types, message words
    and using-aliases (`using X [[deprecated]] = ...;`) never match.
    """
    olds: set[str] = set()
    for attr in ATTR_RE.finditer(text):
        m = DECL_RE.match(text, attr.end())
        if m:
            olds.add(m.group(2))
    return olds


def renames_olds() -> tuple[dict[str, str], list[str]]:
    """Old name -> covering codemod source: renames JSONs + deprecated aliases.

    The dict value is the renames file name, or "deprecated alias in tree".
    A renames entry wins over an alias when both cover the same old name.
    """
    olds: dict[str, str] = {}
    sources: list[str] = []
    for path in sorted(API_DIR.glob("renames-*.json")):
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if isinstance(data, dict) and isinstance(data.get("renames"), list):
            items = data["renames"]
        elif isinstance(data, dict):
            items = [{"old": k, "new": v} for k, v in data.items()]
        else:
            continue
        for item in items:
            if isinstance(item, dict) and item.get("old"):
                olds.setdefault(str(item["old"]).split("::")[-1],
                                path.name)
        sources.append(path.name)
    for path in sorted((REPO / "sdk" / "include" / "dota").rglob("*.hpp")):
        try:
            text = path.read_text(encoding="utf-8", errors="strict")
        except (OSError, UnicodeDecodeError):
            continue
        for name in deprecated_old_names(text):
            olds.setdefault(name, "deprecated alias in tree")
    return olds, sources


def diff_verbs(old: dict[str, str],
               new: dict[str, str]) -> tuple[list[str], list[str], list[str]]:
    added = sorted(n for n in new if n not in old)
    removed = sorted(n for n in old if n not in new)
    changed = sorted(n for n in new if n in old and old[n] != new[n])
    return added, removed, changed


def render(base: str | None, commits: list[str], added: list[str],
           removed: list[str], changed: list[str],
           codemod: dict[str, str]) -> str:
    today = datetime.date.today().isoformat()
    out = [f"# Changelog ({today})",
           "",
           f"Base: `{base}`." if base else "Base: unreadable (no base "
           "revision); API diff skipped.",
           ""]
    out += ["## Breaking", ""]
    breaking = removed + changed
    if not breaking:
        out += ["none", ""]
    for name in breaking:
        link = codemod.get(name)
        if link:
            out.append(f"- {name} -> codemod `{link}`")
        else:
            out.append(f"- {name} -> NO CODOMOD (release blocked: add "
                       f"`docs/api/renames-<build>.json` via "
                       f"`just gameir-changes` or a deprecated alias)")
    out += ["", "## Added", ""]
    out += [f"- {n}" for n in added] or ["none"]
    out += ["", "## Removed", ""]
    out += [f"- {n}" for n in removed] or ["none"]
    out += ["", "## Commits", ""]
    out += [f"- {c}" for c in commits] or ["none"]
    out += [""]
    return "\n".join(out)


# Сгенерированная копия — артефакт, а не изменение: коммит, трогающий только
# её, changelog-сигнала не несёт.
COPY_PATHS = ("docs/api/CHANGES.md",)

# Тестовый мерж GitHub (`refs/pull/*/merge`, предмет вида
# `Merge <sha> into <sha>`): существует только в CI-обвязке, в ветке его
# быть не может, поэтому его строка в списке коммитов делает
# regenerate→merge→check невыполнимым — свежая копия на мерже всегда stale.
# Человеческие мержи (`Merge pull request #…`, `Merge branch …`) не подходят
# под шаблон и остаются в журнале.
EPHEMERAL_MERGE_RE = re.compile(r"^Merge [0-9a-f]{7,40} into [0-9a-f]{7,40}$")


def commit_lines(out: str) -> list[str]:
    """Entries of `git log --format=COMMIT:… --name-only` minus copy carriers.

    A non-merge entry whose file list is non-empty and lies entirely in
    COPY_PATHS only republishes the copy, so it is dropped: otherwise
    regenerate→commit→check could never go green, because fresh output
    always names its own carrier commit. Merges (several parents) and
    entries with no file list (empty commits, merges without -m) are kept:
    exclusion applies only where the log proves the carrier is copy-only.
    The single exception is an ephemeral GitHub test-merge (`Merge <sha>
    into <sha>`): it never lands in the branch, so listing it would make
    regenerate→merge→check unsatisfiable on every PR.
    """
    commits: list[str] = []
    cur: str | None = None
    cur_subj = ""
    cur_merge = False
    cur_files: list[str] = []
    def flush() -> None:
        if cur is None:
            return
        if cur_merge and EPHEMERAL_MERGE_RE.fullmatch(cur_subj):
            return
        if cur_merge or not cur_files or any(
                f not in COPY_PATHS for f in cur_files):
            commits.append(cur)
    for line in out.splitlines():
        if line.startswith("COMMIT:"):
            flush()
            parts = line[len("COMMIT:"):].split("\x00")
            head = parts[0] if len(parts) > 0 else ""
            date = parts[1] if len(parts) > 1 else ""
            subj = parts[2] if len(parts) > 2 else ""
            parents = parts[3].split() if len(parts) > 3 else []
            cur = f"{head} {date} {subj}".rstrip()
            cur_subj = subj
            cur_merge = len(parents) > 1
            cur_files = []
        elif line.strip():
            cur_files.append(line.strip())
    flush()
    return commits


def collect() -> tuple[str | None, list[str], dict[str, str], dict[str, str]]:
    """(base, commits, current verbs, base verbs)."""
    rev = base_rev()
    if rev is None:
        return None, [], parse_verbs(BRIDGE.read_text(encoding="utf-8")), {}
    # Фиксированный abbrev: длина `%h` по умолчанию зависит от клона
    # (число объектов/паков: свежий клон CI даёт 8 символов, инкрементальный
    # 9), и копия, сгенерированная в одном окружении, всегда stale в другом.
    # 12 — как `rev[:12]` в gen_api_verbs.py / api_diff.py.
    commits_out = git(["log", f"{rev}..HEAD",
                       "--format=COMMIT:%h%x00%ad%x00%s%x00%p",
                       "--date=short", "--name-only",
                       "--abbrev=12"]) or ""
    # Без обрезки: тихий [:200] прятал историю при неверной базе.
    # Носители копии (только docs/api/CHANGES.md) отфильтровываются в
    # commit_lines, иначе check после коммита копии всегда stale.
    commits = commit_lines(commits_out)
    base_text = base_bridge_text(rev)
    if base_text is None:
        return rev, commits, parse_verbs(BRIDGE.read_text(encoding="utf-8")), {}
    return (rev, commits, parse_verbs(BRIDGE.read_text(encoding="utf-8")),
            parse_verbs(base_text))


def find_missing(new: dict[str, str], old: dict[str, str],
                 olds: dict[str, str]) -> list[str]:
    """Ломающие глаголы без кодмода: removed + signature-changed вне покрытия."""
    _added, removed, changed = diff_verbs(old, new)
    return [n for n in removed + changed if n not in olds]


def check_breaking(enforce: bool) -> int:
    _rev, _commits, new, old = collect()
    if not old:
        print("changelog --check: no base revision readable, diff skipped")
        return 0
    _added, removed, changed = diff_verbs(old, new)
    olds, _sources = renames_olds()
    missing = find_missing(new, old, olds)
    if not missing:
        print(f"changelog --check OK ({len(removed)} removed, "
              f"{len(changed)} changed, all covered by a codemod)")
        return 0
    mark = "error" if enforce else "warning"
    for n in missing:
        print(f"::{mark}::breaking verb `{n}` has no codemod (add "
              f"docs/api/renames-<build>.json covering `{n}` or a "
              f"deprecated alias, then rerun)")
    print(f"changelog --check {'FAILED' if enforce else 'warnings'}: "
          f"{len(missing)} breaking verb(s) without codemod")
    return 1 if enforce else 0


_DATE_LINE_RE = re.compile(r"^# Changelog \(\d{4}-\d{2}-\d{2}\)$", re.M)


def docs_header(shown: str) -> str:
    return ("<!-- Generated by `python tools/changelog.py --docs-out "
            + shown + "`; do not edit. -->\n")


def _expected_docs_copy() -> str | None:
    """Regenerated `docs/api/CHANGES.md` text, None when base unreadable."""
    rev, commits, new, old = collect()
    if rev is None:
        return None
    added, removed, changed = diff_verbs(old, new) if old else ([], [], [])
    olds, _sources = renames_olds()
    codemod = {n: olds[n] for n in removed + changed if n in olds}
    return docs_header("docs/api/CHANGES.md") + render(
        rev, commits, added, removed, changed, codemod)


def check_docs_fresh() -> int:
    """Committed docs copy matches the generator modulo the date line."""
    want = _expected_docs_copy()
    if want is None:
        # Fail closed: свежесть нельзя подтвердить без базы (в CI базу
        # гарантирует fetch-depth: 0, локально нужен полный клон).
        print("changelog --check FAILED: no base revision readable, "
              "docs-copy freshness unverifiable")
        return 1
    path = API_DIR / "CHANGES.md"
    fix = ("run python tools/changelog.py --out build/CHANGES.md "
           "--docs-out docs/api/CHANGES.md and commit the copy (V-11)")
    try:
        have = path.read_text(encoding="utf-8")
    except OSError:
        print(f"changelog --check FAILED: {path} missing, " + fix)
        return 1
    if _DATE_LINE_RE.sub("# Changelog (<date>)", have) != \
            _DATE_LINE_RE.sub("# Changelog (<date>)", want):
        print(f"changelog --check FAILED: {path} stale, " + fix)
        return 1
    print(f"changelog docs copy fresh ({path})")
    return 0


def generate(out: Path, docs_out: Path | None = None) -> int:
    rev, commits, new, old = collect()
    added, removed, changed = diff_verbs(old, new) if old else ([], [], [])
    olds, _sources = renames_olds()
    # Каждый глагол ссылается на свой источник покрытия (renames-файл или
    # алиас), а не на первый файл по алфавиту.
    codemod = {n: olds[n] for n in removed + changed if n in olds}
    body = render(rev, commits, added, removed, changed, codemod)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(body, encoding="utf-8")
    print(f"changelog OK ({len(added)} added, {len(removed)} removed, "
          f"{len(changed)} changed) -> {out}")
    # SAM-222 (план v3 V-11/B7-3): журнал версий публикуется вместе с
    # документацией; сгенерированная копия живёт в docs/api/CHANGES.md.
    if docs_out is not None:
        docs_out.parent.mkdir(parents=True, exist_ok=True)
        try:
            shown = str(docs_out.relative_to(REPO))
        except ValueError:
            shown = str(docs_out)
        docs_out.write_text(docs_header(shown) + body, encoding="utf-8")
        print(f"changelog docs copy -> {docs_out}")
    return 0


def self_test() -> int:
    failures = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        failures += not cond

    old = ("#define DOTA_SDK_API_TABLE(X) \\\n"
           "  X(void, Heroes_Keep, ()) \\\n"
           "  X(void, Heroes_Gone, (int x)) \\\n"
           "  X(void, Heroes_Sig, (int x)) \\\n"
           "#define DOTA_ABI_GROUPS(G)\n")
    new = ("#define DOTA_SDK_API_TABLE(X) \\\n"
           "  X(void, Heroes_Keep, ()) \\\n"
           "  X(void *, Heroes_Fresh, ()) \\\n"
           "  X(void, Heroes_Sig, (float x)) \\\n"
           "#define DOTA_ABI_GROUPS(G)\n")
    added, removed, changed = diff_verbs(parse_verbs(old), parse_verbs(new))
    check(added == ["Heroes_Fresh"], "diff-added", str(added))
    check(removed == ["Heroes_Gone"], "diff-removed", str(removed))
    check(changed == ["Heroes_Sig"], "diff-changed", str(changed))

    calls = []
    fake = lambda args: calls.append(args) or (None if args[-1] == "origin/dev" else "abc123\n")
    check(pick_base(fake) == "abc123", "pick-base-skips-missing-ref", str(calls))
    check(pick_base(lambda args: None) is None, "pick-base-none")
    # Длина `%h` обязана быть зафиксирована: auto-abbrev зависит от клона
    # (свежий клон CI vs инкрементальный), иначе гейт stale неустраним.
    seen: list[list[str]] = []
    def spy(args: list[str]):
        seen.append(args)
        return "abc123\n" if args[:1] == ["merge-base"] else ""
    real_git = git
    globals()["git"] = spy
    try:
        collect()
    finally:
        globals()["git"] = real_git
    check(any("--abbrev=12" in args for args in seen),
          "log-abbrev-pinned", str(seen))

    # Рукописный многострочный алиас вида из query.hpp/services.hpp:
    # сообщение с `::` и аргументами, декларация на следующих строках.
    handwritten = ('[[deprecated("Use Camps::AllInto(out) or Camps::AllStream(): "\n'
                   '             "shared static buffer")]]\n'
                   'inline std::span<const CCampBox>\n'
                   'AllInto(std::span<CCampBox> out) noexcept {\n'
                   '}\n')
    check(deprecated_old_names(handwritten) == {"AllInto"},
          "alias-multiline-qualified", handwritten)
    # Однострочный сгенерированный Special_*: покрыт declared-имя, а не типы.
    generated = ('    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return {}; }\n')
    check(deprecated_old_names(generated) == {"Special_Damage"},
          "alias-generated-name-only", generated)
    check("Damage" not in deprecated_old_names(generated)
          and "Duration" not in deprecated_old_names(generated),
          "alias-no-return-type-coverage", generated)
    # using-алиас (`using X [[deprecated]] = ...;`): скобок-декларации нет,
    # ни `deprecated`, ни имена из правой части покрытием не становятся.
    using_alias = ('using EntityHurtView [[deprecated("Use dota::events::EntityHurt")]] =\n'
                   '    payload::EntityHurt::View;\n')
    check(deprecated_old_names(using_alias) == set(),
          "alias-using-skipped", using_alias)
    # Не-UTF8 заголовок пропускается, а не роняет гейт.
    with tempfile.TemporaryDirectory() as tmp2:
        bad = Path(tmp2) / "bad.hpp"
        bad.write_bytes(b"\xff\xfe[[deprecated(\"Use X()\")]] void X();\n")
        try:
            text = bad.read_text(encoding="utf-8", errors="strict")
            names = deprecated_old_names(text)
        except (OSError, UnicodeDecodeError):
            names = set()
        check(names == set(), "alias-non-utf8-skipped", str(names))

    with tempfile.TemporaryDirectory() as tmp:
        ren = Path(tmp) / "renames-7004.json"
        ren.write_text(json.dumps({"renames": [{"old": "Heroes_Gone",
                                                "new": "Heroes_Fresh"}]}))
        ren2 = Path(tmp) / "renames-7005.json"
        ren2.write_text(json.dumps({"Heroes_Sig": "Heroes_Sig2"}))
        global API_DIR
        real = API_DIR
        API_DIR = Path(tmp)
        try:
            olds, _ = renames_olds()
        finally:
            API_DIR = real
        check(olds.get("Heroes_Gone") == "renames-7004.json",
              "codemod-json-covers", str(sorted(olds)))
        # Каждый глагол ссылается на свой файл, а не на первый по алфавиту.
        check(olds.get("Heroes_Sig") == "renames-7005.json",
              "codemod-own-source", str(sorted(olds)))
        check(find_missing(parse_verbs(new), parse_verbs(old), {})
              == ["Heroes_Gone", "Heroes_Sig"],
              "uncovered-named", "removed+changed without coverage are flagged")
        check(find_missing(parse_verbs(new), parse_verbs(old), olds) == [],
              "all-covered")
        # Носитель копии (только docs/api/CHANGES.md) исключается, обычное
        # изменение и мерж — нет: иначе regenerate→commit→check невыполним.
        # Эфемерный тестовый мерж GitHub (`Merge <sha> into <sha>`) тоже
        # исключается — его нет в ветке; настоящий PR-мерж остаётся.
        log = ("COMMIT:aaa1111\x002026-12-23\x00real work\x00\n"
               "sdk/include/dota/x.hpp\n"
               "COMMIT:bbb2222\x002026-12-23\x00regen copy\x00\n"
               "docs/api/CHANGES.md\n"
               "COMMIT:ccc3333\x002026-12-23\x00merge dev\x00p1 p2\n"
               "COMMIT:ddd4444\x002026-12-23\x00mixed\x00\n"
               "docs/api/CHANGES.md\n"
               "sdk/include/dota/y.hpp\n"
               "COMMIT:eee5555\x002026-12-23\x00Merge 8a1ebefdbd5efa03acddd0bbcbe7c7ebec69558f into fee74f2313e5238f13a24c2f1399714c215c1422\x00p1 p2\n"
               "COMMIT:fff6666\x002026-12-23\x00Merge pull request #205 from agent/SAM-222\x00p1 p2\n")
        check(commit_lines(log) == ["aaa1111 2026-12-23 real work",
                                    "ccc3333 2026-12-23 merge dev",
                                    "ddd4444 2026-12-23 mixed",
                                    "fff6666 2026-12-23 Merge pull request #205 from agent/SAM-222"],
              "log-carrier-excluded", str(commit_lines(log)))
        text = render("abc123", ["deadbee 2026-12-15 demo"], added,
                      removed, changed, {"Heroes_Gone": ren.name,
                                         "Heroes_Sig": ren2.name})
        check("NO CODOMOD" not in text, "render-no-gap", text)
        check("## Removed" in text and "Heroes_Gone" in text, "render-removed", text)
        check("codemod `renames-7004.json`" in text, "render-links-codemod", text)
        check("codemod `renames-7005.json`" in text, "render-links-own-source", text)

    # Опубликованная копия: свежая проходит, протухшая/отсутствующая роняют
    # гейт, другая дата — нет; без базы гейт тоже роняет (fail closed:
    # свежесть неподтверждаема, в CI базу даёт fetch-depth: 0).
    with tempfile.TemporaryDirectory() as tmp3:
        d3 = Path(tmp3)
        real_api2, real_collect2 = API_DIR, collect
        globals()["collect"] = lambda: (
            "abc123", ["deadbee 2026-12-15 demo"],
            parse_verbs(new), parse_verbs(old))
        globals()["API_DIR"] = d3
        try:
            want = _expected_docs_copy()
            check(want is not None and "Base: `abc123`" in want,
                  "docs-fresh-expected-builds")
            (d3 / "CHANGES.md").write_text(want)
            check(check_docs_fresh() == 0, "docs-fresh-ok")
            (d3 / "CHANGES.md").write_text(
                _DATE_LINE_RE.sub("# Changelog (2000-01-01)", want))
            check(check_docs_fresh() == 0, "docs-fresh-other-date-ok")
            (d3 / "CHANGES.md").write_text(want + "\nstale tail\n")
            check(check_docs_fresh() == 1, "docs-fresh-stale-fails")
            (d3 / "CHANGES.md").unlink()
            check(check_docs_fresh() == 1, "docs-fresh-missing-fails")
        finally:
            globals()["API_DIR"] = real_api2
            globals()["collect"] = real_collect2
    real_collect = collect
    globals()["collect"] = lambda: (None, [], {}, {})
    try:
        check(_expected_docs_copy() is None, "docs-fresh-no-base-none")
        check(check_docs_fresh() == 1, "docs-fresh-no-base-fails-closed")
    finally:
        globals()["collect"] = real_collect

    # Живое дерево: известные рукописные алиасы находятся, служебные слова —
    # нет (регресс на ложное покрытие типами и using-алиасами).
    live_olds: dict[str, str] = {}
    for path in sorted((REPO / "sdk" / "include" / "dota").rglob("*.hpp")):
        try:
            live_text = path.read_text(encoding="utf-8", errors="strict")
        except (OSError, UnicodeDecodeError):
            continue
        for name in deprecated_old_names(live_text):
            live_olds.setdefault(name, path.name)
    for known in ("All", "GetAll", "BestCircleAoE", "Special_Damage",
                  "InRadius", "Waves", "FetchNpcHandles"):
        check(known in live_olds, "live-alias-found", known)
    for junk in ("Damage", "Duration", "float", "deprecated", "span",
                 "std", "inline"):
        check(junk not in live_olds, "live-no-false-coverage", junk)

    print("ok changelog self-test" if failures == 0
          else f"changelog self-test FAILED: {failures} case(s)")
    return 1 if failures else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="changelog + breaking gate")
    ap.add_argument("--out", default="build/CHANGES.md")
    ap.add_argument("--docs-out", default=None,
                    help="publish a generated copy next to the docs")
    ap.add_argument("--check", action="store_true",
                    help="breaking-without-codemod gate (warns by default)")
    ap.add_argument("--enforce", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    if args.check:
        rc = check_breaking(args.enforce)
        return 1 if (rc or check_docs_fresh()) else 0
    docs_out = REPO / args.docs_out if args.docs_out else None
    return generate(REPO / args.out, docs_out)


if __name__ == "__main__":
    sys.exit(main())
