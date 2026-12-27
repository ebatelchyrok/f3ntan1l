#pragma once
// SAM-130: declarative scenario DSL over MockWorld.
//
// One scenario is one test:
//   dota::scenario::Scenario sc(host);
//   sc.Hero(dota::HeroId::Lion).At(0.0f, 0.0f).Mana(600.0f)
//     .Enemy(dota::HeroId::Axe).At(420.0f, 0.0f)
//     .Run(dota::scenario::Ticks(1));
//   CHECK(sc.ExpectNoOrder());
//
// The builder spawns units through the host Mock* API (the same verbs the
// imperative tests use), Run() advances ticks and drains emitted orders,
// ExpectOrder/ExpectNoOrder check the drained buffer. Templated on the host
// bindings type so this header stays independent of the test TU.
//
// SAM-221: delays (Wait/Advance), confirmations (Drained/ExpectOrderCount/
// ExpectNoOrderAfter), golden journals (ExpectGoldenOrders over the drained
// buffer or a .fdrp recording via f3n replay), property seeds (ForSeeds).
// Y-24 paradigm mapping — the Scenario methods below ARE the per-paradigm
// helpers, no separate adapter layer; every row is one Scenario plus asserts
// (rows pinned by RunSuiteSam221 blocks 1-3 in fentanyl_sdk_tests.cpp):
//   Script -> Run(...).ExpectOrders(want); Chart -> Wait + ExpectNoOrderAfter
//   (state settled); Tree -> Run(...).ExpectOrder(...) (leaf emits the order);
//   Rules -> the test publishes the hook, then Poll().ExpectOrder(...);
//   Elm -> ForSeeds(...) table-driven; Actor -> ExpectOrder(...) (Send/Expect);
//   Systems -> Orders()/Drained() diff over the drained journal.

#include <cstddef>
#include <cstdint>
#include <span>

#include <dota/types.hpp>

