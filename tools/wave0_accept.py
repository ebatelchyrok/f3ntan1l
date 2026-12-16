#!/usr/bin/env python3
"""SAM-167: приёмка волны 0 (план v3 Z-02, признак готовности).

Проверяет шлюз производительности на двух выпусках через настоящий
tools/perf_gate.py: текущий проходит, искусственно замедленный (+12% при
пороге +5%) падает с --enforce. Живая часть сценария (загрузка sam98,
1000 тиков, выгрузка) живёт в Suite 167 тестового бинаря и едет в
just wave0-accept; здесь только детерминированная часть без Windows/игры.

Использование:
  python tools/wave0_accept.py --self-test            # самопроверка скрипта
  python tools/wave0_accept.py --check-two-releases   # шлюз: ок, затем FAIL
  python tools/wave0_accept.py --report [--markdown-out P]
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import tempfile

TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(TOOLS_DIR)
PERF_GATE = os.path.join(TOOLS_DIR, "perf_gate.py")
SNAPSHOT_MATCH = os.path.join(REPO, "bench", "snapshot_match.json")

SLOW_PCT = 12.0  # искусственное замедление второго выпуска, порог гейта +5%


def _fix_stdio():
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(encoding="utf-8", errors="replace")
        except Exception:
            pass


def _doc(median, status):
    return {
        "schema": 1,
        "status": status,
        "suites": {
            "pool": {
                "scenarios": {
                    "spawn_from_game_thread": {
                        "tasks": 1,
                        "median_ns": median,
                        "p99_ns": median * 1.2,
                    }
                }
            }
        },
    }


def _write(path, doc):
    with open(path, "w", encoding="utf-8") as f:
        json.dump(doc, f, indent=2)
        f.write("\n")


def check_two_releases():
    """Гейт на двух выпусках: текущий ok, замедленный FAIL. Возвращает bool."""
    with tempfile.TemporaryDirectory() as tmp:
        base = os.path.join(tmp, "base.json")
        ok_doc = os.path.join(tmp, "cur_ok.json")
        slow_doc = os.path.join(tmp, "cur_slow.json")
        _write(base, _doc(100.0, "baseline"))
        _write(ok_doc, _doc(100.0, "current"))
        _write(slow_doc, _doc(100.0 * (1.0 + SLOW_PCT / 100.0), "current"))
        # perf_gate печатает отчёт в UTF-8 («было/стало», «Итог»); на раннере
        # Windows консоль держит cp1252, и text=True без явной кодировки ронял
        # фоновые reader-потоки с UnicodeDecodeError (0x81), после чего stdout
        # становился None и падал TypeError. Декодируем как UTF-8 с заменой.
        run_kw = {"capture_output": True, "text": True, "cwd": REPO,
                  "encoding": "utf-8", "errors": "replace"}
        r_ok = subprocess.run(
            [sys.executable, PERF_GATE, "--baseline", base,
             "--current", ok_doc, "--enforce"],
            **run_kw)
        r_slow = subprocess.run(
            [sys.executable, PERF_GATE, "--baseline", base,
             "--current", slow_doc, "--enforce"],
            **run_kw)
    print("two releases: current rc=%d (want 0), slowed(+%.0f%%) rc=%d (want 1)"
          % (r_ok.returncode, SLOW_PCT, r_slow.returncode))
    slow_out = (r_slow.stdout or "") + (r_slow.stderr or "")
    good = (r_ok.returncode == 0 and r_slow.returncode == 1
            and "FAIL" in slow_out)
    print("two releases: %s" % ("PASS" if good else "FAIL"))
    if not good:
        print("--- current out ---\n%s" % (r_ok.stdout or "")[-2000:])
        print("--- slowed out ---\n%s" % (r_slow.stdout or "")[-2000:])
    return good


def _snapshot_expected():
    try:
        with open(SNAPSHOT_MATCH, encoding="utf-8") as f:
            return json.load(f).get("expected", {})
    except (OSError, ValueError):
        return {}


def _commit():
    try:
        out = subprocess.run(["git", "rev-parse", "--short", "HEAD"],
                             capture_output=True, text=True,
                             encoding="utf-8", errors="replace",
                             cwd=REPO, timeout=10)
        return out.stdout.strip() or "unknown"
    except Exception:
        return "unknown"


def render_report():
    exp = _snapshot_expected()
    g = lambda k: exp.get(k, "?")  # noqa: E731  (таблица отчёта, не логика)
    lines = [
        "# wave0-accept: отчёт приёмки волны 0 (SAM-167)",
        "",
        "commit `%s`." % _commit(),
        "Живой прогон (загрузка sam98 → 1000 тиков → выгрузка) — Suite 167",
        "тестового бинаря, едет в `just wave0-accept` на Windows с хостом.",
        "",
        "## Снимок: до (В0-1) / после (В0-2, кольцо 4 КБ)",
        "",
        "| метрика | до | после |",
        "| --- | --- | --- |",
        "| колонки, Б | %s | те же %s |" % (g("bytes_columns"), g("bytes_columns")),
        "| снимок целиком, Б | %s | те же %s |" % (g("bytes_total"), g("bytes_total")),
        "| копия за кластерный тик B, Б | %s (весь снимок) | %s (2 грязных куска) |"
        % (g("bytes_total"), g("ring_cow_dirty_bytes_tick_b")),
        "| общих кусков в тике B | — | %s/%s |"
        % (g("ring_shared_chunks_tick_b"), g("ring_total_chunks")),
        "| грязные ячейки тика B | %s из %s | те же (предикат не менялся) |"
        % (g("changed_cells_tick_b"), g("total_cells")),
        "",
        "Источник цифр: `bench/snapshot_match.json` (expected), тесты",
        "RunSuiteSam157 (до) и RunSuiteSam162 (после). Время перестройки —",
        "только медиана/p99 живого прогона (`pending-owner-run`, см.",
        "`docs/snapshot_measurements.md` §3).",
        "",
        "## Шлюз производительности (В0-8)",
        "",
        "Сравнение двух выпусков настоящим `tools/perf_gate.py --enforce`:",
        "текущий — exit 0, замедленный на +%.0f%% — FAIL (exit 1)."
        % SLOW_PCT,
        "Пороги: +5% время / +2% размер. Живая база",
        "`bench/baseline/dev.json` — `pending-owner-run`, заполняется",
        "эталонным прогоном (`just bench-query/bench-sdk/bench-pool`, затем",
        "`just bench-baseline`; [owner-check]).",
        "",
        "## Остаток волны 0",
        "",
        "- SAM-157 (В0-1), SAM-158 (В0-3), SAM-159 (В0-5), SAM-160 (В0-7),",
        "  SAM-161 (В0-8), SAM-162 (В0-2), SAM-163 (В0-4), SAM-164 (В0-6),",
        "  SAM-124 (SoA/SIMD) — вмержены.",
        "- SAM-167 (В0-9, эта задача) — открыт до зелёного `just wave0-accept`.",
        "- [owner-check]: тот же сценарий на Windows с живым хостом;",
        "  живые цифры §3 `docs/snapshot_measurements.md` и заполненная",
        "  `bench/baseline/dev.json` — за владельцем.",
        "",
    ]
    return "\n".join(lines)


def self_test():
    passed, failed = 0, []

    def check(name, cond, detail=""):
        nonlocal passed
        if cond:
            passed += 1
        else:
            failed.append("%s %s" % (name, detail))

    check("two-releases", check_two_releases())
    rep = render_report()
    check("report-title", rep.startswith("# wave0-accept"))
    check("report-before-after", "| до | после |" in rep
          and "ring_cow" not in rep)
    check("report-numbers", "16310" in rep and "8192" in rep, rep[:200])
    check("report-remainder", "SAM-167" in rep and "[owner-check]" in rep)
    print("wave0_accept self-test: %d passed, %d failed"
          % (passed, len(failed)))
    for name in failed:
        print("SELF-TEST FAILED: %s" % name)
    return 1 if failed else 0


def main():
    _fix_stdio()
    parser = argparse.ArgumentParser(description="SAM-167 wave-0 acceptance")
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument("--check-two-releases", action="store_true")
    parser.add_argument("--report", action="store_true")
    parser.add_argument("--markdown-out", default=None)
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    if args.check_two_releases:
        return 0 if check_two_releases() else 1
    if args.report:
        md = render_report()
        if args.markdown_out:
            with open(args.markdown_out, "w", encoding="utf-8") as f:
                f.write(md)
        print(md, end="")
        return 0
    parser.print_usage()
    return 2


if __name__ == "__main__":
    sys.exit(main())
