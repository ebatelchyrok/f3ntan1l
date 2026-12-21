#!/usr/bin/env python3
"""SAM-221 (plan_v3 U-06): `f3n lint` — статический разбор недостатков скрипта.

Два уровня из U-06: статический здесь (динамический — сторожевой таймер и
журнал хоста, не этот инструмент). Находки — одним форматом `путь:строка:
[L10x] текст`, как остальные гейты репозитория:

  L101 ожидание каждый тик: тяжёлый запрос (поиск/сортировка/предикт) внутри
       обработчика каждого тика (OnUpdate/OnTick/OnThink).
  L102 спам приказов: >=2 выдач ордеров в одном тике без видимого троттлинга
       (Ticket/Throttle/Cooldown/OnceEvery/Changed/Sequencer).
  L103 брошенный результат: вызов падающего глагола (Submit/SubmitAsync/
       ResolveStage/Buy) отдельным стейтментом без проверки/сохранения
       (void-вербы Cast/EmitOrder — осознанный fire-and-forget, не finding).
  L104 запрещённый паттерн: строковые домены (GetItem("/GetAbility("...),
       hex-смещения (0x../+ 0x), исключения/RTTI, std-контейнеры с дефолтным
       аллокатором (дублирует hygiene-гейт словами линта).
  L105 цена глаголов (info, не провал): статическая таблица VERB_COST,
       суммарная оценка размера/цены файла.

Эвристика честно помечена: смотрит только текст, без IR. Ложные срабатывания
гасятся троттлинг-токенами (L102) и сужением списков имён.

Usage:
  python3 tools/f3n_lint.py [--format text|github] FILE...
  python3 tools/f3n_lint.py --explain L101
  python3 tools/f3n_lint.py --self-test   # инлайн good/bad, без артефактов

Exit codes: 0 чисто, 1 есть находки L101-L104, 2 ошибка использования/чтения.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

# What: идентификаторы тяжёлых запросов, которым не место в тик-обработчике.
# Low-level: чистый текст, без IR (см. U-06: статический уровень).
# Cost: один проход по файлу на правило.
# Thread: any (CLI).
HEAVY_QUERIES = (
    "FindUnitsInRadius",
    "Enumerate",
    "FullSnapshot",
    "Predict",
    "Eta",
    "SortBy",
    "TextSearch",
)

# What: токены, доказывающие троттлинг выдач ордеров в теле обработчика.
# Low-level: чистый текст.
# Cost: O(1) на обработчик.
# Thread: any (CLI).
THROTTLE_TOKENS = (
    "Ticket",
    "Throttle",
    "Cooldown",
    "OnceEvery",
    "Changed",
    "Sequencer",
    "state_",
)

# What: глаголы, чей результат нельзя молча ронять (ошибка видна только в нём).
# Low-level: чистый текст.
# Cost: одна строка на вызов.
# Thread: any (CLI).
FALLIBLE_VERBS = (
    "SubmitAsync",
    "Submit",
    "ResolveStage",
    "Buy",
)

# What: статическая цена глаголов для оценки размера/цены скрипта (U-06).
# Low-level: те же имена, что в X-таблице глаголов (инвентарь — verb_levels.py).
# Cost: подсчёт вхождений за один проход.
# Thread: any (CLI).
VERB_COST = {
    "MoveTo": 1,
    "AttackTarget": 1,
    "Cast": 3,
    "EmitOrder": 2,
    "Order_Submit": 2,
    "Buy": 2,
    "FindUnitsInRadius": 5,
    "Predict": 8,
    "Eta": 4,
    "Heroes": 1,
}

EXPLAIN = {
    "L101": "L101: тяжёлый запрос в обработчике каждого тика — вынесите в кэш/"
    "слой awareness или считайте по событию, а не по тику.",
    "L102": "L102: несколько выдач ордеров за тик без троттлинга — заведите "
    "Ticket/Cooldown/Changed-гард, иначе спам перебивает приказы.",
    "L103": "L103: результат падающего глагола брошен — orders::Submit/ "
    "ResolveStage возвращают Result: сохраните и проверьте, иначе ошибка "
    "молча теряется ((void) — осознанный отказ, не finding).",
    "L104": "L104: запрещённый паттерн (AGENTS.md §2-§3): строковый домен, "
    "hex-смещение, исключение/RTTI или std-контейнер.",
    "L105": "L105: info — суммарная статическая цена глаголов файла "
    "(чем больше, тем дороже тик).",
}

TICK_HANDLER = re.compile(r"\bvoid\s+On(?:Update|Tick|Think)\s*\([^)]*\)\s*\{")
BARE_FALLIBLE = re.compile(
    r"(?<![\w])(?:"
    + "|".join(FALLIBLE_VERBS)
    + r")\s*[<(]"
)
DOMAIN_STR = re.compile(r'\bGet(?:Item|Ability|Modifier)\s*\(\s*"')
HEX_OFF = re.compile(r"\b0x[0-9A-Fa-f]+\b|\+\s*0x")
EXC_RTTI = re.compile(r"\bthrow\b|\btry\s*\{|\bcatch\s*\(|\bdynamic_cast\b|\btypeid\s*\(")
STD_CTR = re.compile(r"\bstd::(?:vector|string|unordered_map|function)\b")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"),
                  text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def handler_spans(lines: list[str]) -> list[tuple[int, int]]:
    """[start, end) тик-обработчиков по балансу скобок (0-based строки)."""
    spans: list[tuple[int, int]] = []
    i = 0
    while i < len(lines):
        if TICK_HANDLER.search(lines[i]):
            depth = lines[i].count("{") - lines[i].count("}")
            j = i + 1
            while j < len(lines) and depth > 0:
                depth += lines[j].count("{") - lines[j].count("}")
                j += 1
            spans.append((i, j))
            i = j
        else:
            i += 1
    return spans


def lint_text(rel: str, text: str) -> list[str]:
    """What: все L101-L104 находки файла.
    Low-level: чистый текст (комменты вырезаны).
    Cost: O(строки) на файл.
    Thread: any (CLI)."""
    out: list[str] = []
    code = strip_comments(text)
    lines = code.splitlines()
    for start, end in handler_spans(lines):
        body = "\n".join(lines[start:end])
        for name in HEAVY_QUERIES:
            if re.search(r"\b" + re.escape(name) + r"\b", body):
                out.append(f"{rel}:{start + 1}: [L101] heavy query "
                           f"'{name}' in per-tick handler")
                break
        emits = sum(len(re.findall(r"\b" + re.escape(v) + r"\s*[<(]", body))
                    for v in ("Order_Submit", "EmitOrder", "Cast"))
        if emits >= 2 and not any(t in body for t in THROTTLE_TOKENS):
            out.append(f"{rel}:{start + 1}: [L102] {emits} order emits per "
                       f"tick without throttle (Ticket/Throttle/Cooldown)")
    for n, line in enumerate(lines, 1):
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        if (BARE_FALLIBLE.search(s) and line.rstrip().endswith(";")
                and "if" not in s.split("(")[0]):
            m = BARE_FALLIBLE.search(s)
            head = s[:m.start()]
            # Handled: stored, returned, awaited or explicitly (void)-cast.
            # A verb on its own line may continue a handled statement
            # above (builder chain): inherit the markers from up to 3
            # previous lines then.
            scope = head
            if not scope.strip(".:"):
                scope = "\n".join(lines[max(0, n - 4):n - 1]) + "\n" + head
            if ("=" in scope or "return" in scope or "co_await" in scope
                    or "(void)" in scope):
                continue
            verb = next(v for v in FALLIBLE_VERBS if v in s)
            out.append(f"{rel}:{n}: [L103] discarded result of '{verb}' "
                       f"(check or store the Result)")
    for n, line in enumerate(lines, 1):
        s = line.strip()
        if not s:
            continue
        if DOMAIN_STR.search(line):
            out.append(f"{rel}:{n}: [L104] string domain call "
                       f"(use typed AbilityId/ItemId/BuffId)")
        elif HEX_OFF.search(line):
            out.append(f"{rel}:{n}: [L104] hardcoded hex offset "
                       f"(resolve via schema/patterns)")
        elif EXC_RTTI.search(line):
            out.append(f"{rel}:{n}: [L104] exception/RTTI "
                       f"(forbidden in sdk/include and plugins/)")
        elif STD_CTR.search(line):
            out.append(f"{rel}:{n}: [L104] std container with default "
                       f"allocator (use fn::Vec/fn::StrBuf/...)")
    return out


def verb_cost(text: str) -> tuple[int, dict[str, int]]:
    """What: суммарная статическая цена глаголов файла + разбивка.
    Low-level: подсчёт вхождений имён VERB_COST в чистом тексте.
    Cost: O(строки * глаголы).
    Thread: any (CLI)."""
    code = strip_comments(text)
    parts: dict[str, int] = {}
    for name, cost in VERB_COST.items():
        n = len(re.findall(r"\b" + re.escape(name) + r"\b", code))
        if n:
            parts[name] = n
    total = sum(VERB_COST[k] * v for k, v in parts.items())
    return total, parts


def lint_file(path: Path, fmt: str) -> tuple[list[str] | None, int, dict[str, int]]:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as e:
        print(f"f3n lint: cannot read {path}: {e}", file=sys.stderr)
        return None, -1, {}
    rel = path.as_posix()
    findings = lint_text(rel, text)
    total, parts = verb_cost(text)
    for f in findings:
        if fmt == "github":
            loc, _, msg = f.partition(": [")
            print(f"::warning file={loc}::[{msg}")
        else:
            print(f)
    detail = ",".join(f"{k}:{v}" for k, v in sorted(parts.items()))
    print(f"{rel}: [L105] verb-cost total={total} ({detail})")
    return findings, total, parts


GOOD_SAMPLE = """\
#include <dota/plugin.hpp>
class Good {
  int cd_ = 0;
  void Step() noexcept {}
 public:
  void OnUnload() {}
  void OnUpdate() {
    auto lion = World::Me();
    if (!lion) return;
    if (cd_ > 0) { --cd_; return; }
    if (auto r = lion.TryCast(1)) { cd_ = 30; }
    Step();
  }
};
"""

BAD_SAMPLE = """\
#include <dota/plugin.hpp>
#include <vector>
class Bad {
 public:
  void OnUpdate() {
    auto all = FindUnitsInRadius(0, 0, 2500);
    low::EmitOrder(ev1, 1, 250);
    low::EmitOrder(ev2, 1, 250);
    orders::Submit(cmd);
    auto item = GetItem("item_blink");
    int off = 0x10;
    std::vector<int> tmp;
    try { all[0].Nudge(); } catch (...) {}
  }
};
"""


def self_test() -> int:
    failures = 0

    def check(name: str, cond: bool, detail: str = "") -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + name
              + (f": {detail}" if detail and not cond else ""))
        if not cond:
            failures += 1

    good = lint_text("good.cpp", GOOD_SAMPLE)
    check("good-clean", good == [])
    bad = lint_text("bad.cpp", BAD_SAMPLE)
    codes = sorted({m.split("[")[1][:4] for m in bad})
    check("bad-codes", codes == ["L101", "L102", "L103", "L104"],
          str(codes))
    check("bad-l104-count", sum("[L104]" in m for m in bad) == 4,
          str(bad))
    total, parts = verb_cost(BAD_SAMPLE)
    check("cost-sums-table",
          total == sum(VERB_COST[k] * v for k, v in parts.items())
          and parts.get("EmitOrder") == 2, str((total, parts)))
    check("missing-file-none", lint_file(Path("/nonexistent-xyz.cpp"), "text")[0] is None)
    check("missing-file-rc2", main(["/nonexistent-xyz.cpp"]) == 2)
    check("explain-known", "тик" in explain_text("L101"))
    check("explain-unknown", explain_text("L999") == "unknown code L999")
    print("f3n lint --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def explain_text(code: str) -> str:
    return EXPLAIN.get(code, f"unknown code {code}")


def main(argv: list[str]) -> int:
    fmt = "text"
    files: list[str] = []
    i = 0
    args = list(argv)
    while i < len(args):
        a = args[i]
        if a == "--self-test":
            return self_test()
        elif a == "--explain" and i + 1 < len(args):
            print(explain_text(args[i + 1]))
            return 0
        elif a == "--format" and i + 1 < len(args):
            fmt = args[i + 1]
            if fmt not in ("text", "github"):
                print(f"f3n lint: --format must be text|github",
                      file=sys.stderr)
                return 2
            i += 2
        elif a.startswith("-"):
            print(f"f3n lint: unknown flag {a}", file=sys.stderr)
            return 2
        else:
            files.append(a)
            i += 1
    if not files:
        print("usage: f3n_lint.py [--format text|github] FILE...",
              file=sys.stderr)
        return 2
    bad = 0
    for name in files:
        findings, _, _ = lint_file(Path(name), fmt)
        if findings is None:
            return 2
        bad += len(findings)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))