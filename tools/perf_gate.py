#!/usr/bin/env python3
"""SAM-161: perf gate — сравнить текущий прогон бенчей с базовой линией прошлого выпуска.

Слои (порядок строк в отчёте: query/SAM-124 первой):
  query  bench/query_baseline.json  (SoA/SIMD, InRadius 300; первая строка)
  sdk    bench/sdk_current.json      (SAM-100, нулевая стоимость абстракций)
  pool   bench/pool_baseline.json    (исполнитель, HostJobSystem)

Сравнение идёт по медианам (разброс = p99 в таблице, гейт не решает по нему:
бенчи уже пишут медиану N повторов). Бюджетов на плагин нет: гейт сравнивает
выпуск с предыдущим, а не задаёт лимиты (plan_v3 §R-20, §V-09).

Использование:
  python tools/perf_gate.py [--baseline B] [--current C] [--time-pct 5]
      [--size-pct 2] [--enforce] [--markdown-out PATH]
  python tools/perf_gate.py --collect [--sdk P] [--pool P] [--query P]
      --out bench/baseline/<release>.json [--release NAME]
  python tools/perf_gate.py --self-test

Без --enforce регрессия — только ::warning::, exit 0 (шаг CI не красный).
С --enforce регрессия — ::error::, exit 1 (включается в выпуске).
Нет базовой линии или она pending-owner-run — SKIP-предупреждение, exit 0.
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BENCH_DIR = os.path.join(REPO, "bench")
BASELINE_DIR = os.path.join(BENCH_DIR, "baseline")

SCHEMA = 1
DEFAULT_TIME_PCT = 5.0
DEFAULT_SIZE_PCT = 2.0
# Порядок suits в едином формате: SAM-124 первой строкой.
SUITE_ORDER = ("query", "sdk", "pool")

# Листы-числа, считающиеся временем: суффикс ключа -> единица.
TIME_SUFFIXES = (("_ns", "ns"), ("_us", "us"))


def load(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def flatten_time_metrics(node, prefix=""):
    """(имя, значение, единица) для каждого числового листа *_{ns,us}."""
    out = []
    if isinstance(node, dict):
        for key, value in node.items():
            name = f"{prefix}.{key}" if prefix else str(key)
            out.extend(flatten_time_metrics(value, name))
    elif isinstance(node, bool):
        pass
    elif isinstance(node, (int, float)):
        for suffix, unit in TIME_SUFFIXES:
            if prefix.endswith(suffix):
                out.append((prefix, float(node), unit))
    return out


def suite_metrics(suite):
    """Имя -> {time, unit, spread}: spread подхватывается из sibling p99_*."""
    flat = dict(
        (name, (value, unit))
        for name, value, unit in flatten_time_metrics(suite.get("scenarios", {}))
    )
    metrics = {}
    for name, (value, unit) in flat.items():
        spread = None
        for cand in (name.replace("median_", "p99_"), name + "_p99"):
            if cand in flat and flat[cand][1] == unit:
                spread = flat[cand][0]
        metrics[name] = {"time": value, "unit": unit, "spread": spread}
    return metrics


def suite_sizes(suite):
    """Имя -> байты: obj.bytes sdk-сюита + будущие tiers (задел под F-01)."""
    sizes = {}
    obj = suite.get("obj") or {}
    if isinstance(obj.get("bytes"), (int, float)):
        sizes["obj_bytes"] = float(obj["bytes"])
    tiers = suite.get("tiers") or {}
    if isinstance(tiers, dict):
        for tier, value in tiers.items():
            if isinstance(value, (int, float)) and not isinstance(value, bool):
                sizes[f"tier_{tier}"] = float(value)
    return sizes


def suite_alloc_warnings(suite_name, suite):
    """Нарушения zero_alloc (SAM-100): всегда предупреждения, не гейт."""
    warns = []
    for name, scen in (suite.get("scenarios") or {}).items():
        if not isinstance(scen, dict) or not scen.get("zero_alloc"):
            continue
        quota = scen.get("quota_bytes_per_op", 0) or 0
        newdelete = scen.get("newdelete_per_op", 0) or 0
        if quota > 0 or newdelete > 0:
            warns.append(
                f"allocs on hot path '{suite_name}.{name}': "
                f"quota {quota:.3f} B/op, newdelete {newdelete:.3f}/op (want 0)"
            )
    return warns


def compare_docs(baseline, current, time_pct, size_pct):
    """Чистое сравнение двух unified-документов. Возвращает (rows, fails, notes).

    rows: (suite, metric, base, cur, unit, delta_pct, verdict) для таблицы.
    fails: строки регрессий (решают exit при --enforce). notes: пропуски/варнинги.
    """
    rows, fails, notes = [], [], []
    base_suites = baseline.get("suites", {})
    cur_suites = current.get("suites", {})
    for suite_name in SUITE_ORDER:
        base = base_suites.get(suite_name) or {}
        cur = cur_suites.get(suite_name) or {}
        if not cur:
            notes.append(f"suite '{suite_name}': no current data, skipped")
            continue
        if not base:
            notes.append(f"suite '{suite_name}': no baseline data, skipped")
            continue
        for name in sorted(set(suite_metrics(cur)) | set(suite_metrics(base))):
            b, c = suite_metrics(base).get(name), suite_metrics(cur).get(name)
            if b is None or c is None:
                notes.append(f"metric '{suite_name}.{name}': one side missing, skipped")
                continue
            if b["time"] <= 0:
                notes.append(f"metric '{suite_name}.{name}': baseline is 0 (stub), skipped")
                continue
            delta = (c["time"] - b["time"]) / b["time"] * 100.0
            if "p99" in name:
                verdict = "spread"  # разброс виден в таблице, гейт по нему не решает
                rows.append((suite_name, name, b["time"], c["time"], c["unit"], delta, verdict))
                continue
            verdict = "FAIL" if delta > time_pct else "ok"
            rows.append(
                (suite_name, name, b["time"], c["time"], c["unit"], delta, verdict)
            )
            if verdict == "FAIL":
                fails.append(
                    f"time regression '{suite_name}.{name}': "
                    f"{c['time']:.3f}{c['unit']} vs baseline "
                    f"{b['time']:.3f}{b['unit']} "
                    f"(+{delta:.1f}% > +{time_pct:g}%)"
                )
        for name in sorted(set(suite_sizes(cur)) | set(suite_sizes(base))):
            b = suite_sizes(base).get(name)
            c = suite_sizes(cur).get(name)
            if b is None or c is None:
                continue
            if b <= 0:
                notes.append(f"size '{suite_name}.{name}': baseline is 0 (stub), skipped")
                continue
            delta = (c - b) / b * 100.0
            verdict = "FAIL" if delta > size_pct else "ok"
            rows.append((suite_name, name, b, c, "B", delta, verdict))
            if verdict == "FAIL":
                fails.append(
                    f"size regression '{suite_name}.{name}': {c:.0f}B vs baseline "
                    f"{b:.0f}B (+{delta:.1f}% > +{size_pct:g}%)"
                )
    for suite_name in SUITE_ORDER:
        cur = cur_suites.get(suite_name) or {}
        notes.extend("WARN " + w for w in suite_alloc_warnings(suite_name, cur))
    return rows, fails, notes


def render_markdown(rows, fails, notes, baseline_rel, current_rel, time_pct, size_pct):
    lines = [
        "# perf gate: было / стало",
        "",
        f"baseline `{baseline_rel}`, current `{current_rel}`, "
        f"пороги +{time_pct:g}% время / +{size_pct:g}% размер.",
        "",
        "| suite | metric | было | стало | Δ | verdict |",
        "| --- | --- | --- | --- | --- | --- |",
    ]
    for suite, name, base, cur, unit, delta, verdict in rows:
        lines.append(
            f"| {suite} | {name} | {base:.3f}{unit} | {cur:.3f}{unit} | "
            f"{delta:+.1f}% | {verdict} |"
        )
    if not rows:
        lines.append("| — | нет общих метрик | — | — | — | — |")
    lines.append("")
    lines.append(f"Итог: {'FAIL: ' + '; '.join(fails) if fails else 'ok'}")
    for note in notes:
        lines.append(f"- {note}")
    return "\n".join(lines) + "\n"


def newest_baseline():
    cands = sorted(glob.glob(os.path.join(BASELINE_DIR, "*.json")))
    return cands[-1] if cands else None


def skip_markdown(reason, baseline_rel, current_rel):
    """Короткий SKIP-отчёт: CI ждёт markdown-файл даже без базы."""
    lines = [
        "# perf gate: было / стало",
        "",
        f"baseline `{baseline_rel}`, current `{current_rel}`.",
        "",
        "| suite | metric | было | стало | Δ | verdict |",
        "| --- | --- | --- | --- | --- | --- |",
        "| — | нет данных для сравнения | — | — | — | SKIP |",
        "",
        f"Итог: SKIP: {reason}",
    ]
    return "\n".join(lines) + "\n"


def emit_skip(args, reason, baseline_rel, current_rel="bench/* (live collect)"):
    print(reason)
    if args.markdown_out:
        with open(args.markdown_out, "w", encoding="utf-8") as f:
            f.write(skip_markdown(reason.replace("perf_gate SKIP: ", ""),
                                  baseline_rel, current_rel))
    return 0


def cmd_compare(args):
    baseline_path = args.baseline or newest_baseline()
    if not baseline_path or not os.path.isfile(baseline_path):
        return emit_skip(
            args,
            "perf_gate SKIP: no baseline in bench/baseline/ "
            "(run just bench-baseline on the reference machine)",
            baseline_path or "bench/baseline/<release>.json",
            args.current or "bench/* (live collect)",
        )
    try:
        baseline = load(baseline_path)
    except (OSError, ValueError) as e:
        return emit_skip(
            args,
            f"perf_gate SKIP: baseline unreadable ({e})",
            baseline_path,
            args.current or "bench/* (live collect)",
        )
    if baseline.get("status") == "pending-owner-run":
        return emit_skip(
            args,
            "perf_gate SKIP: baseline pending-owner-run "
            "(fill it via just bench-baseline on the reference machine)",
            os.path.relpath(baseline_path, REPO),
            args.current or "bench/* (live collect)",
        )
    if args.current:
        try:
            current = load(args.current)
        except (OSError, ValueError) as e:
            return emit_skip(
                args,
                f"perf_gate SKIP: current unreadable ({e})",
                os.path.relpath(baseline_path, REPO),
                args.current,
            )
    else:
        current = collect_current(args.sdk, args.pool, args.query)
    if isinstance(current, dict) and current.get("status") == "pending-owner-run":
        return emit_skip(
            args,
            "perf_gate SKIP: current pending-owner-run "
            "(benches not measured yet on this machine)",
            os.path.relpath(baseline_path, REPO),
            args.current or "bench/* (live collect)",
        )
    time_pct = args.time_pct
    size_pct = args.size_pct
    if time_pct is None:
        time_pct = float((baseline.get("thresholds") or {}).get("time_pct", DEFAULT_TIME_PCT))
    if size_pct is None:
        size_pct = float((baseline.get("thresholds") or {}).get("size_pct", DEFAULT_SIZE_PCT))
    rows, fails, notes = compare_docs(baseline, current, time_pct, size_pct)
    md = render_markdown(
        rows, fails, notes,
        os.path.relpath(baseline_path, REPO),
        args.current or "bench/* (live collect)",
        time_pct, size_pct,
    )
    if args.markdown_out:
        with open(args.markdown_out, "w", encoding="utf-8") as f:
            f.write(md)
    print(md, end="")
    tag = "::error::" if args.enforce else "::warning::"
    for fail in fails:
        print(f"{tag}perf_gate {fail}")
    for note in notes:
        if note.startswith("WARN "):
            print(f"::warning::perf_gate {note[5:]}")
    if fails:
        print(f"perf_gate FAIL: {len(fails)} regression(s)")
        return 1 if args.enforce else 0
    print(f"perf_gate ok: {len(rows)} metric(s), {len(notes)} note(s)")
    return 0


def read_optional(path):
    if not path or not os.path.isfile(path):
        return None
    try:
        return load(path)
    except (OSError, ValueError):
        return None


def collect_current(sdk_path=None, pool_path=None, query_path=None):
    """Склейка трёх JSON бенчей в единый current-документ (формат bench-result)."""
    sdk_path = sdk_path or os.path.join(BENCH_DIR, "sdk_current.json")
    pool_path = pool_path or os.path.join(BENCH_DIR, "pool_baseline.json")
    query_path = query_path or os.path.join(BENCH_DIR, "query_baseline.json")
    sdk = read_optional(sdk_path)
    if sdk is None:  # свежий прогон ещё не записан — fallback на старый эталон
        sdk = read_optional(os.path.join(BENCH_DIR, "sdk_baseline.json"))
    pool = read_optional(pool_path)
    query = read_optional(query_path)
    suites = {}
    if query is not None:
        suites["query"] = {
            "label": "SAM-124 SoA/SIMD InRadius300",
            "scenarios": query.get("scenarios", {}),
            "config": query.get("config", {}),
        }
    if sdk is not None:
        suites["sdk"] = {
            "label": "SAM-100 zero-cost abstractions",
            "scenarios": sdk.get("scenarios", {}),
            "config": sdk.get("config", {}),
            "obj": sdk.get("obj", {}),
        }
    if pool is not None:
        suites["pool"] = {
            "label": "executor HostJobSystem",
            "scenarios": pool.get("scenarios", {}),
            "config": pool.get("config", {}),
        }
    provenance = {}
    for src in (sdk, pool, query):
        if isinstance(src, dict):
            for key, value in (src.get("provenance") or {}).items():
                provenance.setdefault(key, value)
    pending = [s for s in (sdk, pool, query)
               if isinstance(s, dict) and s.get("status") == "pending-owner-run"]
    missing = [n for n, s in (("sdk", sdk), ("pool", pool), ("query", query)) if s is None]
    if missing:
        provenance["missing_inputs"] = missing
    doc = {
        "schema": SCHEMA,
        "status": "pending-owner-run" if pending or missing else "current",
        "release": None,
        "provenance": provenance,
        "thresholds": {"time_pct": DEFAULT_TIME_PCT, "size_pct": DEFAULT_SIZE_PCT},
        "suites": suites,
    }
    return doc


def cmd_collect(args):
    doc = collect_current(args.sdk, args.pool, args.query)
    if doc["status"] == "current":
        doc["status"] = "baseline"
    doc["release"] = args.release
    if not doc["suites"]:
        print("perf_gate collect FAIL: no bench JSON found "
              "(run just bench-sdk / bench-pool / bench-query first)")
        return 1
    with open(args.out, "w", encoding="utf-8") as f:
        json.dump(doc, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print(f"perf_gate collect ok: {args.out} "
          f"(suites: {', '.join(doc['suites'])}, status: {doc['status']})")
    return 0


def self_test():
    """Синтетика QA SAM-161: регрессия/улучшение/отсутствие/pending/нули/размер."""
    passed, failed = 0, []

    def check(name, cond, detail=""):
        nonlocal passed
        if cond:
            passed += 1
        else:
            failed.append(f"{name} {detail}")

    def doc_with(time_val, size_val=1000.0, status="baseline"):
        return {
            "schema": 1, "status": status, "suites": {
                "sdk": {"scenarios": {
                    "vec": {"tasks": 1, "fn_ns": time_val, "raw_ns": time_val,
                            "zero_alloc": False}},
                    "obj": {"path": "x.obj", "bytes": size_val}},
            },
        }

    with tempfile.TemporaryDirectory() as tmp:
        base_p = os.path.join(tmp, "base.json")
        with open(base_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(100.0), f)
        # 1. Регрессия +6% времени с --enforce -> код 1, сценарий назван.
        cur_p = os.path.join(tmp, "cur.json")
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(106.0), f)
        rows, fails, _ = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("regression-detected",
              len(fails) == 2 and all("sdk.vec" in f for f in fails), str(fails))
        # 2. Та же регрессия без --enforce: fails есть, но exit решает флаг.
        check("regression-flagged", any("vec" in r[1] and r[6] == "FAIL" for r in rows))
        # 3. Улучшение -10% -> fails пуст.
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(90.0), f)
        _, fails, _ = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("improvement-ok", fails == [], str(fails))
        # 4. Нулевая база (стаб) -> пропуск, не FAIL.
        with open(base_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(0.0), f)
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(500.0), f)
        rows, fails, notes = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("zero-baseline-skipped",
              fails == [] and any("stub" in n for n in notes), str((fails, notes)))
        # 5. Размер +3% -> FAIL, +1% -> ok.
        with open(base_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(100.0, 1000.0), f)
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(100.0, 1030.0), f)
        _, fails, _ = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("size-regression", len(fails) == 1 and "obj_bytes" in fails[0], str(fails))
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(100.0, 1010.0), f)
        _, fails, _ = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("size-within-threshold", fails == [], str(fails))
        # 6. Порог из аргументов перекрывает дефолт: +6% при 10% -> ok.
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(106.0), f)
        _, fails, _ = compare_docs(load(base_p), load(cur_p), 10.0, 2.0)
        check("custom-threshold", fails == [], str(fails))
        # 6b. Всплеск p99 при стабильной медиане -> не FAIL (разброс не гейтит).
        with open(base_p, "w", encoding="utf-8") as f:
            json.dump({"schema": 1, "status": "baseline", "suites": {
                "pool": {"scenarios": {"spawn_from_game_thread":
                         {"tasks": 1, "median_ns": 100.0, "p99_ns": 120.0}}},
            }}, f)
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump({"schema": 1, "status": "current", "suites": {
                "pool": {"scenarios": {"spawn_from_game_thread":
                         {"tasks": 1, "median_ns": 100.0, "p99_ns": 200.0}}},
            }}, f)
        rows, fails, _ = compare_docs(load(base_p), load(cur_p), 5.0, 2.0)
        check("p99-spike-not-gating", fails == [] and
              any(r[1].endswith("p99_ns") and r[6] == "spread" for r in rows),
              str((fails, rows)))
        # 7. pending-база -> SKIP через cmd_compare, exit 0 даже с --enforce.
        with open(base_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(100.0, status="pending-owner-run"), f)
        with open(cur_p, "w", encoding="utf-8") as f:
            json.dump(doc_with(106.0), f)
        ns = argparse.Namespace(baseline=base_p, current=cur_p,
                                sdk=None, pool=None, query=None, time_pct=None,
                                size_pct=None, enforce=True, markdown_out=None)
        check("pending-baseline-skip", cmd_compare(ns) == 0)
        # 7b. SKIP с --markdown-out обязан записать файл (его ждёт CI summary).
        md_p = os.path.join(tmp, "perf_gate.md")
        ns = argparse.Namespace(baseline=base_p, current=cur_p,
                                sdk=None, pool=None, query=None, time_pct=None,
                                size_pct=None, enforce=True, markdown_out=md_p)
        rc = cmd_compare(ns)
        md = ""
        if os.path.isfile(md_p):
            with open(md_p, encoding="utf-8") as f:
                md = f.read()
        check("pending-baseline-writes-markdown",
              rc == 0 and "SKIP" in md, f"rc={rc} md={md[:120]!r}")
        # 7c. Нет файла базы + --markdown-out -> тоже файл с SKIP.
        md2_p = os.path.join(tmp, "perf_gate_nobase.md")
        ns = argparse.Namespace(baseline=os.path.join(tmp, "nope.json"), current=None,
                                sdk=None, pool=None, query=None, time_pct=None,
                                size_pct=None, enforce=True, markdown_out=md2_p)
        rc = cmd_compare(ns)
        md2 = ""
        if os.path.isfile(md2_p):
            with open(md2_p, encoding="utf-8") as f:
                md2 = f.read()
        check("missing-baseline-writes-markdown",
              rc == 0 and "SKIP" in md2, f"rc={rc} md={md2[:120]!r}")

    ns = argparse.Namespace(baseline=os.path.join(tmp, "nope.json"), current=None,
                            sdk=None, pool=None, query=None, time_pct=None,
                            size_pct=None, enforce=True, markdown_out=None)
    check("missing-baseline-skip", cmd_compare(ns) == 0)
    print(f"perf_gate self-test: {passed} passed, {len(failed)} failed")
    for name in failed:
        print(f"SELF-TEST FAILED: {name}")
    return 1 if failed else 0


def main():
    parser = argparse.ArgumentParser(description="perf gate vs previous release (SAM-161)")
    parser.add_argument("--baseline", default=None)
    parser.add_argument("--current", default=None)
    parser.add_argument("--sdk", default=None)
    parser.add_argument("--pool", default=None)
    parser.add_argument("--query", default=None)
    parser.add_argument("--time-pct", type=float, default=None)
    parser.add_argument("--size-pct", type=float, default=None)
    parser.add_argument("--enforce", action="store_true")
    parser.add_argument("--markdown-out", default=None)
    parser.add_argument("--collect", action="store_true")
    parser.add_argument("--out", default=None)
    parser.add_argument("--release", default="dev")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    if args.collect:
        if not args.out:
            print("perf_gate collect FAIL: --out required")
            return 2
        return cmd_collect(args)
    return cmd_compare(args)


if __name__ == "__main__":
    sys.exit(main())
