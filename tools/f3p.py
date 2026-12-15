#!/usr/bin/env python3
"""SAM-175 (plan_v3 K-03/K-08/K-18): .f3p plugin package format, v1.

A `.f3p` file is a zip archive with a fixed layout:

  .f3n.manifest   REQUIRED  JSON manifest (format_version FIRST, then name,
                            version, caps, deps, per-file sha256 map)
  plugin.obj      REQUIRED  COFF object (the plugin image)
  meta/           REQUIRED  non-empty dir (symbols, string maps, tool marker)
  sig             REQUIRED  JSON: package hash + optional author signatures
  rules/          optional  anti-fail / middleware rules (JSON)
  tables/         optional  coefficient tables, test scenes
  locale/         optional  UI strings per language
  assets/         optional  overlay icons, fonts
  CHANGELOG.md    optional  shown on update

Verification order: open zip -> read `.f3n.manifest` -> format_version check
FIRST (unknown version is rejected before anything else) -> required sections
-> per-file sha256 -> package hash -> caps/deps shape -> trust level.

Error codes (each failure carries code + text):
  F3P_01  unknown format version (checked first)
  F3P_02  corrupt package (bad zip, missing section, unknown entry)
  F3P_03  hash mismatch (file or package)
  F3P_04  unknown capability name in the manifest
  F3P_05  invalid manifest (missing field, bad version, optional outside required)

Trust levels (K-18): "catalog" (signed with a project key), "local" (signed
with a user-accepted key), "unsigned" (hash only, installs with a warning).
Signature blobs are validated structurally in v1; cryptographic key
management lands with `f3n` (wave 4) — see the `shortcut` note below and
docs/plugin-authoring.md for the honest boundary (a signature proves origin,
not benign intent).

Usage:
  python3 tools/f3p.py --self-test   # error cases + round-trip, no artifacts
"""

from __future__ import annotations

import hashlib
import json
import sys
import tempfile
import zipfile
from pathlib import Path

FORMAT_VERSION = 1

# shortcut: v1 validates signature presence/shape + key membership, not the
# cryptographic math (no vendored crypto, no keyring yet); full verification
# lands with f3n key management (wave 4). The sha256 hash chain IS verified.
CAP_NAMES = (
    "kCapRaw",
    "kCapIntercept",
    "kCapOverride",
    "kCapFiles",
    "kCapNet",
    "kCapServices",
    "kCapUserOrders",
    "kCapDraw",
    "kCapOrders",
)

# Installer-facing words (the rights card; RU mirror in docs/plugin-authoring.md).
CAP_BLURBS = {
    "kCapRaw": "raw engine memory and hooks (expert only)",
    "kCapIntercept": "middleware on verbs and events",
    "kCapOverride": "override other plugins' actions",
    "kCapFiles": "own files in the plugin folder",
    "kCapNet": "network access",
    "kCapServices": "export services to other plugins",
    "kCapUserOrders": "see and modify the user orders",
    "kCapDraw": "draw in the overlay",
    "kCapOrders": "issue orders to own hero and units",
}

REQUIRED_FILES = (".f3n.manifest", "plugin.obj", "sig")
REQUIRED_DIRS = ("meta/",)
OPTIONAL_DIRS = ("rules/", "tables/", "locale/", "assets/")
OPTIONAL_FILES = ("CHANGELOG.md",)

HONEST_BOUNDARY = (
    "Signing and isolation protect against corruption and substitution, "
    "not against malicious code inside a signed package. Rights are always shown."
)


class F3PError(Exception):
    """Package failure with a stable code (F3P_01..F3P_05) plus text."""

    def __init__(self, code: str, text: str) -> None:
        super().__init__(f"[{code}] {text}")
        self.code = code
        self.text = text


def _sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _load_manifest(src_dir: Path) -> dict:
    raw = src_dir / ".f3n.manifest"
    if not raw.is_file():
        raise F3PError("F3P_02", "corrupt package: missing .f3n.manifest")
    try:
        man = json.loads(raw.read_text(encoding="utf-8"))
    except (ValueError, OSError) as e:
        raise F3PError("F3P_02", f"corrupt package: .f3n.manifest unreadable ({e})")
    if not isinstance(man, dict):
        raise F3PError("F3P_05", "invalid manifest: top-level JSON must be an object")
    return man


