#!/usr/bin/env python3
"""f3n — единая командная строка плагинов Fentanyl (SAM-213, plan_v3 U).

Один вход поверх готовых модулей tools/ (stdlib only, без внешних
зависимостей), чтобы короткий путь «идея → играющий плагин» не требовал
знать пять разных скриптов:

  python3 tools/f3n.py new <имя> --form <форма> --style <стиль>
  python3 tools/f3n.py build --dir <каталог> | --plugin <имя>
  python3 tools/f3n.py test --dir <каталог>
  python3 tools/f3n.py migrate --dir <каталог> [--edition N] [--dry-run]
  python3 tools/f3n.py pack <каталог> <пакет.f3p> [--sign-key ключ.json]
  python3 tools/f3n.py keygen --key-id <id> --out <ключ.json>
  python3 tools/f3n.py publish <пакет.f3p> --index <каталог.json> --location <url|файл>
  python3 tools/f3n.py install <пакет.f3p> | --name <имя> --index <каталог.json>
  python3 tools/f3n.py update <имя> --index <каталог.json>
  python3 tools/f3n.py rollback <имя>
  python3 tools/f3n.py explain <КОД>
  python3 tools/f3n.py doctor [--pkg <пакет.f3p>] [--store <каталог>]
  python3 tools/f3n.py ps --input <снимок.json>
  python3 tools/f3n.py docs --check
  python3 tools/f3n.py watch --src <obj> --dest <obj> [--once] [--run CMD --cycle-out FILE]

Глобальный флаг --json (до или после подкоманды) даёт машинный вывод
для CI. Коды выхода: 0 успех, 1 провал проверки, 2 ошибка использования.
`f3n build` настоящего компилятора не заменяет: в дереве репозитория он
зовёт buck2 (DLL + CRT-free COFF) и гоняет аудит образа над реальным
артефактом, вне дерева — префлайт, синтаксис-компиляция при наличии
тулчейна на PATH и COFF-заглушка с теми же правами (честно помечена
как stub). Каждый образ проверяется по U-02: запретные секции/импорты,
счётчики hostile-cap, лимиты загрузчика, DotaPluginEntry, связь
манифест-образ (тир fn — только метка, не отказ); коды и страницы —
через `f3n explain`.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import difflib
import functools
import importlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import codemod_sam216  # noqa: E402
import f3n_catalog  # noqa: E402
import f3n_explain  # noqa: E402
import f3n_keys  # noqa: E402
import f3n_ps  # noqa: E402
import f3n_watch  # noqa: E402
import f3p  # noqa: E402
import patch_day  # noqa: E402

# Y-04 формы плагина: один манифест, одни права, один COFF-маппинг.
FORMS = (
    "plugin",
    "free",
    "coroutine",
    "systems",
    "reactive",
    "brain",
    "data",
    "features",
    "extension",
    "service",
    "middleware",
)
# Y-03 стили записи: каждый — полноценная форма выражения поведения.
STYLES = (
    "think",
    "script",
    "on",
    "rx",
    "systems",
    "chart",
    "tree",
    "utility",
    "rules",
    "intent",
    "elm",
    "actor",
    "dataflow",
    "constraints",
)
NAME_RE = re.compile(r"[a-z][a-z0-9_]{0,30}")


def _strip_code(text: str, keep_strings: bool = False) -> str:
    """Source without comments (and, by default, string/char literals).

    Naive but sufficient for a linter: line/block comments, quoted
    literals (with escapes) and raw strings are blanked, so a word like
    `throw` inside a comment no longer fails the build. With
    keep_strings=True literals survive (comments still die) — that pass
    feeds only the string-domain-call pattern, so `GetItem("blink")`
    in real code trips AGENTS.md §2 while the same text in a comment
    stays quiet.
    """
    out = list(text)
    n = len(text)
    i = 0

    def blank(a: int, b: int) -> None:
        for k in range(a, min(b, n)):
            if out[k] != "\n":
                out[k] = " "

    while i < n:
        c = text[i]
        nxt = text[i + 1] if i + 1 < n else ""
        if c == "/" and nxt == "/":
            j = text.find("\n", i)
            blank(i, n if j < 0 else j)
            i = n if j < 0 else j
        elif c == "/" and nxt == "*":
            j = text.find("*/", i + 2)
            blank(i, n if j < 0 else j + 2)
            i = n if j < 0 else j + 2
        elif c == "R" and nxt == '"':
            m = re.match(r'R"([^()\s\\]{0,16})\(', text[i:])
            if m:
                term = ")" + m.group(1) + '"'
                j = text.find(term, i + m.end())
                if not keep_strings:
                    blank(i, n if j < 0 else j + len(term))
                i = n if j < 0 else j + len(term)
            else:
                i += 2
        elif c == '"':
            j = i + 1
            while j < n and text[j] != '"':
                j += 2 if text[j] == "\\" else 1
            if not keep_strings:
                blank(i, min(j + 1, n))
            i = min(j + 1, n)
        elif c == "'":
            # C++ digit separator (0x0011'0000u): a quote with a word char
            # on both sides is not a literal, keep it as code.
            prev = text[i - 1] if i > 0 else ""
            nxt = text[i + 1] if i + 1 < n else ""
            if (prev.isalnum() or prev == "_") and (nxt.isalnum() or nxt == "_"):
                i += 1
                continue
            j = i + 1
            while j < n and text[j] != "'":
                j += 2 if text[j] == "\\" else 1
            if not keep_strings:
                blank(i, min(j + 1, n))
            i = min(j + 1, n)
        else:
            i += 1
    return "".join(out)


# Предпроверка исходника (AGENTS.md §2/§3): исключения, RTTI,
# std-контейнеры с дефолтным аллокатором, строковые доменные вызовы.
# Первые три гоняются по коду без комментариев и литералов, последний —
# по коду без комментариев, но С литералами (иначе кавычка в паттерне
# никогда не встретится: _strip_code зануляет литералы вместе с кавычками).
_PREFLIGHT = [
    (re.compile(r"\b(throw|try|catch)\b"), "исключения запрещены (AGENTS.md §3)"),
    (re.compile(r"\b(dynamic_cast|typeid)\b"), "RTTI запрещён (AGENTS.md §3)"),
    (
        re.compile(
            r"\bstd\s*::\s*(vector|string|deque|list|forward_list|map|set|multimap|"
            r"multiset|unordered_map|unordered_set|unordered_multimap|"
            r"unordered_multiset|stack|queue|priority_queue|function)\b"
        ),
        "std-контейнеры запрещены, используйте fn:: (AGENTS.md §3)",
    ),
]
_STR_CALL = (
    re.compile(r'\b(GetItem|GetAbility|GetModifier|Special)\s*\(\s*"'),
    "строковые доменные вызовы запрещены, используйте FNV-1a enum-id (AGENTS.md §2)",
)


# SAM-222 (plan_v3 U-13): каждый пример из документации — тест.
# Гейт `f3n docs --check` (cmd_docs) делает две вещи:
#   1) РЕАЛЬНО компилирует каждый ```cpp блок: clang++/g++ -std=c++20
#      -fsyntax-only -fno-exceptions -fno-rtti по сгенерированному TU с
#      include'ами SDK (dota/dota.hpp, fn/fn.hpp) и `using namespace dota;`.
#      Блок пробуется на глобальном скоупе (классы/функции), а если в нём
#      нет #include — ещё и как тело функции (рецепты-инструкции). Любая
#      ошибка компилятора роняет гейт, какой бы ни была эвристика ниже.
#   2) Прогоняет быстрый статический линтер (_check_docs_dir) как
#      дополнительный фильтр: баланс скобок/запреты AGENTS.md §2/§3,
#      строка-в-число, имена/сигнатуры против real SDK-индекса (rm
#      не заменяет компилятор — компилятор первичен).
# ```cpp — только компилируемые примеры. ```c++ — иллюстрации/эскизы
# будущего API и фрагменты без контекста; их список ЯВНО ограничен
# docs/illustrations.json (файл + точное число блоков + причина), иначе
# гейт падает (_check_docs_illustrations). Для иллюстраций гоняются
# только баланс/запреты/строка-в-число.
# docs/errors/*.md намеренно показывают нарушения и не гейтуются,
# docs/api/*.md генерируются (их свежесть гейтит api_docs); остальные
# подкаталоги docs/ (areas и т.п.) обходятся discovery.
# Исключений для ```cpp по файлам нет; неизвестный ```cpp info-суффикс —
# находка. Полные TU плагинов собирает build-test в CI.
DOCS_EXAMPLE_FILES = (
    "docs/SDK-DESIGN-RU.md",
    "docs/codegen_v4.md",
    "docs/cookbook.md",
    "docs/core-objects.md",
    "docs/dx_quickstart.md",
    "docs/fn_runtime.md",
    "docs/migrate.md",
    "docs/migration_live.md",
    "docs/paradigms.md",
    "docs/plan_v3.md",
    "docs/plugin-authoring.md",
    "docs/sdk_ideal_gap.md",
    "docs/sdk_improvement_plan.md",
    "docs/sdk_native_api_design.md",
    "docs/sdk_v4_runtime_and_dx.md",
    "docs/systems_graph.md",
    "docs/value_kinds.md",
)


# Подкаталоги docs/, которые гейт примеров не смотрит: docs/api/*.md —
# сгенерированные страницы (их свежесть гейтит api_docs), docs/errors/*.md
# намеренно показывают нарушения (E-коды).
_DOCS_EXAMPLE_SKIP_DIRS = frozenset({"api", "errors"})


def _docs_example_files(root: Path) -> list[str]:
    """Проверяемые docs-файлы: кортеж плюс любой новый docs/**/*.md на диске.

    Жёсткий список один пропущенный файл (исторически — docs/migrate.md)
    уже оставлял вне гейта; любой новый документ с примерами пропускался
    бы так же. Discovery чинит оба случая: кортеж задаёт порядок и ловит
    удалённые файлы (missing-находка), обход всех подкаталогов docs/
    (кроме api/ и errors/) — новые файлы, в т.ч. docs/areas/*.md.
    """
    names = list(DOCS_EXAMPLE_FILES)
    try:
        docs = root / "docs"
        extra = sorted(
            p.relative_to(root).as_posix()
            for p in docs.rglob("*.md")
            if p.relative_to(root).as_posix() not in DOCS_EXAMPLE_FILES
            and p.relative_to(docs).parts[0] not in _DOCS_EXAMPLE_SKIP_DIRS
        )
    except OSError:
        extra = []
    return names + extra


# Единицы измерения со строгими типами (explicit-конструкторы, AGENTS.md §4):
# голый числовой литерал или чужая единица на их месте не компилируется.
_UNITS = frozenset(
    {
        "Distance",
        "Duration",
        "Damage",
        "Mana",
        "Health",
        "Gold",
        "Percent",
        "Speed",
        "Angle",
        "AngleDeg",
    }
)
# Слова, не являющиеся именами для _check_names.
_NAME_KEYWORDS = frozenset(
    {
        "alignas",
        "alignof",
        "and",
        "and_eq",
        "asm",
        "auto",
        "bitand",
        "bitor",
        "bool",
        "break",
        "case",
        "catch",
        "char",
        "char8_t",
        "char16_t",
        "char32_t",
        "class",
        "compl",
        "concept",
        "const",
        "consteval",
        "constexpr",
        "constinit",
        "const_cast",
        "continue",
        "co_await",
        "co_return",
        "co_yield",
        "decltype",
        "default",
        "delete",
        "do",
        "double",
        "dynamic_cast",
        "else",
        "enum",
        "explicit",
        "export",
        "extern",
        "false",
        "float",
        "for",
        "friend",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "mutable",
        "namespace",
        "new",
        "noexcept",
        "not",
        "not_eq",
        "nullptr",
        "operator",
        "or",
        "or_eq",
        "private",
        "protected",
        "public",
        "register",
        "reinterpret_cast",
        "requires",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "static_assert",
        "static_cast",
        "struct",
        "switch",
        "template",
        "this",
        "thread_local",
        "throw",
        "true",
        "try",
        "typedef",
        "typeid",
        "typename",
        "union",
        "unsigned",
        "using",
        "virtual",
        "void",
        "volatile",
        "wchar_t",
        "while",
        "xor",
        "xor_eq",
        "size_t",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "uint64_t",
        "int8_t",
        "int16_t",
        "int32_t",
        "int64_t",
        "uintptr_t",
        "intptr_t",
    }
)
# Фундаментальные типы для позиции типа в объявлении.
_NAME_FUND = frozenset(
    {
        "void",
        "bool",
        "char",
        "int",
        "float",
        "double",
        "auto",
        "size_t",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "uint64_t",
        "int8_t",
        "int16_t",
        "int32_t",
        "int64_t",
        "uintptr_t",
        "intptr_t",
    }
)

_NAME_QUAL_RE = re.compile(r"(?<![A-Za-z0-9_])([A-Za-z_]\w*(?:::\w+)+)")
_NAME_CALL_RE = re.compile(r"(?<![A-Za-z0-9_:.>])([A-Za-z_]\w*)\s*\(")
# Вызовы членов: `me.Foo(`, `p->Foo(`, `a.b.c(` (проверяются по тем же
# символам SDK, а не вырезаются).
_MEMBER_CALL_RE = re.compile(
    r"(?:(?<=[A-Za-z0-9_)\]\}'])\s*\.\s*|->\s*)([A-Za-z_]\w*)\s*\("
)
# Голые использования (не вызовы, не члены, не квалификаторы): `return x;`,
# `x + 1`, размеры массивов. Исключены заранее: ключевые слова, вызовы
# (`(?!\s*\()`), члены (`.`/`->`/`::` слева).
_BARE_USE_RE = re.compile(r"(?<![A-Za-z0-9_:.>])([A-Za-z_]\w*)\b(?!\s*\()")
# Захваты лямбд (с телом) и структурные привязки — объявления имён.
_LAMBDA_RE = re.compile(r"\[([^\]\[]*)\]\s*(?:\([^()]*\)\s*)?\{")
_BIND_RE = re.compile(r"\bauto\s*(?:const\s+)?(?:&\s*)?\[([^\]]+)\]")
# Строковый литерал в числовую/единичную переменную (гоняется по всем
# файлам, а не только по семантическому подмножеству): `int y = "hello"`
# и `Damage d = "hello"` не компилируются одинаково.
_STR_ASSIGN_RE = re.compile(
    r"\b(u?int\d*_t|int|float|double|bool|char|size_t|"
    r"Distance|Duration|Damage|Mana|Health|Gold|Percent|Speed|"
    r"Angle|AngleDeg)\s+\w+\s*[{=]\s*\""
)
_NAME_VAR_RE = re.compile(
    r"(?:^|[;{}(),=])\s*(?:(?:const|constexpr|static|inline|thread_local|"
    r"unsigned|signed|long|short|[A-Z][A-Z0-9_]*)\s+)*"
    r"((?:[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)(?:\s*<[^;{}<>]*>)?)"
    r"((?:\s+[*&]*\s*)|(?:\s*[*&]+\s*))"
    # `(` в lookahead — прямое конструирование `T v(...)`: объявления
    # функций (`Ret f(...)`) отсеиваются по `after == "("` (сканеры
    # объявлений их пропускают, гейт разбирает отдельно).
    r"([A-Za-z_]\w*)\s*(?=[=;,){}\[(])"
)
# Слова, способные начинать объявление (`auto x`, `int n`, `unsigned k`):
# остальное ключевое слово в типовой позиции (`return foo;`) — не объявление.
_DECL_STARTERS = _NAME_FUND | {"unsigned", "signed", "long", "short"}
_NAME_FUNC_PREFIX_RE = re.compile(
    r"(^|[\s,;{}])((?:const\s+)?(?:unsigned\s+)?[\w:]+"
    r"(?:\s*<[^;{}()<>]*>)?\s*[*&]*\s*)$"
)


@functools.lru_cache(maxsize=1)
def _sdk_names():
    """Словарь имён и сигнатур SDK для проверки примеров.

    quals — полные пути функций из api_docs.collect (+ все хвостовые
    суффиксы: `dx::InGame` резолвится как хвост `dota::dx::InGame`);
    types/types_ns — классы/структуры/enum/алиасы с неймспейсами;
    enums — только enum-имена (числовой литерал в enum-параметр и
    присваивание enum в число компилируются, в класс — нет);
    остальное — все идентификаторы заголовков sdk/include + host/include
    (включая generated/ и detail/: примеры вправе их использовать).
    sigs — сверка с настоящими сигнатурами (U-13: существование мало,
    нужна проверка арности и типов литералов): by_qual/by_short отображают
    имя в список (min_args, max_args|None-инф-для-variadic, has_string_param)
    из того же collect(), что кормит кодоген страниц API; rets_by_* —
    множество типов возврата тех же сигнатур (несоответствие объявленному
    типу переменной тоже не компилируется), pk_by_* — виды типов
    параметров по позициям (числовой литерал в единицу/класс/enum ловится
    здесь, а не только строковый).
    Кеш на процесс: индекс читает только заголовки дерева, временные
    каталоги проб self-test его не меняют; исключения не кешируются,
    гейт остаётся fail closed.
    """
    import api_docs as _ad

    quals, qsuffix = set(), set()
    by_qual: dict[str, list] = {}
    by_short: dict[str, list] = {}
    rets_by_qual: dict[str, set] = {}
    rets_by_short: dict[str, set] = {}
    pk_by_qual: dict[str, list] = {}
    pk_by_short: dict[str, list] = {}

    def _take(funcs):
        for _f in funcs:
            quals.add(_f["qual"])
            _segs = _f["qual"].split("::")
            for _k in range(len(_segs)):
                qsuffix.add("::".join(_segs[_k:]))
            _arity = _parse_sig_params(_f["sig"])
            _kinds = _parse_sig_param_kinds(_f["sig"])
            _ret = _ret_head(_f["sig"])
            if _arity is not None:
                by_qual.setdefault(_f["qual"], [])
                if _arity not in by_qual[_f["qual"]]:
                    by_qual[_f["qual"]].append(_arity)
                    pk_by_qual.setdefault(_f["qual"], []).append(_kinds)
                _short = _f["qual"].split("::")[-1]
                by_short.setdefault(_short, [])
                if _arity not in by_short[_short]:
                    by_short[_short].append(_arity)
                    pk_by_short.setdefault(_short, []).append(_kinds)
            rets_by_qual.setdefault(_f["qual"], set()).add(_ret)
            rets_by_short.setdefault(_f["qual"].split("::")[-1], set()).add(_ret)

    for _rel, funcs in _ad.collect().items():
        _take(funcs)
    # Сгенерированные заголовки (abilities/heroes/...) в страницы API не
    # входят, но примеры их вызывают (`abilities::LionFingerOfDeath`):
    # их сигнатуры тоже участвуют в сверке арности.
    for _base in (REPO / "sdk" / "include", REPO / "host" / "include"):
        if not _base.exists():
            continue
        for _path in sorted(_base.rglob("*.hpp")):
            _rel_parts = _path.relative_to(_base).parts
            if "generated" not in _rel_parts or "detail" in _rel_parts:
                continue
            try:
                _take(_ad.parse_file(_path))
            except (OSError, UnicodeDecodeError):
                continue
    types, types_ns, macros, idents = set(), set(), set(), set()
    enums: set[str] = set()
    tmpl_req: set[str] = set()
    for base in (REPO / "sdk" / "include", REPO / "host" / "include"):
        if not base.exists():
            continue
        for path in sorted(base.rglob("*.hpp")):
            try:
                text = path.read_text(encoding="utf-8")
            except (OSError, UnicodeDecodeError):
                continue
            noc = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
            tmpl_req |= _scan_templates(noc)
            ns_stack, depth = [], 0
            for raw in noc.split("\n"):
                code = raw.split("//", 1)[0]
                if not code.strip() or code.strip().startswith("#"):
                    continue
                mns = re.match(r"^\s*namespace\s+([\w:]*)\s*\{", code)
                if mns and "operator" not in code:
                    for seg in mns.group(1).split("::"):
                        if seg:
                            ns_stack.append((seg, depth))
                else:
                    for m in re.finditer(
                        r"(class|struct|enum(?:\s+class|\s+struct)?|"
                        r"union)\s+(\w+)",
                        code,
                    ):
                        kind, name = m.group(1), m.group(2)
                        # `friend class X;` — не вложение X в текущий класс,
                        # такое имя пропускаем. `template <...> class X`
                        # парсим: TYPE_RE уже отделяет шаблонный префикс,
                        # а у шаблонных функций слова class/struct нет.
                        if code.lstrip().startswith("friend"):
                            continue
                        types.add(name)
                        types_ns.add("::".join([n for n, _ in ns_stack] + [name]))
                        if kind.startswith("enum"):
                            enums.add(name)
                    for m in re.finditer(r"using\s+(\w+)\s*=", code):
                        types.add(m.group(1))
                        types_ns.add("::".join([n for n, _ in ns_stack] + [m.group(1)]))
                    # SAM-222 fix: `using buffs::X;` внутри `namespace dota::modifiers`
                    # (канонический неймспейс из tags.hpp) вводит X в dota::modifiers;
                    # парсер классов этого не видит, поэтому регистрируем вручную.
                    # `using namespace`/`using enum`/`using X::X` (наследование
                    # конструкторов) — не типы в текущем неймспейсе, пропускаем.
                    for m in re.finditer(r"using\s+([\w:]+)\s*;", code):
                        target = m.group(1)
                        if target in ("namespace", "enum"):
                            continue
                        segs = target.split("::")
                        if len(segs) < 2 or segs[-1] == segs[-2]:
                            continue
                        types.add(segs[-1])
                        types_ns.add("::".join([n for n, _ in ns_stack] + [segs[-1]]))
                depth += code.count("{") - code.count("}")
                while ns_stack and ns_stack[-1][1] >= depth:
                    ns_stack.pop()
            for m in re.finditer(r"^\s*#\s*define\s+(\w+)", noc, re.M):
                macros.add(m.group(1))
            for m in re.finditer(r"[A-Za-z_]\w*", _strip_code(noc)):
                if m.group(0) not in _NAME_KEYWORDS:
                    idents.add(m.group(0))
    return {
        "quals": quals,
        "qsuffix": qsuffix,
        "types": types,
        "types_ns": types_ns,
        "macros": macros,
        "idents": idents,
        "enums": enums,
        "tmpl_req": tmpl_req,
        "bare_fns": {q.split("::")[-1] for q in quals},
        "sigs": {
            "by_qual": by_qual,
            "by_short": by_short,
            "rets_by_qual": rets_by_qual,
            "rets_by_short": rets_by_short,
            "pk_by_qual": pk_by_qual,
            "pk_by_short": pk_by_short,
        },
    }


# Параметр со строковым типом: вызов со строковым литералом в такую
# позицию компилируется; в любую другую — нет.
_STRING_PARAM_RE = re.compile(r"char\s*\*|string_view|std::string|\bstring\b")
# Классы ошибок, которые ловит настоящий компилятор, а словарь имён — нет.
_MISSING_INIT_RE = re.compile(r"=\s*;")
_DANGLING_OP_RE = re.compile(r"(?<![-+*/%&|^!~,])[-+*/%&|^!~,]\s*;")
# Пропущенная `;` между объявлениями в одной строке (`int x = 1 int y = 2;`):
# после `=` идёт выражение, а затем снова тип + имя + (`=`/`;`/`(`).
_MISSING_SEMI_RE = re.compile(
    r"=[^;{}()]*?\b(?:int|float|double|bool|char|auto|unsigned|long|short|"
    r"size_t|u?int\d+_t|Distance|Duration|Damage|Mana|Health|Gold|Percent|"
    r"Speed|Angle|AngleDeg)\s+[A-Za-z_]\w*\s*[=;(]"
)
# Два литерала подряд (`int x = 1 2;`): после `=` число, затем снова
# число/имя без оператора — компилятор здесь ждёт `;`/оператор.
_STACKED_LIT_RE = re.compile(r"=[^;{}()]*?\b\d[\w'.]*\s+(?=\d|[A-Za-z_])")
# Унарная `*` перед литералом (`1 + * 2`): разыменовать число нельзя.
# Проверяется только позиция унарного оператора (после другого оператора,
# `(`, `,` или `=`), поэтому `5 * 2` молчит, а `+ * 2` — находка.
_BAD_DEREF_RE = re.compile(
    r"(?m)(?:^|[+\-*/%&|^!(,=<>?])\s*\*\s*(?:0x[\da-fA-F']+|\d[\w'.]*)"
)
# `...`-плейсхолдер в инициализаторе (`{..., .edition = 2}`): валиден
# только в паке (`args...`), первым элементом списка он не бывает.
_ELLIPSIS_INIT_RE = re.compile(r"\{\s*\.\.\.|,\s*\.\.\.\s*,")
# Корутинные await/return/yield: вне корутины (нет `Task<` в блоке) —
# не компилируются.
_CORO_RE = re.compile(r"\bco_(?:await|return|yield)\b")
# Вызов с явными шаблонными аргументами (`GetAbility<T>(...)`): обычная
# _NAME_CALL_RE его не видит (между именем и `(` стоят `<...>`).
# Член (`me.GetAbility<T>(`) обслуживает _TMPL_MEMBER_RE: здесь вызов
# после `.`/`->` исключён, чтобы не двоить находку.
_TMPL_CALL_RE = re.compile(r"(?<![.\w])([A-Za-z_]\w*)\s*<([^;{}()<>]*?)>\s*\(")
_TMPL_MEMBER_RE = re.compile(
    r"(?:(?<=[A-Za-z0-9_)\]}'])\s*\.\s*|->\s*)([A-Za-z_]\w*)\s*"
    r"<([^;{}()<>]*?)>\s*\("
)
# Голый числовой литерал (целый, дробный, hex): кандидат в неверный
# аргумент строгого параметра.
_NUM_LIT_RE = re.compile(r"^[+-]?(?:0x[\da-fA-F']+|\d[\w'.]*)$")


# Шаблон класса/алиаса (`template <...>` + class/struct/union/using):
# голое использование без `<>` не компилируется, когда хотя бы у одного
# параметра нет default-значения. Имена — квалифицированные
# (`fn::Vec`, а не `Vec`): короткие имена сталкиваются (`script::Every` —
# обычная структура, а `scopes::Every` — шаблон; `dota::Handle` — классы,
# а `fn::Handle` — шаблон), и флаг по короткому имени даёт ложные
# находки на валидном коде.
def _template_split(line):
    """(params, rest) заголовка `template <...>` в начале строки.

    (None, line) — строка не открывает шаблон; ("", "") — заголовок
    открылся, но на этой строке не закрылся (продолжение на следующих).
    """
    m = re.match(r"\s*template\s*<", line)
    if not m:
        return None, line
    depth, j = 0, m.end() - 1
    while j < len(line):
        if line[j] == "<":
            depth += 1
        elif line[j] == ">":
            depth -= 1
            if depth == 0:
                return line[m.end() : j], line[j + 1 :]
        j += 1
    return "", ""


# Объявление класса/структуры/union после отделённого `template <...>`:
# остаток строки уже без префикса, поэтому свой regex, а не TYPE_RE.
_TMPL_DECL_RE = re.compile(r"^\s*(?:class|struct|union)\s+(\w+)")


def _scan_templates(noc):
    """Квалифицированные шаблоны классов/алиасов с обязательными параметрами.

    Один проход с отслеживанием неймспейсов (как в _sdk_names): pending
    `template <...>` (включая многострочный) потребляется следующим
    class/struct/union/using; строка с `(`/`=`/`;` до объявления сбрасывает
    его (шаблон функции/переменной — не тип). Требуется хотя бы один
    параметр без default (`_top_eq`): иначе голое использование легально.
    """
    out: set[str] = set()
    ns, depth = [], 0
    pend: str | None = None  # закрытые params, чьё объявление ниже
    acc: str | None = None  # накапливаемый многострочный заголовок

    def _consume(params, code):
        name = None
        m = _TMPL_DECL_RE.match(code)
        if m:
            name = m.group(1)
        else:
            m2 = re.match(r"^\s*using\s+(\w+)\s*=", code)
            if m2:
                name = m2.group(1)
        if name:
            parts = [p.strip() for p in _split_top(params)]
            parts = [p for p in parts if p]
            if parts and any(not _top_eq(p) for p in parts):
                out.add("::".join([n for n, _ in ns] + [name]))

    def _drop_line(code):
        return (
            "(" in code
            or ";" in code
            or re.match(
                r"^\s*(concept|static_assert|typedef|friend|"
                r"namespace|template)\b",
                code,
            )
            is not None
        )

    for raw in noc.split("\n"):
        code = raw
        s = code.strip()
        if acc is not None:
            acc += " " + s
            params, rest = _template_split(acc)
            if params == "" and rest == "":
                continue  # заголовок продолжается на следующих строках
            acc = None
            if params is None:
                continue  # невозможно (acc начинался с template)
            if rest.strip():
                _consume(params, rest)  # класс на той же строке
            else:
                pend = params  # объявление — на следующих строках
            continue
        params, rest = _template_split(code)
        if params == "" and rest == "":
            acc = code.strip()
            continue
        if params is None and pend is not None:
            # Строка после закрытого заголовка: объявление — потребить,
            # чужое объявление/конец — сбросить, макросы/атрибуты/пустые —
            # держать (DOTA_EXPORT между template и class легален).
            if _TMPL_DECL_RE.match(code) or re.match(r"^\s*using\s+(\w+)\s*=", code):
                _consume(pend, code)
                pend = None
            elif s and _drop_line(code):
                pend = None
            # depth/ns ниже — на исходной строке, не на rest
            depth += code.count("{") - code.count("}")
            mns = re.match(r"^\s*namespace\s+([\w:]*)\s*\{", code)
            if mns and "operator" not in code:
                for seg in mns.group(1).split("::"):
                    ns.append((seg, depth))
            while ns and ns[-1][1] > depth:
                ns.pop()
            continue
        if params is not None:
            if rest.strip():
                _consume(params, rest)  # однострочный шаблон
            else:
                pend = params  # объявление — на следующих строках
            code = rest
        depth += code.count("{") - code.count("}")
        mns = re.match(r"^\s*namespace\s+([\w:]*)\s*\{", code)
        if mns and "operator" not in code:
            for seg in mns.group(1).split("::"):
                ns.append((seg, depth))
        while ns and ns[-1][1] > depth:
            ns.pop()
    return out


