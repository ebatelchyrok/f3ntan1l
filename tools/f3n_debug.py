#!/usr/bin/env python3
"""SAM-217 (plan_v3 B4-3/U-03): `f3n debug` snapshot reader.

Reads the headless JSON snapshots exported by the host
(`FentanylInspectorSnapshotJson`, `FentanylProfilerSnapshotJson`,
`FentanylDebugModulesJson`, `FentanylPluginsPsJson`), validates them, and
prints debugger attach instructions (module base + PDB per module, windbg /
VS commands), the profile summary with 250 ms over-budget marks, and the
debug-overlay state.

Usage:
  python3 tools/f3n_debug.py inspector.json profiler.json modules.json
  python3 tools/f3n_debug.py --self-test
Any subset of files works; each file is auto-detected by its top-level keys
(inspector: plugins+orders, profiler: traceEvents, modules: modules,
ps: plugins only).
"""

import json
import sys


def _is_int(v):
    return isinstance(v, int) and not isinstance(v, bool)


def _is_num(v):
    return isinstance(v, (int, float)) and not isinstance(v, bool)


def _is_hex_base(v):
    # Contract of the host COFF-section exporter: lowercase 0x + 16 hex
    # digits, no embedded NULs or short prefixes.
    if not isinstance(v, str) or len(v) != 18 or not v.startswith("0x"):
        return False
    try:
        int(v, 16)
    except ValueError:
        return False
    return all(c in "0123456789abcdef" for c in v[2:])


def parse_inspector(text):
    """Validate an inspector snapshot; returns the document."""
    doc = json.loads(text)
    if not isinstance(doc, dict):
        raise ValueError("inspector snapshot must be an object")
    for k in ("plugins", "orders", "overlays", "profile"):
        if k not in doc:
            raise ValueError(f"inspector snapshot missing {k!r}")
    if [k for k in doc if k not in
            ("plugins", "orders", "overlays", "profile")]:
        raise ValueError("inspector snapshot carries extra keys")
    if not isinstance(doc["plugins"], list):
        raise ValueError("plugins must be a list")
    for i, p in enumerate(doc["plugins"]):
        if not isinstance(p, dict):
            raise ValueError(f"plugins[{i}] is not an object")
        for k in ("name", "hash", "fields"):
            if k not in p:
                raise ValueError(f"plugins[{i}] missing {k!r}")
        if not isinstance(p["name"], str):
            raise ValueError(f"plugins[{i}].name must be a string")
        if not _is_int(p["hash"]):
            raise ValueError(f"plugins[{i}].hash must be an int")
        if not isinstance(p["fields"], list):
            raise ValueError(f"plugins[{i}].fields must be a list")
        for j, f in enumerate(p["fields"]):
            if not isinstance(f, dict):
                raise ValueError(f"plugins[{i}].fields[{j}] not an object")
            for k in ("name", "kind", "size"):
                if k not in f:
                    raise ValueError(f"field {j} missing {k!r}")
            if not isinstance(f["name"], str):
                raise ValueError(f"field {j}.name must be a string")
            if not _is_int(f["kind"]) or not _is_int(f["size"]):
                raise ValueError(f"field {j}.kind/size must be ints")
    if not isinstance(doc["orders"], list):
        raise ValueError("orders must be a list")
    for i, o in enumerate(doc["orders"]):
        if not isinstance(o, dict):
            raise ValueError(f"orders[{i}] is not an object")
        for k in ("unit", "order", "target", "x", "y", "z", "tag",
                  "game_time"):
            if k not in o:
                raise ValueError(f"orders[{i}] missing {k!r}")
        for k in ("unit", "order", "target", "tag"):
            if not _is_int(o[k]):
                raise ValueError(f"orders[{i}].{k} must be an int")
        for k in ("x", "y", "z", "game_time"):
            if not _is_num(o[k]):
                raise ValueError(f"orders[{i}].{k} must be a number")
    if not isinstance(doc["overlays"], dict) or \
            not isinstance(doc["overlays"].get("enabled"), bool):
        raise ValueError("overlays.enabled must be a bool")
    if not isinstance(doc["profile"], dict):
        raise ValueError("profile must be an object")
    for k in ("total", "over250", "max_ns"):
        if not _is_int(doc["profile"].get(k, None)):
            raise ValueError(f"profile.{k} must be an int")
    return doc


