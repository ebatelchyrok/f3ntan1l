#pragma once

// Human-friendly high-level match API: thin, noexcept facades over the
// existing dota:: namespaces. No new ABI entries, no new tables, no heap:
// every method delegates to an already-exposed surface (GameRules::*,
// Teams::*, Players::*, Heroes::*, Camera_*, map_aware::NextObjective,
// monitors::GetRoshanStatus, Localizer_*).
//
// The classes live in dota::human because dota::GameRules and dota::Camera
// are already namespaces — a class with the same name would not compile.
// All dota:: references below are fully qualified on purpose: several
// method names (Team(), Gold(), State(), ...) intentionally shadow their
// type names, so unqualified lookup would resolve to the member.
//
// Known simplifications (documented, not hidden):
// - Team scoreboard reads (Score/HeroKills/TowerKills/BarracksKills) prefer
//   the exact C_DOTATeam entity: an explicitly bound handle
//   (Team::FromHandle) or the host-resolved team entity (Teams::Stats, valid
//   only when every counter resolved). Only when neither exists does the
//   plain Team(Enum::TeamNum) constructor fall back to summing live player
//   KDA for Score/HeroKills; tower / barracks kills then report 0.
// - Team::Players(out) returns its view over the caller's buffer (same
//   filtering as PlayersInto); PlayersValue() is the fully caller-owned
//   one-call alternative. No shared/static scratch anywhere on this path.

#include "dota/engine_io.hpp"
#include "dota/map_aware.hpp"
#include "dota/monitors.hpp"
#include "dota/player_economy.hpp"
#include "dota/query.hpp"
#include "fn/option.hpp"
#include "fn/option_ops.hpp"
#include "fn/span.hpp"
#include "fn/vec.hpp"

namespace dota::human {

using ObjectiveTimer = dota::map_aware::ObjectiveTimer;

class Team {
  Enum::TeamNum team_ = Enum::TeamNum::None;
  dota::Handle team_entity_{};

  int32_t SumPlayerKills() const noexcept {
    dota::CPlayer buf[24]{};
    const size_t n = dota::Players::AllInto(std::span<dota::CPlayer>(buf, 24));
    int32_t sum = 0;
    for (size_t i = 0; i < n; ++i) {
      if (buf[i].IsValid() && buf[i].Team() == team_)
        sum += buf[i].Kills();
    }
    return sum;
  }

public:
  constexpr explicit Team(Enum::TeamNum team) noexcept : team_(team) {}
  constexpr Team(Enum::TeamNum team, dota::Handle team_entity) noexcept
      : team_(team), team_entity_(team_entity) {}

  // Bind an explicit C_DOTATeam entity for exact scoreboard reads.
  static Team FromHandle(dota::Handle team_entity) noexcept {
    const Enum::TeamNum t = dota::CEntity(team_entity).Team();
    return Team(t, team_entity);
  }

  constexpr Enum::TeamNum Id() const noexcept { return team_; }
  constexpr bool IsValid() const noexcept {
    return team_ != Enum::TeamNum::None;
  }
  constexpr bool IsRadiant() const noexcept {
    return team_ == Enum::TeamNum::Radiant;
  }
  constexpr bool IsDire() const noexcept {
    return team_ == Enum::TeamNum::Dire;
  }
  constexpr bool operator==(const Team &) const noexcept = default;

  int32_t Score() const noexcept {
    if (team_entity_.IsValid())
      return dota::Teams::Score(team_entity_);
    dota::Teams::TeamStats st = dota::Teams::Stats(team_);
    if (st.IsValid())
      return st.ScoreValue();
    return SumPlayerKills();
  }
  int32_t HeroKills() const noexcept {
    if (team_entity_.IsValid())
      return dota::Teams::HeroKills(team_entity_);
    dota::Teams::TeamStats st = dota::Teams::Stats(team_);
    if (st.IsValid())
      return st.HeroKillsValue();
    return SumPlayerKills();
  }
  int32_t TowerKills() const noexcept {
    if (team_entity_.IsValid())
      return dota::Teams::TowerKills(team_entity_);
    dota::Teams::TeamStats st = dota::Teams::Stats(team_);
    return st.IsValid() ? st.TowerKillsValue() : 0;
  }
  int32_t BarracksKills() const noexcept {
    if (team_entity_.IsValid())
      return dota::Teams::BarracksKills(team_entity_);
    dota::Teams::TeamStats st = dota::Teams::Stats(team_);
    return st.IsValid() ? st.BarracksKillsValue() : 0;
  }

