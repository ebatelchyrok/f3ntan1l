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
import difflib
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
    "plugin", "free", "coroutine", "systems", "reactive", "brain",
    "data", "features", "extension", "service", "middleware",
)
# Y-03 стили записи: каждый — полноценная форма выражения поведения.
STYLES = (
    "think", "script", "on", "rx", "systems", "chart", "tree",
    "utility", "rules", "intent", "elm", "actor", "dataflow",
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
    (re.compile(r"\bstd\s*::\s*(vector|string|deque|list|forward_list|map|set|multimap|"
                r"multiset|unordered_map|unordered_set|unordered_multimap|"
                r"unordered_multiset|stack|queue|priority_queue|function)\b"),
     "std-контейнеры запрещены, используйте fn:: (AGENTS.md §3)"),
]
_STR_CALL = (
    re.compile(r'\b(GetItem|GetAbility|GetModifier|Special)\s*\(\s*"'),
    "строковые доменные вызовы запрещены, используйте FNV-1a enum-id (AGENTS.md §2)",
)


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
        data = json.loads((REPO / "docs" / "api" / "editions.json").read_text(
            encoding="utf-8"))
        if isinstance(data, dict) and isinstance(
                data.get("current_edition"), int):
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


def _render_plugin(name: str, form: str, style: str, caps: list[str],
                   edition: int | None = None) -> str:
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
        return _fail("F3N_USAGE", f"bad plugin name {name!r} (want [a-z][a-z0-9_]*, ≤31)",
                     args.json, "f3n new my_plugin --form plugin --style think")
    if args.form not in FORMS:
        return _fail("F3N_USAGE", f"unknown form {args.form!r}",
                     args.json, f"forms: {','.join(FORMS)}")
    if args.style not in STYLES:
        return _fail("F3N_USAGE", f"unknown style {args.style!r}",
                     args.json, f"styles: {','.join(STYLES)}")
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
        return _fail("F3N_USAGE", f"empty capability list {args.caps!r} "
                     "(want comma-separated kCap*, default kCapOrders)",
                     args.json, f"caps: {','.join(f3p.CAP_NAMES)}")
    for c in caps_req:
        if c not in f3p.CAP_NAMES:
            return _fail("F3N_USAGE", f"unknown capability {c!r}",
                         args.json, f"caps: {','.join(f3p.CAP_NAMES)}")
    caps_req = sorted(caps_req)
    out = Path(args.dir or name)
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        return _fail("F3N_EXISTS", f"{out} already exists and is not empty",
                     args.json, f"remove it or pass --dir <empty-dir>")
    out.mkdir(parents=True, exist_ok=True)
    ed = _current_edition()
    (out / "plugin.cpp").write_text(
        _render_plugin(name, args.form, args.style, caps_req, ed),
        encoding="utf-8")
    (out / ".f3n.manifest").write_text(json.dumps({
        "format_version": 1, "name": name, "version": "0.1.0",
        "caps_required": sorted(caps_req), "caps_optional": [],
        "deps": [], "form": args.form, "style": args.style,
        "edition": ed,
    }, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    (out / "settings_schema.json").write_text(json.dumps({
        "enabled": {"type": "toggle", "default": True},
        "search_radius": {"type": "slider", "unit": "Distance",
                          "default": 900, "min": 300, "max": 1500},
    }, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    (out / "scene.json").write_text(json.dumps({
        "scene": "lion_vs_axe_mid", "ticks": 3,
        "expect": "one AttackTarget at nearest enemy hero",
    }, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    meta = out / "meta"
    meta.mkdir(exist_ok=True)
    (meta / "tool.txt").write_text(f"created by f3n new ({args.form}/{args.style})\n",
                                    encoding="utf-8")
    if not args.json:
        print(f"f3n new: {out}/ (plugin.cpp, .f3n.manifest, "
              f"settings_schema.json, scene.json, meta/)")
        print(f"next: f3n build --dir {out} && f3n test --dir {out} "
              f"&& f3n pack {out} {name}.f3p")
    else:
        _emit({"ok": True, "dir": str(out), "form": args.form,
               "style": args.style, "caps": sorted(caps_req)}, True)
    return 0


def _preflight(src: Path) -> list[str]:
    """Static source checks; returns finding texts (empty = clean)."""
    findings: list[str] = []
    try:
        text = src.read_text(encoding="utf-8")
    except OSError as e:
        return [f"cannot read {src}: {e}"]
    stripped = _strip_code(text)
    for rx, msg in _PREFLIGHT:
        for n, line in enumerate(stripped.splitlines(), 1):
            if rx.search(line):
                findings.append(f"{src.name}:{n}: {msg}")
    rx, msg = _STR_CALL
    for n, line in enumerate(_strip_code(text, keep_strings=True).splitlines(), 1):
        if rx.search(line):
            findings.append(f"{src.name}:{n}: {msg}")
    return findings


# Капы враждебного объекта из host/src/coff_loader.cpp (single source —
# точные числа там; здесь только зеркало для раннего отказа до загрузки).
_MAX_OBJ_SECTIONS = 4096
_MAX_OBJ_SYMBOLS = 131072
_MAX_OBJ_FILE_BYTES = 32 * 1024 * 1024
_MAX_IMAGE_BYTES = 64 * 1024 * 1024

# Белый список внешних символов CoffLoader::LookupSafeCoffExternal
# (+ __ImageBase); зеркало host/src/coff_loader.cpp, таблица COFF_EXT.
_SAFE_EXTERNAL = frozenset({
    "??2@YAPEAX_K@Z", "??2@YAPEAX_KW4align_val_t@std@@@Z",
    "??3@YAXPEAX@Z", "??3@YAXPEAXW4align_val_t@std@@@Z",
    "??3@YAXPEAX_K@Z", "??_U@YAPEAX_K@Z", "??_V@YAXPEAX@Z",
    "??_V@YAXPEAX_K@Z", "?_Xlength_error@std@@YAXPEBD@Z",
    "?_Xout_of_range@std@@YAXPEBD@Z", "__chkstk", "__std_min_1u",
    "__std_min_element_1", "__std_terminate", "__stdio_common_vsprintf",
    "_fltused", "_hypotf", "_invalid_parameter_noinfo_noreturn",
    "_invoke_watson", "_vsnprintf", "acosf", "asinf", "atan2f", "atanf",
    "atexit", "calloc", "ceilf", "cosf", "fabsf", "floorf", "fmodf", "free",
    "hypotf", "malloc", "memcmp", "memcpy", "memmove", "memset", "realloc",
    "roundf", "sinf", "snprintf", "sqrtf", "strcmp", "strlen", "strncmp",
    "strnlen", "tanf", "vsnprintf", "__ImageBase",
})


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
        return (88354, 294371, 1483836)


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
        return data[strtab + stro:end].decode("ascii", "replace")
    return raw8.split(b"\0")[0].decode("ascii", "replace")


def _check_image(path: Path, req: list | None = None,
                 opt: list | None = None) -> list[tuple[str, str]]:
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
        return [("E1012", f"объект {len(data)} байт > лимита загрузчика "
                          f"({_MAX_OBJ_FILE_BYTES})")]
    try:
        machine, nsec, _, symptr, nsyms, _, _ = struct.unpack_from("<HHIIIHH", data, 0)
    except struct.error:
        return [("E1001", "объект усечён (не читается COFF-заголовок)")]
    if machine != 0x8664:
        return [("E1002", f"не AMD64 COFF (machine={machine:#x}; "
                          f"загрузчик требует AMD64)")]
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
        if not (chars & (0x800 | 0x2000000)) and \
                chars & 0x80000000 and chars & 0x20000000:
            findings.append(("E1003", f"секция {sname!r} просит W+X"))
        if sname == b".tls" or sname.startswith(b".tls$") or \
                sname in (b"$TSS", b".tdata", b".tbss"):
            findings.append(("E1004", "TLS-секция запрещена"))
        if sname.startswith(b".CRT$XCU"):
            # Загрузчик терпит нулевой payload (мёртвый слот без CRT-инита)
            # и режет только ненулевой.
            nonzero = False
            if raw_ptr != 0 and raw_ptr + raw_size <= len(data) and \
                    not (chars & 0x80):
                seg = data[raw_ptr:raw_ptr + raw_size]
                nonzero = any(c != 0 for c in seg)
            if nonzero:
                findings.append(("E1005", "ненулевой .CRT$XCU "
                                          "(глобальные конструкторы)"))
    if raw_total > _MAX_IMAGE_BYTES:
        findings.append(("E1013", f"образ {raw_total} байт > hostile-cap {_MAX_IMAGE_BYTES}"))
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
        raw8 = data[base:base + 8]
        try:
            _value, secnum, _typ, cls, aux = struct.unpack_from("<IHHBB", data, base + 8)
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
        findings.append(("E1007", f"импорт {sname!r} вне белого списка "
                                  f"LookupSafeCoffExternal (подробнее: f3n explain E1007)"))
    if not entry_found:
        findings.append(("E1010", "нет точки входа DotaPluginEntry "
                                  "(подробнее: f3n explain E1010)"))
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
        _emit({"ok": False, "image": [{"code": c, "error": t}
                                      for c, t in findings]}, True)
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
        cmd = [cxx, "/nologo", "/std:c++20", "/Zs",
               "/DDOTA_BUILD_COFF", "/DDOTA_BACKEND_BRIDGE",
               f"/I{inc}", str(src)]
    else:
        cxx = os.environ.get("CXX") or shutil.which("c++") or \
            shutil.which("g++") or shutil.which("clang++")
        if not cxx:
            return None, "no C++ compiler on PATH"
        cmd = [cxx, "-fsyntax-only", "-std=c++20", "-DDOTA_BUILD_COFF",
               "-DDOTA_BACKEND_BRIDGE", f"-I{inc}", str(src)]
    try:
        proc = subprocess.run(cmd, cwd=REPO, capture_output=True, text=True,
                              timeout=300)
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
            man_ed is not None and (not isinstance(man_ed, int)
                                    or man_ed < 1)):
        return False, (f"bad 'edition' {man_ed!r} in .f3n.manifest "
                       f"(want integer >= 1)")
    m = _EDITION_EXPORT_RE.search(_strip_code(src_text))
    code_ed = int(m.group(0)[len(m.group(1)):]) if m is not None else None
    if man_ed is None and code_ed is None:
        return True, "no edition anywhere (legacy)"
    if man_ed is None or code_ed is None:
        return True, ("edition one-sided (legacy transitional; "
                      "host gates at load)")
    if man_ed != code_ed:
        return False, (f"manifest edition {man_ed} != code "
                       f"DotaPluginEdition {code_ed} "
                       f"(run f3n migrate --dir <dir>)")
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
            return _fail("F3N_USAGE", f"no plugins/{args.plugin}.cpp in this repo",
                         args.json, "f3n build --plugin <имя из plugins/> или --dir <каталог>")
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
            return _fail("F3N_TOOLCHAIN",
                         "buck2 not found: DLL+COFF сборка доступна в Windows-окружении",
                         args.json, "установите buck2 или соберите в CI (just build-plugins)")
        cmd = [buck, "build", "-j", "8",
               f"//plugins:{args.plugin}_dll", f"//plugins:{args.plugin}_obj",
               "--show-output"]
        if not args.json:
            print(f"f3n build: {' '.join(cmd)}")
        try:
            proc = subprocess.run(cmd, cwd=REPO, capture_output=True, text=True, timeout=600)
        except (OSError, subprocess.TimeoutExpired) as e:
            return _fail("F3N_TOOLCHAIN", f"buck2 failed to run: {e}", args.json, "")
        if proc.returncode != 0:
            return _fail("F3N_BUILD", (proc.stderr or proc.stdout)[-2000:],
                         args.json, "исправьте ошибки компилятора выше")
        # U-02: образ проверяется после сборки — аудит реального артефакта.
        # Fail closed: buck2 ok без .obj в --show-output означает, что
        # проверить нечего, а не что проверять не нужно.
        tokens = proc.stdout.strip().split()
        obj = _audit_paths(tokens)
        if obj is None:
            return _fail("F3N_BUILD", "buck2 ok, но .obj не найден в выводе "
                         "--show-output (аудит образа невозможен)",
                         args.json, "проверьте цель //plugins:<имя>_obj в plugins/BUCK")
        try:
            src_text = plug.read_text(encoding="utf-8")
        except OSError:
            src_text = ""
        req, opt = _source_caps(src_text)
        img_findings = _check_image(obj, req, opt)
        if img_findings:
            return _emit_image_findings(img_findings, args.json)
        if not args.json:
            print(f"f3n build: {args.plugin} ok "
                  f"(buck2 + image E1000, тир {_image_tier(obj.stat().st_size)})")
        else:
            _emit({"ok": True, "plugin": args.plugin,
                   "output": proc.stdout.strip()[-500:],
                   "tier": _image_tier(obj.stat().st_size)}, True)
        return 0
    srcdir = Path(args.dir or ".")
    src = srcdir / "plugin.cpp"
    if not src.is_file():
        return _fail("F3N_USAGE", f"{src} not found (f3n new --dir?)",
                     args.json, f"f3n new demo --dir {srcdir}")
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
        return _fail("F3N_BUILD", f"plugin.cpp не компилируется: {log}",
                     args.json, "исправьте ошибки компилятора выше")
    try:
        man = json.loads((srcdir / ".f3n.manifest").read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        return _fail("F3P_02", f"corrupt package: .f3n.manifest unreadable ({e})",
                     args.json, "f3n new заново или проверьте JSON")
    try:
        src_text = src.read_text(encoding="utf-8")
    except OSError as e:
        return _fail("F3N_USAGE", f"cannot read {src}: {e}",
                     args.json, "")
    link_ok, link_note = _edition_link(man, src_text)
    if not link_ok:
        return _fail("F3P_05", f"invalid manifest: {link_note}",
                     args.json, "run f3n migrate to sync the edition")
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
            encoding="utf-8")
    else:
        (meta / "stub.txt").write_text(
            f"STUB: preflight-only image ({log}; "
            "real DLL+COFF needs buck2/MSVC, see f3n doctor)\n",
            encoding="utf-8")
    tier = _image_tier(obj.stat().st_size) if obj.is_file() else "T0"
    img_findings = _check_image(obj, req, opt)
    if img_findings:
        return _emit_image_findings(img_findings, args.json)
    if not args.json:
        if compiled:
            print(f"f3n build: {obj} ok (syntax compile + preflight clean, "
                  f"image E1000, тир {tier})")
        else:
            print(f"f3n build: {obj} ok (preflight clean, image E1000, тир {tier}; "
                  f"STUB — настоящая сборка: buck2 //plugins, см. f3n doctor)")
    else:
        _emit({"ok": True, "obj": str(obj), "stub": True,
               "compiled": compiled,
               "tier": tier, "caps": sorted(req)}, True)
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
    r"(DOTA_EXPORT_ATTR\s+const\s+uint32_t\s+DotaPluginEdition\s*=\s*)\d+")
_EDITION_INIT_RE = re.compile(r"(\.edition\s*=\s*)\d+")
_EDITION_MATCH_RE = re.compile(r"(ManifestEditionMatch\()\d+")
# Files a plugin migration rewrites (same text-file scope as `f3n test`
# discovers suites in, plus headers; meta/ and locale/ are data, not code).
_MIGRATE_GLOBS = ("*.cpp", "*.hpp")


def _sub_code_only(text: str, rx: re.Pattern, repl: str,
                   span: tuple[int, int] | None = None) -> tuple[str, bool]:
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
    return text[: m.start()] + m.expand(repl) + text[m.end():], True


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
        return _fail("F3N_USAGE", f"{plugin_cpp} not found (f3n new --dir?)",
                     args.json, f"f3n new demo --dir {srcdir}")
    data = _editions()
    if not data:
        return _fail("F3N_USAGE", "codemod registry unreadable "
                     "(docs/api/editions.json)",
                     args.json, "restore docs/api/editions.json from dev")
    current = int(data.get("current_edition", 0))
    target = int(args.edition) if args.edition else current
    if target < 1 or target > current:
        return _fail("F3N_USAGE",
                     f"bad target edition {args.edition!r} "
                     f"(want 1..{current})",
                     args.json, f"omit --edition to migrate to {current}")
    manifest_path = srcdir / ".f3n.manifest"
    man: dict = {}
    if manifest_path.is_file():
        try:
            man = json.loads(manifest_path.read_text(encoding="utf-8"))
        except (ValueError, OSError) as e:
            return _fail("F3P_02",
                         f"corrupt package: .f3n.manifest unreadable ({e})",
                         args.json, "f3n new заново или проверьте JSON")
        if not isinstance(man, dict):
            return _fail("F3P_05", "invalid manifest: top-level JSON "
                         "must be an object", args.json, "")
    try:
        src_text = plugin_cpp.read_text(encoding="utf-8")
    except OSError as e:
        return _fail("F3N_USAGE", f"cannot read {plugin_cpp}: {e}",
                     args.json, "")
    code_ed: int | None = None
    m = _EDITION_EXPORT_RE.search(_strip_code(src_text))
    if m is not None:
        # The match ends with the digits (the group is the kept prefix).
        code_ed = int(m.group(0)[len(m.group(1)):])
    man_raw = man.get("edition")
    man_ed: int | None = None
    if man_raw is not None:
        # A present-but-bad card fails like _edition_link (cmd_build gates
        # the same way): silently defaulting it would loop build<->migrate.
        if (isinstance(man_raw, bool) or not isinstance(man_raw, int)
                or man_raw < 1):
            return _fail("F3P_05",
                         f"invalid manifest: bad 'edition' {man_raw!r} "
                         f"(want integer >= 1)",
                         args.json,
                         "fix .f3n.manifest, then rerun f3n migrate")
        man_ed = man_raw
    if (man_ed is not None and code_ed is not None
            and man_ed != code_ed):
        # Both sides present but disagreeing: the card and the image would
        # ship different editions (same coherence as _edition_link, and what
        # cmd_build gates). Fail closed instead of stamping a lie — the code
        # export is what the host reads, so the card is aligned to it.
        return _fail("F3P_05",
                     f"invalid manifest: manifest edition {man_ed} != code "
                     f"DotaPluginEdition {code_ed} (set both to the code "
                     f"edition {code_ed}, then run f3n migrate --dir "
                     f"{srcdir})",
                     args.json, "docs/migrate.md")
    # No edition anywhere = pre-edition code (edition 1, the wave-3
    # spellings): migrate it, then stamp the target.
    from_ed = man_ed if man_ed is not None else (
        code_ed if code_ed is not None else 1)
    if from_ed < 1 or from_ed > current:
        return _fail("F3N_USAGE",
                     f"plugin edition {from_ed} unknown to this SDK "
                     f"(current {current}; take a newer f3n)",
                     args.json, "docs/migrate.md")
    if from_ed == target:
        if not args.json:
            print(f"f3n migrate: already at edition {target}, nothing to do")
        else:
            _emit({"ok": True, "from": from_ed, "to": target,
                   "dry_run": bool(args.dry_run), "files": [],
                   "rewrites": 0, "manual": [], "blocked": []}, True)
        return 0
    if from_ed > target:
        return _fail("F3N_USAGE",
                     f"downgrade {from_ed} -> {target} unsupported "
                     f"(editions only move forward)",
                     args.json, "drop --edition to migrate forward")
    files = _migrate_files(srcdir)
    if not files:
        return _fail("F3N_USAGE", f"no plugin sources in {srcdir}",
                     args.json, "")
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
        if not isinstance(cfg, dict) or cfg.get("to") != step + 1 or \
                not cfg.get("codemod"):
            return _fail("F3N_USAGE",
                         f"no codemod step {step} -> {step + 1} "
                         f"(add docs/api/editions.json)",
                         args.json, "docs/migrate.md")
        try:
            mod = _step_module(str(cfg["codemod"]))
        except ImportError as e:
            return _fail("F3N_USAGE",
                         f"cannot load codemod {cfg['codemod']!r}: {e}",
                         args.json, "")
        for need in ("process_text", "findings"):
            if not hasattr(mod, need):
                return _fail("F3N_USAGE",
                             f"codemod {cfg['codemod']!r} has no {need}() "
                             f"(want the codemod_sam216 contract)",
                             args.json, "")
        for path in files:
            if path in overlay:
                text = overlay[path]
            else:
                try:
                    text = path.read_text(encoding="utf-8")
                except OSError as e:
                    return _fail("F3N_USAGE", f"cannot read {path}: {e}",
                                 args.json, "")
            is_md = path.suffix == ".md"
            try:
                new_text, n = mod.process_text(text, is_md)
            except (ValueError, re.error) as e:
                return _fail("F3N_BUILD",
                             f"codemod {cfg['codemod']!r} failed "
                             f"on {path}: {e}",
                             args.json, "")
            if n:
                try:
                    rel = path.relative_to(REPO).as_posix()
                except ValueError:
                    rel = path.name
                if not args.json:
                    print(f"{'would rewrite' if args.dry_run else 'rewrote'} "
                          f"{rel}: {n} site(s)")
                    for line in difflib.unified_diff(
                            text.splitlines(), new_text.splitlines(),
                            fromfile=rel, tofile=rel, lineterm=""):
                        print(line)
                touched.append({"file": rel, "sites": n,
                                "step": f"{step}->{step + 1}"})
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
                        return _fail("F3N_BUILD",
                                     f"cannot write {path}: {e}",
                                     args.json, "")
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
            print(f"f3n migrate: step {step} -> {step + 1} "
                  f"({cfg['codemod']}) done")
    # Deleted-but-not-rewritable sites block the edition bump: the auto
    # rewrites above are kept on disk (a rerun skips them), the JSON card
    # and the code export stay on the old edition, and the rerun after
    # hand-fixing (docs/api_migration.md) completes the migration.
    if blocked:
        if not args.json:
            print(f"f3n migrate BLOCKED: edition stays {from_ed}, "
                  f"{rewrites} auto site(s) in {len(touched)} file(s), "
                  f"{len(blocked)} deleted site(s) need hand migration")
            for b in blocked:
                print(f"  blocked: {b}")
            for h in manual:
                print(f"  manual: {h}")
            print(f"next: fix the blocked sites, then rerun f3n migrate "
                  f"--dir {srcdir}")
        else:
            _emit({"ok": False, "code": "F3N_BUILD",
                   "error": f"{len(blocked)} deleted site(s) need hand "
                   f"migration (edition stays {from_ed})",
                   "from": from_ed, "to": target,
                   "dry_run": bool(args.dry_run), "files": touched,
                   "rewrites": rewrites, "manual": manual,
                   "blocked": blocked,
                   "hint": "fix the blocked sites, then rerun f3n migrate"},
                  True)
        return 1
    # Bump the edition: JSON card + code export + manifest init stay in sync
    # (the scaffold static_asserts the pair); dry-run writes nothing. The
    # bump is comment/string-safe and scoped to the manifest initializer,
    # so a comment, a literal, or a foreign struct's `.edition` can never
    # be restamped by accident.
    stripped_src = _strip_code(src_text)
    has_init = _EDITION_INIT_RE.search(stripped_src) is not None or \
        _EDITION_MATCH_RE.search(stripped_src) is not None
    hints: list[str] = []
    man_before: str | None = None
    if not args.dry_run:
        if manifest_path.is_file():
            try:
                man_before = manifest_path.read_text(encoding="utf-8")
            except OSError as e:
                return _fail("F3N_USAGE",
                             f"cannot read {manifest_path}: {e}",
                             args.json, "")
            man["edition"] = target
            try:
                manifest_path.write_text(json.dumps(
                    man, indent=2, sort_keys=True) + "\n", encoding="utf-8")
            except OSError as e:
                return _fail("F3N_BUILD",
                             f"cannot write {manifest_path}: {e}",
                             args.json, "")
        if code_ed is not None:
            if plugin_cpp not in saved:
                # Original disk bytes for the rollback below (the step
                # loop records them on its first write; a file it never
                # touched is still pristine).
                try:
                    saved[plugin_cpp] = plugin_cpp.read_text(
                        encoding="utf-8")
                except OSError as e:
                    return _fail("F3N_USAGE",
                                 f"cannot read {plugin_cpp}: {e}",
                                 args.json, "")
            text = overlay.get(plugin_cpp, saved[plugin_cpp])
            bumped, _ = _sub_code_only(text, _EDITION_EXPORT_RE,
                                       rf"\g<1>{target}")
            span = _manifest_init_span(_strip_code(bumped))
            bumped, _ = _sub_code_only(bumped, _EDITION_INIT_RE,
                                       rf"\g<1>{target}", span)
            bumped, _ = _sub_code_only(bumped, _EDITION_MATCH_RE,
                                       rf"\g<1>{target}")
            try:
                plugin_cpp.write_text(bumped, encoding="utf-8")
            except OSError as e:
                return _fail("F3N_BUILD", f"cannot write {plugin_cpp}: {e}",
                             args.json, "")
            if not has_init:
                hints.append("add `.edition = <N>` to kPluginManifest "
                             "(single-source with DotaPluginEdition)")
        else:
            hints.append(f"add `DOTA_EXPORT_ATTR const uint32_t "
                         f"DotaPluginEdition = {target};` to plugin.cpp "
                         f"(host gates the edition before OnLoad)")
    else:
        if code_ed is None:
            hints.append(f"would need `DOTA_EXPORT_ATTR const uint32_t "
                         f"DotaPluginEdition = {target};` in plugin.cpp")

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
                    print(f"f3n migrate FAIL: migrated {plugin_cpp} does "
                          f"not compile, changes rolled back:\n{log}")
                else:
                    _emit({"ok": False, "code": "F3N_BUILD",
                           "error": f"migrated {plugin_cpp} does not "
                           f"compile (changes rolled back): {log}"}, True)
                return 1
    if not args.json:
        print(f"f3n migrate: edition {from_ed} -> {target} "
              f"({'dry-run' if args.dry_run else 'applied'}), "
              f"{rewrites} site(s) in {len(touched)} file(s)")
        for h in manual:
            print(f"  manual: {h}")
        for h in hints:
            print(f"  hint: {h}")
        if compiled:
            print("f3n migrate: migrated plugin syntax-compiles")
        elif compile_note:
            print(f"f3n migrate: compile skipped ({compile_note}; "
                  f"run f3n build --dir {srcdir})")
        if not args.dry_run:
            print(f"next: f3n build --dir {srcdir} && f3n test --dir "
                  f"{srcdir}")
    else:
        _emit({"ok": True, "from": from_ed, "to": target,
               "dry_run": bool(args.dry_run), "files": touched,
               "rewrites": rewrites, "manual": manual, "blocked": [],
               "hints": hints, "compiled": compiled}, True)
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
        return _fail("F3N_USAGE", f"{src}/plugin.obj not found",
                     args.json, f"сначала f3n build --dir {src}")
    try:
        sign_with = _load_private_keys(args.sign_key)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "сгенерируйте ключ: f3n keygen --key-id ID --out key.json")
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
        return _fail(e.code, e.text, args.json,
                     "исправьте пакет и повторите; права/манифест образа: f3n explain E1019")
    try:
        report = f3p.verify(out)
    except f3p.F3PError as e:
        return _fail(e.code, f"packed but verify failed: {e.text}", args.json, "")
    trust = report.get("trust", "unsigned") if isinstance(report, dict) else "unsigned"
    by = ", ".join((report.get("verified_signatures", []) or []) if isinstance(report, dict) else [])
    if not by and sign_with:
        by = ", ".join(k for k, _ in sign_with)
    if not args.json:
        if by:
            print(f"f3n pack: {out} ok (подписан: {by}; без ключницы trust: {trust})")
        else:
            print(f"f3n pack: {out} ok (без подписи — только локальная установка с предупреждением)")
    else:
        _emit({"ok": True, "package": str(out), "trust": trust,
               "signed_by": by,
               "report": report if isinstance(report, dict) else {}}, True)
    return 0


def _default_store() -> Path:
    return Path.home() / ".f3n" / "plugins"


def cmd_keygen(args: argparse.Namespace) -> int:
    try:
        kid = f3n_keys.check_key_id(args.key_id)
    except ValueError as e:
        return _fail("F3N_USAGE", str(e), args.json, "f3n keygen --key-id author-key --out key.json")
    out = Path(args.out)
    if out.exists():
        return _fail("F3N_EXISTS", f"{out} already exists", args.json, "удалите файл или укажите другой --out")
    key = f3n_keys.keygen(kid)
    f3n_keys.write_private(out, key)
    if not args.json:
        print(f"f3n keygen: {kid} -> {out} (приватный ключ никому не показывайте)")
    else:
        _emit({"ok": True, "key_id": kid, "out": str(out), "public": key["public"]}, True)
    return 0


def cmd_publish(args: argparse.Namespace) -> int:
    try:
        ring, revoked = _load_keyring(args.keyring)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    try:
        entry = f3n_catalog.make_entry(
            args.pkg, ring, revoked, summary=args.summary or "",
            author=args.author or "", location=args.location,
            compat={"game": args.game or "", "sdk": args.sdk or ""})
        f3n_catalog.publish_entry(args.index, entry)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "подпишите пакет: f3n pack --sign-key key.json")
    if not args.json:
        print(f"f3n publish: {entry['name']} {entry['version']} -> {args.index} (ключ {entry['key_id']})")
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
                args.index, args.name, store, args.version,
                ring or None, tuple(revoked))
        elif args.pkg:
            rep = f3n_catalog.install_local(
                args.pkg, store, trusted_keys=ring,
                local_keys=tuple(ring), revoked=tuple(revoked),
                allow_unsigned=args.allow_unsigned)
        else:
            return _fail("F3N_USAGE", "install needs PKG or --name",
                         args.json, "f3n install pkg.f3p | f3n install --name demo --index catalog.json")
    except f3p.F3PError as e:
        hint = ("проверьте подпись/хеш; локальный без подписи — "
                "только с --allow-unsigned") if e.code == "F3P_03" else ""
        return _fail(e.code, e.text, args.json, hint)
    card = rep.get("rights_card", "")
    if not args.json:
        print(card)
        print(f"f3n install: {rep['name']} {rep['version']} -> {store} (доверие: {rep['trust']})")
    else:
        _emit({"ok": True, "name": rep["name"], "version": rep["version"],
               "trust": rep["trust"], "rights_card": card}, True)
    return 0


def cmd_update(args: argparse.Namespace) -> int:
    store = Path(args.store) if args.store else _default_store()
    try:
        ring, revoked = _load_keyring(args.keyring)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    try:
        rep = f3n_catalog.update_plugin(args.index, args.name, store,
                                        ring or None, tuple(revoked))
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    card = rep.get("rights_card", "")
    if not args.json:
        print(card)
        print(f"f3n update: {rep['name']} {rep.get('updated_from')} -> {rep['version']} (доверие: {rep['trust']})")
    else:
        _emit({"ok": True, "name": rep["name"], "version": rep["version"],
               "updated_from": rep.get("updated_from"), "trust": rep["trust"],
               "rights_card": card}, True)
    return 0


def cmd_rollback(args: argparse.Namespace) -> int:
    store = Path(args.store) if args.store else _default_store()
    try:
        rep = f3n_catalog.rollback_plugin(store, args.name)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json, "")
    if not args.json:
        print(f"f3n rollback: {rep['name']} -> {rep['current']} (было {rep['previous']})")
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
_CXX_FLOOR_HINT = ("обновите компилятор (нужен C++20: "
                   "MSVC 19.28+, GCC 10+, Clang 12+)")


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
        m = re.search(r"(\d+)\.(\d+)(?:\.\d+)?\s*$", detail.splitlines()[0] if detail else "")
        if m:
            ver, floor = (int(m.group(1)), int(m.group(2))), _CXX_FLOORS["gcc"]
    if ver is None or floor is None:
        return None
    return ver >= floor


