#pragma once

// Front door for a Dota 2 plugin.
//
//   #include <dota/script.hpp>
//
// One class, methods below, then DOTA_SCRIPT(YourClass) in the .cpp.
// The host calls whatever methods you declared. There is no registration list.
// Plugins are COFF: use fn:: containers (fn::StrBuf, fn::Vec, fn::FlatMap,
// fn::RingBuffer, fn::Option, fn::Defer, fn::Sleeper). nx:: is the same
// library. No std::vector, std::string, exceptions, or new/delete of your own.
//
// Lifecycle
//   bool OnLoad()
//   void OnUnload()
//   void OnUpdate()                 also OnUpdate(float dt)
//   void OnDraw()
//   void OnFrame()
//   void OnGameEnd()
//
// World events. The argument types are the ones AutoWire already binds.
//   void OnEntityCreate(CEntity)   // фаза Spawning (dota::SpawnPhase):
//                                  // часть полей ещё пуста, чтения — Option
//   void OnEntityCreate(CEntity, SpawnPhase)  // та же доставка + фаза в сигнатуре
//   void OnEntityDestroy(CEntity)
//   void OnEntityHurt(const EntityHurtEvent&)
//   void OnEntityKilled(const EntityKilledEvent&)
//   void OnModifierCreate(CNPC parent, CModifier)
//   void OnModifierDestroy(CNPC parent, CModifier)
//   void OnParticleCreate(const ParticleCreateEvent&)
//   void OnParticleUpdate(const TrackedParticle&)
//   void OnParticleDestroy(const TrackedParticle&)
//   void OnLinearProjectileCreate(const monitors::LinearProjectileEvent&)
//   void OnLinearProjectileDestroy(uint32_t handle_id)
//   void OnTrackingProjectile(const TrackingProjectile&)
//   void OnAttackStart(const AttackRecord&)
//   void OnUnitAnimation(const UnitAnimationState&)
//   void OnUnitAnimationEnd(const UnitAnimationState&)
//   bool OnPrepareUnitOrders(PrepareOrderEvent&)     return false to swallow
//   void OnOrderIntercept(InterceptContext<OrderPayload>&)
//   void OnTeleportChanged(const monitors::TeleportInfo&, bool started)
//   void OnRoshanChanged(const monitors::RoshanStatus&)
//   void OnFocusFire(const monitors::FocusFireAlert&)
//   void OnFoWCampActivity(monitors::CCamp camp, CHero enemy, Vector pos)
//   void OnGameSound(const SoundEvent&)
//   void OnGameStateChange(Enum::GameState old_st, Enum::GameState new_st)
//   void OnKeyEvent(const KeyEvent&)
//   void OnUpdateEx(float dt)
//   void OnNpcSpawned(CNPC)  OnNpcDying(CNPC)   // onSpawned: полный доступ,
//                                              // сущность валидна (if (unit))
//   void OnNpcSpawned(CNPC, SpawnPhase)        // та же доставка + фаза в сигнатуре
//   void OnSetDormant(CNPC, bool dormant)
//   void OnModifierUpdate(CNPC parent, CModifier)
//   void OnUnitAddGesture(const GestureEvent&)
//   void OnUnitInventoryUpdated(CNPC)
//   void OnChat(const ChatLineEvent&)
//   void OnOverhead(const OverheadEvent&)
//   void OnTextInput(const TextInputEvent&)
//   void OnGameEventEx(const events::GameEventView&) typed game events (Ex ring);
//              see dota/events.hpp: GameEventView, CopyRecent, FindRecent,
//              ForEachRecent, Listen(cursor, visitor) subscriptions,
//              BoundGameEventKey<GetInt/GetFloat/GetStringHash>;
//              typed per-event posts: fire::<Event>::Fire({...}) from
//              dota/generated/game_event_fire.gen.hpp (already included).
//
// Hero-only entry, when the plugin is registered with DOTA_HERO_SCRIPT:
//   void OnUpdate(const heroes::YourHero& me)
//   void OnDraw(const heroes::YourHero& me)
//
// Where the rest of the vocabulary lives. All of it is already in this include.
//
//   Who        script::Me()                         CHero
//   When       script::Time()  Ping()  Tick()       seconds / Duration / tick
//   Match      script::Playing()                    false in menu and strategy
//   Clock      script::Every period{2.0_s}; if (period.Due())
//   Heroes     World::Heroes().EnemiesOf(me).Alive().NotDormant()
//                .ExcludeIllusions().InRadiusOf(me, 1200_u)
//   Creeps     World::Creeps()  LaneCreeps()  NeutralCreeps()
//   Buildings  World::Towers()  Buildings()
//   Map        World::Trees()  Runes()  Wards()  DroppedItems()  Thinkers()
//              World::Couriers()  LotusPools()  WisdomShrines()  TwinGates()
//              World::Tormentors()  Watchers()
//   Safety     World::IsPositionSafeForFarming(pos, me)
//              World::IsUnderEnemyTower(pos, me)
//   Spell      me.GetAbility<abilities::LionFingerOfDeath>()
//   Item       if (auto hex = me.Item<items::Sheepstick>())
//   Buff       me.Has<modifiers::Modifier_Stunned>()
//              me.GetBuff<modifiers::Modifier_Stunned>()
//   Cast       script::CastIfReady(*hex, target)
//              script::CastAtIfReady(spell, pos)     point spells
//              script::TriggerIfReady(spell)         no-target
//              spell.CastAtPredicted(target)         lead the target
//              spell.JudgeOn(me, target)             CastReport, why it cannot
//              be cast spell.WillKill(me, target)            raw special, amp,
//              resist, barrier play::BestSpell(me, target,
//              play::SpellRole::Damage) play::Commit(spell, me, target) cast,
//              or break Linken first play::Fight(me, target)               hits
//              and time to kill or die play::When(spell, me, target) cast
//              point, travel, aim point
//   Combo      combo::PlanCombo(me, target, pool)    greedy 8-step plan, no
//   allocs
//              combo::CommitCombo(me, plan)          cast steps, pops Linken
//              first damage::EvalDamage(me, spell, target) raw, dealt,
//              hp_after, ttk damage::EvalAttackDamage(me, target)  armor-aware
//              attack damage damage::TimeToKill(me, target, spells) spells +
//              attacks estimate threat::EvalThreat(me)                incoming,
//              dps, attackers, save threat::ShouldRetreat(me) hp/enemies/tower
//              verdict + save farm::BestLastHit(me)                 creep,
//              wait, after-tower flag farm::SafeFarmSpot(me) nearest safe camp
//              center build::NextBuy(me, build) buy_now/next_component/missing
//              build::BuildCost(ItemId::Blink)       recursive recipe cost,
//              depth<=4 play::LaneOf(pos)  InConeOf(me, target, 30_deg, 1200_u)
//              kit::Pick(me, query)  kit::FirstReady(me, target, list)
//              kit::StandPoint  SpawnPoint  BothInside  AllyBelow EnemiesAround
//              me.FindItem / FindAbility             first match, typed
//              predicate spell.AoeRadius()  DamageTypeOf()  TargetTeamOf()
//   Target    targeting::BestTarget(me, role, lock)   sticky pick + hysteresis
//              targeting::Reset(lock)
//   Saves     save_select::BestSaveFor(me, ally, threat)  BestDispel
//   BestNeutralFor Channel   channel::GateChannel(me, ch)  EnsureToggle
//   EnsureAutoCast Map       map_aware::PathDanger  WardSpot  NextObjective Sim
//   clash::EvalClash(center, allies)            Sim-backed verdict Attack
//   me.MeasureAttack(target)              point, projectile, turn, true damage
//              me.SecondsPerAttack()  AttackPoint()  TimeToFace(pos)
//              me.TrueDamage(target)  ArmorDamageMultiplier()
//              me.Shields()                          linken, lotus, mirror,
//              counterspell me.PredictPos(0.4_s)  Velocity()
//   Hero       me.Sheet()                            level, xp, primary attr,
//   base and total
//              me.RespawnRemaining()  awareness::LastSeen(me)
//   World      World::GroundZ(pos)  IsPointVisible(pos)  HasLineOfSight(a, b)
//              World::TreesInRadius(pos, 400_u)      standing trees only
//              World::FacingHero(me)  NearestHeroToCursor()
//              GameRules::IsPaused()  FrameTime()
//   Human      human::Match::Id()  Time()  State()  Radiant()  Dire()  IsDay()
//              human::Match::NextRune()              earliest rune
//              ObjectiveTimer human::Team(Enum::TeamNum::Radiant)   Score()
//              HeroKills() TowerKills()  BarracksKills()  Players(out)
//              PlayersInto(out) PlayersValue() human::Player::Local()
//              Kills()  Deaths()  Assists()  Gold() NetWorth()  GPM()  XPM()
//              LastHits()  Denies()  Hero()  Team()  RespawnRemaining()
//              BuybackCost()
//              human::GameRules::Time/State/Mode/IsDay/IsNight/IsPaused/MatchId
//              human::Camera::Position/Angles/Distance/SetDistance(1200_u)
//              human::Objective::Next()  TimeUntil()  RoshanAlive()
//              me.Ultimate()                             DB-marked is_ultimate
//              me.TalentAt(15)                           tier TalentBranch
//              spell.CanCast(target)   fn::Result<bool, CastError>: Ready vs
//                NotLearned/OnCooldown/NoMana/Silenced/Stunned/OutOfRange/...
//              spell.Cost()  CooldownRemaining()  Range()   thin ABI aliases
//              item.Name()  Description()  Cost()  IconId() (generated loc
//              table)
//              damage::DamageInstance{amount,type,flags,attacker,victim,ability}
//              damage::MakeDamageInstance(me, spell, target)
//              damage::EvalDamageInstance(inst)     complements DamageReport
//              fn::ArrayView<T>                      ptr+size view, no alloc
//   Input      Input::IsCaptured()  IsCursorInRect(rect)  IsKeyDownOnce(key)
//              Camera::Position()  Angles()  Distance()  SetDistance(1200_u)
//   Path       GridNav::IsTraversable(pos)  GridNav::BuildPath(a, b)
//              dota::nav:: blockers and danger polygons
//   Names      GameLocalizer::FindAbilityName(id)  FindItemName  FindNpcName
//              loc::Name(loc::Kind::Name, Hash(<internal name>)) (table-driven)
//   Particle   Particle::Create(...)  SetControlPoint  Destroy(index)
//   Draw       Render::Image(kind, id, pos, size)  Dim  Triangle
//              MiniMap::Line(a, b, color)
//   Config     Config::Read(key, out)  Config::Write(key, value)
//   Http       Http::Request(HttpMethod::Get, url, nullptr, buf, n, &used)
//   Orders     me.MoveTo(pos)  Attack(unit)  Stop()  HoldPosition()
//              me.PickUpRune(rune)  PickUpItem(item)  TrainAbility(spell)
//   Shop       Shop::CanPurchase(ItemId::Blink)  Shop::Purchase(ItemId::Blink)
//              Players::Local().TotalGold()
//   Player     Players::Info(id)  player.Info()     team, name hash, xuid,
//              is_bot/is_hltv, has_identity (absent identity is never faked)
//   Net        Net::GetChannelStats()               latency/loss snapshot:
//              valid=true only in MockWorld today
//   Team       TeamActions::UseGlyph()  GameRules::NextBountyRuneIn()
//   Events     GameEventView view(&ex); view.Id() / view.Entity() /
//              view.Int(key) / view.Float(key) / view.StringHash(key) /
//              view.TypeOf(key); events::CopyRecent / FindRecent /
//              ForEachRecent over the last 64 typed events
//   Draw       Render::Circle3D(pos, 1200_u, color)
//              Render::Line3D  Text  WorldToScreen  ScreenSize
//   Overlay    ui::Window win{"Panel", &open}; ui::Text("hi")
//              ui::Checkbox("on", on)  ui::SliderFloat("k", k, 0, 1)
//              ui::Combo("mode", idx, {"a", "b"})  ui::ColorEdit("c", col)
//              ui::Table t{"stats", 2}; ui::Tree n{"node"}
//   Log        Log::Info(msg)   fn::StrBuf<128> msg; msg << "n=" << n;
//   Menu       Menu::Create("tab", "section", "page")
//              group.Text("note", "hi")  group.Filter("note")  field.Matches()
//              Menu::SetTheme(ThemeSlot::Accent, color)  Menu::Theme(slot)
//              UI::Var<bool> / UI::Var<float> bound to that page
//   Panels     Panorama::Find(Panorama::HudPanel::Hud).Child(id)
//              panel.Visible()  Bounds()  Text()  SetText("buy")  ChildAt(i)
//   Feed       Chat::Say("all", "glhf") writes the same line OnChat reads
//              feed::Overhead  Text  Game  Gesture
//              feed::RecentChat / RecentSpawned / RecentDying poll the last 32
//              events::CopyRecent polls the last 64 typed game events
//   Config     Config::Save("profile")  Config::Load("profile")
//   Numbers    1200_u  0.5_s  80_ms  200_hp   (dota::literals)
//
// Typed ids live in dota::abilities, dota::items, dota::modifiers, dota::heroes.
// Schema fields on a generated class are methods: hero.Mana(),
// modifier.StackCount().
//
// Hand-written files. Generated headers under dota/generated/ are rewritten by
// just regen.
//   script.hpp               this list, plus script::Me / Every / CastIfReady
//   entities.hpp             unit, ability, item, cast verdict
//   match_objects.hpp        human::
//   Match/Team/Player/GameRules/Camera/Objective damage.hpp DamageInstance
//   input view + EvalDamageInstance query.hpp                World:: lists,
//   fog, trees, towers play.hpp                 Fight, When, Commit, lanes
//   automation.hpp           kit:: queries; they do not issue orders
//   combat.hpp               Orbwalker
//   engine_io.hpp            Input, Camera, ConVar, shop-open, MiniMap, Chat,
//                            GameLocalizer, Engine::SetQuickBuy, Panorama-enum
//   services.hpp             Render (+extras), GridNav, Http, Log, Particle
//   menu_and_callbacks.hpp   menu widgets and which On* the host actually calls
//   vscript_global.hpp       safe client-VM Global math/query/debug facades
//   detail/bridge_def.hpp    ABI. A new X() needs a host function and a version
//   bump.

