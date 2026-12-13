#!/usr/bin/env python3
"""SAM-100: сверка sdk_current.json с bench/sdk_baseline.json.

Регрессия fn_ns > порога (config.regression_threshold_pct из baseline) и
рост квоты на zero_alloc-сценариях — только предупреждения GitHub
(::warning::), exit 0 всегда: это артефакт CI, а не гейт.
Промоушен baseline: скопировать bench/sdk_current.json в
bench/sdk_baseline.json (статус current) после прогона на эталонной машине.

Использование: python tools/bench_sdk_check.py [--baseline B] [--current C]
"""
import json
import sys

BASELINE = "bench/sdk_baseline.json"
CURRENT = "bench/sdk_current.json"


def load(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def main():
    baseline_path = BASELINE
    current_path = CURRENT
    args = sys.argv[1:]
    i = 0
    while i < len(args):
        if args[i] == "--baseline" and i + 1 < len(args):
            baseline_path = args[i + 1]
            i += 2
        elif args[i] == "--current" and i + 1 < len(args):
            current_path = args[i + 1]
            i += 2
        else:
            print(f"unknown arg: {args[i]}")
            return 2
    try:
        baseline = load(baseline_path)
    except (OSError, json.JSONDecodeError) as e:
        print(f"bench_sdk_check SKIP: baseline unreadable ({e})")
        return 0
    try:
        current = load(current_path)
    except (OSError, json.JSONDecodeError) as e:
        print(f"bench_sdk_check SKIP: current unreadable ({e})")
        return 0
    if baseline.get("status") == "pending-owner-run":
        print("bench_sdk_check SKIP: baseline pending-owner-run "
              "(promote sdk_current.json after a reference run)")
        return 0
    threshold = float(baseline.get("config", {})
                      .get("regression_threshold_pct", 20))
    base_scen = baseline.get("scenarios", {})
    cur_scen = current.get("scenarios", {})
    warnings = 0
    for name, cur in sorted(cur_scen.items()):
        base = base_scen.get(name)
        if not base or not base.get("fn_ns"):
            continue
        delta = (cur["fn_ns"] - base["fn_ns"]) / base["fn_ns"] * 100.0
        if delta > threshold:
            print(f"::warning::sdk_bench regression '{name}': "
                  f"{cur['fn_ns']:.1f} vs baseline {base['fn_ns']:.1f} "
                  f"(+{delta:.1f}% > +{threshold:.0f}%)")
            warnings += 1
        if cur.get("zero_alloc"):
            quota = cur.get("quota_bytes_per_op", 0)
            newdelete = cur.get("newdelete_per_op", 0)
            if quota > 0 or newdelete > 0:
                print(f"::warning::sdk_bench allocs on hot path '{name}': "
                      f"quota {quota:.3f} B/op, "
                      f"newdelete {newdelete:.3f} allocs/op (want 0)")
                warnings += 1
    base_obj = (baseline.get("obj") or {}).get("bytes", 0)
    cur_obj = (current.get("obj") or {}).get("bytes", 0)
    if base_obj and cur_obj:
        delta = (cur_obj - base_obj) / base_obj * 100.0
        if delta > threshold:
            print(f"::warning::sdk_bench obj growth: {cur_obj} vs "
                  f"baseline {base_obj} (+{delta:.1f}% > +{threshold:.0f}%)")
            warnings += 1
    print(f"bench_sdk_check ok: {len(cur_scen)} scenarios, "
          f"{warnings} warning(s), threshold +{threshold:.0f}%")
    return 0


if __name__ == "__main__":
    sys.exit(main())
