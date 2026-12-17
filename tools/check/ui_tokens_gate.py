#!/usr/bin/env python3
"""SAM-207 (plan v3 B3-11 A-14): no bare pixel constants in plugins/.

Screen-space draw sinks (Render::*/Draw::Text/ui::*/MiniMap::*) take sizes in
density-independent points: every numeric literal in a sink call must be a
typed literal (1200_u, 16_px), a token (ui::Spacing::M, ui::Font::Body(),
ui::Color::Danger) or wrapped in ui::Dp()/ui::Px(). Named constants
(CoolBar::kFontSize) stay allowed: they are reviewable in one place.

Usage:
  python tools/check/ui_tokens_gate.py              # gate over plugins/
  python tools/check/ui_tokens_gate.py --self-test  # the gate must flag its own bad samples
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
SCAN_DIRS = [REPO / "plugins"]
SUFFIXES = {".hpp", ".cpp"}

# Screen-space sinks: numeric args are pixels (dp), never game units.
# mode "all" checks every argument; mode "last" checks only the trailing
# argument (world-space Line3D/Circle3D: radius is game units, but the
# trailing thickness is screen pixels).
SINKS = [
    "Text", "TextSize", "FilledRect", "Circle", "Line2D", "RectOutline",
    "GradientRect", "Arc2D", "Polyline2D", "RoundedProgressRect",
    "ShadowRect", "ShadowCircle", "DrawIcon", "HeroIcon", "AbilityIcon",
    "Image", "ProgressRing", "Triangle", "Dim", "MinimapDot", "DrawCircle",
    "SameLine", "BeginChild", "Button",
]
LAST_ARG_SINKS = ["Line3D", "Circle3D"]
SINK_RES = [
    (name, "last" if name in LAST_ARG_SINKS else "all",
     re.compile(r"(?:^|[^\w:])(?:\w+::)*" + name + r"\s*\("))
    for name in SINKS + LAST_ARG_SINKS
]
# Spans that never carry bare pixels: token/dp wrappers, typed literals,
# semantic colors (channels, not geometry).
EXEMPT_RES = [
    re.compile(r"\b(?:dota::)?ui::(?:Dp|Px|Spacing|Font|Color|Ink)\b[^\n;]*"),
    re.compile(r"\bDp\s*\([^;]*\)"),
    re.compile(r"\bPx\s*\([^;]*\)"),
    re.compile(r"\b(?:dota::)?Color\s*\{[^}]*\}"),
    re.compile(r"\bColor::\w+\s*\([^)]*\)"),
    re.compile(r"\b\d[\w.]*_(?:u|ms|s|pct|px)\b"),
]
NUM_RE = re.compile(r"0x[0-9a-fA-F]+|\b\d+\.?\d*f?\b")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def balance(text: str, open_idx: int) -> int:
    depth = 0
    in_str = None
    i = open_idx
    while i < len(text):
        c = text[i]
        if in_str:
            if c == "\\":
                i += 1
            elif c == in_str:
                in_str = None
        elif c in "\"'":
            in_str = c
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def split_top_args(args: str) -> list:
    parts, depth, cur = [], 0, 0
    in_str = None
    i = 0
    while i < len(args):
        c = args[i]
        if in_str:
            if c == "\\":
                i += 1
            elif c == in_str:
                in_str = None
        elif c in "\"'":
            in_str = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(args[cur:i])
            cur = i + 1
        i += 1
    parts.append(args[cur:])
    return parts


def scan(rel: str, text: str) -> list:
    out = []
    code = strip_comments(text)
    for name, mode, rx in SINK_RES:
        for m in rx.finditer(code):
            open_idx = code.index("(", m.start())
            close_idx = balance(code, open_idx)
            if close_idx < 0:
                continue
            args = code[open_idx + 1: close_idx]
            if mode == "last":
                parts = split_top_args(args)
                args = parts[-1] if parts else ""
            for ex in EXEMPT_RES:
                args = ex.sub(" ", args)
            hit = NUM_RE.search(args)
            if hit:
                line = code.count("\n", 0, m.start()) + 1
                out.append(
                    f"{rel}:{line}: bare pixel literal `{hit.group(0)}` in "
                    f"{m.group(0).strip()}...: use typed literal (16_px), "
                    f"ui::Spacing/ui::Dp(), ui::Font or a named constant "
                    f"(SAM-207 A-14)")
    return out


def files():
    for base in SCAN_DIRS:
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.is_file() and p.suffix in SUFFIXES:
                yield p


def run() -> list:
    problems = []
    for p in files():
        problems += scan(p.relative_to(REPO).as_posix(),
                         p.read_text(encoding="utf-8", errors="replace"))
    return sorted(set(problems))


SELF_BAD = """
#include <dota/services.hpp>
void Draw() {
  Render::FilledRect(a, b, col, 4.0f);
  Render::Text(font_, 14.0f, "hp", pos, col);
  Draw::Text(pos, "x", col, 16.0f);
  Render::Arc2D(c, r, -90.0f, sweep, col, 2.0f);
  Render::Circle(c, 6, col, 1.5f);
  Draw::Line3D(a, b, col, 2.0f);
}
"""

SELF_GOOD = """
#include <dota/services.hpp>
void Draw() {
  Render::FilledRect(a, b, col, ui::Dp(ui::Spacing::S));
  Render::Text(ui::Font::Body(), ui::Dp(14), "hp", pos, ui::Color::Text());
  Draw::Text(pos, "x", col, ui::Dp(16));
  Render::Arc2D(c, r, kStartDeg, sweep, col, ui::Dp(2));
  Render::Circle(c, ui::Dp(6), col, ui::Dp(2));
  Render::Circle3D(c, 1200_u, Color{80, 180, 255, 160}, ui::Dp(2));
  human::MinimapDot(at, ui::Color::Danger(), ui::Spacing::S);
}
"""


def self_test() -> list:
    bad = scan("self/bad.cpp", SELF_BAD)
    good = scan("self/good.cpp", SELF_GOOD)
    errors = []
    if len(bad) != 6:
        errors.append(f"self-test: expected 6 hits in bad sample, got {len(bad)}: {bad}")
    if good:
        errors.append(f"self-test: expected 0 hits in good sample, got {good}")
    return errors


if __name__ == "__main__":
    if "--self-test" in sys.argv:
        errs = self_test()
        if errs:
            print("\n".join(errs))
            sys.exit(1)
        print("ok ui-tokens-gate self-test")
        sys.exit(0)
    problems = run()
    if problems:
        print("\n".join(problems))
        sys.exit(1)
    print("ok ui-tokens-gate: no bare pixel literals in plugins/")
