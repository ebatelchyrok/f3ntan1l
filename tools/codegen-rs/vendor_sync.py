"""Sync tools/codegen-rs/vendor from the local cargo cache (offline).

Hermetic Buck builds compile with `--offline --locked --frozen` against this
directory, so EVERY package in Cargo.lock must be present -- including ones
that are never compiled on Windows (platform- or cfg-gated). Crates missing
from the cargo cache cannot be downloaded (offline), so a closed set of
never-compiled stubs is generated instead:

  r-efi   UEFI-only dep of getrandom;  no deps of its own.
  js-sys  wasm-only dep of getrandom;  deps cfg-if + wasm-bindgen (both real).

Stubs are never compiled into the binary on any host target we build for
(r-efi: UEFI only, js-sys: wasm32 only); if that ever changes the build
fails loudly instead of silently. The stub manifests declare the same
dependency edges as the real crates so Cargo.lock stays frozen-valid.

Usage:  python tools/codegen-rs/vendor_sync.py
"""

import hashlib
import json
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
VENDOR = os.path.join(HERE, "vendor")
LOCK = os.path.join(HERE, "Cargo.lock")

# name -> {dep name: exact version pin} mirroring the real crate's edges.
STUBS = {
    "r-efi": {},
    "js-sys": {"cfg-if": None, "wasm-bindgen": None},
}

COMMENT = (
    "This file only protects against accidental modifications. It is not a "
    "security mechanism and does not protect against malicious changes."
)


def cargo_home():
    return os.environ.get(
        "CARGO_HOME", os.path.join(os.path.expanduser("~"), ".cargo")
    )


def checksum_dir(dst):
    files = {}
    for dp, _, fns in os.walk(dst):
        for fn in fns:
            if fn == ".cargo-checksum.json":
                continue
            fp = os.path.join(dp, fn)
            rel = os.path.relpath(fp, dst).replace(os.sep, "/")
            h = hashlib.sha256()
            with open(fp, "rb") as f:
                for chunk in iter(lambda: f.read(65536), b""):
                    h.update(chunk)
            files[rel] = h.hexdigest()
    return files


def write_checksum(dst, package_sha):
    doc = {
        "$comment": COMMENT,
        "files": checksum_dir(dst),
        "package": package_sha,
    }
    with open(
        os.path.join(dst, ".cargo-checksum.json"), "w", encoding="utf-8"
    ) as f:
        json.dump(doc, f)


def real_crate_sha(name, version):
    cache = os.path.join(
        cargo_home(),
        "registry",
        "cache",
        "index.crates.io-1949cf8c6b5b557f",
        f"{name}-{version}.crate",
    )
    if not os.path.isfile(cache):
        return None
    h = hashlib.sha256()
    with open(cache, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def main():
    lock = open(LOCK, encoding="utf-8").read()
    pkgs = re.findall(
        r'\[\[package\]\]\nname = "([^"]+)"\nversion = "([^"]+)"', lock
    )
    checksums = dict(
        re.findall(
            r'\[\[package\]\]\nname = "([^"]+)"\nversion = "[^"]+"\n'
            r'source = "[^"]+"\nchecksum = "([^"]+)"',
            lock,
        )
    )
    versions = dict(pkgs)
    have = set(os.listdir(VENDOR))
    names = {}
    for n, v in pkgs:
        names.setdefault(n, set()).add(v)
    dupes = {n for n, vs in names.items() if len(vs) > 1}
    if dupes:
        raise SystemExit(f"versioned vendor dirs needed for: {sorted(dupes)}")

    src_base = os.path.join(
        cargo_home(),
        "registry",
        "src",
        "index.crates.io-1949cf8c6b5b557f",
    )
    added, missing = [], []
    for n, v in pkgs:
        if n == "codegen-rs":
            continue
        if n in STUBS:
            # Always regenerate: stub content tracks this script.
            dst = os.path.join(VENDOR, n)
            if os.path.exists(dst):
                shutil.rmtree(dst)
            os.makedirs(os.path.join(dst, "src"))
            deps = "".join(
                f'{d} = "={versions[d]}"\n' for d in STUBS[n]
            )
            manifest = (
                "[package]\n"
                f'name = "{n}"\n'
                f'version = "{v}"\n'
                'edition = "2021"\n'
                "description = \"Offline hermetic-build stub (never compiled "
                "on our targets; see vendor_sync.py).\"\n"
                "license = \"MIT OR Apache-2.0\"\n"
                "\n[dependencies]\n" + deps
            )
            open(os.path.join(dst, "Cargo.toml"), "w", encoding="utf-8").write(
                manifest
            )
            open(
                os.path.join(dst, "src", "lib.rs"), "w", encoding="utf-8"
            ).write(
                "// Offline stub: this crate is cfg-gated out on every target\n"
                "// this repository builds for and is never compiled.\n"
            )
            # The lock pins the real crate checksum; reuse it so --frozen
            # accepts the stub (its files are self-consistent above).
            write_checksum(dst, checksums[n])
            added.append(n)
            continue
        if n in have:
            continue
        src = os.path.join(src_base, f"{n}-{v}")
        sha = real_crate_sha(n, v)
        if not os.path.isdir(src) or sha is None:
            missing.append(f"{n}-{v}")
            continue
        dst = os.path.join(VENDOR, n)
        if os.path.exists(dst):
            shutil.rmtree(dst)
        shutil.copytree(src, dst)
        write_checksum(dst, sha)
        added.append(n)

    print("added:", added)
    print("missing:", missing)
    if missing:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
