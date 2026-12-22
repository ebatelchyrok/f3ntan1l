#!/usr/bin/env python3
"""SAM-178 (plan_v3 K-16/K-19): `f3n ps` output parser, v1.

Reads the JSON snapshot produced by the host export `FentanylPluginsPsJson`
(`WritePluginPsJson` schema: {"plugins":[{name,state,loaded,faulted,
fault_code,widgets,hooks,quota_used,quota_limit,order_links}]}) and prints
a table. Truncated buffers stay valid JSON by construction (rows that do not
fit are dropped whole), so a short read still parses.

Usage:
  python3 tools/f3n_ps.py dump.json        # pretty table + summary
  python3 tools/f3n_ps.py --self-test      # schema cases, no artifacts
"""

import json
import sys

REQUIRED = ("name", "state", "loaded", "faulted", "fault_code", "widgets",
            "hooks", "quota_used", "quota_limit", "order_links")


def _is_int(v):
    # bool is an int subclass: plugin flags must not pass as counters.
    return isinstance(v, int) and not isinstance(v, bool)


def parse(text):
    """Parse and validate a ps snapshot; returns the plugin list.

    Types are validated here so render() never sees a wrong-typed row
    (a fault_code string would otherwise fail deep in formatting with
    TypeError instead of a clean ValueError at the boundary).
    """
    doc = json.loads(text)
    if not isinstance(doc, dict) or not isinstance(doc.get("plugins"), list):
        raise ValueError("top object must be {\"plugins\": [...]}")
    plugins = doc["plugins"]
    for i, p in enumerate(plugins):
        if not isinstance(p, dict):
            raise ValueError(f"plugins[{i}] is not an object")
        missing = [k for k in REQUIRED if k not in p]
        if missing:
            raise ValueError(f"plugins[{i}] missing: {','.join(missing)}")
        if not isinstance(p["name"], str):
            raise ValueError(f"plugins[{i}].name must be a string")
        if not isinstance(p["state"], str):
            raise ValueError(f"plugins[{i}].state must be a string")
        # SAM-204: сырой текст DotaPluginOrderLinks (порядок звеньев виден
        # в ps); пусто — звеньев нет.
        if not isinstance(p["order_links"], str):
            raise ValueError(f"plugins[{i}].order_links must be a string")
        for k in ("loaded", "faulted"):
            if not isinstance(p[k], bool):
                raise ValueError(f"plugins[{i}].{k} must be a bool")
        for k in ("fault_code", "widgets", "hooks", "quota_used",
                  "quota_limit"):
            if not _is_int(p[k]):
                raise ValueError(f"plugins[{i}].{k} must be an int")
    if [k for k in doc if k != "plugins"]:
        raise ValueError("top object carries extra keys")
    return plugins


def render(plugins):
    rows = [(p["name"], p["state"], "Y" if p["loaded"] else "-",
             "F%d" % p["fault_code"] if p["faulted"] else "-",
             p["widgets"], p["hooks"], p["quota_used"], p["quota_limit"],
             p["order_links"] if p["order_links"] else "-")
            for p in plugins]
    head = ("NAME", "STATE", "LOADED", "FAULT", "WIDGETS", "HOOKS",
            "QUOTA_USED", "QUOTA_LIMIT", "ORDER_LINKS")
    cols = [[len(str(c))] for c in head]
    for r in rows:
        for i, c in enumerate(r):
            cols[i].append(len(str(c)))
    widths = [max(c) for c in cols]
    fmt = "  ".join("{:<%d}" % w for w in widths)
    lines = [fmt.format(*head)]
    for r in rows:
        lines.append(fmt.format(*r))
    faulted = sum(1 for p in plugins if p["faulted"])
    lines.append(f"{len(plugins)} plugin(s), {faulted} faulted")
    return "\n".join(lines) + "\n"