def _check_manifest_shape(man: dict) -> None:
    if not isinstance(man.get("name"), str) or not man["name"]:
        raise F3PError("F3P_05", "invalid manifest: missing/empty 'name'")
    ver = man.get("version")
    if (
        not isinstance(ver, str)
        or not ver
        or any(p not in "0123456789." or not p for p in ver.split("."))
        or len(ver.split(".")) > 3
    ):
        raise F3PError("F3P_05", f"invalid manifest: bad 'version' ({ver!r}, want x.y[.z])")
    req = man.get("caps_required", [])
    opt = man.get("caps_optional", [])
    if not isinstance(req, list) or not isinstance(opt, list):
        raise F3PError("F3P_05", "invalid manifest: caps must be name lists")
    for c in req + opt:
        if c not in CAP_NAMES:
            raise F3PError("F3P_04", f"unknown capability in manifest: {c!r}")
    if any(c not in req for c in opt):
        raise F3PError(
            "F3P_05", "invalid manifest: caps_optional outside caps_required"
        )
    deps = man.get("deps", [])
    if not isinstance(deps, list) or any(not isinstance(d, str) or not d for d in deps):
        raise F3PError("F3P_05", "invalid manifest: 'deps' must be a string list")


def _iter_package_files(src_dir: Path) -> list[Path]:
    out: list[Path] = []
    for p in sorted(src_dir.rglob("*")):
        if p.is_file():
            out.append(p.relative_to(src_dir))
    return out


def pack(src_dir: str | Path, out_path: str | Path) -> None:
    """Build a .f3p archive from an author dir (manifest + plugin.obj + ...)."""
    src = Path(src_dir)
    man = _load_manifest(src)
    if man.get("format_version") != FORMAT_VERSION:
        raise F3PError(
            "F3P_01",
            f"unknown format version: {man.get('format_version')!r} (want {FORMAT_VERSION})",
        )
    _check_manifest_shape(man)
    obj = src / "plugin.obj"
    if not obj.is_file() or obj.stat().st_size == 0:
        raise F3PError("F3P_02", "corrupt package: missing/empty plugin.obj")
    meta = src / "meta"
    if not meta.is_dir() or not any(meta.rglob("*")):
        raise F3PError("F3P_02", "corrupt package: meta/ missing or empty")

    files: dict[str, str] = {}
    for rel in _iter_package_files(src):
        posix = rel.as_posix()
        if posix == ".f3n.manifest":
            continue  # hashed after the files map is embedded
        files[posix] = _sha256((src / rel).read_bytes())
    man = dict(man, files=files)
    man_bytes = json.dumps(man, indent=2, sort_keys=True).encode("utf-8")
    package_hash = _sha256(
        "".join(f"{k}:{files[k]}" for k in sorted(files)).encode("utf-8")
    )
    sig = {
        "package_sha256": package_hash,
        "manifest_sha256": _sha256(man_bytes),
        "signatures": man.get("signatures", []),
    }
    if not isinstance(sig["signatures"], list):
        raise F3PError("F3P_05", "invalid manifest: 'signatures' must be a list")
    for s in sig["signatures"]:
        if not isinstance(s, dict) or not s.get("key_id") or not s.get("sig"):
            raise F3PError("F3P_05", "invalid manifest: signature needs key_id + sig")
    sig_bytes = json.dumps(sig, indent=2, sort_keys=True).encode("utf-8")

    out = Path(out_path)
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr(".f3n.manifest", man_bytes)
        z.writestr("sig", sig_bytes)
        for rel in _iter_package_files(src):
            if rel.as_posix() == ".f3n.manifest":
                continue
            z.write(src / rel, rel.as_posix())


def _read_zip(path: Path) -> dict[str, bytes]:
    try:
        z = zipfile.ZipFile(path, "r")
    except (zipfile.BadZipFile, OSError) as e:
        raise F3PError("F3P_02", f"corrupt package: unreadable zip ({e})")
    with z:
        try:
            bad = z.testzip()
        except (zipfile.BadZipFile, OSError) as e:
            raise F3PError("F3P_02", f"corrupt package: zip CRC error ({e})")
        if bad is not None:
            raise F3PError("F3P_02", f"corrupt package: CRC error in {bad!r}")
        try:
            return {n: z.read(n) for n in z.namelist()}
        except (KeyError, zipfile.BadZipFile, OSError) as e:
            raise F3PError("F3P_02", f"corrupt package: cannot list files ({e})")


