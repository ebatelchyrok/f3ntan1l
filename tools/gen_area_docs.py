#!/usr/bin/env python3
"""SAM-232 (plan v3 B5-7): catalog pages for combat & items areas.

Generates docs/areas/*.md + docs/areas/README.md from the AREAS table below.
No live game data, no KV parsing: the table pins the covered verbs, their
headers, the data source and the tests; pages never invent offsets.

Usage:
  python3 tools/gen_area_docs.py --gen    # write pages
  python3 tools/gen_area_docs.py --check  # fail when a page is stale
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "docs" / "areas"

# id, title, plan line, covered[(verb, header)], missing, data source,
# tests, owner-check notes.
AREAS = [
    dict(id="24.5", slug="builds", title="Сборки и прокачка",
         plan="Next по профилю; покупка и прокачка только по выбору пользователя.",
         covered=[("build::NextBuy", "dota/build.hpp"),
                  ("build::BuildCost", "dota/build.hpp"),
                  ("Shop::ItemCost/CanPurchase", "dota/player_economy.hpp"),
                  ("host_data::RecipesFor", "dota/data_host.hpp")],
         missing=["выбор профиля — на стороне пользователя (меню/Config), SDK даёт только NextBuy по переданному списку"],
         data="цены и рецепты из host_data (игровая БД), золото CPlayer, флаг дальней покупки — верб",
         tests="RunSuiteSam232 §24.5 (MockWorld) + record 24.5",
         owner=[]),
    dict(id="24.6", slug="inventory", title="Инвентарь, рюкзак, тайник, нейтральные предметы",
         plan="где лежит предмет, сколько до сборки; inv::Swap с учётом штрафа рюкзака.",
         covered=[("inv::CanSwap/Swap", "dota/fight_items.hpp"),
                  ("CItem::Slot/InBackpack/InStash/IsNeutralSlot", "dota/entities.hpp"),
                  ("CItem::MoveToSlot/TakeFromStash", "dota/entities.hpp"),
                  ("CNPC::SwapItems/GetItemInSlot", "dota/entities.hpp"),
                  ("host_data::NeutralTier", "dota/data_host.hpp")],
         missing=["авто-раскладка по профилю — решает пользовательский плагин поверх Swap"],
         data="слоты — вербы; нейтральный тир — host_data; кулдаун перемещения — верб",
         tests="RunSuiteSam232 §24.6 (MockWorld) + record 24.6",
         owner=["тайминг дропа нейтральных предметов — живая игра [owner-check]"]),
    dict(id="24.11", slug="fights", title="Драки и выбор целей",
         plan="g.Heroes().Enemy().InRange(1200_u).By(fight::Threat); не тратить ульт на иллюзию.",
         covered=[("fight::Threat/Value", "dota/fight_items.hpp"),
                  ("combat::SelectTarget", "dota/combat.hpp"),
                  ("targeting::BestTarget", "dota/targeting.hpp"),
                  ("damage::EvalDamageInstance", "dota/damage.hpp"),
                  ("clones::KindOf", "dota/battlefield.hpp")],
         missing=[],
         data="здоровье/мана/кулдауны/позиции — вербы; иммунитеты/иллюзии — состояния юнита (Threat даёт им 0)",
         tests="RunSuiteSam232 §24.11 (MockWorld) + record 24.11",
         owner=["старт драки по звукам/частицам без сущностей — живая игра [owner-check]"]),
    dict(id="24.12", slug="combos", title="Способности и предметы в бою",
         plan="какие комбо доступны сейчас; цепочка контроля по длительности.",
         covered=[("combo::PlanCombo/CommitCombo", "dota/combo.hpp"),
                  ("combo::ReadyCount", "dota/combo.hpp"),
                  ("CAbility::State/JudgeOn/Cast*", "dota/entities.hpp"),
                  ("combat::TryPopLinkens", "dota/combat.hpp")],
         missing=["Then-цепочка в стиле Plan(me).Then(..) — синтаксический сахар, покрыт PlanCombo по пулу приоритетов",
                  "учёт цели/дистанции и суммарной маны пула — только PlanCombo; ReadyCount — быстрая оценка готовности без цели"],
         data="KV-значения через ability_values (Special), кулдауны/заряды — вербы",
         tests="RunSuiteSam232 §24.12 (MockWorld) + record 24.12",
         owner=[]),
    dict(id="24.13", slug="dodge", title="Уклонения и disjoint",
         plan="угрозы, попадающие за 500_ms; не тратить средство на безвредный снаряд.",
         covered=[("dodge::IncomingCount/WorthDodging", "dota/fight_items.hpp"),
                  ("Projectiles::IncomingToStream", "dota/prediction.hpp"),
                  ("AttackTracker::IncomingAttacksOnStream", "dota/prediction.hpp")],
         missing=["выбор средства (Blink/Manta/движение) — решает пользовательский плагин"],
         data="снаряды/атаки — вербы; порог вредности — аргумент вызывающей стороны",
         tests="RunSuiteSam232 §24.13 (MockWorld) + record 24.13",
         owner=["урон снарядов модовых способностей — живая игра [owner-check]"]),
    dict(id="24.14", slug="kite", title="Кайт и orb walk",
         plan="цикл атака-движение без сбития замаха.",
         covered=[("combat::Orbwalker", "dota/combat.hpp"),
                  ("attack::CycleOf/LandsAfter", "dota/battlefield.hpp")],
         missing=[],
         data="точка/интервал/снаряд — вербы + db::HeroSpec фолбэки",
         tests="RunSuiteSam232 §24.14 (MockWorld) + record 24.14",
         owner=[]),
    dict(id="24.15", slug="micro", title="Микро иллюзий и призывов",
         plan="g.Units().Controlled().Illusions(); приказы группам.",
         covered=[("micro::IsControlledBy", "dota/fight_items.hpp"),
                  ("clones::KindOf/OutgoingFactor/IncomingFactor", "dota/battlefield.hpp"),
                  ("awareness::IsConfirmedRealHero", "dota/awareness.hpp"),
                  ("UnitStream фильтры", "dota/query.hpp")],
         missing=["перечисление «все подконтрольные» — через UnitStream + IsControlledBy, одним запросом нет"],
         data="флаги иллюзии/клона/призыва — вербы; хозяин — Entity_GetOwner",
         tests="RunSuiteSam232 §24.15 (MockWorld) + record 24.15",
         owner=["владелец юнита в живой игре сверх MockWorld — поведение то же [owner-check]"]),
    dict(id="24.24", slug="survival", title="Лечение и выживание",
         plan="проживу ли 2_s под этим уроном; подсказка «пей сейчас» по прогнозу.",
         covered=[("HealthPrediction::IncomingDamage/PredictHP", "dota/prediction.hpp"),
                  ("survive::WillSurvive", "dota/fight_items.hpp"),
                  ("threat::EvalThreat", "dota/threat.hpp"),
                  ("ItemOf::Bottle/FaerieFire расходники", "dota/generated/items/*.gen.hpp")],
         missing=["подсказка «пей сейчас» — решение пользовательского плагина поверх PredictHP/WillSurvive, в SDK только запрос"],
         data="здоровье/реген — вербы; входящий урон — HealthPred + трекеры",
         tests="RunSuiteSam232 §24.24 (MockWorld) + record 24.24",
         owner=[]),
    dict(id="24.25", slug="hero-mechanics", title="Особые механики героев",
         plan="сферы Invoker, формы, заряды; me.Hero<invoker::Hero>().Orbs().",
         covered=[("heroes::Lion/Invoker пакеты", "dota/generated/heroes/*.gen.hpp"),
                  ("HeroOf::kHeroId", "dota/hero_base.hpp"),
                  ("CNPC::GetAbility", "dota/entities.hpp"),
                  ("host_data::FindHero", "dota/data_host.hpp")],
         missing=["Orbs() как отдельный метод — пакеты дают способности сфер, комбинацию собирает плагин"],
         data="значения — KV через ability_values; состояния — вербы",
         tests="RunSuiteSam232 §24.25 (MockWorld) + record 24.25",
         owner=["значения новых героев после патча — пост-патч ранбук [owner-check]"]),
    dict(id="24.26", slug="talents", title="Таланты, аспекты, врождённые способности",
         plan="me.Talent<..>(), me.Facet(); пересчёт значений с учётом талантов.",
         covered=[("CHero::TalentIsLearned", "dota/entities.hpp"),
                  ("CHero::Facets/GetFacetID", "dota/entities.hpp"),
                  ("talent::TalentBonusesFor", "dota/talent_bonus.hpp"),
                  ("host_data::TalentsFor/FacetsFor", "dota/data_host.hpp"),
                  ("host_data::FindAbility", "dota/data_host.hpp"),
                  ("db::AbilitySpec::is_innate", "dota/generated/game_database_spec.gen.hpp")],
         missing=[],
         data="таланты/аспекты — host_data (игровая БД); выученность — верб; врождённость — флаг AbilitySpec::is_innate",
         tests="RunSuiteSam232 §24.26 (MockWorld) + record 24.26",
         owner=[]),
    dict(id="24.27", slug="invisibility", title="Невидимость",
         plan="вероятная позиция невидимого врага; Dust/Sentry по kCapOrders.",
         covered=[("awareness::LastSeen/EstimatedCooldown", "dota/awareness.hpp"),
                  ("vision::TrueSightAt/ObservedAt", "dota/battlefield.hpp"),
                  ("ItemOf::Dust/WardSentry касты", "dota/generated/items/*.gen.hpp")],
         missing=["точная позиция без детекшена — только Belief, не факт"],
         data="последние виденные — awareness; зоны обнаружения — вербы вардов",
         tests="RunSuiteSam232 §24.27 (MockWorld) + record 24.27",
         owner=["точность Belief-позиции — живая игра [owner-check]"]),
    dict(id="24.28", slug="auras", title="Ауры",
         plan="кто под чьей аурой; круг радиуса на земле.",
         covered=[("CModifier::IsAura/AuraOwner", "dota/entities.hpp"),
                  ("vscript::GetAuraRadius/SearchTeam", "dota/vscript_entities.hpp")],
         missing=["суммарный эффект аур на юнита — нет перечисления модификаторов юнита одним вербом",
                  "выход из-под ауры — правило на стороне плагина (события ModifierAdded/Removed — вербы)"],
         data="радиусы/флаги — вербы модификаторов; источники — AuraOwner",
         tests="RunSuiteSam232 §24.28 (MockWorld) + record 24.28",
         owner=[]),
]


def page(area) -> str:
    cov = "\n".join(f"| {v} | есть | `{h}` |" for v, h in area["covered"])
    cov = cov or "| — | нет | — |"
    miss = "\n".join(f"- {m}" for m in area["missing"]) or "- нет"
    own = "\n".join(f"- {o}" for o in area["owner"]) or "- нет"
    return f"""# {area['id']}. {area['title']}