def parse_profiler(text):
    """Validate a profiler snapshot; returns the document."""
    doc = json.loads(text)
    if not isinstance(doc, dict):
        raise ValueError("profiler snapshot must be an object")
    if "profile" not in doc or "traceEvents" not in doc:
        raise ValueError("profiler snapshot missing profile/traceEvents")
    if [k for k in doc if k not in ("profile", "traceEvents")]:
        raise ValueError("profiler snapshot carries extra keys")
    if not isinstance(doc["profile"], dict):
        raise ValueError("profile must be an object")
    for k in ("total", "over250", "max_ns"):
        if not _is_int(doc["profile"].get(k, None)):
            raise ValueError(f"profile.{k} must be an int")
    if "max_name" in doc["profile"] and \
            not isinstance(doc["profile"]["max_name"], str):
        raise ValueError("profile.max_name must be a string")
    if not isinstance(doc["traceEvents"], list):
        raise ValueError("traceEvents must be a list")
    for i, e in enumerate(doc["traceEvents"]):
        if not isinstance(e, dict):
            raise ValueError(f"traceEvents[{i}] is not an object")
        for k in ("name", "ph", "pid", "tid", "ts", "dur"):
            if k not in e:
                raise ValueError(f"traceEvents[{i}] missing {k!r}")
        if not isinstance(e["name"], str):
            raise ValueError(f"traceEvents[{i}].name must be a string")
        if not isinstance(e["ph"], str):
            raise ValueError(f"traceEvents[{i}].ph must be a string")
        if not _is_int(e["pid"]) or not _is_int(e["tid"]):
            raise ValueError(f"traceEvents[{i}].pid/tid must be ints")
        if not _is_num(e["ts"]) or not _is_num(e["dur"]):
            raise ValueError(f"traceEvents[{i}].ts/dur must be numbers")
        if not isinstance(e.get("args", {}), dict):
            raise ValueError(f"traceEvents[{i}].args must be an object")
        if "over250ms" in e["args"] and \
                not isinstance(e["args"]["over250ms"], bool):
            raise ValueError(f"traceEvents[{i}].args.over250ms must be a bool")
    return doc


def parse_modules(text):
    """Validate a debugger section map; returns the module list."""
    doc = json.loads(text)
    if not isinstance(doc, dict) or \
            not isinstance(doc.get("modules"), list):
        raise ValueError("top object must be {\"modules\": [...]}")
    if [k for k in doc if k != "modules"]:
        raise ValueError("top object carries extra keys")
    for i, m in enumerate(doc["modules"]):
        if not isinstance(m, dict):
            raise ValueError(f"modules[{i}] is not an object")
        for k in ("kind", "name", "base", "size", "pdb"):
            if k not in m:
                raise ValueError(f"modules[{i}] missing {k!r}")
        if not isinstance(m["kind"], str) or \
                not isinstance(m["name"], str):
            raise ValueError(f"modules[{i}].kind/name must be strings")
        if not _is_hex_base(m["base"]):
            raise ValueError(f"modules[{i}].base must be 0x + 16 hex digits")
        if not _is_int(m["size"]):
            raise ValueError(f"modules[{i}].size must be an int")
        if not isinstance(m["pdb"], str):
            raise ValueError(f"modules[{i}].pdb must be a string")
    return doc["modules"]


def render_profile(doc):
    prof = doc["profile"]
    lines = [f"zones: {prof['total']} total, "
             f"{prof['over250']} over 250ms, "
             f"max {prof['max_ns'] / 1e6:.1f}ms"]
    over = [e for e in doc["traceEvents"]
            if e.get("args", {}).get("over250ms")]
    for e in over:
        lines.append(f"  OVER {e['name']} tid={e['tid']} "
                     f"dur={e['dur'] / 1000.0:.1f}ms")
    if not over:
        lines.append("  no zone over 250ms")
    lines.append("open the profiler JSON in ui.perfetto.dev for bands")
    return "\n".join(lines) + "\n"


