#!/usr/bin/env python3
"""SAM-189 (plan_v3 R-08/Q-07/B2-2): инвентаризация глаголов X-таблицы.

Единственный источник — sdk/include/dota/detail/bridge_def.hpp (X-строки +
DOTA_VERB), разбор переиспользует tools/gen_api_verbs.py. Печатает каждый
глагол с группой, уровнем и ценой, плюс сводку «размечено X из N».

  python tools/verb_levels.py            # инвентаризация + сводка
  python tools/verb_levels.py --check    # ratchet: число неразмеченных не
                                         # растёт, новый глагол без уровня —
                                         # ошибка (сравнение с merge-base
                                         # интеграционной ветки; без базы гейт
                                         # пропускается, как в gen_api_verbs)
  python tools/verb_levels.py --self-test  # синтетика обязана зеленеть
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen_api_verbs as g

def load() -> tuple[list[tuple[str, str, str, str, str]], dict]:
    text = g.BRIDGE.read_text(encoding="utf-8")
    return g.parse_table(text)


def summarize(rows) -> tuple[int, int, dict[str, int]]:
    by_level: dict[str, int] = {}
    for _, _, level, _, _ in rows:
        by_level[level] = by_level.get(level, 0) + 1
    marked = sum(v for k, v in by_level.items() if k != "Unmarked")
    return marked, len(rows), by_level


def report() -> int:
    rows, _ = load()
    marked, total, by_level = summarize(rows)
    for name, group, level, cap, cost in rows:
        print(f"{level:9s} {group:12s} {cost:7s} {name}")
    parts = " ".join(f"{k}={by_level.get(k, 0)}" for k in g.LEVELS
                     if by_level.get(k, 0))
    print(f"размечено {marked} из {total} ({parts}; "
          f"неразмечено {total - marked})")
    return 0


# Порядок ширины доступа (по матрице dota::abi::kVerbAllows: Any открыт
# всем шести контекстам, Draw — трём game-side, Game/Raw — уже).
_PERMISSIVE = {"Raw": 0, "Game": 1, "Draw": 2, "Any": 3}


def ratchet_errors(cur, base) -> list[str]:
    """Чистая сверка: текущий список против базового. Пусто = ratchet держит."""
    errors: list[str] = []
    cur_by = {r[0]: r for r in cur}
    base_by = {r[0]: r for r in base}
    cur_un = sum(1 for r in cur if r[2] == "Unmarked")
    base_un = sum(1 for r in base if r[2] == "Unmarked")
    if cur_un > base_un:
        errors.append(f"неразмеченных стало больше: {base_un} -> {cur_un} "
                      f"(размечай глаголы, а не снимай уровни)")
    for name in sorted(set(cur_by) - set(base_by)):
        if cur_by[name][2] == "Unmarked":
            errors.append(f"новый глагол без уровня: {name} "
                          f"(группа {cur_by[name][1]}): добавь "
                          f"DOTA_VERB(level, cap, cost) в bridge_def.hpp")
    for name in sorted(set(cur_by) & set(base_by)):
        if base_by[name][2] != "Unmarked" and cur_by[name][2] == "Unmarked":
            errors.append(f"глагол {name} потерял уровень "
                          f"{base_by[name][2]} -> Unmarked")
        elif (base_by[name][2] != "Unmarked" and cur_by[name][2] != "Unmarked"
              and _PERMISSIVE[cur_by[name][2]] > _PERMISSIVE[base_by[name][2]]):
            errors.append(f"глагол {name} расширен "
                          f"{base_by[name][2]} -> {cur_by[name][2]}: "
                          f"расширение уровня требует аудита волны-2")
    return errors


def check() -> int:
    cur, _ = load()
    base_rows, base_groups, _, note = g.base_descriptors()
    if base_rows is None:
        print(f"verb-levels-check: SKIP — ratchet NOT verified ({note}); "
              f"fetch the integration branch so merge-base resolves "
              f"(git fetch origin dev)")
        return 0
    errors = ratchet_errors(cur, base_rows)
    cur_un = sum(1 for r in cur if r[2] == "Unmarked")
    if errors:
        for e in errors:
            print(f"verb-levels-check FAIL: {e}")
        return 1
    print(f"ok verb-levels-check: неразмечено {cur_un} из {len(cur)}, "
          f"новых без уровня нет (база {note})")
    return 0


def self_test() -> int:
    fails = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal fails
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        fails += not cond

    def row(name, level="Game", group="G", cap="None", cost="Normal"):
        return (name, group, level, cap, cost)

    base = [row("A"), row("B", "Any"), row("C")]
    check(ratchet_errors(base, base) == [], "same-ok")
    grown = base + [row("D", "Unmarked")]
    errs = ratchet_errors(grown, base)
    check(any("больше" in e for e in errs), "growth-fails", str(errs))
    named = [e for e in ratchet_errors([row("A"), row("N", "Unmarked")],
                                       [row("A")])]
    check(any("N" in e and "без уровня" in e for e in named),
          "new-unmarked-names-verb", str(named))
    check(ratchet_errors([row("A"), row("B", "Any")], base) == [],
          "new-marked-ok")
    reg = [row("A"), row("B", "Unmarked"), row("C")]
    check(any("потерял уровень" in e for e in ratchet_errors(reg, base)),
          "regress-fails")
    widen = [row("A", "Any"), row("B", "Any"), row("C")]
    check(any("A" in e and "расширен" in e for e in ratchet_errors(widen, base)),
          "widen-game-to-any-fails", str(ratchet_errors(widen, base)))
    check(ratchet_errors([row("A", "Game"), row("B", "Any"),
                          row("C", "Raw")], base) == [], "narrow-marked-ok")
    # Компенсаторная подмена: новый неразмеченный N плюс разметка старого
    # Unmarked (сумма не меняется) — гейт ловит по имени нового глагола.
    base2 = [row("A", "Game"), row("C", "Unmarked")]
    comp = [row("A", "Game"), row("C", "Game"), row("N", "Unmarked")]
    errs = ratchet_errors(comp, base2)
    check(any("N" in e and "без уровня" in e for e in errs),
          "compensated-swap-names-verb", str(errs))
    marked = [row("A", "Game"), row("C", "Draw")]
    check(ratchet_errors(marked, base2) == [], "marking-shrinks-ok")
    # Живое дерево: отчёт сходится, уровни из словаря, группы известны.
    rows, groups = load()
    marked, total, by_level = summarize(rows)
    check(total == len(rows) and
          marked + by_level.get("Unmarked", 0) == total, "report-adds-up",
          f"{marked}/{total}")
    check(all(r[2] in g.LEVELS and r[4] in g.COSTS for r in rows),
          "levels-costs-known")
    check(all(r[1] in groups for r in rows), "groups-known")
    print("self-test: " + ("OK" if fails == 0 else f"{fails} FAILED"))
    return 1 if fails else 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    if "--check" in argv:
        return check()
    return report()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