Источник: `docs/plan_v3.md` §{area['id']}. План: {area['plan']}

## Покрытие: есть / нет

| Глагол / запрос | Статус | Где |
|---|---|---|
{cov}

Не покрыто:
{miss}

## Откуда данные

{area['data']}. Никаких захардкоженных RVA/смещений/констант механики:
адреса — через PE-паттерны и SchemaSystem_001, сущности — через
compile-time FNV-1a enum-идентификаторы.

## Тесты

{area['tests']} в `tests/fentanyl_sdk_tests.cpp` (сценарий MockWorld +
record-тест на codec-записи).

## [owner-check]

{own}
"""


def index_page() -> str:
    rows = "\n".join(
        f"| {a['id']} | [{a['title']}]({a['id']}-{a['slug']}.md) | {len(a['covered'])} / {len(a['missing'])} |"
        for a in AREAS)
    return f"""# Каталог областей «бой и предметы» (B5-7)

Области `docs/plan_v3.md` §24.5, §24.6, §24.11–24.15, §24.24–24.28.
Страницы сгенерированы `python3 tools/gen_area_docs.py --gen`, руками не править.

| Область | Страница | Покрыто / нет |
|---|---|---|
{rows}
"""


def wanted() -> dict[str, str]:
    files = {f"{a['id']}-{a['slug']}.md": page(a) for a in AREAS}
    files["README.md"] = index_page()
    return files


# Symbols quoted in `covered` must really exist: the head verb (before the
# first '/' or space) and its same-namespace siblings after '/' are looked
# up in the header (glob-aware). Descriptive words are skipped, not the
# quoted verbs. Keeps pages from claiming coverage that is not there.
_SYMBOL_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
_SKIP_SYMBOLS = frozenset({"host_data"})


def covered_symbols(verb: str) -> list[str]:
    return [t for t in _SYMBOL_RE.findall(verb)
            if len(t) >= 4 and t not in _SKIP_SYMBOLS]


def header_files(header: str) -> list[Path]:
    if "*" in header:
        return sorted((ROOT / "sdk" / "include").glob(header))
    p = ROOT / "sdk" / "include" / header
    return [p] if p.is_file() else []


def check_refs() -> list[str]:
    errs: list[str] = []
    tests = ROOT / "tests" / "fentanyl_sdk_tests.cpp"
    tests_text = tests.read_text(encoding="utf-8") if tests.is_file() else ""
    if "RunSuiteSam232" not in tests_text:
        errs.append("tests: RunSuiteSam232 not found in tests/fentanyl_sdk_tests.cpp")
    for a in AREAS:
        if f"// {a['id']}." not in tests_text:
            errs.append(f"tests: no MockWorld block for area {a['id']}")
        for verb, header in a["covered"]:
            files = header_files(header)
            if not files:
                errs.append(f"area {a['id']}: header {header} matches no file")
                continue
            texts = [f.read_text(encoding="utf-8", errors="replace") for f in files]
            for sym in covered_symbols(verb):
                if not any(sym in t for t in texts):
                    errs.append(f"area {a['id']}: {sym!r} ({verb}) not in {header}")
    return errs


def main(argv: list[str]) -> int:
    mode = argv[1] if len(argv) > 1 else "--gen"
    files = wanted()
    if mode == "--gen":
        OUT.mkdir(parents=True, exist_ok=True)
        for name, text in files.items():
            (OUT / name).write_text(text, encoding="utf-8")
        print(f"wrote {len(files)} pages to {OUT}")
        return 0
    if mode == "--check":
        bad = [n for n, t in files.items()
               if not (OUT / n).is_file() or (OUT / n).read_text(encoding="utf-8") != t]
        if bad:
            print(f"stale area pages: {', '.join(bad)}; run --gen")
            return 1
        ref_errs = check_refs()
        if ref_errs:
            print("stale area refs:")
            for e in ref_errs:
                print(f"  - {e}")
            return 1
        print(f"ok areas: {len(files)} pages current, verbs and tests resolve")
        return 0
    print("usage: gen_area_docs.py --gen | --check")
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
