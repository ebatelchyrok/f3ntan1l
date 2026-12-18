#!/usr/bin/env python3
"""f3n — единая командная строка плагинов Fentanyl (SAM-213, plan_v3 U).

Один вход поверх готовых модулей tools/ (stdlib only, без внешних
зависимостей), чтобы короткий путь «идея → играющий плагин» не требовал
знать пять разных скриптов:

  python3 tools/f3n.py new <имя> --form <форма> --style <стиль>
  python3 tools/f3n.py build --dir <каталог> | --plugin <имя>
  python3 tools/f3n.py test --dir <каталог>
  python3 tools/f3n.py pack <каталог> <пакет.f3p>
  python3 tools/f3n.py explain <КОД>
  python3 tools/f3n.py doctor
  python3 tools/f3n.py ps --input <снимок.json>
  python3 tools/f3n.py watch --src <obj> --dest <obj> [--once]

Глобальный флаг --json даёт машинный вывод для CI. Коды выхода: 0 успех,
1 провал проверки, 2 ошибка использования. `f3n build` настоящего
компилятора не заменяет: в дереве репозитория он зовёт buck2
(DLL + CRT-free COFF), вне дерева делает предпроверку исходников и
печатает COFF-заглушку с теми же правами (честно помечена как stub).
"""

from __future__ import annotations

import argparse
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
import f3n_explain  # noqa: E402
import f3n_ps  # noqa: E402
import f3n_watch  # noqa: E402
import f3p  # noqa: E402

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

# Предпроверка исходника (AGENTS.md §2/§3): исключения, RTTI,
# std-контейнеры с дефолтным аллокатором, строковые доменные вызовы.
_PREFLIGHT = [
    (re.compile(r"\b(throw|try|catch)\b"), "исключения запрещены (AGENTS.md §3)"),
    (re.compile(r"\b(dynamic_cast|typeid)\b"), "RTTI запрещён (AGENTS.md §3)"),
    (re.compile(r"\bstd::(vector|string|unordered_map|function|map|set)\b"),
     "std-контейнеры запрещены, используйте fn:: (AGENTS.md §3)"),
    (re.compile(r'\b(GetItem|GetAbility|GetModifier|Special)\s*\(\s*"'),
     "строковые доменные вызовы запрещены, используйте FNV-1a enum-id (AGENTS.md §2)"),
]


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
    return 1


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
    "script": """  fn::Task<> Combo(dota::GameCtx g, dota::Hero t) {
    co_await g.Me().Cast<abilities::lion::Voodoo>(t).Started();
    co_await g.Sleep(150_ms);
  }""",
    "on": """  dota::On<ev::AbilityPhase, &BODY::OnPhase, dota::Latest> onPhase_{};
  void OnPhase(dota::HookCtx h, const ev::AbilityPhase &e) {
    (void)h; (void)e;
  }""",
    "rx": """  auto killable_ = fn::Computed([&] { return cfg.enabled.Get(); });
  // fn::Effect([&] { if (killable_()) { /* ... */ } });""",
    "systems": """  void PickTargets(fn::Query<dota::Hero> q) { (void)q; }""",
    "chart": """  // Chart: Laning -> Combat -> Retreat (переходы по ev::, см. Y-08).
  using Chart = fn::Chart<struct Laning, struct Combat, struct Retreat>;""",
    "tree": """  // Tree: Selector(Fallback(Sequence(...))) — см. Y-03, цена: обход ветви.
  using Tree = fn::bt::Selector<fn::bt::Sequence<struct Combo, struct Retreat>>>;""",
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
    "plugin": "класс fn::Plugin<T> с полями-подписками (основная форма)",
    "free": "свободные функции Think/OnInit/OnShutdown + манифест",
    "coroutine": "плагин-корутина fn::Task<> Main(InitCtx) на всю жизнь",
    "systems": "набор fn::Systems<...> с порядком и RunIf",
    "reactive": "только сигналы и эффекты (индикаторы, панели)",
    "brain": "fn::ai::Brain с моделью Chart/Tree/Utility/GOAP/HTN",
    "data": "KV/JSON с правилами и порогами, без кода",
    "features": "плагин из независимых частей fn::Features<...>",
    "extension": "точки расширения fn::Extension<Name> для других",
    "service": "интерфейс через Publish, другие берут Need/Want",
    "middleware": "встраивание в конвейер ордеров/событий (M)",
}