# Заголовок for/if/switch со скобками: объявления внутри (`for (int i..)`,
# `if (int x = f())`) живут в своей области и в поиске повторных
# объявлений не участвуют.
_COND_HEAD_RE = re.compile(r"\b(?:for|if|switch)\s*\(")
# Определение функции в блоке (`Ret name(...) {`, опционально `-> Ret`):
# тип возврата локальной функции для сверки `int n = f();`.
_LOCAL_DEF_RE = re.compile(
    r"(?:^|[;{}])\s*(?:(?:const|constexpr|unsigned|signed|long|short)\s+)*"
    r"([A-Za-z_][\w:<>]*)\s*[*&]*\s+([A-Za-z_]\w*)\s*\([^;{}()]*\)"
    r"\s*(?:const\s*)?(?:noexcept\s*)?(?:->\s*([A-Za-z_][\w:<>]*))?\s*\{"
)


def _split_top(body):
    """Сплит по запятым верхнего уровня (вложенность и кавычки — атомы).

    Угловые скобки шаблонов не отслеживаются (операторы сравнения дали бы
    ложные глубины): запятая внутри `Foo<A, B>` считается разделителем.
    Для аргументов вызовов в документации это приемлемо — такие вызовы
    редки, а грубая сверка лучше слепой.
    """
    parts, depth, cur = [], 0, []
    quote = None
    i, n = 0, len(body)
    while i < n:
        ch = body[i]
        if quote:
            cur.append(ch)
            if ch == "\\" and i + 1 < n:
                cur.append(body[i + 1])
                i += 1
            elif ch == quote:
                quote = None
        elif ch in "\"'":
            quote = ch
            cur.append(ch)
        elif ch in "([{":
            depth += 1
            cur.append(ch)
        elif ch in ")]}":
            depth = max(0, depth - 1)
            cur.append(ch)
        elif ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
        i += 1
    parts.append("".join(cur))
    return parts


def _top_eq(param):
    """Есть ли default-`=` на верхнем уровне параметра (вне вложенности)."""
    depth, quote = 0, None
    i, n = 0, len(param)
    while i < n:
        ch = param[i]
        if quote:
            if ch == "\\":
                i += 1
            elif ch == quote:
                quote = None
        elif ch in "\"'":
            quote = ch
        elif ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth = max(0, depth - 1)
        elif ch == "=" and depth == 0:
            if i + 1 < n and param[i + 1] == "=":
                i += 1
            elif i > 0 and param[i - 1] in "!<>=":
                pass
            else:
                return True
        i += 1
    return False


def _parse_sig_params(sig):
    """(min_args, max_args|None, has_string_param) из sig collect().

    None — сигнатура не разобрана (проверки по ней пропускаются, а не
    роняют гейт). max None означает variadic (`...`): сверху не ограничен.
    """
    i = sig.find("(")
    if i < 0:
        return None
    depth, j, n, quote = 0, i, len(sig), None
    while j < n:
        ch = sig[j]
        if quote:
            if ch == "\\":
                j += 1
            elif ch == quote:
                quote = None
        elif ch in "\"'":
            quote = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                break
        j += 1
    if j >= n or depth != 0:
        return None
    parts = _split_top(sig[i + 1 : j])
    if len(parts) == 1 and parts[0].strip() in ("", "void"):
        return (0, 0, False)
    lo, has_str = 0, False
    for p in parts:
        ps = p.strip()
        if not ps:
            return None
        if ps == "..." or ps.endswith("..."):
            if _STRING_PARAM_RE.search(ps):
                has_str = True
            continue
        if not _top_eq(ps):
            lo += 1
        if _STRING_PARAM_RE.search(ps):
            has_str = True
    return (lo, len(parts), has_str)


def _ret_head(sig):
    """Тип возврата сигнатуры collect() ('' — не разобран).

    Токены до `(` без атрибутов и квалификаторов, минус имя функции:
    `Damage ProbeValue(...) const noexcept` -> `Damage`. У конструктора
    единственный токен — имя класса (`CHero(...)` -> `CHero`), что для
    сверки присваивания тоже верно. `template <...>`-префикс и
    `<...>`-группы вырезаются ДО токенизации: иначе возврат шаблонной
    функции (`template <typename T> T* Alloc(...)`) склеивается в мусор
    вида `T T *`, чей неизвестный вид глушит сверку типов (ложная
    тишина гейта на заведомо некомпилируемом коде).
    """
    # Атрибуты вырезаются ДО поиска `(`: иначе `[[deprecated(...)]]`
    # с пареном внутри обрезает голову (`[[deprecated` -> мусорный
    # «тип возврата», глушащий сверку типов во всём наборе перегрузок).
    head = re.sub(r"\[\[.*?\]\]", " ", sig, flags=re.S).split("(", 1)[0]
    tm = re.search(r"\btemplate\s*<", head)
    if tm:
        depth, j = 0, tm.end() - 1
        while j < len(head):
            if head[j] == "<":
                depth += 1
            elif head[j] == ">":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        head = head[: tm.start()] + " " + head[j + 1 :]
    head = re.sub(r"<[^<>]*>", " ", head)
    toks = re.findall(r"[A-Za-z_][A-Za-z_0-9:]*|\*", head)
    skip = {
        "static",
        "constexpr",
        "const",
        "inline",
        "virtual",
        "friend",
        "explicit",
        "noexcept",
        "typename",
        "nodiscard",
        "namespace",
        "template",
        "concept",
        "requires",
        "decltype",
    }
    toks = [t for t in toks if t not in skip]
    if len(toks) >= 2:
        toks = toks[:-1]  # последний токен головы — имя функции
    return " ".join(toks)


def _parse_sig_param_kinds(sig):
    """Вид типа каждого параметра сигнатуры ('' — неизвестен).

    Первый типоподобный токен параметра: `const Vector pos` -> `Vector`,
    `Enum::OrderPriority prio = ...` -> `Enum::OrderPriority`. Нужен, чтобы
    отличать числовой литерал в строгий тип (`MoveTo(900)` при
    `Vector pos`) от легального (`SetLevel(2)` при `int32_t`).
    """
    i = sig.find("(")
    if i < 0:
        return []
    depth, j, n, quote = 0, i, len(sig), None
    while j < n:
        ch = sig[j]
        if quote:
            if ch == "\\":
                j += 1
            elif ch == quote:
                quote = None
        elif ch in "\"'":
            quote = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                break
        j += 1
    if j >= n or depth != 0:
        return []
    parts = _split_top(sig[i + 1 : j])
    if len(parts) == 1 and parts[0].strip() in ("", "void"):
        return []
    kinds = []
    for p in parts:
        ps = p.strip()
        if not ps or ps == "..." or ps.endswith("..."):
            kinds.append("")
            continue
        m = re.match(
            r"(?:(?:const|constexpr|volatile|unsigned|signed|"
            r"long|short|struct|class|enum)\s+)*"
            r"([A-Za-z_][A-Za-z_0-9:]*)",
            ps,
        )
        kinds.append(m.group(1) if m else "")
    return kinds


def _call_args_at(text, open_idx):
    """(args_text, end_idx): сбалансированный захват с `(` на open_idx.

    (None, open_idx) — скобка не закрыта (об этом скажет гейт баланса).
    Текст уже без литералов (_block_text), поэтому кавычек внутри нет.
    """
    if open_idx < 0 or open_idx >= len(text) or text[open_idx] != "(":
        return None, open_idx
    depth, j, n = 0, open_idx, len(text)
    while j < n:
        if text[j] == "(":
            depth += 1
        elif text[j] == ")":
            depth -= 1
            if depth == 0:
                return text[open_idx + 1 : j], j + 1
        j += 1
    return None, open_idx


def _arity_findings(label, name, args_text, args_raw, cands):
    """Неверная арность / строковый литерал в не-строковый параметр."""
    if args_text is None:
        return []
    argc = 0 if not args_text.strip() else len(_split_top(args_text))
    if not any(lo <= argc and (hi is None or argc <= hi) for lo, hi, *_ in cands):
        want = sorted(
            {(lo, hi) for lo, hi, *_ in cands},
            key=lambda t: (t[0], t[1] is None, t[1] or 0),
        )
        exp = ", ".join(
            "≥%d" % lo
            if hi is None
            else ("%d" % lo if lo == hi else "%d..%d" % (lo, hi))
            for lo, hi in want
        )
        return [f"{label}: `{name}` takes {exp} arg(s), got {argc}"]
    if args_raw is not None:
        for part in _split_top(args_raw):
            if part.strip().startswith('"'):
                if not any(s for *_, s in cands):
                    return [
                        f"{label}: `{name}` takes no string "
                        "parameter, got a string literal"
                    ]
                break
    return []


def _numeric_arg_findings(label, name, args_raw, cands, kind_lists, idx):
    """Числовой литерал в параметр строгого типа (не компилируется).

    cands — (min, max, has_string[, kinds]) как в by_short/by_qual;
    kind_lists — параллельный список видов типов параметров (см. pk_by_*).
    Находка — только когда позиция покрыта арностью и КАЖДЫЙ покрывающий
    кандидат ждёт строгий тип (единица/класс/enum): `MoveTo(900)` при
    `Vector pos` роняет, `SetLevel(2)` при `int32_t` — нет.
    """
    if args_raw is None or not args_raw.strip():
        return []
    if not kind_lists:
        return []
    args = _split_top(args_raw)
    out = []
    for i, arg in enumerate(args):
        arg = arg.strip()
        is_bool = arg in ("true", "false")
        if not is_bool and not _NUM_LIT_RE.match(arg):
            continue
        if not is_bool and re.search(r"_[A-Za-z]", arg):
            continue  # UDL (`600_u`, `50_ms`): литерал уже нужного типа
        kinds = set()
        for cand, kl in zip(cands, kind_lists):
            lo, hi = cand[0], cand[1]
            if not (lo <= len(args) and (hi is None or len(args) <= hi)):
                continue
            if i < len(kl):
                kinds.add(_kind_of(_short_type(kl[i]), idx))
        kinds.discard("")
        if is_bool:
            # `bool` неявно конвертируется только в фундамент: в строгий
            # unit/class/enum-параметр (`MoveTo(true)`) — ошибка.
            kinds.discard("fund")
            if kinds and kinds <= {"unit", "class", "enum"}:
                want = ", ".join(sorted(kinds))
                out.append(
                    f"{label}: `{name}` takes {want} at "
                    f"position {i + 1}, got `{arg.strip()}` "
                    "(does not compile)"
                )
            continue
        if kinds and kinds <= {"unit", "class", "enum"}:
            want = sorted(kinds)
            out.append(
                f"{label}: `{name}` takes {', '.join(want)} at "
                f"position {i + 1}, got numeric literal `{arg.strip()}` "
                "(does not compile)"
            )
    return out


def _single_ret(name, rets):
    """Единственный тип возврата имени (короткий) или '' (неоднозначно)."""
    if not rets or len(rets) != 1:
        return ""
    return _short_type(next(iter(rets)))


def _block_text(code):
    """Код блока без комментариев/литералов и препроцессорных строк."""
    stripped = _strip_code(code, keep_strings=False)
    lines = ["" if ln.lstrip().startswith("#") else ln for ln in stripped.splitlines()]
    return "\n".join(lines)


def _scan_decls(text, idx):
    """(declared, local_types): имена, объявленные в тексте блока.

    Файл проверяется по блокам, но сниппеты делят повествовательный
    контекст: вызывающий объединяет результаты всех блоков файла, чтобы
    `lion` из соседнего фрагмента не считался неизвестным.
    """
    types, idents = idx["types"], idx["idents"]
    local_types = set(
        re.findall(
            r"(?:^|[\s;{}])(?:class|struct|enum(?:\s+class|\s+struct)?|"
            r"union)\s+(\w+)",
            text,
        )
    )
    local_types.update(re.findall(r"(?:^|[\s;{}])using\s+(\w+)\s*=", text))
    declared = set()
    for m in re.finditer(r"for\s*\([^;:]*?([A-Za-z_]\w*)\s*:", text):
        declared.add(m.group(1))
    for m in re.finditer(r"\[[^\]]*\]\s*\(([^()]*)\)", text):
        for p in m.group(1).split(","):
            mm = re.search(r"([A-Za-z_]\w*)\s*$", p.strip())
            if mm and mm.group(1) not in _NAME_KEYWORDS:
                declared.add(mm.group(1))
    # Захваты лямбд с телом: `[x, &y]`, `[x = ...]` (не `a[i]`: после
    # подскрипта нет тела `{`).
    for m in _LAMBDA_RE.finditer(text):
        for p in m.group(1).split(","):
            p = p.strip().lstrip("&").strip()
            if not p or p in ("=", "this", "*this"):
                continue
            name = p.split("=")[0].strip()
            if re.fullmatch(r"[A-Za-z_]\w*", name or "") and name not in _NAME_KEYWORDS:
                declared.add(name)
    # Структурные привязки: `auto [a, b] = ...`.
    for m in _BIND_RE.finditer(text):
        for p in m.group(1).split(","):
            name = p.strip()
            if re.fullmatch(r"[A-Za-z_]\w*", name or "") and name not in _NAME_KEYWORDS:
                declared.add(name)
    for m in re.finditer(r"template\s*<([^;{}]*?)>", text):
        for p in m.group(1).split(","):
            mm = re.search(r"([A-Za-z_]\w*)\s*(\.\.\.)?\s*$", p.strip())
            if mm and mm.group(1) not in _NAME_KEYWORDS:
                declared.add(mm.group(1))
    for m in _NAME_VAR_RE.finditer(text):
        typ, sep, nm = m.group(1), m.group(2), m.group(3)
        if nm in _NAME_KEYWORDS:
            continue
        base = typ.split("<")[0].strip()  # `Task<void>` -> `Task`
        segs = base.split("::")
        if segs[0] in _NAME_KEYWORDS and segs[0] not in _DECL_STARTERS:
            continue  # `return foo;`, `mutable`, ... — не объявление
        if re.match(r"\s*\(", text[m.end(1) :]):
            continue  # `Foo(bar)` — вызов, типовая позиция мнимая
        _after = m.end()
        while _after < len(text) and text[_after] in " \t\n":
            _after += 1
        if _after < len(text) and text[_after] == "(":
            continue  # `Ret f(...)` / `T v(...)` — не переменная
        if any(
            s not in _NAME_FUND
            and s not in types
            and s not in local_types
            and s not in idents
            and s not in _NAME_KEYWORDS
            for s in segs
        ):
            continue  # чужой/неизвестный тип: не объявление (см. гейт типов)
        declared.add(nm)
    # Определения функций (в т.ч. позже по тексту/файлу, чем вызов):
    # `fn::Task<void> Combo(...) {...}` в примере — это локальный метод,
    # а не SDK-`Combo` с другой арностью. Тот же критерий, что в _check_names.
    macros = idx["macros"]
    for m in _NAME_CALL_RE.finditer(text):
        name = m.group(1)
        if name in _NAME_KEYWORDS or name in declared or name in macros:
            continue
        j, depth, k = m.end(), 1, m.end()
        while k < len(text) and depth:
            if text[k] == "(":
                depth += 1
            elif text[k] == ")":
                depth -= 1
            k += 1
        rest = text[k : k + 16].lstrip()
        line_start = text.rfind("\n", 0, m.start()) + 1
        pm = _NAME_FUNC_PREFIX_RE.search(text[line_start : m.start()])
        if pm:
            toks = [
                x
                for x in pm.group(2).replace("*", " ").replace("&", " ").split()
                if x
                not in (
                    "const",
                    "constexpr",
                    "static",
                    "inline",
                    "virtual",
                    "explicit",
                    "friend",
                    "unsigned",
                    "signed",
                    "long",
                    "short",
                )
            ]
            if toks and (
                toks[0] in _NAME_FUND
                or toks[0] in types
                or toks[0] in local_types
                or "::" in toks[0]
            ):
                declared.add(name)  # объявление/определение — не вызов
                continue
        head = text[k : k + 64].split(";", 1)[0]
        if "{" in head or rest.startswith(":"):
            declared.add(name)  # определение (в т.ч. `) noexcept {`)
    return declared, local_types


def _short_type(base):
    """Короткое имя типа (`dota::CHero` -> `CHero`, `Task<void>` -> `Task`)."""
    return base.split("<")[0].strip().split("::")[-1].strip()


def _scan_var_types(text, idx):
    """{имя: короткое имя типа} для объявлений `T name = ...` в тексте.

    Тот же критерий объявления, что в _scan_decls (тип известен SDK или
    локален, не вызов): вызывающий объединяет по файлу, чтобы `int x = me`
    ловилось и когда `CHero me` объявлен в соседнем фрагменте.
    """
    types, idents = idx["types"], idx["idents"]
    local_types = set(
        re.findall(
            r"(?:^|[\s;{}])(?:class|struct|enum(?:\s+class|\s+struct)?|"
            r"union)\s+(\w+)",
            text,
        )
    )
    local_types.update(re.findall(r"(?:^|[\s;{}])using\s+(\w+)\s*=", text))
    out: dict[str, str] = {}
    for m in _NAME_VAR_RE.finditer(text):
        typ, nm = m.group(1), m.group(3)
        if nm in _NAME_KEYWORDS:
            continue
        base = typ.split("<")[0].strip()  # `Task<void>` -> `Task`
        segs = base.split("::")
        if segs[0] in _NAME_KEYWORDS and segs[0] not in _DECL_STARTERS:
            continue
        if re.match(r"\s*\(", text[m.end(1) :]):
            continue  # `Foo(bar)` — вызов, типовая позиция мнимая
        _after = m.end()
        while _after < len(text) and text[_after] in " \t\n":
            _after += 1
        if _after < len(text) and text[_after] == "(":
            continue  # `Ret f(...)` / `T v(...)` — не переменная
        if any(
            s not in _NAME_FUND
            and s not in types
            and s not in local_types
            and s not in idents
            and s not in _NAME_KEYWORDS
            for s in segs
        ):
            continue
        out.setdefault(nm, _short_type(base))
    return out


def _scan_const_vars(text, idx):
    """Имена локальных `const`/`constexpr`-объявлений (присваивание — ошибка).

    Тот же критерий объявления, что в _scan_var_types: вызывается и на
    файл-агрегат, и на блок (вызывающий объединяет множества).
    """
    types, idents = idx["types"], idx["idents"]
    local_types = set(
        re.findall(
            r"(?:^|[\s;{}])(?:class|struct|enum(?:\s+class|\s+struct)?|"
            r"union)\s+(\w+)",
            text,
        )
    )
    local_types.update(re.findall(r"(?:^|[\s;{}])using\s+(\w+)\s*=", text))
    out: set[str] = set()
    for m in _NAME_VAR_RE.finditer(text):
        typ, nm = m.group(1), m.group(3)
        if nm in _NAME_KEYWORDS:
            continue
        base = typ.split("<")[0].strip()  # `Task<void>` -> `Task`
        segs = base.split("::")
        if segs[0] in _NAME_KEYWORDS and segs[0] not in _DECL_STARTERS:
            continue
        if re.match(r"\s*\(", text[m.end(1) :]):
            continue  # `Foo(bar)` — вызов, типовая позиция мнимая
        _after = m.end()
        while _after < len(text) and text[_after] in " \t\n":
            _after += 1
        if _after < len(text) and text[_after] == "(":
            continue  # `Ret f(...)` / `T v(...)` — не переменная
        if any(
            s not in _NAME_FUND
            and s not in types
            and s not in local_types
            and s not in idents
            and s not in _NAME_KEYWORDS
            for s in segs
        ):
            continue
        pre = m.group(0)[: m.start(1) - m.start(0)]
        if re.search(r"(?<![A-Za-z_])const(?:expr)?(?![A-Za-z_])", pre):
            out.add(nm)
    return out


def _scan_local_rets(text):
    """{имя: короткий тип возврата} определений функций в блоке.

    Нужно, чтобы `int n = Sink();` при `void Sink() {}` роняло гейт:
    локальная функция прячет одноимённый символ SDK, её возврат известен
    из определения. Ключевые слова (`if`/`for`) определениями не
    становятся; trailing-return (`-> T`) побеждает ведущий `auto`.
    """
    out: dict[str, str] = {}
    for m in _LOCAL_DEF_RE.finditer(text):
        ret, name, trailing = m.group(1), m.group(2), m.group(3)
        if name in _NAME_KEYWORDS:
            continue
        # `void` — настоящий тип возврата (`void Sink() {}` — главный
        # клиент этой таблицы); остальные ключевые слова возвратом быть
        # не могут и отбрасываются.
        if ret in _NAME_KEYWORDS and ret != "void":
            continue
        if "::" in name:
            continue
        out.setdefault(name, _short_type(trailing or ret))
    return out


def _blank_cond_headers(text):
    """Копия текста с выбеленными заголовками for/if/switch (та же длина).

    Объявления в условии (`for (int i = 0;;)`, `if (int x = f())`)
    принадлежат своей области: в поиске повторов в скоупе не участвуют,
    а глубины скобок для остального текста сохраняются.
    """
    chars = list(text)
    for m in _COND_HEAD_RE.finditer(text):
        depth, j, n = 0, m.end() - 1, len(text)
        while j < n:
            if text[j] == "(":
                depth += 1
            elif text[j] == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        for k in range(m.end(), min(j, n)):
            if chars[k] not in "\n":
                chars[k] = " "
    return "".join(chars)


def _kind_of(short, idx):
    """Вид типа для сверки литералов: unit/fund/enum/class/'' (неизвестен)."""
    if not short:
        return ""
    # Параметр шаблона (`T`, `U`, `EnumT`, `AbilityT`): вид зависит от
    # подстановки в вызове, по объявлению неизвестен — не строгий.
    if re.fullmatch(r"[A-Z]", short) or re.fullmatch(r"[A-Z][A-Za-z0-9]*[a-z]T", short):
        return ""
    if short in _UNITS:
        return "unit"
    if short in _NAME_FUND or short in ("unsigned", "signed", "long", "short"):
        return "fund"
    if short in idx.get("enums", ()):
        return "enum"
    # Только types: idents — любые слова заголовков (`span`, `U`), классом
    # они не являются, а строгий вид из них фабрикует ложные находки.
    if short in idx["types"]:
        return "class"
    return ""


