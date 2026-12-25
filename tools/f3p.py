#!/usr/bin/env python3
"""SAM-175 (plan_v3 K-03/K-08/K-18): .f3p plugin package format, v1.

A `.f3p` file is a zip archive with a fixed layout:

  .f3n.manifest   REQUIRED  JSON manifest (format_version FIRST, then name,
                            version, caps, deps, per-file sha256 map)
  plugin.obj      REQUIRED  COFF object (the plugin image)
  meta/           REQUIRED  non-empty dir (symbols, string maps, tool marker)
  sig             REQUIRED  JSON: package hash + author signatures (structural)
  rules/          optional  anti-fail / middleware rules (JSON)
  tables/         optional  coefficient tables, test scenes
  locale/         optional  UI strings per language
  assets/         optional  overlay icons, fonts
  CHANGELOG.md    optional  shown on update

Verification order: open zip -> read `.f3n.manifest` -> format_version check
FIRST (unknown version is rejected before anything else) -> required sections
-> per-file sha256 (every archive entry must be in the map) -> package hash
-> capability names -> manifest shape -> image/JSON caps link -> trust level.

Error codes (each failure carries code + text):
  F3P_01  unknown format version (checked first)
  F3P_02  corrupt package (bad zip, missing section, unknown entry)
  F3P_03  hash mismatch (file or package)
  F3P_04  unknown capability name in the manifest
  F3P_05  invalid manifest (missing field, bad version, optional outside
          required, deps grammar, image/JSON caps mismatch)

Trust levels (K-18): "catalog" (signed with a project key), "local" (signed
with a user-accepted key), "unsigned" (hash only, installs with a warning).
Signatures are real ed25519 (tools/f3n_keys.py, stdlib only) over the
package hash. `verify` grants "catalog"/"local" ONLY when a signature
checks out against the caller's keyring (`trusted_keys` + membership in
`catalog_keys`/`local_keys`); without the keyring every package reports
"unsigned" with a warning, claimed `key_id` values are listed under
`unverified_signatures` and must be shown to the user as UNVERIFIED claims,
never as proof of origin. Granting trust on a self-proclaimed `key_id`
would let a repackaged forgery (`{"key_id":"project-key","sig":"forged"}`)
pose as trusted — verify refuses to do that. A signature verified with a
key listed in `revoked` is rejected (F3P_05). See
docs/plugin-authoring.md for the honest boundary (a signature proves
origin, not benign intent).

Usage:
  python3 tools/f3p.py --self-test   # error cases + round-trip, no artifacts

Version evolution (SAM-237): format versions, forward migration with a
backup first, and user-facing incompatibility messages live in
tools/formats.py (`probe`/`migrate`/`explain f3p F3P_01`).
"""

from __future__ import annotations

import hashlib
import importlib.util
import json
import struct
import sys
import tempfile
import zipfile
from pathlib import Path

FORMAT_VERSION = 1

# fn::caps bit values (mirror of sdk/include/fn/manifest.hpp; link-checked
# against the plugin.obj image manifest, never hand-edited per package).
_CAP_BITS = {
    "kCapNet": 1 << 3,
    "kCapRaw": 1 << 7,
    "kCapOrders": 1 << 8,
    "kCapUserOrders": 1 << 9,
    "kCapIntercept": 1 << 10,
    "kCapOverride": 1 << 11,
    "kCapDraw": 1 << 12,
    "kCapFiles": 1 << 13,
    "kCapServices": 1 << 14,
}
_KNOWN_MASK = 0
for _b in _CAP_BITS.values():
    _KNOWN_MASK |= _b
# Legacy group bits (dota::coff group mask): tolerated in the image manifest
# for old objects, masked out of the JSON link check (host does the same).
_GROUP_MASK = sum(1 << i for i in range(7))
CAP_NAMES = tuple(_CAP_BITS)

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
# SAM-223 (plan_v3 U-24/B4-7): translation files live in locale/<lang>.json.
# locale/en.json is the main language and the runtime fallback: it must exist
# whenever locale/ is non-empty and must cover every key used by the other
# languages. Partial non-English files are allowed: the SDK Resolve() falls
# back to English and the host journals the miss (see dota/locale.hpp).
LOCALE_FALLBACK = "locale/en.json"

def _ed():
    """Lazy tools/f3n_keys.py (works however f3p itself was imported)."""
    try:
        import f3n_keys as mod  # type: ignore[import-not-found]

        return mod
    except ImportError:
        path = Path(__file__).resolve().parent / "f3n_keys.py"
        spec = importlib.util.spec_from_file_location("f3n_keys", path)
        if spec is None or spec.loader is None:
            raise F3PError("F3P_02", f"corrupt install: sibling {path} missing")
        mod = importlib.util.module_from_spec(spec)
        sys.modules["f3n_keys"] = mod
        spec.loader.exec_module(mod)
        return mod


def _valid_sig(pub_hex: str, package_hash_hex: str, sig_hex: str) -> bool:
    """One ed25519 claim check, fail closed (never raises)."""
    try:
        return _ed().verify_package_hex(pub_hex, package_hash_hex, sig_hex)
    except (ValueError, AttributeError):
        return False


HONEST_BOUNDARY = (
    "Signing and isolation protect against corruption and substitution, "
    "not against malicious code inside a signed package. Rights are always shown."
)
DEFERRED_CRYPTO_NOTE = (
    "no keyring was given, so no signature could be checked "
    "(pass trusted_keys + catalog_keys/local_keys to verify). "
    "Treat claimed key_ids as unverified."
)


def _is_unsafe_name(n: str) -> bool:
    # Fail closed on names that do not survive unpack the same way they
    # hash: `..` escapes the package dir (a future signature over loaded
    # bytes would then diverge from the pinned hash), absolute/drive names
    # and backslashes mean different files per OS.
    if not n or "\\" in n:
        return True
    if n.startswith("/"):
        return True
    if len(n) >= 2 and n[1] == ":":
        return True
    return any(seg == ".." for seg in n.split("/"))


class F3PError(Exception):
    """Package failure with a stable code (F3P_01..F3P_05) plus text."""

    def __init__(self, code: str, text: str) -> None:
        super().__init__(f"[{code}] {text}")
        self.code = code
        self.text = text