def verify(
    path: str | Path,
    catalog_keys: tuple[str, ...] = (),
    local_keys: tuple[str, ...] = (),
) -> dict:
    """Verify a .f3p archive. Returns a report; raises F3PError on failure."""
    entries = _read_zip(Path(path))
    if ".f3n.manifest" not in entries:
        raise F3PError("F3P_02", "corrupt package: missing .f3n.manifest")
    try:
        man = json.loads(entries[".f3n.manifest"].decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise F3PError("F3P_02", f"corrupt package: .f3n.manifest unreadable ({e})")
    if not isinstance(man, dict):
        raise F3PError("F3P_05", "invalid manifest: top-level JSON must be an object")
    # Version check first: nothing else is trusted until the version matches.
    if man.get("format_version") != FORMAT_VERSION:
        raise F3PError(
            "F3P_01",
            f"unknown format version: {man.get('format_version')!r} (want {FORMAT_VERSION})",
        )
    _check_manifest_shape(man)
    for req_file in REQUIRED_FILES:
        if req_file not in entries:
            raise F3PError("F3P_02", f"corrupt package: missing {req_file}")
    if not any(n == "meta/" or n.startswith("meta/") for n in entries):
        raise F3PError("F3P_02", "corrupt package: meta/ missing or empty")
    allowed = set(REQUIRED_FILES) | set(OPTIONAL_FILES)
    for n in entries:
        if n in allowed:
            continue
        if n.endswith("/") or any(
            n == d[:-1] or n.startswith(d)
            for d in REQUIRED_DIRS + OPTIONAL_DIRS
        ):
            continue
        raise F3PError("F3P_02", f"corrupt package: unknown entry {n!r}")
    if len(entries.get("plugin.obj", b"")) == 0:
        raise F3PError("F3P_02", "corrupt package: missing/empty plugin.obj")

    want_files = man.get("files")
    if not isinstance(want_files, dict):
        raise F3PError("F3P_05", "invalid manifest: missing 'files' hash map")
    for name, digest in want_files.items():
        if name == ".f3n.manifest":
            continue
        if name not in entries:
            raise F3PError("F3P_03", f"hash mismatch: {name} missing from archive")
        if _sha256(entries[name]) != digest:
            raise F3PError("F3P_03", f"hash mismatch: {name} content differs")
    try:
        sig = json.loads(entries["sig"].decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise F3PError("F3P_02", f"corrupt package: sig unreadable ({e})")
    package_hash = _sha256(
        "".join(f"{k}:{want_files[k]}" for k in sorted(want_files)).encode("utf-8")
    )
    if not isinstance(sig, dict) or sig.get("package_sha256") != package_hash:
        raise F3PError("F3P_03", "hash mismatch: package hash differs")
    if _sha256(entries[".f3n.manifest"]) != sig.get("manifest_sha256"):
        raise F3PError("F3P_03", "hash mismatch: manifest content differs")

    key_ids = [
        s.get("key_id")
        for s in sig.get("signatures", [])
        if isinstance(s, dict) and s.get("key_id")
    ]
    if any(k in catalog_keys for k in key_ids):
        trust = "catalog"
    elif any(k in local_keys for k in key_ids):
        trust = "local"
    else:
        trust = "unsigned"
    return {
        "name": man["name"],
        "version": man["version"],
        "caps_required": man.get("caps_required", []),
        "caps_optional": man.get("caps_optional", []),
        "trust": trust,
        "warning": None
        if trust != "unsigned"
        else "unsigned package: hash verified, author unknown — " + HONEST_BOUNDARY,
    }


def unpack(path: str | Path, dst_dir: str | Path, **keys) -> dict:
    """Verify then extract. Returns the verify() report."""
    report = verify(path, **keys)
    dst = Path(dst_dir)
    dst.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "r") as z:
        z.extractall(dst)
    return report


def _write_author_dir(d: Path, *, caps=("kCapDraw",), extra_cap=None, version=1) -> None:
    man: dict = {
        "format_version": version,
        "name": "probe",
        "version": "1.0.0",
        "caps_required": list(caps),
        "caps_optional": [],
        "deps": [],
    }
    if extra_cap is not None:
        man["caps_required"].append(extra_cap)
    (d / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
    (d / "plugin.obj").write_bytes(b"\x7fCOFF-probe")
    (d / "meta").mkdir()
    (d / "meta" / "tool.json").write_text('{"tool":"f3p-self-test"}', encoding="utf-8")


def self_test() -> int:
    """QA cases: corrupt pkg, bad hash, unknown version, extra cap, round-trip."""
    failures = 0

    def check(cond: bool, label: str) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + label)
        if not cond:
            failures += 1

    def expect_code(fn, code: str, label: str) -> None:
        try:
            fn()
        except F3PError as e:
            check(e.code == code, f"{label} (got {e.code}: {e.text})")
        else:
            check(False, f"{label} (no error raised)")

    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        # Round-trip: pack -> verify -> unpack, byte-identical.
        src = t / "src"
        src.mkdir()
        _write_author_dir(src)
        (src / "tables").mkdir()
        (src / "tables" / "coef.json").write_text("{}", encoding="utf-8")
        pkg = t / "probe.f3p"
        pack(src, pkg)
        rep = verify(pkg)
        check(
            rep["trust"] == "unsigned"
            and rep["name"] == "probe"
            and rep["caps_required"] == ["kCapDraw"]
            and rep["warning"] is not None,
            "round-trip pack/verify/unpack",
        )
        dst = t / "dst"
        rep2 = unpack(pkg, dst)
        check(
            rep2["name"] == "probe"
            and (dst / "plugin.obj").read_bytes() == b"\x7fCOFF-probe",
            "round-trip unpack bytes",
        )
        # Signed levels: catalog vs local.
        src2 = t / "src2"
        src2.mkdir()
        _write_author_dir(src2)
        man = json.loads((src2 / ".f3n.manifest").read_text(encoding="utf-8"))
        man["signatures"] = [{"key_id": "author-1", "algo": "deferred", "sig": "AA=="}]
        (src2 / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
        pkg2 = t / "signed.f3p"
        pack(src2, pkg2)
        check(verify(pkg2, catalog_keys=("author-1",))["trust"] == "catalog", "trust catalog")
        check(verify(pkg2, local_keys=("author-1",))["trust"] == "local", "trust local")
        check(verify(pkg2)["trust"] == "unsigned", "trust unsigned")
        # Corrupt: not a zip.
        (t / "bad.f3p").write_bytes(b"not-a-zip")
        expect_code(lambda: verify(t / "bad.f3p"), "F3P_02", "corrupt zip")
        # Corrupt: missing plugin.obj.
        miss = t / "miss"
        miss.mkdir()
        _write_author_dir(miss)
        (miss / "plugin.obj").unlink()
        expect_code(lambda: pack(miss, t / "miss.f3p"), "F3P_02", "missing plugin.obj")
        # Bad file hash: tamper after pack.
        tamper = t / "tamper.f3p"
        pack(src, tamper)
        entries: dict[str, bytes] = {}
        with zipfile.ZipFile(tamper, "r") as z:
            for n in z.namelist():
                entries[n] = z.read(n)
        entries["tables/coef.json"] = b'{"evil":true}'
        with zipfile.ZipFile(tamper, "w") as z:
            for n, data in entries.items():
                z.writestr(n, data)
        expect_code(lambda: verify(tamper), "F3P_03", "bad file hash")
        # Unknown format version (checked first).
        fut = t / "fut"
        fut.mkdir()
        _write_author_dir(fut, version=99)
        expect_code(lambda: pack(fut, t / "fut.f3p"), "F3P_01", "unknown format version")
        # Extra cap in the manifest.
        xc = t / "xc"
        xc.mkdir()
        _write_author_dir(xc, extra_cap="kCapNope")
        expect_code(lambda: pack(xc, t / "xc.f3p"), "F3P_04", "extra cap in manifest")
    print("self-test: OK" if failures == 0 else f"self-test: {failures} FAILURES")
    return 1 if failures else 0


if __name__ == "__main__":
    if len(sys.argv) == 2 and sys.argv[1] == "--self-test":
        sys.exit(self_test())
    sys.stderr.write("usage: python3 tools/f3p.py --self-test\n")
    sys.exit(2)