def _check_names(
    code,
    label,
    idx,
    extra_declared=frozenset(),
    extra_types=frozenset(),
    extra_var_types=None,
    extra_const=frozenset(),
):
    """Проверка примера как компилируемого фрагмента (пусто = соберётся).

    extra_declared/extra_types/extra_var_types/extra_const — объявления
    из соседних блоков того же файла (общий повествовательный контекст
    сниппетов). Существование имён (вызовы/члены/квалифайры/типы/голые
    использования) сверяется со словарём SDK, а сверх того — с настоящими
    сигнатурами из заголовков (тот же collect(), что кормит кодоген):
    неверная арность, строковый литерал в не-строковый параметр, числовой
    литерал в параметр строгого типа (единица/класс/enum), единица-аргумент
    в параметр чужого строгого типа, несоответствие объявленному типу
    переменной (инициализатор-конструктор чужого типа, чужой тип возврата
    вызова; строковый литерал в нетипизированную-строкой переменную),
    смешение разных единиц в бинарных `+`/`-` (E1203), присваивание чужой
    единицы после объявления и возврат чужой единицы из функции
    с известным типом роняют гейт; плюс классы ошибок компилятора, бывшие
    слепыми зонами словаря: `return;` в не-void функции и значение
    в void-функции, присваивание в `const`, повторное объявление в том же
    скоупе, `bool`-литерал в строгий unit/enum, шаблон без аргументов
    (`fn::Vec v`), использование `void`-возврата как значения и возврат
    чужого типа из типизированной функции (включая неоднозначные наборы
    перегрузок, где НИ ОДИН кандидат не подходит); плюс синтаксические
    классы (`= ;`, повисший оператор/операнд перед `;`, пропущенная `;`
    между объявлениями, `...`-плейсхолдер, co_* вне корутины).
    """
    quals, qsuffix = idx["quals"], idx["qsuffix"]
    types, types_ns = idx["types"], idx["types_ns"]
    macros, idents = idx["macros"], idx["idents"]
    bare_fns = idx["bare_fns"]
    tmpl_req = idx.get("tmpl_req", set()) if isinstance(idx, dict) else set()
    sigs = idx.get("sigs") if isinstance(idx, dict) else None
    by_short = (sigs or {}).get("by_short") or {}
    by_qual = (sigs or {}).get("by_qual") or {}
    rets_by_short = (sigs or {}).get("rets_by_short") or {}
    rets_by_qual = (sigs or {}).get("rets_by_qual") or {}
    pk_by_short = (sigs or {}).get("pk_by_short") or {}
    pk_by_qual = (sigs or {}).get("pk_by_qual") or {}
    findings = []
    text = _block_text(code)
    # Тот же текст, но с литералами (комментарии и директивы вычищены
    # так же, длины строк совпадают — смещения из text применимы к raw).
    raw = "\n".join(
        "" if ln.lstrip().startswith("#") else ln
        for ln in _strip_code(code, keep_strings=True).splitlines()
    )
    declared, local_types = _scan_decls(text, idx)
    declared |= set(extra_declared)
    local_types |= set(extra_types)
    var_types = _scan_var_types(text, idx)
    if extra_var_types:
        merged = dict(extra_var_types)
        merged.update(var_types)
        var_types = merged
    const_vars = _scan_const_vars(text, idx) | set(extra_const)
    local_rets = _scan_local_rets(text)
    # Лямбды (`[&] { return ...; }`): возврат принадлежит лямбде, чей тип
    # сверху не виден, а не объемлющей функции (иначе `return` из предиката
    # внутри `void Tick` давал бы ложную находку).
    lambda_spans: list = []
    for lm in _LAMBDA_RE.finditer(text):
        ldepth, lj, ln = 1, lm.end(), len(text)
        while lj < ln:
            if text[lj] == "{":
                ldepth += 1
            elif text[lj] == "}":
                ldepth -= 1
                if ldepth == 0:
                    break
            lj += 1
        lambda_spans.append((lm.start(), lj))

    def _args(open_idx):
        """(args_text, args_raw): срезы аргументов вызова на open_idx.

        Скобки ищутся по text (литералы стёрты — баланс честный), а режутся
        оба среза из raw (литералы целы): иначе `Say("a,b")` посчитался бы
        за два аргумента, а `Say("hi")` — за ноль. Смещения совпадают:
        blanking в _strip_code сохраняет длину.
        """
        _a_text, end = _call_args_at(text, open_idx)
        if _a_text is None:
            return None, None
        a_raw = raw[open_idx + 1 : end - 1]
        return a_raw, a_raw

    def _init_after(pos):
        """Инициализатор после `=` на pos (до `;` верхнего уровня)."""
        i = pos
        while i < len(text) and text[i] in " \t\n":
            i += 1
        if i >= len(text) or text[i] != "=":
            return None
        i += 1
        depth, j = 0, i
        while j < len(text):
            ch = text[j]
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth = max(0, depth - 1)
            elif ch == ";" and depth == 0:
                return text[i:j].strip()
            j += 1
        return None

    def _rets_for_qual(chain):
        """Объединение типов возврата за квалифицированным именем."""
        out: set = set()
        out |= rets_by_qual.get(chain, set())
        for q, rs in rets_by_qual.items():
            if q.endswith("::" + chain) and q != chain:
                out |= rs
        return out

    def _call_rets(name):
        """(rets, unknown): известные возвраты вызова + флаг недоказуемости.

        Локальное определение прячет одноимённый символ SDK (возврат
        известен из блока); объявленное без определения имя — возврат
        неизвестен (гейт молчит); иначе — объединение возвратов всех
        перегрузок SDK. Неизвестный вид (`T`, `auto`, мусор парсера)
        тоже даёт unknown: неоднозначная перегрузка проходит при любом
        совпавшем кандидате, перестраховка здесь — ложные находки.
        """
        if name in local_rets:
            return {local_rets[name]}, False
        if name in declared or name in macros:
            return set(), True
        out = set(rets_by_short.get(name, set()))
        return {_short_type(r) for r in out if r}, any(
            not r or r == "auto" or not _kind_of(_short_type(r), idx) for r in out
        )

    def _rets_compatible(rets, t_short, t_kind):
        """Хоть один известный возврат конвертируется в цель (иначе — ошибка).

        Точные совпадения и неизвестные виды — всегда совместимы;
        fund принимает fund; остальное (unit/class/enum в чужую цель)
        неявно не конвертируется — как у настоящего компилятора.
        """
        for r in rets:
            if not r or r == "auto":
                return True
            if r == "void":
                continue  # void не конвертируется ни во что (см. ниже)
            if r == t_short:
                return True
            r_kind = _kind_of(r, idx)
            if not r_kind:
                return True
            if t_kind == "fund" and r_kind == "fund":
                return True
        return False

    def _unwrap_self(init, varname):
        """Снять `v(...)`/`v{...}`/скобки, когда обёртка — сама переменная.

        `Distance d(5)` — это `= 5`, а не вызов `d()`: иначе числовой
        и bool-литералы в paren/brace-форме уходили от сверки.
        """
        e = init.strip()
        for _ in range(3):
            m = re.match(r"^([A-Za-z_][\w:]*)\s*[\(\{]\s*(.*?)\s*[\)\}]$", e, re.S)
            if m and _short_type(m.group(1)) == varname:
                e = m.group(2).strip()
                continue
            if len(e) >= 2 and e[0] == "(" and e[-1] == ")":
                e = e[1:-1].strip()
                continue
            break
        return e

    def _check_init_type(t_short, init, what):
        """Несоответствие инициализатора объявленному типу (не компилируется).

        what — строка для сообщения (обычно `T v`). Конструкторы
        пользовательских классов не сверяются (карты конструкторов нет);
        строгие типы сверяются всегда: единица/фундамент/класс/enum.
        """
        if not t_short or not init:
            return []
        m_call0 = re.match(
            r"^(?:([A-Za-z_][\w:]*)\s*(?:\.|->)\s*)?"
            r"([A-Za-z_]\w*)\s*\(.*\)\s*$",
            init,
            re.S,
        )
        m_qcall0 = re.match(
            r"^([A-Za-z_][\w:]*(?:::[A-Za-z_]\w*)+)\s*"
            r"\(.*\)\s*$",
            init,
            re.S,
        )
        # Локальное определение прячет одноимённый тип SDK (`void Sink()`
        # в блоке + `int n = Sink();`): это вызов, не конструирование.
        # Ресивер (`me.Item(...)`) — тоже всегда вызов: конструирование
        # голым именем срабатывает только без `recv.` (как в проверке
        # членов ниже).
        callee0 = m_call0.group(2) if m_call0 else ""
        has_recv0 = bool(m_call0 and m_call0.group(1))
        is_local_fn = bool(m_call0) and callee0 in local_rets
        if (
            m_call0
            and (
                has_recv0
                or is_local_fn
                or (
                    callee0 not in types
                    and callee0 not in local_types
                    and callee0 not in macros
                )
            )
        ) or m_qcall0:
            # Вызов, чей возврат известен: `void`-возврат как значение —
            # ошибка при ЛЮБОМ объявленном типе (включая `auto`).
            if m_qcall0:
                rets = {_short_type(r) for r in _rets_for_qual(m_qcall0.group(1))}
                unknown = any(
                    not r or r == "auto" or not _kind_of(_short_type(r), idx)
                    for r in _rets_for_qual(m_qcall0.group(1))
                )
            else:
                rets, unknown = _call_rets(m_call0.group(2))
            if rets == {"void"} and not unknown:
                return [f"{label}: {what} uses void-returning call (does not compile)"]
        if t_short == "auto":
            return []
        t_kind = _kind_of(t_short, idx)
        if not t_kind:
            return []
        varname = what.rsplit(" ", 1)[-1].strip("`")
        lit = _unwrap_self(init, varname)
        if lit in ("true", "false"):
            # `bool` неявно конвертируется только в фундамент; в строгий
            # unit/enum (`dota::Distance d = true` — explicit-конструктор)
            # литерал не компилируется.
            if t_kind in ("unit", "enum"):
                return [
                    f"{label}: {what} from `{lit}` "
                    f"(does not compile: `{t_short}` has no "
                    "bool constructor)"
                ]
            return []
        m_ctor = re.match(r"^([A-Za-z_][\w:]*)\s*[{]", init, re.S)
        m_paren = re.match(r"^([A-Za-z_][\w:]*)\s*\((.*)\)\s*$", init, re.S)
        if (
            m_ctor
            and (not is_local_fn or m_ctor.group(1) not in local_rets)
            or (
                m_paren
                and _short_type(m_paren.group(1)) in types
                and m_paren.group(1) not in declared
                and m_paren.group(1) not in local_rets
            )
        ):
            # Явное конструирование `Other{...}` / `Other(...)`.
            o_short = _short_type((m_ctor or m_paren).group(1))
            if t_kind == "unit" and o_short != t_short:
                return [
                    f"{label}: {what} builds `{o_short}`, "
                    f"cannot convert to `{t_short}` (does not compile)"
                ]
            if t_kind == "fund" and _kind_of(o_short, idx) == "unit":
                return [
                    f"{label}: {what} builds unit `{o_short}`, "
                    f"cannot convert to `{t_short}` (does not compile)"
                ]
            return []
        if _NUM_LIT_RE.match(lit):
            if t_kind == "unit":
                return [
                    f"{label}: {what} from numeric literal `{lit}` "
                    f"(does not compile: use `{t_short}`{{...}})"
                ]
            return []
        if re.fullmatch(r"[A-Za-z_]\w*", init):
            # Голое имя: тип известен из соседних объявлений.
            v_short = var_types.get(init)
            if not v_short:
                return []
            v_kind = _kind_of(v_short, idx)
            if (
                t_kind == "unit"
                and v_short != t_short
                and v_kind in ("unit", "fund", "class")
            ):
                return [
                    f"{label}: {what} from `{v_short} {init}`, "
                    f"cannot convert to `{t_short}` (does not compile)"
                ]
            if t_kind == "fund" and v_kind in ("unit", "class"):
                return [
                    f"{label}: {what} from `{v_short} {init}`, "
                    f"cannot convert to `{t_short}` (does not compile)"
                ]
            return []
        m_call = m_call0
        m_qcall = m_qcall0
        rets: set = set()
        unknown = False
        if m_qcall:
            raw_rets = _rets_for_qual(m_qcall.group(1))
            rets = {_short_type(r) for r in raw_rets}
            unknown = any(
                not r or r == "auto" or not _kind_of(_short_type(r), idx)
                for r in raw_rets
            )
        elif m_call:
            callee = m_call.group(2)
            has_recv = bool(m_call.group(1))
            if (
                not has_recv
                and (callee in types or callee in local_types)
                and callee not in local_rets
            ):
                return []  # конструирование (карты конструкторов нет)
            rets, unknown = _call_rets(callee)
        if not rets or unknown:
            return []
        if _rets_compatible(rets, t_short, t_kind):
            return []
        if t_kind == "class":
            # Производный→базовый легален, вид сверху не различить:
            # класс-цель роняет только заведомо чужой unit.
            if not all(_kind_of(r, idx) == "unit" for r in rets):
                return []
        want = ", ".join(sorted(rets)[:3])
        return [
            f"{label}: {what} from call returning `{want}`, "
            f"cannot convert to `{t_short}` (does not compile)"
        ]

    def _unit_of(expr):
        """Строгий тип-единица выражения (`''` — неизвестен/не единица).

        Конструкция `Distance{...}`/`dota::Duration(...)`, переменная
        известного из соседних фрагментов типа, вызов с единственным
        известным типом возврата-единицей. Числа, `...`, не-единицы и всё
        неразобранное дают `''`: вызывающий молчит, а не фабрикует находки.
        """
        e = expr.strip()
        e = re.sub(r"^(?:return|co_return)\b\s*", "", e)
        while e[:1] in ("+", "-", "!", "~", "*", "&"):
            e = e[1:].strip()
        if not e:
            return ""
        while len(e) >= 2 and e[0] == "(" and e[-1] == ")":
            depth, ok = 0, True
            for ch in e[1:-1]:
                if ch == "(":
                    depth += 1
                elif ch == ")":
                    depth -= 1
                    if depth < 0:
                        ok = False
                        break
            if not ok or depth != 0:
                break
            e = e[1:-1].strip()
        m = re.match(r"^(?:[A-Za-z_][\w:]*::)?([A-Za-z_]\w*)\s*[{]", e)
        if m and m.group(1) in _UNITS:
            return m.group(1)
        m = re.match(r"^([A-Za-z_][\w:]*)\s*\(.*\)\s*$", e, re.S)
        if m:
            head = m.group(1)
            if _short_type(head) in _UNITS and head not in declared:
                return _short_type(head)
            return ""
        if re.fullmatch(r"[A-Za-z_]\w*", e):
            v = var_types.get(e)
            return v if v in _UNITS else ""
        m = re.match(
            r"^(?:[A-Za-z_][\w:]*\s*(?:\.|->)\s*)?"
            r"([A-Za-z_]\w*)\s*\(.*\)\s*$",
            e,
            re.S,
        )
        if m:
            callee = m.group(1)
            if callee in types or callee in local_types:
                return ""
            if callee not in declared:
                ret = _single_ret(callee, rets_by_short.get(callee, set()))
                if _short_type(ret) in _UNITS:
                    return _short_type(ret)
            return ""
        m = re.match(
            r"^([A-Za-z_][\w:]*(?:::[A-Za-z_]\w+)+)\s*"
            r"\(.*\)\s*$",
            e,
            re.S,
        )
        if m:
            ret = _single_ret(m.group(1), _rets_for_qual(m.group(1)))
            if _short_type(ret) in _UNITS:
                return _short_type(ret)
        return ""

    _UNIT_BIN_BOUNDS = set(";{}(),=<>!?:~^&|*/%[]")

    def _operands_at(pos):
        """(left, right): операнды бинарного `+`/`-` на pos (баланс скобок)."""
        n = len(text)
        depth, j = 0, pos - 1
        while j >= 0:
            ch = text[j]
            if ch in ")]}":
                depth += 1
            elif ch in "([{":
                if depth == 0:
                    break
                depth -= 1
            elif ch == ":" and j > 0 and text[j - 1] == ":":
                j -= 1  # `::` — не граница операнда
            elif depth == 0 and (ch in _UNIT_BIN_BOUNDS or ch in "+-"):
                if ch == "-" and j + 1 < n and text[j + 1] == ">":
                    pass  # `->`, не граница
                elif ch in "+-" and (
                    (j > 0 and text[j - 1] in "+-")
                    or (j + 1 < n and text[j + 1] in "+-")
                ):
                    pass  # `++`/`--`, не граница
                else:
                    break
            j -= 1
        left = text[j + 1 : pos]
        k = pos + 1
        while k < n and text[k] in " \t\n+-":
            k += 1
        depth, s = 0, k
        while k < n:
            ch = text[k]
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                if depth == 0:
                    break
                depth -= 1
            elif ch == ":" and k + 1 < n and text[k + 1] == ":":
                k += 1  # `::` — не граница операнда
            elif depth == 0 and (ch in _UNIT_BIN_BOUNDS or ch in "+-"):
                break
            k += 1
        return left, text[s:k]

    def _unit_binop_findings():
        """Смешение разных единиц в `+`/`-` (E1203: не компилируется)."""
        out = []
        for m in re.finditer(r"[+-]", text):
            i = m.start()
            nxt = text[i + 1] if i + 1 < len(text) else ""
            if text[i] == "+" and nxt in "+=":
                continue
            if text[i] == "-" and nxt in "->=":
                continue
            j = i - 1
            while j >= 0 and text[j] in " \t\n":
                j -= 1
            # Закрывающая скобка/брекет — только что кончился операнд
            # (`f(x) + y`, `X{..} + y` — бинарный); открывающая, запятая
            # и операторы — операнда слева нет (унарный).
            if j < 0 or text[j] in ";{(,=+-*/%&|<>!?:~^[":
                continue  # унарный
            left, right = _operands_at(i)
            lu, ru = _unit_of(left), _unit_of(right)
            if lu and ru and lu != ru:
                out.append(
                    f"{label}: mixes `{lu}` and `{ru}` in "
                    f"`{text[i]}` (does not compile: E1203)"
                )
        return out

    def _unit_arg_findings(call_label, args_raw, cands, kind_lists):
        """Единица-аргумент в параметр строгого чужого типа (не компилируется).

        Находка — только когда каждый покрывающий по арности кандидат
        с известным видом ждёт строгий тип (единица/класс/enum/фундамент)
        и НИ ОДИН не ждёт эту единицу; неизвестные виды (`T`, `...`)
        отбрасываются, как в числовой сверке. `Duration`
        в `GameDur`-параметр проходит: неявный `operator GameDur`
        у Duration есть.
        """
        if args_raw is None or not args_raw.strip():
            return []
        args = _split_top(args_raw)
        out = []
        for i, arg in enumerate(args):
            u = _unit_of(arg)
            if not u:
                continue
            pos = []
            for cand, kl in zip(cands, kind_lists):
                lo, hi = cand[0], cand[1]
                if not (lo <= len(args) and (hi is None or len(args) <= hi)):
                    continue
                if i < len(kl) and kl[i]:
                    pos.append((_kind_of(_short_type(kl[i]), idx), _short_type(kl[i])))
            known = [(k, s) for k, s in pos if k]
            if not known:
                continue
            if {k for k, _ in known} <= {"unit", "class", "enum", "fund"} and all(
                s != u and not (u == "Duration" and s == "GameDur") for _, s in known
            ):
                want = ", ".join(sorted({s for _, s in pos}))
                out.append(
                    f"{label}: `{call_label}` takes `{want}` at "
                    f"position {i + 1}, got `{u}` (does not compile)"
                )
        return out

    def _cands_for_qual(chain):
        """(arity, kinds) за квалифицированным именем (точное + хвосты).

        Пары идут из pk_by_qual параллельно by_qual: та же дедупликация
        по арности, чтобы сверка литералов не разъехалась с арностью.
        """
        out: list[tuple] = []

        def _add(qual):
            es = by_qual.get(qual, ())
            ks = pk_by_qual.get(qual, ())
            for pos, e in enumerate(es):
                if all(e != have for have, _ in out):
                    k = ks[pos] if pos < len(ks) else []
                    out.append((e, k))

        _add(chain)
        for q in by_qual:
            if q.endswith("::" + chain) and q != chain:
                _add(q)
        return out

    for m in _NAME_VAR_RE.finditer(text):
        typ, sep, nm = m.group(1), m.group(2), m.group(3)
        if nm in _NAME_KEYWORDS:
            continue
        base = typ.split("<")[0].strip()
        segs = base.split("::")
        if segs[0] in _NAME_KEYWORDS and segs[0] not in _DECL_STARTERS:
            continue  # `return foo;`, `mutable`, ... — не объявление
        if re.match(r"\s*\(", text[m.end(1) :]):
            continue  # `Foo(bar)` — вызов, типовая позиция мнимая
        if text[m.start()] == "=" and m.start() > 0 and text[m.start() - 1] in "=!<>":
            continue  # `==`/`!=`/`<=`/`>=`: `a == B && c` — выражение,
            # а не объявление `B c` (иначе `static_assert` с `&&`
            # давал бы и «неизвестный тип», и ложный повтор).
        unknown = [
            s
            for s in segs
            if s not in _NAME_FUND
            and s not in types
            and s not in local_types
            and s not in idents
            and s not in _NAME_KEYWORDS
        ]
        if unknown:
            findings.append(f"{label}: unknown type `{base}`")
            continue
        k = m.end()
        while k < len(text) and text[k] in " \t\n":
            k += 1
        after = text[k] if k < len(text) else ""
        if after == "(" and "<" not in typ:
            # `Ret f(...)` (объявление/определение функции) или прямое
            # конструирование `T v(...)`: голым использованием шаблона
            # не считается, шаблонный гейт ниже его пропускает.
            pass
        elif "<" not in typ:
            # Голое использование шаблона без аргументов (`fn::Vec v`):
            # у шаблона есть параметры без default — без `<>` имя
            # не обозначает тип и пример не компилируется. Короткие
            # имена сталкиваются с обычными типами (`script::Every` vs
            # шаблонный `scopes::Every`), поэтому одноимённый обычный
            # тип в любом неймспейсе даёт leniency. Инициализация
            # списком (`H{...}`) — тоже leniency: CTAD выводит аргументы
            # (карты конструкторов нет, недоказуемо); `T v;`, `T v = x;`
            # и указатели/ссылки на голый шаблон флагуются всегда.
            b = base.strip()
            tm = [q for q in tmpl_req if q == b or q.endswith("::" + b)]
            is_ptr = bool(re.search(r"[*&]", sep))
            list_init = after == "{" or (
                after == "=" and text[k + 1 : k + 16].lstrip()[:1] == "{"
            )
            if (
                tm
                and _short_type(b) not in local_types
                and not any(
                    t not in tmpl_req and (t == b or t.endswith("::" + b))
                    for t in types_ns
                )
                and (is_ptr or not list_init)
            ):
                findings.append(
                    f"{label}: `{b}` is a template, "
                    "missing arguments (does not compile: "
                    f"use `{b}<...>` instead)"
                )
                continue
        # Строковый литерал в переменную именованного SDK-типа здесь НЕ
        # ловим: у конфиг-типов (`HotState`, `UI::Var`, `dx::Toggle`,
        # `fn::Manifest`) строковые конструкторы легальны, а карты
        # конструкторов в индексе нет — без неё проверка даёт ложные
        # находки на валидном коде. Звуковое подмножество (фундаментальные
        # типы и единицы измерения без строковых конструкторов) покрывает
        # статический _STR_ASSIGN_RE ниже.
        init = _init_after(m.end())
        if init is None and after == "(":
            # Прямое конструирование `T v(args)` (`dota::Distance d(5)`):
            # иначе числовой/bool-литералы в paren-форме уходили от сверки.
            # Объявление функции (`Ret f(T x)`, определение с `{`/`:`)
            # и списки из нескольких аргументов — не инициализатор.
            content, end = _call_args_at(text, k)
            if content is not None:
                rest = text[end : end + 16].lstrip()
                declish = bool(
                    re.match(
                        r"^(?:const\s+)?[A-Za-z_][\w:]*\s+[A-Za-z_]\w*\s*[,)=]", content
                    )
                )
                if (
                    not rest.startswith("{")
                    and not rest.startswith(":")
                    and not declish
                    and len(_split_top(content)) == 1
                ):
                    init = content.strip()
        if init is not None:
            findings.extend(
                _check_init_type(_short_type(base), init, f"`{base.strip()} {nm}`")
            )
    for m in _NAME_CALL_RE.finditer(text):
        name = m.group(1)
        if name in _NAME_KEYWORDS or name in declared or name in macros:
            continue
        j, depth, k = m.end(), 1, m.end()
        while k < len(text) and depth:
            if text[k] == "(":
                depth += 1
            elif text[k] == ")":
                depth -= 1
            k += 1
        rest = text[k : k + 16].lstrip()
        line_start = text.rfind("\n", 0, m.start()) + 1
        pm = _NAME_FUNC_PREFIX_RE.search(text[line_start : m.start()])
        if pm:
            toks = [
                x
                for x in pm.group(2).replace("*", " ").replace("&", " ").split()
                if x
                not in (
                    "const",
                    "constexpr",
                    "static",
                    "inline",
                    "virtual",
                    "explicit",
                    "friend",
                    "unsigned",
                    "signed",
                    "long",
                    "short",
                )
            ]
            if toks and (
                toks[0] in _NAME_FUND
                or toks[0] in types
                or toks[0] in local_types
                or "::" in toks[0]
            ):
                declared.add(name)  # `Type name(` — объявление
                continue
        head = text[k : k + 64].split(";", 1)[0]
        if "{" in head or rest.startswith(":"):
            declared.add(name)  # определение (в т.ч. `) noexcept {`)
            continue
        if name not in idents:
            findings.append(f"{label}: unknown call `{name}`")
            continue
        if name in types or name in local_types:
            continue  # `Damage(5)`: конструирование, а не вызов
        cands = by_short.get(name)
        if cands:
            a_text, a_raw = _args(m.end() - 1)
            findings.extend(_arity_findings(label, name, a_text, a_raw, cands))
            findings.extend(
                _numeric_arg_findings(
                    label, name, a_raw, cands, pk_by_short.get(name, []), idx
                )
            )
            findings.extend(
                _unit_arg_findings(name, a_raw, cands, pk_by_short.get(name, []))
            )
    # Вызовы с явными шаблонными аргументами (`GetAbility<T>(...)`):
    # арность сверяется как у обычных вызовов, когда сигнатура известна
    # (ресивер фрагмента нетипизирован — та же консервативность, что ниже).
    for tmpl_re, dot in ((_TMPL_CALL_RE, ""), (_TMPL_MEMBER_RE, ".")):
        for m in tmpl_re.finditer(text):
            name = m.group(1)
            if name in _NAME_KEYWORDS or name in declared or name in macros:
                continue
            if not dot and text[max(0, m.start() - 5) : m.start()].endswith("std::"):
                continue  # `std::span<T>(...)`: не символ SDK
            if name not in idents and name not in bare_fns:
                findings.append(f"{label}: unknown call `{dot}{name}`")
                continue
            if name in types or name in local_types:
                continue
            cands = by_short.get(name)
            if cands:
                a_text, a_raw = _args(m.end() - 1)
                findings.extend(
                    _arity_findings(label, dot + name + "<...>", a_text, a_raw, cands)
                )
                findings.extend(
                    _unit_arg_findings(
                        dot + name + "<...>", a_raw, cands, pk_by_short.get(name, [])
                    )
                )
    for m in _NAME_QUAL_RE.finditer(text):
        chain = m.group(1)
        if chain in quals or chain in qsuffix:
            tail = chain.split("::")[-1]
            if tail not in types and tail not in local_types:
                rest_q = text[m.end() :]
                stripped_q = rest_q.lstrip()
                if stripped_q.startswith("("):
                    open_idx = m.end() + (len(rest_q) - len(stripped_q))
                    a_text, a_raw = _args(open_idx)
                    pairs = _cands_for_qual(chain)
                    findings.extend(
                        _arity_findings(
                            label, chain, a_text, a_raw, [a for a, _ in pairs]
                        )
                    )
                    findings.extend(
                        _numeric_arg_findings(
                            label,
                            chain,
                            a_raw,
                            [a for a, _ in pairs],
                            [k for _, k in pairs],
                            idx,
                        )
                    )
                    findings.extend(
                        _unit_arg_findings(
                            chain, a_raw, [a for a, _ in pairs], [k for _, k in pairs]
                        )
                    )
            continue
        segs = chain.split("::")
        if segs[0] in declared or segs[0] in local_types:
            continue  # область видимости сниппета
        resolved = False
        for k in range(1, len(segs) + 1):
            pre = "::".join(segs[:k])
            if k > 1 and (pre in quals or pre in qsuffix):
                resolved = True  # ведущий путь — функция/квалифайр
                break
            if any(t == pre or t.endswith("::" + pre) for t in types_ns):
                resolved = True  # ведущий путь — тип (`ItemId::Blink`)
                break
        if not resolved:
            if segs[-1] in bare_fns and all(
                s in types or s in macros or s in idents or s in _NAME_KEYWORDS
                for s in segs
            ):
                continue  # известная функция (неймспейс мог съехать в парсере)
            if segs[-1] in types:
                if any(t == chain or t.endswith("::" + chain) for t in types_ns):
                    continue  # короткая форма под `using namespace dota`
                owned = [t for t in types_ns if t.split("::")[-1] == segs[-1]]
                if owned:
                    findings.append(
                        f"{label}: unknown name `{chain}` "
                        f"(did you mean `{sorted(owned)[0]}`?)"
                    )
                    continue
            if all(
                s in types or s in macros or s in idents or s in _NAME_KEYWORDS
                for s in segs
            ):
                continue
            bad = [
                s
                for s in segs
                if s not in types
                and s not in macros
                and s not in idents
                and s not in _NAME_KEYWORDS
            ][0]
            findings.append(f"{label}: unknown name `{chain}` (no `{bad}`)")
            continue
        # Ведущий путь резолвится (тип/функция), а вся цепочка — нет:
        # хвост обязан быть известным членом (World::NoSuchMethodXYZ).
        tail = segs[-1]
        if (
            tail in bare_fns
            or tail in macros
            or tail in idents
            or tail in types
            or tail in declared
            or tail in local_types
            or tail in _NAME_KEYWORDS
        ):
            continue
        findings.append(f"{label}: unknown name `{chain}`")
    # Вызовы членов (`me.Foo(`, `p->Foo(`): имя обязано быть символом SDK
    # (bare_fns/idents), макросом или объявленным в блоке; обращения к полям
    # без вызова (`.prio = ...`) не проверяются — карты членов в индексе нет.
    # Арность сверяется против всех одноимённых членов SDK сразу: ресивер
    # фрагмента нетипизирован, поэтому находка — только когда НИ ОДИН
    # одноимённый член не принимает столько аргументов (иначе пример может
    # компилироваться — недоказуемо, гейт молчит).
    for m in _MEMBER_CALL_RE.finditer(text):
        name = m.group(1)
        if name in _NAME_KEYWORDS or name in declared or name in macros:
            continue
        if name not in idents and name not in bare_fns:
            findings.append(f"{label}: unknown member call `.{name}`")
            continue
        # Ресивер + точка + вызов — это всегда вызов, даже когда имя
        # совпадает с типом (`me.Health()` при единице `Health`): скип
        # конструкторов действует только для голых вызовов (`Damage(5)`).
        cands = by_short.get(name)
        if cands:
            a_text, a_raw = _args(m.end() - 1)
            findings.extend(_arity_findings(label, "." + name, a_text, a_raw, cands))
            findings.extend(
                _numeric_arg_findings(
                    label, "." + name, a_raw, cands, pk_by_short.get(name, []), idx
                )
            )
            findings.extend(
                _unit_arg_findings("." + name, a_raw, cands, pk_by_short.get(name, []))
            )
    # Голые использования (`return x;`, `x + 1`): имя обязано быть объявлено
    # в блоке, словом SDK, макросом или типом; иначе пример не соберётся.
    for m in _BARE_USE_RE.finditer(text):
        name = m.group(1)
        if (
            name in _NAME_KEYWORDS
            or name in declared
            or name in macros
            or name in idents
            or name in types
            or name in local_types
        ):
            continue
        findings.append(f"{label}: unknown name `{name}`")
    # Синтаксические классы ошибок компилятора (вне комментариев/директив;
    # литералы: `= "..."` — валидно, проверяется raw-текстом с литералами).
    for m in _MISSING_INIT_RE.finditer(raw):
        findings.append(f"{label}: `=` without an expression (does not compile)")
    for m in _DANGLING_OP_RE.finditer(text):
        findings.append(f"{label}: dangling operator before `;` (does not compile)")
    for line in text.splitlines():
        if _MISSING_SEMI_RE.search(line):
            findings.append(
                f"{label}: missing `;` between declarations (does not compile)"
            )
            break
    for line in text.splitlines():
        if _STACKED_LIT_RE.search(line):
            findings.append(
                f"{label}: stacked literals without an operator (does not compile)"
            )
            break
    if _BAD_DEREF_RE.search(text):
        findings.append(
            f"{label}: unary `*` before a numeric literal (does not compile)"
        )
    if _ELLIPSIS_INIT_RE.search(text):
        findings.append(
            f"{label}: `...` placeholder in an initializer "
            "(does not compile: fill it in or sketch "
            "it as ```c++)"
        )
    if (
        _CORO_RE.search(text)
        and "Task<" not in text
        and re.search(r"\)\s*(?:const\s*)?(?:noexcept\s*)?\{", text)
    ):
        # Только когда блок показывает целую функцию (есть `) {` тела):
        # фрагмент-выдержка без определения может быть телом корутины,
        # а целая функция без Task< — точно нет.
        findings.append(
            f"{label}: co_await/co_return/co_yield outside "
            "a coroutine (does not compile)"
        )
    # Статический гейт строки-в-число — тоже здесь, чтобы прямые пробы
    # _check_names ловили `Health h = "hello"` без обёртки _check_docs_dir
    # (в _check_docs_dir для примеров он не дублируется).
    findings.extend(
        f"{label}: string literal into `{m.group(1)}` (does not compile)"
        for m in _STR_ASSIGN_RE.finditer(code)
    )
    # Смешение единиц в бинарных `+`/`-` (E1203): `d + t`, `Distance{..} +
    # Duration{..}` — ни члены, ни свободные операторы units.hpp такого нет.
    findings.extend(_unit_binop_findings())
    # Присваивание чужой единицы после объявления (`d = Duration{...}`,
    # `d += t`): инициализатор в объявлении уже покрыт _check_init_type,
    # поэтому строки-объявления (`Type name =`) здесь пропускаются.
    for m in re.finditer(
        r"(?<![A-Za-z0-9_:])([A-Za-z_]\w*)\s*"
        r"([+-]?=)(?![=>])",
        text,
    ):
        op_at = m.start(2)
        if op_at > 0 and text[op_at - 1] in "<>=!+-*/%&|^":
            continue  # `<=`/`==` — сравнение, а не присваивание
        j = m.start(1) - 1
        while j >= 0 and text[j] in " \t\n":
            j -= 1
        if j >= 0 and (text[j].isalnum() or text[j] in "_:>*&)]"):
            continue  # объявление (`Type name =`) или член/индекс
        name = m.group(1)
        if name in const_vars and (j < 0 or text[j] != "["):
            # Присваивание в `const`/`constexpr` (`x = 2` после
            # `const int x = 1`): настоящий компилятор отклоняет.
            # Объявления (`Type name =`) отсеяны выше j-проверкой,
            # init-capture (`[x = ...]`) — своей областью.
            findings.append(
                f"{label}: `{name}` is const, assignment (does not compile)"
            )
            continue
        want = var_types.get(name)
        if want not in _UNITS:
            continue
        k, depth, n = m.end(), 0, len(text)
        while k < n:
            ch = text[k]
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                if depth == 0:
                    break
                depth -= 1
            elif ch == ";" and depth == 0:
                break
            k += 1
        got = _unit_of(text[m.end() : k])
        if got and got != want:
            findings.append(
                f"{label}: `{name}` is `{want}`, assigned `{got}` (does not compile)"
            )
    # Возврат из функции с известным типом (обобщённый, не только единицы):
    # `return;` в не-void, значение в void, чужой литерал/тип в
    # типизированную (`return true;` из `Distance`, `return h;` (`CHero`)
    # из `int`, `return Duration{...}` из `Distance`). Без предшествующего
    # определения (фрагмент без сигнатуры) и при недоказуемом выражении
    # (арифметика, тернарники, неизвестные имена) гейт молчит.
    def_spans = [
        d
        for d in re.finditer(
            r"([A-Za-z_][\w:]*)\s+[A-Za-z_]\w*\s*\([^;{}]*\)\s*"
            r"(?:const\s*)?(?:noexcept\s*)?\{",
            text,
        )
    ]

    def _expr_rets(expr, eraw):
        """(rets, unknown): известные типы return-выражения + недоказуемость.

        Литералы — точные псевдо-типы (`lit:num`/`lit:bool`/`lit:str`);
        голое имя — из соседних объявлений; вызов — объединение возвратов
        (локальные определения + все перегрузки SDK); `T{...}`/`T(...)` —
        сам T. Сложное (арифметика, тернарник) — unknown: его разбирают
        _unit_of и бинарный гейт, здесь тишина вместо выдуманных находок.
        """
        e = expr.strip()
        while e[:1] in ("+", "-", "!", "~", "*", "&"):
            e = e[1:].strip()
        if not e:
            return set(), False
        lit = eraw.strip()
        while len(lit) >= 2 and lit[0] == "(" and lit[-1] == ")":
            lit = lit[1:-1].strip()
        if lit.startswith('"'):
            return {"lit:str"}, False
        if lit in ("true", "false"):
            return {"lit:bool"}, False
        if _NUM_LIT_RE.match(lit):
            return {"lit:num"}, False
        m_ctor = re.match(r"^([A-Za-z_][\w:]*)\s*[\(\{]", e)
        if (
            m_ctor
            and _short_type(m_ctor.group(1)) in types
            and m_ctor.group(1) not in declared
        ):
            return {_short_type(m_ctor.group(1))}, False
        if re.fullmatch(r"[A-Za-z_]\w*", e):
            return ({var_types[e]}, False) if e in var_types else (set(), True)
        m_qcall = re.match(r"^([A-Za-z_][\w:]*(?:::[A-Za-z_]\w*)+)\s*\(", e)
        if m_qcall:
            raw_rets = _rets_for_qual(m_qcall.group(1))
            return (
                {_short_type(r) for r in raw_rets},
                any(
                    not r or r == "auto" or not _kind_of(_short_type(r), idx)
                    for r in raw_rets
                ),
            )
        m_call = re.match(
            r"^(?:[A-Za-z_][\w:]*\s*(?:\.|->)\s*)?"
            r"([A-Za-z_]\w*)\s*\(",
            e,
        )
        if m_call:
            callee = m_call.group(1)
            if callee in types or callee in local_types:
                return {callee}, False  # конструирование
            return _call_rets(callee)
        return set(), True

    for m in re.finditer(r"\b(?:return|co_return)\s*([^;]*);", text):
        if any(ls <= m.start() < le for ls, le in lambda_spans):
            continue  # возврат лямбды: её тип сверху недоказуем
        expr = m.group(1)
        eraw = raw[m.start(1) : m.end(1)]
        want = ""
        for d in def_spans:
            if d.start() < m.start():
                want = _short_type(d.group(1))
        if not want or want == "auto":
            continue
        wk = _kind_of(want, idx)
        if not expr.strip():
            if want != "void":
                findings.append(
                    f"{label}: returns nothing from `{want}` "
                    "function (does not compile)"
                )
            continue
        rets, unknown = _expr_rets(expr, eraw)
        if want == "void":
            if not unknown and rets and rets != {"void"}:
                findings.append(
                    f"{label}: returns `{sorted(rets)[0]}` "
                    "from void function (does not compile)"
                )
            continue
        if "lit:str" in rets:
            if wk in ("unit", "fund", "enum"):
                findings.append(
                    f"{label}: returns a string from `{want}` "
                    "function (does not compile)"
                )
            continue
        if "lit:num" in rets or "lit:bool" in rets:
            if wk in ("unit", "enum"):
                findings.append(
                    f"{label}: returns `{sorted(rets)[0]}` "
                    f"from `{want}` function (does not compile)"
                )
            continue
        if not rets or unknown:
            continue
        if any(r == want for r in rets):
            continue
        if wk == "fund":
            bad = [r for r in rets if _kind_of(r, idx) in ("unit", "class")]
            if bad and len(bad) == len(rets):
                findings.append(
                    f"{label}: returns `{sorted(bad)[0]}` "
                    f"from `{want}` function (does not compile)"
                )
        elif wk == "unit":
            findings.append(
                f"{label}: returns `{sorted(rets)[0]}` "
                f"from `{want}` function (does not compile)"
            )
        elif wk in ("class", "enum"):
            bad = [
                r
                for r in rets
                if _kind_of(r, idx) in ("unit", "fund")
                or (wk == "enum" and _kind_of(r, idx) == "class")
            ]
            if bad and len(bad) == len(rets):
                findings.append(
                    f"{label}: returns `{sorted(bad)[0]}` "
                    f"from `{want}` function (does not compile)"
                )
    # Повторное объявление в том же скоупе (`int probe_x; int probe_x;`):
    # настоящая ошибка компилятора. Параметры (после них `,`/`)`),
    # объявления в заголовках for/if/switch (своя область) и повторы
    # в разных скоупах (`{...}`) повтором не считаются.
    scrubbed = _blank_cond_headers(text)
    seen_scopes: dict = {}
    scope_stack = [0]
    next_scope = 1
    pos = 0
    for m in _NAME_VAR_RE.finditer(scrubbed):
        if (
            scrubbed[m.start()] == "="
            and m.start() > 0
            and scrubbed[m.start() - 1] in "=!<>"
        ):
            continue  # `==`/`!=`/`<=`/`>=` — выражение, не объявление
        # (тот же гард, что в гейте типов выше).
        # Разделитель (`{`/`;`/...) принадлежит объемлющему синтаксису:
        # счёт скоупов доводим до начала типа, иначе `{ int x;` получил
        # бы внешний скоп и повтор в том же блоке не находился.
        while pos < m.start(1):
            ch = scrubbed[pos]
            if ch == "{":
                scope_stack.append(next_scope)
                next_scope += 1
            elif ch == "}":
                if len(scope_stack) > 1:
                    scope_stack.pop()
            pos += 1
        k = m.end()
        while k < len(scrubbed) and scrubbed[k] in " \t\n":
            k += 1
        if (scrubbed[k : k + 1] or " ") not in "=;[{":
            continue  # параметр, вызов, поле-присваивание — не счёт
        nm = m.group(3)
        if nm in _NAME_KEYWORDS:
            continue
        base = m.group(1).split("<")[0].strip()
        segs = base.split("::")
        if segs[0] in _NAME_KEYWORDS and segs[0] not in _DECL_STARTERS:
            continue
        if re.match(r"\s*\(", scrubbed[m.end(1) :]):
            continue
        if any(
            s not in _NAME_FUND
            and s not in types
            and s not in local_types
            and s not in idents
            and s not in _NAME_KEYWORDS
            for s in segs
        ):
            continue  # чужой тип: не объявление (см. гейт типов выше)
        key = (scope_stack[-1], nm)
        if key in seen_scopes:
            findings.append(
                f"{label}: `{nm}` redeclared in the same scope (does not compile)"
            )
        else:
            seen_scopes[key] = True
    return findings