def _sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _cap_names(mask: int) -> list[str]:
    return sorted(n for n, b in _CAP_BITS.items() if mask & b)


def _caps_to_mask(names: list) -> int:
    mask = 0
    for n in names:
        mask |= _CAP_BITS[n]
    return mask


def _check_format_version(man: dict) -> None:
    # Strict: bool is a subclass of int in Python, 1.0 == 1 — both must be
    # rejected; only the exact int 1 passes (C++ side reads a JSON number).
    if type(man.get("format_version")) is not int or man.get("format_version") != FORMAT_VERSION:
        raise F3PError(
            "F3P_01",
            f"unknown format version: {man.get('format_version')!r} (want {FORMAT_VERSION})",
        )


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


def _check_caps_shape(man: dict) -> tuple[list, list]:
    # Capability-name check only (F3P_04); shape follows after hashes.
    req = man.get("caps_required", [])
    opt = man.get("caps_optional", [])
    if not isinstance(req, list) or not isinstance(opt, list):
        raise F3PError("F3P_05", "invalid manifest: caps must be name lists")
    for c in req + opt:
        if c not in CAP_NAMES:
            raise F3PError("F3P_04", f"unknown capability in manifest: {c!r}")
    return req, opt


def _is_dep_name(s: str) -> bool:
    # Mirrors fn::detail_manifest::IsDepNameChar (sdk/include/fn/manifest.hpp).
    return len(s) > 0 and all(
        c.isascii() and (c.isalnum() or c in "_.-+") for c in s
    )


def _is_dep_version(s: str) -> bool:
    # Mirrors fn::detail_manifest::IsDepVersion: N[.N[.N]], all digits.
    parts = s.split(".")
    return 1 <= len(parts) <= 3 and all(p.isdigit() and p for p in parts)


def _check_manifest_shape(man: dict, req: list, opt: list) -> None:
    if not isinstance(man.get("name"), str) or not man["name"]:
        raise F3PError("F3P_05", "invalid manifest: missing/empty 'name'")
    ver = man.get("version")
    if (
        not isinstance(ver, str)
        or not ver
        or len(ver.split(".")) > 3
        or not all(p.isdigit() and p for p in ver.split("."))
    ):
        raise F3PError("F3P_05", f"invalid manifest: bad 'version' ({ver!r}, want x.y[.z])")
    if any(c not in req for c in opt):
        raise F3PError(
            "F3P_05", "invalid manifest: caps_optional outside caps_required"
        )
    # SAM-230 (plan_v3 V-03): optional edition pin (fn::kCurrentEdition at
    # pack time). Absent = legacy card; present must be an integer >= 1
    # (a bool is not an edition, even though bool is an int in Python).
    if "edition" in man:
        ed = man["edition"]
        if not isinstance(ed, int) or isinstance(ed, bool) or ed < 1:
            raise F3PError(
                "F3P_05",
                f"invalid manifest: bad 'edition' ({ed!r}, want integer >= 1)",
            )
    deps = man.get("deps", [])
    if not isinstance(deps, list):
        raise F3PError("F3P_05", "invalid manifest: 'deps' must be a string list")
    # Mirrors fn::CheckManifest: comma-separated, empty segments skipped
    # (trailing comma is not an error); each entry is name[>=version].
    for raw_entry in deps:
        if not isinstance(raw_entry, str):
            raise F3PError("F3P_05", "invalid manifest: 'deps' must be a string list")
        for seg in raw_entry.split(","):
            seg = seg.strip(" \t")
            if not seg:
                continue
            name, sep, version = seg.partition(">=")
            if not _is_dep_name(name.strip(" \t")):
                raise F3PError("F3P_05", f"invalid manifest: bad dep name in {seg!r}")
            if sep and not _is_dep_version(version.strip(" \t")):
                raise F3PError("F3P_05", f"invalid manifest: bad dep version in {seg!r}")


def _read_image_caps(obj: bytes) -> tuple[int, int] | None:
    """Read (required, optional) cap masks from plugin.obj COFF exports.

    Parses the stock COFF symbol table for `DotaPluginCaps` /
    `DotaPluginCapsOptional` uint64 exports (the same values the host reads
    from the mapped image). Returns None when the image carries no readable
    manifest exports. Unknown non-group bits are an F3P_05 error; legacy
    group bits are masked out (the host tolerates them the same way).
    """
    if len(obj) < 20:
        return None
    try:
        machine, nsec, _, symptr, nsyms, _, _ = struct.unpack_from("<HHIIIHH", obj, 0)
    except struct.error:
        return None
    if machine not in (0x14C, 0x8664, 0xAA64):
        return None
    if symptr <= 0 or nsyms <= 0:
        return None
    try:
        secs: list[tuple[int, int]] = []
        for i in range(nsec):
            raw_size, raw_ptr = struct.unpack_from("<II", obj, 20 + i * 40 + 16)
            secs.append((raw_size, raw_ptr))
        strtab = symptr + nsyms * 18
        if not (0 < strtab < len(obj)):
            return None
        vals: dict[str, int] = {}
        i = 0
        while i < nsyms:
            base = symptr + i * 18
            if base + 18 > len(obj):
                return None
            raw8 = obj[base : base + 8]
            value, secnum, _typ, cls, aux = struct.unpack_from("<IHHBB", obj, base + 8)
            if raw8[:4] == b"\0\0\0\0":
                (stro,) = struct.unpack("<I", raw8[4:])
                end = obj.find(b"\0", strtab + stro)
                name = obj[strtab + stro : end].decode("ascii", "replace")
            else:
                name = raw8.split(b"\0")[0].decode("ascii", "replace")
            if (
                cls == 2
                and 1 <= secnum <= nsec
                and name in ("DotaPluginCaps", "DotaPluginCapsOptional")
            ):
                raw_size, raw_ptr = secs[secnum - 1]
                if value + 8 <= raw_size and raw_ptr + value + 8 <= len(obj):
                    (v,) = struct.unpack_from("<Q", obj, raw_ptr + value)
                    vals[name] = v
            i += 1 + aux
    except (struct.error, IndexError, UnicodeError):
        return None
    if "DotaPluginCaps" not in vals:
        return None
    req, opt = vals["DotaPluginCaps"], vals.get("DotaPluginCapsOptional", 0)
    unknown = (req | opt) & ~(_KNOWN_MASK | _GROUP_MASK)
    if unknown:
        raise F3PError(
            "F3P_05",
            f"invalid manifest: unknown capability bit in plugin.obj image ({unknown:#x})",
        )
    return req & _KNOWN_MASK, opt & _KNOWN_MASK


