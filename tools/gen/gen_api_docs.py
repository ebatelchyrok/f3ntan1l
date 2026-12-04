#!/usr/bin/env python3
"""Generate HTML API reference with Doxygen.

Writes docs/build/doxygen/pages/*.md from script.hpp and the repo map,
then runs Doxygen on sdk/include (generated headers included).

  python tools/gen/gen_api_docs.py
  python tools/gen/gen_api_docs.py --open
"""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SCRIPT_HPP = ROOT / "sdk" / "include" / "dota" / "script.hpp"
ABI_HPP = ROOT / "sdk" / "include" / "dota" / "detail" / "abi_autogen.hpp"
DOXYFILE = ROOT / "docs" / "doxygen" / "Doxyfile"
DOXYFILE_FULL = ROOT / "docs" / "doxygen" / "Doxyfile.full"
PAGES = ROOT / "docs" / "build" / "doxygen" / "pages"
HTML_INDEX = ROOT / "docs" / "build" / "doxygen" / "html" / "index.html"

HAND = (
    ("script.hpp", "вход плагина, словарь и `script::`"),
    ("entities.hpp", "юнит, способность, предмет, вердикт каста"),
    ("query.hpp", "World:: списки, туман, деревья"),
    ("play.hpp", "Fight, When, Commit, линии"),
    ("automation.hpp", "`kit::` — запросы без приказов"),
    ("combat.hpp", "Orbwalker"),
    ("prediction.hpp", "снаряды и предсказание HP"),
    ("engine_io.hpp", "ввод, камера, ConVar, Panorama, feed"),
    ("services.hpp", "Render, GridNav, Http"),
    ("menu_and_callbacks.hpp", "меню, колбэки, AutoWire"),
    ("generated/", "герои, способности, предметы, баффы, `dota::db`"),
)


def find_doxygen() -> str | None:
    exe = shutil.which("doxygen")
    if exe:
        return exe
    for candidate in (
        Path(r"C:\Program Files\doxygen\bin\doxygen.exe"),
        Path(r"C:\ProgramData\chocolatey\bin\doxygen.exe"),
    ):
        if candidate.is_file():
            return str(candidate)
    return None


def read_api_version() -> str:
    text = ABI_HPP.read_text(encoding="utf-8", errors="replace")
    m = re.search(r"kCurrentApiVersion\s*=\s*(0x[0-9A-Fa-f']+u)", text)
    return m.group(1) if m else "unknown"


def extract_script_vocabulary() -> list[str]:
    lines: list[str] = []
    in_vocab = False
    for line in SCRIPT_HPP.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("// Hand-written files."):
            break
        if in_vocab:
            if line.startswith("//   "):
                lines.append(line[4:].rstrip())
            elif line.startswith("//") and not line.startswith("//   "):
                if lines:
                    lines.append("")
                lines.append(line[3:].strip())
        if line.startswith("// Where the rest of the vocabulary lives"):
            in_vocab = True
    return lines


def extract_file_guide() -> list[str]:
    rows: list[str] = []
    capture = False
    for line in SCRIPT_HPP.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("// Hand-written files."):
            capture = True
            continue
        if capture:
            if not line.startswith("//"):
                break
            body = line[2:].strip()
            if body.startswith("detail/") or body.startswith("script.hpp"):
                rows.append(body)
    return rows