def _check_str_assign(code, label):
    """Строковый литерал в числовую/единичную переменную (примеры и эскизы).

    Именованные типы не трогаем: у конфиг-типов строковые конструкторы
    легальны (`HotState`, `UI::Var`, `dx::Toggle`), а без карты
    конструкторов это были бы ложные находки.
    """
    return [
        f"{label}: string literal into `{m.group(1)}`(does not compile)"
        for m in _STR_ASSIGN_RE.finditer(code)
    ]


def _lint_text(text: str, label: str, base: int = 0) -> list[str]:
    """Findings of the AGENTS.md §2/§3 bans in text (1-based from base)."""
    findings: list[str] = []
    for rx, msg in _PREFLIGHT:
        for n, line in enumerate(_strip_code(text).splitlines(), 1):
            if rx.search(line):
                findings.append(f"{label}:{base + n}: {msg}")
    rx, msg = _STR_CALL
    for n, line in enumerate(_strip_code(text, keep_strings=True).splitlines(), 1):
        if rx.search(line):
            findings.append(f"{label}:{base + n}: {msg}")
    return findings


def _check_balance(text: str, label: str, base: int = 0) -> list[str]:
    """Unbalanced ()[]{} in code without comments/literals."""
    pairs = {")": "(", "]": "[", "}": "{"}
    stack: list[tuple[str, int]] = []
    for n, line in enumerate(_strip_code(text).splitlines(), 1):
        for ch in line:
            if ch in "([{":
                stack.append((ch, n))
            elif ch in ")]}":
                if not stack or stack[-1][0] != pairs[ch]:
                    return [f"{label}:{base + n}: unbalanced {ch}"]
                stack.pop()
    if stack:
        return [f"{label}:{base + stack[-1][1]}: unclosed {stack[-1][0]}"]
    return []


def _docs_examples(
    root: Path,
) -> tuple[list[tuple[str, int, str]], list[tuple[str, int, str]], list[str]]:
    """(examples, illustrations, unreadable-file/stale-fence findings).

    examples — каждый ```cpp блок (ровно этот fence, без info-строки) из
    каждого docs/*.md (_docs_example_files: кортеж + discovery новых
    файлов): компилируемый пример, полный гейт (_check_names).
    illustrations — каждый ```c++ блок из тех же файлов: эскиз
    проектного/будущего API, который ещё не существует и потому не может
    компилироваться; это НЕ пример — только баланс, запреты и
    строка-в-число. ```cpp с info-строкой (старый `cpp,sketch` и любой
    другой суффикс) — находка: выбери ```cpp для примера или ```c++ для
    эскиза, третьего не дано.
    """
    examples: list[tuple[str, int, str]] = []
    illustrations: list[tuple[str, int, str]] = []
    missing: list[str] = []
    for name in _docs_example_files(root):
        try:
            text = (root / name).read_text(encoding="utf-8")
        except OSError as e:
            missing.append(f"{name}: cannot read ({e})")
            continue
        for m in re.finditer(r"```cpp[ \t]*\n(.*?)```", text, re.S):
            first = text.count("\n", 0, m.start(1)) + 1
            examples.append((name, first, m.group(1)))
        for m in re.finditer(r"```c\+\+[ \t]*\n(.*?)```", text, re.S):
            first = text.count("\n", 0, m.start(1)) + 1
            illustrations.append((name, first, m.group(1)))
        for m in re.finditer(r"```cpp,([^\n]*)\n", text):
            ln = text.count("\n", 0, m.start()) + 1
            missing.append(
                f"{name}:{ln}: unknown ```cpp info `{m.group(1).strip()}` "
                "(use bare ```cpp for a compiling example or ```c++ "
                "for a future-API illustration)"
            )
    return examples, illustrations, missing


def _check_docs_dir(root: Path) -> list[str]:
    """Example findings under root (no page-freshness; see cmd_docs).

    Every ```cpp block in every docs/*.md (_docs_example_files) is a
    compiling example: balance + bans + the string-into-number check +
    full _check_names (names against the SDK index, arity/literal types
    against real signatures, compiler-grade syntax classes). Every
    ```c++ block is a future-API illustration, not an example: balance
    + bans + string-into-number only. The SDK name/signature index is
    built once and cached, fail closed when unreadable. No per-file or
    per-block exemptions.
    """
    findings: list[str] = []
    examples, illustrations, missing = _docs_examples(root)
    findings.extend(missing)
    for rel, first, code in illustrations:
        findings.extend(_check_balance(code, rel, first - 1))
        findings.extend(_lint_text(code, rel, first - 1))
        findings.extend(_check_str_assign(code, f"{rel}:{first}"))
    by_file: dict[str, list[tuple[int, str]]] = {}
    for rel, first, code in examples:
        findings.extend(_check_balance(code, rel, first - 1))
        findings.extend(_lint_text(code, rel, first - 1))
        # Строка-в-число для примеров — внутри _check_names (там же рядом
        # арность и синтаксис, без дублей); здесь только иллюстрации выше.
        by_file.setdefault(rel, []).append((first, code))
    try:
        idx = _sdk_names()
    except Exception as e:  # noqa: BLE001 — fail closed, not traceback
        findings.append(f"docs: SDK name index unreadable ({e})")
        return findings
    for rel, strict in by_file.items():
        # Общий контекст файла: сниппеты одного документа делят героев,
        # конфиги и хелперы (`lion`, `cfg`, `TryHex` из соседнего фрагмента).
        file_declared: set[str] = set()
        file_types: set[str] = set()
        file_vars: dict[str, str] = {}
        file_const: set[str] = set()
        for _, code in strict:
            block = _block_text(code)
            d, t = _scan_decls(block, idx)
            file_declared |= d
            file_types |= t
            file_vars.update(_scan_var_types(block, idx))
            file_const |= _scan_const_vars(block, idx)
        for first, code in strict:
            findings.extend(
                _check_names(
                    code,
                    f"{rel}:{first}",
                    idx,
                    file_declared,
                    file_types,
                    file_vars,
                    file_const,
                )
            )
    return findings


# U-13 (review round 1): ```cpp blocks are compiled for real, not just
# linted. Prelude matches the documented writing style (dota namespace +
# literals); each block is tried at global scope (classes/functions) and,
# when it has no #include lines, as a function body (statement recipes).
_DOCS_COMPILE_PRELUDE = (
    "#pragma once\n"
    "#include <dota/dota.hpp>\n"
    "#include <fn/fn.hpp>\n"
    "using namespace dota;\n"
    "using namespace dota::literals;\n"
)
_DOCS_COMPILE_FLAGS = (
    "-std=c++20",
    "-fno-exceptions",
    "-fno-rtti",
    "-Wno-deprecated-declarations",
)
_DOCS_ILLUSTRATIONS = Path("docs") / "illustrations.json"


def _compile_one_docs_example(
    cxx: str,
    inc: Path,
    pch: str | None,
    td: Path,
    idx: int,
    first: int,
    rel: str,
    code: str,
) -> str | None:
    """None when the block compiles, else one finding line."""
    modes = [("global", code)]
    if "#include" not in code:
        body = "\n".join(
            ln for ln in code.splitlines() if not ln.strip().startswith("#include")
        )
        modes.append(("func", "void __doc_probe() {\n" + body + "\n}\n"))
    errors: list[tuple[str, str]] = []
    for mode, body in modes:
        src = body if pch else _DOCS_COMPILE_PRELUDE + "\n" + body
        path = td / f"example_{idx}_{mode}.cpp"
        path.write_text(src, encoding="utf-8")
        cmd = [cxx, *_DOCS_COMPILE_FLAGS, "-fsyntax-only", "-I", str(inc)]
        if pch:
            cmd += ["-include-pch", pch]
        cmd.append(str(path))
        try:
            proc = subprocess.run(cmd, capture_output=True, text=True, timeout=120)
        except (OSError, subprocess.TimeoutExpired) as e:
            errors.append((mode, f"compiler did not finish ({e})"))
            continue
        if proc.returncode == 0:
            return None
        errs = [
            ln.strip().replace(str(path), f"{rel}:{first}")
            for ln in proc.stderr.splitlines()
            if "error:" in ln
        ]
        if not errs:
            errs = [ln.strip() for ln in proc.stderr.splitlines()[:3]]
        errors.append((mode, "; ".join(errs[:3])))
    mode, msg = min(errors, key=lambda e: len(e[1]))
    return f"{rel}:{first}: example does not compile ({mode}): {msg}"


def _compile_docs_examples(
    root: Path, examples: list[tuple[str, int, str]]
) -> list[str]:
    """Real compile gate: every ```cpp block as a syntax-only TU over SDK."""
    if not examples:
        return []
    cxx = next((shutil.which(n) for n in ("clang++", "g++") if shutil.which(n)), None)
    if not cxx:
        return ["docs: no clang++/g++ found for the example compile gate"]
    inc = root / "sdk" / "include"
    if not inc.is_dir():
        return [f"docs: {inc} missing for the example compile gate"]
    with tempfile.TemporaryDirectory() as td_s:
        td = Path(td_s)
        pch: str | None = None
        if Path(cxx).name.startswith("clang"):
            pre = td / "prelude.hpp"
            pre.write_text(_DOCS_COMPILE_PRELUDE, encoding="utf-8")
            pch_path = td / "prelude.pch"
            cmd = [
                cxx,
                *_DOCS_COMPILE_FLAGS,
                "-I",
                str(inc),
                "-x",
                "c++-header",
                str(pre),
                "-o",
                str(pch_path),
            ]
            try:
                proc = subprocess.run(cmd, capture_output=True, text=True, timeout=240)
            except (OSError, subprocess.TimeoutExpired) as e:
                return [f"docs: prelude compile failed ({e})"]
            if proc.returncode != 0:
                msg = "; ".join(
                    ln.strip() for ln in proc.stderr.splitlines() if "error:" in ln
                )[:300]
                return [f"docs: prelude compile failed: {msg}"]
            pch = str(pch_path)
        workers = max(1, min(4, os.cpu_count() or 2))
        with ThreadPoolExecutor(max_workers=workers) as pool:
            fut = [
                pool.submit(
                    _compile_one_docs_example, cxx, inc, pch, td, i, first, rel, code
                )
                for i, (rel, first, code) in enumerate(examples)
            ]
            return [r for f in fut if (r := f.result()) is not None]


def _check_docs_illustrations(
    root: Path, illustrations: list[tuple[str, int, str]]
) -> list[str]:
    """```c++ sketches are bounded: explicitly listed with a reason, exact
    per-file count in docs/illustrations.json. Any new ```c++ block fails
    until the manifest is updated and justified."""
    actual: dict[str, int] = {}
    for rel, _first, _code in illustrations:
        actual[rel] = actual.get(rel, 0) + 1
    path = root / _DOCS_ILLUSTRATIONS
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
        files = data["files"]
        if not isinstance(files, dict):
            raise ValueError("files must be an object")
    except (OSError, ValueError, KeyError, TypeError) as e:
        return [f"{_DOCS_ILLUSTRATIONS.as_posix()} unreadable ({e})"]
    findings: list[str] = []
    for rel, n in sorted(actual.items()):
        ent = files.get(rel)
        if not isinstance(ent, dict):
            findings.append(
                f"{rel}: {n} ```c++ illustration(s) not listed in "
                f"{_DOCS_ILLUSTRATIONS.as_posix()}"
            )
            continue
        if not str(ent.get("reason", "")).strip():
            findings.append(
                f"{rel}: illustration reason is empty in "
                f"{_DOCS_ILLUSTRATIONS.as_posix()}"
            )
            continue
        if ent.get("count") != n:
            findings.append(
                f"{rel}: {n} ```c++ illustration(s), manifest says "
                f"{ent.get('count')}; update {_DOCS_ILLUSTRATIONS.as_posix()} "
                "with a reason"
            )
    for rel in sorted(files):
        if rel not in actual:
            findings.append(
                f"{_DOCS_ILLUSTRATIONS.as_posix()}: lists {rel} with no ```c++ blocks"
            )
    return findings


def cmd_docs(args: argparse.Namespace) -> int:
    as_json = getattr(args, "json", False)
    if not getattr(args, "check", False):
        return _fail(
            "F3N_USAGE",
            "usage: f3n docs --check",
            as_json,
            "проверка примеров и свежести страниц API",
        )
    findings = _check_docs_dir(REPO)
    examples, illustrations, _ = _docs_examples(REPO)
    findings.extend(_check_docs_illustrations(REPO, illustrations))
    findings.extend(_compile_docs_examples(REPO, examples))
    try:
        import api_docs as _ad

        for name in _ad.check_fresh(_ad.collect()):
            findings.append(
                f"docs/api/{name}: stale, run python tools/api_docs.py --gen"
            )
    except Exception as e:  # noqa: BLE001 — битый IR/JSON тоже находка
        findings.append(f"docs/api: freshness unreadable ({e})")
    scope = f"{len(examples)} examples, {len(illustrations)} illustrations"
    if findings:
        if as_json:
            _emit({"ok": False, "findings": findings, "scope": scope}, True)
        else:
            print(f"f3n docs --check FAIL: {len(findings)} finding(s) ({scope}):")
            for f in findings:
                print("  " + f)
        return 1
    if as_json:
        _emit(
            {"ok": True, "scope": scope, "hint": "examples compile, api pages fresh"},
            True,
        )
    else:
        print(f"ok f3n docs --check: examples compile, api pages fresh ({scope})")
    return 0


def _emit(payload: dict, as_json: bool) -> None:
    if as_json:
        print(json.dumps(payload, ensure_ascii=False, sort_keys=True))


def _fail(code: str, text: str, as_json: bool, hint: str = "") -> int:
    if as_json:
        _emit({"ok": False, "code": code, "error": text, "hint": hint}, True)
    else:
        print(f"f3n FAIL [{code}]: {text}")
        if hint:
            print(f"  = помощь: {hint}")
    # Docstring contract: 0 ok, 1 check failure, 2 usage error.
    return 2 if code == "F3N_USAGE" else 1


_STYLE_SNIPPETS = {
    "think": """  void Think(dota::Tick<dota::TickPhase::Think>, dota::WorldView &w) {
    if (!cfg.enabled.Get()) return;
    dota::CHero me = w.LocalHero();
    if (!me || !me.IsAlive()) return;
    for (dota::CHero foe : w.Heroes().EnemiesOf(me).Alive()
             .InRadiusOf(me, cfg.search_radius.Get())) {
      (void)foe;
    }
  }""",
    "script": """  dota::Task<void> Combo(dota::GameCtx g, dota::Hero t) {
    (void)t;
    co_await g.Next<ev::Death>();
  }""",
    "on": """  void StyleOnCast(const ev::AbilityCast &e) {
    (void)e;
  }
  dota::On<ev::AbilityCast, &BODY::StyleOnCast, dota::policy::Latest> style_on_cast_{};""",
    "rx": """  fn::rx::Computed<bool> killable_{[&] { return cfg.enabled.Get(); }};
  bool Killable() const { return killable_.Get(); }""",
    "systems": """  void PickTargets(dota::q::Query<dota::Live<dota::CHero>, 8> q) { (void)q; }""",
    "chart": """  // Chart: Laning -> Combat -> Retreat (переходы по ev::, см. Y-08).
  // Состояние автомата — поле ниже; переходы двигайте в Think.
  // (Y-08: fn::bt/fn::chart из plan_v3 Q-08 в SDK пока нет — только это поле.)
  bool chart_in_combat_ = false;""",
    "tree": """  // Tree: Selector(Fallback(Sequence(...))) — см. Y-03, цена: обход ветви.
  // Обход фиксирован кодом Think (слева направо, первый успех ветви).
  // (Y-03: fn::bt из plan_v3 Q-08 в SDK пока нет — только это поле.)
  bool tree_fallback_armed_ = false;""",
    "utility": """  // Utility: варианты с весами, выбор argmax — см. Y-03.
  float Score(dota::Hero t) { (void)t; return 0.0f; }""",
    "rules": """  // Rules: «когда X, то Y», только изменившиеся факты (Rete) — см. Y-03.
  // fn::rule::When<LowHp, &BODY::Retreat> retreat_;""",
    "intent": """  // Intent: желаемое состояние + сверщик — см. Y-03.
  // dota::Intent<HoldingZone> hold_;""",
    "elm": """  // Elm: чистое Update без побочных эффектов — дёшево для ветвей W.
  // Model Update(Model m, Msg msg);""",
    "actor": """  // Actor: почтовый ящик на объект — см. Y-03.
  // fn::Mailbox<Orders> mailbox_;""",
    "dataflow": """  // Dataflow: граф узлов с портами — см. Y-03.
  // fn::Node<Input, Output> node_;""",
    "constraints": """  // Constraints: переменные и ограничения с лимитом времени — см. Y-03.
  // fn::Solver<Slots> solver_;""",
}

_FORM_NOTES = {
    "plugin": "класс dota::Plugin<T> с полями-подписками (основная форма)",
    "free": "свободные функции Think/OnInit/OnShutdown + манифест",
    "coroutine": "плагин-корутина dota::Task<void> Main() на всю жизнь",
    "systems": "набор fn::Systems<...> с порядком и RunIf",
    "reactive": "только сигналы и эффекты (индикаторы, панели)",
    "brain": "dota::prediction::SmoothedVelocity + aim-прогноз (умные плагины, I)",
    "data": "встроенные правила kFormRules с порогами + загрузчик без кода поведения",
    "features": "плагин из независимых частей-фич",
    "extension": "точка расширения dota::svc::Extension<Fn, N> для других",
    "service": "интерфейс через dota::svc::Publish, другие берут Need/Want",
    "middleware": "фильтр в конвейере ордеров/событий (M)",
}


def _form_body(struct: str, form: str) -> str:
    """Per-form scaffold chunk: extra members + FormInit/FormShutdown.

    Every form shares one shell (cfg, pending stash, Think, OnLoad/OnUnload,
    manifest, entry, tests — Y-04: identical manifest/rights/COFF mapping),
    but each form wires a DIFFERENT member on verified SDK names only.
    """
    if form == "plugin":
        return f"""  void FormOnKill(const ev::Killed &e) {{
    (void)e;
  }}
  dota::On<ev::Killed, &{struct}::FormOnKill, dota::policy::Latest> form_on_kill_{{}};
  bool FormInit() {{ return true; }}
  void FormShutdown() {{ }}"""
    if form == "free":
        return """  bool FormInit() { return FreeInit(); }
  void FormShutdown() { FreeShutdown(); }"""
    if form == "coroutine":
        return """  dota::Task<void> FormMain();  // сценарий на всю жизнь плагина
  bool FormInit() { return true; }
  void FormShutdown() { }"""
    if form == "systems":
        return """  struct FormSysA {};
  struct FormSysB {};
  fn::Systems<FormSysA, FormSysB> form_systems_{};
  static void FormSysATick() {}
  static void FormSysBTick() {}
  bool FormInit() { return true; }
  void FormShutdown() { }"""
    if form == "reactive":
        return """  fn::rx::Computed<bool> form_live_{[] { return true; }};
  bool FormLive() const { return form_live_.Get(); }
  bool FormInit() { return FormLive(); }
  void FormShutdown() { }"""
    if form == "brain":
        return """  dota::prediction::SmoothedVelocity form_vel_{};
  bool FormInit() { return true; }
  void FormShutdown() { }"""
    if form == "data":
        return """  static constexpr const char kFormRules[] =
      R"({"max_range": 1000, "retreat_hp": 350})";
  Distance form_max_range_{1500_u};
  bool FormInit() {
    if (const fn::KvNode *root = fn::ParseKvOrJson(kFormRules)) {
      if (const fn::KvNode *r = root->Get("max_range"))
        form_max_range_ = Distance{r->AsFloat(1000.0f)};
    }
    return true;
  }
  void FormShutdown() { }"""
    if form == "features":
        return """  struct FormFeatA {
    bool Init() { return true; }
    void Stop() {}
  };
  struct FormFeatB {
    bool Init() { return true; }
    void Stop() {}
  };
  FormFeatA form_a_{};
  FormFeatB form_b_{};
  bool FormInit() { return form_a_.Init() && form_b_.Init(); }
  void FormShutdown() {
    form_a_.Stop();
    form_b_.Stop();
  }"""
    if form == "extension":
        return """  dota::svc::Extension<void(), 4> form_ext_{};
  bool FormInit() { return true; }
  void FormShutdown() { }"""
    if form == "service":
        return """  dota::svc::Publish<uint32_t> form_out_{};
  bool FormInit() {
    form_out_.Write(0);
    return true;
  }
  void FormShutdown() { }"""
    if form == "middleware":
        return """  static bool FormAllowOrder(const OrderEvent &e) {
    (void)e;
    return true;  // M: здесь фильтры/логирование/арбитраж конвейера
  }
  bool FormInit() { return true; }
  void FormShutdown() { }"""
    return """  bool FormInit() { return true; }
  void FormShutdown() { }"""


_FORM_FREE_PREAMBLE = """namespace {
// Y-04 free: поведение — свободные функции, класс ниже только проводка к хосту.
bool FreeInit() { return true; }
void FreeShutdown() {}
}  // namespace

"""


def _caps_expr(caps: list[str]) -> str:
    return " | ".join(f"fn::caps::{c}" for c in caps) or "0"


def _editions() -> dict:
    """Codemod registry (SAM-230, plan_v3 V-03/V-04): single source is
    docs/api/editions.json (current edition + one codemod module per step).
    A step module honours the codemod_sam216 contract: process_text(text,
    is_md) -> (new_text, sites), findings(text, is_md) -> (deleted, manual)
    and run_apply_on(files, dry_run) -> exit code; comments and string
    literals are never rewritten (same masking discipline as fix_api)."""
    try:
        data = json.loads(
            (REPO / "docs" / "api" / "editions.json").read_text(encoding="utf-8")
        )
        if isinstance(data, dict) and isinstance(data.get("current_edition"), int):
            return data
    except (OSError, ValueError):
        pass
    return {}


def _current_edition() -> int:
    try:
        return int(_editions()["current_edition"])
    except (KeyError, TypeError, ValueError):
        # shortcut: editions.json unreadable (never in-repo); mirrors
        # fn::kCurrentEdition, the f3n self-test pins them together.
        return 2


def _render_plugin(
    name: str, form: str, style: str, caps: list[str], edition: int | None = None
) -> str:
    struct = "".join(w[:1].upper() + w[1:] for w in name.split("_"))
    snippet = _STYLE_SNIPPETS[style].replace("BODY", struct)
    body = _form_body(struct, form)
    preamble = _FORM_FREE_PREAMBLE if form == "free" else ""
    ed = _current_edition() if edition is None else edition
    return f"""// {name} (f3n new --form {form} --style {style}, SAM-213 / plan_v3 Y, U-01).
// {_FORM_NOTES[form]}.
// AGENTS.md: typed ids, typed units, no std containers, no exceptions/RTTI.
#include <dota/omni.hpp>

#include <dota/systems.hpp>
#include <fn/test.hpp>

using namespace dota;
using namespace dota::literals;

{preamble}struct {struct} {{
  struct Config {{
    config::Toggle enabled{{true}};
    config::Slider<Distance> search_radius{{900_u, 300_u, 1500_u}};
  }} cfg;

  // Отложенный ордер из Think: однослотный stash из тривиалов.
  // fn::Vec здесь запрещён: состояние с cfg проходит
  // WireReloadedState/reflect, а kFieldInstance<T> требует literal
  // (у fn::Vec не-constexpr деструктор; Limit CarryStashedBranches
  // в dota/reload.hpp — очереди не carried).
  OrderEvent pending_ev_{{}};
  bool has_pending_ = false;

  size_t PendingSize() const noexcept {{ return has_pending_ ? 1 : 0; }}

  void StageOrder(const OrderEvent &ev) noexcept {{
    pending_ev_ = ev;
    has_pending_ = true;
  }}

{snippet}

{body}

  void Orders(Tick<TickPhase::Orders>, WorldView &) {{
    if (!has_pending_) return;
    has_pending_ = false;
    // Маяк уже Orders: SubmitPhased выдаёт сразу, очередь не нужна.
    fn::Vec<OrderEvent, 4> sink{{}};
    PhaseGate::SubmitPhased(pending_ev_, sink);
  }}

  bool OnLoad() {{ return FormInit(); }}
  void OnUnload() {{
    FormShutdown();
    has_pending_ = false;
  }}
}};

inline constexpr auto kPluginDesc = Plugin<{struct}>{{.name = "{name}", .lane_weight = 1}};

// Манифест плагина (SAM-175, plan_v3 K-03/K-08): имя, версия, права.
// Хост читает DotaPluginCaps/DotaPluginCapsOptional без выполнения кода;
// caps_optional — права, без которых плагин работает в сокращённом режиме.
inline constexpr fn::Manifest kPluginManifest{{
    .name = "{name}",
    .version = {{0, 1, 0}},
    .caps_required = {_caps_expr(caps)},
    .caps_optional = 0,
    .edition = {ed},
}};
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kPluginManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kPluginManifest.caps_optional;
// Single-source (fn/manifest.hpp): сырые экспорты повторяют kPluginManifest.
DOTA_EXPORT_ATTR const char DotaPluginName[] = "{name}";
DOTA_EXPORT_ATTR const char DotaPluginDeps[] = "";
static_assert(fn::ManifestExportsMatch("{name}", "", kPluginManifest),
              "manifest/name drift: keep DotaPluginName/Deps in sync");
// SAM-230 (plan_v3 V-03): издание API из манифеста; хост сверяет до
// выполнения кода и отказывает чужому с командой `f3n migrate`.
DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = {ed};
static_assert(fn::ManifestEditionMatch({ed}, kPluginManifest.edition),
              "manifest/edition drift: keep DotaPluginEdition in sync");

DOTA_EXPORT_ATTR bool DotaPluginEntry(const dota::detail::CoreApiTable *api,
                                      dota::PluginCallbacks *out_cb) {{
  return dota::PluginEntry(api, out_cb, kPluginDesc);
}}

// SAM-160: группы вербов образа (DOTA_SCRIPT* ставит то же самое макросом).
DOTA_EXPORT_ATTR const char
    DotaPluginAbiRequires[] = DOTA_ABI_REQUIRES_DEFAULT_LITERAL;

namespace {{
void SmokeEnabled(fn::test::Ctx &ctx) {{
  fn::test::Expect(ctx, true);
}}
inline constexpr fn::test::Case kPluginCases[] = {{
    fn::test::MakeCase<SmokeEnabled>("smoke enabled"),
}};
}}  // namespace

inline constexpr fn::test::Suite kTests{{"{name}", kPluginCases}};
"""