def render_debug(modules):
    lines = []
    if not modules:
        lines.append("no modules loaded; attach the debugger to the game "
                     "process, then load a plugin and re-export")
        return "\n".join(lines) + "\n"
    for m in modules:
        lines.append(f"{m['kind']} {m['name']} base={m['base']} "
                     f"size={m['size']}"
                     + (f" pdb={m['pdb']}" if m["pdb"] else " pdb=<none>"))
    lines.append("")
    lines.append("windbg:")
    lines.append("  .sympath+ <dir-of-the-.pdb>; .reload")
    lines.append("  bp <base>+<rva>   (addresses are base-relative: the map "
                 "above)")
    lines.append("VS: Debug > Attach to Process > game process, set "
                 "Symbol File Locations to the .pdb dir, then break and "
                 "open the async stack (Tasks window shows co_await "
                 "file:line via fn::AsyncStackTrace)")
    return "\n".join(lines) + "\n"


def render_inspector(doc):
    lines = [f"{len(doc['plugins'])} plugin(s), "
             f"{len(doc['orders'])} live order(s), overlays="
             + ("on" if doc["overlays"]["enabled"] else "off")]
    for p in doc["plugins"]:
        lines.append(f"  {p['name']} #{p['hash']:08x} "
                     f"{len(p['fields'])} field(s)")
    for o in doc["orders"]:
        lines.append(f"  order unit={o['unit']} order={o['order']} "
                     f"target={o['target']} t={o['game_time']:.2f}")
    return "\n".join(lines) + "\n"


def detect(text):
    doc = json.loads(text)
    if not isinstance(doc, dict):
        raise ValueError("snapshot must be a JSON object")
    keys = set(doc)
    if keys == {"modules"}:
        return "modules", parse_modules(text)
    if keys == {"profile", "traceEvents"}:
        return "profiler", parse_profiler(text)
    if {"orders", "overlays"} <= keys:
        return "inspector", parse_inspector(text)
    if keys == {"plugins"}:
        from f3n_ps import parse as parse_ps
        return "ps", parse_ps(text)
    raise ValueError(f"unrecognized snapshot keys: {sorted(keys)}")


