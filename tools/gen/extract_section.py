"""Extract a byte-exact section from the committed domain_ids.gen.hpp.

Mirrors the oracle slice semantics (head/enum asserts identical) so the
converted just *-check gates compare the Rust render against the committed
header instead of a Python oracle render. LF-normalized comparison happens
in the recipes; this tool emits LF.
"""

import argparse
import sys
from pathlib import Path


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--header", type=Path, required=True)
    ap.add_argument("--enum", required=True)
    ap.add_argument("--mode", choices=["first", "single", "triple", "tail"],
                    default="single")
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    text = args.header.read_text(encoding="utf-8", errors="ignore").replace("\r\n", "\n")
    lines = text.split("\n")
    head = next(
        i for i, ln in enumerate(lines) if ln == f"enum class {args.enum} : uint32_t {{"
    )
    if args.mode == "first":
        end = next(i for i, ln in enumerate(lines) if ln == "};")
        chunk = lines[: end + 1]
    else:
        assert lines[head - 2] == "};", lines[head - 2 : head]
        assert lines[head - 1] == "", repr(lines[head - 1])
        if args.mode == "tail":
            chunk = lines[head:]
        else:
            closers = [i for i in range(head + 1, len(lines)) if lines[i] == "};"]
            end = closers[2] if args.mode == "triple" else closers[0]
            chunk = lines[head - 2 : end + 1]
    args.out.write_text("\n".join(chunk), encoding="utf-8")
    print(f"[extract_section] {args.enum}/{args.mode}: {len(chunk)} lines")


if __name__ == "__main__":
    main()