def cmd_new(args: argparse.Namespace) -> int:
    name = args.name
    if not NAME_RE.fullmatch(name):
        return _fail(
            "F3N_USAGE",
            f"bad plugin name {name!r} (want [a-z][a-z0-9_]*, ≤31)",
            args.json,
            "f3n new my_plugin --form plugin --style think",
        )
    if args.form not in FORMS:
        return _fail(
            "F3N_USAGE",
            f"unknown form {args.form!r}",
            args.json,
            f"forms: {','.join(FORMS)}",
        )
    if args.style not in STYLES:
        return _fail(
            "F3N_USAGE",
            f"unknown style {args.style!r}",
            args.json,
            f"styles: {','.join(STYLES)}",
        )
    seen: set[str] = set()
    caps_req: list[str] = []
    # None (флаг не передан) — дефолт; "" (передан пустым) — usage-ошибка,
    # а не молчаливый дефолт: иначе опечатка --caps "" собирает не те права.
    for c in ("kCapOrders" if args.caps is None else args.caps).split(","):
        c = c.strip()
        if not c or c in seen:
            continue
        seen.add(c)
        caps_req.append(c)
    if not caps_req:
        return _fail(
            "F3N_USAGE",
            f"empty capability list {args.caps!r} "
            "(want comma-separated kCap*, default kCapOrders)",
            args.json,
            f"caps: {','.join(f3p.CAP_NAMES)}",
        )
    for c in caps_req:
        if c not in f3p.CAP_NAMES:
            return _fail(
                "F3N_USAGE",
                f"unknown capability {c!r}",
                args.json,
                f"caps: {','.join(f3p.CAP_NAMES)}",
            )
    caps_req = sorted(caps_req)
    out = Path(args.dir or name)
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        return _fail(
            "F3N_EXISTS",
            f"{out} already exists and is not empty",
            args.json,
            f"remove it or pass --dir <empty-dir>",
        )
    out.mkdir(parents=True, exist_ok=True)
    ed = _current_edition()
    (out / "plugin.cpp").write_text(
        _render_plugin(name, args.form, args.style, caps_req, ed), encoding="utf-8"
    )
    (out / ".f3n.manifest").write_text(
        json.dumps(
            {
                "format_version": 1,
                "name": name,
                "version": "0.1.0",
                "caps_required": sorted(caps_req),
                "caps_optional": [],
                "deps": [],
                "form": args.form,
                "style": args.style,
                "edition": ed,
            },
            indent=2,
            sort_keys=True,
        )
        + "\n",
        encoding="utf-8",
    )
    (out / "settings_schema.json").write_text(
        json.dumps(
            {
                "enabled": {"type": "toggle", "default": True},
                "search_radius": {
                    "type": "slider",
                    "unit": "Distance",
                    "default": 900,
                    "min": 300,
                    "max": 1500,
                },
            },
            indent=2,
            sort_keys=True,
        )
        + "\n",
        encoding="utf-8",
    )
    (out / "scene.json").write_text(
        json.dumps(
            {
                "scene": "lion_vs_axe_mid",
                "ticks": 3,
                "expect": "one AttackTarget at nearest enemy hero",
            },
            indent=2,
            sort_keys=True,
        )
        + "\n",
        encoding="utf-8",
    )
    meta = out / "meta"
    meta.mkdir(exist_ok=True)
    (meta / "tool.txt").write_text(
        f"created by f3n new ({args.form}/{args.style})\n", encoding="utf-8"
    )
    if not args.json:
        print(
            f"f3n new: {out}/ (plugin.cpp, .f3n.manifest, "
            f"settings_schema.json, scene.json, meta/)"
        )
        print(
            f"next: f3n build --dir {out} && f3n test --dir {out} "
            f"&& f3n pack {out} {name}.f3p"
        )
    else:
        _emit(
            {
                "ok": True,
                "dir": str(out),
                "form": args.form,
                "style": args.style,
                "caps": sorted(caps_req),
            },
            True,
        )
    return 0


def _preflight(src: Path) -> list[str]:
    """Static source checks; returns finding texts (empty = clean)."""
    try:
        text = src.read_text(encoding="utf-8")
    except OSError as e:
        return [f"cannot read {src}: {e}"]
    return _lint_text(text, src.name)


# Капы враждебного объекта из host/src/coff_loader.cpp (single source —
# точные числа там; здесь только зеркало для раннего отказа до загрузки).
_MAX_OBJ_SECTIONS = 4096
_MAX_OBJ_SYMBOLS = 131072
_MAX_OBJ_FILE_BYTES = 32 * 1024 * 1024
_MAX_IMAGE_BYTES = 64 * 1024 * 1024

# Белый список внешних символов CoffLoader::LookupSafeCoffExternal
# (+ __ImageBase); зеркало host/src/coff_loader.cpp, таблица COFF_EXT.
_SAFE_EXTERNAL = frozenset(
    {
        "??2@YAPEAX_K@Z",
        "??2@YAPEAX_KW4align_val_t@std@@@Z",
        "??3@YAXPEAX@Z",
        "??3@YAXPEAXW4align_val_t@std@@@Z",
        "??3@YAXPEAX_K@Z",
        "??_U@YAPEAX_K@Z",
        "??_V@YAXPEAX@Z",
        "??_V@YAXPEAX_K@Z",
        "?_Xlength_error@std@@YAXPEBD@Z",
        "?_Xout_of_range@std@@YAXPEBD@Z",
        "__chkstk",
        "__std_min_1u",
        "__std_min_element_1",
        "__std_terminate",
        "__stdio_common_vsprintf",
        "_fltused",
        "_hypotf",
        "_invalid_parameter_noinfo_noreturn",
        "_invoke_watson",
        "_vsnprintf",
        "acosf",
        "asinf",
        "atan2f",
        "atanf",
        "atexit",
        "calloc",
        "ceilf",
        "cosf",
        "fabsf",
        "floorf",
        "fmodf",
        "free",
        "hypotf",
        "malloc",
        "memcmp",
        "memcpy",
        "memmove",
        "memset",
        "realloc",
        "roundf",
        "sinf",
        "snprintf",
        "sqrtf",
        "strcmp",
        "strlen",
        "strncmp",
        "strnlen",
        "tanf",
        "vsnprintf",
        "__ImageBase",
    }
)


def _tier_pins() -> tuple[int, int, int]:
    """(T0, T1, T2) бюджеты размера из docs/fn_tiers.json (U-02).

    Это суммы байтов ИСХОДНИКОВ fn/*.hpp (считает tools/fn_tier_size.py),
    а не лимит скомпилированного образа: тир годится только для метки,
    отказ аудита по нему запрещён (загрузчик — единственный источник
    лимитов образа: 32MB файл / 64MB образ, см. _check_image).
    """
    try:
        pins = json.loads((REPO / "docs" / "fn_tiers.json").read_text(encoding="utf-8"))
        return (int(pins["t0_lean"]), int(pins["t1"]), int(pins["all"]))
    except (OSError, ValueError, KeyError, TypeError):
        # shortcut: копия пинов на случай нечитаемого JSON (fn_tier_size.py
        # --check держит JSON свежим; при расхождении обновить и фолбэк).
        # Факт docs/fn_tiers.json: T0 lean 113311 / T1 357611 / all 1707214.
        return (113311, 357611, 1707214)


def _image_tier(size: int) -> str:
    """Метка размера образа по тирам fn (T0/T1/T2/over) — только отчётность."""
    t0, t1, t2 = _tier_pins()
    if size <= t0:
        return "T0"
    if size <= t1:
        return "T1"
    if size <= t2:
        return "T2"
    return "over"


def _sym_name(data: bytes, raw8: bytes, strtab: int) -> str | None:
    if raw8[:4] == b"\0\0\0\0":
        (stro,) = struct.unpack("<I", raw8[4:])
        end = data.find(b"\0", strtab + stro)
        if end < 0 or strtab + stro >= len(data):
            return None
        return data[strtab + stro : end].decode("ascii", "replace")
    return raw8.split(b"\0")[0].decode("ascii", "replace")


def _check_image(
    path: Path, req: list | None = None, opt: list | None = None
) -> list[tuple[str, str]]:
    """COFF image audit -> [(code, text)]; empty = clean (E1000).

    U-02: запретные секции/импорты, счётчики hostile-cap, лимиты загрузчика
    (E1012 файл / E1013 образ), наличие DotaPluginEntry (E1010), связь
    манифест-образ (E1019 — только когда переданы req/opt из JSON-карточки).
    Тир fn (_image_tier) — только метка в отчёте, не отказ: пины тиров —
    байты исходников, а не лимит .obj.
    """
    try:
        data = path.read_bytes()
    except OSError as e:
        return [("E1001", f"объект нечитаем: {e}")]
    if len(data) < 20:
        return [("E1001", "объект усечён (< 20 байт COFF-заголовка)")]
    if len(data) > _MAX_OBJ_FILE_BYTES:
        return [
            (
                "E1012",
                f"объект {len(data)} байт > лимита загрузчика ({_MAX_OBJ_FILE_BYTES})",
            )
        ]
    try:
        machine, nsec, _, symptr, nsyms, _, _ = struct.unpack_from("<HHIIIHH", data, 0)
    except struct.error:
        return [("E1001", "объект усечён (не читается COFF-заголовок)")]
    if machine != 0x8664:
        return [
            ("E1002", f"не AMD64 COFF (machine={machine:#x}; загрузчик требует AMD64)")
        ]
    if nsec > _MAX_OBJ_SECTIONS:
        return [("E1011", f"секций {nsec} > hostile-cap {_MAX_OBJ_SECTIONS}")]
    if nsyms > _MAX_OBJ_SYMBOLS:
        return [("E1011", f"символов {nsyms} > hostile-cap {_MAX_OBJ_SYMBOLS}")]
    if 20 + nsec * 40 > len(data):
        return [("E1001", "объект усечён (таблица секций)")]
    findings: list[tuple[str, str]] = []
    raw_total = 0
    for i in range(nsec):
        off = 20 + i * 40
        try:
            name = struct.unpack_from("<8s", data, off)[0]
            raw_size, raw_ptr = struct.unpack_from("<II", data, off + 16)
            chars = struct.unpack_from("<I", data, off + 36)[0]
        except struct.error:
            return [("E1001", "объект усечён (таблица секций)")] + findings
        raw_total += raw_size
        sname = name.split(b"\0")[0]
        # Зеркало host/src/coff_loader.cpp: W^X — WRITE(0x80000000) +
        # EXECUTE(0x20000000); сброшенные секции не маппятся и exempt.
        # MEM_READ — 0x40000000, путать с EXECUTE нельзя (.data — WRITE|READ).
        if (
            not (chars & (0x800 | 0x2000000))
            and chars & 0x80000000
            and chars & 0x20000000
        ):
            findings.append(("E1003", f"секция {sname!r} просит W+X"))
        if (
            sname == b".tls"
            or sname.startswith(b".tls$")
            or sname in (b"$TSS", b".tdata", b".tbss")
        ):
            findings.append(("E1004", "TLS-секция запрещена"))
        if sname.startswith(b".CRT$XCU"):
            # Загрузчик терпит нулевой payload (мёртвый слот без CRT-инита)
            # и режет только ненулевой.
            nonzero = False
            if raw_ptr != 0 and raw_ptr + raw_size <= len(data) and not (chars & 0x80):
                seg = data[raw_ptr : raw_ptr + raw_size]
                nonzero = any(c != 0 for c in seg)
            if nonzero:
                findings.append(
                    ("E1005", "ненулевой .CRT$XCU (глобальные конструкторы)")
                )
    if raw_total > _MAX_IMAGE_BYTES:
        findings.append(
            ("E1013", f"образ {raw_total} байт > hostile-cap {_MAX_IMAGE_BYTES}")
        )
    low = data.lower()
    for marker, code, text in (
        (b"__cxxframehandler4", "E1006", "запрещённый импорт: исключения/RTTI"),
        (b"__cxxframehandler3", "E1006", "запрещённый импорт: исключения/RTTI"),
    ):
        if marker in low:
            findings.append((code, text))
    # Символьная таблица: E1010 (точка входа) + E1007 (белый список).
    if symptr == 0 or symptr + nsyms * 18 > len(data):
        return [("E1001", "объект усечён (таблица символов)")] + findings
    strtab = symptr + nsyms * 18
    if not 0 < strtab <= len(data):
        return [("E1001", "объект усечён (таблица строк)")] + findings
    entry_found = False
    undefined: list[str] = []
    i = 0
    sym_ok = True
    while i < nsyms:
        base = symptr + i * 18
        if base + 18 > len(data):
            sym_ok = False
            break
        raw8 = data[base : base + 8]
        try:
            _value, secnum, _typ, cls, aux = struct.unpack_from(
                "<IHHBB", data, base + 8
            )
        except struct.error:
            sym_ok = False
            break
        sname = _sym_name(data, raw8, strtab)
        if sname is None:
            sym_ok = False
            break
        if cls == 2 and secnum == 0:
            if sname not in _SAFE_EXTERNAL and "__CxxFrameHandler" not in sname:
                undefined.append(sname)
        if cls == 2 and secnum > 0 and sname == "DotaPluginEntry":
            entry_found = True
        i += 1 + aux
    if not sym_ok:
        return [("E1001", "объект усечён (запись символа)")] + findings
    for sname in sorted(set(undefined)):
        findings.append(
            (
                "E1007",
                f"импорт {sname!r} вне белого списка "
                f"LookupSafeCoffExternal (подробнее: f3n explain E1007)",
            )
        )
    if not entry_found:
        findings.append(
            ("E1010", "нет точки входа DotaPluginEntry (подробнее: f3n explain E1010)")
        )
    if req is not None or opt is not None:
        try:
            f3p._check_image_link(data, req or [], opt or [])
        except f3p.F3PError as e:
            findings.append(("E1019", f"{e.text} (подробнее: f3n explain E1019)"))
    return findings


def _emit_image_findings(findings: list[tuple[str, str]], as_json: bool) -> int:
    if not as_json:
        for code, text in findings:
            print(f"build image FAIL [{code}]: {text}")
            print(f"  = подробнее: f3n explain {code}")
    else:
        _emit(
            {"ok": False, "image": [{"code": c, "error": t} for c, t in findings]}, True
        )
    return 1


def _try_syntax_compile(src: Path) -> tuple[bool | None, str]:
    """Syntax-compile plugin.cpp when a host C++ toolchain exists.

    Returns (True, log) on success, (False, log) on compile failure,
    (None, reason) when no toolchain is on PATH (caller falls back to stub).
    U-01: the scaffold template is really compiled, not just preflighted.

    Compiles as a COFF hot-reload plugin (mirrors
    DOTA_COFF_PREPROCESSOR_FLAGS in bzl/dota_rules.bzl): that mode needs
    only sdk/include, while DOTA_BACKEND_DIRECT pulls the host-only
    dota/detail/direct_resolve.hpp -> internal-sdk headers (<Windows.h>,
    SEH), which cannot compile on Linux by design.
    """
    inc = str(REPO / "sdk" / "include")
    if os.name == "nt":
        cxx = shutil.which("cl") or shutil.which("clang-cl")
        if not cxx:
            return None, "no cl/clang-cl on PATH"
        cmd = [
            cxx,
            "/nologo",
            "/std:c++20",
            "/Zs",
            "/DDOTA_BUILD_COFF",
            "/DDOTA_BACKEND_BRIDGE",
            f"/I{inc}",
            str(src),
        ]
    else:
        cxx = (
            os.environ.get("CXX")
            or shutil.which("c++")
            or shutil.which("g++")
            or shutil.which("clang++")
        )
        if not cxx:
            return None, "no C++ compiler on PATH"
        cmd = [
            cxx,
            "-fsyntax-only",
            "-std=c++20",
            "-DDOTA_BUILD_COFF",
            "-DDOTA_BACKEND_BRIDGE",
            f"-I{inc}",
            str(src),
        ]
    try:
        proc = subprocess.run(
            cmd, cwd=REPO, capture_output=True, text=True, timeout=300
        )
    except (OSError, subprocess.TimeoutExpired) as e:
        return False, f"compiler failed to run: {e}"
    log = (proc.stderr or proc.stdout)[-2000:]
    return (True, log) if proc.returncode == 0 else (False, log)


def _audit_paths(paths: list[str]) -> Path | None:
    """First existing .obj path from buck2 --show-output tokens (or None)."""
    for tok in paths:
        if tok.endswith(".obj") and Path(tok).is_file():
            return Path(tok)
    for tok in paths:
        p = REPO / tok
        if tok.endswith(".obj") and p.is_file():
            return p
    return None


_CAP_TOK = re.compile(r"kCap[A-Za-z0-9]+")
# Initializers end with `,` (braced manifest) or `;` — capture up to either.
_MANIFEST_REQ = re.compile(r"caps_required\s*=\s*([^;,]+)")
_MANIFEST_OPT = re.compile(r"caps_optional\s*=\s*([^;,]+)")


def _edition_link(man: dict, src_text: str) -> tuple[bool, str]:
    """JSON card edition vs DotaPluginEdition export coherence.

    Both absent = legacy (loads, host does not gate); exactly one present =
    transitional (host gates at load); both present must agree, otherwise
    the card and the image would ship different editions.
    """
    man_ed = man.get("edition")
    if isinstance(man_ed, bool) or (
        man_ed is not None and (not isinstance(man_ed, int) or man_ed < 1)
    ):
        return False, (f"bad 'edition' {man_ed!r} in .f3n.manifest (want integer >= 1)")
    m = _EDITION_EXPORT_RE.search(_strip_code(src_text))
    code_ed = int(m.group(0)[len(m.group(1)) :]) if m is not None else None
    if man_ed is None and code_ed is None:
        return True, "no edition anywhere (legacy)"
    if man_ed is None or code_ed is None:
        return True, ("edition one-sided (legacy transitional; host gates at load)")
    if man_ed != code_ed:
        return False, (
            f"manifest edition {man_ed} != code "
            f"DotaPluginEdition {code_ed} "
            f"(run f3n migrate --dir <dir>)"
        )
    return True, f"edition {man_ed}"


def _source_caps(src: str) -> tuple[list[str] | None, list[str] | None]:
    """Caps declared in a plugin.cpp manifest expression (or (None, None)).

    U-02 needs the manifest↔image link (E1019) also for `build --plugin`,
    but in-repo plugins have no JSON card — the only manifest side is the
    `caps_required`/`caps_optional` initializer in the source itself
    (f3n scaffolds emit it; hand-written plugins may not). Unknown tokens
    are dropped: the image side of the link still reports the mismatch.
    """
    m_req = _MANIFEST_REQ.search(src)
    m_opt = _MANIFEST_OPT.search(src)
    if not m_req and not m_opt:
        return None, None

    def _toks(m: re.Match | None) -> list[str]:
        if not m:
            return []
        return sorted({t for t in _CAP_TOK.findall(m.group(1)) if t in f3p.CAP_NAMES})

    return _toks(m_req), _toks(m_opt)