def self_test():
    failures = 0

    def check(cond, label):
        nonlocal failures
        if not cond:
            print(f"FAIL: {label}")
            failures += 1

    insp = ('{"plugins":[{"name":"lion","hash":123,"fields":['
            '{"name":"node","kind":2,"size":4}]}],'
            '"orders":[{"unit":7,"order":9,"target":8,"x":1.0,"y":2.0,'
            '"z":128.0,"tag":5,"game_time":12.5}],'
            '"overlays":{"enabled":true},'
            '"profile":{"total":3,"over250":1,"max_ns":300000000}}')
    d = parse_inspector(insp)
    check(len(d["plugins"]) == 1 and d["plugins"][0]["name"] == "lion",
          "inspector parse")
    check("lion" in render_inspector(d) and "overlays=on" in
          render_inspector(d), "inspector render")
    prof = ('{"profile":{"total":2,"over250":1,"max_ns":310000000,'
            '"max_name":"think"},"traceEvents":['
            '{"name":"think","cat":"profile","ph":"X","pid":1,"tid":2,'
            '"ts":0.0,"dur":310000.0,"args":{"over250ms":true}},'
            '{"name":"frame","cat":"profile","ph":"X","pid":1,"tid":3,'
            '"ts":1.0,"dur":2000.0,"args":{"over250ms":false}}]}')
    p = parse_profiler(prof)
    out = render_profile(p)
    check("1 over 250ms" in out and "OVER think" in out, "profile render")
    mods = ('{"modules":[{"kind":"coff","name":"lion","base":"0x000000000000'
            '0000","size":4096,"pdb":"c:\\\\pl\\\\lion.pdb"}]}')
    ms = parse_modules(mods)
    check(len(ms) == 1 and ms[0]["base"].startswith("0x"), "modules parse")
    check("lion.pdb" in render_debug(ms) and "windbg" in render_debug(ms),
          "modules render")
    check("no modules loaded" in render_debug([]), "empty modules render")
    kind, _ = detect(prof)
    check(kind == "profiler", "detect profiler")
    kind, _ = detect(mods)
    check(kind == "modules", "detect modules")
    kind, _ = detect(insp)
    check(kind == "inspector", "detect inspector")
    for bad in ('{}', '{"traceEvents":[]}', '{"modules":{}}',
                '{"plugins":[],"orders":[]}',
                '{"plugins":[],"orders":[],"overlays":{},"profile":{}}',
                '{"modules":[{"kind":"coff"}]}', 'not json'):
        try:
            parse_inspector(bad) if "orders" in bad else (
                parse_profiler(bad) if "traceEvents" in bad else
                parse_modules(bad))
            check(False, f"reject {bad!r}")
        except (ValueError, json.JSONDecodeError):
            pass
    # Regression vectors for the SAM-217 exporter fixes: corrupt shapes the
    # old writers could emit must fail closed with ValueError (never reach
    # render arithmetic as TypeError/KeyError).
    for bad, kind in (
        # NUL-padded base (old EmitHex), short base, uppercase base.
        ('{"modules":[{"kind":"coff","name":"m","base":"0x00000000000000'
         '\x00","size":1,"pdb":""}]}', "modules"),
        ('{"modules":[{"kind":"coff","name":"m","base":"0x123","size":1,'
         '"pdb":""}]}', "modules"),
        ('{"modules":[{"kind":"coff","name":"m","base":"0x00000000000000AB",'
         '"size":1,"pdb":""}]}', "modules"),
        # Non-int counters, non-numeric event fields.
        ('{"profile":{"total":"2","over250":0,"max_ns":1},"traceEvents":[]}',
         "profiler"),
        ('{"profile":{"total":1,"over250":true,"max_ns":1},"traceEvents":[]}',
         "profiler"),
        ('{"profile":{"total":1,"over250":0,"max_ns":1},"traceEvents":'
         '[{"name":"z","ph":"X","pid":1,"tid":2,"ts":"0.0","dur":1.0,'
         '"args":{}}]}', "profiler"),
        ('{"profile":{"total":1,"over250":0,"max_ns":1},"traceEvents":'
         '[{"name":"z","ph":"X","pid":1,"tid":2,"ts":0.0,"dur":1.0,'
         '"args":{"over250ms":1}}]}', "profiler"),
        # Non-int order ids, non-numeric order coords.
        ('{"plugins":[],"orders":[{"unit":"7","order":9,"target":8,"x":1.0,'
         '"y":2.0,"z":128.0,"tag":5,"game_time":12.5}],'
         '"overlays":{"enabled":true},'
         '"profile":{"total":0,"over250":0,"max_ns":0}}', "inspector"),
        ('{"plugins":[],"orders":[{"unit":7,"order":9,"target":8,"x":1.0,'
         '"y":2.0,"z":128.0,"tag":true,"game_time":12.5}],'
         '"overlays":{"enabled":true},'
         '"profile":{"total":0,"over250":0,"max_ns":0}}', "inspector"),
    ):
        try:
            (parse_modules if kind == "modules" else
             parse_profiler if kind == "profiler" else
             parse_inspector)(bad)
            check(False, f"reject corrupt {kind}: {bad[:60]!r}")
        except (ValueError, json.JSONDecodeError):
            pass
    print("self-test: OK" if failures == 0 else
          f"self-test: {failures} FAILURES")
    return failures


if __name__ == "__main__":
    if "--self-test" in sys.argv[1:]:
        sys.exit(1 if self_test() else 0)
    if len(sys.argv) < 2 or len(sys.argv) > 4:
        print("usage: f3n_debug.py SNAPSHOT.json [MORE.json ...] | "
              "--self-test")
        sys.exit(2)
    for path in sys.argv[1:]:
        with open(path, encoding="utf-8") as f:
            kind, doc = detect(f.read())
        print(f"== {path} ({kind}) ==")
        if kind == "profiler":
            print(render_profile(doc), end="")
        elif kind == "modules":
            print(render_debug(doc), end="")
        elif kind == "inspector":
            print(render_inspector(doc), end="")
        else:
            from f3n_ps import render as render_ps
            print(render_ps(doc), end="")