namespace dota::scenario {

struct Ticks {
  uint32_t count = 1;
  float dt = 0.033f;
  explicit Ticks(uint32_t n, float dt_secs = 0.033f) noexcept
      : count(n), dt(dt_secs) {}
};

inline const char *HeroUnitName(HeroId id) noexcept {
  switch (id) {
  case HeroId::Lion:
    return "npc_dota_hero_lion";
  case HeroId::Axe:
    return "npc_dota_hero_axe";
  case HeroId::Antimage:
    return "npc_dota_hero_antimage";
  default:
    break;
  }
  return "npc_dota_hero_lina";
}

template <typename HostT> class Scenario {
public:
  explicit Scenario(const HostT &host, float game_time = 300.0f)
      : host_(host) {
    host_.MockReset();
    host_.MockSetTime(game_time, game_time - 30.0f,
                      static_cast<int32_t>(Enum::GameState::GameInProgress),
                      true);
  }

  Scenario &Hero(HeroId id) {
    SpawnHero(id, true);
    return *this;
  }

  template <typename HeroT> Scenario &Hero(HeroT = HeroT{}) {
    return Hero(HeroT::kHeroId);
  }

  Scenario &Enemy(HeroId id) {
    SpawnHero(id, false);
    return *this;
  }

  template <typename HeroT> Scenario &Enemy(HeroT = HeroT{}) {
    return Enemy(HeroT::kHeroId);
  }

  Scenario &Creep() {
    HeroInfo info{};
    info.kind = EntityKind::Creep;
    info.name_hash = static_cast<Hash32>(UnitClassId::CreepLane);
    info.team = Team::Dire;
    info.is_alive = true;
    info.is_dormant = false;
    info.hp = 40.0f;
    info.max_hp = 550.0f;
    creep_raw_ = host_.MockSpawnUnit(&info, "C_DOTA_BaseNPC_Creep_Lane",
                                     "C_DOTA_BaseNPC_Creep_Lane", false);
    last_ = creep_raw_;
    // Chained At/Hp/Mana edit the last spawned unit through this cache:
    // without the sync the creep inherits the enemy hero snapshot.
    info_of_last_ = info;
    return *this;
  }

  Scenario &At(float x, float y, float z = 128.0f) {
    MoveLast(x, y, z);
    return *this;
  }

  Scenario &EnemyAt(float x, float y, float z = 128.0f) {
    last_ = enemy_raw_;
    MoveLast(x, y, z);
    return *this;
  }

  Scenario &Mana(float cur, float max = -1.0f) {
    if (last_) {
      HeroInfo info = info_of_last_;
      info.mana = cur;
      info.max_mana = (max < 0.0f) ? cur : max;
      host_.MockUpdateUnit(last_, &info);
      info_of_last_ = info;
    }
    return *this;
  }

  Scenario &Hp(float cur, float max = -1.0f) {
    if (last_) {
      HeroInfo info = info_of_last_;
      info.hp = cur;
      info.max_hp = (max < 0.0f) ? cur : max;
      host_.MockUpdateUnit(last_, &info);
      info_of_last_ = info;
    }
    return *this;
  }

  Scenario &Level(int level) {
    if (last_) {
      HeroInfo info = info_of_last_;
      info.level = level;
      host_.MockUpdateUnit(last_, &info);
      info_of_last_ = info;
    }
    return *this;
  }

  Scenario &Damage(int32_t min_dmg, int32_t max_dmg, int32_t bonus = 0) {
    if (last_) {
      host_.MockSetSchemaField(last_, Hash("m_iDamageMin"), &min_dmg,
                               sizeof(min_dmg));
      host_.MockSetSchemaField(last_, Hash("m_iDamageMax"), &max_dmg,
                               sizeof(max_dmg));
      host_.MockSetSchemaField(last_, Hash("m_iDamageBonus"), &bonus,
                               sizeof(bonus));
    }
    return *this;
  }

  Scenario &Ability(const char *name, uint8_t slot, float mana_cost,
                    float cast_range,
                    Enum::AbilityBehavior behavior =
                        Enum::AbilityBehavior::UnitTarget) {
    if (!last_)
      return *this;
    ActionInfo ai{};
    ai.slot = slot;
    ai.level = 1;
    ai.is_learned = true;
    ai.is_ready = true;
    ai.mana_cost = mana_cost;
    ai.cast_range = cast_range;
    ai.cast_point = 0.3f;
    ai.behavior = behavior;
    last_ability_ =
        host_.MockAddAction(last_, &ai, name, 0, 0);
    host_.MockSetActionCooldown(last_ability_, 0.0f, 0.0f);
    return *this;
  }

  Scenario &Special(SpecialKey key, float value) {
    if (last_ability_)
      host_.MockSetSpecialValue(last_ability_, static_cast<uint32_t>(key),
                                value);
    return *this;
  }

  Scenario &Run(Ticks ticks) {
    host_.Tick(ticks.count, ticks.dt);
    return Poll();
  }

  Scenario &Poll() {
    drained_ = host_.MockPopOrders(orders_, kMaxOrders);
    return *this;
  }

  bool ExpectNoOrder() const noexcept { return drained_ == 0; }

  bool ExpectOrder(Enum::UnitOrder order, Handle target) const noexcept {
    for (size_t i = 0; i < drained_; ++i) {
      if (orders_[i].order == order && orders_[i].target_unit == target)
        return true;
    }
    return false;
  }

  bool ExpectOrder(Enum::UnitOrder order) const noexcept {
    for (size_t i = 0; i < drained_; ++i) {
      if (orders_[i].order == order)
        return true;
    }
    return false;
  }

  // Delays: Wait advances wall-clock seconds (rounds down to whole ticks,
  // at least one), Advance an exact tick count.
  Scenario &Wait(float secs, float dt = 0.033f) {
    uint32_t n = static_cast<uint32_t>(secs / dt);
    if (n == 0)
      n = 1;
    return Run(Ticks(n, dt));
  }

  Scenario &Advance(uint32_t n, float dt = 0.033f) {
    return Run(Ticks(n, dt));
  }

  // Confirmations over the drained journal (no spam, no late orders).
  size_t Drained() const noexcept { return drained_; }

  const OrderEvent *Orders() const noexcept { return orders_; }

  bool ExpectOrders(std::span<const Enum::UnitOrder> want) const noexcept {
    if (drained_ != want.size())
      return false;
    for (size_t i = 0; i < drained_; ++i) {
      if (!(orders_[i].order == want[i]))
        return false;
    }
    return true;
  }

  bool ExpectOrderCount(Enum::UnitOrder order, size_t n) const noexcept {
    size_t found = 0;
    for (size_t i = 0; i < drained_; ++i) {
      if (orders_[i].order == order)
        ++found;
    }
    return found == n;
  }

  // Still silent after extra ticks: confirms no duplicate or late orders.
  bool ExpectNoOrderAfter(Ticks ticks) {
    Run(ticks);
    return drained_ == 0;
  }

  struct GoldenOrder {
    Enum::UnitOrder order = Enum::UnitOrder::None;
    Handle target{};
  };

  // Golden journal: exact order sequence; a default target matches anything.
  bool ExpectGoldenOrders(
      std::span<const GoldenOrder> want) const noexcept {
    if (drained_ != want.size())
      return false;
    for (size_t i = 0; i < drained_; ++i) {
      if (!(orders_[i].order == want[i].order))
        return false;
      if (!(want[i].target == Handle{}) &&
          !(orders_[i].target_unit == want[i].target))
        return false;
    }
    return true;
  }

  // Property seeds: deterministic reset per seed, body returns pass/fail.
  Scenario &Reseed(uint32_t seed) {
    host_.MockReset();
    const float t = 300.0f + static_cast<float>(seed);
    host_.MockSetTime(t, t - 30.0f,
                      static_cast<int32_t>(Enum::GameState::GameInProgress),
                      true);
    hero_raw_ = 0;
    enemy_raw_ = 0;
    creep_raw_ = 0;
    last_ = 0;
    last_ability_ = 0;
    info_of_last_ = HeroInfo{};
    drained_ = 0;
    return *this;
  }

  template <typename F> bool ForSeeds(uint32_t n, F &&f) {
    for (uint32_t s = 0; s < n; ++s) {
      Reseed(s);
      if (!f(*this, s))
        return false;
    }
    return true;
  }

  uint64_t HeroRaw() const noexcept { return hero_raw_; }
  uint64_t EnemyRaw() const noexcept { return enemy_raw_; }
  uint64_t CreepRaw() const noexcept { return creep_raw_; }
  Handle HeroHandle() const noexcept { return Handle{hero_raw_}; }
  Handle EnemyHandle() const noexcept { return Handle{enemy_raw_}; }

private:
  void SpawnHero(HeroId id, bool is_local) {
    HeroInfo info{};
    info.kind = EntityKind::Hero;
    info.team = is_local ? Team::Radiant : Team::Dire;
    info.is_alive = true;
    info.is_dormant = false;
    info.move_speed = 300.0f;
    info.attack_range = 600.0f;
    info.level = 6;
    info.hp = 850.0f;
    info.max_hp = 1000.0f;
    info.mana = 600.0f;
    info.max_mana = 700.0f;
    uint64_t raw = host_.MockSpawnUnit(&info, HeroUnitName(id),
                                       "C_DOTA_BaseNPC_Hero", is_local);
    if (is_local)
      hero_raw_ = raw;
    else
      enemy_raw_ = raw;
    last_ = raw;
    info_of_last_ = info;
  }

  void MoveLast(float x, float y, float z) {
    if (!last_)
      return;
    HeroInfo info = info_of_last_;
    info.pos = Vec3{x, y, z};
    host_.MockUpdateUnit(last_, &info);
    info_of_last_ = info;
  }

  static constexpr size_t kMaxOrders = 64;
  const HostT &host_;
  uint64_t hero_raw_ = 0;
  uint64_t enemy_raw_ = 0;
  uint64_t creep_raw_ = 0;
  uint64_t last_ = 0;
  uint64_t last_ability_ = 0;
  HeroInfo info_of_last_{};
  OrderEvent orders_[kMaxOrders]{};
  size_t drained_ = 0;
};

} // namespace dota::scenario