  // COFF-safe core: writes into caller-provided storage, returns count.
  size_t PlayersInto(std::span<dota::CPlayer> out) const noexcept {
    if (out.empty() || !IsValid())
      return 0;
    dota::CPlayer buf[24]{};
    const size_t n = dota::Players::AllInto(std::span<dota::CPlayer>(buf, 24));
    size_t m = 0;
    for (size_t i = 0; i < n && m < out.size(); ++i) {
      if (buf[i].IsValid() && buf[i].Team() == team_)
        out[m++] = buf[i];
    }
    return m;
  }
  // Value variant: fully caller-owned, no aliasing across calls.
  fn::Vec<dota::CPlayer, 24> PlayersValue() const noexcept {
    fn::Vec<dota::CPlayer, 24> v;
    dota::CPlayer buf[24]{};
    const size_t n = PlayersInto(std::span<dota::CPlayer>(buf, 24));
    for (size_t i = 0; i < n; ++i)
      v.Push(buf[i]);
    return v;
  }
  // View over caller-provided storage: fills `out` (same filtering as
  // PlayersInto) and returns it as fn::ArrayView. Fully COFF-safe under
  // fn::par; the view lifetime is the caller's buffer, never shared state.
  fn::ArrayView<dota::CPlayer>
  Players(std::span<dota::CPlayer> out) const noexcept {
    const size_t n = PlayersInto(out);
    return fn::ArrayView<dota::CPlayer>(out.data(), n);
  }
};

class Player {
  dota::CPlayer p_{};

public:
  constexpr Player() noexcept = default;
  constexpr explicit Player(const dota::CPlayer &p) noexcept : p_(p) {}

  static Player Local() noexcept { return Player(dota::Players::Local()); }
  static Player OfHero(dota::CHero hero) noexcept {
    return Player(dota::Players::OfHero(hero));
  }

  constexpr bool IsValid() const noexcept { return p_.IsValid(); }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  constexpr bool operator==(const Player &) const noexcept = default;
  constexpr const dota::CPlayer &Raw() const noexcept { return p_; }

  constexpr int32_t PlayerID() const noexcept { return p_.PlayerID(); }
  constexpr int32_t Kills() const noexcept { return p_.Kills(); }
  constexpr int32_t Deaths() const noexcept { return p_.Deaths(); }
  constexpr int32_t Assists() const noexcept { return p_.Assists(); }
  constexpr dota::Gold Gold() const noexcept { return p_.TotalGold(); }
  constexpr dota::Gold ReliableGold() const noexcept {
    return p_.ReliableGold();
  }
  constexpr dota::Gold UnreliableGold() const noexcept {
    return p_.UnreliableGold();
  }
  constexpr dota::Gold NetWorth() const noexcept { return p_.NetWorth(); }
  constexpr float GPM() const noexcept { return p_.GPM(); }
  constexpr float XPM() const noexcept { return p_.XPM(); }
  constexpr int32_t LastHits() const noexcept { return p_.LastHits(); }
  constexpr int32_t Denies() const noexcept { return p_.Denies(); }
  dota::CHero Hero() const noexcept { return p_.AssignedHero(); }
  dota::Duration RespawnRemaining() const noexcept {
    return p_.RespawnRemaining();
  }
  constexpr dota::Gold BuybackCost() const noexcept { return p_.BuybackCost(); }
  constexpr dota::Duration BuybackCooldown() const noexcept {
    return p_.BuybackCooldown();
  }
  constexpr bool CanBuyback() const noexcept { return p_.CanBuyback(); }
  void Buyback() const noexcept { p_.Buyback(); }
  dota::human::Team Team() const noexcept {
    return dota::human::Team(p_.Team());
  }
};

class GameRules {
  GameRules() = delete;

public:
  static dota::Duration Time() noexcept {
    return dota::Duration(dota::GameRules::GetGameTime());
  }
  static Enum::GameState State() noexcept { return dota::GameRules::State(); }
  static Enum::GameMode Mode() noexcept { return dota::GameRules::Mode(); }
  static bool IsDay() noexcept { return dota::GameRules::IsDaytime(); }
  static bool IsNight() noexcept { return dota::GameRules::IsNighttime(); }
  static bool IsPaused() noexcept { return dota::GameRules::IsPaused(); }
  static bool GamePausedFlag() noexcept {
    return dota::GameRules::GamePausedFlag();
  }
  static int32_t PausingPlayerId() noexcept {
    return dota::GameRules::PausingPlayerId();
  }
  static int32_t UnpausingPlayerId() noexcept {
    return dota::GameRules::UnpausingPlayerId();
  }
  static fn::Option<int32_t>
  PausesRemaining(uint32_t player_id) noexcept {
    return dota::GameRules::PausesRemaining(player_id);
  }
  static fn::Option<float> LastPauseTime(uint32_t player_id) noexcept {
    return dota::GameRules::LastPauseTime(player_id);
  }
  static dota::schema_enum::server::DOTA_HeroPickState
  HeroPickPhase() noexcept {
    return dota::GameRules::HeroPickPhase();
  }
  static float HeroPickStateTransitionTime() noexcept {
    return dota::GameRules::HeroPickStateTransitionTime();
  }
  static int32_t AllDraftPhase() noexcept {
    return dota::GameRules::AllDraftPhase();
  }
  static bool AllDraftRadiantFirst() noexcept {
    return dota::GameRules::AllDraftRadiantFirst();
  }
  static int32_t AbilityDraftPhase() noexcept {
    return dota::GameRules::AbilityDraftPhase();
  }
  static int32_t AbilityDraftRound() noexcept {
    return dota::GameRules::AbilityDraftRound();
  }
  static int32_t AbilityDraftAdvanceSteps() noexcept {
    return dota::GameRules::AbilityDraftAdvanceSteps();
  }
  static int32_t AbilityDraftPlayerTracker() noexcept {
    return dota::GameRules::AbilityDraftPlayerTracker();
  }
  static bool AbilityDraftCurrentPlayerPicked() noexcept {
    return dota::GameRules::AbilityDraftCurrentPlayerPicked();
  }
  static bool IsPlayerDraft() noexcept {
    return dota::GameRules::IsPlayerDraft();
  }
  static dota::schema_enum::server::DOTA_PlayerDraftState
  PlayerDraftPhase() noexcept {
    return dota::GameRules::PlayerDraftPhase();
  }
  static int32_t PlayerDraftPick() noexcept {
    return dota::GameRules::PlayerDraftPick();
  }
  static int32_t PlayerDraftActiveTeam() noexcept {
    return dota::GameRules::PlayerDraftActiveTeam();
  }
  static float PlayerDraftChooseTime() noexcept {
    return dota::GameRules::PlayerDraftChooseTime();
  }
  static fn::Option<float>
  PlayerDraftTimeBank(uint32_t team_index) noexcept {
    return dota::GameRules::PlayerDraftTimeBank(team_index);
  }
  // Match-vote value decode; no live schema backing (see GameRules
  // facade). Unknown payload values collapse to INVALID.
  static dota::schema_enum::server::DOTAMatchVote
  DecodeMatchVote(int32_t raw_vote) noexcept {
    return dota::GameRules::DecodeMatchVote(raw_vote);
  }
  static dota::Duration FrameTime() noexcept {
    return dota::GameRules::FrameTime();
  }
  static uint64_t MatchId() noexcept { return dota::GameRules::MatchId(); }
};

class Camera {
  Camera() = delete;

public:
  static dota::Vec3 Position() noexcept { return dota::Camera::Position(); }
  static dota::QAngle Angles() noexcept { return dota::Camera::Angles(); }
  static float Distance() noexcept { return dota::Camera::Distance(); }
  static void SetDistance(float dist) noexcept {
    dota::Camera::SetDistance(dist);
  }
  static void SetDistance(dota::Distance dist) noexcept {
    dota::Camera::SetDistance(dist);
  }
};

class Objective {
  Objective() = delete;

