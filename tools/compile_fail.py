#!/usr/bin/env python3
"""SAM-114: негативный compile-гейт человеческих ошибок SDK.

Каждый файл tests/compile_fail/*.cpp обязан НЕ скомпилироваться, а в выводе
компилятора обязана быть каждая подстрока из его комментариев `// EXPECT:`.
Файл, который скомпилировался, помечается как провал (это же правило —
негативный тест на сам харнесс, см. --self-test).

Использование:
  python tools/compile_fail.py                 # гейт над tests/compile_fail
  python tools/compile_fail.py --self-test    # мета-проверка харнесса
  python tools/compile_fail.py --compiler g++ --dir tests/compile_fail

Компилятор: cl (референс, MSVC) при наличии в PATH, иначе первый из
c++/g++/clang++. Сообщения static_assert ищутся как байты сразу в
нескольких кодировках (консоль Windows может перекодировать кириллицу),
поэтому каждая подсказка начинается с ASCII-кода [SAM114-Exx].
"""

from __future__ import annotations

import argparse
import locale
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
DEFAULT_DIR = REPO / "tests" / "compile_fail"
INCLUDE_DIR = REPO / "sdk" / "include"

_OK = "ok"
_FAIL = "fail"

# Кодировки для поиска подстроки в сыром выводе компилятора: исходники в
# UTF-8, но консоль Windows при перенаправлении может отдать текст в
# системной кодовой странице.
_CODECS = ("utf-8", "cp1251", "cp866")


def parse_expects(path: Path) -> list[str]:
    """Все подстроки из комментариев `// EXPECT:` в начале файла."""
    expects: list[str] = []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        stripped = line.strip()
        if not stripped.startswith("//"):
            if stripped:
                break
            continue
        if "EXPECT:" in stripped:
            expects.append(stripped.split("EXPECT:", 1)[1].strip())
    return expects


def find_compiler(explicit: str | None) -> str | None:
    if explicit:
        return explicit
    for name in ("cl", "c++", "g++", "clang++"):
        found = shutil.which(name)
        if found:
            return found
    return None


def is_msvc(compiler: str) -> bool:
    return Path(compiler).name.lower() in ("cl", "cl.exe")


def base_command(compiler: str, src: Path, obj: Path) -> list[str]:
    if is_msvc(compiler):
        return [
            compiler, "/nologo", "/std:c++20", "/utf-8", "/c",
            str(src), "/I", str(INCLUDE_DIR), "/Fo" + str(obj),
        ]
    return [
        compiler, "-std=c++20", "-fsyntax-only",
        "-I", str(INCLUDE_DIR), str(src),
    ]


def compile_capture(compiler: str, src: Path, workdir: Path) -> tuple[int, bytes]:
    obj = workdir / (src.stem + (".obj" if is_msvc(compiler) else ".o"))
    try:
        proc = subprocess.run(
            base_command(compiler, src, obj),
            cwd=str(REPO),
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            timeout=300,
        )
    except OSError as exc:
        return 127, f"<no compiler: {exc}>".encode()
    return proc.returncode, proc.stdout


def output_contains(raw: bytes, needle: str) -> bool:
    for codec in _CODECS:
        try:
            if needle.encode(codec) in raw:
                return True
        except (UnicodeEncodeError, LookupError):
            continue
    try:
        text = raw.decode(locale.getpreferredencoding(False) or "utf-8", errors="replace")
    except LookupError:
        text = raw.decode("utf-8", errors="replace")
    return needle in text


def decide(expects: list[str], code: int, raw: bytes) -> str:
    """Чистый вердикт по результату компиляции. check_file строит текст поверх."""
    if not expects:
        return _FAIL
    if code == 0:
        return _FAIL
    if code == 127:
        return _FAIL
    return _OK if all(output_contains(raw, e) for e in expects) else _FAIL


def check_file(compiler: str, path: Path, workdir: Path) -> tuple[str, str]:
    """Возвращает (ok|fail, пояснение). Компиляция обязана упасть."""
    expects = parse_expects(path)
    if not expects:
        return _FAIL, f"{path.name}: нет комментария // EXPECT: — добавьте ожидаемую подстроку"
    code, raw = compile_capture(compiler, path, workdir)
    if decide(expects, code, raw) != _OK:
        if code == 0:
            return _FAIL, f"{path.name}: скомпилировался, а должен был упасть (ожидалось: {expects})"
        if code == 127:
            return _FAIL, f"{path.name}: нет компилятора ({raw.decode(errors='replace')})"
        missing = [e for e in expects if not output_contains(raw, e)]
        tail = raw.decode("utf-8", errors="replace")[-2000:]
        return _FAIL, f"{path.name}: в выводе нет {missing}\n{tail}"
    return _OK, f"{path.name}: упал как ожидалось ({', '.join(expects)})"


