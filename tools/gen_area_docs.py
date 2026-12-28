#!/usr/bin/env python3
"""SAM-232 + SAM-238 + SAM-244 + SAM-246 + SAM-247 (plan v3 B5-7..B5-11):
catalog pages for the 40 Dota 2 areas and the catalog completeness gate (O-27).

Generates docs/areas/*.md + docs/areas/README.md from the AREAS table below.
No live game data, no KV parsing: the table pins the covered verbs, their
headers, the data source and the tests; pages never invent offsets.

Completeness gate (B5-11, O-27): every area §24.N from docs/plan_v3.md has a
page, a MockWorld scenario block, a record test call, and every gap carries
an explicit "не делаем, потому что..." reason. CI runs `just areas-check`
and publishes build/areas-coverage.{json,md}.

Usage:
  python3 tools/gen_area_docs.py --gen    # write pages
  python3 tools/gen_area_docs.py --check [--report-out F] [--markdown-out F]
  python3 tools/gen_area_docs.py --self-test  # QA: missing page/test/reason fails
"""

from __future__ import annotations

import json
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "docs" / "areas"

# id, title, plan line, covered[(verb, header)], missing, data source,
# tests, owner-check notes.
AREAS_COMBAT = [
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

# SAM-238 (plan v3 B5-8): map & farm areas 24.1-24.4/24.7-24.9/24.16-24.17/
# 24.19/24.22. Same eight parts, same page shape as AREAS_COMBAT.
AREAS_MAPFARM = [
    dict(id="24.1", slug="lane", title="Линия и эквилибриум",
         plan="фронт линии, точка встречи волн; агро/деагро (kCapOrders).",
         covered=[("lane::WavesStream/PredictClash", "dota/clash.hpp"),
                  ("lane::Meet/Equilibrium", "dota/map_farm.hpp"),
                  ("Aggro::TriggerCreepAggro/DropTowerAggro", "dota/prediction.hpp"),
                  ("LaneCreeps", "dota/query.hpp")],
         missing=["фраза g.Units().Creeps().Lane(Lane::Mid) — фильтра Lane на UnitStream нет, отбор по lane::WavesStream(lane) + IsLaneCreep",
                  "Meet при отсутствии волн/API возвращает Vector{} (origin) — валидность смотреть в lane::Equilibrium(lane).is_valid"],
         data="волны — Lane_GetWaves/Lane_PredictClash; крипы — Entities::LaneCreeps; агро — ордера AttackTarget",
         tests="RunSuiteSam238 §24.1 (MockWorld) + record 24.1",
         owner=["события WaveSpawned/LaneFrontMoved — подписки нет, только опрос волн [owner-check]"]),
    dict(id="24.2", slug="lasthit", title="Ласт-хиты и денаи",
         plan="крипы, умирающие в окне атаки; момент добивания без сбития замаха.",
         covered=[("farm::BestLastHit", "dota/farm.hpp"),
                  ("attack::KillWindow", "dota/map_farm.hpp"),
                  ("attack::CycleOf/LandsAfter", "dota/battlefield.hpp"),
                  ("HealthPrediction::CanKillWithAttack/OptimalAttackWaitTime/CanLastHitAfterTowerHit", "dota/prediction.hpp"),
                  ("damage::Predict", "dota/damage.hpp")],
         missing=["окно смерти как кольцо выборок — KillWindow даёт точечную оценку с доверием, распределение ведёт плагин",
                  "успех KillWindow — доверие 0.9, а не 1.0: урон ожидаемый (крит/блок/броня — роллы); отрицательный sentinel OptimalAttackWaitTime — доверие 0"],
         data="здоровье/урон/фаза атаки — вербы; броня/блок/крит — damage::Predict",
         tests="RunSuiteSam238 §24.2 (MockWorld) + record 24.2",
         owner=["фаза атаки и скорость снарядов новых способностей — живая игра [owner-check]"]),
    dict(id="24.3", slug="farm", title="Фарм",
         plan="лагеря, их ценность, безопасность; маршрут как задача O-18.",
         covered=[("farm::SafeFarmSpot", "dota/farm.hpp"),
                  ("Camps::AllStream/NearestUnclear/InRadiusStream", "dota/world_objects.hpp"),
                  ("World::IsPositionSafeForFarming/EnemyHeroesNearCount", "dota/query.hpp"),
                  ("monitors::GetNeutralCampsStream", "dota/monitors.hpp"),
                  ("nav::Eta", "dota/nav.hpp")],
         missing=["фраза Camps().Reachable(me).By(Value/Eta) — композиция SafeFarmSpot + Eta вручную, планировщик на плагине (O-18)",
                  "золото в минуту по маршруту — GoldBountyMin/Max по крипам, готового GPM-прогноза лагеря нет"],
         data="лагеря — Camp_GetBoxes/Monitors_GetNeutralCamps; безопасность — башни/герои/телепорты; ценность — GoldBounty вербы",
         tests="RunSuiteSam238 §24.3 (MockWorld) + record 24.3",
         owner=["ценность лагерей после патчей баланса — цифры из дампа, пост-патч ранбук [owner-check]"]),
    dict(id="24.4", slug="stack", title="Стаки и пуллы",
         plan="окно стака лагеря, время подхода, двойной стак.",
         covered=[("GameRules::IsInStackPullWindow/MinutePhase", "dota/query.hpp"),
                  ("mapobj::NextWindowIn/WindowOpen", "dota/battlefield.hpp"),
                  ("stack::PullTime", "dota/map_farm.hpp"),
                  ("monitors::GetNeutralCampsStream", "dota/monitors.hpp")],
         missing=["обратный отсчёт до окна одним вызовом — PullTime даёт время подхода, окно — NextWindowIn/MinutePhase парой",
                  "двойной стак — второе окно считает плагин",
                  "точка пулла/спот отвода — PullTime меряет до Center() лагеря; мёртвый/неподвижный/без позиции — доверие 0"],
         data="минутная фаза — GameRules_GetDOTATime; лагеря — Monitors_GetNeutralCamps/Camp_GetBoxes",
         tests="RunSuiteSam238 §24.4 (MockWorld) + record 24.4",
         owner=["секунды окна стака и точка подхода каждого лагеря — живая игра [owner-check]"]),
    dict(id="24.7", slug="courier", title="Курьер",
         plan="позиция и состояние курьера, доставка, возврат.",
         covered=[("CCourier::State/IsFlying/RespawnRemaining/DeliverItems/ReturnToBase", "dota/player_economy.hpp"),
                  ("Couriers::AlliedStream/Local", "dota/player_economy.hpp"),
                  ("courier::DeliveryEta", "dota/map_farm.hpp"),
                  ("nav::Eta", "dota/nav.hpp")],
         missing=["умная отмена доставки при угрозе — решение плагина поверх DeliveryEta + IsPositionSafeForFarming",
                  "мёртвый курьер — DeliveryEta с доверием 0 и сырым значением RespawnRemaining; неподвижный/без позиции — доверие 0"],
         data="состояние — Courier_GetState/Courier_GetRespawnTime; владелец — m_hOwnerEntity",
         tests="RunSuiteSam238 §24.7 (MockWorld) + record 24.7",
         owner=["время доставки с учётом блокеров пути — живая игра [owner-check]"]),
    dict(id="24.8", slug="vision", title="Обзор и варды",
         plan="свои варды, непокрытые зоны, лучшие точки.",
         covered=[("CWard::VisionRadius/TrueSightRadius", "dota/world_objects.hpp"),
                  ("vision::TrueSightAt/ObservedAt/CoveredByWard", "dota/battlefield.hpp"),
                  ("map_aware::WardSpot", "dota/map_aware.hpp"),
                  ("World::WardSpots", "dota/map_data.hpp")],
         missing=["посчитанные точки варда — WardSpot эвристика без базы спотов (UNVERIFIED), готовый набор — map_data::kWardSpots",
                  "девард — приказ AttackTarget по варду, отдельного глагола нет"],
         data="варды — World_GetWards; обзор героев — DayVision/NightVision; статичные точки — VPK-таблица",
         tests="RunSuiteSam238 §24.8 (MockWorld) + record 24.8",
         owner=["известные вражеские варды — признаки в живой игре [owner-check]"]),
    dict(id="24.9", slug="awareness", title="Осведомлённость",
         plan="последнее место врага, время пропажи; только чтение.",
         covered=[("awareness::LastSeen/EstimatedCooldown/IsConfirmedRealHero/IsSuspectedIllusion", "dota/awareness.hpp"),
                  ("World::EnemyHeroesNearCount", "dota/query.hpp"),
                  ("map_aware::PathDanger", "dota/map_aware.hpp")],
         missing=["фраза g.Enemies().Missing().Since(10_s) — комбинация Where(IsDormant) + LastSeen, готового запроса нет",
                  "тепловая карта позиций — убеждения хоста, в SDK только LastSeen + max_reach_radius"],
         data="последние виденные — awareness-сервис хоста; пропавшие — Dormant-флаг + LastSeen",
         tests="RunSuiteSam238 §24.9 (MockWorld) + record 24.9",
         owner=["калибровка вероятности присутствия в зоне — живая игра [owner-check]"]),
    dict(id="24.16", slug="roshan", title="Рошан, Терзатель, строения",
         plan="статус Рошана, окна респауна, здоровье строений, глиф.",
         covered=[("monitors::GetRoshanStatus", "dota/monitors.hpp"),
                  ("timers::Timers::Next", "dota/timers.hpp"),
                  ("Entities::Towers/Buildings", "dota/query.hpp"),
                  ("CTormentor", "dota/world_objects.hpp"),
                  ("TeamActions::UseGlyph/CanUseGlyph", "dota/player_economy.hpp")],
         missing=["оценка времени убийства командой — считает плагин (EffectiveHP + damage::TimeToKill)",
                  "max-окно респауна — поле статуса, отдельного верба нет"],
         data="рошан — Monitors_GetRoshanStatus; строения — World_GetTowers/World_GetBuildings; глиф — TeamActions",
         tests="RunSuiteSam238 §24.16 (MockWorld) + record 24.16",
         owner=["кулдаун глифа и точные окна респауна — живая игра [owner-check]"]),
    dict(id="24.17", slug="runes", title="Руны",
         plan="время, места, кто успеет первым; подбор и бутылка.",
         covered=[("runes::Next", "dota/map_farm.hpp"),
                  ("map_aware::NextObjective", "dota/map_aware.hpp"),
                  ("CRune::Type/Pos", "dota/world_objects.hpp"),
                  ("GameRules::NextBountyRuneIn/NextPowerRuneIn/NextWisdomIn/NextLotusIn", "dota/query.hpp"),
                  ("CNPC::PickUpRune", "dota/entities.hpp")],
         missing=["кто успеет первым — сравнение Eta обеих сторон вручную, готового сравнения нет"],
         data="руны — World_GetRunes; таймеры — GameRules_GetDOTATime; бутылка — m_iStoredRuneType",
         tests="RunSuiteSam238 §24.17 (MockWorld) + record 24.17",
         owner=["цикл типов силовых рун и точки лотоса — живая игра [owner-check]"]),
    dict(id="24.19", slug="timers", title="Таймеры",
         plan="все игровые таймеры и свои отметки; приказов нет.",
         covered=[("timers::Timers::Next", "dota/timers.hpp"),
                  ("GameRules::MinutePhase/GetGameTime/TimeOfDay", "dota/query.hpp"),
                  ("fn::timers::AfterGame/Timer", "fn/timers.hpp")],
         missing=["фраза fn::timeline::Next(10_s) — композиция Timers::Next по тегам; свои отметки — fn::timers::AfterGame",
                  "респаун лагерей отдельным таймером — минутная фаза + окна, верба нет"],
         data="руны/ночь/рошан — GameRules + monitors::GetRoshanStatus; аванпост/тормент — sentinel Duration{-1}",
         tests="RunSuiteSam238 §24.19 (MockWorld) + record 24.19",
         owner=["респаун нейтралов по минутной метке — живая игра [owner-check]"]),
    dict(id="24.22", slug="teleport", title="Телепорты",
         plan="свои и вражеские телепорты; лететь или нет.",
         covered=[("monitors::GetActiveTeleportsStream/GetActiveTeleportsInto", "dota/monitors.hpp"),
                  ("World::HasIncomingEnemyTeleportNear", "dota/query.hpp"),
                  ("nav::Eta", "dota/nav.hpp")],
         missing=["лучшая точка TP рядом с целью — решает плагин (Eta до кандидата + HasIncomingEnemyTeleportNear)",
                  "запрет отмены TP случайным движением (O-13) — правило order_rules на стороне плагина"],
         data="телепорты — Monitors_GetActiveTeleports; угроза точке — end_pos + Remaining",
         tests="RunSuiteSam238 §24.22 (MockWorld) + record 24.22",
         owner=["вражеские телепорты по частицам — детект тот же, задержка видна только вживую [owner-check]"]),
]

# SAM-244 (plan v3 B5-9): macro/draft/economy areas 24.10/24.18/24.20/24.21/
# 24.23. Same eight parts, same page shape as AREAS_COMBAT.
AREAS_MACRO = [
    dict(id="24.10", slug="gank", title="Ганки и ротации",
         plan="цели для ганка с оценкой успеха; маршрут в тумане; предупреждение о двойном Smoke.",
         covered=[("gank::EtaTo", "dota/macro_play.hpp"),
                  ("nav::Eta", "dota/nav.hpp"),
                  ("map_aware::PathDanger", "dota/map_aware.hpp"),
                  ("awareness::LastSeen", "dota/awareness.hpp"),
                  ("monitors::GetActiveTeleportsStream", "dota/monitors.hpp")],
         missing=["оценка успеха ганка — композиция EtaTo + LastSeen + PathDanger, решает планировщик плагина",
                  "предупреждение о двойном Smoke — правило на стороне плагина (отдельного верба нет)"],
         data="позиции — вербы; последнее место — awareness::LastSeen; угроза маршрута — PathDanger; ротации — Monitors_GetActiveTeleports",
         tests="RunSuiteSam244 §24.10 (MockWorld) + record 24.10",
         owner=["вероятность убийства при ротации — живая игра [owner-check]"]),
    dict(id="24.18", slug="death", title="Смерть и Buyback",
         plan="хватит ли золота после покупки; резерв под выкуп поздно в игре.",
         covered=[("death::KeepsBuyback", "dota/macro_play.hpp"),
                  ("CPlayer::ReliableGold/UnreliableGold/TotalGold/NetWorth", "dota/player_economy.hpp"),
                  ("CPlayer::BuybackCost/BuybackCooldown/BuybackSurplus/CanBuyback", "dota/player_economy.hpp"),
                  ("CPlayer::RespawnSeconds/RespawnRemaining", "dota/player_economy.hpp")],
         missing=["подсказка резерва золота — решение плагина поверх KeepsBuyback, в SDK только запрос",
                  "выкуп по решению пользователя — верб CPlayer::Buyback, автовыкуп запрещён"],
         data="золото/нетворс/выкуп — Player_GetEconomy; остаток респауна — m_flRespawnTime против GameTime",
         tests="RunSuiteSam244 §24.18 (MockWorld) + record 24.18",
         owner=["формула стоимости выкупа после патчей баланса — цифры из дампа [owner-check]"]),
    dict(id="24.20", slug="economy", title="Экономика",
         plan="разница сетей, прогноз; ценность убийства; потеря ненадёжного золота.",
         covered=[("economy::TeamNetWorth/Lead", "dota/macro_play.hpp"),
                  ("CPlayer::ReliableGold/UnreliableGold/TotalGold/NetWorth", "dota/player_economy.hpp"),
                  ("Players::AllStream/AlliesStream/EnemiesStream", "dota/player_economy.hpp")],
         missing=["график сетей с прогнозом — ведёт плагин поверх TeamNetWorth/Lead, в SDK только срез",
                  "оценка ценности убийства с учётом серии — считает плагин (Kills/Streak — вербы CPlayer)"],
         data="золото/нетворс — Player_GetEconomy/Player_GetAllEconomies; надёжность среза — EconomyDiagnostics",
         tests="RunSuiteSam244 §24.20 (MockWorld) + record 24.20",
         owner=["калибровка прогноза золота в минуту — живая игра [owner-check]"]),
    dict(id="24.21", slug="draft", title="Драфт",
         plan="сочетания и контрпики; состав без контроля; три пика с причинами.",
         covered=[("draft::SpecOf", "dota/macro_play.hpp"),
                  ("GameRules::HeroPickPhase/AllDraftPhase/IsPlayerDraft/PlayerDraftPhase", "dota/query.hpp"),
                  ("host_data::FindHero", "dota/data_host.hpp")],
         missing=["подсказка трёх пиков — решение плагина поверх SpecOf и фаз драфта, в SDK только данные",
                  "сетевая статистика сочетаний — только по kCapNet; выбор героя — только после подтверждения пользователем"],
         data="фазы драфта — C_DOTAGamerules через Schema_ReadField; статика героев — Data_FindHeroSpec",
         tests="RunSuiteSam244 §24.21 (MockWorld) + record 24.21",
         owner=["пики/баны конкретного режима в живой игре — [owner-check]"]),
    dict(id="24.23", slug="push", title="Пуш, сплит, оборона",
         plan="сколько времени до прихода защиты; таймер «уходи сейчас».",
         covered=[("push::DefendersNear", "dota/macro_play.hpp"),
                  ("Entities::Towers/Buildings", "dota/query.hpp"),
                  ("TeamActions::CanUseGlyph/UseGlyph", "dota/player_economy.hpp"),
                  ("World::EnemyHeroesNearCount/HasIncomingEnemyTeleportNear", "dota/query.hpp"),
                  ("GameRules::GlyphCooldown", "dota/query.hpp")],
         missing=["оценка безопасного окна пуша — считает плагин (DefendersNear + nav::Eta + PathDanger)",
                  "таймер «уходи сейчас» — правило на стороне плагина, в SDK только счётчик защитников"],
         data="строения — World_GetTowers/World_GetBuildings; глиф — GameRules_GetGlyphCooldown; угроза — телепорты/герои",
         tests="RunSuiteSam244 §24.23 (MockWorld) + record 24.23",
         owner=["урон строений и темп сноса под глифом — живая игра [owner-check]"]),
]


AREAS_SERVICE = [
    dict(
        id="24.29",
        slug="camera-ui",
        title="Камера и интерфейс",
        plan="положение камеры, выделение, открытые панели; проекция мировых координат на экран; камера двигается только как реакция на действие пользователя.",
        covered=[
            ("Camera::State/Position/Angles/Distance/Fov", "dota/engine_io.hpp"),
            ("Panorama::Visible/Bounds/Find/HudPanel", "dota/engine_io.hpp"),
            ("Players::Local().SelectedUnitsInto", "dota/player_economy.hpp"),
            ("Project::ToScreen", "dota/spaces.hpp"),
            ("view::OnScreen", "dota/service_play.hpp"),
        ],
        missing=[
            "`ev::SelectionChanged` — события нет: выделение читается опросом Players::Local().SelectedUnitsInto",
            "движение камеры — только по действию пользователя; Camera::SetDistance в живой игре требует Elevated и всё равно даёт NoteLiveDrop (fail-closed), обёртка не добавлена",
            "доводка камеры к событию по клавише — плагин читает Camera::Position/Angles и Input::WasKeyPressed, готового верба нет",
        ],
        data="камера — Camera_GetState; панели — Panorama_IsPanelVisible/Panorama_PanelRect/Panorama_Find; выделение — Player_GetSelectedUnits; экран — Render_WorldToScreen/Render_ScreenSize",
        tests="RunSuiteSam246 §24.29 (MockWorld) + record 24.29",
        owner=[
            "видимость панелей в живой игре (интерфейс движка) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.30",
        slug="settings-profiles",
        title="Настройки и профили",
        plan="профили игрока, настройки плагинов, профили под героя; активный профиль; типизированные настройки с проверкой и миграцией.",
        covered=[
            (
                "settings::Registry ActiveProfileName/ProfileCount/SetActiveProfile/SetActiveHero",
                "dota/settings_registry.hpp",
            ),
            (
                "settings::Registry StoreProfile/SubscribeChanges/ChangeGuard",
                "dota/settings_registry.hpp",
            ),
            ("fn::settings::Setting/RenamedFrom", "fn/settings.hpp"),
        ],
        missing=[
            "`ev::ProfileChanged` — глобального события нет: смена профиля/полей — Registry::SubscribeChanges (ChangeGuard — RAII-отписка)",
            "профили под героя: слот называет сам приёмник (hero:<число>, SetActiveHero/For); автосмена при пике — вызов SetActiveHero из обработчика драфта плагина",
            "типизированные настройки с проверкой и миграцией — fn::settings::Setting + RenamedFrom",
        ],
        data="профили и настройки — стековый реестр settings_registry.hpp (schema reflect, JSON settings.json, RenamedFrom); вербы хоста — только io/меню",
        tests="RunSuiteSam246 §24.30 (MockWorld) + record 24.30",
        owner=[
            "миграция реального settings.json пользователя — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.31",
        slug="notifications",
        title="Уведомления и оверлеи",
        plan="очередь уведомлений, приоритеты; что показано сейчас; отрисовка по kCapDraw; общий лимит частоты; одна лента вместо десяти окон.",
        covered=[
            ("notify::Feed/Push/Current/Prune", "dota/service_play.hpp"),
            ("notify::Toast/Countdown/World", "dota/service_play.hpp"),
            ("Render::CenteredNotification", "dota/services.hpp"),
            ("ui::Text/TextColored", "dota/ui_overlay.hpp"),
            ("ui::LayerHidden/LayerScope", "dota/ui_canvas.hpp"),
        ],
        missing=[
            "`fn::notify` из плана размещён как `dota::notify` в dota/service_play.hpp: fn-слою запрещено включать dota-типы (check_layers R1 — Vector/Duration), поведение то же",
            "события — свои: лента опрашивается notify::Current, подписок нет",
            "отрисовка — по kCapDraw через Render/ui (очередь хранит только данные и приоритеты)",
        ],
        data="очередь и лимит частоты — стековые Note[kFeedCap] без вербов; отрисовка — Render_*/ui::*",
        tests="RunSuiteSam246 §24.31 (MockWorld) + record 24.31",
        owner=["вид ленты в живой игре (раскладка оверлея) — живая игра [owner-check]"],
    ),
    dict(
        id="24.32",
        slug="pings-chat",
        title="Пинги и чат",
        plan="пинги союзников и сообщения чата; последний пинг по зоне; пинг или сообщение только по действию пользователя и с ограничением частоты; шаблоны сообщений.",
        covered=[
            ("feed::RecentChat/ChatLineEvent", "dota/engine_io.hpp"),
            ("Topic::OnChat", "dota/menu_and_callbacks.hpp"),
            ("chat::RateGate/Allow/Reset", "dota/service_play.hpp"),
            ("Chat::PrintClient", "dota/engine_io.hpp"),
            ("MiniMap::IsCursorOnMinimap", "dota/engine_io.hpp"),
        ],
        missing=[
            "`Chat::Say` и `MiniMap::Ping` отправляют данные другим игрокам (в живой игре отправка чата и вовсе UNVERIFIED/NoteLiveDrop) — новых обёрток нет по правилу безопасности задачи; вызов только из обработчика действия пользователя после chat::Allow",
            "`ev::PingReceived`/`ev::ChatMessage` — таких событий нет; входящий чат — Topics::OnChat (ChatLineEvent) + feed::RecentChat",
            "последний пинг по зоне — лента пингов не ведётся (пинг-события нет); историю пиков и зон ведёт плагин",
            "шаблоны сообщений — подстановка через fn::StrBuf на стороне плагина, готового шаблонизатора нет",
        ],
        data="чат — Events_CopyChat/OnChat; пинг — MiniMap_Ping только как явное действие пользователя; частота — chat::RateGate (стековый массив)",
        tests="RunSuiteSam246 §24.32 (MockWorld) + record 24.32",
        owner=[
            "входящие пинги союзников в живой игре (события/канал) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.33",
        slug="replays-stats",
        title="Реплеи и статистика",
        plan="записанные матчи и статистика игрока; запросы по времени и событию; перемотка, разметка, сравнение; те же правила на записи.",
        covered=[
            (
                "FlightRecorder Decision/RecordEvent/RecordOrder/OpenChain/RecentEntriesInto",
                "dota/reliability.hpp",
            ),
            ("FlightRecorder Plot/ChainInto", "dota/reliability.hpp"),
            ("RecRef", "dota/reliability.hpp"),
            ("CPlayer Kills/Deaths/Assists/LastHits", "dota/player_economy.hpp"),
            ("CPlayer TotalGold/NetWorth", "dota/player_economy.hpp"),
            ("Watchdog::LastElapsedUs", "dota/reliability.hpp"),
        ],
        missing=[
            "перемотка/разметка/сравнение записей — host-side fentanyl::replay (host/include/replay.hpp: ReplayPlayer/SeekToTick/StepForward/StepBack/CompareOutputs/DiffRuns) не доступен плагину: SDK-вербов на это нет; проверка кодека — record-тест 24.33",
            "события из записи как из живой игры — при проигрывании хост публикует те же топики; отдельного replay-API у плагина нет",
            "ИИ-сверка решений на записях — на стороне плагина поверх FlightRecorder/ChainInto",
        ],
        data="рекордер — Recorder_Log/Recorder_GetRecent/Recorder_DumpToFile; статистика — Player_GetEconomy/Team_GetStats; запись матча — host/include/replay.hpp (codec, только хост)",
        tests="RunSuiteSam246 §24.33 (MockWorld) + record 24.33",
        owner=[
            "воспроизведение записи в плагине (API хоста) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.34",
        slug="modes",
        title="Режимы и custom games",
        plan="текущий режим, правила режима, свои сущности custom game по схеме; поддерживается ли фича в режиме; манифест объявляет поддерживаемые режимы.",
        covered=[
            ("GameRules::Mode", "dota/query.hpp"),
            ("GameMode", "dota/types.hpp"),
            ("modes::Supports", "dota/service_play.hpp"),
            ("coff::ModeAllowsOrders/ValidateManifestModes", "dota/coff_caps.hpp"),
            (
                "fn::kModeAny/kModeMatch/kModeDemo/kModeSpectate/kModeTest",
                "fn/manifest.hpp",
            ),
            ("Topic::OnModeChanged/ModeChangedPayload", "dota/menu_and_callbacks.hpp"),
        ],
        missing=[
            "`ev::GameModeChanged` — события нет; смена режима хоста — Topic::OnModeChanged (ModeChangedPayload), смена игровой моды — опрос GameRules::Mode()",
            "custom games: свои сущности читаются тем же SchemaSystem_001/типизированными обёртками; отдельного реестра custom game в SDK нет",
            "автоотключение вне поддерживаемых режимов делает хост (DotaPluginModes → Suspended); плагин дублирует проверку modes::Supports для мягкого выхода",
        ],
        data="режим хоста — fn::kMode*/ModeChangedPayload; игровая мода — GameRules_GetGameMode; режимы манифеста — DotaPluginModes",
        tests="RunSuiteSam246 §24.34 (MockWorld) + record 24.34",
        owner=[
            "реальные GameMode custom games в живой игре — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.35",
        slug="training",
        title="Тренировка и песочница",
        plan="состояние демо-режима и сценарии; те же запросы, что в игре; MockWorld и сцены (U); проверка правил на сценах.",
        covered=[
            ("squad::Scenario", "dota/squad.hpp"),
            ("GameRules::Mode", "dota/query.hpp"),
            ("fn::kModeDemo/kModeTest", "fn/manifest.hpp"),
            ("Topic::OnGameStateChange", "dota/menu_and_callbacks.hpp"),
        ],
        missing=[
            "MockWorld — только тесты/хост (FentanylMock* в host), плагину недоступен; сценарии-тесты живут в tests/fentanyl_sdk_tests.cpp",
            "состояние демо-режима — GameRules::Mode() == Enum::GameMode::Demo и режим хоста fn::kModeDemo; отдельного верба «песочница» нет",
            "тренажёр уклонений с повтором сценария — плагин на squad::Scenario + обычный тик",
        ],
        data="режим — GameRules_GetGameMode/OnModeChanged; сценарии — squad::Scenario; тестовая сцена — MockWorld (host)",
        tests="RunSuiteSam246 §24.35 (MockWorld) + record 24.35",
        owner=["поведение демо-режима в живой игре — живая игра [owner-check]"],
    ),
    dict(
        id="24.36",
        slug="net-latency",
        title="Сеть и задержка",
        plan="пинг, потери, задержка приказа (g.Net().OrderLatency() — Estimate с доверием); поправка таймингов на задержку; предупреждение о высокой задержке для точных фич.",
        covered=[
            (
                "NetRef OrderLatency/OrderLatencyFor/Ping/Loss/TickRate/InterpWindow",
                "dota/net.hpp",
            ),
            ("net::WithLatency/HighLatency", "dota/service_play.hpp"),
            ("GetChannelStats", "dota/net.hpp"),
            ("fn::Estimate", "fn/estimate.hpp"),
            ("GameRules::GetPing", "dota/query.hpp"),
        ],
        missing=[
            "`ev::NetQualityChanged` — события нет: качество опрашивается через net::Ping/Loss/OrderLatency (Estimate с доверием); порог предупреждения передаёт вызывающая сторона",
            "живой GameRules::GetPing() (в моке константа 0.03) — мгновенный замер без доверия, в канон net::Ping() не входит; без сигнала хоста доверие 0",
            "индикатор качества сети с влиянием на точность — плагин рисует по Estimate; отдельного UI-верба нет",
        ],
        data="статистика канала — Net_GetChannelStats (latency/loss/time_connected/valid); оценки и поправка — net::*",
        tests="RunSuiteSam246 §24.36 (MockWorld) + record 24.36",
        owner=[
            "реальные latency/loss живого канала (сейчас Net_GetChannelStats live возвращает invalid) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.37",
        slug="patches",
        title="Патчи и версии",
        plan="версия игры, версия дампа, совместимость плагинов; затронут ли плагин патчем; f3n patch-day (O-23); плагины с проваленной проверкой помечаются.",
        covered=[
            (
                "patch::VerbDisabled/PluginAffected/BuildChanged",
                "dota/service_play.hpp",
            ),
            (
                "FindPatchDisabledReason/kPatchDisabledOldBuild/kPatchDisabledNewBuild",
                "dota/detail/patch_disabled_gen.hpp",
            ),
            (
                "kPatchDisabledVerbs/kPatchDisabledVerbCount",
                "dota/detail/patch_disabled_gen.hpp",
            ),
        ],
        missing=[
            "`ev::GamePatched` — события нет: хост применяет таблицу отключённых вербов при загрузке; плагин проверяет patch::PluginAffected/VerbDisabled",
            "`f3n patch-day` — CLI/хост-инструмент (tools/patch_day.py, just patch-day), в SDK не входит",
            "шлюз выпуска V: пометка плагина с проваленной проверкой — хост-часть; SDK даёт только таблицу отключённых вербов",
        ],
        data="таблица отключённых вербов — patch_disabled_gen.hpp (генератор tools/patch_day.py по IR-диффу); сборки — kPatchDisabledOldBuild/NewBuild",
        tests="RunSuiteSam246 §24.37 (MockWorld) + record 24.37",
        owner=[
            "совместимость с реальным патчем игры (IR-дифф) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.38",
        slug="accessibility",
        title="Доступность",
        plan="настройки доступности: цветовые схемы для дальтонизма, крупный текст, контраст каждого оверлея, звуковые подсказки таймера.",
        covered=[
            ("access::AccessSettings/ClampFontScale/FontSizePx", "dota/access.hpp"),
            ("access::ContrastRatio/MeetsContrast/EnsureContrast", "dota/access.hpp"),
            ("access::RemapForColorBlind/ColorBlind", "dota/access.hpp"),
            ("access::AdvanceFocus", "dota/access.hpp"),
            ("access::HintTimerKey/HintFocusKey/HintText", "dota/access.hpp"),
            ("locale::Resolve", "dota/locale.hpp"),
        ],
        missing=[
            "звуковой сигнал вместо визуального таймера — верба воспроизведения звука в SDK нет; таймер озвучивается подсказкой a11y.hint.timer через HintTimerKey/HintText (читалка хоста), сам звук — на стороне хоста/UI",
            "каждый оверлей проходит проверку контраста — правило плагина: MeetsContrast/EnsureContrast перед отрисовкой по kCapDraw; хост-гейта нет",
        ],
        data="настройки — AccessSettings; цвета/контраст — WCAG-расчёт в access.hpp; подсказки — locale/*.json (a11y.*) через locale::Resolve",
        tests="RunSuiteSam246 §24.38 (MockWorld) + record 24.38",
        owner=[
            "озвучивание подсказок читалкой в живой игре — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.39",
        slug="safety",
        title="Безопасность пользователя и честная игра",
        plan="Observe — плагины только читают и рисуют; аварийный выключатель приказов; приоритет Override у пользователя; обход античита вне границ проекта.",
        covered=[
            (
                "user::ControlMode/KillSwitch/EngageGlobal/ReleaseGlobal",
                "dota/user_panel.hpp",
            ),
            (
                "user::HaltPlugin/UnhaltPlugin/IsBlocked/ControlModeOf",
                "dota/user_panel.hpp",
            ),
            ("user::NoteObserve/IsObserved", "dota/user_panel.hpp"),
            ("Ticket::NoteObserveOnly/IsObserveOnly", "dota/ticket.hpp"),
            ("OrderTier::Override", "dota/order_pipeline.hpp"),
            ("orders::IsUnderManualOverride", "dota/orders.hpp"),
            ("safety::CanIssueOrders", "dota/service_play.hpp"),
        ],
        missing=[
            "обход античита не входит и не планируется: чтение состояния и типизированные приказы — граница SDK",
            "приоритет Override пользователя обеспечивает конвейер (UserGuard, orders::IsUnderManualOverride, OrderTier::Override); новых вербов нет",
            "отдельного события «нажат аварийный выключатель» нет — флаги KillSwitch читаются на тике; NoteUserGuard/UserGuardVerdict — через order_pipeline",
        ],
        data="режимы/выключатели — user::KillSwitch + Ticket::NoteObserveOnly; приказы — OrderTier::Override/UserGuard; гейт — safety::CanIssueOrders",
        tests="RunSuiteSam246 §24.39 (MockWorld) + record 24.39",
        owner=[
            "поведение аварийного выключателя в живой игре (клавиша хоста) — живая игра [owner-check]"
        ],
    ),
    dict(
        id="24.40",
        slug="other",
        title="Всё остальное",
        plan="любая механика вне списка — типизированный доступ через дамп и кодоген (D), события через общий конвейер (A), сырой доступ dota::raw по kCapRaw; пробелы каталога — в отчёт O-27.",
        covered=[
            ("raw::Available/Table", "dota/raw.hpp"),
            ("raw::Read/Write/Peek/Poke/Follow", "dota/raw.hpp"),
            ("raw::CallAt/VCall/VSlot", "dota/raw.hpp"),
            ("raw::FindPattern", "dota/raw.hpp"),
            ("raw::ledger::Count/At", "dota/raw.hpp"),
            ("coff::kCapRaw", "dota/coff_caps.hpp"),
            ("Topic::OnGameEventEx", "dota/menu_and_callbacks.hpp"),
        ],
        missing=[
            "каталог/кодоген полноты O-27 — f3n doctor и tools/codegen вне SDK; отсутствие обёртки — дефект каталога, а не повод для хардкода адресов",
            "dota::raw доступен только плагинам plugins/experimental/ и plugins/unsafe/ (check_layers R3) и требует kCapRaw в манифесте + выданный хостом бит",
            "общие кирпичи O-25 (Heroes/Units, On, Ticket, rules, KV, nav, ИИ) — новых механизмов не требуют, потому что всё уже есть",
        ],
        data="адреса — PE-паттерны + SchemaSystem_001 (Hash32 -> offset); сырой доступ — Mem_*Guarded/Unsafe_Guard/Pattern_Resolve; события — общий конвейер Topic",
        tests="RunSuiteSam246 §24.40 (MockWorld) + record 24.40",
        owner=["полнота каталога по реальному дампу (O-27) — живая игра [owner-check]"],
    ),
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

Не делаем, потому что (не покрыто в SDK):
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
    def rows(areas: list[dict]) -> str:
        return "\n".join(
            f"| {a['id']} | [{a['title']}]({a['id']}-{a['slug']}.md) | {len(a['covered'])} / {len(a['missing'])} |"
            for a in areas)
    return f"""# Каталог областей (B5-7, B5-8, B5-9, B5-10)

Области `docs/plan_v3.md` §24.
Страницы сгенерированы `python3 tools/gen_area_docs.py --gen`, руками не править.

## Бой и предметы (B5-7): §24.5, §24.6, §24.11–24.15, §24.24–24.28

| Область | Страница | Покрыто / нет |
|---|---|---|
{rows(AREAS_COMBAT)}

## Карта и фарм (B5-8): §24.1–24.4, §24.7–24.9, §24.16, §24.17, §24.19, §24.22

| Область | Страница | Покрыто / нет |
|---|---|---|
{rows(AREAS_MAPFARM)}

## Макро, драфт, экономика (B5-9): §24.10, §24.18, §24.20, §24.21, §24.23

| Область | Страница | Покрыто / нет |
|---|---|---|
{rows(AREAS_MACRO)}

## Интерфейс, сервис, режимы (B5-10): §24.29–24.40

| Область | Страница | Покрыто / нет |
|---|---|---|
{rows(AREAS_SERVICE)}
"""


def all_areas() -> list[dict]:
    return AREAS_COMBAT + AREAS_MAPFARM + AREAS_MACRO + AREAS_SERVICE


def area_sort_key(aid: str) -> float:
    return float(aid.split(".", 1)[1])


def wanted() -> dict[str, str]:
    files = {f"{a['id']}-{a['slug']}.md": page(a) for a in all_areas()}
    files["README.md"] = index_page()
    return files


# Symbols quoted in `covered` must really exist: the head verb (before the
# first '/' or space) and its same-namespace siblings after '/' are looked
# up in the header (glob-aware). Descriptive words are skipped, not the
# quoted verbs. Keeps pages from claiming coverage that is not there.
_SYMBOL_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
_SKIP_SYMBOLS = frozenset({"host_data"})
_SUITES = ("RunSuiteSam232", "RunSuiteSam238", "RunSuiteSam244", "RunSuiteSam246")


def covered_symbols(verb: str) -> list[str]:
    return [t for t in _SYMBOL_RE.findall(verb)
            if len(t) >= 4 and t not in _SKIP_SYMBOLS]


def header_files(header: str, root: Path = ROOT) -> list[Path]:
    inc = root / "sdk" / "include"
    if "*" in header:
        return sorted(inc.glob(header))
    p = inc / header
    return [p] if p.is_file() else []


def plan_area_ids(root: Path = ROOT) -> list[str]:
    plan = root / "docs" / "plan_v3.md"
    if not plan.is_file():
        return []
    text = plan.read_text(encoding="utf-8")
    return re.findall(r"^#### (24\.\d+)\.", text, re.M)


def missing_has_reason(item: str) -> bool:
    return bool(item.strip()) and any(m in item for m in ("—", "–", ":", " - "))


def catalog_status(root: Path = ROOT, areas: list[dict] | None = None) -> dict:
    """Completeness status (O-27): every plan area has page, test, gaps."""
    if areas is None:
        areas = all_areas()
    errs: list[str] = []
    tests_path = root / "tests" / "fentanyl_sdk_tests.cpp"
    tests_text = (tests_path.read_text(encoding="utf-8", errors="replace")
                  if tests_path.is_file() else "")
    if not tests_text:
        errs.append("tests: tests/fentanyl_sdk_tests.cpp not found")
    for suite in _SUITES:
        if suite not in tests_text:
            errs.append(f"tests: {suite} not found in tests/fentanyl_sdk_tests.cpp")
        elif f"{suite}(host)" not in tests_text:
            errs.append(f"tests: {suite} is never called from main()")
    table_ids = [a["id"] for a in areas]
    plan_ids = plan_area_ids(root)
    if not plan_ids:
        errs.append("plan: no §24.N headings in docs/plan_v3.md")
    else:
        for aid in plan_ids:
            if aid not in table_ids:
                errs.append(f"plan: area {aid} has no catalog entry")
        for aid in table_ids:
            if aid not in plan_ids:
                errs.append(f"catalog: area {aid} is not in docs/plan_v3.md §24")
    for aid in sorted(set(table_ids), key=area_sort_key):
        if table_ids.count(aid) > 1:
            errs.append(f"catalog: duplicate area {aid}")

    out_areas: list[dict] = []
    pages = tests = 0
    for a in areas:
        aid = a["id"]
        page_rel = f"docs/areas/{aid}-{a['slug']}.md"
        page_ok = (root / page_rel).is_file()
        if not page_ok:
            errs.append(f"area {aid}: missing page {page_rel}")
        else:
            pages += 1
        block_ok = f"// {aid}." in tests_text
        if not block_ok:
            errs.append(f"tests: no MockWorld block for area {aid}")
        record_num = aid.split(".", 1)[1]
        record_ok = bool(
            re.search(r"rec::Check\(\s*" + re.escape(record_num) + r"\s*,", tests_text))
        if not record_ok:
            errs.append(f"tests: no record test call for area {aid}")
        if block_ok and record_ok:
            tests += 1
        for gap in a["missing"]:
            if not missing_has_reason(gap):
                errs.append(
                    f"area {aid}: gap carries no 'не делаем, потому что' reason: {gap!r}")
        for verb, header in a["covered"]:
            files = header_files(header, root)
            if not files:
                errs.append(f"area {aid}: header {header} matches no file")
                continue
            texts = [f.read_text(encoding="utf-8", errors="replace") for f in files]
            for sym in covered_symbols(verb):
                if not any(sym in t for t in texts):
                    errs.append(f"area {aid}: {sym!r} ({verb}) not in {header}")
        out_areas.append({
            "id": aid,
            "title": a["title"],
            "page": page_rel,
            "has_page": page_ok,
            "has_test": block_ok and record_ok,
            "covered": len(a["covered"]),
            "missing": len(a["missing"]),
            "gaps": list(a["missing"]),
        })
    out_areas.sort(key=lambda x: area_sort_key(x["id"]))
    return {
        "ok": not errs,
        "total": len(areas),
        "plan_total": len(plan_ids),
        "pages": pages,
        "tests": tests,
        "covered": sum(a["covered"] for a in out_areas),
        "missing": sum(a["missing"] for a in out_areas),
        "errors": errs,
        "areas": out_areas,
    }


def render_markdown(st: dict) -> str:
    lines = [
        "# Каталог областей — отчёт полноты (O-27 / B5-11)",
        "",
        f"- Областей в плане §24: {st['plan_total']}",
        f"- Областей в каталоге: {st['total']}",
        f"- Страниц docs/areas: {st['pages']}/{st['total']}",
        f"- Тестов (MockWorld + record): {st['tests']}/{st['total']}",
        f"- Глаголов покрыто: {st['covered']}, пробелов с причиной: {st['missing']}",
        f"- Вердикт: {'ok' if st['ok'] else 'FAIL'}",
        "",
        "| Область | Страница | Тест | Покрыто | Не делаем |",
        "|---|---|---|---|---|",
    ]
    for a in st["areas"]:
        lines.append(
            f"| {a['id']} | {'да' if a['has_page'] else 'нет'} | "
            f"{'да' if a['has_test'] else 'нет'} | {a['covered']} | {a['missing']} |")
    if st["errors"]:
        lines += ["", "## Ошибки", ""] + [f"- {e}" for e in st["errors"]]
    lines.append("")
    return "\n".join(lines)


def write_reports(st: dict, report_out: str | None, markdown_out: str | None) -> None:
    if report_out:
        p = Path(report_out)
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(json.dumps(st, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    if markdown_out:
        p = Path(markdown_out)
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(render_markdown(st), encoding="utf-8")


def self_test() -> int:
    """QA: a missing page, test, record call, reason or plan area fails."""
    failures: list[str] = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    area = {
        "id": "24.1",
        "slug": "lane",
        "title": "Линия",
        "plan": "план",
        "covered": [("lane::Meet", "dota/clash.hpp")],
        "missing": ["нет верба — не делаем, потому что плагин решает сам"],
        "data": "данные",
        "tests": "RunSuiteSam232 §24.1",
        "owner": [],
    }
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        (root / "docs" / "areas").mkdir(parents=True)
        (root / "docs" / "plan_v3.md").write_text("#### 24.1. Линия\n", encoding="utf-8")
        (root / "sdk" / "include" / "dota").mkdir(parents=True)
        (root / "sdk" / "include" / "dota" / "clash.hpp").write_text(
            "namespace lane { inline void Meet() {} }\n", encoding="utf-8")
        page = root / "docs" / "areas" / "24.1-lane.md"
        page.write_text("ok", encoding="utf-8")
        tests = root / "tests" / "fentanyl_sdk_tests.cpp"
        tests.parent.mkdir(parents=True)
        good_tests = (
            "bool RunSuiteSam232(const HostBindings &host) { // 24.1.\n"
            "  return sam232rec::Check(1, 101);\n}\n"
            "bool RunSuiteSam238(const HostBindings &) { return true; }\n"
            "bool RunSuiteSam244(const HostBindings &) { return true; }\n"
            "bool RunSuiteSam246(const HostBindings &) { return true; }\n"
            "int main() { RunSuiteSam232(host); RunSuiteSam238(host); "
            "RunSuiteSam244(host); RunSuiteSam246(host); }\n")
        tests.write_text(good_tests, encoding="utf-8")
        st = catalog_status(root, [area])
        check(st["ok"] and st["total"] == 1 and st["pages"] == 1,
              "clean catalog passes")
        check("24.1" in render_markdown(st), "report carries area row")

        page.unlink()
        st = catalog_status(root, [area])
        check(not st["ok"] and any("missing page" in e for e in st["errors"]),
              "missing page fails")
        page.write_text("ok", encoding="utf-8")

        tests.write_text(good_tests.replace("sam232rec::Check(1, 101)", "0"),
                         encoding="utf-8")
        st = catalog_status(root, [area])
        check(not st["ok"] and any("record test" in e for e in st["errors"]),
              "missing record test fails")
        tests.write_text(good_tests, encoding="utf-8")

        tests.write_text(good_tests.replace("// 24.1.", ""), encoding="utf-8")
        st = catalog_status(root, [area])
        check(not st["ok"] and any("MockWorld block" in e for e in st["errors"]),
              "missing scenario block fails")
        tests.write_text(good_tests, encoding="utf-8")

        bad = dict(area, missing=["просто пробел без причины"])
        st = catalog_status(root, [bad])
        check(not st["ok"] and any("reason" in e for e in st["errors"]),
              "gap without reason fails")

        (root / "docs" / "plan_v3.md").write_text(
            "#### 24.1. Линия\n#### 24.2. Фарм\n", encoding="utf-8")
        st = catalog_status(root, [area])
        check(not st["ok"] and any("area 24.2 has no catalog entry" in e
                                   for e in st["errors"]),
              "plan area without catalog entry fails")

    if failures:
        print("gen_area_docs --self-test FAIL")
        return 1
    print("ok gen_area_docs --self-test")
    return 0


def main(argv: list[str]) -> int:
    mode = argv[1] if len(argv) > 1 else "--gen"
    if mode == "--self-test":
        return self_test()
    report_out = None
    markdown_out = None
    if "--report-out" in argv:
        report_out = argv[argv.index("--report-out") + 1]
    if "--markdown-out" in argv:
        markdown_out = argv[argv.index("--markdown-out") + 1]
    files = wanted()
    if mode == "--gen":
        OUT.mkdir(parents=True, exist_ok=True)
        for name, text in files.items():
            (OUT / name).write_text(text, encoding="utf-8")
        print(f"wrote {len(files)} pages to {OUT}")
        return 0
    if mode == "--check":
        bad = [n for n, t in files.items()
               if not (OUT / n).is_file()
               or (OUT / n).read_text(encoding="utf-8") != t]
        st = catalog_status(ROOT)
        write_reports(st, report_out, markdown_out)
        if bad:
            print(f"stale area pages: {', '.join(bad)}; run --gen")
            return 1
        if st["errors"]:
            print("catalog completeness FAIL:")
            for e in st["errors"]:
                print(f"  - {e}")
            return 1
        print(f"ok areas: {len(files)} pages current, "
              f"{st['total']} areas with page+test, verbs resolve, "
              f"{st['missing']} gaps documented")
        return 0
    print("usage: gen_area_docs.py --gen | --check [--report-out F] "
          "[--markdown-out F] | --self-test")
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