def cmd_build(args: argparse.Namespace) -> int:
    if args.plugin:
        plug = REPO / "plugins" / f"{args.plugin}.cpp"
        if not plug.is_file():
            return _fail(
                "F3N_USAGE",
                f"no plugins/{args.plugin}.cpp in this repo",
                args.json,
                "f3n build --plugin <имя из plugins/> или --dir <каталог>",
            )
        findings = _preflight(plug)
        if findings:
            if not args.json:
                for f in findings:
                    print(f"build preflight FAIL: {f}")
            else:
                _emit({"ok": False, "findings": findings}, True)
            return 1
        buck = shutil.which("buck2")
        if not buck:
            return _fail(
                "F3N_TOOLCHAIN",
                "buck2 not found: DLL+COFF сборка доступна в Windows-окружении",
                args.json,
                "установите buck2 или соберите в CI (just build-plugins)",
            )
        cmd = [
            buck,
            "build",
            "-j",
            "8",
            f"//plugins:{args.plugin}_dll",
            f"//plugins:{args.plugin}_obj",
            "--show-output",
        ]
        if not args.json:
            print(f"f3n build: {' '.join(cmd)}")
        try:
            proc = subprocess.run(
                cmd, cwd=REPO, capture_output=True, text=True, timeout=600
            )
        except (OSError, subprocess.TimeoutExpired) as e:
            return _fail("F3N_TOOLCHAIN", f"buck2 failed to run: {e}", args.json, "")
        if proc.returncode != 0:
            return _fail(
                "F3N_BUILD",
                (proc.stderr or proc.stdout)[-2000:],
                args.json,
                "исправьте ошибки компилятора выше",
            )
        # U-02: образ проверяется после сборки — аудит реального артефакта.
        # Fail closed: buck2 ok без .obj в --show-output означает, что
        # проверить нечего, а не что проверять не нужно.
        tokens = proc.stdout.strip().split()
        obj = _audit_paths(tokens)
        if obj is None:
            return _fail(
                "F3N_BUILD",
                "buck2 ok, но .obj не найден в выводе "
                "--show-output (аудит образа невозможен)",
                args.json,
                "проверьте цель //plugins:<имя>_obj в plugins/BUCK",
            )
        try:
            src_text = plug.read_text(encoding="utf-8")
        except OSError:
            src_text = ""
        req, opt = _source_caps(src_text)
        img_findings = _check_image(obj, req, opt)
        if img_findings:
            return _emit_image_findings(img_findings, args.json)
        if not args.json:
            print(
                f"f3n build: {args.plugin} ok "
                f"(buck2 + image E1000, тир {_image_tier(obj.stat().st_size)})"
            )
        else:
            _emit(
                {
                    "ok": True,
                    "plugin": args.plugin,
                    "output": proc.stdout.strip()[-500:],
                    "tier": _image_tier(obj.stat().st_size),
                },
                True,
            )
        return 0
    srcdir = Path(args.dir or ".")
    src = srcdir / "plugin.cpp"
    if not src.is_file():
        return _fail(
            "F3N_USAGE",
            f"{src} not found (f3n new --dir?)",
            args.json,
            f"f3n new demo --dir {srcdir}",
        )
    findings = _preflight(src)
    if findings and not args.stub_ok:
        if not args.json:
            for f in findings:
                print(f"build preflight FAIL: {f}")
        else:
            _emit({"ok": False, "findings": findings}, True)
        return 1
    compiled, log = _try_syntax_compile(src)
    if compiled is False:
        return _fail(
            "F3N_BUILD",
            f"plugin.cpp не компилируется: {log}",
            args.json,
            "исправьте ошибки компилятора выше",
        )
    try:
        man = json.loads((srcdir / ".f3n.manifest").read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        return _fail(
            "F3P_02",
            f"corrupt package: .f3n.manifest unreadable ({e})",
            args.json,
            "f3n new заново или проверьте JSON",
        )
    try:
        src_text = src.read_text(encoding="utf-8")
    except OSError as e:
        return _fail("F3N_USAGE", f"cannot read {src}: {e}", args.json, "")
    link_ok, link_note = _edition_link(man, src_text)
    if not link_ok:
        return _fail(
            "F3P_05",
            f"invalid manifest: {link_note}",
            args.json,
            "run f3n migrate to sync the edition",
        )
    req = man.get("caps_required", [])
    opt = man.get("caps_optional", [])
    obj = srcdir / "plugin.obj"
    # Dev-заглушка с теми же правами (честный stub: pack/test цепочка едет
    # на синтетическом COFF, настоящие DLL+COFF — через buck2/MSVC).
    # Перед заглушкой исходник уже прошёл preflight, а при наличии тулчейна
    # выше — настоящий синтаксис-компилятор (_try_syntax_compile).
    obj.write_bytes(f3p._synthetic_obj(f3p._caps_to_mask(req), f3p._caps_to_mask(opt)))
    meta = srcdir / "meta"
    meta.mkdir(exist_ok=True)
    if compiled:
        (meta / "stub.txt").write_text(
            "STUB: syntax-compiled image "
            "(real DLL+COFF needs buck2/MSVC, see f3n doctor)\n",
            encoding="utf-8",
        )
    else:
        (meta / "stub.txt").write_text(
            f"STUB: preflight-only image ({log}; "
            "real DLL+COFF needs buck2/MSVC, see f3n doctor)\n",
            encoding="utf-8",
        )
    tier = _image_tier(obj.stat().st_size) if obj.is_file() else "T0"
    img_findings = _check_image(obj, req, opt)
    if img_findings:
        return _emit_image_findings(img_findings, args.json)
    if not args.json:
        if compiled:
            print(
                f"f3n build: {obj} ok (syntax compile + preflight clean, "
                f"image E1000, тир {tier})"
            )
        else:
            print(
                f"f3n build: {obj} ok (preflight clean, image E1000, тир {tier}; "
                f"STUB — настоящая сборка: buck2 //plugins, см. f3n doctor)"
            )
    else:
        _emit(
            {
                "ok": True,
                "obj": str(obj),
                "stub": True,
                "compiled": compiled,
                "tier": tier,
                "caps": sorted(req),
            },
            True,
        )
    return 0


def cmd_test(args: argparse.Namespace) -> int:
    srcdir = Path(args.dir or ".")
    suites = []
    for cpp in sorted(srcdir.glob("*.cpp")) + sorted(srcdir.glob("tests/*.cpp")):
        try:
            text = cpp.read_text(encoding="utf-8")
        except OSError:
            continue
        for m in re.finditer(r'kTests\s*\{\s*"([^"]+)"', text):
            suites.append({"file": str(cpp), "suite": m.group(1)})
    problems: list[str] = []
    for need in (".f3n.manifest", "settings_schema.json", "scene.json"):
        p = srcdir / need
        if not p.is_file():
            problems.append(f"missing {need}")
            continue
        try:
            json.loads(p.read_text(encoding="utf-8"))
        except ValueError as e:
            problems.append(f"{need}: invalid JSON ({e})")
    ok = bool(suites) and not problems
    if not args.json:
        for s in suites:
            print(f"f3n test: found kTests {s['suite']!r} in {s['file']}")
        for p in problems:
            print(f"f3n test FAIL: {p}")
        if not suites:
            print("f3n test FAIL: no kTests table found (fn::test::Suite kTests)")
        elif ok:
            print(f"f3n test: {len(suites)} suite(s), scaffold files valid")
    else:
        _emit({"ok": ok, "suites": suites, "problems": problems}, True)
    return 0 if ok else 1


_EDITION_EXPORT_RE = re.compile(
    r"(DOTA_EXPORT_ATTR\s+const\s+uint32_t\s+DotaPluginEdition\s*=\s*)\d+"
)
_EDITION_INIT_RE = re.compile(r"(\.edition\s*=\s*)\d+")
_EDITION_MATCH_RE = re.compile(r"(ManifestEditionMatch\()\d+")
# Files a plugin migration rewrites (same text-file scope as `f3n test`
# discovers suites in, plus headers; meta/ and locale/ are data, not code).
_MIGRATE_GLOBS = ("*.cpp", "*.hpp")


def _sub_code_only(
    text: str, rx: re.Pattern, repl: str, span: tuple[int, int] | None = None
) -> tuple[str, bool]:
    """Replace the first rx hit outside comments/strings (SAM-230 review).

    _strip_code blanks comments and literals in place, so a match on the
    stripped text has the same offsets in the original; without this the
    edition bump below could rewrite a comment, a string literal, or the
    `.edition` of an unrelated struct. Returns (new_text, replaced).
    """
    stripped = _strip_code(text)
    start, end = span if span is not None else (0, len(stripped))
    m = rx.search(stripped, start, end)
    if m is None:
        return text, False
    return text[: m.start()] + m.expand(repl) + text[m.end() :], True


def _manifest_init_span(stripped: str) -> tuple[int, int] | None:
    """Code-only span of the kPluginManifest initializer (or None).

    Narrows the generic `.edition = N` bump to the manifest: a foreign
    struct with its own `.edition` member must not be restamped. Falls back
    to None (whole file) when the scaffold symbol is absent.
    """
    anchor = stripped.find("kPluginManifest")
    if anchor < 0:
        return None
    end = stripped.find("};", anchor)
    if end < 0:
        return None
    return (anchor, end + 2)


def _migrate_files(srcdir: Path) -> list[Path]:
    files: list[Path] = []
    for pat in _MIGRATE_GLOBS:
        files.extend(sorted(srcdir.glob(pat)))
        tdir = srcdir / "tests"
        if tdir.is_dir():
            files.extend(sorted(tdir.glob(pat)))
    return [p for p in files if p.is_file()]


def _step_module(codemod: str):
    """Import a registry codemod module (path like tools/codemod_sam216.py)."""
    mod_name = codemod.replace("\\", "/")
    if "/" in mod_name:
        mod_name = mod_name.rsplit("/", 1)[1]
    if mod_name.endswith(".py"):
        mod_name = mod_name[:-3]
    return importlib.import_module(mod_name)


def cmd_migrate(args: argparse.Namespace) -> int:
    """f3n migrate --dir <каталог> [--edition N] [--dry-run] [--json].

    Applies every registry step from the plugin's edition to the target
    (default: current), prints the diff report, bumps the edition in
    .f3n.manifest and in plugin.cpp (DotaPluginEdition export + .edition
    init), and syntax-checks the result when a toolchain is on PATH.
    --dry-run prints the same report and writes nothing.
    """
    srcdir = Path(args.dir or ".")
    plugin_cpp = srcdir / "plugin.cpp"
    if not plugin_cpp.is_file():
        return _fail(
            "F3N_USAGE",
            f"{plugin_cpp} not found (f3n new --dir?)",
            args.json,
            f"f3n new demo --dir {srcdir}",
        )
    data = _editions()
    if not data:
        return _fail(
            "F3N_USAGE",
            "codemod registry unreadable (docs/api/editions.json)",
            args.json,
            "restore docs/api/editions.json from dev",
        )
    current = int(data.get("current_edition", 0))
    target = int(args.edition) if args.edition else current
    if target < 1 or target > current:
        return _fail(
            "F3N_USAGE",
            f"bad target edition {args.edition!r} (want 1..{current})",
            args.json,
            f"omit --edition to migrate to {current}",
        )
    manifest_path = srcdir / ".f3n.manifest"
    man: dict = {}
    if manifest_path.is_file():
        try:
            man = json.loads(manifest_path.read_text(encoding="utf-8"))
        except (ValueError, OSError) as e:
            return _fail(
                "F3P_02",
                f"corrupt package: .f3n.manifest unreadable ({e})",
                args.json,
                "f3n new заново или проверьте JSON",
            )
        if not isinstance(man, dict):
            return _fail(
                "F3P_05",
                "invalid manifest: top-level JSON must be an object",
                args.json,
                "",
            )
    try:
        src_text = plugin_cpp.read_text(encoding="utf-8")
    except OSError as e:
        return _fail("F3N_USAGE", f"cannot read {plugin_cpp}: {e}", args.json, "")
    code_ed: int | None = None
    m = _EDITION_EXPORT_RE.search(_strip_code(src_text))
    if m is not None:
        # The match ends with the digits (the group is the kept prefix).
        code_ed = int(m.group(0)[len(m.group(1)) :])
    man_raw = man.get("edition")
    man_ed: int | None = None
    if man_raw is not None:
        # A present-but-bad card fails like _edition_link (cmd_build gates
        # the same way): silently defaulting it would loop build<->migrate.
        if isinstance(man_raw, bool) or not isinstance(man_raw, int) or man_raw < 1:
            return _fail(
                "F3P_05",
                f"invalid manifest: bad 'edition' {man_raw!r} (want integer >= 1)",
                args.json,
                "fix .f3n.manifest, then rerun f3n migrate",
            )
        man_ed = man_raw
    if man_ed is not None and code_ed is not None and man_ed != code_ed:
        # Both sides present but disagreeing: the card and the image would
        # ship different editions (same coherence as _edition_link, and what
        # cmd_build gates). Fail closed instead of stamping a lie — the code
        # export is what the host reads, so the card is aligned to it.
        return _fail(
            "F3P_05",
            f"invalid manifest: manifest edition {man_ed} != code "
            f"DotaPluginEdition {code_ed} (set both to the code "
            f"edition {code_ed}, then run f3n migrate --dir "
            f"{srcdir})",
            args.json,
            "docs/migrate.md",
        )
    # No edition anywhere = pre-edition code (edition 1, the wave-3
    # spellings): migrate it, then stamp the target.
    from_ed = man_ed if man_ed is not None else (code_ed if code_ed is not None else 1)
    if from_ed < 1 or from_ed > current:
        return _fail(
            "F3N_USAGE",
            f"plugin edition {from_ed} unknown to this SDK "
            f"(current {current}; take a newer f3n)",
            args.json,
            "docs/migrate.md",
        )
    if from_ed == target:
        if not args.json:
            print(f"f3n migrate: already at edition {target}, nothing to do")
        else:
            _emit(
                {
                    "ok": True,
                    "from": from_ed,
                    "to": target,
                    "dry_run": bool(args.dry_run),
                    "files": [],
                    "rewrites": 0,
                    "manual": [],
                    "blocked": [],
                },
                True,
            )
        return 0
    if from_ed > target:
        return _fail(
            "F3N_USAGE",
            f"downgrade {from_ed} -> {target} unsupported (editions only move forward)",
            args.json,
            "drop --edition to migrate forward",
        )
    files = _migrate_files(srcdir)
    if not files:
        return _fail("F3N_USAGE", f"no plugin sources in {srcdir}", args.json, "")
    touched: list[dict] = []
    manual: list[str] = []
    blocked: list[str] = []
    rewrites = 0
    # In-memory post-state per file: a later step reads the previous step's
    # result, not the stale file on disk — so a --dry-run over a multi-step
    # chain reports the chained text. Real writes land step by step (like
    # before); if the final syntax check fails, `saved` below rolls the
    # tree back so a rerun reproduces the same report instead of no-op'ing
    # on a half-stamped edition.
    overlay: dict[Path, str] = {}
    saved: dict[Path, str] = {}
    for step in range(from_ed, target):
        cfg = data.get("steps", {}).get(str(step))
        if (
            not isinstance(cfg, dict)
            or cfg.get("to") != step + 1
            or not cfg.get("codemod")
        ):
            return _fail(
                "F3N_USAGE",
                f"no codemod step {step} -> {step + 1} (add docs/api/editions.json)",
                args.json,
                "docs/migrate.md",
            )
        try:
            mod = _step_module(str(cfg["codemod"]))
        except ImportError as e:
            return _fail(
                "F3N_USAGE",
                f"cannot load codemod {cfg['codemod']!r}: {e}",
                args.json,
                "",
            )
        for need in ("process_text", "findings"):
            if not hasattr(mod, need):
                return _fail(
                    "F3N_USAGE",
                    f"codemod {cfg['codemod']!r} has no {need}() "
                    f"(want the codemod_sam216 contract)",
                    args.json,
                    "",
                )
        for path in files:
            if path in overlay:
                text = overlay[path]
            else:
                try:
                    text = path.read_text(encoding="utf-8")
                except OSError as e:
                    return _fail("F3N_USAGE", f"cannot read {path}: {e}", args.json, "")
            is_md = path.suffix == ".md"
            try:
                new_text, n = mod.process_text(text, is_md)
            except (ValueError, re.error) as e:
                return _fail(
                    "F3N_BUILD",
                    f"codemod {cfg['codemod']!r} failed on {path}: {e}",
                    args.json,
                    "",
                )
            if n:
                try:
                    rel = path.relative_to(REPO).as_posix()
                except ValueError:
                    rel = path.name
                if not args.json:
                    print(
                        f"{'would rewrite' if args.dry_run else 'rewrote'} "
                        f"{rel}: {n} site(s)"
                    )
                    for line in difflib.unified_diff(
                        text.splitlines(),
                        new_text.splitlines(),
                        fromfile=rel,
                        tofile=rel,
                        lineterm="",
                    ):
                        print(line)
                touched.append({"file": rel, "sites": n, "step": f"{step}->{step + 1}"})
                rewrites += n
                overlay[path] = new_text
                if n and not args.dry_run:
                    if path not in saved:
                        saved[path] = text
                    out_text = new_text
                    if "\r\n" in text and "\n" in out_text:
                        out_text = out_text.replace("\n", "\r\n")
                        overlay[path] = out_text
                    try:
                        path.write_text(out_text, encoding="utf-8")
                    except OSError as e:
                        return _fail(
                            "F3N_BUILD", f"cannot write {path}: {e}", args.json, ""
                        )
            # Remainder is reported against the post-state (what the codemod
            # could not rewrite itself), like codemod --report. Deleted
            # names the codemod only detects (DELETED_RES with no AUTO_RULE:
            # GetOwner/GetAbility/GetCaster/GetParent/CModifier::GetName,
            # SubmitAsync, ...) are not silent: they block the edition bump
            # below — stamping a new edition over them would claim a build
            # that does not compile.
            deleted, hints = mod.findings(new_text, is_md)
            for d in deleted:
                try:
                    rel = path.relative_to(REPO).as_posix()
                except ValueError:
                    rel = path.name
                blocked.append(f"{rel}:{d}")
            for h in hints:
                try:
                    rel = path.relative_to(REPO).as_posix()
                except ValueError:
                    rel = path.name
                manual.append(f"{rel}:{h}")
        if not args.json:
            print(f"f3n migrate: step {step} -> {step + 1} ({cfg['codemod']}) done")
    # Deleted-but-not-rewritable sites block the edition bump: the auto
    # rewrites above are kept on disk (a rerun skips them), the JSON card
    # and the code export stay on the old edition, and the rerun after
    # hand-fixing (docs/api_migration.md) completes the migration.
    if blocked:
        if not args.json:
            print(
                f"f3n migrate BLOCKED: edition stays {from_ed}, "
                f"{rewrites} auto site(s) in {len(touched)} file(s), "
                f"{len(blocked)} deleted site(s) need hand migration"
            )
            for b in blocked:
                print(f"  blocked: {b}")
            for h in manual:
                print(f"  manual: {h}")
            print(f"next: fix the blocked sites, then rerun f3n migrate --dir {srcdir}")
        else:
            _emit(
                {
                    "ok": False,
                    "code": "F3N_BUILD",
                    "error": f"{len(blocked)} deleted site(s) need hand "
                    f"migration (edition stays {from_ed})",
                    "from": from_ed,
                    "to": target,
                    "dry_run": bool(args.dry_run),
                    "files": touched,
                    "rewrites": rewrites,
                    "manual": manual,
                    "blocked": blocked,
                    "hint": "fix the blocked sites, then rerun f3n migrate",
                },
                True,
            )
        return 1
    # Bump the edition: JSON card + code export + manifest init stay in sync
    # (the scaffold static_asserts the pair); dry-run writes nothing. The
    # bump is comment/string-safe and scoped to the manifest initializer,
    # so a comment, a literal, or a foreign struct's `.edition` can never
    # be restamped by accident.
    stripped_src = _strip_code(src_text)
    has_init = (
        _EDITION_INIT_RE.search(stripped_src) is not None
        or _EDITION_MATCH_RE.search(stripped_src) is not None
    )
    hints: list[str] = []
    man_before: str | None = None
    if not args.dry_run:
        if manifest_path.is_file():
            try:
                man_before = manifest_path.read_text(encoding="utf-8")
            except OSError as e:
                return _fail(
                    "F3N_USAGE", f"cannot read {manifest_path}: {e}", args.json, ""
                )
            man["edition"] = target
            try:
                manifest_path.write_text(
                    json.dumps(man, indent=2, sort_keys=True) + "\n", encoding="utf-8"
                )
            except OSError as e:
                return _fail(
                    "F3N_BUILD", f"cannot write {manifest_path}: {e}", args.json, ""
                )
        if code_ed is not None:
            if plugin_cpp not in saved:
                # Original disk bytes for the rollback below (the step
                # loop records them on its first write; a file it never
                # touched is still pristine).
                try:
                    saved[plugin_cpp] = plugin_cpp.read_text(encoding="utf-8")
                except OSError as e:
                    return _fail(
                        "F3N_USAGE", f"cannot read {plugin_cpp}: {e}", args.json, ""
                    )
            text = overlay.get(plugin_cpp, saved[plugin_cpp])
            bumped, _ = _sub_code_only(text, _EDITION_EXPORT_RE, rf"\g<1>{target}")
            span = _manifest_init_span(_strip_code(bumped))
            bumped, _ = _sub_code_only(
                bumped, _EDITION_INIT_RE, rf"\g<1>{target}", span
            )
            bumped, _ = _sub_code_only(bumped, _EDITION_MATCH_RE, rf"\g<1>{target}")
            try:
                plugin_cpp.write_text(bumped, encoding="utf-8")
            except OSError as e:
                return _fail(
                    "F3N_BUILD", f"cannot write {plugin_cpp}: {e}", args.json, ""
                )
            if not has_init:
                hints.append(
                    "add `.edition = <N>` to kPluginManifest "
                    "(single-source with DotaPluginEdition)"
                )
        else:
            hints.append(
                f"add `DOTA_EXPORT_ATTR const uint32_t "
                f"DotaPluginEdition = {target};` to plugin.cpp "
                f"(host gates the edition before OnLoad)"
            )
    else:
        if code_ed is None:
            hints.append(
                f"would need `DOTA_EXPORT_ATTR const uint32_t "
                f"DotaPluginEdition = {target};` in plugin.cpp"
            )

    def _restore() -> None:
        # Best-effort rollback after a failed syntax check: the tree is
        # back to pre-migration bytes, so a rerun reproduces the report.
        for p, orig in saved.items():
            try:
                p.write_text(orig, encoding="utf-8")
            except OSError:
                pass
        if man_before is not None:
            try:
                manifest_path.write_text(man_before, encoding="utf-8")
            except OSError:
                pass

    # The migrated result must still build: syntax-check it when a
    # toolchain is on PATH (same check as f3n build --dir).
    compiled: bool | None = None
    compile_note = ""
    if not args.dry_run:
        ok, log = _try_syntax_compile(plugin_cpp)
        if ok is None:
            compile_note = f"no C++ toolchain on PATH ({log})"
        else:
            compiled = ok
            if not ok:
                _restore()
                if not args.json:
                    print(
                        f"f3n migrate FAIL: migrated {plugin_cpp} does "
                        f"not compile, changes rolled back:\n{log}"
                    )
                else:
                    _emit(
                        {
                            "ok": False,
                            "code": "F3N_BUILD",
                            "error": f"migrated {plugin_cpp} does not "
                            f"compile (changes rolled back): {log}",
                        },
                        True,
                    )
                return 1
    if not args.json:
        print(
            f"f3n migrate: edition {from_ed} -> {target} "
            f"({'dry-run' if args.dry_run else 'applied'}), "
            f"{rewrites} site(s) in {len(touched)} file(s)"
        )
        for h in manual:
            print(f"  manual: {h}")
        for h in hints:
            print(f"  hint: {h}")
        if compiled:
            print("f3n migrate: migrated plugin syntax-compiles")
        elif compile_note:
            print(
                f"f3n migrate: compile skipped ({compile_note}; "
                f"run f3n build --dir {srcdir})"
            )
        if not args.dry_run:
            print(f"next: f3n build --dir {srcdir} && f3n test --dir {srcdir}")
    else:
        _emit(
            {
                "ok": True,
                "from": from_ed,
                "to": target,
                "dry_run": bool(args.dry_run),
                "files": touched,
                "rewrites": rewrites,
                "manual": manual,
                "blocked": [],
                "hints": hints,
                "compiled": compiled,
            },
            True,
        )
    return 0


_PACK_DIRS = ("meta", "rules", "tables", "locale", "assets")
_PACK_FILES = (".f3n.manifest", "plugin.obj", "CHANGELOG.md")


def _load_private_keys(files: list[str] | None) -> list[tuple[str, str]]:
    """Приватные ключи для подписи: [(key_id, seed_hex)]."""
    out: list[tuple[str, str]] = []
    for f in files or []:
        try:
            key = f3n_keys.load_private(f)
        except ValueError as e:
            raise f3p.F3PError("F3P_05", f"bad signing key {f}: {e}")
        out.append((key["key_id"], key["seed"]))
    return out


def _load_keyring(path: str | None) -> tuple[dict[str, str], list[str]]:
    """Keyring-файл: (trusted_keys, revoked). Без файла — пустые."""
    if not path:
        return {}, []
    try:
        ring = f3n_keys.load_keyring(path)
    except ValueError as e:
        raise f3p.F3PError("F3P_02", f"keyring unreadable: {e}")
    return ring["keys"], ring["revoked"]


def cmd_pack(args: argparse.Namespace) -> int:
    src = Path(args.src)
    out = Path(args.out)
    if not (src / "plugin.obj").is_file():
        return _fail(
            "F3N_USAGE",
            f"{src}/plugin.obj not found",
            args.json,
            f"сначала f3n build --dir {src}",
        )
    try:
        sign_with = _load_private_keys(args.sign_key)
    except f3p.F3PError as e:
        return _fail(
            e.code,
            e.text,
            args.json,
            "сгенерируйте ключ: f3n keygen --key-id ID --out key.json",
        )
    try:
        with tempfile.TemporaryDirectory() as td:
            stage = Path(td)
            for name in _PACK_FILES:
                p = src / name
                if p.is_file():
                    shutil.copy2(p, stage / name)
            for name in _PACK_DIRS:
                p = src / name
                if p.is_dir():
                    shutil.copytree(p, stage / name)
            f3p.pack(stage, out, sign_with=sign_with or None)
    except f3p.F3PError as e:
        return _fail(
            e.code,
            e.text,
            args.json,
            "исправьте пакет и повторите; права/манифест образа: f3n explain E1019",
        )
    try:
        report = f3p.verify(out)
    except f3p.F3PError as e:
        return _fail(e.code, f"packed but verify failed: {e.text}", args.json, "")
    trust = report.get("trust", "unsigned") if isinstance(report, dict) else "unsigned"
    by = ", ".join(
        (report.get("verified_signatures", []) or [])
        if isinstance(report, dict)
        else []
    )
    if not by and sign_with:
        by = ", ".join(k for k, _ in sign_with)
    if not args.json:
        if by:
            print(f"f3n pack: {out} ok (подписан: {by}; без ключницы trust: {trust})")
        else:
            print(
                f"f3n pack: {out} ok (без подписи — только локальная установка с предупреждением)"
            )
    else:
        _emit(
            {
                "ok": True,
                "package": str(out),
                "trust": trust,
                "signed_by": by,
                "report": report if isinstance(report, dict) else {},
            },
            True,
        )
    return 0


def _default_store() -> Path:
    return Path.home() / ".f3n" / "plugins"


def cmd_keygen(args: argparse.Namespace) -> int:
    try:
        kid = f3n_keys.check_key_id(args.key_id)
    except ValueError as e:
        return _fail(
            "F3N_USAGE",
            str(e),
            args.json,
            "f3n keygen --key-id author-key --out key.json",
        )
    out = Path(args.out)
    if out.exists():
        return _fail(
            "F3N_EXISTS",
            f"{out} already exists",
            args.json,
            "удалите файл или укажите другой --out",
        )
    key = f3n_keys.keygen(kid)
    f3n_keys.write_private(out, key)
    if not args.json:
        print(f"f3n keygen: {kid} -> {out} (приватный ключ никому не показывайте)")
    else:
        _emit(
            {"ok": True, "key_id": kid, "out": str(out), "public": key["public"]}, True
        )
    return 0


def cmd_publish(args: argparse.Namespace) -> int:
    try:
        ring, revoked = _load_keyring(args.keyring)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    try:
        entry = f3n_catalog.make_entry(
            args.pkg,
            ring,
            revoked,
            summary=args.summary or "",
            author=args.author or "",
            location=args.location,
            compat={"game": args.game or "", "sdk": args.sdk or ""},
        )
        f3n_catalog.publish_entry(args.index, entry)
    except f3p.F3PError as e:
        return _fail(
            e.code, e.text, args.json, "подпишите пакет: f3n pack --sign-key key.json"
        )
    if not args.json:
        print(
            f"f3n publish: {entry['name']} {entry['version']} -> {args.index} (ключ {entry['key_id']})"
        )
    else:
        _emit({"ok": True, "index": str(args.index), "entry": entry}, True)
    return 0


def cmd_install(args: argparse.Namespace) -> int:
    store = Path(args.store) if args.store else _default_store()
    try:
        ring, revoked = _load_keyring(args.keyring)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    try:
        if args.name:
            rep = f3n_catalog.install_from_catalog(
                args.index, args.name, store, args.version, ring or None, tuple(revoked)
            )
        elif args.pkg:
            rep = f3n_catalog.install_local(
                args.pkg,
                store,
                trusted_keys=ring,
                local_keys=tuple(ring),
                revoked=tuple(revoked),
                allow_unsigned=args.allow_unsigned,
            )
        else:
            return _fail(
                "F3N_USAGE",
                "install needs PKG or --name",
                args.json,
                "f3n install pkg.f3p | f3n install --name demo --index catalog.json",
            )
    except f3p.F3PError as e:
        hint = (
            ("проверьте подпись/хеш; локальный без подписи — только с --allow-unsigned")
            if e.code == "F3P_03"
            else ""
        )
        return _fail(e.code, e.text, args.json, hint)
    card = rep.get("rights_card", "")
    if not args.json:
        print(card)
        print(
            f"f3n install: {rep['name']} {rep['version']} -> {store} (доверие: {rep['trust']})"
        )
    else:
        _emit(
            {
                "ok": True,
                "name": rep["name"],
                "version": rep["version"],
                "trust": rep["trust"],
                "rights_card": card,
            },
            True,
        )
    return 0


def cmd_update(args: argparse.Namespace) -> int:
    store = Path(args.store) if args.store else _default_store()
    try:
        ring, revoked = _load_keyring(args.keyring)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    try:
        rep = f3n_catalog.update_plugin(
            args.index, args.name, store, ring or None, tuple(revoked)
        )
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    card = rep.get("rights_card", "")
    if not args.json:
        print(card)
        print(
            f"f3n update: {rep['name']} {rep.get('updated_from')} -> {rep['version']} (доверие: {rep['trust']})"
        )
    else:
        _emit(
            {
                "ok": True,
                "name": rep["name"],
                "version": rep["version"],
                "updated_from": rep.get("updated_from"),
                "trust": rep["trust"],
                "rights_card": card,
            },
            True,
        )
    return 0


def cmd_rollback(args: argparse.Namespace) -> int:
    store = Path(args.store) if args.store else _default_store()
    try:
        rep = f3n_catalog.rollback_plugin(store, args.name)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    if not args.json:
        print(
            f"f3n rollback: {rep['name']} -> {rep['current']} (было {rep['previous']})"
        )
    else:
        _emit({"ok": True, **rep}, True)
    return 0


# Минимумы для C++20-синтаксиса, которым f3n проверяет шаблоны
# (_try_syntax_compile) и который требует SDK (AGENTS.md §4).
_CXX_FLOORS = {
    "msvc": (19, 28),  # VS 2019 16.8 — первый с достаточным C++20
    "gcc": (10, 0),
    "clang": (12, 0),
    "appleclang": (13, 0),
}
_CXX_FLOOR_HINT = "обновите компилятор (нужен C++20: MSVC 19.28+, GCC 10+, Clang 12+)"


def _cxx_floor_status(detail: str) -> bool | None:
    """Parsed compiler version vs the C++20 floor: True/False, None if unknown.

    Unknown (empty/unparsable) stays None — doctor must not fail on a
    version string it cannot read, only on one it reads as too old.
    """
    low = detail.lower()
    ver: tuple[int, int] | None = None
    floor: tuple[int, int] | None = None
    if "microsoft" in low:
        m = re.search(r"Version (\d+)\.(\d+)", detail)
        if m:
            ver, floor = (int(m.group(1)), int(m.group(2))), _CXX_FLOORS["msvc"]
    elif "apple clang" in low:
        m = re.search(r"clang version (\d+)\.(\d+)", detail, re.IGNORECASE)
        if m:
            ver, floor = (int(m.group(1)), int(m.group(2))), _CXX_FLOORS["appleclang"]
    elif "clang" in low:
        m = re.search(r"clang version (\d+)\.(\d+)", detail, re.IGNORECASE)
        if m:
            ver, floor = (int(m.group(1)), int(m.group(2))), _CXX_FLOORS["clang"]
    elif "g++" in low or "gcc" in low:
        m = re.search(
            r"(\d+)\.(\d+)(?:\.\d+)?\s*$", detail.splitlines()[0] if detail else ""
        )
        if m:
            ver, floor = (int(m.group(1)), int(m.group(2))), _CXX_FLOORS["gcc"]
    if ver is None or floor is None:
        return None
    return ver >= floor


def _doctor_checks() -> list[dict]:
    checks: list[dict] = []
    checks.append(
        {
            "name": "python",
            "ok": sys.version_info >= (3, 10),
            "detail": f"python {sys.version.split()[0]}",
            "fix": "" if sys.version_info >= (3, 10) else "обновите python до 3.10+",
        }
    )
    buck = shutil.which("buck2")
    # buck2 нужен только для build --plugin (DLL+COFF); new/build --dir,
    # test и pack работают без него — вне Windows его отсутствие лишь
    # предупреждение, а не провал (иначе doctor красный на машине, где
    # весь scaffold-конвейер зелёный).
    checks.append(
        {
            "name": "buck2",
            "ok": buck is not None,
            "optional": os.name != "nt",
            "detail": buck
            or (
                "not in PATH (нужен только для build --plugin)"
                if os.name != "nt"
                else "not in PATH"
            ),
            "fix": ""
            if buck
            else "установите buck2 или добавьте в PATH (Windows: tools/buck2.exe, $env:BUCK2)",
        }
    )
    cl = shutil.which("cl.exe") or shutil.which("clang-cl")
    cxx_ver = ""
    if cl is not None:
        try:
            proc = subprocess.run([cl], capture_output=True, text=True, timeout=30)
            out = (proc.stdout or "") + "\n" + (proc.stderr or "")
            cxx_ver = next((ln.strip() for ln in out.splitlines() if ln.strip()), "")
        except (OSError, subprocess.TimeoutExpired):
            cxx_ver = ""
    elif os.name != "nt":
        host_cxx = shutil.which("c++") or shutil.which("g++") or shutil.which("clang++")
        if host_cxx is not None:
            try:
                proc = subprocess.run(
                    [host_cxx, "--version"], capture_output=True, text=True, timeout=30
                )
                cxx_ver = (
                    (proc.stdout or "").splitlines()[0].strip() if proc.stdout else ""
                )
            except (OSError, subprocess.TimeoutExpired, IndexError):
                cxx_ver = ""
    floor_ok = _cxx_floor_status(cxx_ver)
    if cl is not None:
        detail = cl + (f" ({cxx_ver})" if cxx_ver else "")
        if floor_ok is False:
            detail += " (ниже минимума C++20)"
        checks.append(
            {
                "name": "msvc",
                "ok": floor_ok is not False,
                "detail": detail,
                "fix": _CXX_FLOOR_HINT if floor_ok is False else "",
            }
        )
    elif os.name != "nt":
        detail = "not needed on non-Windows (сборка COFF — в CI/Windows)" + (
            f"; host syntax check: {cxx_ver}" if cxx_ver else ""
        )
        if floor_ok is False:
            detail += " (ниже минимума C++20 для syntax check)"
        checks.append(
            {
                "name": "msvc",
                "ok": floor_ok is not False,
                "detail": detail,
                "fix": _CXX_FLOOR_HINT if floor_ok is False else "",
            }
        )
    else:
        checks.append(
            {
                "name": "msvc",
                "ok": False,
                "detail": "нет cl.exe/clang-cl",
                "fix": "запустите из Developer PowerShell (vcvars64) или choco install llvm",
            }
        )
    try:
        with tempfile.NamedTemporaryFile(prefix="f3n-doc-", delete=True) as tmp:
            tmp.write(b"w")
        writable_ok, writable_detail = True, "временный файл создаётся"
    except OSError as e:
        writable_ok, writable_detail = False, f"нет доступа на запись: {e}"
    checks.append(
        {
            "name": "writable",
            "ok": writable_ok,
            "detail": writable_detail,
            "fix": "" if writable_ok else "проверьте права на каталог/диск",
        }
    )
    reg = REPO / "docs" / "errors" / "registry.json"
    try:
        codes = json.loads(reg.read_text(encoding="utf-8")).get("codes", [])
        ok = bool(codes)
        detail = f"{len(codes)} кодов в docs/errors/registry.json"
    except (OSError, ValueError) as e:
        ok, detail = False, f"registry unreadable: {e}"
    checks.append(
        {
            "name": "error-registry",
            "ok": ok,
            "detail": detail,
            "fix": "" if ok else "git checkout docs/errors/registry.json с origin/dev",
        }
    )
    bridge = REPO / "sdk" / "include" / "dota" / "detail" / "abi_autogen.hpp"
    ver = ""
    try:
        m = re.search(
            r"kCurrentApiVersion\s*=\s*([^;]+);", bridge.read_text(encoding="utf-8")
        )
        ver = m.group(1).strip() if m else ""
    except OSError:
        pass
    checks.append(
        {
            "name": "sdk-version",
            "ok": bool(ver),
            "detail": ver or "abi_autogen.hpp unreadable",
            "fix": ""
            if ver
            else "git checkout sdk/include/dota/detail/abi_autogen.hpp с origin/dev",
        }
    )
    game = os.environ.get("FENTANYL_DOTA_DIR", "")
    if not game:
        cands = [
            Path.home() / ".steam" / "steam" / "steamapps" / "common" / "dota 2 beta",
            Path("C:/Program Files (x86)/Steam/steamapps/common/dota 2 beta"),
        ]
        game = next((str(p) for p in cands if p.is_dir()), "")
    checks.append(
        {
            "name": "game-path",
            "ok": bool(game),
            "optional": True,
            "detail": game or "FENTANYL_DOTA_DIR не задан, каталог Steam не найден",
            "fix": ""
            if game
            else "set FENTANYL_DOTA_DIR=<путь к 'dota 2 beta'> (путь игры нужен только для запуска, не для сборки)",
        }
    )
    return checks


def _sig_checks(args: argparse.Namespace) -> list[dict]:
    """Проверки подписей для `f3n doctor --pkg/--store [--keyring]` (SAM-224)."""
    pkgs = getattr(args, "pkg", None) or []
    store = getattr(args, "store", None)
    if not pkgs and not store:
        return []
    try:
        ring, revoked = _load_keyring(getattr(args, "keyring", None))
    except f3p.F3PError as e:
        return [
            {
                "name": "sig-keyring",
                "ok": False,
                "detail": str(e),
                "fix": "проверьте --keyring файл (f3n keygen --key-id ID --out key.json)",
            }
        ]
    out: list[dict] = []

    def _push(name: str, r: dict, sign_hint: str) -> None:
        if r["ok"] and not r.get("warning"):
            out.append({"name": name, "ok": True, "detail": r["detail"], "fix": ""})
        elif r["ok"]:
            out.append(
                {
                    "name": name,
                    "ok": False,
                    "optional": True,
                    "detail": r["detail"],
                    "fix": sign_hint,
                }
            )
        else:
            out.append(
                {
                    "name": name,
                    "ok": False,
                    "detail": r["detail"],
                    "fix": "переустановите пакет из доверенного источника",
                }
            )

    for pkg in pkgs:
        _push(
            f"sig:{pkg}",
            f3n_catalog.check_package_file(pkg, ring, revoked),
            "подпишите пакет: f3n pack --sign-key key.json",
        )
    if store:
        for r in f3n_catalog.check_store(store, ring, revoked):
            _push(
                f"store:{r.get('plugin', '?')}",
                r,
                "подпишите пакет: f3n pack --sign-key key.json",
            )
    return out


def cmd_doctor(args: argparse.Namespace) -> int:
    checks = _doctor_checks() + _sig_checks(args)
    bad = [c for c in checks if not c["ok"] and not c.get("optional")]
    warns = [c for c in checks if not c["ok"] and c.get("optional")]
    if args.json:
        _emit({"ok": not bad, "checks": checks}, True)
    else:
        for c in checks:
            mark = "ok" if c["ok"] else ("warn" if c.get("optional") else "FAIL")
            print(f"doctor [{mark}] {c['name']}: {c['detail']}")
            if not c["ok"] and c["fix"]:
                print(f"  = чинится: {c['fix']}")
        if not bad and not warns:
            print("doctor: окружение в порядке")
        elif not bad:
            print("doctor: только предупреждения (сборке не мешают)")
    return 0 if not bad else 1


def cmd_ps(args: argparse.Namespace) -> int:
    try:
        text = (
            Path(args.input).read_text(encoding="utf-8")
            if args.input
            else sys.stdin.read()
        )
        plugins = f3n_ps.parse(text)
    except (OSError, ValueError) as e:
        return _fail(
            "F3N_PS",
            f"bad ps snapshot: {e}",
            args.json,
            "дайте JSON хоста (FentanylPluginsPsJson) файлом --input или stdin",
        )
    if args.json:
        _emit({"ok": True, "plugins": plugins}, True)
    else:
        sys.stdout.write(f3n_ps.render(plugins))
    return 0


def cmd_explain(args: argparse.Namespace) -> int:
    if args.all:
        reg = REPO / "docs" / "errors" / "registry.json"
        try:
            codes = [
                c["code"] for c in json.loads(reg.read_text(encoding="utf-8"))["codes"]
            ]
        except (OSError, ValueError, KeyError) as e:
            return _fail("F3N_EXPLAIN", f"registry unreadable: {e}", args.json, "")
        bad = []
        for code in codes:
            try:
                f3n_explain.explain(code)
            except (KeyError, FileNotFoundError) as e:
                bad.append(f"{code}: {e}")
        if args.json:
            _emit({"ok": not bad, "codes": len(codes), "failed": bad}, True)
        elif bad:
            for b in bad:
                print(f"explain FAIL: {b}")
        else:
            print(f"explain: all {len(codes)} codes render ok")
        return 0 if not bad else 1
    try:
        page = f3n_explain.explain(args.code.strip().upper())
    except KeyError as e:
        return _fail(
            "F3N_EXPLAIN",
            str(e),
            args.json,
            "код вида E1203; все коды: f3n explain --all",
        )
    except FileNotFoundError as e:
        return _fail(
            "F3N_EXPLAIN", f"registry/page missing: {e.filename}", args.json, ""
        )
    if args.json:
        _emit({"ok": True, "code": args.code.strip().upper(), "page": page}, True)
    else:
        sys.stdout.write(page)
    return 0


def cmd_watch(args: argparse.Namespace) -> int:
    if not args.src or not args.dest:
        if args.json:
            _emit(
                {
                    "ok": False,
                    "code": "F3N_USAGE",
                    "error": "watch needs --src and --dest",
                },
                True,
            )
        else:
            print(
                "usage: f3n watch --src <fresh .obj> --dest <watch path> [--once]",
                file=sys.stderr,
            )
        return 2
    cycle = Path(args.cycle_out) if args.cycle_out else None
    if not args.json:
        return f3n_watch.watch(
            Path(args.src), Path(args.dest), args.poll, args.once, args.run, cycle
        )
    # --json: one JSON object per sync event (CI-readable hot-reload log).
    # Тот же цикл, что f3n_watch.watch: edit-cycle считается от предыдущего
    # сканирования (ожидание поллинга + sync + rerun) и пишется всегда,
    # а не только при --run.
    import time as _time

    src, dest = Path(args.src), Path(args.dest)
    if args.poll <= 0:
        _emit(
            {"ok": False, "code": "F3N_USAGE", "error": "--poll must be positive"}, True
        )
        return 1
    known: str | None = None
    rerun_code = 0
    prev_scan: float | None = None
    try:
        while True:
            scan_start = _time.perf_counter()
            known, changed, note = f3n_watch.sync_once(src, dest, known)
            if note != "unchanged":
                _emit(
                    {
                        "ok": True,
                        "synced": changed,
                        "src": str(src),
                        "dest": str(dest),
                        "note": note,
                    },
                    True,
                )
            if changed and args.run:
                rerun_code, _ = f3n_watch.run_rerun(args.run)
                if rerun_code != 0:
                    _emit(
                        {
                            "ok": False,
                            "code": "F3N_BUILD",
                            "error": f"rerun exited {rerun_code}, keeping watch",
                        },
                        True,
                    )
            if changed:
                base = prev_scan if prev_scan is not None else scan_start
                f3n_watch.record_cycle(cycle, _time.perf_counter() - base, note)
            if args.once:
                if known is None:
                    return 1
                return 1 if rerun_code != 0 else 0
            prev_scan = scan_start
            _time.sleep(args.poll)
    except KeyboardInterrupt:
        return 0


def cmd_patch_day(args: argparse.Namespace) -> int:
    """f3n patch-day: IR diff, disabled verbs, codemod hints (SAM-236)."""
    argv: list[str] = []
    if args.check:
        argv.append("--check")
    else:
        if not args.old or not args.new:
            return _fail(
                "F3N_USAGE",
                "patch-day needs <old> <new> or --check",
                args.json,
                "f3n patch-day old-ir.json new-ir.json [--report-out F]",
            )
        argv += [args.old, args.new]
        if args.report_out:
            argv += ["--report-out", args.report_out]
        if args.verbs_out:
            argv += ["--verbs-out", args.verbs_out]
        if args.disable_header_out:
            argv += ["--disable-header-out", args.disable_header_out]
    if args.json:
        argv.append("--json")
    if args.check and (args.report_out or args.verbs_out or args.disable_header_out):
        return _fail(
            "F3N_USAGE",
            "--check takes no output files",
            args.json,
            "drop --report-out/--verbs-out/--disable-header-out",
        )
    try:
        return patch_day.main(argv)
    except SystemExit as e:
        return int(e.code) if isinstance(e.code, int) else 2


def _ns(**kw) -> argparse.Namespace:
    base = {
        "json": False,
        "form": "plugin",
        "style": "think",
        "caps": None,
        "dir": None,
        "plugin": None,
        "stub_ok": False,
        "src": None,
        "out": None,
        "input": None,
        "code": None,
        "all": False,
        "dest": None,
        "poll": 0.5,
        "once": False,
        "run": None,
        "cycle_out": None,
        "sign_key": None,
        "key_id": None,
        "keyring": None,
        "summary": "",
        "author": "",
        "location": None,
        "index": None,
        "game": "",
        "sdk": "",
        "pkg": None,
        "name": None,
        "version": None,
        "store": None,
        "allow_unsigned": False,
        "edition": None,
        "dry_run": False,
        "old": None,
        "new": None,
        "check": False,
        "report_out": None,
        "verbs_out": None,
        "disable_header_out": None,
    }
    base.update(kw)
    return argparse.Namespace(**base)


def self_test() -> int:
    failures = 0

    def check(name: str, cond: bool, extra: str = "") -> None:
        nonlocal failures
        print(
            ("PASS " if cond else "FAIL ")
            + name
            + (f" ({extra})" if extra and not cond else "")
        )
        if not cond:
            failures += 1

    # new: bad names/forms/styles fail closed, good scaffold has all files.
    with tempfile.TemporaryDirectory() as td:
        d = str(Path(td) / "demo")
        check("new-ok", cmd_new(_ns(name="demo_x", dir=d)) == 0)
        check(
            "new-files",
            all(
                (Path(d) / f).exists()
                for f in (
                    "plugin.cpp",
                    ".f3n.manifest",
                    "settings_schema.json",
                    "scene.json",
                    "meta/tool.txt",
                )
            ),
        )
        check("new-bad-name", cmd_new(_ns(name="Bad Name!", dir=d + "2")) != 0)
        check(
            "new-bad-form", cmd_new(_ns(name="demo_x", dir=d + "3", form="nope")) != 0
        )
        check(
            "new-bad-style", cmd_new(_ns(name="demo_x", dir=d + "4", style="nope")) != 0
        )
        check(
            "new-bad-cap",
            cmd_new(_ns(name="demo_x", dir=d + "5", caps="kCapNope")) != 0,
        )
        # every form/style pair renders a scaffold that passes the same
        # gates as examples (U-01): preflight + macro gate, Suite arity from
        # the header, entry point, manifest caps == requested caps.
        try:
            sys.path.insert(0, str(REPO / "tools" / "check"))
            import macro_gate as _mg
        except ImportError:
            _mg = None  # type: ignore[assignment]
        try:
            _suite_src = (REPO / "sdk" / "include" / "fn" / "test.hpp").read_text(
                encoding="utf-8"
            )
            _m = re.search(r"struct Suite \{(.*?)\n\};", _suite_src, re.S)
            suite_fields = (
                len([ln for ln in _m.group(1).splitlines() if ln.strip().endswith(";")])
                if _m
                else 2
            )
        except OSError:
            suite_fields = 2
        ok = True
        worst: list[str] = []
        for form in FORMS:
            for style in STYLES:
                dd = str(Path(td) / f"t_{form}_{style}")
                if (
                    cmd_new(
                        _ns(
                            name="t",
                            dir=dd,
                            form=form,
                            style=style,
                            caps="kCapOrders,kCapDraw",
                        )
                    )
                    != 0
                ):
                    ok = False
                    worst.append(f"{form}/{style}: new failed")
                    continue
                src = (Path(dd) / "plugin.cpp").read_text(encoding="utf-8")
                if _preflight(Path(dd) / "plugin.cpp"):
                    ok = False
                    worst.append(f"{form}/{style}: preflight hit own template")
                if _mg is not None and _mg.scan(
                    f"f3n-template/{form}-{style}.cpp", src, set()
                ):
                    ok = False
                    worst.append(f"{form}/{style}: macro gate hit own template")
                inits = re.findall(r"kTests\s*\{([^}]*)\}", src)
                if not inits or inits[0].count(",") != suite_fields - 1:
                    ok = False
                    worst.append(f"{form}/{style}: Suite init arity drift")
                if "DotaPluginEntry" not in src:
                    ok = False
                    worst.append(f"{form}/{style}: no entry point")
                for cap in ("kCapOrders", "kCapDraw"):
                    if cap not in src:
                        ok = False
                        worst.append(f"{form}/{style}: caps not in manifest")
                if "fn::Chart" in src or "fn::bt::" in src:
                    ok = False
                    worst.append(
                        f"{form}/{style}: phantom SDK type (not in sdk/include)"
                    )
        check("new-all-forms-styles", ok, "; ".join(worst[:3]))
        if _mg is not None:
            sys.path.remove(str(REPO / "tools" / "check"))
        # data form embeds its rules (kFormRules): no sidecar file that
        # pack would reject and no silent divergence from the template.
        check(
            "new-data-rules",
            "kFormRules"
            in (Path(td) / "t_data_think" / "plugin.cpp").read_text(encoding="utf-8")
            and not (Path(td) / "t_data_think" / "rules.json").exists(),
        )
        check(
            "new-free-fns",
            "FreeInit"
            in (Path(td) / "t_free_think" / "plugin.cpp").read_text(encoding="utf-8"),
        )
        # --caps dedupes: repeats pass new/build/pack (F3P_05 otherwise).
        dup = str(Path(td) / "dupcaps")
        check(
            "new-dup-caps",
            cmd_new(_ns(name="dup", dir=dup, caps="kCapOrders,kCapOrders")) == 0,
        )
        man_dup = json.loads((Path(dup) / ".f3n.manifest").read_text(encoding="utf-8"))
        check("new-dup-caps-once", man_dup.get("caps_required") == ["kCapOrders"])
        check("build-dup-caps", cmd_build(_ns(dir=dup)) == 0)
        check(
            "pack-dup-caps", cmd_pack(_ns(src=dup, out=str(Path(td) / "dup.f3p"))) == 0
        )
        # --dir over an existing file fails closed (no traceback).
        fpath = Path(td) / "afile"
        fpath.write_text("x", encoding="utf-8")
        check("new-over-file", cmd_new(_ns(name="t", dir=str(fpath))) == 1)
        # Empty rights list is a usage error, never a compilable template.
        check(
            "new-empty-caps",
            cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps"), caps=",")) == 2,
        )
        check(
            "new-empty-caps-blanks",
            cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps2"), caps=" , ,")) == 2,
        )
        # An explicitly passed --caps "" must not silently become the
        # default: it is the same usage error as ",".
        check(
            "new-empty-caps-str",
            cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps3"), caps="")) == 2,
        )
        check("caps-expr-empty", _caps_expr([]) == "0")
        # Declared caps parse out of the scaffold for the --plugin E1019 link.
        req, opt = _source_caps(
            _render_plugin("t", "plugin", "think", ["kCapOrders", "kCapDraw"])
        )
        check("source-caps", req == ["kCapDraw", "kCapOrders"] and opt == [])
        check("source-caps-absent", _source_caps("int f();\n") == (None, None))
        check("audit-paths-none", _audit_paths(["x.dll", "show/output"]) is None)
        # full chain: new -> build -> test -> pack -> verify.
        c = str(Path(td) / "chain")
        check("chain-new", cmd_new(_ns(name="chain", dir=c)) == 0)
        check("chain-build", cmd_build(_ns(dir=c)) == 0)
        check("chain-test", cmd_test(_ns(dir=c)) == 0)
        pkg = str(Path(td) / "chain.f3p")
        check("chain-pack", cmd_pack(_ns(src=c, out=pkg)) == 0 and Path(pkg).is_file())
        try:
            rep = f3p.verify(pkg)
            check("chain-verify", isinstance(rep, dict))
        except f3p.F3PError as e:
            check("chain-verify", False, str(e))
        # SAM-230 (plan_v3 V-03/V-04): editions + f3n migrate.
        edata = _editions()
        check(
            "editions-current",
            edata.get("current_edition") == 2
            and edata.get("steps", {}).get("1", {}).get("to") == 2,
        )
        step_path = REPO / str(edata.get("steps", {}).get("1", {}).get("codemod", ""))
        check("editions-codemod-exists", step_path.is_file())
        # editions.json current pins fn::kCurrentEdition (the JSON is the
        # runner-side source, the header the host-side truth).
        try:
            mhead = re.search(
                r"kCurrentEdition\s*=\s*(\d+)",
                (REPO / "sdk" / "include" / "fn" / "manifest.hpp").read_text(
                    encoding="utf-8"
                ),
            )
            head_ed = int(mhead.group(1)) if mhead else -1
        except OSError:
            head_ed = -1
        check(
            "editions-header-sync",
            head_ed == edata.get("current_edition"),
            f"json={edata.get('current_edition')} header={head_ed}",
        )
        # Scaffold stamps the current edition in code + JSON card, linked.
        ed = _current_edition()
        demo_src = (Path(d) / "plugin.cpp").read_text(encoding="utf-8")
        check(
            "new-edition-stamped",
            f"DotaPluginEdition = {ed}" in demo_src
            and f".edition = {ed}" in demo_src
            and "ManifestEditionMatch" in demo_src,
        )
        check(
            "new-edition-manifest",
            json.loads((Path(d) / ".f3n.manifest").read_text(encoding="utf-8")).get(
                "edition"
            )
            == ed,
        )
        check(
            "edition-link-ok",
            _edition_link(
                {"edition": ed},
                f"DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = {ed};",
            )[0],
        )
        check(
            "edition-link-mismatch",
            not _edition_link(
                {"edition": ed},
                "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;",
            )[0],
        )
        check("edition-link-legacy", _edition_link({}, "int f();\n")[0])
        check(
            "edition-link-bad",
            not _edition_link({"edition": "2"}, "")[0]
            and not _edition_link({"edition": True}, "")[0]
            and not _edition_link({"edition": 0}, "")[0],
        )
        # Golden fixture: old plugin -> expected diff, result builds.
        gold = REPO / "tests" / "f3n_migrate_golden"
        gdir = Path(td) / "migrate_probe"
        gdir.mkdir()
        (gdir / "plugin.cpp").write_text(
            (gold / "plugin_before.cpp").read_text(encoding="utf-8"), encoding="utf-8"
        )
        (gdir / ".f3n.manifest").write_text(
            (gold / "manifest_before.json").read_text(encoding="utf-8"),
            encoding="utf-8",
        )
        check("migrate-dry-run", cmd_migrate(_ns(dir=str(gdir), dry_run=True)) == 0)
        check(
            "migrate-dry-run-clean",
            (gdir / "plugin.cpp").read_text(encoding="utf-8")
            == (gold / "plugin_before.cpp").read_text(encoding="utf-8")
            and (gdir / ".f3n.manifest").read_text(encoding="utf-8")
            == (gold / "manifest_before.json").read_text(encoding="utf-8"),
        )
        check("migrate-apply", cmd_migrate(_ns(dir=str(gdir))) == 0)
        check(
            "migrate-diff",
            (gdir / "plugin.cpp").read_text(encoding="utf-8")
            == (gold / "plugin_after.cpp").read_text(encoding="utf-8"),
        )
        check(
            "migrate-manifest",
            (gdir / ".f3n.manifest").read_text(encoding="utf-8")
            == (gold / "manifest_after.json").read_text(encoding="utf-8"),
        )
        # The migrated result carries no auto-rewritable site (it would
        # fail codemod --check), no deleted name, and needs no further
        # manual step.
        migrated = (gdir / "plugin.cpp").read_text(encoding="utf-8")
        _, left = codemod_sam216.process_text(migrated, False)
        dleft, mmanual = codemod_sam216.findings(migrated, False)
        check("migrate-clean", left == 0 and not mmanual and not dleft)
        # The migrated result still builds (skipped without a toolchain,
        # same contract as f3n build --dir).
        okc, logc = _try_syntax_compile(gdir / "plugin.cpp")
        check(
            "migrate-compiles",
            okc is not False,
            "" if okc is not False else logc[-500:],
        )
        # Second run is a no-op; downgrade and unknown targets fail closed.
        check("migrate-idempotent", cmd_migrate(_ns(dir=str(gdir))) == 0)
        check("migrate-downgrade", cmd_migrate(_ns(dir=str(gdir), edition=1)) != 0)
        check("migrate-bad-target", cmd_migrate(_ns(dir=str(gdir), edition=99)) != 0)
        # JSON report shape.
        jdir = Path(td) / "migrate_json"
        jdir.mkdir()
        (jdir / "plugin.cpp").write_text(
            (gold / "plugin_before.cpp").read_text(encoding="utf-8"), encoding="utf-8"
        )
        (jdir / ".f3n.manifest").write_text(
            (gold / "manifest_before.json").read_text(encoding="utf-8"),
            encoding="utf-8",
        )
        import io as _iom
        import contextlib as _ctxm

        _bufm = _iom.StringIO()
        with _ctxm.redirect_stdout(_bufm):
            _rcm = cmd_migrate(_ns(dir=str(jdir), json=True))
        try:
            _jdoc = json.loads(_bufm.getvalue())
        except ValueError:
            _jdoc = None
        check(
            "migrate-json",
            _rcm == 0
            and isinstance(_jdoc, dict)
            and _jdoc.get("from") == 1
            and _jdoc.get("to") == ed
            and _jdoc.get("rewrites", 0) > 0
            and _jdoc.get("blocked", []) == [],
        )
        # Deleted-but-not-rewritable spellings (GetOwner/GetAbility/...,
        # SubmitAsync: DELETED_RES with no AUTO_RULE) fail closed: the
        # edition is NOT bumped, so a half-migrated tree never ships as
        # the new edition; a rerun after hand-fixing finishes the job.
        bdir = Path(td) / "migrate_blocked"
        bdir.mkdir()
        _BPROBE = (
            "void F(CEntity e, CModifier m) {\n"
            "  auto hs = World::Heroes();\n"
            "  auto o = e.GetOwner();\n"
            "  auto a = m.GetAbility();\n"
            "  (void)orders::SubmitAsync(b);\n"
            "}\n"
            "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n"
            "inline constexpr fn::Manifest kM{"
            '.name = "b", .version = {0, 1, 0}, .edition = 1};\n'
        )
        (bdir / "plugin.cpp").write_text(_BPROBE, encoding="utf-8")
        (bdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 1}), encoding="utf-8"
        )
        check("migrate-blocked", cmd_migrate(_ns(dir=str(bdir))) != 0)
        _bman = json.loads((bdir / ".f3n.manifest").read_text(encoding="utf-8"))
        _bsrc = (bdir / "plugin.cpp").read_text(encoding="utf-8")
        check(
            "migrate-blocked-keeps-edition",
            _bman.get("edition") == 1
            and "DotaPluginEdition = 1" in _bsrc
            and ".edition = 1" in _bsrc,
        )
        check(
            "migrate-blocked-keeps-auto",
            "::dota::Entities::Heroes()" in _bsrc and "GetOwner()" in _bsrc,
        )
        # Same probe via --dry-run: report is nonzero, disk untouched.
        rdir = Path(td) / "migrate_blocked_dry"
        rdir.mkdir()
        (rdir / "plugin.cpp").write_text(_BPROBE, encoding="utf-8")
        (rdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 1}), encoding="utf-8"
        )
        check(
            "migrate-blocked-dry-run",
            cmd_migrate(_ns(dir=str(rdir), dry_run=True)) != 0,
        )
        check(
            "migrate-blocked-dry-clean",
            (rdir / "plugin.cpp").read_text(encoding="utf-8") == _BPROBE
            and json.loads((rdir / ".f3n.manifest").read_text(encoding="utf-8")).get(
                "edition"
            )
            == 1,
        )
        # JSON shape of the blocked report.
        import io as _iob
        import contextlib as _ctxb

        _bufb = _iob.StringIO()
        with _ctxb.redirect_stdout(_bufb):
            _rcb = cmd_migrate(_ns(dir=str(rdir), json=True, dry_run=True))
        try:
            _jblocked = json.loads(_bufb.getvalue())
        except ValueError:
            _jblocked = None
        check(
            "migrate-blocked-json",
            _rcb != 0
            and isinstance(_jblocked, dict)
            and len(_jblocked.get("blocked", [])) > 0
            and _jblocked.get("dry_run") is True,
        )
        # Card/code disagreement fails closed (same coherence as
        # _edition_link): neither side is stamped, nothing is written.
        xdir = Path(td) / "migrate_mismatch"
        xdir.mkdir()
        (xdir / "plugin.cpp").write_text(
            "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n", encoding="utf-8"
        )
        (xdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 2}), encoding="utf-8"
        )
        check("migrate-mismatch", cmd_migrate(_ns(dir=str(xdir))) != 0)
        check(
            "migrate-mismatch-clean",
            (xdir / "plugin.cpp").read_text(encoding="utf-8")
            == "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n"
            and json.loads((xdir / ".f3n.manifest").read_text(encoding="utf-8")).get(
                "edition"
            )
            == 2,
        )
        # A present-but-bad card edition fails like _edition_link, it is
        # never silently defaulted (that would loop build<->migrate).
        ydir = Path(td) / "migrate_bad_ed"
        ydir.mkdir()
        (ydir / "plugin.cpp").write_text(
            "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n", encoding="utf-8"
        )
        (ydir / ".f3n.manifest").write_text(
            json.dumps({"edition": "2"}), encoding="utf-8"
        )
        check("migrate-bad-edition", cmd_migrate(_ns(dir=str(ydir))) != 0)
        # build preflight catches forbidden constructs.
        baddir = str(Path(td) / "bad")
        cmd_new(_ns(name="bad", dir=baddir))
        (Path(baddir) / "plugin.cpp").write_text(
            "void f() { throw 1; }\n", encoding="utf-8"
        )
        check("build-preflight-throw", cmd_build(_ns(dir=baddir)) != 0)
        # SAM-224: keygen -> pack(sign) -> publish -> install/update/rollback,
        # doctor --pkg/--store; unsigned local warns, catalog unsigned refused.
        key = str(Path(td) / "author.json")
        check(
            "keygen-ok",
            cmd_keygen(_ns(key_id="author-key", out=key)) == 0 and Path(key).is_file(),
        )
        check("keygen-exists", cmd_keygen(_ns(key_id="author-key", out=key)) != 0)
        check("keygen-bad-id", cmd_keygen(_ns(key_id="../x", out=key + "2")) != 0)
        ring = str(Path(td) / "ring.json")
        Path(ring).write_text(
            json.dumps(
                {
                    "keys": {
                        "author-key": json.loads(Path(key).read_text(encoding="utf-8"))[
                            "public"
                        ]
                    },
                    "revoked": [],
                }
            ),
            encoding="utf-8",
        )
        spkg = str(Path(td) / "signed.f3p")
        check(
            "pack-sign",
            cmd_pack(_ns(src=c, out=spkg, sign_key=[key])) == 0
            and Path(spkg).is_file(),
        )
        idx = str(Path(td) / "catalog.json")
        check(
            "publish-ok",
            cmd_publish(
                _ns(
                    pkg=spkg,
                    index=idx,
                    location=spkg,
                    keyring=ring,
                    summary="demo",
                    author="author-key",
                )
            )
            == 0
            and Path(idx).is_file(),
        )
        check(
            "publish-unsigned",
            cmd_publish(_ns(pkg=pkg, index=idx, location=pkg, keyring=ring)) != 0,
        )
        store = str(Path(td) / "store")
        check(
            "install-catalog-unpinned",
            cmd_install(_ns(name="chain", index=idx, store=store)) != 0,
        )
        check(
            "install-catalog",
            cmd_install(_ns(name="chain", index=idx, store=store, keyring=ring)) == 0,
        )
        check(
            "update-current",
            cmd_update(_ns(name="chain", index=idx, store=store, keyring=ring)) != 0,
        )
        check("rollback-none", cmd_rollback(_ns(name="chain", store=store)) != 0)
        ustore = str(Path(td) / "ustore")
        check(
            "install-local-unsigned-refused",
            cmd_install(_ns(pkg=pkg, store=ustore)) != 0,
        )
        check(
            "install-local-unsigned-consent",
            cmd_install(_ns(pkg=pkg, store=ustore, allow_unsigned=True)) == 0,
        )
        checks = _doctor_checks() + _sig_checks(
            _ns(pkg=[spkg], store=store, keyring=ring)
        )
        check(
            "doctor-sig-shape",
            all({"name", "ok", "detail", "fix"} <= set(x) for x in checks),
        )
        check(
            "doctor-sig-pass",
            all(
                x["ok"] or x.get("optional")
                for x in checks
                if x["name"].startswith(("sig:", "store:"))
            ),
        )
        bad_checks = [
            x
            for x in _sig_checks(_ns(pkg=[pkg], keyring=ring))
            if x["name"].startswith("sig:")
        ]
        check(
            "doctor-unsigned-warns",
            len(bad_checks) == 1
            and not bad_checks[0]["ok"]
            and bad_checks[0].get("optional") is True,
        )

    # explain renders every registry code (acceptance: page per code).
    reg = json.loads(
        (REPO / "docs" / "errors" / "registry.json").read_text(encoding="utf-8")
    )
    bad_codes = []
    for entry in reg["codes"]:
        try:
            body = f3n_explain.explain(entry["code"])
            if "## " not in body:
                bad_codes.append(entry["code"] + " (no sections)")
        except (KeyError, FileNotFoundError) as e:
            bad_codes.append(f"{entry['code']}: {e}")
    check(
        f"explain-all-{len(reg['codes'])}-codes",
        not bad_codes,
        "; ".join(bad_codes[:5]),
    )

    # image audit hits each loader code path on synthetic inputs.
    with tempfile.TemporaryDirectory() as td:
        good = Path(td) / "good.obj"
        good.write_bytes(f3p._synthetic_obj(8, 0))
        check("image-clean", _check_image(good) == [])
        check("image-tier", _image_tier(good.stat().st_size) == "T0")
        bad_req = Path(td) / "badreq.obj"
        bad_req.write_bytes(f3p._synthetic_obj(8, 0))
        check(
            "image-E1019",
            any(c == "E1019" for c, _ in _check_image(bad_req, ["kCapDraw"], [])),
        )
        tiny = Path(td) / "tiny.obj"
        tiny.write_bytes(b"\x00" * 10)
        check("image-E1001", any(c == "E1001" for c, _ in _check_image(tiny)))
        badm = Path(td) / "badm.obj"
        badm.write_bytes(struct.pack("<HHIIIHH", 0xFFFF, 0, 0, 0, 0, 0, 0))
        check("image-E1002", any(c == "E1002" for c, _ in _check_image(badm)))
        # synthetic without the entry export fails E1010 (loader needs it).
        noentry = Path(td) / "noentry.obj"
        raw = bytearray(f3p._synthetic_obj(8, 0))
        raw = raw.replace(b"DotaPluginEntry\0", b"DotaPluginX....\0")
        noentry.write_bytes(bytes(raw))
        check("image-E1010", any(c == "E1010" for c, _ in _check_image(noentry)))

        # W^X / TLS / XCU mirror host/src/coff_loader.cpp bit-for-bit.
        def _patched(
            caps: tuple[int, int],
            sec: int,
            name: bytes | None = None,
            chars: int | None = None,
            machine: int | None = None,
        ) -> Path:
            raw = bytearray(f3p._synthetic_obj(*caps))
            if machine is not None:
                struct.pack_into("<H", raw, 0, machine)
            if name is not None:
                raw[20 + sec * 40 : 20 + sec * 40 + 8] = name
            if chars is not None:
                struct.pack_into("<I", raw, 20 + sec * 40 + 36, chars)
            p = Path(td) / f"p{sec}_{abs(hash((name, chars, machine))) % 99991}.obj"
            p.write_bytes(bytes(raw))
            return p

        wx = _patched((8, 0), 1, chars=0xA0000020)  # WRITE|EXECUTE .text
        check("image-E1003", any(c == "E1003" for c, _ in _check_image(wx)))
        wr = _patched((8, 0), 1, chars=0xC0000040)  # WRITE|READ .text: clean
        check(
            "image-E1003-read-clean", not any(c == "E1003" for c, _ in _check_image(wr))
        )
        tls = _patched((8, 0), 1, name=b".tls$AA\0")
        check("image-E1004-tls-sub", any(c == "E1004" for c, _ in _check_image(tls)))
        tss = _patched((8, 0), 1, name=b"$TSS\0\0\0\0")
        check("image-E1004-tss", any(c == "E1004" for c, _ in _check_image(tss)))
        xcu_zero = _patched((0, 0), 0, name=b".CRT$XCU")
        check(
            "image-E1005-zero-clean",
            not any(c == "E1005" for c, _ in _check_image(xcu_zero)),
        )
        xcu_nonzero = _patched((8, 0), 0, name=b".CRT$XCU")
        check(
            "image-E1005-nonzero",
            any(c == "E1005" for c, _ in _check_image(xcu_nonzero)),
        )
        i386 = _patched((8, 0), 0, machine=0x14C)
        check("image-E1002-i386", any(c == "E1002" for c, _ in _check_image(i386)))
        arm64 = _patched((8, 0), 0, machine=0xAA64)
        check("image-E1002-arm64", any(c == "E1002" for c, _ in _check_image(arm64)))

    # preflight sees through comments/strings, catches spaced std:: uses.
    with tempfile.TemporaryDirectory() as td:

        def _noisy(text: str) -> Path:
            p = Path(td) / f"n{abs(hash(text)) % 99991}.cpp"
            p.write_text(text, encoding="utf-8")
            return p

        noisy = (
            "void f() { /* throw */ }\n// std::vector<int> x;\n"
            'const char *s = "catch";\n'
        )
        check("preflight-quiet", _preflight(_noisy(noisy)) == [])
        check(
            "preflight-spaced-std",
            any(
                "std-контейнеры" in f
                for f in _preflight(_noisy("std :: unordered_set<int> *p;\n"))
            ),
        )
        check(
            "preflight-real-throw",
            any(
                "исключения" in f for f in _preflight(_noisy("void f() { throw 1; }\n"))
            ),
        )
        # Stringly domain calls trip §2 in code, stay quiet in comments,
        # and typed enum-ids (the §2-compliant form) stay quiet too.
        check(
            "preflight-str-call",
            any(
                "строковые доменные" in f
                for f in _preflight(_noisy('void f() { GetItem("blink"); }\n'))
            ),
        )
        check(
            "preflight-str-call-quiet",
            _preflight(_noisy('// GetItem("blink")\n/* Special("x") */\n')) == [],
        )
        check(
            "preflight-typed-id-quiet",
            _preflight(_noisy("void f() { GetItem(ItemId::Blink); }\n")) == [],
        )

    # CLI surface: --json after the subcommand, usage codes, watch --json.
    check(
        "json-after-subcommand",
        build_parser().parse_args(["new", "demo", "--json"]).json is True,
    )
    check(
        "json-before-subcommand",
        build_parser().parse_args(["--json", "new", "demo"]).json is True,
    )
    check(
        "json-before-doctor",
        build_parser().parse_args(["--json", "doctor"]).json is True,
    )
    check(
        "json-either-position-agree",
        build_parser().parse_args(["--json", "watch", "--src", "a", "--dest", "b"]).json
        is True
        and build_parser()
        .parse_args(["watch", "--src", "a", "--dest", "b", "--json"])
        .json
        is True,
    )
    # End-to-end: global --json reaches the command (was silently dropped).
    import io as _io
    import contextlib as _ctxlib

    _buf = _io.StringIO()
    with _ctxlib.redirect_stdout(_buf):
        _drc = main(["--json", "doctor"])
    try:
        _ddoc = json.loads(_buf.getvalue())
    except ValueError:
        _ddoc = None
    check(
        "json-before-doctor-emits-json",
        _drc in (0, 1) and isinstance(_ddoc, dict) and "checks" in _ddoc,
    )
    check("explain-no-code-is-usage", main(["explain"]) == 2)
    with tempfile.TemporaryDirectory() as td:
        wsrc = Path(td) / "in.obj"
        wdst = Path(td) / "out.obj"
        wsrc.write_bytes(b"v1")
        check(
            "watch-json-once",
            cmd_watch(_ns(src=str(wsrc), dest=str(wdst), once=True, json=True)) == 0
            and wdst.read_bytes() == b"v1",
        )
        cyc = Path(td) / "cycle.jsonl"
        check(
            "watch-run-cycle-out",
            cmd_watch(
                _ns(
                    src=str(wsrc),
                    dest=str(wdst),
                    once=True,
                    run=sys.executable + " -c 'pass'",
                    cycle_out=str(cyc),
                )
            )
            == 0
            and len(cyc.read_text(encoding="utf-8").splitlines()) == 1,
        )
        # --json watch keeps the same loop contract: edit-cycle is written
        # with or without --run, and a non-positive poll is exit 1.
        cyc2 = Path(td) / "cycle_json.jsonl"
        check(
            "watch-json-cycle-out",
            cmd_watch(
                _ns(
                    src=str(wsrc),
                    dest=str(wdst),
                    once=True,
                    json=True,
                    cycle_out=str(cyc2),
                )
            )
            == 0
            and len(cyc2.read_text(encoding="utf-8").splitlines()) == 1,
        )
        check(
            "watch-json-bad-poll",
            cmd_watch(_ns(src="a", dest="b", poll=0, json=True)) == 1,
        )
        # Tier pins are source bytes (fn_tier_size.py), not an image limit:
        # _check_image must not reject on them, and the pins must match
        # the JSON the gate keeps fresh (no stale fallback in reports).
        pins = json.loads((REPO / "docs" / "fn_tiers.json").read_text(encoding="utf-8"))
        check(
            "tier-pins-fresh",
            _tier_pins() == (pins["t0_lean"], pins["t1"], pins["all"]),
        )

    # doctor names a cause + fix on a toolchain-less PATH.
    checks = _doctor_checks()
    check(
        "doctor-shape", all({"name", "ok", "detail", "fix"} <= set(c) for c in checks)
    )
    check("doctor-causes-have-fixes", all(c["fix"] for c in checks if not c["ok"]))
    # buck2 gates only build --plugin; the scaffold flow (new/build --dir,
    # test/pack) works without it, so off Windows it warns instead of fails.
    if os.name != "nt":
        _buck = next(c for c in checks if c["name"] == "buck2")
        check("doctor-buck2-optional", _buck.get("optional") is True)
    # Compiler floor: too old fails, fresh passes, unknown stays silent-ok.
    check(
        "cxx-floor-msvc-new",
        _cxx_floor_status(
            "Microsoft (R) C/C++ Optimizing Compiler Version 19.38.33134 for x64"
        )
        is True,
    )
    check(
        "cxx-floor-msvc-old",
        _cxx_floor_status(
            "Microsoft (R) C/C++ Optimizing Compiler Version 19.20.27508 for x64"
        )
        is False,
    )
    check(
        "cxx-floor-gcc",
        _cxx_floor_status("g++ (Ubuntu 11.4.0-1ubuntu1~22.04) 11.4.0") is True,
    )
    check("cxx-floor-gcc-old", _cxx_floor_status("g++ (GCC) 7.5.0") is False)
    check("cxx-floor-clang", _cxx_floor_status("clang version 14.0.0") is True)
    check("cxx-floor-unknown", _cxx_floor_status("") is None)

    # docs: broken examples fail, clean pass (freshness covered by api_docs).
    with tempfile.TemporaryDirectory() as td:
        droo = Path(td)
        (droo / "docs").mkdir()
        for name in DOCS_EXAMPLE_FILES:
            (droo / name).write_text("", encoding="utf-8")
        check("docs-clean", _check_docs_dir(droo) == [])
        (droo / DOCS_EXAMPLE_FILES[0]).write_text(
            "bad\n```cpp\nvoid f() {\n```\n", encoding="utf-8"
        )
        check("docs-unbalanced", _check_docs_dir(droo) != [])
        (droo / DOCS_EXAMPLE_FILES[0]).write_text(
            "bad\n```cpp\n#include <vector>\nstd::vector<int> v;\n```\n",
            encoding="utf-8",
        )
        check("docs-banned", _check_docs_dir(droo) != [])
        (droo / DOCS_EXAMPLE_FILES[0]).write_text(
            'bad\n```cpp\nauto x = GetItem("blink");\n```\n', encoding="utf-8"
        )
        check("docs-strcall", _check_docs_dir(droo) != [])
        # Minor round-1: a new example in docs/areas/ is discovered; the
        # generated docs/api and violation-demo docs/errors stay outside.
        (droo / "docs" / "areas").mkdir()
        (droo / "docs" / "areas" / "new.md").write_text(
            "bad\n```cpp\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-subdir-discovered", _check_docs_dir(droo) != [])
        # Round-1 major: ```c++ illustrations are bounded by an explicit
        # manifest (file + exact count + reason); unlisted/count drift fails.
        (droo / "docs" / "illustrations.json").write_text(
            json.dumps(
                {
                    "files": {
                        "docs/plan_v3.md": {"count": 1, "reason": "future API sketch"}
                    }
                }
            ),
            encoding="utf-8",
        )
        ill = [("docs/plan_v3.md", 1, "x")]
        check("illustrations-manifest-ok", _check_docs_illustrations(droo, ill) == [])
        check(
            "illustrations-unlisted",
            _check_docs_illustrations(droo, ill + [("docs/cookbook.md", 1, "y")]) != [],
        )
        check(
            "illustrations-count",
            _check_docs_illustrations(droo, ill + [("docs/plan_v3.md", 2, "y")]) != [],
        )
        (droo / "docs" / "illustrations.json").write_text(
            json.dumps({"files": {"docs/plan_v3.md": {"count": 1, "reason": " "}}}),
            encoding="utf-8",
        )
        check("illustrations-empty-reason", _check_docs_illustrations(droo, ill) != [])
        (droo / "docs" / "illustrations.json").unlink()
        (droo / "docs" / "areas" / "new.md").unlink()
        # SAM-222 fix: сбросить временный файл с заведомо плохим примером —
        # иначе его находка роняет все последующие семантические пробы.
        (droo / DOCS_EXAMPLE_FILES[0]).write_text("", encoding="utf-8")
        # Semantic probes go to a semantic file (cookbook): an unknown
        # call, an unknown type and a string-into-number all fail, while a
        # snippet over real SDK names passes (no false positives).
        sem = droo / "docs" / "cookbook.md"
        sem.write_text(
            "bad\n```cpp\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-unknown-call", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nUndefinedTypeNoSuchThing v;\n```\n", encoding="utf-8"
        )
        check("docs-unknown-type", _check_docs_dir(droo) != [])
        sem.write_text('bad\n```cpp\nint y = "hello";\n```\n', encoding="utf-8")
        check("docs-string-number", _check_docs_dir(droo) != [])
        # Round-2/3 probes: member calls, qualified tails on known types
        # and bare uses fail in the semantic file...
        sem.write_text(
            "bad\n```cpp\nvoid f(CHero me) { me.NoSuchMethodXYZ(); }\n```\n",
            encoding="utf-8",
        )
        check("docs-unknown-member", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nauto x = World::NoSuchMethodXYZ();\n```\n", encoding="utf-8"
        )
        check("docs-unknown-qual-tail", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nint f() { return undefined_variable_xyz; }\n```\n",
            encoding="utf-8",
        )
        check("docs-unknown-bare", _check_docs_dir(droo) != [])
        sem.write_text("", encoding="utf-8")
        # ...and in a former non-semantic file (coverage is all-files now).
        vk = droo / "docs" / "value_kinds.md"
        vk.write_text(
            "bad\n```cpp\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-strictfile-call", _check_docs_dir(droo) != [])
        vk.write_text('bad\n```cpp\nint y = "hello";\n```\n', encoding="utf-8")
        check("docs-strictfile-string-number", _check_docs_dir(droo) != [])
        vk.write_text("", encoding="utf-8")
        # No file-level exemptions (U-13: every ```cpp block compiles):
        # plan_v3.md is as strict as any working doc.
        plan = droo / "docs" / "plan_v3.md"
        plan.write_text(
            "bad\n```cpp\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-planfile-names", _check_docs_dir(droo) != [])
        plan.write_text("bad\n```cpp\nvoid f() {\n```\n", encoding="utf-8")
        check("docs-planfile-balance", _check_docs_dir(droo) != [])
        plan.write_text(
            "ok\n```c++\nauto x = UndefinedFutureApi(1,2);\n```\n", encoding="utf-8"
        )
        check(
            "docs-illustration-names",
            _check_docs_dir(droo) == [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        plan.write_text("bad\n```c++\nvoid f() {\n```\n", encoding="utf-8")
        check("docs-illustration-balance", _check_docs_dir(droo) != [])
        plan.write_text("", encoding="utf-8")
        # Stale `cpp,sketch` fence: neither an example nor an
        # illustration — fail closed with a repair hint.
        sem.write_text(
            "bad\n```cpp,sketch\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-stalefence-fails", _check_docs_dir(droo) != [])
        sem.write_text("", encoding="utf-8")
        # Signature checks against real header parses (U-13): wrong
        # arity, string literal into a non-string parameter, string
        # literal into a typed variable, missing initializer and a
        # dangling operator all fail; correct calls pass.
        sem.write_text(
            "bad\n```cpp\nvoid f(CHero me) { me.Health(1, 2, 3); }\n```\n",
            encoding="utf-8",
        )
        check("docs-arity-member", _check_docs_dir(droo) != [])
        sem.write_text(
            'bad\n```cpp\nvoid f(CHero me) { me.Health("oops"); }\n```\n',
            encoding="utf-8",
        )
        check("docs-arity-string-arg", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nauto x = dota::dx::InGame(1, 2, 3);\n```\n", encoding="utf-8"
        )
        check("docs-arity-qual", _check_docs_dir(droo) != [])
        sem.write_text('bad\n```cpp\nHealth h = "hello";\n```\n', encoding="utf-8")
        check("docs-string-unit", _check_docs_dir(droo) != [])
        sem.write_text("bad\n```cpp\nauto x = ;;;\n```\n", encoding="utf-8")
        check("docs-missing-init", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nvoid f(CHero me) { me.Health(); + ; }\n```\n",
            encoding="utf-8",
        )
        check("docs-dangling-op", _check_docs_dir(droo) != [])
        # Round-4 probes (review rounds 1-7): compiler-grade classes the
        # name/arity lint used to miss must all fail the gate.
        sem.write_text("bad\n```cpp\nint x = 1 int y = 2;\n```\n", encoding="utf-8")
        check("docs-missing-semi", _check_docs_dir(droo) != [])
        sem.write_text("bad\n```cpp\nint x = 1 2;\n```\n", encoding="utf-8")
        check("docs-stacked-lit", _check_docs_dir(droo) != [])
        sem.write_text("bad\n```cpp\nint x = 1 + * 2;\n```\n", encoding="utf-8")
        check("docs-bad-deref", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nfn::Manifest m{..., .edition = 2};\n```\n", encoding="utf-8"
        )
        check("docs-ellipsis-init", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nDistance d = Duration{1.0f};\n```\n", encoding="utf-8"
        )
        check("docs-unit-ctor-mismatch", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nvoid f(CHero me) { int x = me; }\n```\n", encoding="utf-8"
        )
        check("docs-fund-from-class", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nvoid Tick(dota::CHero me) {\n"
            "  me.MoveTo(900);\n"
            "  dota::Health h = me.DistanceTo(me);\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-review-probe",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:4]),
        )
        sem.write_text("bad\n```cpp\nint f() { co_return 1; }\n```\n", encoding="utf-8")
        check("docs-coro-outside", _check_docs_dir(droo) != [])
        sem.write_text(
            "bad\n```cpp\nvoid f(CHero me) {\n"
            "  auto x = me.GetAbility<int>(1, 2);\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check("docs-template-arity", _check_docs_dir(droo) != [])
        # Round-5 probes (review rounds 1-7): unit algebra the name/arity
        # lint missed must fail the gate: mixed units in a binary `+`
        # (E1203), a unit argument into a foreign strict parameter, an
        # assignment of a foreign unit and a return of a foreign unit.
        sem.write_text(
            "bad\n```cpp\nauto x = dota::Distance{1.0f} + dota::Duration{1.0f};\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-binop-ctor",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "bad\n```cpp\ndota::Distance a = dota::Distance{1.0f};\n"
            "dota::Duration b = dota::Duration{2.0f};\n"
            "dota::Distance c = a + b;\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-binop-vars",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "bad\n```cpp\nvoid Tick(dota::CHero me) {\n"
            "  me.MoveTo(dota::Duration{1.0f});\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-arg-mismatch",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "bad\n```cpp\nvoid f() {\n"
            "  dota::Distance d = dota::Distance{1.0f};\n"
            "  d = dota::Duration{2.0f};\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-assign",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "bad\n```cpp\ndota::Distance f() {\n"
            "  return dota::Duration{1.0f};\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-return",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "bad\n```cpp\ndota::Distance f() {\n"
            "  return dota::Distance{1.0f} + dota::Duration{1.0f};\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-return-binop",
            _check_docs_dir(droo) != [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        # Same-unit algebra stays clean: no false positives on valid code.
        sem.write_text(
            "ok\n```cpp\ndota::Distance f(dota::Distance d) {\n"
            "  d += d;\n"
            "  return d + d;\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-unit-same-ok",
            _check_docs_dir(droo) == [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        # Round-6 probes (review rounds 1-7): compiler-grade classes the
        # gate used to miss must all fail: bare `return;` in a non-void
        # function, assignment into `const`, same-scope redeclaration,
        # `bool` literal into a strict unit, `Option<T>` into `float`,
        # `void`-call as a value, foreign return type, `T v(...)`
        # direct-init and a bare template without arguments.
        for probe_n, probe in (
            ("ret-void", "bad\n```cpp\nint f() { return; }\n```\n"),
            (
                "const-assign",
                "bad\n```cpp\nvoid g() { const int x = 1; x = 2; }\n```\n",
            ),
            (
                "redecl",
                "bad\n```cpp\nvoid g() { int probe_x = 1; int probe_x = 2; }\n```\n",
            ),
            ("bool-unit", "bad\n```cpp\ndota::Distance d = true;\n```\n"),
            ("opt-float", "bad\n```cpp\nfloat x = me.Item(ItemId::Sheepstick);\n```\n"),
            ("void-use", "bad\n```cpp\nvoid Sink() {} int n = Sink();\n```\n"),
            ("ret-foreign", "bad\n```cpp\nint f(CHero h) { return h; }\n```\n"),
            ("direct-init-bool", "bad\n```cpp\ndota::Distance d(true);\n```\n"),
            ("tmpl-noargs", "bad\n```cpp\nvoid g() { fn::Vec v; }\n```\n"),
            ("ret-empty-void-ok", "ok\n```cpp\nvoid f() { return; }\n```\n"),
            (
                "redecl-shadow-ok",
                "ok\n```cpp\nvoid g() { int x = 1; { int x = 2; } }\n```\n",
            ),
            (
                "for-scope-ok",
                "ok\n```cpp\nvoid f() { "
                "for (int i = 0; i < 2; ++i) {} "
                "for (int i = 0; i < 2; ++i) {} }\n```\n",
            ),
            (
                "void-passthrough-ok",
                "ok\n```cpp\nvoid g() {} void f() { return g(); }\n```\n",
            ),
            ("ctad-list-ok", "ok\n```cpp\nfn::Hysteresis h{1};\n```\n"),
        ):
            sem.write_text(probe, encoding="utf-8")
            got = _check_docs_dir(droo)
            if probe_n.endswith("-ok"):
                check("docs-" + probe_n, got == [], "; ".join(got[:3]))
            else:
                check("docs-" + probe_n, got != [], probe_n)
        sem.write_text("", encoding="utf-8")
        # Discovery, not a hard list: a brand-new docs file with a broken
        # example fails too (historically docs/migrate.md slipped through).
        newf = droo / "docs" / "extra_probe.md"
        newf.write_text(
            "bad\n```cpp\nauto x = undefined_function_xyz(1,2);\n```\n",
            encoding="utf-8",
        )
        check("docs-newfile-covered", _check_docs_dir(droo) != [])
        newf.unlink()
        sem.write_text(
            "ok\n```cpp\nvoid f(CHero me) {\n"
            "  auto hp = me.Health();\n"
            "  (void)hp;\n"
            "}\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-arity-ok",
            _check_docs_dir(droo) == [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text("", encoding="utf-8")
        # Fragments share the file context (order-independent), `auto`
        # and template-typed fields declare, attribute macros prefix decls.
        sem.write_text(
            "ok\n```cpp\nCHero lion = script::Me();\n```\n"
            "ok\n```cpp\nDamage d = laguna.DamageValue();\n"
            "auto laguna = me.GetAbility<abilities::LinaLagunaBlade>();\n```\n"
            "ok\n```cpp\nstruct S {\n"
            "  Task<void> combo_{};\n"
            "  void f() { (void)combo_; }\n"
            "};\n"
            "DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = 1;\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-context-ok",
            _check_docs_dir(droo) == [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.write_text(
            "ok\n```cpp\nfor (CNPC c : World::LaneCreeps()) { (void)c; }\n```\n",
            encoding="utf-8",
        )
        check(
            "docs-resolve-ok",
            _check_docs_dir(droo) == [],
            "; ".join(_check_docs_dir(droo)[:3]),
        )
        sem.unlink()
        check("docs-missing", _check_docs_dir(droo) != [])
    # real tree: examples canonical (pages freshness is api_docs' gate;
    # here only examples, so a stale page never fails this probe).
    check(
        "docs-tree-examples",
        _check_docs_dir(REPO) == [],
        "; ".join(_check_docs_dir(REPO)[:3]),
    )

    # ps parses and renders a host snapshot.
    snap = json.dumps(
        {
            "plugins": [
                {
                    "name": "demo",
                    "state": "running",
                    "loaded": True,
                    "faulted": False,
                    "fault_code": 0,
                    "widgets": 1,
                    "hooks": 2,
                    "quota_used": 3,
                    "quota_limit": 10,
                    "order_links": "",
                }
            ]
        }
    )
    try:
        check("ps-roundtrip", "demo" in f3n_ps.render(f3n_ps.parse(snap)))
    except ValueError as e:
        check("ps-roundtrip", False, str(e))

    # patch-day (SAM-236): needs args or --check, diffs the fixtures.
    old_ir = str(REPO / "tools" / "check" / "fixtures" / "patch_day" / "old.json")
    new_ir = str(REPO / "tools" / "check" / "fixtures" / "patch_day" / "new.json")
    check("patch-day-no-args-is-usage", main(["patch-day"]) == 2)
    check("patch-day-missing-is-usage", main(["patch-day", old_ir]) == 2)
    check("patch-day-check", main(["patch-day", "--check"]) == 0)
    _pbuf = _io.StringIO()
    with _ctxlib.redirect_stdout(_pbuf):
        _prc = main(["patch-day", old_ir, new_ir, "--json"])
    try:
        _pdoc = json.loads(_pbuf.getvalue())
    except ValueError:
        _pdoc = None
    check(
        "patch-day-json-disabled",
        _prc == 0
        and isinstance(_pdoc, dict)
        and "Entity_GetHealth" in [e["verb"] for e in _pdoc.get("disabled", [])]
        and "Entity_GetTeamNum" in _pdoc.get("enabled", []),
    )

    print("f3n --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def _add_json(p: argparse.ArgumentParser) -> None:
    # --json works both before and after the subcommand (CI ergonomics):
    # SUPPRESS keeps the subparser from overwriting a global --json with
    # its own default (argparse would otherwise reset it to False).
    p.add_argument(
        "--json",
        action="store_true",
        default=argparse.SUPPRESS,
        help="machine-readable output for CI",
    )


def build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(
        prog="f3n", description="Fentanyl plugin CLI (SAM-213)"
    )
    ap.add_argument(
        "--json", action="store_true", help="machine-readable output for CI"
    )
    ap.add_argument("--self-test", action="store_true", help="run f3n self-tests")
    sub = ap.add_subparsers(dest="cmd")

    p = sub.add_parser("new", help="scaffold a plugin (U-01)")
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--form", default="plugin")
    p.add_argument("--style", default="think")
    p.add_argument("--dir", default=None)
    p.add_argument(
        "--caps", default=None, help="comma-separated kCap* (default kCapOrders)"
    )

    p = sub.add_parser("build", help="buck2 DLL+COFF or scaffold preflight+stub (U-02)")
    _add_json(p)
    p.add_argument("--dir", default=None)
    p.add_argument(
        "--plugin", default=None, help="in-repo plugins/<name>.cpp via buck2"
    )
    p.add_argument(
        "--stub-ok", action="store_true", help="emit stub even with preflight findings"
    )

    p = sub.add_parser("test", help="find kTests + validate scaffold (U-08)")
    _add_json(p)
    p.add_argument("--dir", default=None)

    p = sub.add_parser(
        "migrate", help="codemod a plugin to a newer API edition (V-03/V-04)"
    )
    _add_json(p)
    p.add_argument("--dir", default=None)
    p.add_argument(
        "--edition", type=int, default=None, help="target edition (default: current)"
    )
    p.add_argument(
        "--dry-run", action="store_true", help="print the diff report, write nothing"
    )

    p = sub.add_parser("pack", help="build a .f3p package (K-03)")
    _add_json(p)
    p.add_argument("src")
    p.add_argument("out")
    p.add_argument(
        "--sign-key",
        action="append",
        default=None,
        help="private key JSON for ed25519 signing (repeatable)",
    )

    p = sub.add_parser("keygen", help="generate an ed25519 signing key (U-27)")
    _add_json(p)
    p.add_argument("--key-id", required=True)
    p.add_argument("--out", required=True)

    p = sub.add_parser("publish", help="prepare a catalog index entry (U-27)")
    _add_json(p)
    p.add_argument("pkg")
    p.add_argument("--index", required=True)
    p.add_argument(
        "--location", required=True, help="package url or index-relative file path"
    )
    p.add_argument("--keyring", default=None)
    p.add_argument("--summary", default="")
    p.add_argument("--author", default="")
    p.add_argument("--game", default="")
    p.add_argument("--sdk", default="")

    p = sub.add_parser(
        "install", help="install a plugin (local .f3p or catalog) (U-16)"
    )
    _add_json(p)
    p.add_argument("pkg", nargs="?", default=None)
    p.add_argument("--name", default=None)
    p.add_argument("--index", default=None)
    p.add_argument("--version", default=None)
    p.add_argument("--store", default=None)
    p.add_argument("--keyring", default=None)
    p.add_argument(
        "--allow-unsigned",
        action="store_true",
        help="explicit consent for an unsigned LOCAL package",
    )

    p = sub.add_parser("update", help="update a plugin from the catalog (U-21)")
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--index", default=None)
    p.add_argument("--store", default=None)
    p.add_argument("--keyring", default=None)

    p = sub.add_parser(
        "rollback", help="roll a plugin back to the previous version (U-21)"
    )
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--store", default=None)

    p = sub.add_parser("explain", help="error-code page from the registry (U-05)")
    _add_json(p)
    p.add_argument("code", nargs="?", default=None)
    p.add_argument("--all", action="store_true", help="render every registry code")

    p = sub.add_parser("doctor", help="environment diagnostics (U-14)")
    _add_json(p)
    p.add_argument(
        "--pkg",
        action="append",
        default=None,
        help="verify a .f3p file signature+hash (repeatable)",
    )
    p.add_argument("--store", default=None, help="re-verify an install store")
    p.add_argument("--keyring", default=None)

    p = sub.add_parser("ps", help="plugin processes from a host snapshot (U-15)")
    _add_json(p)
    p.add_argument("--input", default=None)

    p = sub.add_parser("docs", help="doc examples as tests (U-13)")
    _add_json(p)
    p.add_argument(
        "--check", action="store_true", help="lint examples + api-pages freshness"
    )

    p = sub.add_parser("watch", help="hot-reload file sync (U-07)")
    _add_json(p)
    p.add_argument("--src", default=None)
    p.add_argument("--dest", default=None)
    p.add_argument("--poll", type=float, default=0.5)
    p.add_argument("--once", action="store_true")
    p.add_argument(
        "--run",
        default=None,
        help="rerun this shell-split command on every change (SAM-221)",
    )
    p.add_argument(
        "--cycle-out",
        default=None,
        help="append one {seconds} JSON line per synced change",
    )

    p = sub.add_parser(
        "patch-day",
        help="patch resilience: IR diff, disabled verbs, codemod hints (V-05)",
    )
    _add_json(p)
    p.add_argument("old", nargs="?", default=None)
    p.add_argument("new", nargs="?", default=None)
    p.add_argument(
        "--check", action="store_true", help="hermetic gate: generated header fresh?"
    )
    p.add_argument("--report-out", default=None)
    p.add_argument("--verbs-out", default=None)
    p.add_argument("--disable-header-out", default=None)
    return ap


def main(argv: list[str] | None = None) -> int:
    ap = build_parser()
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if args.cmd == "new":
        return cmd_new(args)
    if args.cmd == "build":
        return cmd_build(args)
    if args.cmd == "test":
        return cmd_test(args)
    if args.cmd == "migrate":
        return cmd_migrate(args)
    if args.cmd == "pack":
        return cmd_pack(args)
    if args.cmd == "keygen":
        return cmd_keygen(args)
    if args.cmd == "publish":
        return cmd_publish(args)
    if args.cmd == "install":
        return cmd_install(args)
    if args.cmd == "update":
        return cmd_update(args)
    if args.cmd == "rollback":
        return cmd_rollback(args)
    if args.cmd == "explain":
        if not args.code and not args.all:
            if args.json:
                _emit(
                    {
                        "ok": False,
                        "code": "F3N_USAGE",
                        "error": "explain needs a code or --all",
                    },
                    True,
                )
            else:
                print("usage: f3n explain <КОД> | --all", file=sys.stderr)
            return 2
        return cmd_explain(args)
    if args.cmd == "doctor":
        return cmd_doctor(args)
    if args.cmd == "ps":
        return cmd_ps(args)
    if args.cmd == "docs":
        return cmd_docs(args)
    if args.cmd == "watch":
        return cmd_watch(args)
    if args.cmd == "patch-day":
        return cmd_patch_day(args)
    ap.print_usage(sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main())