def _render_plugin(name: str, form: str, style: str) -> str:
    struct = "".join(w[:1].upper() + w[1:] for w in name.split("_"))
    snippet = _STYLE_SNIPPETS[style].replace("BODY", struct)
    return f"""// {name} (f3n new --form {form} --style {style}, SAM-213 / plan_v3 Y, U-01).
// {_FORM_NOTES[form]}.
// AGENTS.md: typed ids, typed units, no std containers, no exceptions/RTTI.
#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

struct {struct} {{
  struct Config {{
    Toggle enabled{{true}};
    Slider<Distance> search_radius{{900_u, 300_u, 1500_u}};
  }} cfg;

  fn::Vec<OrderEvent, 4> pending_{{}};

{snippet}

  bool OnLoad() {{ return true; }}
  void OnUnload() {{ pending_.Clear(); }}
}};

inline constexpr fn::Manifest kPluginManifest{{
    "{name}", {{{{1, 0, 0}}}}, fn::kModeAny, "", 0, 0, ""}};
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kPluginManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kPluginManifest.caps_optional;

inline constexpr fn::test::Suite kTests{{"{name}", nullptr, 0}};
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
    caps_req = [c.strip() for c in (args.caps or "kCapOrders").split(",") if c.strip()]
    for c in caps_req:
        if c not in f3p.CAP_NAMES:
            return _fail("F3N_USAGE", f"unknown capability {c!r}",
                         args.json, f"caps: {','.join(f3p.CAP_NAMES)}")
    out = Path(args.dir or name)
    if out.exists() and any(out.iterdir()):
        return _fail("F3N_EXISTS", f"{out} already exists and is not empty",
                     args.json, f"remove it or pass --dir <empty-dir>")
    out.mkdir(parents=True, exist_ok=True)
    (out / "plugin.cpp").write_text(_render_plugin(name, args.form, args.style),
                                     encoding="utf-8")
    (out / ".f3n.manifest").write_text(json.dumps({
        "format_version": 1, "name": name, "version": "0.1.0",
        "caps_required": sorted(caps_req), "caps_optional": [],
        "deps": [], "form": args.form, "style": args.style,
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
    for rx, msg in _PREFLIGHT:
        for n, line in enumerate(text.splitlines(), 1):
            if rx.search(line):
                findings.append(f"{src.name}:{n}: {msg}")
    return findings


def _check_image(path: Path) -> list[tuple[str, str]]:
    """COFF image audit -> [(code, text)]; empty = clean (E1000)."""
    try:
        data = path.read_bytes()
    except OSError as e:
        return [("E1001", f"объект нечитаем: {e}")]
    if len(data) < 20:
        return [("E1001", "объект усечён (< 20 байт COFF-заголовка)")]
    try:
        machine, nsec = struct.unpack_from("<HH", data, 0)
    except struct.error:
        return [("E1001", "объект усечён (не читается COFF-заголовок)")]
    if machine not in (0x14C, 0x8664, 0xAA64):
        return [("E1002", f"не AMD64/ARM64 COFF (machine={machine:#x})")]
    findings: list[tuple[str, str]] = []
    for i in range(nsec):
        off = 20 + i * 40
        try:
            name, chars = struct.unpack_from("<8s", data, off)[0], struct.unpack_from("<I", data, off + 36)[0]
        except struct.error:
            return [("E1001", "объект усечён (таблица секций)")] + findings
        sname = name.split(b"\0")[0]
        if chars & 0x80000000 and chars & 0x40000000:
            findings.append(("E1003", f"секция {sname!r} просит W+X"))
        if sname in (b".tls", b".tls$"):
            findings.append(("E1004", "TLS-секция запрещена"))
        if sname.startswith(b".CRT$XCU") or sname == b".CRT":
            findings.append(("E1005", "ненулевой .CRT$XCU (глобальные конструкторы)"))
    low = data.lower()
    for marker, code, text in (
        (b"__cxxframehandler4", "E1006", "запрещённый импорт: исключения/RTTI"),
        (b"__cxxframehandler3", "E1006", "запрещённый импорт: исключения/RTTI"),
    ):
        if marker in low:
            findings.append((code, text))
    return findings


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
        if not args.json:
            print(proc.stdout.strip().splitlines()[-1] if proc.stdout.strip() else "build ok")
        else:
            _emit({"ok": True, "plugin": args.plugin, "output": proc.stdout.strip()[-500:]}, True)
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
    try:
        man = json.loads((srcdir / ".f3n.manifest").read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        return _fail("F3P_02", f"corrupt package: .f3n.manifest unreadable ({e})",
                     args.json, "f3n new заново или проверьте JSON")
    req = man.get("caps_required", [])
    opt = man.get("caps_optional", [])
    obj = srcdir / "plugin.obj"
    # shortcut: dev-заглушка с теми же правами (честный stub, не сборка).
    obj.write_bytes(f3p._synthetic_obj(f3p._caps_to_mask(req), f3p._caps_to_mask(opt)))
    meta = srcdir / "meta"
    meta.mkdir(exist_ok=True)
    (meta / "stub.txt").write_text(
        "STUB: preflight-only image (real DLL+COFF needs buck2/MSVC, see f3n doctor)\n",
        encoding="utf-8")
    img_findings = _check_image(obj)
    if img_findings:
        if not args.json:
            for code, text in img_findings:
                print(f"build image FAIL [{code}]: {text}")
                print(f"  = подробнее: f3n explain {code}")
        else:
            _emit({"ok": False, "image": [{"code": c, "error": t}
                                          for c, t in img_findings]}, True)
        return 1
    if not args.json:
        print(f"f3n build: {obj} ok (preflight clean, image E1000; "
              f"STUB — настоящая сборка: buck2 //plugins, см. f3n doctor)")
    else:
        _emit({"ok": True, "obj": str(obj), "stub": True,
               "caps": sorted(req)}, True)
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


_PACK_DIRS = ("meta", "rules", "tables", "locale", "assets")
_PACK_FILES = (".f3n.manifest", "plugin.obj", "CHANGELOG.md")


def cmd_pack(args: argparse.Namespace) -> int:
    src = Path(args.src)
    out = Path(args.out)
    if not (src / "plugin.obj").is_file():
        return _fail("F3N_USAGE", f"{src}/plugin.obj not found",
                     args.json, f"сначала f3n build --dir {src}")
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
            f3p.pack(stage, out)
    except f3p.F3PError as e:
        return _fail(e.code, e.text, args.json,
                     f"исправьте пакет и повторите; детали: f3n explain — нет, коды F3P_* в tools/f3p.py")
    try:
        report = f3p.verify(out)
    except f3p.F3PError as e:
        return _fail(e.code, f"packed but verify failed: {e.text}", args.json, "")
    trust = report.get("trust", "unsigned") if isinstance(report, dict) else "unsigned"
    if not args.json:
        print(f"f3n pack: {out} ok (trust: {trust} — v1 без криптобэкенда, см. tools/f3p.py)")
    else:
        _emit({"ok": True, "package": str(out), "trust": trust,
               "report": report if isinstance(report, dict) else {}}, True)
    return 0


def _doctor_checks() -> list[dict]:
    checks: list[dict] = []
    checks.append({
        "name": "python", "ok": sys.version_info >= (3, 10),
        "detail": f"python {sys.version.split()[0]}",
        "fix": "" if sys.version_info >= (3, 10) else "обновите python до 3.10+",
    })
    buck = shutil.which("buck2")
    checks.append({
        "name": "buck2", "ok": buck is not None,
        "detail": buck or "not in PATH",
        "fix": "" if buck else "установите buck2 или добавьте в PATH (Windows: tools/buck2.exe, $env:BUCK2)",
    })
    cl = shutil.which("cl.exe") or shutil.which("clang-cl")
    checks.append({
        "name": "msvc", "ok": cl is not None or os.name != "nt",
        "detail": cl or ("not needed on non-Windows (сборка COFF — в CI/Windows)" if os.name != "nt" else "нет cl.exe/clang-cl"),
        "fix": "" if (cl or os.name != "nt") else "запустите из Developer PowerShell (vcvars64) или choco install llvm",
    })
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
    checks.append({"name": "game-path", "ok": bool(game),
                   "detail": game or "FENTANYL_DOTA_DIR не задан, каталог Steam не найден",
                   "fix": "" if game else "set FENTANYL_DOTA_DIR=<путь к 'dota 2 beta'> (путь игры нужен только для запуска, не для сборки)"})
    return checks


def cmd_doctor(args: argparse.Namespace) -> int:
    checks = _doctor_checks()
    bad = [c for c in checks if not c["ok"]]
    if args.json:
        _emit({"ok": not bad, "checks": checks}, True)
    else:
        for c in checks:
            mark = "ok" if c["ok"] else "FAIL"
            print(f"doctor [{mark}] {c['name']}: {c['detail']}")
            if not c["ok"] and c["fix"]:
                print(f"  = чинится: {c['fix']}")
        if not bad:
            print("doctor: окружение в порядке")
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
    return f3n_watch.watch(Path(args.src), Path(args.dest), args.poll, args.once)


def _ns(**kw) -> argparse.Namespace:
    base = {"json": False, "form": "plugin", "style": "think", "caps": None,
            "dir": None, "plugin": None, "stub_ok": False, "src": None,
            "out": None, "input": None, "code": None, "all": False,
            "dest": None, "poll": 0.5, "once": False}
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
        # every form/style pair renders a scaffold.
        ok = True
        for form in FORMS:
            for style in STYLES:
                dd = str(Path(td) / f"t_{form}_{style}")
                if cmd_new(_ns(name="t", dir=dd, form=form, style=style,
                               caps="kCapOrders,kCapDraw")) != 0:
                    ok = False
        check("new-all-forms-styles", ok)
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
        # build preflight catches forbidden constructs.
        baddir = str(Path(td) / "bad")
        cmd_new(_ns(name="bad", dir=baddir))
        (Path(baddir) / "plugin.cpp").write_text("void f() { throw 1; }\n", encoding="utf-8")
        check("build-preflight-throw", cmd_build(_ns(dir=baddir)) != 0)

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
        tiny = Path(td) / "tiny.obj"
        tiny.write_bytes(b"\x00" * 10)
        check("image-E1001", any(c == "E1001" for c, _ in _check_image(tiny)))
        badm = Path(td) / "badm.obj"
        badm.write_bytes(struct.pack("<HHIIIHH", 0xFFFF, 0, 0, 0, 0, 0, 0))
        check("image-E1002", any(c == "E1002" for c, _ in _check_image(badm)))

    # doctor names a cause + fix on a toolchain-less PATH.
    checks = _doctor_checks()
    check("doctor-shape", all({"name", "ok", "detail", "fix"} <= set(c) for c in checks))
    check("doctor-causes-have-fixes",
          all(c["fix"] for c in checks if not c["ok"]))

    # ps parses and renders a host snapshot.
    snap = json.dumps({"plugins": [{"name": "demo", "state": "running", "loaded": True,
                                    "faulted": False, "fault_code": 0, "widgets": 1,
                                    "hooks": 2, "quota_used": 3, "quota_limit": 10}]})
    try:
        check("ps-roundtrip", "demo" in f3n_ps.render(f3n_ps.parse(snap)))
    except ValueError as e:
        check("ps-roundtrip", False, str(e))

    print("f3n --self-test: " + ("OK" if failures == 0 else "FAILED"))
    return 1 if failures else 0


def build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(prog="f3n", description="Fentanyl plugin CLI (SAM-213)")
    ap.add_argument("--json", action="store_true", help="machine-readable output for CI")
    ap.add_argument("--self-test", action="store_true", help="run f3n self-tests")
    sub = ap.add_subparsers(dest="cmd")

    p = sub.add_parser("new", help="scaffold a plugin (U-01)")
    p.add_argument("name")
    p.add_argument("--form", default="plugin")
    p.add_argument("--style", default="think")
    p.add_argument("--dir", default=None)
    p.add_argument("--caps", default=None, help="comma-separated kCap* (default kCapOrders)")

    p = sub.add_parser("build", help="buck2 DLL+COFF or scaffold preflight+stub (U-02)")
    p.add_argument("--dir", default=None)
    p.add_argument("--plugin", default=None, help="in-repo plugins/<name>.cpp via buck2")
    p.add_argument("--stub-ok", action="store_true", help="emit stub even with preflight findings")

    p = sub.add_parser("test", help="find kTests + validate scaffold (U-08)")
    p.add_argument("--dir", default=None)

    p = sub.add_parser("pack", help="build a .f3p package (K-03)")
    p.add_argument("src")
    p.add_argument("out")

    p = sub.add_parser("explain", help="error-code page from the registry (U-05)")
    p.add_argument("code", nargs="?", default=None)
    p.add_argument("--all", action="store_true", help="render every registry code")

    p = sub.add_parser("doctor", help="environment diagnostics (U-14)")

    p = sub.add_parser("ps", help="plugin processes from a host snapshot (U-15)")
    p.add_argument("--input", default=None)

    p = sub.add_parser("watch", help="hot-reload file sync (U-07)")
    p.add_argument("--src", default=None)
    p.add_argument("--dest", default=None)
    p.add_argument("--poll", type=float, default=0.5)
    p.add_argument("--once", action="store_true")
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
    if args.cmd == "pack":
        return cmd_pack(args)
    if args.cmd == "explain":
        if not args.code and not args.all:
            ap.parse_args(["explain", "--help"])
            return 2
        return cmd_explain(args)
    if args.cmd == "doctor":
        return cmd_doctor(args)
    if args.cmd == "ps":
        return cmd_ps(args)
    if args.cmd == "watch":
        return cmd_watch(args)
    ap.print_usage(sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main())





