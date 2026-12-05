"""CI-вход аудита COFF .obj на externals вне whitelist (SAM-70).

Переиспользует load_safe_coff_externals/audit_coff_obj из
verify_sdk_production.py 1:1 — тот же оракул, что и локальный `just verify`,
но как отдельный чек без полной пересборки //... и прогона сьютов.

Использование (из корня репозитория):
  buck2 build //tests:test_omni_plugin_obj ... --show-output > show.txt
  python tools/ci/obj_audit.py --show-output show.txt
"""

import argparse
import os
import sys

sys.path.insert(
    0,
    os.path.join(
        ".agents", "skills", "fentanyl-sdk-engineering", "scripts"
    ),
)

import verify_sdk_production as v


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Audit built COFF .obj files against the safe-external whitelist."
    )
    ap.add_argument(
        "--show-output",
        required=True,
        help="file with `buck2 build --show-output` stdout",
    )
    args = ap.parse_args()

    repo = v.find_repo_root()
    safe = v.load_safe_coff_externals(repo / "host" / "src" / "coff_loader.cpp")
    print(f"[obj-audit] whitelist entries: {len(safe)}")

    with open(args.show_output, encoding="utf-8") as f:
        outputs = v.parse_show_output(f.read(), repo)
    obj_targets = sorted(
        t for t in outputs if ":" in t and t.split(":", 1)[1].endswith("_obj")
    )
    if not obj_targets:
        print("[obj-audit] ERROR: no *_obj targets in buck --show-output")
        return 1

    failed = False
    for t in obj_targets:
        p = v.pick_output(outputs, t, ".obj")
        errs = v.audit_coff_obj(p, safe)
        if errs:
            failed = True
            print(f"[obj-audit] FAIL {t} ({p}): " + "; ".join(errs))
        else:
            print(f"[obj-audit] OK {t} ({p.name})")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