def write_pages(*, full: bool) -> None:
    PAGES.mkdir(parents=True, exist_ok=True)
    vocab = extract_script_vocabulary()
    guide = extract_file_guide()
    version = read_api_version()

    vocab_md = "\n".join(
        f"    {ln}" if ln and not ln.startswith(" ") else ln for ln in vocab
    )
    if vocab_md:
        vocab_block = f"```\n{vocab_md}\n```"
    else:
        vocab_block = "_см. `dota/script.hpp`_"

    mod_lines = ["| Файл | Зачем |", "| --- | --- |"]
    for name, why in HAND:
        link = f"`sdk/include/dota/{name}`" if not name.endswith("/") else "`sdk/include/dota/generated/`"
        mod_lines.append(f"| {link} | {why} |")
    modules_table = "\n".join(mod_lines)

    guide_list = "\n".join(f"- `{row}`" for row in guide) if guide else ""

    main = f"""# Fentanyl SDK

Версия ABI: `{version}`.

Плагины пишутся на **C++20** и собираются в COFF или DLL. Точка входа:

```cpp
#include <dota/script.hpp>
```

## Обновление после патча Dota

1. `just dump` — снять схему (админ).
2. `just update-offsets` или `just regen` — переписать `sdk/include/dota/generated/`.
3. `just test`.
4. `just docs` — обновить эту справку (быстрый профиль).
5. `just docs-full` — все `*.gen.hpp`, кроме schema/protobuf (долго).

Подробнее: `docs/obnovlenie.md` в корне репозитория.

Режим сборки: **{"полный" if full else "быстрый"}** — typed-классы способностей/предметов
{"включены" if full else "см. `domain_ids` / `game_database` / `all_heroes`; полный список — `just docs-full`"}.

## Карта репозитория

| Команда | Назначение |
| --- | --- |
| `just map` | какие файлы руками, какие из генератора |
| `just find Имя` | где объявлен символ |
| `just doctor` | python, buck2, doxygen, дамп |

## Модули SDK (кратко)

{modules_table}

## Файлы, которые правят вручную

{guide_list}

## Словарь из `script.hpp`

Скопировано из заголовка при каждой сборке документации:

{vocab_block}

## Сгенерированные типы

В справочнике есть классы из `dota::abilities`, `dota::items`, `dota::buffs`,
`dota::heroes`, enum `AbilityId` / `ItemId` / `HeroId`, база `dota::db`.

Файлы в `generated/` **не редактируют** — только `just regen`.

## Поиск в HTML

- **Classes** — `CHero`, `CAbility`, `LinaLagunaBlade`, …
- **Namespaces** — `dota::World`, `dota::play`, `dota::kit`, `dota::script`
- **Files** — исходный заголовок
- Поиск вверху страницы (Doxygen search)
"""
    (PAGES / "main.md").write_text(main, encoding="utf-8")

    modules = f"""# Модули и заголовки

{modules_table}

## Генераторы

| Скрипт | Выход |
| --- | --- |
| `tools/gen/import_schema.py` | `third_party/internal-sdk`, паттерны |
| `tools/codegen-rs` (+ `tools/codegen-cue`) | `sdk/include/dota/generated/*.gen.hpp` |
| `tools/gen/generate_omni_types.py` | `omni_enums.hpp` |
"""
    (PAGES / "modules.md").write_text(modules, encoding="utf-8")


def run_doxygen(doxygen: str, doxyfile: Path) -> int:
    if not doxyfile.is_file():
        print(f"нет {doxyfile}", file=sys.stderr)
        return 2
    print(f"Запуск Doxygen ({doxygen}) … {doxyfile.name}", flush=True)
    proc = subprocess.run(
        [doxygen, str(doxyfile)],
        cwd=ROOT,
    )
    if proc.returncode != 0:
        return proc.returncode
    if not HTML_INDEX.is_file():
        print(f"ожидали {HTML_INDEX}", file=sys.stderr)
        return 3
    print(f"OK: {HTML_INDEX}")
    return 0


def open_browser(path: Path) -> None:
    try:
        import webbrowser

        webbrowser.open(path.as_uri())
    except OSError:
        pass


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Собрать HTML-документацию SDK")
    parser.add_argument("--open", action="store_true", help="открыть index.html")
    parser.add_argument(
        "--full",
        action="store_true",
        help="все generated *.gen.hpp (кроме schema/protobuf)",
    )
    args = parser.parse_args(argv[1:])

    doxygen = find_doxygen()
    if not doxygen:
        print(
            "doxygen не найден. Установи: choco install doxygen.graphviz "
            "или добавь doxygen в PATH.",
            file=sys.stderr,
        )
        return 1

    doxyfile = DOXYFILE_FULL if args.full else DOXYFILE
    write_pages(full=args.full)
    rc = run_doxygen(doxygen, doxyfile)
    if rc == 0 and args.open:
        open_browser(HTML_INDEX)
    return rc


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))