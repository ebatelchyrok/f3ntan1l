#!/usr/bin/env python3
"""SAM-130: scaffold a new plugin (`just new-plugin <name>`).

Creates, from the §3.1 form (Plugin<T>, Config, Think/Orders):
  plugins/<name>.cpp       the plugin (Direct DLL + COFF .obj via the
                           plugins/BUCK glob, no BUCK edit needed)
  tests/scenario_<name>.cpp  its scenario test, wired into
                           tests/fentanyl_sdk_tests.cpp at the
                           SAM-130 marker lines (include + main() call)

Usage: python3 tools/new_plugin.py <name> [--style <style>|--style=<style>]
  (name: [a-z][a-z0-9_]*)
Styles (SAM-212, данные для `f3n new --style`): think script on chart tree rx systems elm actor rules.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INCLUDE_MARK = "// SAM-130 new-plugin scenarios: generated includes append below."
CALL_MARK = "// SAM-130 new-plugin scenarios: generated calls append below."
TEST_CPP = ROOT / "tests" / "fentanyl_sdk_tests.cpp"

PLUGIN_TEMPLATE = r'''// {Name} plugin (scaffolded by `just new-plugin {name}`, SAM-130).
//
// Section 3.1 form: one struct, no macros. The host finds Think/Orders by
// signature; Think decides (Think phase, no orders there), Orders emits via
// the phase gate. Config fields are reflectable aggregates: menu, persist
// and hot-reload state transfer derive from them, no handwritten glue.
//
// Low-level equivalent of each step:
//   Think      — Topic::OnUpdate subscription + PhaseBeacon::Current()==Think
//   SubmitPhased — PhaseBeacon==Orders ? Order_Submit : pending.Push
//   Orders     — Topic::OnUpdate with the Orders beacon + FlushPhased
// AGENTS.md: typed ids only (AbilityId/HeroId/SpecialKey), typed units,
// no std containers, no exceptions/RTTI. plugins/BUCK picks this file up
// via glob (Direct + COFF); the scenario test lives in
// tests/scenario_{name}.cpp.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

struct {Name} {{
  // Config: aggregate fields. Menu, save and hot-reload restore derive
  // from this struct automatically (reflection, no codegen).
  struct Config {{
    Toggle enabled{{true}};
    Slider<Distance> search_radius{{900_u, 300_u, 1500_u}};
    Key combo_key{{static_cast<int32_t>(Enum::KeyCode::Space)}};
    PriorityList<AbilityId> order{{AbilityId::LionImpale,
                                   AbilityId::LionVoodoo}};
  }} cfg;

  // Unfinished orders: never queue past one not yet emitted.
  fn::Vec<OrderEvent, 4> pending_{{}};

  size_t PendingSize() const noexcept {{ return pending_.Size(); }}

  void Think(Tick<TickPhase::Think>, WorldView &w) {{
    if (!pending_.Empty())
      return;
    if (!cfg.enabled.Get())
      return;
    CHero me = w.LocalHero();
    if (!me || !me.IsAlive())
      return;
    const Distance radius = cfg.search_radius.Get();
    CHero best{{}};
    float best_d = radius.units;
    for (CHero foe : w.Heroes()
                         .EnemiesOf(me)
                         .Alive()
                         .NotDormant()
                         .InRadiusOf(me, radius)) {{
      const float d = me.DistanceTo(foe).units;
      if (d < best_d) {{
        best_d = d;
        best = foe;
      }}
    }}
    if (!best)
      return;
    OrderEvent ev{{}};
    ev.order = OrderType::AttackTarget;
    ev.issuer = me.Id();
    ev.target_unit = best.Id();
    ev.is_from_script = true;
    PhaseGate::SubmitPhased(ev, pending_);
  }}

  void Orders(Tick<TickPhase::Orders>, WorldView &) {{
    PhaseGate::FlushPhased(pending_);
  }}

  bool OnLoad() {{ return true; }}
  void OnUnload() {{ pending_.Clear(); }}
}};

inline constexpr auto k{Name} = Plugin<{Name}>{{
    .name = "{name}",
    .lane_weight = 1,
}};

// Манифест плагина (SAM-175, plan_v3 K-03/K-08): имя, версия, права.
// Хост читает DotaPluginCaps/DotaPluginCapsOptional без выполнения кода;
// caps_optional — права, без которых плагин работает в сокращённом режиме.
inline constexpr fn::Manifest kPluginManifest{{
    "{name}", {{1, 0, 0}}, fn::kModeAny, "", 0, 0, ""}};
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kPluginManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kPluginManifest.caps_optional;

DOTA_EXPORT_ATTR bool DotaPluginEntry(const dota::detail::CoreApiTable *api,
                                      dota::PluginCallbacks *out_cb) {{
  return dota::PluginEntry(api, out_cb, k{Name});
}}
'''

TEST_TEMPLATE = r'''// Scenario test for the `{name}` scaffold (SAM-130, `just new-plugin`).
// Included into fentanyl_sdk_tests.cpp at the SAM-130 marker: shares its
// CHECK, HostBindings, PopAllOrders and the dota::scenario DSL. Proves the
// scaffold contract: Think defers the order (no verb outside Orders phase),
// Orders emits exactly one AttackTarget at the nearest enemy hero.
#include "../plugins/{name}.cpp"
#include "scenario_dsl.hpp"

bool RunScenario{Name}(const HostBindings &host,
                       const dota::detail::CoreApiTable *api) {{
  std::printf("[Scenario] {name} (new-plugin scaffold smoke)...\n");
  const auto saved_phase = dota::PhaseBeacon::Current();
  dota::scenario::Scenario sc(host);
  sc.Hero(dota::HeroId::Lion)
      .At(0.0f, 0.0f)
      .Mana(600.0f)
      .Enemy(dota::HeroId::Axe)
      .EnemyAt(420.0f, 0.0f)
      .Run(dota::scenario::Ticks(1));

  dota::Plugin<{Name}> desc{{.name = "{name}", .lane_weight = 1}};
  dota::PluginCallbacks cb{{}};
  CHECK(desc.Register(api, &cb));
  CHECK(cb.instance != nullptr);
  CHECK(cb.OnLoad(cb.instance));
  auto *plug = static_cast<{Name} *>(cb.instance);

  dota::PhaseBeacon::SetCurrent(dota::TickPhase::Think);
  api->Hook_Publish(Topic::OnUpdate, nullptr, 0);
  CHECK(sc.ExpectNoOrder());
  CHECK(plug->PendingSize() == 1);

  dota::PhaseBeacon::SetCurrent(dota::TickPhase::Orders);
  api->Hook_Publish(Topic::OnUpdate, nullptr, 0);
  CHECK(sc.ExpectOrder(dota::Enum::UnitOrder::AttackTarget,
                       dota::Handle{{sc.EnemyRaw()}}));

  cb.OnUnload(cb.instance);
  dota::PhaseBeacon::SetCurrent(saved_phase);
  std::printf("[Scenario] {name} PASSED\n");
  return true;
}}
'''


def camel(name):
    return "".join(w[:1].upper() + w[1:] for w in name.split("_"))


STYLE_SNIPPETS = {
    "think":
        "// Style think (Y-03): одна функция на тик. Логика — в Think(),\n"
        "// приказы — только в Orders(); больше трёх bool-флагов — это Chart.\n",
    "script":
        "// Style script (Y-03/A-01): dota::Script combo; + EnsureRunning(Run(..))\n"
        "// в Think и Tick() в Orders; выгрузка — Stop полем; ручных Step()/Cancel()\n"
        "// и StopToken нет — ими владеет поле.\n",
    "on":
        "// Style on (Y-03/A-08): dota::On<ev::Killed, &Name::OnKill> kills{};\n"
        "// политики All/Latest/Up<N>/Merge/Batch; фильтр — Enemy()/Where().\n",
    "chart":
        "// Style chart (Y-08): fn::chart::Chart над static constexpr StateDesc/TransDesc;\n"
        "// события — fn::TypeId<Ev>(), Tick из OnUpdate, Validate() в OnLoad.\n",
    "tree":
        "// Style tree (Y-09): fn::bt::Tree над static constexpr NodeDesc;\n"
        "// Sequence/Selector/Parallel + Decorator, Tick(0, ctx, now, dt) из OnUpdate.\n",
    "rx":
        "// Style rx (Y-07): dota::rx::Computed + dota::forms::Effect;\n"
        "// тело читает сигналы, приказы внутри запрещены типом; Poll в фазе действий.\n",
    "systems":
        "// Style systems (Y-16): dota::sys — объявленный доступ fn::Read<>/Write<>;\n"
        "// фильтры Changed/Added/Removed, порядок Before/After.\n",
    "elm":
        "// Style elm (Y-13): dota::forms::Elm<State, Msg, Cmd> с чистой Update;\n"
        "// Dispatch в тике, Execute(exec) — на игровом потоке; детерминировано на записи.\n",
    "actor":
        "// Style actor (Y-14): dota::forms::ActorTable<Key, Msg, Handler>;\n"
        "// Send в событие, Pump(max) в тике; виртуалы создаются первым сообщением.\n",
    "rules":
        "// Style rules (Y-11): dota::mind::RuleSet<F, R, N>;\n"
        "// DeclareFact/SetFact в тике, AddRule(id, conds, prio), Poll(fire) на фронт.\n",
}


def main(argv):
    # SAM-212: обе формы флага (docs/choose-style.md обещает пробел):
    # `--style=on` и `--style on`.
    args = []
    style = None
    style_missing_value = False
    it = iter(argv[1:])
    for a in it:
        if a.startswith("--style="):
            style = a[len("--style="):]
        elif a == "--style":
            try:
                style = next(it)
            except StopIteration:
                style_missing_value = True
        else:
            args.append(a)
    if (len(args) != 1 or not re.fullmatch(r"[a-z][a-z0-9_]{0,30}", args[0])
            or style_missing_value):
        print("usage: new_plugin.py <name> [--style <style>|--style=<style>]",
              file=sys.stderr)
        print("  styles: think|script|on|chart|tree|rx|systems|elm|actor|rules"
              "   (name: [a-z][a-z0-9_]*)",
              file=sys.stderr)
        return 2
    if style is not None and style not in STYLE_SNIPPETS:
        print("new-plugin FAIL: unknown style '%s' (see docs/choose-style.md)" %
              style, file=sys.stderr)
        return 2
    name = args[0]
    struct = camel(name)
    plug = ROOT / "plugins" / (name + ".cpp")
    test = ROOT / "tests" / ("scenario_" + name + ".cpp")
    if plug.exists() or test.exists():
        print("new-plugin FAIL: %s or %s already exists" % (plug, test),
              file=sys.stderr)
        return 1
    if not TEST_CPP.exists():
        print("new-plugin FAIL: %s not found" % TEST_CPP, file=sys.stderr)
        return 1

    plug_text = PLUGIN_TEMPLATE.format(name=name, Name=struct)
    if style is not None:
        # SAM-212: заготовка стиля для `f3n new --style` — данные, не код:
        # комментарий поверх доказанного шаблона, сборка не меняется.
        plug_text += ("\n// SAM-212 `--style=%s` (выбор: docs/choose-style.md).\n%s" %
                      (style, STYLE_SNIPPETS[style]))
    plug.write_text(plug_text, encoding="utf-8")
    test.write_text(TEST_TEMPLATE.format(name=name, Name=struct),
                    encoding="utf-8")

    text = TEST_CPP.read_text(encoding="utf-8")
    if INCLUDE_MARK not in text or CALL_MARK not in text:
        plug.unlink()
        test.unlink()
        print("new-plugin FAIL: SAM-130 markers missing in %s" % TEST_CPP,
              file=sys.stderr)
        return 1
    include_line = '#include "scenario_%s.cpp"' % name
    if include_line not in text:
        text = text.replace(INCLUDE_MARK,
                            INCLUDE_MARK + "\n" + include_line, 1)
    call_line = "  ok = ok && RunScenario%s(host, api);" % struct
    if call_line not in text:
        text = text.replace(CALL_MARK, CALL_MARK + "\n" + call_line, 1)
    TEST_CPP.write_text(text, encoding="utf-8")

    print("new-plugin: plugins/%s.cpp + tests/scenario_%s.cpp "
          "(BUCK: plugins glob, no edit; test wired at SAM-130 markers)" %
          (name, name))
    print("next: just build-plugins && just test")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