def _doctor_checks() -> list[dict]:
    checks: list[dict] = []
    checks.append({
        "name": "python", "ok": sys.version_info >= (3, 10),
        "detail": f"python {sys.version.split()[0]}",
        "fix": "" if sys.version_info >= (3, 10) else "обновите python до 3.10+",
    })
    buck = shutil.which("buck2")
    # buck2 нужен только для build --plugin (DLL+COFF); new/build --dir,
    # test и pack работают без него — вне Windows его отсутствие лишь
    # предупреждение, а не провал (иначе doctor красный на машине, где
    # весь scaffold-конвейер зелёный).
    checks.append({
        "name": "buck2", "ok": buck is not None,
        "optional": os.name != "nt",
        "detail": buck or ("not in PATH (нужен только для build --plugin)"
                           if os.name != "nt" else "not in PATH"),
        "fix": "" if buck else "установите buck2 или добавьте в PATH (Windows: tools/buck2.exe, $env:BUCK2)",
    })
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
                proc = subprocess.run([host_cxx, "--version"], capture_output=True,
                                      text=True, timeout=30)
                cxx_ver = (proc.stdout or "").splitlines()[0].strip() if proc.stdout else ""
            except (OSError, subprocess.TimeoutExpired, IndexError):
                cxx_ver = ""
    floor_ok = _cxx_floor_status(cxx_ver)
    if cl is not None:
        detail = cl + (f" ({cxx_ver})" if cxx_ver else "")
        if floor_ok is False:
            detail += " (ниже минимума C++20)"
        checks.append({
            "name": "msvc", "ok": floor_ok is not False, "detail": detail,
            "fix": _CXX_FLOOR_HINT if floor_ok is False else "",
        })
    elif os.name != "nt":
        detail = ("not needed on non-Windows (сборка COFF — в CI/Windows)"
                  + (f"; host syntax check: {cxx_ver}" if cxx_ver else ""))
        if floor_ok is False:
            detail += " (ниже минимума C++20 для syntax check)"
        checks.append({
            "name": "msvc", "ok": floor_ok is not False, "detail": detail,
            "fix": _CXX_FLOOR_HINT if floor_ok is False else "",
        })
    else:
        checks.append({
            "name": "msvc", "ok": False, "detail": "нет cl.exe/clang-cl",
            "fix": "запустите из Developer PowerShell (vcvars64) или choco install llvm",
        })
    try:
        with tempfile.NamedTemporaryFile(prefix="f3n-doc-", delete=True) as tmp:
            tmp.write(b"w")
        writable_ok, writable_detail = True, "временный файл создаётся"
    except OSError as e:
        writable_ok, writable_detail = False, f"нет доступа на запись: {e}"
    checks.append({"name": "writable", "ok": writable_ok, "detail": writable_detail,
                   "fix": "" if writable_ok else "проверьте права на каталог/диск"})
    reg = REPO / "docs" / "errors" / "registry.json"
    try:
        codes = json.loads(reg.read_text(encoding="utf-8")).get("codes", [])
        ok = bool(codes)
        detail = f"{len(codes)} кодов в docs/errors/registry.json"
    except (OSError, ValueError) as e:
        ok, detail = False, f"registry unreadable: {e}"
    checks.append({"name": "error-registry", "ok": ok, "detail": detail,
                   "fix": "" if ok else "git checkout docs/errors/registry.json с origin/dev"})
    bridge = REPO / "sdk" / "include" / "dota" / "detail" / "abi_autogen.hpp"
    ver = ""
    try:
        m = re.search(r"kCurrentApiVersion\s*=\s*([^;]+);", bridge.read_text(encoding="utf-8"))
        ver = m.group(1).strip() if m else ""
    except OSError:
        pass
    checks.append({"name": "sdk-version", "ok": bool(ver), "detail": ver or "abi_autogen.hpp unreadable",
                   "fix": "" if ver else "git checkout sdk/include/dota/detail/abi_autogen.hpp с origin/dev"})
    game = os.environ.get("FENTANYL_DOTA_DIR", "")
    if not game:
        cands = [Path.home() / ".steam" / "steam" / "steamapps" / "common" / "dota 2 beta",
                 Path("C:/Program Files (x86)/Steam/steamapps/common/dota 2 beta")]
        game = next((str(p) for p in cands if p.is_dir()), "")
    checks.append({"name": "game-path", "ok": bool(game), "optional": True,
                   "detail": game or "FENTANYL_DOTA_DIR не задан, каталог Steam не найден",
                   "fix": "" if game else "set FENTANYL_DOTA_DIR=<путь к 'dota 2 beta'> (путь игры нужен только для запуска, не для сборки)"})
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
        return [{"name": "sig-keyring", "ok": False, "detail": str(e),
                 "fix": "проверьте --keyring файл (f3n keygen --key-id ID --out key.json)"}]
    out: list[dict] = []

    def _push(name: str, r: dict, sign_hint: str) -> None:
        if r["ok"] and not r.get("warning"):
            out.append({"name": name, "ok": True, "detail": r["detail"], "fix": ""})
        elif r["ok"]:
            out.append({"name": name, "ok": False, "optional": True,
                        "detail": r["detail"], "fix": sign_hint})
        else:
            out.append({"name": name, "ok": False,
                        "detail": r["detail"],
                        "fix": "переустановите пакет из доверенного источника"})

    for pkg in pkgs:
        _push(f"sig:{pkg}",
              f3n_catalog.check_package_file(pkg, ring, revoked),
              "подпишите пакет: f3n pack --sign-key key.json")
    if store:
        for r in f3n_catalog.check_store(store, ring, revoked):
            _push(f"store:{r.get('plugin', '?')}", r,
                  "подпишите пакет: f3n pack --sign-key key.json")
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
        text = Path(args.input).read_text(encoding="utf-8") if args.input else sys.stdin.read()
        plugins = f3n_ps.parse(text)
    except (OSError, ValueError) as e:
        return _fail("F3N_PS", f"bad ps snapshot: {e}", args.json,
                     "дайте JSON хоста (FentanylPluginsPsJson) файлом --input или stdin")
    if args.json:
        _emit({"ok": True, "plugins": plugins}, True)
    else:
        sys.stdout.write(f3n_ps.render(plugins))
    return 0