#include "dota/access.hpp"
#include "dota/human_errors.hpp"
#include "dota/locale.hpp"
#include "dota/omni.hpp"
#include "dota/ticket.hpp"
#include "dota/middleware.hpp"
#include "dota/order_pipeline.hpp"
#include "dota/user_panel.hpp"
#include "dota/zone.hpp"

namespace dota::script {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Playing() noexcept { return Engine::IsInGame(); }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CHero Me() noexcept { return ::dota::Heroes::GetLocal(); }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Time() noexcept { return GameRules::GetDOTATime(false, true); }

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration Ping() noexcept { return Duration{GameRules::GetPing()}; }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint32_t Tick() noexcept { return GameRules::GetTick(); }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t EnemyHeroesNear(const CEntity &me, Distance radius) noexcept {
  return World::EnemyHeroesNearCount(me.Pos().ValueOr(Vector{}), me, radius);
}

// Fires once per period. Keep it as a member, not a temporary.
struct Every {
  Duration period{};
  float next_ = 0.0f;

  explicit Every(Duration every) noexcept : period(every) {}

  bool Due() noexcept {
    const float now = GameRules::GetGameTime();
    if (now < next_)
      return false;
    next_ = now + period.seconds;
    return true;
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell, class Target>
bool CastIfReady(
    const Spell &spell, const Target &target,
    Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
  // SAM-114 E11: цель — сущность с Id(), не число и не сырой handle.
  static_assert(OrderTarget<Target>,
                "[SAM114-E11] Цель приказа — сущность с методом Id() "
                "(CEntity, CNPC, CHero, CAbility): передайте объект сущности, "
                "а не сырой handle или число.");
  if (!static_cast<bool>(spell) || !spell.CanCastOn(target))
    return false;
  // Typed ItemOf/AbilityOf take OrderOpts; untyped CAbility takes the priority.
  if constexpr (requires { spell.CastOn(target, prio); })
    spell.CastOn(target, prio);
  else
    spell.CastOn(target, orders::OrderOpts{.prio = prio});
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell>
bool CastAtIfReady(
    const Spell &spell, WorldPos pos,
    Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
  if (!static_cast<bool>(spell) || !spell.CanCastAt(pos))
    return false;
  if constexpr (requires { spell.CastAt(pos, prio); })
    spell.CastAt(pos, prio);
  else
    spell.CastAt(pos, orders::OrderOpts{.prio = prio});
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell> bool TriggerIfReady(const Spell &spell) noexcept {
  if (!static_cast<bool>(spell) || !spell.CanTrigger())
    return false;
  spell.Trigger();
  return true;
}

} // namespace dota::script
