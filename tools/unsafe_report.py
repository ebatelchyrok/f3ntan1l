#!/usr/bin/env python3
"""SAM-U: отчёт сборки по dota::unsafe — «кто, что и зачем».

Каждый вызов unsafe-слоя несёт `unsafe::why<"текст">`; текст попадает в
реестр хоста (инспектор) и сюда. Скрипт сканирует плагины и выдаёт таблицу
«файл:строка | причина», а с --check падает, если:
  * файл подключает <dota/unsafe.hpp>, но не объявляет манифест
    `DotaPluginCaps` (без объявления хост не даст вербов — плагин мёртв);
  * вызов unsafe-операции без why<"..."> (причину нельзя пропустить);
  * причина пустая или короче 8 символов («why<"x">» не объяснение);
  * unsafe.hpp подключён вне plugins/experimental, plugins/unsafe и sdk/.

Использование:
  python tools/unsafe_report.py                 # таблица в stdout
  python tools/unsafe_report.py --check         # то же + гейт (код 1 при нарушении)
  python tools/unsafe_report.py --out report.md # сохранить Markdown
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
SCAN = [REPO / "plugins"]
ALLOWED_DIRS = ("plugins/experimental/", "plugins/unsafe/")
INCLUDE = re.compile(r'#\s*include\s*[<"]dota/unsafe\.hpp[>"]')
MANIFEST = re.compile(r"\bDotaPluginCaps\b")
WHY = re.compile(r'why\s*<\s*"((?:\\.|[^"\\])*)"\s*>')
# Вызовы unsafe-операций: us::Peek<..>( / unsafe::Detour<..>::Install( и т.п.
OPS = re.compile(
    r"\b(?:unsafe|us)::(Peek|Poke|Read|Write|Follow|CallAt|VCall|VSlot|"
    r"ModuleInfo|FindPattern|ResolveRel32|Detour<[^;]*?>::Install|"
    r"VmtHook<[^;]*?>::Install)\b"
)
MIN_REASON = 8


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def scan_file(path: Path):
    raw = path.read_text(encoding="utf-8", errors="replace")
    text = strip_comments(raw)
    rel = path.relative_to(REPO).as_posix()
    uses = bool(INCLUDE.search(text))
    reasons = []
    for m in WHY.finditer(text):
        line = text.count("\n", 0, m.start()) + 1
        reasons.append((line, m.group(1)))
    # Вызов без причины: на расстоянии одного statement'а нет why<...>.
    missing = []
    for m in OPS.finditer(text):
        end = text.find(";", m.end())
        stmt = text[m.start(): end if end != -1 else m.end() + 400]
        if not WHY.search(stmt):
            missing.append(text.count("\n", 0, m.start()) + 1)
    return rel, uses, bool(MANIFEST.search(text)), reasons, missing


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--out")
    args = ap.parse_args()

    rows, errors = [], []
    for base in SCAN:
        for path in sorted(base.rglob("*")):
            if path.suffix not in (".cpp", ".hpp"):
                continue
            rel, uses, manifest, reasons, missing = scan_file(path)
            if not uses and not reasons:
                continue
            for line, text in reasons:
                rows.append((rel, line, text))
                if len(text.strip()) < MIN_REASON:
                    errors.append(f"{rel}:{line}: причина слишком короткая: '{text}'")
            if uses:
                if not manifest:
                    errors.append(f"{rel}: подключён <dota/unsafe.hpp>, но нет манифеста DotaPluginCaps")
                if not rel.startswith(ALLOWED_DIRS):
                    errors.append(f"{rel}: <dota/unsafe.hpp> вне plugins/experimental и plugins/unsafe")
            for line in missing:
                errors.append(f"{rel}:{line}: unsafe-вызов без why<\"...\">")

    lines = ["# dota::unsafe — отчёт причин", "",
             "| Файл:строка | Причина |", "|---|---|"]
    for rel, line, text in rows:
        lines.append(f"| {rel}:{line} | {text} |")
    if not rows:
        lines.append("| — | нет unsafe-вызовов |")
    report = "\n".join(lines) + "\n"
    if args.out:
        Path(args.out).write_text(report, encoding="utf-8")
    else:
        sys.stdout.write(report)
    if args.check and errors:
        sys.stderr.write("unsafe-report FAILED:\n" + "\n".join("  - " + e for e in errors) + "\n")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