def cmd_explain(args: argparse.Namespace) -> int:
    if args.all:
        reg = REPO / "docs" / "errors" / "registry.json"
        try:
            codes = [c["code"] for c in json.loads(reg.read_text(encoding="utf-8"))["codes"]]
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
        return _fail("F3N_EXPLAIN", str(e), args.json,
                     "код вида E1203; все коды: f3n explain --all")
    except FileNotFoundError as e:
        return _fail("F3N_EXPLAIN", f"registry/page missing: {e.filename}", args.json, "")
    if args.json:
        _emit({"ok": True, "code": args.code.strip().upper(), "page": page}, True)
    else:
        sys.stdout.write(page)
    return 0


def cmd_watch(args: argparse.Namespace) -> int:
    if not args.src or not args.dest:
        if args.json:
            _emit({"ok": False, "code": "F3N_USAGE",
                   "error": "watch needs --src and --dest"}, True)
        else:
            print("usage: f3n watch --src <fresh .obj> --dest <watch path> [--once]",
                  file=sys.stderr)
        return 2
    cycle = Path(args.cycle_out) if args.cycle_out else None
    if not args.json:
        return f3n_watch.watch(Path(args.src), Path(args.dest), args.poll,
                               args.once, args.run, cycle)
    # --json: one JSON object per sync event (CI-readable hot-reload log).
    # Тот же цикл, что f3n_watch.watch: edit-cycle считается от предыдущего
    # сканирования (ожидание поллинга + sync + rerun) и пишется всегда,
    # а не только при --run.
    import time as _time
    src, dest = Path(args.src), Path(args.dest)
    if args.poll <= 0:
        _emit({"ok": False, "code": "F3N_USAGE",
               "error": "--poll must be positive"}, True)
        return 1
    known: str | None = None
    rerun_code = 0
    prev_scan: float | None = None
    try:
        while True:
            scan_start = _time.perf_counter()
            known, changed, note = f3n_watch.sync_once(src, dest, known)
            if note != "unchanged":
                _emit({"ok": True, "synced": changed, "src": str(src),
                       "dest": str(dest), "note": note}, True)
            if changed and args.run:
                rerun_code, _ = f3n_watch.run_rerun(args.run)
                if rerun_code != 0:
                    _emit({"ok": False, "code": "F3N_BUILD",
                           "error": f"rerun exited {rerun_code}, keeping watch"},
                          True)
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
            return _fail("F3N_USAGE", "patch-day needs <old> <new> or --check",
                         args.json,
                         "f3n patch-day old-ir.json new-ir.json [--report-out F]")
        argv += [args.old, args.new]
        if args.report_out:
            argv += ["--report-out", args.report_out]
        if args.verbs_out:
            argv += ["--verbs-out", args.verbs_out]
        if args.disable_header_out:
            argv += ["--disable-header-out", args.disable_header_out]
    if args.json:
        argv.append("--json")
    if args.check and (args.report_out or args.verbs_out or
                       args.disable_header_out):
        return _fail("F3N_USAGE", "--check takes no output files", args.json,
                     "drop --report-out/--verbs-out/--disable-header-out")
    try:
        return patch_day.main(argv)
    except SystemExit as e:
        return int(e.code) if isinstance(e.code, int) else 2