def _check_image_link(obj: bytes, req: list, opt: list) -> None:
    """The JSON rights card must match the image manifest exactly.

    A card understating the image would hide real rights from the user;
    a card overstating them asks consent for rights the code never declares.
    """
    img = _read_image_caps(obj)
    if img is None:
        raise F3PError(
            "F3P_05",
            "invalid manifest: plugin.obj has no readable DotaPluginCaps export "
            "(declare constexpr fn::Manifest kManifest + DotaPluginCaps/DotaPluginCapsOptional)",
        )
    img_req, img_opt = _cap_names(img[0]), _cap_names(img[1])
    if img_req != sorted(req) or img_opt != sorted(opt):
        raise F3PError(
            "F3P_05",
            f"invalid manifest: JSON card {sorted(req)}/{sorted(opt)} differs "
            f"from plugin.obj image {img_req}/{img_opt}",
        )


def _iter_package_files(src_dir: Path) -> list[Path]:
    out: list[Path] = []
    for p in sorted(src_dir.rglob("*")):
        if p.is_file():
            out.append(p.relative_to(src_dir))
    return out


def _parse_locale_file(name: str, data: bytes) -> dict[str, str]:
    """Parse one locale/<lang>.json file (string->non-empty-string map)."""
    try:
        obj = json.loads(data.decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise F3PError("F3P_02", f"corrupt package: locale file {name!r} unreadable ({e})")
    if (
        not isinstance(obj, dict)
        or not obj
        or any(
            not isinstance(k, str) or not k or not isinstance(v, str) or not v
            for k, v in obj.items()
        )
    ):
        raise F3PError(
            "F3P_05",
            f"invalid manifest: locale file {name!r} must be a non-empty string->string object",
        )
    return obj


def _check_locales(files: dict[str, bytes]) -> list[str]:
    """Validate locale/*.json entries. Returns fallback warnings.

    Hard rules (raise): en.json missing while locale/ is non-empty, en.json
    missing a key used by another language. Soft: other languages may lag
    behind en.json (warning per file, runtime Resolve falls back + journals).
    """
    loc = {n: d for n, d in files.items() if n.startswith("locale/") and not n.endswith("/")}
    if not loc:
        return []
    if LOCALE_FALLBACK not in loc:
        raise F3PError(
            "F3P_05", "invalid manifest: locale/ without locale/en.json fallback"
        )
    ref = _parse_locale_file(LOCALE_FALLBACK, loc[LOCALE_FALLBACK])
    parsed: dict[str, dict[str, str]] = {}
    for name in sorted(loc):
        if name == LOCALE_FALLBACK:
            continue
        parsed[name] = _parse_locale_file(name, loc[name])
    union: set[str] = set(ref)
    for table in parsed.values():
        union |= set(table)
    missing_en = sorted(union - set(ref))
    if missing_en:
        raise F3PError(
            "F3P_05",
            "invalid manifest: locale/en.json misses keys: " + ", ".join(missing_en),
        )
    warnings = []
    for name in sorted(parsed):
        missing = sorted(union - set(parsed[name]))
        if missing:
            warnings.append(
                f"{name}: missing {len(missing)} key(s), falls back to English: "
                + ", ".join(missing)
            )
    return warnings


def _check_src_layout(src: Path) -> None:
    # Early refusal: anything pack cannot verify must not become a package.
    for p in sorted(src.rglob("*")):
        rel = p.relative_to(src).as_posix()
        if rel in (".f3n.manifest", "sig", "plugin.obj"):
            continue
        if p.is_dir():
            if rel + "/" in REQUIRED_DIRS + OPTIONAL_DIRS or "/" in rel:
                continue
            raise F3PError("F3P_02", f"corrupt package: unknown top-level dir {rel!r}")
        if "/" not in rel:
            if rel not in OPTIONAL_FILES:
                raise F3PError("F3P_02", f"corrupt package: unknown root file {rel!r}")
            continue
        if rel.split("/")[0] + "/" not in REQUIRED_DIRS + OPTIONAL_DIRS:
            raise F3PError("F3P_02", f"corrupt package: unknown entry {rel!r}")


def pack(
    src_dir: str | Path,
    out_path: str | Path,
    sign_with: list[tuple[str, bytes | str]] | None = None,
) -> None:
    """Build a .f3p archive from an author dir (manifest + plugin.obj + ...).

    `sign_with` is [(key_id, seed)] (seed bytes or hex): each key adds a real
    ed25519 signature over the package hash (tools/f3n_keys.py). Without it
    the package ships hash-only ("unsigned"): installable locally with a
    warning, never from the catalog.
    """
    src = Path(src_dir)
    man = _load_manifest(src)
    _check_format_version(man)
    req, opt = _check_caps_shape(man)
    obj = src / "plugin.obj"
    if not obj.is_file() or obj.stat().st_size == 0:
        raise F3PError("F3P_02", "corrupt package: missing/empty plugin.obj")
    meta = src / "meta"
    if not meta.is_dir() or not any(p.is_file() for p in meta.rglob("*")):
        raise F3PError("F3P_02", "corrupt package: meta/ missing or has no files")
    _check_src_layout(src)
    _check_image_link(obj.read_bytes(), req, opt)
    _check_manifest_shape(man, req, opt)
    _check_locales(
        {
            p.relative_to(src).as_posix(): p.read_bytes()
            for p in (src / "locale").rglob("*")
            if p.is_file()
        }
        if (src / "locale").is_dir()
        else {}
    )

    files: dict[str, str] = {}
    for rel in _iter_package_files(src):
        posix = rel.as_posix()
        if posix in (".f3n.manifest", "sig"):
            continue  # manifest hashed below; sig is a build artifact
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
    for key_id, seed in sign_with or []:
        try:
            seed_hex = seed.hex() if isinstance(seed, (bytes, bytearray)) else str(seed)
            _ed().check_key_id(key_id)
            proof = _ed().sign_package_hex(seed_hex, package_hash)
        except ValueError as e:
            raise F3PError("F3P_05", f"invalid manifest: bad signing key ({e})") from e
        sig["signatures"].append({"key_id": key_id, "sig": proof})
    sig_bytes = json.dumps(sig, indent=2, sort_keys=True).encode("utf-8")

    out = Path(out_path)
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr(".f3n.manifest", man_bytes)
        z.writestr("sig", sig_bytes)
        for rel in _iter_package_files(src):
            if rel.as_posix() in (".f3n.manifest", "sig"):
                continue
            z.write(src / rel, rel.as_posix())


def _open_zip(path: Path) -> zipfile.ZipFile:
    try:
        return zipfile.ZipFile(path, "r")
    except (zipfile.BadZipFile, OSError) as e:
        raise F3PError("F3P_02", f"corrupt package: unreadable zip ({e})")


def _read_manifest_entry(z: zipfile.ZipFile) -> tuple[bytes, dict]:
    try:
        raw = z.read(".f3n.manifest")
    except (KeyError, zipfile.BadZipFile, OSError) as e:
        raise F3PError("F3P_02", f"corrupt package: missing .f3n.manifest ({e})")
    try:
        man = json.loads(raw.decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise F3PError("F3P_02", f"corrupt package: .f3n.manifest unreadable ({e})")
    if not isinstance(man, dict):
        raise F3PError("F3P_05", "invalid manifest: top-level JSON must be an object")
    return raw, man


def verify(
    path: str | Path,
    catalog_keys: tuple[str, ...] = (),
    local_keys: tuple[str, ...] = (),
    trusted_keys: dict[str, str] | None = None,
    revoked: tuple[str, ...] | list[str] = (),
) -> dict:
    """Verify a .f3p archive. Returns a report; raises F3PError on failure.

    `trusted_keys` maps key_id -> ed25519 public key hex (the keyring);
    a signature counts only when it checks out against this map AND the
    key_id is a member of `catalog_keys` ("catalog") or `local_keys`
    ("local"). Without the keyring the package is "unsigned" (claims stay
    UNVERIFIED). A verified signature from a `revoked` key_id is rejected
    with F3P_05.
    """
    # NOTE: the manifest entry is read (entry-level CRC enforced) and the
    # version is checked BEFORE the whole-archive CRC sweep, so a future
    # version with a broken body still reports F3P_01, not F3P_02.
    with _open_zip(Path(path)) as z:
        man_raw, man = _read_manifest_entry(z)
        _check_format_version(man)
        try:
            names = z.namelist()
            entries = {n: z.read(n) for n in names}
        except (KeyError, zipfile.BadZipFile, OSError) as e:
            raise F3PError("F3P_02", f"corrupt package: cannot list files ({e})")
        try:
            bad = z.testzip()
        except (zipfile.BadZipFile, OSError) as e:
            raise F3PError("F3P_02", f"corrupt package: zip CRC error ({e})")
        if bad is not None:
            raise F3PError("F3P_02", f"corrupt package: CRC error in {bad!r}")
    # --- F3P_02: required sections, no unknown entries. ---
    for req_file in REQUIRED_FILES:
        if req_file not in entries:
            raise F3PError("F3P_02", f"corrupt package: missing {req_file}")
    content = {
        n: data
        for n, data in entries.items()
        if n not in (".f3n.manifest", "sig") and not n.endswith("/")
    }
    if not any(n.startswith("meta/") for n in content):
        raise F3PError("F3P_02", "corrupt package: meta/ missing or has no files")
    allowed = set(REQUIRED_FILES) | set(OPTIONAL_FILES)
    for n in entries:
        if _is_unsafe_name(n):
            raise F3PError("F3P_02", f"corrupt package: unsafe entry name {n!r}")
        if n in allowed or n.endswith("/"):
            continue
        if any(n == d[:-1] or n.startswith(d) for d in REQUIRED_DIRS + OPTIONAL_DIRS):
            continue
        raise F3PError("F3P_02", f"corrupt package: unknown entry {n!r}")
    if len(entries.get("plugin.obj", b"")) == 0:
        raise F3PError("F3P_02", "corrupt package: missing/empty plugin.obj")

    # --- F3P_03: every archive entry is hash-pinned by the manifest map. ---
    want_files = man.get("files")
    if not isinstance(want_files, dict):
        raise F3PError("F3P_05", "invalid manifest: missing 'files' hash map")
    want_content = {k: v for k, v in want_files.items() if k != ".f3n.manifest"}
    if set(content) != set(want_content):
        only_fs = sorted(set(content) - set(want_content))
        only_map = sorted(set(want_content) - set(content))
        raise F3PError(
            "F3P_03",
            "hash mismatch: archive/map file sets differ "
            f"(unpinned: {only_fs}, missing: {only_map})",
        )
    for name, digest in want_content.items():
        if _sha256(content[name]) != digest:
            raise F3PError("F3P_03", f"hash mismatch: {name} content differs")
    try:
        sig = json.loads(entries["sig"].decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise F3PError("F3P_02", f"corrupt package: sig unreadable ({e})")
    package_hash = _sha256(
        "".join(f"{k}:{want_content[k]}" for k in sorted(want_content)).encode("utf-8")
    )
    if not isinstance(sig, dict) or sig.get("package_sha256") != package_hash:
        raise F3PError("F3P_03", "hash mismatch: package hash differs")
    if _sha256(man_raw) != sig.get("manifest_sha256"):
        raise F3PError("F3P_03", "hash mismatch: manifest content differs")

    # --- F3P_04 / F3P_05: caps names, then manifest shape, then image link. ---
    req, opt = _check_caps_shape(man)
    _check_manifest_shape(man, req, opt)
    _check_image_link(entries["plugin.obj"], req, opt)
    locale_warnings = _check_locales(content)

    # --- Trust: ed25519 over the package hash. Hashes above already pinned
    # every byte, so a repack forgery fails before it reaches this point;
    # still, trust is granted ONLY on a verified signature (never on a
    # self-proclaimed key_id).
    ring = trusted_keys or {}
    revoked_set = set(revoked or ())
    raw_sigs = sig.get("signatures", [])
    if not isinstance(raw_sigs, list):
        raise F3PError("F3P_05", "invalid manifest: 'signatures' must be a list")
    for s in raw_sigs:
        if not isinstance(s, dict) or not s.get("key_id") or not s.get("sig"):
            raise F3PError("F3P_05", "invalid manifest: signature needs key_id + sig")
    claimed = sorted({s["key_id"] for s in raw_sigs if isinstance(s.get("key_id"), str)})
    verified = sorted(
        kid
        for kid in claimed
        if isinstance(ring.get(kid), str)
        and any(
            _valid_sig(ring[kid], package_hash, s["sig"])
            for s in raw_sigs
            if s.get("key_id") == kid and isinstance(s.get("sig"), str)
        )
    )
    for kid in verified:
        if kid in revoked_set:
            raise F3PError("F3P_05", f"revoked signing key: {kid!r}")
    if any(k in catalog_keys for k in verified):
        trust = "catalog"
    elif any(k in local_keys for k in verified):
        trust = "local"
    else:
        trust = "unsigned"
    if trust == "unsigned":
        warning = (
            "unsigned package: hash verified, "
            + HONEST_BOUNDARY
            + " "
            + DEFERRED_CRYPTO_NOTE
        )
        if claimed:
            warning += f" Claimed (UNVERIFIED) signer(s): {', '.join(claimed)}."
        else:
            warning += " Author unknown."
    else:
        by = ", ".join(k for k in verified if k in catalog_keys or k in local_keys)
        warning = f"signed package: signature by {by} ({trust} trust). " + HONEST_BOUNDARY
    return {
        "name": man["name"],
        "version": man["version"],
        "caps_required": req,
        "caps_optional": opt,
        "trust": trust,
        "warning": warning,
        "verified_signatures": verified,
        "unverified_signatures": [k for k in claimed if k not in verified],
        "locale_warnings": locale_warnings,
    }


def unpack(path: str | Path, dst_dir: str | Path, **keys) -> dict:
    """Verify then extract. Returns the verify() report."""
    report = verify(path, **keys)
    dst = Path(dst_dir)
    dst.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "r") as z:
        z.extractall(dst)
    return report


def _synthetic_obj(req_mask: int, opt_mask: int = 0) -> bytes:
    """Minimal AMD64 COFF object with DotaPluginCaps[/Optional] exports.

    Self-test stand-in for a real MSVC-built plugin.obj: two sections
    (.rdata with the two uint64 manifest values, .text with one `ret`),
    a stock symbol table, and a string table for the long export names.
    """
    rdata = struct.pack("<QQ", req_mask, opt_mask)
    text = b"\xc3"
    # Symbol table: section defs (with 1 aux each) + three EXTERNAL symbols
    # (DotaPluginCaps[/Optional] + DotaPluginEntry, the loader audit needs
    # the entry point present). Long names live in the string table
    # (offsets from its start).
    strtab_strings = b"DotaPluginCaps\0DotaPluginCapsOptional\0DotaPluginEntry\0"
    strtab = struct.pack("<I", 4 + len(strtab_strings)) + strtab_strings
    off_caps = 4
    off_opt = 4 + len(b"DotaPluginCaps\0")
    off_entry = 4 + len(b"DotaPluginCaps\0DotaPluginCapsOptional\0")
    syms = b""

    def section_sym(name: bytes, idx: int) -> bytes:
        # 8-byte name, value 0, section idx (1-based), type 0, class STATIC(3), 1 aux
        s = struct.pack("<8sIHHBB", name, 0, idx, 0, 3, 1)
        # Aux: length, relocs, line numbers, checksum, assoc, comdat
        return s + struct.pack("<IHHIIBB", len(rdata) if idx == 1 else len(text), 0, 0, 0, 0, 0, 0)

    def extern_sym(stroff: int, value: int, sec: int) -> bytes:
        return struct.pack("<I", 0) + struct.pack("<I", stroff) + struct.pack(
            "<IHHBB", value, sec, 0x20, 2, 0
        )

    syms += section_sym(b".rdata\0\0", 1)
    syms += section_sym(b".text\0\0\0", 2)
    syms += extern_sym(off_caps, 0, 1)
    syms += extern_sym(off_opt, 8, 1)
    syms += extern_sym(off_entry, 0, 2)
    nsyms = 2 + 2 + 3  # 2 section syms + 2 aux + 3 externs
    nsec = 2
    hdr_size = 20
    sec_size = 40
    symptr = hdr_size + nsec * sec_size
    raw_ptr = symptr + nsyms * 18 + 4 + len(strtab_strings)
    out = struct.pack("<HHIIIHH", 0x8664, nsec, 0, symptr, nsyms, 0, 0)

    def sec_hdr(name: bytes, size: int, ptr: int) -> bytes:
        return struct.pack(
            "<8sIIIIIIHHI", name, 0, 0, size, ptr, 0, 0, 0, 0, 0x40000040
        )

    out += sec_hdr(b".rdata\0\0", len(rdata), raw_ptr)
    out += sec_hdr(b".text\0\0\0", len(text), raw_ptr + len(rdata))
    out += syms
    out += strtab
    out += rdata
    out += text
    return out


def _write_author_dir(
    d: Path, *, caps=("kCapDraw",), extra_cap=None, version=1, obj_caps=None
) -> None:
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
    # Unknown names stay in the JSON so pack reports F3P_04; the synthetic
    # image only carries the known subset.
    req_mask = _caps_to_mask([c for c in man["caps_required"] if c in _CAP_BITS])
    opt_mask = _caps_to_mask([c for c in man["caps_optional"] if c in _CAP_BITS])
    (d / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
    (d / "plugin.obj").write_bytes(
        _synthetic_obj(req_mask, opt_mask) if obj_caps is None else obj_caps
    )
    (d / "meta").mkdir()
    (d / "meta" / "tool.json").write_text('{"tool":"f3p-self-test"}', encoding="utf-8")


def _rezip_with(entries: dict[str, bytes], out: Path) -> None:
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for n, data in entries.items():
            z.writestr(n, data)


def _read_entries(path: Path) -> dict[str, bytes]:
    with zipfile.ZipFile(path, "r") as z:
        return {n: z.read(n) for n in z.namelist()}


def _resign(entries: dict[str, bytes]) -> dict[str, bytes]:
    """Recompute files map + sig for hand-edited entries (self-test only)."""
    content = {n: d for n, d in entries.items() if n not in (".f3n.manifest", "sig")}
    man = json.loads(entries[".f3n.manifest"].decode("utf-8"))
    man["files"] = {k: _sha256(v) for k, v in content.items()}
    man_raw = json.dumps(man, indent=2, sort_keys=True).encode("utf-8")
    sig = json.loads(entries["sig"].decode("utf-8"))
    sig["package_sha256"] = _sha256(
        "".join(f"{k}:{man['files'][k]}" for k in sorted(man["files"])).encode("utf-8")
    )
    sig["manifest_sha256"] = _sha256(man_raw)
    return {
        **entries,
        ".f3n.manifest": man_raw,
        "sig": json.dumps(sig, indent=2, sort_keys=True).encode("utf-8"),
    }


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
        # Round-trip: pack -> verify -> unpack, byte-identical, image linked.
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
            and (dst / "plugin.obj").read_bytes() == (src / "plugin.obj").read_bytes(),
            "round-trip unpack bytes",
        )
        # Deferred signatures NEVER buy trust: even a self-proclaimed
        # project key with a forged blob stays "unsigned" with a warning
        # naming the claim UNVERIFIED (repack-forgery regression probe).
        src2 = t / "src2"
        src2.mkdir()
        _write_author_dir(src2)
        man = json.loads((src2 / ".f3n.manifest").read_text(encoding="utf-8"))
        man["signatures"] = [{"key_id": "project-key", "sig": "forged"}]
        (src2 / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
        pkg2 = t / "signed.f3p"
        pack(src2, pkg2)
        key_variants: list[dict] = [
            {"catalog_keys": ("project-key",)},
            {"local_keys": ("project-key",)},
            {},
        ]
        for keys in key_variants:
            rep_s = verify(pkg2, **keys)
            check(
                rep_s["trust"] == "unsigned"
                and "project-key" in rep_s["warning"]
                and "UNVERIFIED" in rep_s["warning"]
                and rep_s["unverified_signatures"] == ["project-key"],
                f"forged signature stays unsigned ({keys or 'no keys'})",
            )
        # Real signatures (SAM-224): pack(sign_with) + verify with the
        # keyring grants catalog/local; tamper still fails on the hash
        # (F3P_03, signature never masks a substitution); a revoked key
        # fails closed (F3P_05); a stranger's keyring learns nothing.
        ed = _ed()
        author = ed.keygen("author-key")
        src3 = t / "src3"
        src3.mkdir()
        _write_author_dir(src3)
        pkg3 = t / "real.f3p"
        pack(src3, pkg3, sign_with=[("author-key", author["seed"])])
        ring = {"author-key": author["public"]}
        rep_c = verify(pkg3, catalog_keys=("author-key",), trusted_keys=ring)
        check(
            rep_c["trust"] == "catalog"
            and rep_c["verified_signatures"] == ["author-key"],
            "real signature grants catalog",
        )
        rep_l = verify(pkg3, local_keys=("author-key",), trusted_keys=ring)
        check(rep_l["trust"] == "local", "real signature grants local")
        rep_u = verify(pkg3, catalog_keys=("author-key",),
                       trusted_keys={"author-key": ed.keygen("other")["public"]})
        check(rep_u["trust"] == "unsigned", "stranger keyring stays unsigned")
        expect_code(
            lambda: verify(pkg3, catalog_keys=("author-key",),
                           trusted_keys=ring, revoked=("author-key",)),
            "F3P_05",
            "revoked key rejected",
        )
        tamper3 = t / "tamper3.f3p"
        pack(src3, tamper3, sign_with=[("author-key", author["seed"])])
        entries = _read_entries(tamper3)
        entries["meta/tool.json"] = b'{"tool":"evil"}'
        _rezip_with(entries, tamper3)
        expect_code(
            lambda: verify(tamper3, catalog_keys=("author-key",), trusted_keys=ring),
            "F3P_03",
            "signed but substituted package rejected",
        )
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
        entries = _read_entries(tamper)
        entries["tables/coef.json"] = b'{"evil":true}'
        _rezip_with(entries, tamper)
        expect_code(lambda: verify(tamper), "F3P_03", "bad file hash")
        # Unpinned extra file: added under meta/ after pack, hashes of
        # everything else intact — must fail, the map pins every entry.
        evil = t / "evil.f3p"
        pack(src, evil)
        entries = _read_entries(evil)
        entries["meta/evil.dll"] = b"MZ-evil"
        _rezip_with(entries, evil)
        expect_code(lambda: verify(evil), "F3P_03", "unpinned extra file")
        # Version check is FIRST: version 99 + broken CRC still reports F3P_01.
        fut = t / "fut"
        fut.mkdir()
        _write_author_dir(fut, version=99)
        expect_code(lambda: pack(fut, t / "fut.f3p"), "F3P_01", "unknown format version")
        # Strict version: True and 1.0 are not version 1.
        for bad_ver in (True, 1.0, "1"):
            bv = t / f"bv-{bad_ver!r}"
            bv.mkdir()
            _write_author_dir(bv, version=bad_ver)  # type: ignore[arg-type]
            expect_code(
                lambda b=bv: pack(b, t / "bv.f3p"),
                "F3P_01",
                f"strict version {bad_ver!r}",
            )
        # Extra cap in the manifest (unknown name).
        xc = t / "xc"
        xc.mkdir()
        _write_author_dir(xc, extra_cap="kCapNope")
        expect_code(lambda: pack(xc, t / "xc.f3p"), "F3P_04", "extra cap in manifest")
        # Bad deps entry (C++ CheckManifest rejects it too).
        bd = t / "bd"
        bd.mkdir()
        _write_author_dir(bd)
        man = json.loads((bd / ".f3n.manifest").read_text(encoding="utf-8"))
        man["deps"] = ["bad name>=x"]
        (bd / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
        expect_code(lambda: pack(bd, t / "bd.f3p"), "F3P_05", "bad dep name/version")
        # JSON card understating the image: pack refuses (rights hidden).
        low = t / "low"
        low.mkdir()
        both = _CAP_BITS["kCapDraw"] | _CAP_BITS["kCapServices"]
        _write_author_dir(low, caps=("kCapDraw",), obj_caps=_synthetic_obj(both))
        expect_code(
            lambda: pack(low, t / "low.f3p"), "F3P_05", "JSON card understates image"
        )
        # Same mismatch smuggled past pack (re-signed): verify refuses.
        sm = t / "sm.f3p"
        pack(src, sm)
        entries = _read_entries(sm)
        entries["plugin.obj"] = _synthetic_obj(both)
        entries = _resign(entries)
        _rezip_with(entries, sm)
        expect_code(lambda: verify(sm), "F3P_05", "verify catches image/JSON drift")
        # Image optional outside image required (mirror of host E1019):
        # pack refuses even when the JSON card matches the image.
        oor = t / "oor"
        oor.mkdir()
        draw = _CAP_BITS["kCapDraw"]
        svc = _CAP_BITS["kCapServices"]
        man_oor: dict = {
            "format_version": 1,
            "name": "probe",
            "version": "1.0.0",
            "caps_required": ["kCapDraw"],
            "caps_optional": ["kCapServices"],
            "deps": [],
        }
        (oor / ".f3n.manifest").write_text(json.dumps(man_oor), encoding="utf-8")
        (oor / "plugin.obj").write_bytes(_synthetic_obj(draw, svc))
        (oor / "meta").mkdir()
        (oor / "meta" / "tool.json").write_text('{"tool":"f3p-self-test"}', encoding="utf-8")
        expect_code(
            lambda: pack(oor, t / "oor.f3p"), "F3P_05", "image optional outside required"
        )
        # Same shape smuggled past pack (re-signed): verify refuses too.
        oors = t / "oors.f3p"
        pack(src, oors)
        entries = _read_entries(oors)
        entries["plugin.obj"] = _synthetic_obj(draw, svc)
        man_bad = json.loads(entries[".f3n.manifest"].decode("utf-8"))
        man_bad["caps_optional"] = ["kCapServices"]
        entries[".f3n.manifest"] = json.dumps(man_bad).encode("utf-8")
        entries = _resign(entries)
        _rezip_with(entries, oors)
        expect_code(
            lambda: verify(oors), "F3P_05", "verify catches optional outside required"
        )
        # Unknown image bit (mirror of host E1019 unknown-bit): pack refuses.
        ub = t / "ub"
        ub.mkdir()
        _write_author_dir(ub, obj_caps=_synthetic_obj(1 << 40))
        expect_code(lambda: pack(ub, t / "ub.f3p"), "F3P_05", "unknown image bit")
        # Image without manifest exports: pack refuses (nothing to link).
        noimg = t / "noimg"
        noimg.mkdir()
        _write_author_dir(noimg, obj_caps=b"\x7fCOFF-probe")
        expect_code(
            lambda: pack(noimg, t / "noimg.f3p"), "F3P_05", "image without exports"
        )
        # Stray root file: pack refuses early instead of shipping it.
        stray = t / "stray"
        stray.mkdir()
        _write_author_dir(stray)
        (stray / "notes.txt").write_text("hi", encoding="utf-8")
        expect_code(lambda: pack(stray, t / "stray.f3p"), "F3P_02", "stray root file")
        # Traversal: meta/../plugin.obj passes the dir allowlist but escapes
        # on unpack, so loaded bytes could diverge from the pinned hash.
        # Verify refuses the name itself (F3P_02), before any hash check.
        trav = t / "trav.f3p"
        pack(src, trav)
        entries = _read_entries(trav)
        entries["meta/../plugin.obj"] = entries["plugin.obj"]
        _rezip_with(_resign(entries), trav)
        expect_code(lambda: verify(trav), "F3P_02", "dotdot entry name")
        for bad_name in ("/abs.obj", "C:/win.obj", "meta\\back.obj"):
            ab = t / "ab.f3p"
            pack(src, ab)
            entries = _read_entries(ab)
            entries[bad_name] = b"x"
            _rezip_with(_resign(entries), ab)
            expect_code(
                lambda v=ab: verify(v), "F3P_02", f"unsafe name {bad_name!r}"
            )
        # Stale sig in the author dir is ignored, not duplicated.
        (src / "sig").write_bytes(b"stale")
        repack = t / "repack.f3p"
        pack(src, repack)
        rep_r = verify(repack)
        check(rep_r["trust"] == "unsigned", "stale sig ignored")
        # Empty meta/ (dir entry only): verify refuses.
        me = t / "me.f3p"
        pack(src, me)
        entries = _read_entries(me)
        entries = {n: d for n, d in entries.items() if not n.startswith("meta/")}
        entries["meta/"] = b""
        _rezip_with(_resign(entries), me)
        expect_code(lambda: verify(me), "F3P_02", "empty meta/")
        # SAM-223 locales: partial ru packs fine, verify warns with the
        # fallback list (runtime Resolve falls back to English + journals).
        loc = t / "loc"
        loc.mkdir()
        _write_author_dir(loc)
        (loc / "locale").mkdir()
        (loc / "locale" / "en.json").write_text(
            json.dumps({"a.b": "A", "c.d": "C"}), encoding="utf-8"
        )
        (loc / "locale" / "ru.json").write_text(
            json.dumps({"a.b": "A-ru"}), encoding="utf-8"
        )
        lpkg = t / "loc.f3p"
        pack(loc, lpkg)
        rep_l = verify(lpkg)
        check(
            rep_l["locale_warnings"]
            == ["locale/ru.json: missing 1 key(s), falls back to English: c.d"],
            "partial locale warns with fallback list",
        )
        # A key used by ru but missing in en breaks the fallback: pack refuses.
        (loc / "locale" / "ru.json").write_text(
            json.dumps({"a.b": "A-ru", "e.f": "E-ru"}), encoding="utf-8"
        )
        expect_code(
            lambda: pack(loc, t / "loc2.f3p"), "F3P_05", "en.json misses package key"
        )
        # locale/ without en.json: no fallback, pack refuses.
        (loc / "locale" / "en.json").unlink()
        expect_code(
            lambda: pack(loc, t / "loc3.f3p"),
            "F3P_05",
            "locale without en.json fallback",
        )
        # Broken locale json smuggled past pack (re-signed): verify refuses.
        (loc / "locale" / "en.json").write_text(
            json.dumps({"a.b": "A"}), encoding="utf-8"
        )
        (loc / "locale" / "ru.json").write_text(
            json.dumps({"a.b": "A-ru"}), encoding="utf-8"
        )
        lb = t / "lb.f3p"
        pack(loc, lb)
        entries = _read_entries(lb)
        entries["locale/ru.json"] = b"{broken"
        _rezip_with(_resign(entries), lb)
        expect_code(lambda: verify(lb), "F3P_02", "broken locale json")
    print("self-test: OK" if failures == 0 else f"self-test: {failures} FAILURES")
    return 1 if failures else 0


def roundtrip(obj_path: str, host_dll: str | None) -> int:
    """SAM-175 round-2: pack -> verify -> unpack -> LoadPluginEx -> unload.

    The author dir is built from a REAL plugin image: the JSON rights card is
    derived from the image manifest itself (so the image/JSON link passes and
    the card cannot understate the image), then pack -> verify -> unpack must
    reproduce the input bytes exactly. With --host-dll (Windows CI) the
    unpacked copy is additionally loaded into the real host, ticked/drawn and
    unloaded — one chain from package build to unload.
    """
    failures = 0

    def check(cond: bool, label: str) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + label)
        if not cond:
            failures += 1

    obj = Path(obj_path)
    if not obj.is_file() or obj.stat().st_size == 0:
        print(f"FAIL round-trip: no plugin image at {obj}")
        return 1
    img = _read_image_caps(obj.read_bytes())
    if img is None:
        print("FAIL round-trip: image has no readable DotaPluginCaps export")
        return 1
    req_names = _cap_names(img[0])
    opt_names = _cap_names(img[1])
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        src = t / "src"
        src.mkdir()
        man: dict = {
            "format_version": FORMAT_VERSION,
            "name": obj.stem,
            "version": "1.0.0",
            "caps_required": req_names,
            "caps_optional": opt_names,
            "deps": [],
        }
        (src / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
        (src / "plugin.obj").write_bytes(obj.read_bytes())
        (src / "meta").mkdir()
        (src / "meta" / "tool.json").write_text(
            '{"tool":"f3p-roundtrip"}', encoding="utf-8"
        )
        pkg = t / "probe.f3p"
        try:
            pack(src, pkg)
        except F3PError as e:
            print(f"FAIL round-trip pack: {e}")
            return 1
        try:
            rep = verify(pkg)
        except F3PError as e:
            print(f"FAIL round-trip verify: {e}")
            return 1
        check(
            rep["trust"] == "unsigned" and rep["name"] == obj.stem,
            "round-trip pack/verify",
        )
        dst = t / "dst"
        try:
            unpack(pkg, dst)
        except F3PError as e:
            print(f"FAIL round-trip unpack: {e}")
            return 1
        check(
            (dst / "plugin.obj").read_bytes() == obj.read_bytes(),
            "round-trip unpack bytes identical",
        )
        if host_dll is None:
            print("round-trip: host load skipped (no --host-dll)")
        elif sys.platform != "win32":
            print(
                "FAIL round-trip: host load needs Windows (got %s)" % sys.platform
            )
            return 1
        else:
            import ctypes

            try:
                lib = ctypes.WinDLL(str(host_dll))
                lib.FentanylLoadPluginEx.argtypes = [
                    ctypes.c_wchar_p,
                    ctypes.c_uint64,
                    ctypes.c_size_t,
                ]
                lib.FentanylLoadPluginEx.restype = ctypes.c_bool
                lib.FentanylTick.argtypes = [ctypes.c_uint32, ctypes.c_float]
                lib.FentanylTick.restype = None
                lib.FentanylDraw.argtypes = []
                lib.FentanylDraw.restype = None
                lib.FentanylUnloadAll.argtypes = []
                lib.FentanylUnloadAll.restype = None
                lib.FentanylShutdownHost.argtypes = []
                lib.FentanylShutdownHost.restype = None
                # SAM-178 (plan_v3 K-01): production single load goes through
                # the ordered pipeline (manifests, topo order, per-module
                # grant from the probe's own required caps), never through a
                # direct LoadPluginEx with hand-made caps. The probe declares
                # kCapServices required, so ordered grants it; denial paths
                # are covered by the host suite.
                lib.FentanylLoadPluginsOrdered.argtypes = [
                    ctypes.POINTER(ctypes.c_wchar_p),
                    ctypes.c_size_t,
                ]
                lib.FentanylLoadPluginsOrdered.restype = ctypes.c_bool
                arr = (ctypes.c_wchar_p * 1)(str(dst / "plugin.obj"))
                ok = lib.FentanylLoadPluginsOrdered(arr, 1)
                check(bool(ok), "round-trip host LoadPluginsOrdered(unpacked)")
                if ok:
                    lib.FentanylTick(1, 0.033)
                    lib.FentanylDraw()
                lib.FentanylUnloadAll()
                lib.FentanylShutdownHost()
                check(bool(ok), "round-trip host unload")
            except (OSError, AttributeError) as e:
                print(f"FAIL round-trip host load: {e}")
                return 1
    print("round-trip: OK" if failures == 0 else f"round-trip: {failures} FAILURES")
    return 1 if failures else 0


if __name__ == "__main__":
    if len(sys.argv) == 2 and sys.argv[1] == "--self-test":
        sys.exit(self_test())
    if "--roundtrip" in sys.argv:
        args = sys.argv[1:]
        try:
            obj = args[args.index("--obj") + 1]
        except (ValueError, IndexError):
            sys.stderr.write("usage: python3 tools/f3p.py --roundtrip --obj PATH [--host-dll PATH]\n")
            sys.exit(2)
        dll = None
        if "--host-dll" in args:
            try:
                dll = args[args.index("--host-dll") + 1]
            except IndexError:
                sys.stderr.write("usage: python3 tools/f3p.py --roundtrip --obj PATH [--host-dll PATH]\n")
                sys.exit(2)
        sys.exit(roundtrip(obj, dll))
    sys.stderr.write("usage: python3 tools/f3p.py --self-test | --roundtrip --obj PATH [--host-dll PATH]\n")
    sys.exit(2)
