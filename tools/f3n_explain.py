#!/usr/bin/env python3
"""SAM-193 groundwork for `f3n explain E1203` (wave 4 owns the real command).

Lookup + page render over the machine registry docs/errors/registry.json:

  python3 tools/f3n_explain.py E1203      # print the error page
  python3 tools/f3n_explain.py --self-test

Unknown codes fail closed with the registry size (no guessing).
"""

from __future__ import annotations

import json
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
REGISTRY = REPO / "docs" / "errors" / "registry.json"


def load_registry(path: Path = REGISTRY) -> dict:
    return json.loads(path.read_text(encoding="utf-8"))


def explain(code: str, repo: Path = REPO) -> str:
    """Render the registry page for `code`; raise KeyError when unknown."""
    doc = load_registry(repo / "docs" / "errors" / "registry.json")
    codes = doc.get("codes", [])
    hit = next((e for e in codes if e.get("code") == code), None)
    if hit is None:
        raise KeyError(f"unknown error code {code} "
                       f"({len(codes)} codes in docs/errors/registry.json)")
    page = repo / hit["page"]
    body = page.read_text(encoding="utf-8").rstrip() + "\n"
    return f"{body}\n  = подробнее: {hit['page']} (раздел SDK: {hit['sdk']})\n"


def self_test() -> None:
    with tempfile.TemporaryDirectory() as td:
        repo = Path(td)
        docs = repo / "docs" / "errors"
        docs.mkdir(parents=True)
        (docs / "registry.json").write_text(json.dumps({
            "version": 1, "retired": [],
            "codes": [{"code": "E1203", "kind": "compile", "title": "units",
                       "sdk": "sdk/include/dota/human_errors.hpp",
                       "page": "docs/errors/E1203.md"}]}), encoding="utf-8")
        (docs / "E1203.md").write_text(
            "# E1203\n## До\nbad\n## После\ngood\n", encoding="utf-8")
        out = explain("E1203", repo)
        assert "## До" in out and "bad" in out, out
        assert "## После" in out and "good" in out, out
        assert "human_errors" in out, out
        try:
            explain("E9999", repo)
        except KeyError as e:
            assert "unknown error code E9999" in str(e), e
        else:
            raise AssertionError("explain must fail closed on unknown codes")
    print("f3n_explain self-test: ok")


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        self_test()
        return 0
    if len(argv) != 1:
        print("usage: python3 tools/f3n_explain.py E1203|--self-test")
        return 2
    try:
        sys.stdout.write(explain(argv[0].strip().upper()))
    except KeyError as e:
        print(f"f3n explain FAIL: {e}")
        return 1
    except FileNotFoundError as e:
        print(f"f3n explain FAIL: registry/page missing: {e.filename}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