def self_test():
    failures = 0

    def check(cond, label):
        nonlocal failures
        if not cond:
            print(f"FAIL: {label}")
            failures += 1

    one = ('{"plugins":[{"name":"evade","state":"Running","loaded":true,'
           '"faulted":false,"fault_code":0,"widgets":3,"hooks":5,'
           '"quota_used":100,"quota_limit":1000,'
           '"order_links":"audit:global/observe"}]}')
    ps = parse(one)
    check(len(ps) == 1 and ps[0]["name"] == "evade", "basic parse")
    check("evade" in render(ps) and "1 plugin(s), 0 faulted" in render(ps),
          "render")
    check("audit:global/observe" in render(ps), "order_links rendered")
    check(parse('{"plugins":[]}') == [], "empty list")
    for bad in ('{}', '{"plugins":{}}', '{"plugins":[],"x":1}',
                '{"plugins":[{"name":"a"}]}', 'not json'):
        try:
            parse(bad)
            check(False, f"reject {bad!r}")
        except (ValueError, json.JSONDecodeError):
            pass
    # Row-atomic truncation: a dropped tail row keeps the prefix valid.
    full = ('{"plugins":[{"name":"a","state":"Running","loaded":true,'
            '"faulted":false,"fault_code":0,"widgets":0,"hooks":0,'
            '"quota_used":0,"quota_limit":0,"order_links":""}]}')
    check(len(parse(full)) == 1, "single row valid")
    # A byte-torn buffer (cut mid-row, as a short read could deliver if the
    # writer did not drop whole rows) must fail cleanly, not crash render.
    torn = full[: len(full) // 2]
    try:
        render(parse(torn))
        check(False, "torn buffer rejected")
    except (ValueError, json.JSONDecodeError):
        pass
    # The writer drops the tail row whole instead: head + row 0 + tail stays
    # valid JSON and parses to exactly the surviving rows.
    two = ('{"plugins":[{"name":"a","state":"Running","loaded":true,'
           '"faulted":false,"fault_code":0,"widgets":0,"hooks":0,'
           '"quota_used":0,"quota_limit":0,"order_links":""},'
           '{"name":"b","state":"Suspended","loaded":true,'
           '"faulted":false,"fault_code":0,"widgets":1,"hooks":2,'
           '"quota_used":3,"quota_limit":4,'
           '"order_links":"no-spam:plugin/filter:stage=dedupe"}]}')
    check(len(parse(two)) == 2, "two rows valid")
    short = ('{"plugins":[{"name":"a","state":"Running","loaded":true,'
             '"faulted":false,"fault_code":0,"widgets":0,"hooks":0,'
             '"quota_used":0,"quota_limit":0,"order_links":""}]}')
    kept = parse(short)
    check(len(kept) == 1 and kept[0]["name"] == "a",
          "row-atomic prefix keeps whole rows")
    # Wrong-typed values fail in parse with ValueError, never in render.
    bad_rows = [('{"plugins":[{"name":"a","state":"Running","loaded":true,'
                 '"faulted":false,"fault_code":"x","widgets":0,"hooks":0,'
                 '"quota_used":0,"quota_limit":0,"order_links":""}]}'),
                ('{"plugins":[{"name":"a","state":"Running","loaded":true,'
                 '"faulted":false,"fault_code":0,"widgets":"3","hooks":0,'
                 '"quota_used":0,"quota_limit":0,"order_links":""}]}'),
                ('{"plugins":[{"name":"a","state":"Running","loaded":1,'
                 '"faulted":false,"fault_code":0,"widgets":0,"hooks":0,'
                 '"quota_used":0,"quota_limit":0,"order_links":""}]}'),
                ('{"plugins":[{"name":"a","state":"Running","loaded":true,'
                 '"faulted":false,"fault_code":0,"widgets":0,"hooks":0,'
                 '"quota_used":0,"quota_limit":0,"order_links":5}]}')]
    for bad_row in bad_rows:
        try:
            parse(bad_row)
            check(False, f"reject wrong type {bad_row[:60]!r}")
        except ValueError:
            pass
    print("self-test: OK" if failures == 0 else
          f"self-test: {failures} FAILURES")
    return failures


if __name__ == "__main__":
    if "--self-test" in sys.argv[1:]:
        sys.exit(1 if self_test() else 0)
    if len(sys.argv) != 2:
        print("usage: f3n_ps.py DUMP.json | --self-test")
        sys.exit(2)
    with open(sys.argv[1], encoding="utf-8") as f:
        print(render(parse(f.read())), end="")
