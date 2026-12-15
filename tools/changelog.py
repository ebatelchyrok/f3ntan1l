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
BASE_REFS = ("origin/master", "origin/dev", "master", "dev")

DEPRECATED_RE = re.compile(r'\[\[deprecated\("Use (\w+)\(\)"\)\]\]')
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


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


def renames_olds() -> tuple[set[str], list[str]]:
    """Old names covered by a codemod: renames JSONs + deprecated aliases."""
    olds: set[str] = set()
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
                olds.add(str(item["old"]).split("::")[-1])
        sources.append(path.name)
    for path in sorted((REPO / "sdk" / "include" / "dota").rglob("*.hpp")):
        try:
            text = path.read_text(encoding="utf-8", errors="strict")
        except OSError:
            continue
        for line in text.splitlines():
            if DEPRECATED_RE.search(line):
                tail = line.split(")]]", 1)[1]
                paren = tail.find("(")
                if paren >= 0:
                    olds.update(IDENT_RE.findall(tail[:paren]))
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


def collect() -> tuple[str | None, list[str], dict[str, str], dict[str, str]]:
    """(base, commits, current verbs, base verbs)."""
    rev = base_rev()
    if rev is None:
        return None, [], parse_verbs(BRIDGE.read_text(encoding="utf-8")), {}
    commits_out = git(["log", f"{rev}..HEAD", "--format=%h %ad %s",
                       "--date=short"]) or ""
    commits = [c for c in commits_out.splitlines() if c.strip()][:200]
    base_text = base_bridge_text(rev)
    if base_text is None:
        return rev, commits, parse_verbs(BRIDGE.read_text(encoding="utf-8")), {}
    return (rev, commits, parse_verbs(BRIDGE.read_text(encoding="utf-8")),
            parse_verbs(base_text))


def check_breaking(enforce: bool) -> int:
    _rev, _commits, new, old = collect()
    if not old:
        print("changelog --check: no base revision readable, diff skipped")
        return 0
    _added, removed, changed = diff_verbs(old, new)
    olds, _sources = renames_olds()
    missing = [n for n in removed + changed if n not in olds]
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


def generate(out: Path) -> int:
    rev, commits, new, old = collect()
    added, removed, changed = diff_verbs(old, new) if old else ([], [], [])
    olds, sources = renames_olds()
    codemod = {n: (sources[0] if sources else "deprecated alias in tree")
               for n in removed + changed if n in olds}
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(render(rev, commits, added, removed, changed, codemod),
                   encoding="utf-8")
    print(f"changelog OK ({len(added)} added, {len(removed)} removed, "
          f"{len(changed)} changed) -> {out}")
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
    fake = lambda args: calls.append(args) or (None if args[-1] == "origin/master" else "abc123\n")
    check(pick_base(fake) == "abc123", "pick-base-skips-missing-ref", str(calls))
    check(pick_base(lambda args: None) is None, "pick-base-none")

    with tempfile.TemporaryDirectory() as tmp:
        ren = Path(tmp) / "renames-7004.json"
        ren.write_text(json.dumps({"renames": [{"old": "Heroes_Gone",
                                                "new": "Heroes_Fresh"}]}))
        global API_DIR
        real = API_DIR
        API_DIR = Path(tmp)
        try:
            olds, _ = renames_olds()
        finally:
            API_DIR = real
        check("Heroes_Gone" in olds, "codemod-json-covers", str(sorted(olds)))
        missing = [n for n in removed + changed if n not in olds]
        check(missing == ["Heroes_Sig"], "uncovered-named", str(missing))
        text = render("abc123", ["deadbee 2026-12-15 demo"], added,
                      removed, changed, {"Heroes_Gone": ren.name})
        check("NO CODOMOD" in text and "Heroes_Sig" in text, "render-flags-gap", text)
        check("## Removed" in text and "Heroes_Gone" in text, "render-removed", text)
        check("codemod `renames-7004.json`" in text, "render-links-codemod", text)

    print("ok changelog self-test" if failures == 0
          else f"changelog self-test FAILED: {failures} case(s)")
    return 1 if failures else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="changelog + breaking gate")
    ap.add_argument("--out", default="build/CHANGES.md")
    ap.add_argument("--check", action="store_true",
                    help="breaking-without-codemod gate (warns by default)")
    ap.add_argument("--enforce", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    if args.check:
        return check_breaking(args.enforce)
    return generate(REPO / args.out)


if __name__ == "__main__":
    sys.exit(main())