  static fn::Option<ObjectiveTimer> EarliestTimerFallback() noexcept {
    const dota::Duration bounty = dota::GameRules::NextBountyRuneIn();
    const dota::Duration power = dota::GameRules::NextPowerRuneIn();
    const dota::Duration wisdom = dota::GameRules::NextWisdomIn();
    ObjectiveTimer out{Enum::RuneType::Bounty, bounty, dota::Vector{}};
    if (power.seconds < out.in.seconds)
      out = ObjectiveTimer{Enum::RuneType::Arcane, power, dota::Vector{}};
    if (wisdom.seconds < out.in.seconds)
      out = ObjectiveTimer{Enum::RuneType::Wisdom, wisdom, dota::Vector{}};
    return out;
  }

public:
  // Nearest visible rune (in == 0), else the earliest upcoming rune timer
  // (same documented simplification as map_aware::NextObjective).
  static fn::Option<ObjectiveTimer> Next() noexcept {
    const dota::CHero me = dota::Heroes::GetLocal();
    if (!me)
      return EarliestTimerFallback();
    return dota::map_aware::NextObjective(me);
  }
  static dota::Duration TimeUntil() noexcept {
    return Next()
        .Map([](const ObjectiveTimer &t) noexcept { return t.in; })
        .ValueOr(dota::Duration{0.0f});
  }
  static bool RoshanAlive() noexcept {
    return dota::monitors::GetRoshanStatus().is_alive;
  }
};

class Match {
  Match() = delete;

public:
  static uint64_t Id() noexcept { return dota::GameRules::MatchId(); }
  static dota::Duration Time() noexcept {
    return dota::Duration(dota::GameRules::GetGameTime());
  }
  static Enum::GameState State() noexcept { return dota::GameRules::State(); }
  static dota::human::Team Radiant() noexcept {
    return dota::human::Team(Enum::TeamNum::Radiant);
  }
  static dota::human::Team Dire() noexcept {
    return dota::human::Team(Enum::TeamNum::Dire);
  }
  static dota::human::Team OfTeam(Enum::TeamNum team) noexcept {
    return dota::human::Team(team);
  }
  static bool IsDay() noexcept { return dota::GameRules::IsDaytime(); }
  static fn::Option<ObjectiveTimer> NextRune() noexcept {
    return Objective::Next();
  }
};

} // namespace dota::human
