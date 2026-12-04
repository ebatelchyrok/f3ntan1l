#!/usr/bin/env python3
"""Карта репозитория для человека.

  python tools/lib/map_sdk.py            что править руками, что переписывает генератор
  python tools/lib/map_sdk.py find Имя   где встречается символ

Сгенерированные заголовки в выдаче find помечены, их не редактируют.
"""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = ROOT / "sdk" / "include" / "dota"
GENERATED = INCLUDE / "generated"

# Файл, который человек открывает, и одна строка зачем.
HAND = (
    ("script.hpp", "вход плагина: список методов и script::"),
    ("entities.hpp", "юнит, способность, предмет, вердикт каста"),
    ("core_entities.hpp", "тонкие обёртки сгенерированных способностей"),
    ("query.hpp", "World:: списки, туман, деревья, башни"),
    ("play.hpp", "бой: Fight, When, Commit, линии"),
    ("automation.hpp", "kit:: запросы, приказов не шлёт"),
    ("combat.hpp", "Orbwalker"),
    ("prediction.hpp", "снаряды и предсказание здоровья"),
    ("engine_io.hpp", "ввод, камера, ConVar"),
    ("services.hpp", "Render, GridNav, Http, Log"),
    ("menu_and_callbacks.hpp", "меню и какие On* хост реально вызывает"),
    ("umbrella_parity.hpp", "миникарта, частицы, локализатор"),
    ("world_objects.hpp", "деревья, руны, варды, предметы на земле"),
    ("awareness.hpp", "последняя видимость и кулдауны в тумане"),
    ("nav_anim.hpp", "блокеры пути и опасные полигоны"),
    ("player_economy.hpp", "золото, лавка, глиф"),
    ("types.hpp", "единицы, enum, ConVarId"),
    ("detail/bridge_def.hpp", "таблица ABI: новая функция = хост + версия"),
)

GENERATORS = (
    ("tools/gen/import_schema.py", "third_party/internal-sdk, _patterns.hpp, _globals.hpp"),
    ("tools/gen/gen_domain_sdk.py", "sdk/include/dota/generated/*.gen.hpp"),
    ("tools/gen/generate_omni_types.py", "sdk/include/dota/generated/omni_enums.hpp"),
    ("tools/lib/fetch_dota2dumped.py", "субмодуль dota2dumped-main с GitHub"),
)

# То, чего нет на двери скрипта. Не список чужого API, а наш долг.
THIN = (
    "Дерево Panorama — индекс известных панелей HUD плюс текст, который записал скрипт. Живой обход всего UI движка сюда не подключён.",
    "Чат в ленте — строки, которые отправил скрипт или хост. Чужой сетевой чат сам не появляется.",
    "Humanizer, подмена NetChannel, GC и запись UserCmd в этот SDK не переносятся.",
)


def _first_comment(path: Path) -> str:
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    bits: list[str] = []
    for line in lines[:12]:
        stripped = line.strip()
        if stripped in {"#pragma once", ""}:
            continue
        if stripped.startswith("//"):
            text = stripped[2:].strip()
            if text:
                bits.append(text)
            if len(bits) == 1:
                break
        elif bits:
            break
        else:
            break
    return bits[0] if bits else ""


def print_map() -> None:
    print("Руками")
    print("  sdk/include/dota/script.hpp  — сначала сюда, это оглавление.")
    for name, why in HAND:
        path = INCLUDE / name
        mark = "есть" if path.exists() else "НЕТ ФАЙЛА"
        print(f"  {name:<28} {why}  [{mark}]")

    print("\nГенераторы  (just regen / just update-offsets)")
    for script, outs in GENERATORS:
        print(f"  {script:<32} -> {outs}")

    print("\nСгенерировано, не править")
    if GENERATED.is_dir():
        files = sorted(GENERATED.rglob("*.hpp"))
        for path in files:
            rel = path.relative_to(INCLUDE).as_posix()
            lines = path.read_text(encoding="utf-8", errors="replace").count("\n") + 1
            print(f"  {rel:<52} {lines:>6} строк")
    else:
        print("  каталога generated нет, нужен just regen")

    print("\nКоманды")
    print("  just doctor          видны ли python, buck2, дамп")
    print("  just dump            снять схему с запущенной игры")
    print("  just update-offsets  скачать dota2dumped и перегенерировать")
    print("  just regen           переписать типы из уже лежащего дампа")
    print("  just test            сборка и headless-тесты")
    print("  just docs            HTML API (Doxygen, быстрый)")
    print("  just docs-full       HTML API со всеми generated-типами")
    print("  just find Имя        файл и строка символа")

    print("\nТонкие места, не дыры в данных героев")
    for line in THIN:
        print(f"  - {line}")


def find(token: str) -> int:
    roots = [INCLUDE, ROOT / "host" / "src", ROOT / "tools"]
    hits = 0
    token_l = token.lower()
    for root in roots:
        if not root.exists():
            continue
        for path in root.rglob("*"):
            if path.suffix.lower() not in {".hpp", ".h", ".inl", ".cpp", ".py"}:
                continue
            try:
                text = path.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            for number, line in enumerate(text.splitlines(), 1):
                if token_l not in line.lower():
                    continue
                rel = path.relative_to(ROOT).as_posix()
                tag = "  [сгенерировано]" if "generated" in rel.replace("\\", "/") else ""
                print(f"{rel}:{number}:{tag} {line.strip()[:160]}")
                hits += 1
                if hits >= 80:
                    print("... обрезано на 80 совпадениях")
                    return 0
    if hits == 0:
        print(f"нет совпадений: {token}")
        return 1
    return 0


def main(argv: list[str]) -> int:
    if len(argv) >= 2 and argv[1] == "find":
        if len(argv) < 3 or not argv[2].strip():
            print("нужно имя: just find JudgeOn")
            return 2
        return find(argv[2])
    print_map()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
