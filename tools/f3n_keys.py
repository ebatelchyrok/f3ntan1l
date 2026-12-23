#!/usr/bin/env python3
"""SAM-224 (plan_v3 B4-8/U-27/K-18/Z-05): ed25519 ключи и подписи пакетов.

Stdlib only (hashlib/hmac/os/json): никакого вендорного крипто и внешних
зависимостей. Подписывается package_sha256 пакета .f3p (покрывает все файлы,
см. tools/f3p.py) — подмена любого байта ломает и хеш, и подпись.

Файлы ключей (JSON):
  приватный: {"key_id": "...", "seed": "<32 байта hex>", "public": "<32 байта hex>"}
  keyring:    {"keys": {"key_id": "<pub hex>", ...}, "revoked": ["key_id", ...]}

Usage:
  python3 tools/f3n_keys.py --self-test   # векторы RFC 8032 + round-trip, без артефактов
"""

from __future__ import annotations

import hashlib
import hmac
import json
import os
import re
import sys
import tempfile
from pathlib import Path

KEY_ID_RE = re.compile(r"[A-Za-z0-9_.-]{1,64}")

# Параметры кривой ed25519 (RFC 8032, раздел 5.1).
_Q = 2**255 - 19
_L = 2**252 + 27742317777372353535851937790883648493
_D = (-121665 * pow(121666, _Q - 2, _Q)) % _Q
_I = pow(2, (_Q - 1) // 4, _Q)


def _xrecover(y: int) -> int:
    xx = (y * y - 1) * pow(_D * y * y + 1, _Q - 2, _Q) % _Q
    x = pow(xx, (_Q + 3) // 8, _Q)
    if (x * x - xx) % _Q != 0:
        x = (x * _I) % _Q
    return _Q - x if x & 1 else x


_BX = _xrecover((4 * pow(5, _Q - 2, _Q)) % _Q)
_B = (_BX, (4 * pow(5, _Q - 2, _Q)) % _Q)


def _add(p: tuple[int, int], q: tuple[int, int]) -> tuple[int, int]:
    # Кривая -x^2+y^2=1+d*x^2*y^2 (a=-1): y3 со знаком плюс (проверено
    # B+(-B)=0 и L*B=0 в --self-test; с минусом это был бы случай a=+1).
    (x1, y1), (x2, y2) = p, q
    x3 = (x1 * y2 + x2 * y1) * pow(1 + _D * x1 * x2 * y1 * y2, _Q - 2, _Q)
    y3 = (y1 * y2 + x1 * x2) * pow(1 - _D * x1 * x2 * y1 * y2, _Q - 2, _Q)
    return (x3 % _Q, y3 % _Q)


def _mul(p: tuple[int, int], e: int) -> tuple[int, int]:
    x, y = 0, 1  # нейтральный элемент (0, 1)
    while e > 0:
        if e & 1:
            x, y = _add((x, y), p)
        p = _add(p, p)
        e >>= 1
    return (x, y)


def _encode(p: tuple[int, int]) -> bytes:
    x, y = p
    return ((y | ((x & 1) << 255))).to_bytes(32, "little")


def _decode(s: bytes) -> tuple[int, int]:
    if len(s) != 32:
        raise ValueError("bad point length")
    y = int.from_bytes(s, "little") & ((1 << 255) - 1)
    x = _xrecover(y)
    if (x & 1) != ((s[31] >> 7) & 1):
        x = _Q - x
    if (-x * x + y * y - 1 - _D * x * x * y * y) % _Q != 0:
        raise ValueError("point not on curve")
    return (x, y)


def _hint(m: bytes) -> int:
    return int.from_bytes(hashlib.sha512(m).digest(), "little") % _L


def _clamp(h: bytes) -> int:
    a = bytearray(h[:32])
    a[0] &= 248
    a[31] &= 63
    a[31] |= 64
    return int.from_bytes(bytes(a), "little")


def pub_from_seed(seed: bytes) -> bytes:
    """Открытый ключ (32 байта) из seed (32 байта)."""
    if len(seed) != 32:
        raise ValueError("seed must be 32 bytes")
    return _encode(_mul(_B, _clamp(hashlib.sha512(seed).digest())))


def sign(seed: bytes, msg: bytes) -> bytes:
    """Подпись (64 байта) сообщения msg ключом seed. Детерминирована (RFC 8032)."""
    if len(seed) != 32:
        raise ValueError("seed must be 32 bytes")
    h = hashlib.sha512(seed).digest()
    r = _hint(h[32:] + msg)
    big_r = _encode(_mul(_B, r))
    big_a = pub_from_seed(seed)
    s = (_hint(big_r + big_a + msg) * _clamp(h) + r) % _L
    return big_r + s.to_bytes(32, "little")


def verify_sig(pub: bytes, msg: bytes, sig: bytes) -> bool:
    """Проверка подписи. Fail closed: любой мусор — False, не исключение."""
    if len(pub) != 32 or len(sig) != 64:
        return False
    try:
        a = _decode(pub)
        r = _decode(sig[:32])
    except ValueError:
        return False
    s = int.from_bytes(sig[32:], "little")
    if s >= _L:
        return False
    lhs = _encode(_mul(_B, s))
    rhs = _encode(_add(r, _mul(a, _hint(sig[:32] + pub + msg))))
    return hmac.compare_digest(lhs, rhs)


def sign_package_hex(seed_hex: str, package_sha256_hex: str) -> str:
    """Подписать package_sha256 пакета; вернуть подпись hex (128 символов)."""
    try:
        seed, digest = bytes.fromhex(seed_hex), bytes.fromhex(package_sha256_hex)
    except ValueError as e:
        raise ValueError(f"bad hex: {e}") from e
    if len(digest) != 32:
        raise ValueError("package_sha256 must be 32 bytes hex")
    return sign(seed, digest).hex()


def verify_package_hex(pub_hex: str, package_sha256_hex: str, sig_hex: str) -> bool:
    """Проверить подпись пакета. Fail closed: мусор — False."""
    try:
        pub, digest, sig = (bytes.fromhex(pub_hex), bytes.fromhex(package_sha256_hex),
                            bytes.fromhex(sig_hex))
    except ValueError:
        return False
    if len(digest) != 32:
        return False
    return verify_sig(pub, digest, sig)


def check_key_id(key_id: str) -> str:
    """Fail closed на имени ключа (путь/пробелы/пустота не проходят)."""
    if not isinstance(key_id, str) or not KEY_ID_RE.fullmatch(key_id):
        raise ValueError(f"bad key id {key_id!r} (want [A-Za-z0-9_.-]{{1,64}})")
    return key_id


def keygen(key_id: str, seed: bytes | None = None) -> dict:
    """Новая пара ключей. seed=None — os.urandom (явный seed только для тестов)."""
    check_key_id(key_id)
    raw = seed if seed is not None else os.urandom(32)
    if len(raw) != 32:
        raise ValueError("seed must be 32 bytes")
    return {"key_id": key_id, "seed": raw.hex(), "public": pub_from_seed(raw).hex()}


def write_private(path: str | Path, key: dict) -> None:
    for f in ("key_id", "seed", "public"):
        if f not in key:
            raise ValueError(f"private key needs {f!r}")
    p = Path(path)
    p.write_text(json.dumps(key, indent=2, sort_keys=True) + "\n",
                 encoding="utf-8")
    os.chmod(p, 0o600)  # seed читает только владелец, независимо от umask


def load_private(path: str | Path) -> dict:
    try:
        key = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise ValueError(f"unreadable private key {path}: {e}") from e
    if not isinstance(key, dict):
        raise ValueError(f"private key {path}: top-level JSON must be an object")
    check_key_id(key.get("key_id", ""))
    try:
        seed = bytes.fromhex(key.get("seed", ""))
        want_pub = bytes.fromhex(key.get("public", "")).hex()
    except ValueError as e:
        raise ValueError(f"private key {path}: bad hex ({e})") from e
    if len(seed) != 32 or pub_from_seed(seed).hex() != want_pub:
        raise ValueError(f"private key {path}: seed/public mismatch")
    return {"key_id": key["key_id"], "seed": seed.hex(), "public": want_pub}


def load_keyring(path: str | Path) -> dict:
    """Keyring: {"keys": {id: pubhex}, "revoked": [id]}. Строгая, fail closed."""
    try:
        raw = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise ValueError(f"unreadable keyring {path}: {e}") from e
    if not isinstance(raw, dict):
        raise ValueError(f"keyring {path}: top-level JSON must be an object")
    keys, revoked = raw.get("keys", {}), raw.get("revoked", [])
    if not isinstance(keys, dict) or not isinstance(revoked, list):
        raise ValueError(f"keyring {path}: want {{'keys': {{id: pubhex}}, 'revoked': [...]}}")
    out: dict[str, str] = {}
    for kid, pub in keys.items():
        check_key_id(kid)
        try:
            raw_pub = bytes.fromhex(pub)
        except ValueError as e:
            raise ValueError(f"keyring {path}: bad hex for {kid!r}") from e
        if len(raw_pub) != 32:
            raise ValueError(f"keyring {path}: public key {kid!r} must be 32 bytes")
        out[kid] = raw_pub.hex()
    for kid in revoked:
        check_key_id(kid)
    return {"keys": out, "revoked": list(revoked)}


def self_test() -> int:
    """Векторы RFC 8032 (§7.1/7.2) + round-trip + fail-closed. Без артефактов."""
    failures = 0

    def check(cond: bool, label: str) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + label)
        if not cond:
            failures += 1

    # TEST 1/2/3 из RFC 8032: seed/pub/sig фиксированы стандартом.
    vectors = [
        ("9d61b19deffd5a60ba844af492ec2cc4"
         "4449c5697b326919703bac031cae7f60",
         "d75a980182b10ab7d54bfed3c964073a"
         "0ee172f3daa62325af021a68f707511a",
         "e5564300c360ac729086e2cc806e828a"
         "84877f1eb8e5d974d873e06522490155"
         "5fb8821590a33bacc61e39701cf9b46b"
         "d25bf5f0595bbe24655141438e7a100b", b""),
        ("4ccd089b28ff96da9db6c346ec114e0f"
         "5b8a319f35aba624da8cf6ed4fb8a6fb",
         "3d4017c3e843895a92b70aa74d1b7ebc"
         "9c982ccf2ec4968cc0cd55f12af4660c",
         "92a009a9f0d4cab8720e820b5f642540"
         "a2b27b5416503f8fb3762223ebdb69da"
         "085ac1e43e15996e458f3613d0f11d8c"
         "387b2eaeb4302aeeb00d291612bb0c00", bytes([0x72])),
        ("c5aa8df43f9f837bedb7442f31dcb7b1"
         "66d38535076f094b85ce3a2e0b4458f7",
         "fc51cd8e6218a1a38da47ed00230f058"
         "0816ed13ba3303ac5deb911548908025",
         "6291d657deec24024827e69c3abe01a3"
         "0ce548a284743a445e3680d7db5ac3ac"
         "18ff9b538d16f290ae67f760984dc659"
         "4a7c15e9716ed28dc027beceea1ec40a", bytes([0xaf, 0x82])),
    ]
    for i, (seed_h, pub_h, sig_h, msg) in enumerate(vectors, 1):
        check(pub_from_seed(bytes.fromhex(seed_h)).hex() == pub_h,
              f"rfc8032-{i}-pub")
        check(sign(bytes.fromhex(seed_h), msg).hex() == sig_h, f"rfc8032-{i}-sig")
        check(verify_sig(bytes.fromhex(pub_h), msg, bytes.fromhex(sig_h)),
              f"rfc8032-{i}-verify")
        check(not verify_sig(bytes.fromhex(pub_h), msg + b"x", bytes.fromhex(sig_h)),
              f"rfc8032-{i}-tamper-msg")
        bad = bytearray.fromhex(sig_h)
        bad[10] ^= 1
        check(not verify_sig(bytes.fromhex(pub_h), msg, bytes(bad)),
              f"rfc8032-{i}-tamper-sig")

    # Групповой закон: нейтрализация и порядок базовой точки (ловит неверный
    # знак в формуле сложения — с a=+1 вместо a=-1 это падает).
    neg_b = ((-_B[0]) % _Q, _B[1])
    check(_add(_B, neg_b) == (0, 1), "group-negation")
    check(_mul(_B, _L) == (0, 1), "group-order")

    with tempfile.TemporaryDirectory() as td:
        t = Path(td)
        key = keygen("project-key")
        check(key["public"] == pub_from_seed(bytes.fromhex(key["seed"])).hex(),
              "keygen-pub-matches-seed")
        write_private(t / "k.json", key)
        back = load_private(t / "k.json")
        check(back == key, "private-roundtrip")
        check(os.stat(t / "k.json").st_mode & 0o777 == 0o600,
              "private-file-0600")
        digest = "ab" * 32
        sig = sign_package_hex(key["seed"], digest)
        check(verify_package_hex(key["public"], digest, sig), "package-roundtrip")
        check(not verify_package_hex(key["public"], "cd" * 32, sig),
              "package-tamper-digest")
        check(not verify_package_hex(key["public"], digest, "00" * 64),
              "package-forged-sig")
        check(not verify_package_hex("zz", digest, sig), "package-bad-hex")
        ring = t / "ring.json"
        ring.write_text(json.dumps({"keys": {"project-key": key["public"]},
                                    "revoked": []}), encoding="utf-8")
        check(load_keyring(ring) == {"keys": {"project-key": key["public"]},
                                     "revoked": []}, "keyring-roundtrip")
        for bad_id in ("", "../x", "a b", "x" * 65):
            try:
                check_key_id(bad_id)
            except ValueError:
                check(True, f"key-id-rejected-{bad_id!r}")
            else:
                check(False, f"key-id-rejected-{bad_id!r}")

    print("f3n_keys --self-test: " + ("OK" if failures == 0 else f"{failures} FAILURES"))
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(self_test() if "--self-test" in sys.argv[1:] else
             (print(__doc__.strip()), 2)[1])
