#!/usr/bin/env python3
"""SAM-183: plugins/.migrate-pending — долг волны 3, видимый CI.

Формат: `<путь>: <причина>`; строки `#` и пустые пропускаются.
Гейт падает, когда:
  * файл не существует (протухшая запись — мигрировал, уберите строку);
  * путь дублируется или причина пуста;
  * перечисленный плагин уже использует dota::Live (похоже, мигрировал).
Успех, когда список пуст (волна 3 закрыта), — отсутствие файла тоже успех.

Использование:
  python3 tools/check_migrate_pending.py
  python3 tools/check_migrate_pending.py --self-test
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
PENDING = REPO / "plugins" / ".migrate-pending"


def parse(path: Path) -> tuple[list[tuple[str, str]], list[str]]:
    entries: list[tuple[str, str]] = []
    errors: list[str] = []
    for lineno, line in enumerate(
        path.read_text(encoding="utf-8").splitlines(), 1
    ):
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        if ":" not in s:
            errors.append(f"{lineno}: нет разделителя ':' — {s!r}")
            continue
        rel, reason = s.split(":", 1)
        entries.append((rel.strip(), reason.strip()))
    return entries, errors


def check(entries: list[tuple[str, str]]) -> list[str]:
    errors: list[str] = []
    seen: set[str] = set()
    for rel, reason in entries:
        if rel in seen:
            errors.append(f"дубликат: {rel}")
        seen.add(rel)
        if not reason:
            errors.append(f"пустая причина: {rel}")
        target = REPO / rel
        if not target.is_file():
            errors.append(f"нет файла (уберите строку): {rel}")
            continue
        try:
            body = target.read_text(encoding="utf-8", errors="replace")
        except OSError as exc:
            errors.append(f"не читается {rel}: {exc}")
            continue
        if "Live<" in body:
            errors.append(
                f"{rel} уже использует Live< — похоже, мигрировал "
                "(уберите строку)"
            )
    return errors


def run_gate() -> int:
    if not PENDING.is_file():
        print("migrate-pending: файла нет — волна 3 закрыта, ok")
        return 0
    entries, errors = parse(PENDING)
    errors.extend(check(entries))
    print(f"migrate-pending: {len(entries)} записей")
    for rel, reason in entries:
        print(f"  pending: {rel} — {reason}")
    if errors:
        for e in errors:
            print(f"migrate-pending FAIL: {e}")
        return 1
    print("migrate-pending: ok")
    return 0


def run_self_test() -> int:
    failures: list[str] = []
    (REPO / "plugins").mkdir(exist_ok=True)
    a = REPO / "plugins" / ".selftest_stale.cpp"
    b = REPO / "plugins" / ".selftest_live.cpp"
    a.write_text("fn::Option<CHero> x;\n", encoding="utf-8")
    b.write_text("dota::Live<CHero> x;\n", encoding="utf-8")
    try:
        # 1. Живой файл без Live — чисто.
        errs = check([("plugins/.selftest_stale.cpp", "wave-3 codemod")])
        if errs:
            failures.append(f"чистый pending помечен ошибкой: {errs}")
        # 2. Файл с Live — stale-запись.
        errs = check([("plugins/.selftest_live.cpp", "wave-3 codemod")])
        if not errs:
            failures.append("мигрировавший файл не помечен stale")
        # 3. Нет файла — ошибка.
        errs = check([("plugins/.selftest_missing.cpp", "wave-3")])
        if not errs:
            failures.append("пропавший файл не помечен ошибкой")
        # 4. Дубликат и пустая причина.
        errs = check(
            [
                ("plugins/.selftest_stale.cpp", "wave-3"),
                ("plugins/.selftest_stale.cpp", ""),
            ]
        )
        if len(errs) < 2:
            failures.append(f"дубликат/пустая причина не пойманы: {errs}")
    finally:
        a.unlink(missing_ok=True)
        b.unlink(missing_ok=True)
    if failures:
        for f in failures:
            print(f"migrate-pending --self-test FAIL: {f}")
        return 1
    print("ok migrate-pending --self-test")
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="SAM-183 pending-list gate")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args(argv)
    if args.self_test:
        return run_self_test()
    return run_gate()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
