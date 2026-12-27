#!/usr/bin/env python3
"""SAM-223 (plan_v3 U-24/B4-7): locale completeness gate.

Required keys are the `user.*` / `a11y.*` / `telemetry.*` string literals in
sdk/include/dota/*.hpp (detail/ and generated/ excluded). `locale/en.json`
is the main language and the runtime fallback: a missing key there fails
the gate (CI red). `locale/ru.json` gaps are warnings only: Resolve() falls
back to English and the host journals the miss (see dota/locale.hpp).

Usage:
  python tools/check_locales.py            # gate over the tree
  python tools/check_locales.py --self-test  # synthetic missing-key cases
"""

from __future__ import annotations

import json
import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
SDK_DOTA = REPO / "sdk" / "include" / "dota"
LOCALE_DIR = REPO / "locale"
MAIN_LANG = "en.json"
KEY_RE = re.compile(r'"((?:user|a11y|telemetry)\.[A-Za-z0-9_.]+)"')


def required_keys(sdk_dir: Path = SDK_DOTA) -> set[str]:
    keys: set[str] = set()
    for path in sorted(sdk_dir.rglob("*.hpp")):
        rel = path.relative_to(sdk_dir)
        if rel.parts[0] in ("detail", "generated"):
            continue
        keys |= set(KEY_RE.findall(path.read_text(encoding="utf-8")))
    return keys


def load_lang(locale_dir: Path, name: str) -> dict:
    raw = (locale_dir / name).read_text(encoding="utf-8")
    data = json.loads(raw)
    if not isinstance(data, dict):
        raise ValueError(f"{name}: top-level JSON must be an object")
    for k, v in data.items():
        if not isinstance(v, str) or not v:
            raise ValueError(f"{name}: key {k!r} must map to a non-empty string")
    return data


def check(
    sdk_dir: Path = SDK_DOTA, locale_dir: Path = LOCALE_DIR
) -> tuple[list[str], list[str]]:
    """Return (errors, warnings). Errors fail the gate."""
    errors: list[str] = []
    warnings: list[str] = []
    try:
        required = required_keys(sdk_dir)
    except OSError as e:
        return [f"cannot scan headers: {e}"], []
    if not required:
        return ["no locale keys found in sdk/include/dota"], []
    for name in sorted(p.name for p in locale_dir.glob("*.json")):
        try:
            load_lang(locale_dir, name)
        except (OSError, ValueError, json.JSONDecodeError) as e:
            errors.append(f"{name}: {e}")
    try:
        main = load_lang(locale_dir, MAIN_LANG)
    except (OSError, ValueError, json.JSONDecodeError) as e:
        return [f"{MAIN_LANG}: {e}"], warnings
    missing_main = sorted(k for k in required if k not in main)
    if missing_main:
        errors.append(
            f"{MAIN_LANG}: missing {len(missing_main)} key(s): "
            + ", ".join(missing_main)
        )
    stale = sorted(k for k in main if "." in k and k not in required)
    if stale:
        warnings.append(f"{MAIN_LANG}: {len(stale)} stale key(s): " + ", ".join(stale))
    for path in sorted(locale_dir.glob("*.json")):
        if path.name == MAIN_LANG:
            continue
        try:
            other = load_lang(locale_dir, path.name)
        except (OSError, ValueError, json.JSONDecodeError):
            continue  # already reported above
        missing = sorted(k for k in required if k not in other)
        if missing:
            warnings.append(
                f"{path.name}: missing {len(missing)} key(s), "
                "falls back to English: " + ", ".join(missing)
            )
    return errors, warnings


def _write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def self_test() -> None:
    failures = 0

    def expect(cond: bool, label: str) -> None:
        nonlocal failures
        print(("ok" if cond else "FAIL") + f": {label}")
        if not cond:
            failures += 1

    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        sdk = t / "sdk"
        loc = t / "locale"
        _write(sdk / "a.hpp", 'constexpr std::string_view K() { return "user.cap.orders"; }\n')
        _write(
            loc / "en.json",
            json.dumps({"user.cap.orders": "orders", "user cap bad": "x"}),
        )
        _write(loc / "ru.json", json.dumps({}))
        errs, warns = check(sdk, loc)
        expect(not errs, "full main language passes")
        expect(any("ru.json" in w for w in warns), "ru gap warns, not fails")

        _write(loc / "en.json", json.dumps({}))
        errs, _ = check(sdk, loc)
        expect(
            any("user.cap.orders" in e for e in errs),
            "missing main-language key fails",
        )

        _write(loc / "en.json", "{not json")
        errs, _ = check(sdk, loc)
        expect(any("en.json" in e for e in errs), "broken main json fails")

        _write(
            sdk / "a.hpp",
            'constexpr std::string_view K() { return "user.cap.draw"; }\n',
        )
        _write(
            loc / "en.json",
            json.dumps({"user.cap.draw": "draw", "user.cap.gone": "stale"}),
        )
        errs, warns = check(sdk, loc)
        expect(not errs, "stale key is warning-only")
        expect(any("stale" in w for w in warns), "stale key warned")

    if failures:
        print(f"[SELF-TEST FAILED] failures={failures}")
        sys.exit(1)
    print("[self-test] all cases passed")


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        self_test()
        return 0
    errors, warnings = check()
    for w in warnings:
        print(f"warning: {w}")
    if errors:
        for e in errors:
            print(f"error: {e}")
        print(f"[LOCALES FAILED] errors={len(errors)}")
        return 1
    print(f"[locales] ok: {len(required_keys())} keys covered by {MAIN_LANG}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
