#!/usr/bin/env python3
"""SAM-232 + SAM-238 + SAM-244 (plan v3 B5-7, B5-8, B5-9): catalog pages for
combat & items, map & farm, and macro/draft/economy areas.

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
    def rows(areas: list[dict]) -> str:
        return "\n".join(
            f"| {a['id']} | [{a['title']}]({a['id']}-{a['slug']}.md) | {len(a['covered'])} / {len(a['missing'])} |"
            for a in areas)
    return f"""# Каталог областей (B5-7, B5-8, B5-9)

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
"""


def wanted() -> dict[str, str]:
    files = {f"{a['id']}-{a['slug']}.md": page(a)
             for a in AREAS_COMBAT + AREAS_MAPFARM + AREAS_MACRO}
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
    if "RunSuiteSam238" not in tests_text:
        errs.append("tests: RunSuiteSam238 not found in tests/fentanyl_sdk_tests.cpp")
    if "RunSuiteSam244" not in tests_text:
        errs.append("tests: RunSuiteSam244 not found in tests/fentanyl_sdk_tests.cpp")
    for a in AREAS_COMBAT + AREAS_MAPFARM + AREAS_MACRO:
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
