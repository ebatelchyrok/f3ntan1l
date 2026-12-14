#!/usr/bin/env python3
"""SAM-146/K12b codemod: mechanical replacement of deprecated SDK spellings.

Rename map source (no smart refactoring, no checked-in map to go stale):
  1. deprecated member aliases emitted by the generator, collected live from
     ``sdk/include/dota``: a line ``[[deprecated("Use New()")]] ... Old(``
     means ``Old`` -> ``New``;
  2. ``docs/api/renames-*.json`` (ir-diff output, SAM-142/K13) when present;
  3. explicit ``--renames file.json`` maps (``{"Old": "New"}`` or the ir-diff
     ``{"renames": [{"old":..,"new":..}]}`` shape).

Safety (plain-text, identifier-exact, namespace-aware):
  - an ``Old`` with two different ``New`` spellings across the tree (e.g.
    ``Special_Duration`` -> ``DurationValue`` in one class but
    ``SilenceDuration`` in another) is ambiguous and is never rewritten;
  - an ``Old`` that is also a live (non-deprecated) member name somewhere in
    the SDK (e.g. ``Radius``) is never rewritten;
  - matches preceded by ``::`` (``SpecialKey::BlinkRange``) are kept;
  - string/char literals, // and /* */ comments are never rewritten;
  - files under the SDK root keep their alias declarations untouched.

Usage:
  python tools/fix_api.py [--dry-run] [--sdk-root DIR] [--renames JSON] <file|dir> ...
  python tools/fix_api.py --list        # print the effective map and exit
  python tools/fix_api.py --self-test   # fixture test, touches nothing else

Exit codes mirror tools/ir_diff/ir_diff.py: 0 ok, 1 usage, 2 IO.
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
DEFAULT_SDK = REPO / "sdk" / "include" / "dota"

DEPRECATED_RE = re.compile(r'\[\[deprecated\("Use (\w+)\(\)"\)\]\]')
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")

# One lexical pass: strings, chars, comments, or plain code.
TOKEN_RE = re.compile(
    r'"(?:[^"\\\n]|\\.)*"'
    r"|'(?:[^'\\\n]|\\.)*'"
    r"|//[^\n]*"
    r"|/\*.*?\*/",
    re.S,
)


def collect_sdk_pairs(sdk_root: Path) -> tuple[dict[str, set[str]], set[str]]:
    """Return (old -> {new,...}, live member names) from the SDK tree."""
    renames: dict[str, set[str]] = {}
    live: set[str] = set()
    for path in sorted(sdk_root.rglob("*.hpp")):
        try:
            text = path.read_text(encoding="utf-8", errors="strict")
        except (OSError, UnicodeDecodeError):
            continue
        for line in text.splitlines():
            m = DEPRECATED_RE.search(line)
            if m is not None:
                new = m.group(1)
                tail = line.split(")]]", 1)[1]
                paren = tail.find("(")
                if paren < 0:
                    continue
                olds = IDENT_RE.findall(tail[:paren])
                if not olds:
                    continue
                old = olds[-1]
                if old != new:
                    renames.setdefault(old, set()).add(new)
            else:
                for m2 in re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", line):
                    live.add(m2.group(1))
    return renames, live


def load_renames_file(path: Path) -> dict[str, str]:
    data = json.loads(path.read_text(encoding="utf-8"))
    if isinstance(data, dict) and isinstance(data.get("renames"), list):
        out: dict[str, str] = {}
        for e in data["renames"]:
            if not isinstance(e, dict):
                continue
            old, new = str(e.get("old", "")), str(e.get("new", ""))
            if old.isidentifier() and new.isidentifier() and old != new:
                out[old] = new
        return out
    if isinstance(data, dict):
        return {
            str(k): str(v)
            for k, v in data.items()
            if str(k).isidentifier()
            and str(v).isidentifier()
            and str(k) != str(v)
        }
    raise ValueError("unsupported renames shape: %s" % path)


def build_map(
    sdk_root: Path, extra: list[Path]
) -> tuple[dict[str, str], dict[str, set[str]]]:
    """Effective map plus ambiguous pairs (reported, never applied)."""
    renames, live = collect_sdk_pairs(sdk_root)
    pool = list(extra)
    if not pool:
        # ir-diff rename maps (SAM-142/K13) extend the pool when present.
        pool = sorted((REPO / "docs" / "api").glob("renames-*.json"))
    for path in pool:
        try:
            extra_map = load_renames_file(path)
        except (OSError, ValueError, json.JSONDecodeError):
            continue
        for old, new in extra_map.items():
            renames.setdefault(old, set()).add(new)
    safe: dict[str, str] = {}
    ambiguous: dict[str, set[str]] = {}
    for old, news in renames.items():
        if len(news) > 1 or old in live:
            ambiguous[old] = news
        else:
            safe[old] = next(iter(news))
    return safe, ambiguous


def strip_code(text: str) -> str:
    """Text with strings/comments blanked (positions kept)."""
    return TOKEN_RE.sub(lambda m: " " * (m.end() - m.start()), text)


def rewrite_text(text: str, safe: dict[str, str]) -> tuple[str, list[str]]:
    """Apply safe pairs outside strings/comments. Returns (text, used_olds)."""
    if not safe:
        return text, []
    names = sorted(safe, key=len, reverse=True)
    pattern = re.compile(r"(?<!:)\b(" + "|".join(map(re.escape, names)) + r")\b")
    used: list[str] = []
    seen: set[str] = set()

    def sub_code(chunk: str) -> str:
        def rep(m: re.Match[str]) -> str:
            old = m.group(1)
            if old not in seen:
                seen.add(old)
                used.append(old)
            return safe[old]

        return pattern.sub(rep, chunk)

    out: list[str] = []
    pos = 0
    for m in TOKEN_RE.finditer(text):
        out.append(sub_code(text[pos : m.start()]))
        out.append(m.group(0))
        pos = m.end()
    out.append(sub_code(text[pos:]))
    return "".join(out), used


def iter_targets(args: list[str]) -> list[Path]:
    targets: list[Path] = []
    for a in args:
        p = Path(a)
        if p.is_dir():
            targets.extend(
                sorted(
                    q
                    for q in p.rglob("*")
                    if q.is_file() and q.suffix in (".cpp", ".hpp", ".h", ".ipp")
                )
            )
        elif p.is_file():
            targets.append(p)
        else:
            raise FileNotFoundError("no such file or directory: %s" % a)
    return targets


def process_file(
    path: Path, safe: dict[str, str], dry_run: bool, sdk_root: Path
) -> tuple[bool, str, str]:
    """Returns (changed, message, code-only text for warning scan)."""
    try:
        under_sdk = path.resolve().is_relative_to(sdk_root.resolve())
    except OSError:
        under_sdk = False
    try:
        raw = path.read_bytes()
    except OSError as e:
        return False, "error: %s" % e, ""
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError:
        return False, "skip (not utf-8): %s" % path, ""
    if under_sdk:
        return False, "skip (sdk header keeps its aliases): %s" % path, ""
    code_only = strip_code(text)
    new_text, used = rewrite_text(text, safe)
    if new_text == text:
        return False, "", code_only
    if dry_run:
        diff = "".join(
            difflib.unified_diff(
                text.splitlines(keepends=True),
                new_text.splitlines(keepends=True),
                str(path),
                str(path) + " (fix-api)",
            )
        )
        return True, diff, code_only
    out = new_text.replace("\n", "\r\n") if "\r\n" in text else new_text
    try:
        path.write_bytes(out.encode("utf-8"))
    except OSError as e:
        return False, "error: %s" % e, code_only
    return True, "fixed (%s): %s" % (
        ",".join("%s->%s" % (o, safe[o]) for o in used),
        path,
    ), code_only


def self_test() -> int:
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        sdk = root / "sdk"
        sdk.mkdir()
        (sdk / "a.hpp").write_text(
            "class A {\n"
            '    [[deprecated("Use DamageValue()")]] Damage Special_Damage() const noexcept { return {}; }\n'
            '    [[deprecated("Use SilenceDuration()")]] Duration Special_Duration() const noexcept { return {}; }\n'
            "    Damage DamageValue() const noexcept { return {}; }\n"
            "    Duration SilenceDuration() const noexcept { return {}; }\n"
            "    Distance Radius() const noexcept { return {}; }\n"
            "};\n",
            encoding="utf-8",
        )
        (sdk / "b.hpp").write_text(
            "class B {\n"
            '    [[deprecated("Use DurationValue()")]] Duration Special_Duration() const noexcept { return {}; }\n'
            "    Duration DurationValue() const noexcept { return {}; }\n"
            '    [[deprecated("Use RootRadius()")]] Distance Radius() const noexcept { return {}; }\n'
            "};\n",
            encoding="utf-8",
        )
        plug = root / "plug.cpp"
        plug.write_text(
            "// Special_Damage in a comment and \"Special_Damage\" in a string stay.\n"
            "void f() {\n"
            "    auto a = x.Special_Damage();\n"
            "    auto b = y.Special_Duration(); // ambiguous: skipped\n"
            "    auto c = z.Radius(); // live name elsewhere: skipped\n"
            "    auto d = w.SpecialKey::Damage; // qualified: kept\n"
            "}\n",
            encoding="utf-8",
        )
        safe, ambiguous = build_map(sdk, [])
        assert safe == {"Special_Damage": "DamageValue"}, safe
        assert set(ambiguous) == {"Special_Duration", "Radius"}, ambiguous
        changed, _, _ = process_file(plug, safe, dry_run=True, sdk_root=sdk)
        assert changed
        assert "x.Special_Damage()" in plug.read_text(encoding="utf-8")
        changed, msg, _ = process_file(plug, safe, dry_run=False, sdk_root=sdk)
        assert changed, msg
        got = plug.read_text(encoding="utf-8")
        assert "x.DamageValue()" in got, got
        assert "y.Special_Duration()" in got, got
        assert "z.Radius()" in got, got
        assert "SpecialKey::Damage" in got, got
        assert '"Special_Damage"' in got, got
    print("ok fix_api self-test")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description="mechanical deprecated-API codemod")
    ap.add_argument("paths", nargs="*", help="files or directories to rewrite")
    ap.add_argument(
        "--dry-run", action="store_true", help="print unified diff, change nothing"
    )
    ap.add_argument("--sdk-root", default=str(DEFAULT_SDK))
    ap.add_argument(
        "--renames", action="append", default=[], help="extra map JSON (repeatable)"
    )
    ap.add_argument("--list", action="store_true",
                    help="print the effective map and exit")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    sdk_root = Path(args.sdk_root)
    try:
        safe, ambiguous = build_map(
            sdk_root, [Path(p) for p in args.renames]
        )
    except (OSError, ValueError, json.JSONDecodeError) as e:
        print("fix-api: bad rename input: %s" % e, file=sys.stderr)
        return 1
    if args.list:
        for old in sorted(safe):
            print("%s -> %s" % (old, safe[old]))
        return 0
    if not args.paths:
        ap.print_usage(sys.stderr)
        return 1
    try:
        targets = iter_targets(args.paths)
    except FileNotFoundError as e:
        print("fix-api: %s" % e, file=sys.stderr)
        return 1
    failed = 0
    warned: set[str] = set()
    amb_re = (
        re.compile(r"(?<!:)\b(" + "|".join(
            sorted(map(re.escape, ambiguous), key=len, reverse=True)
        ) + r")\s*\(")
        if ambiguous
        else None
    )
    for path in targets:
        changed, msg, code_only = process_file(path, safe, args.dry_run, sdk_root)
        if msg.startswith("error:"):
            print("fix-api: %s" % msg, file=sys.stderr)
            failed += 1
            continue
        if msg:
            if args.dry_run and changed:
                sys.stdout.write(msg)
            else:
                print(msg)
        if amb_re is not None and code_only:
            for m in amb_re.finditer(code_only):
                warned.add(m.group(1))
    for old in sorted(warned):
        print(
            "fix-api: ambiguous or live name, skipped: %s (%s)"
            % (old, ", ".join(sorted(ambiguous[old])))
        )
    return 2 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