def run_gate(compiler: str, srcdir: Path) -> int:
    files = sorted(srcdir.glob("*.cpp"))
    if not files:
        print(f"compile-fail: нет *.cpp в {srcdir}")
        return 2
    bad = 0
    with tempfile.TemporaryDirectory(prefix="compile-fail-") as tmp:
        workdir = Path(tmp)
        for path in files:
            status, detail = check_file(compiler, path, workdir)
            print(f"[{status.upper():4}] {detail}")
            if status != _OK:
                bad += 1
    print(f"compile-fail: {len(files) - bad}/{len(files)} негативов зелёные")
    return 1 if bad else 0


def _write_fixture(path: Path, body: str) -> None:
    path.write_text(body, encoding="utf-8")


# Негативный тест на сам харнесс: логика вердиктов проверяется на поддельных
# результатах компиляции (компилятор не нужен), затем — при наличии — на
# настоящих (компилирующийся файл обязан получить FAIL).
def run_self_test(compiler: str | None) -> int:
    failures: list[str] = []

    # Вердикты проверяются через боевую decide(), а не локальный дубликат.
    token = "[SAM114-E01]"
    if decide([token], 0, b"") != _FAIL:
        failures.append("скомпилировавшийся файл не помечен как провал")
    if decide([token], 0, token.encode()) != _FAIL:
        failures.append("скомпилировавшийся файл с токеном в выводе не помечен как провал")
    if decide([token], 1, token.encode()) != _OK:
        failures.append("упавший файл с подсказкой не помечен как успех")
    if decide([token], 1, b"something else") != _FAIL:
        failures.append("упавший файл без подсказки не помечен как провал")
    if decide([], 1, b"") != _FAIL:
        failures.append("файл без EXPECT не помечен как провал")

    if compiler is None:
        print("compile-fail --self-test: нет компилятора, проверена только логика вердиктов")
    else:
        with tempfile.TemporaryDirectory(prefix="compile-fail-self-") as tmp:
            workdir = Path(tmp)
            ok_src = workdir / "selftest_ok.cpp"
            bad_src = workdir / "selftest_bad.cpp"
            _write_fixture(
                ok_src,
                '// EXPECT: [SAM114-E01]\n'
                '#include "dota/human_errors.hpp"\n'
                'void SelfTestOk() { dota::RequireDistance(dota::Distance{}); }\n',
            )
            _write_fixture(
                bad_src,
                '// EXPECT: [SAM114-E01]\n'
                '#include "dota/human_errors.hpp"\n'
                'void SelfTestBad() { dota::RequireDistance(1.0f); }\n',
            )
            ok_status, ok_detail = check_file(compiler, ok_src, workdir)
            bad_status, bad_detail = check_file(compiler, bad_src, workdir)
            print(f"[selftest] ok-файл -> {ok_status}: {ok_detail.splitlines()[0]}")
            print(f"[selftest] bad-файл -> {bad_status}: {bad_detail.splitlines()[0]}")
            if ok_status != _FAIL:
                failures.append("настоящий компилирующийся файл не помечен как провал")
            if bad_status != _OK:
                failures.append("настоящий падающий файл не помечен как успех")

    if failures:
        for f in failures:
            print(f"compile-fail --self-test FAIL: {f}")
        return 1
    print("ok compile-fail --self-test")
    return 0


def _fix_stdio() -> None:
    # Раннер Windows держит консоль в cp1252: печать кириллицы (статусы
    # гейта) роняла бы print с UnicodeEncodeError. Переводим stdout/stderr
    # на UTF-8 с заменой непредставимых символов.
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(encoding="utf-8", errors="replace")
        except Exception:
            pass


def main(argv: list[str]) -> int:
    _fix_stdio()
    parser = argparse.ArgumentParser(description="SAM-114: негативный compile-гейт")
    parser.add_argument("--compiler", default=None, help="компилятор (по умолчанию авто)")
    parser.add_argument("--dir", default=str(DEFAULT_DIR), help="каталог с *.cpp")
    parser.add_argument("--self-test", action="store_true", help="мета-проверка харнесса")
    args = parser.parse_args(argv)

    compiler = find_compiler(args.compiler)
    if args.self_test:
        return run_self_test(compiler)
    if compiler is None:
        print("compile-fail: нет компилятора (cl, c++, g++, clang++)", file=sys.stderr)
        return 2
    print(f"compile-fail: compiler={compiler}")
    return run_gate(compiler, Path(args.dir))


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