def _ns(**kw) -> argparse.Namespace:
    base = {"json": False, "form": "plugin", "style": "think", "caps": None,
            "dir": None, "plugin": None, "stub_ok": False, "src": None,
            "out": None, "input": None, "code": None, "all": False,
            "dest": None, "poll": 0.5, "once": False, "run": None,
            "cycle_out": None, "sign_key": None, "key_id": None,
            "keyring": None, "summary": "", "author": "", "location": None,
            "index": None, "game": "", "sdk": "", "pkg": None, "name": None,
            "version": None, "store": None, "allow_unsigned": False,
            "edition": None, "dry_run": False, "old": None, "new": None,
            "check": False, "report_out": None, "verbs_out": None,
            "disable_header_out": None}
    base.update(kw)
    return argparse.Namespace(**base)


def self_test() -> int:
    failures = 0

    def check(name: str, cond: bool, extra: str = "") -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + name + (f" ({extra})" if extra and not cond else ""))
        if not cond:
            failures += 1

    # new: bad names/forms/styles fail closed, good scaffold has all files.
    with tempfile.TemporaryDirectory() as td:
        d = str(Path(td) / "demo")
        check("new-ok", cmd_new(_ns(name="demo_x", dir=d)) == 0)
        check("new-files", all((Path(d) / f).exists() for f in
                               ("plugin.cpp", ".f3n.manifest", "settings_schema.json",
                                "scene.json", "meta/tool.txt")))
        check("new-bad-name", cmd_new(_ns(name="Bad Name!", dir=d + "2")) != 0)
        check("new-bad-form", cmd_new(_ns(name="demo_x", dir=d + "3", form="nope")) != 0)
        check("new-bad-style", cmd_new(_ns(name="demo_x", dir=d + "4", style="nope")) != 0)
        check("new-bad-cap", cmd_new(_ns(name="demo_x", dir=d + "5", caps="kCapNope")) != 0)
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
                encoding="utf-8")
            _m = re.search(r"struct Suite \{(.*?)\n\};", _suite_src, re.S)
            suite_fields = len([ln for ln in _m.group(1).splitlines()
                                if ln.strip().endswith(";")]) if _m else 2
        except OSError:
            suite_fields = 2
        ok = True
        worst: list[str] = []
        for form in FORMS:
            for style in STYLES:
                dd = str(Path(td) / f"t_{form}_{style}")
                if cmd_new(_ns(name="t", dir=dd, form=form, style=style,
                               caps="kCapOrders,kCapDraw")) != 0:
                    ok = False
                    worst.append(f"{form}/{style}: new failed")
                    continue
                src = (Path(dd) / "plugin.cpp").read_text(encoding="utf-8")
                if _preflight(Path(dd) / "plugin.cpp"):
                    ok = False
                    worst.append(f"{form}/{style}: preflight hit own template")
                if _mg is not None and _mg.scan(
                        f"f3n-template/{form}-{style}.cpp", src, set()):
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
                    worst.append(f"{form}/{style}: phantom SDK type (not in sdk/include)")
        check("new-all-forms-styles", ok, "; ".join(worst[:3]))
        if _mg is not None:
            sys.path.remove(str(REPO / "tools" / "check"))
        # data form embeds its rules (kFormRules): no sidecar file that
        # pack would reject and no silent divergence from the template.
        check("new-data-rules",
              "kFormRules" in (Path(td) / "t_data_think" / "plugin.cpp").read_text(
                  encoding="utf-8") and
              not (Path(td) / "t_data_think" / "rules.json").exists())
        check("new-free-fns",
              "FreeInit" in (Path(td) / "t_free_think" / "plugin.cpp").read_text(
                  encoding="utf-8"))
        # --caps dedupes: repeats pass new/build/pack (F3P_05 otherwise).
        dup = str(Path(td) / "dupcaps")
        check("new-dup-caps", cmd_new(_ns(name="dup", dir=dup,
                                          caps="kCapOrders,kCapOrders")) == 0)
        man_dup = json.loads((Path(dup) / ".f3n.manifest").read_text(encoding="utf-8"))
        check("new-dup-caps-once", man_dup.get("caps_required") == ["kCapOrders"])
        check("build-dup-caps", cmd_build(_ns(dir=dup)) == 0)
        check("pack-dup-caps",
              cmd_pack(_ns(src=dup, out=str(Path(td) / "dup.f3p"))) == 0)
        # --dir over an existing file fails closed (no traceback).
        fpath = Path(td) / "afile"
        fpath.write_text("x", encoding="utf-8")
        check("new-over-file", cmd_new(_ns(name="t", dir=str(fpath))) == 1)
        # Empty rights list is a usage error, never a compilable template.
        check("new-empty-caps",
              cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps"), caps=",")) == 2)
        check("new-empty-caps-blanks",
              cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps2"), caps=" , ,")) == 2)
        # An explicitly passed --caps "" must not silently become the
        # default: it is the same usage error as ",".
        check("new-empty-caps-str",
              cmd_new(_ns(name="t", dir=str(Path(td) / "emptycaps3"), caps="")) == 2)
        check("caps-expr-empty", _caps_expr([]) == "0")
        # Declared caps parse out of the scaffold for the --plugin E1019 link.
        req, opt = _source_caps(_render_plugin("t", "plugin", "think",
                                              ["kCapOrders", "kCapDraw"]))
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
        check("editions-current",
              edata.get("current_edition") == 2 and
              edata.get("steps", {}).get("1", {}).get("to") == 2)
        step_path = REPO / str(edata.get("steps", {}).get("1", {}).get(
            "codemod", ""))
        check("editions-codemod-exists", step_path.is_file())
        # editions.json current pins fn::kCurrentEdition (the JSON is the
        # runner-side source, the header the host-side truth).
        try:
            mhead = re.search(
                r"kCurrentEdition\s*=\s*(\d+)",
                (REPO / "sdk" / "include" / "fn" / "manifest.hpp").read_text(
                    encoding="utf-8"))
            head_ed = int(mhead.group(1)) if mhead else -1
        except OSError:
            head_ed = -1
        check("editions-header-sync",
              head_ed == edata.get("current_edition"),
              f"json={edata.get('current_edition')} header={head_ed}")
        # Scaffold stamps the current edition in code + JSON card, linked.
        ed = _current_edition()
        demo_src = (Path(d) / "plugin.cpp").read_text(encoding="utf-8")
        check("new-edition-stamped",
              f"DotaPluginEdition = {ed}" in demo_src and
              f".edition = {ed}" in demo_src and
              "ManifestEditionMatch" in demo_src)
        check("new-edition-manifest",
              json.loads((Path(d) / ".f3n.manifest").read_text(
                  encoding="utf-8")).get("edition") == ed)
        check("edition-link-ok", _edition_link(
            {"edition": ed}, "DOTA_EXPORT_ATTR const uint32_t "
            f"DotaPluginEdition = {ed};")[0])
        check("edition-link-mismatch", not _edition_link(
            {"edition": ed}, "DOTA_EXPORT_ATTR const uint32_t "
            "DotaPluginEdition = 1;")[0])
        check("edition-link-legacy", _edition_link({}, "int f();\n")[0])
        check("edition-link-bad", not _edition_link(
            {"edition": "2"}, "")[0] and not _edition_link(
            {"edition": True}, "")[0] and not _edition_link(
            {"edition": 0}, "")[0])
        # Golden fixture: old plugin -> expected diff, result builds.
        gold = REPO / "tests" / "f3n_migrate_golden"
        gdir = Path(td) / "migrate_probe"
        gdir.mkdir()
        (gdir / "plugin.cpp").write_text(
            (gold / "plugin_before.cpp").read_text(encoding="utf-8"),
            encoding="utf-8")
        (gdir / ".f3n.manifest").write_text(
            (gold / "manifest_before.json").read_text(encoding="utf-8"),
            encoding="utf-8")
        check("migrate-dry-run",
              cmd_migrate(_ns(dir=str(gdir), dry_run=True)) == 0)
        check("migrate-dry-run-clean",
              (gdir / "plugin.cpp").read_text(encoding="utf-8") ==
              (gold / "plugin_before.cpp").read_text(encoding="utf-8") and
              (gdir / ".f3n.manifest").read_text(encoding="utf-8") ==
              (gold / "manifest_before.json").read_text(encoding="utf-8"))
        check("migrate-apply",
              cmd_migrate(_ns(dir=str(gdir))) == 0)
        check("migrate-diff",
              (gdir / "plugin.cpp").read_text(encoding="utf-8") ==
              (gold / "plugin_after.cpp").read_text(encoding="utf-8"))
        check("migrate-manifest",
              (gdir / ".f3n.manifest").read_text(encoding="utf-8") ==
              (gold / "manifest_after.json").read_text(encoding="utf-8"))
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
        check("migrate-compiles", okc is not False,
              "" if okc is not False else logc[-500:])
        # Second run is a no-op; downgrade and unknown targets fail closed.
        check("migrate-idempotent",
              cmd_migrate(_ns(dir=str(gdir))) == 0)
        check("migrate-downgrade",
              cmd_migrate(_ns(dir=str(gdir), edition=1)) != 0)
        check("migrate-bad-target",
              cmd_migrate(_ns(dir=str(gdir), edition=99)) != 0)
        # JSON report shape.
        jdir = Path(td) / "migrate_json"
        jdir.mkdir()
        (jdir / "plugin.cpp").write_text(
            (gold / "plugin_before.cpp").read_text(encoding="utf-8"),
            encoding="utf-8")
        (jdir / ".f3n.manifest").write_text(
            (gold / "manifest_before.json").read_text(encoding="utf-8"),
            encoding="utf-8")
        import io as _iom
        import contextlib as _ctxm
        _bufm = _iom.StringIO()
        with _ctxm.redirect_stdout(_bufm):
            _rcm = cmd_migrate(_ns(dir=str(jdir), json=True))
        try:
            _jdoc = json.loads(_bufm.getvalue())
        except ValueError:
            _jdoc = None
        check("migrate-json",
              _rcm == 0 and isinstance(_jdoc, dict) and
              _jdoc.get("from") == 1 and _jdoc.get("to") == ed and
              _jdoc.get("rewrites", 0) > 0 and
              _jdoc.get("blocked", []) == [])
        # Deleted-but-not-rewritable spellings (GetOwner/GetAbility/...,
        # SubmitAsync: DELETED_RES with no AUTO_RULE) fail closed: the
        # edition is NOT bumped, so a half-migrated tree never ships as
        # the new edition; a rerun after hand-fixing finishes the job.
        bdir = Path(td) / "migrate_blocked"
        bdir.mkdir()
        _BPROBE = ("void F(CEntity e, CModifier m) {\n"
                   "  auto hs = World::Heroes();\n"
                   "  auto o = e.GetOwner();\n"
                   "  auto a = m.GetAbility();\n"
                   "  (void)orders::SubmitAsync(b);\n"
                   "}\n"
                   "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n"
                   "inline constexpr fn::Manifest kM{"
                   ".name = \"b\", .version = {0, 1, 0}, .edition = 1};\n")
        (bdir / "plugin.cpp").write_text(_BPROBE, encoding="utf-8")
        (bdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 1}), encoding="utf-8")
        check("migrate-blocked",
              cmd_migrate(_ns(dir=str(bdir))) != 0)
        _bman = json.loads((bdir / ".f3n.manifest").read_text(
            encoding="utf-8"))
        _bsrc = (bdir / "plugin.cpp").read_text(encoding="utf-8")
        check("migrate-blocked-keeps-edition",
              _bman.get("edition") == 1 and
              "DotaPluginEdition = 1" in _bsrc and ".edition = 1" in _bsrc)
        check("migrate-blocked-keeps-auto",
              "::dota::Entities::Heroes()" in _bsrc and
              "GetOwner()" in _bsrc)
        # Same probe via --dry-run: report is nonzero, disk untouched.
        rdir = Path(td) / "migrate_blocked_dry"
        rdir.mkdir()
        (rdir / "plugin.cpp").write_text(_BPROBE, encoding="utf-8")
        (rdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 1}), encoding="utf-8")
        check("migrate-blocked-dry-run",
              cmd_migrate(_ns(dir=str(rdir), dry_run=True)) != 0)
        check("migrate-blocked-dry-clean",
              (rdir / "plugin.cpp").read_text(encoding="utf-8") == _BPROBE
              and json.loads((rdir / ".f3n.manifest").read_text(
                  encoding="utf-8")).get("edition") == 1)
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
        check("migrate-blocked-json",
              _rcb != 0 and isinstance(_jblocked, dict) and
              len(_jblocked.get("blocked", [])) > 0 and
              _jblocked.get("dry_run") is True)
        # Card/code disagreement fails closed (same coherence as
        # _edition_link): neither side is stamped, nothing is written.
        xdir = Path(td) / "migrate_mismatch"
        xdir.mkdir()
        (xdir / "plugin.cpp").write_text(
            "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n",
            encoding="utf-8")
        (xdir / ".f3n.manifest").write_text(
            json.dumps({"edition": 2}), encoding="utf-8")
        check("migrate-mismatch",
              cmd_migrate(_ns(dir=str(xdir))) != 0)
        check("migrate-mismatch-clean",
              (xdir / "plugin.cpp").read_text(encoding="utf-8") ==
              "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n"
              and json.loads((xdir / ".f3n.manifest").read_text(
                  encoding="utf-8")).get("edition") == 2)
        # A present-but-bad card edition fails like _edition_link, it is
        # never silently defaulted (that would loop build<->migrate).
        ydir = Path(td) / "migrate_bad_ed"
        ydir.mkdir()
        (ydir / "plugin.cpp").write_text(
            "DOTA_EXPORT_ATTR const uint32_t DotaPluginEdition = 1;\n",
            encoding="utf-8")
        (ydir / ".f3n.manifest").write_text(
            json.dumps({"edition": "2"}), encoding="utf-8")
        check("migrate-bad-edition",
              cmd_migrate(_ns(dir=str(ydir))) != 0)
        # build preflight catches forbidden constructs.
        baddir = str(Path(td) / "bad")
        cmd_new(_ns(name="bad", dir=baddir))
        (Path(baddir) / "plugin.cpp").write_text("void f() { throw 1; }\n", encoding="utf-8")
        check("build-preflight-throw", cmd_build(_ns(dir=baddir)) != 0)
        # SAM-224: keygen -> pack(sign) -> publish -> install/update/rollback,
        # doctor --pkg/--store; unsigned local warns, catalog unsigned refused.
        key = str(Path(td) / "author.json")
        check("keygen-ok", cmd_keygen(_ns(key_id="author-key", out=key)) == 0
              and Path(key).is_file())
        check("keygen-exists", cmd_keygen(_ns(key_id="author-key", out=key)) != 0)
        check("keygen-bad-id", cmd_keygen(_ns(key_id="../x", out=key + "2")) != 0)
        ring = str(Path(td) / "ring.json")
        Path(ring).write_text(json.dumps(
            {"keys": {"author-key": json.loads(Path(key).read_text(
                encoding="utf-8"))["public"]}, "revoked": []}), encoding="utf-8")
        spkg = str(Path(td) / "signed.f3p")
        check("pack-sign",
              cmd_pack(_ns(src=c, out=spkg, sign_key=[key])) == 0
              and Path(spkg).is_file())
        idx = str(Path(td) / "catalog.json")
        check("publish-ok", cmd_publish(_ns(
            pkg=spkg, index=idx, location=spkg, keyring=ring,
            summary="demo", author="author-key")) == 0
            and Path(idx).is_file())
        check("publish-unsigned",
              cmd_publish(_ns(pkg=pkg, index=idx, location=pkg,
                              keyring=ring)) != 0)
        store = str(Path(td) / "store")
        check("install-catalog-unpinned",
              cmd_install(_ns(name="chain", index=idx, store=store)) != 0)
        check("install-catalog",
              cmd_install(_ns(name="chain", index=idx, store=store,
                              keyring=ring)) == 0)
        check("update-current",
              cmd_update(_ns(name="chain", index=idx, store=store,
                              keyring=ring)) != 0)
        check("rollback-none",
              cmd_rollback(_ns(name="chain", store=store)) != 0)
        ustore = str(Path(td) / "ustore")
        check("install-local-unsigned-refused",
              cmd_install(_ns(pkg=pkg, store=ustore)) != 0)
        check("install-local-unsigned-consent",
              cmd_install(_ns(pkg=pkg, store=ustore,
                              allow_unsigned=True)) == 0)
        checks = _doctor_checks() + _sig_checks(
            _ns(pkg=[spkg], store=store, keyring=ring))
        check("doctor-sig-shape",
              all({"name", "ok", "detail", "fix"} <= set(x) for x in checks))
        check("doctor-sig-pass",
              all(x["ok"] or x.get("optional") for x in checks
                  if x["name"].startswith(("sig:", "store:"))))
        bad_checks = [x for x in _sig_checks(_ns(pkg=[pkg], keyring=ring))
                      if x["name"].startswith("sig:")]
        check("doctor-unsigned-warns",
              len(bad_checks) == 1 and not bad_checks[0]["ok"]
              and bad_checks[0].get("optional") is True)

    # explain renders every registry code (acceptance: page per code).
    reg = json.loads((REPO / "docs" / "errors" / "registry.json").read_text(encoding="utf-8"))
    bad_codes = []
    for entry in reg["codes"]:
        try:
            body = f3n_explain.explain(entry["code"])
            if "## " not in body:
                bad_codes.append(entry["code"] + " (no sections)")
        except (KeyError, FileNotFoundError) as e:
            bad_codes.append(f"{entry['code']}: {e}")
    check(f"explain-all-{len(reg['codes'])}-codes", not bad_codes, "; ".join(bad_codes[:5]))

    # image audit hits each loader code path on synthetic inputs.
    with tempfile.TemporaryDirectory() as td:
        good = Path(td) / "good.obj"
        good.write_bytes(f3p._synthetic_obj(8, 0))
        check("image-clean", _check_image(good) == [])
        check("image-tier", _image_tier(good.stat().st_size) == "T0")
        bad_req = Path(td) / "badreq.obj"
        bad_req.write_bytes(f3p._synthetic_obj(8, 0))
        check("image-E1019",
              any(c == "E1019" for c, _ in _check_image(bad_req, ["kCapDraw"], [])))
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
        def _patched(caps: tuple[int, int], sec: int,
                     name: bytes | None = None, chars: int | None = None,
                     machine: int | None = None) -> Path:
            raw = bytearray(f3p._synthetic_obj(*caps))
            if machine is not None:
                struct.pack_into("<H", raw, 0, machine)
            if name is not None:
                raw[20 + sec * 40:20 + sec * 40 + 8] = name
            if chars is not None:
                struct.pack_into("<I", raw, 20 + sec * 40 + 36, chars)
            p = Path(td) / f"p{sec}_{abs(hash((name, chars, machine))) % 99991}.obj"
            p.write_bytes(bytes(raw))
            return p

        wx = _patched((8, 0), 1, chars=0xA0000020)  # WRITE|EXECUTE .text
        check("image-E1003", any(c == "E1003" for c, _ in _check_image(wx)))
        wr = _patched((8, 0), 1, chars=0xC0000040)  # WRITE|READ .text: clean
        check("image-E1003-read-clean",
              not any(c == "E1003" for c, _ in _check_image(wr)))
        tls = _patched((8, 0), 1, name=b".tls$AA\0")
        check("image-E1004-tls-sub",
              any(c == "E1004" for c, _ in _check_image(tls)))
        tss = _patched((8, 0), 1, name=b"$TSS\0\0\0\0")
        check("image-E1004-tss",
              any(c == "E1004" for c, _ in _check_image(tss)))
        xcu_zero = _patched((0, 0), 0, name=b".CRT$XCU")
        check("image-E1005-zero-clean",
              not any(c == "E1005" for c, _ in _check_image(xcu_zero)))
        xcu_nonzero = _patched((8, 0), 0, name=b".CRT$XCU")
        check("image-E1005-nonzero",
              any(c == "E1005" for c, _ in _check_image(xcu_nonzero)))
        i386 = _patched((8, 0), 0, machine=0x14C)
        check("image-E1002-i386",
              any(c == "E1002" for c, _ in _check_image(i386)))
        arm64 = _patched((8, 0), 0, machine=0xAA64)
        check("image-E1002-arm64",
              any(c == "E1002" for c, _ in _check_image(arm64)))

    # preflight sees through comments/strings, catches spaced std:: uses.
    with tempfile.TemporaryDirectory() as td:
        def _noisy(text: str) -> Path:
            p = Path(td) / f"n{abs(hash(text)) % 99991}.cpp"
            p.write_text(text, encoding="utf-8")
            return p

        noisy = ("void f() { /* throw */ }\n// std::vector<int> x;\n"
                 "const char *s = \"catch\";\n")
        check("preflight-quiet", _preflight(_noisy(noisy)) == [])
        check("preflight-spaced-std",
              any("std-контейнеры" in f for f in _preflight(
                  _noisy("std :: unordered_set<int> *p;\n"))))
        check("preflight-real-throw",
              any("исключения" in f for f in _preflight(
                  _noisy("void f() { throw 1; }\n"))))
        # Stringly domain calls trip §2 in code, stay quiet in comments,
        # and typed enum-ids (the §2-compliant form) stay quiet too.
        check("preflight-str-call",
              any("строковые доменные" in f for f in _preflight(
                  _noisy('void f() { GetItem("blink"); }\n'))))
        check("preflight-str-call-quiet",
              _preflight(_noisy('// GetItem("blink")\n'
                                '/* Special("x") */\n')) == [])
        check("preflight-typed-id-quiet",
              _preflight(_noisy("void f() { GetItem(ItemId::Blink); }\n")) == [])

    # CLI surface: --json after the subcommand, usage codes, watch --json.
    check("json-after-subcommand",
          build_parser().parse_args(["new", "demo", "--json"]).json is True)
    check("json-before-subcommand",
          build_parser().parse_args(["--json", "new", "demo"]).json is True)
    check("json-before-doctor",
          build_parser().parse_args(["--json", "doctor"]).json is True)
    check("json-either-position-agree",
          build_parser().parse_args(["--json", "watch", "--src", "a",
                                     "--dest", "b"]).json is True and
          build_parser().parse_args(["watch", "--src", "a", "--dest", "b",
                                     "--json"]).json is True)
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
    check("json-before-doctor-emits-json",
          _drc in (0, 1) and isinstance(_ddoc, dict) and "checks" in _ddoc)
    check("explain-no-code-is-usage", main(["explain"]) == 2)
    with tempfile.TemporaryDirectory() as td:
        wsrc = Path(td) / "in.obj"
        wdst = Path(td) / "out.obj"
        wsrc.write_bytes(b"v1")
        check("watch-json-once",
              cmd_watch(_ns(src=str(wsrc), dest=str(wdst), once=True,
                             json=True)) == 0 and wdst.read_bytes() == b"v1")
        cyc = Path(td) / "cycle.jsonl"
        check("watch-run-cycle-out",
              cmd_watch(_ns(src=str(wsrc), dest=str(wdst), once=True,
                             run=sys.executable + " -c 'pass'",
                             cycle_out=str(cyc))) == 0 and
              len(cyc.read_text(encoding="utf-8").splitlines()) == 1)
        # --json watch keeps the same loop contract: edit-cycle is written
        # with or without --run, and a non-positive poll is exit 1.
        cyc2 = Path(td) / "cycle_json.jsonl"
        check("watch-json-cycle-out",
              cmd_watch(_ns(src=str(wsrc), dest=str(wdst), once=True,
                             json=True, cycle_out=str(cyc2))) == 0 and
              len(cyc2.read_text(encoding="utf-8").splitlines()) == 1)
        check("watch-json-bad-poll",
              cmd_watch(_ns(src="a", dest="b", poll=0, json=True)) == 1)
        # Tier pins are source bytes (fn_tier_size.py), not an image limit:
        # _check_image must not reject on them, and the pins must match
        # the JSON the gate keeps fresh (no stale fallback in reports).
        pins = json.loads((REPO / "docs" / "fn_tiers.json").read_text(
            encoding="utf-8"))
        check("tier-pins-fresh",
              _tier_pins() == (pins["t0_lean"], pins["t1"], pins["all"]))

    # doctor names a cause + fix on a toolchain-less PATH.
    checks = _doctor_checks()
    check("doctor-shape", all({"name", "ok", "detail", "fix"} <= set(c) for c in checks))
    check("doctor-causes-have-fixes",
          all(c["fix"] for c in checks if not c["ok"]))
    # buck2 gates only build --plugin; the scaffold flow (new/build --dir,
    # test/pack) works without it, so off Windows it warns instead of fails.
    if os.name != "nt":
        _buck = next(c for c in checks if c["name"] == "buck2")
        check("doctor-buck2-optional", _buck.get("optional") is True)
    # Compiler floor: too old fails, fresh passes, unknown stays silent-ok.
    check("cxx-floor-msvc-new",
          _cxx_floor_status("Microsoft (R) C/C++ Optimizing Compiler "
                            "Version 19.38.33134 for x64") is True)
    check("cxx-floor-msvc-old",
          _cxx_floor_status("Microsoft (R) C/C++ Optimizing Compiler "
                            "Version 19.20.27508 for x64") is False)
    check("cxx-floor-gcc",
          _cxx_floor_status("g++ (Ubuntu 11.4.0-1ubuntu1~22.04) 11.4.0") is True)
    check("cxx-floor-gcc-old",
          _cxx_floor_status("g++ (GCC) 7.5.0") is False)
    check("cxx-floor-clang",
          _cxx_floor_status("clang version 14.0.0") is True)
    check("cxx-floor-unknown", _cxx_floor_status("") is None)

    # ps parses and renders a host snapshot.
    snap = json.dumps({"plugins": [{"name": "demo", "state": "running", "loaded": True,
                                    "faulted": False, "fault_code": 0, "widgets": 1,
                                    "hooks": 2, "quota_used": 3, "quota_limit": 10,
                                    "order_links": ""}]})
    try:
        check("ps-roundtrip", "demo" in f3n_ps.render(f3n_ps.parse(snap)))
    except ValueError as e:
        check("ps-roundtrip", False, str(e))

    # patch-day (SAM-236): needs args or --check, diffs the fixtures.
    old_ir = str(REPO / "tools" / "check" / "fixtures" / "patch_day" /
                 "old.json")
    new_ir = str(REPO / "tools" / "check" / "fixtures" / "patch_day" /
                 "new.json")
    check("patch-day-no-args-is-usage", main(["patch-day"]) == 2)
    check("patch-day-missing-is-usage",
          main(["patch-day", old_ir]) == 2)
    check("patch-day-check", main(["patch-day", "--check"]) == 0)
    _pbuf = _io.StringIO()
    with _ctxlib.redirect_stdout(_pbuf):
        _prc = main(["patch-day", old_ir, new_ir, "--json"])
    try:
        _pdoc = json.loads(_pbuf.getvalue())
    except ValueError:
        _pdoc = None
    check("patch-day-json-disabled",
          _prc == 0 and isinstance(_pdoc, dict) and
          "Entity_GetHealth" in [e["verb"] for e in _pdoc.get("disabled", [])]
          and "Entity_GetTeamNum" in _pdoc.get("enabled", []))

    print("f3n --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def _add_json(p: argparse.ArgumentParser) -> None:
    # --json works both before and after the subcommand (CI ergonomics):
    # SUPPRESS keeps the subparser from overwriting a global --json with
    # its own default (argparse would otherwise reset it to False).
    p.add_argument("--json", action="store_true", default=argparse.SUPPRESS,
                   help="machine-readable output for CI")


def build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(prog="f3n", description="Fentanyl plugin CLI (SAM-213)")
    ap.add_argument("--json", action="store_true", help="machine-readable output for CI")
    ap.add_argument("--self-test", action="store_true", help="run f3n self-tests")
    sub = ap.add_subparsers(dest="cmd")

    p = sub.add_parser("new", help="scaffold a plugin (U-01)")
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--form", default="plugin")
    p.add_argument("--style", default="think")
    p.add_argument("--dir", default=None)
    p.add_argument("--caps", default=None, help="comma-separated kCap* (default kCapOrders)")

    p = sub.add_parser("build", help="buck2 DLL+COFF or scaffold preflight+stub (U-02)")
    _add_json(p)
    p.add_argument("--dir", default=None)
    p.add_argument("--plugin", default=None, help="in-repo plugins/<name>.cpp via buck2")
    p.add_argument("--stub-ok", action="store_true", help="emit stub even with preflight findings")

    p = sub.add_parser("test", help="find kTests + validate scaffold (U-08)")
    _add_json(p)
    p.add_argument("--dir", default=None)

    p = sub.add_parser("migrate", help="codemod a plugin to a newer API "
                       "edition (V-03/V-04)")
    _add_json(p)
    p.add_argument("--dir", default=None)
    p.add_argument("--edition", type=int, default=None,
                   help="target edition (default: current)")
    p.add_argument("--dry-run", action="store_true",
                   help="print the diff report, write nothing")

    p = sub.add_parser("pack", help="build a .f3p package (K-03)")
    _add_json(p)
    p.add_argument("src")
    p.add_argument("out")
    p.add_argument("--sign-key", action="append", default=None,
                   help="private key JSON for ed25519 signing (repeatable)")

    p = sub.add_parser("keygen", help="generate an ed25519 signing key (U-27)")
    _add_json(p)
    p.add_argument("--key-id", required=True)
    p.add_argument("--out", required=True)

    p = sub.add_parser("publish", help="prepare a catalog index entry (U-27)")
    _add_json(p)
    p.add_argument("pkg")
    p.add_argument("--index", required=True)
    p.add_argument("--location", required=True,
                   help="package url or index-relative file path")
    p.add_argument("--keyring", default=None)
    p.add_argument("--summary", default="")
    p.add_argument("--author", default="")
    p.add_argument("--game", default="")
    p.add_argument("--sdk", default="")

    p = sub.add_parser("install", help="install a plugin (local .f3p or catalog) (U-16)")
    _add_json(p)
    p.add_argument("pkg", nargs="?", default=None)
    p.add_argument("--name", default=None)
    p.add_argument("--index", default=None)
    p.add_argument("--version", default=None)
    p.add_argument("--store", default=None)
    p.add_argument("--keyring", default=None)
    p.add_argument("--allow-unsigned", action="store_true",
                   help="explicit consent for an unsigned LOCAL package")

    p = sub.add_parser("update", help="update a plugin from the catalog (U-21)")
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--index", default=None)
    p.add_argument("--store", default=None)
    p.add_argument("--keyring", default=None)

    p = sub.add_parser("rollback", help="roll a plugin back to the previous version (U-21)")
    _add_json(p)
    p.add_argument("name")
    p.add_argument("--store", default=None)

    p = sub.add_parser("explain", help="error-code page from the registry (U-05)")
    _add_json(p)
    p.add_argument("code", nargs="?", default=None)
    p.add_argument("--all", action="store_true", help="render every registry code")

    p = sub.add_parser("doctor", help="environment diagnostics (U-14)")
    _add_json(p)
    p.add_argument("--pkg", action="append", default=None,
                   help="verify a .f3p file signature+hash (repeatable)")
    p.add_argument("--store", default=None, help="re-verify an install store")
    p.add_argument("--keyring", default=None)

    p = sub.add_parser("ps", help="plugin processes from a host snapshot (U-15)")
    _add_json(p)
    p.add_argument("--input", default=None)

    p = sub.add_parser("watch", help="hot-reload file sync (U-07)")
    _add_json(p)
    p.add_argument("--src", default=None)
    p.add_argument("--dest", default=None)
    p.add_argument("--poll", type=float, default=0.5)
    p.add_argument("--once", action="store_true")
    p.add_argument("--run", default=None,
                   help="rerun this shell-split command on every change (SAM-221)")
    p.add_argument("--cycle-out", default=None,
                   help="append one {seconds} JSON line per synced change")

    p = sub.add_parser("patch-day", help="patch resilience: IR diff, "
                                         "disabled verbs, codemod hints (V-05)")
    _add_json(p)
    p.add_argument("old", nargs="?", default=None)
    p.add_argument("new", nargs="?", default=None)
    p.add_argument("--check", action="store_true",
                   help="hermetic gate: generated header fresh?")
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
                _emit({"ok": False, "code": "F3N_USAGE",
                       "error": "explain needs a code or --all"}, True)
            else:
                print("usage: f3n explain <КОД> | --all", file=sys.stderr)
            return 2
        return cmd_explain(args)
    if args.cmd == "doctor":
        return cmd_doctor(args)
    if args.cmd == "ps":
        return cmd_ps(args)
    if args.cmd == "watch":
        return cmd_watch(args)
    if args.cmd == "patch-day":
        return cmd_patch_day(args)
    ap.print_usage(sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main())





