// SAM-76 layered etalon: одни и те же 4 фрагмента (выбор цели/спота,
// подтверждение каста, fog-итерация, зависимости меню) написаны дважды —
// на новом сахаре (Tick/OnLoad, активный путь) и на core (TickCore/OnLoadCore,
// рядом для сравнения). Обе версии компилируются в Direct DLL и COFF .obj;
// COFF проходит аудит externals (только существующие вербы).
//
// Сахар — строго opt-in high-слой; каждая строка Tick разложима до core/low
// эквивалента в той же строке логики (см. комментарии и TickCore).

#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

// Порты реальных фрагментов корпуса (file:line — место оригинала):
//   F1 — plugins/starter_script.cpp:59-66 (ручной nearest-цикл);
//   F2 — plugins/sam68_ward_tri.cpp:42-56 + :74-83 (SpotScore + best-цикл);
//   F3 — plugins/tinker_brain.cpp:248-275 (pending rearm/keen + Check*Canceled).
struct Sam76Tuning {
  static constexpr Distance kFoeRadius = 1200_u;
  static constexpr Distance kThreatRadius = 900_u;
  static constexpr Duration kMemory = 20.0_s;
  static constexpr Duration kConfirmWindow = 800_ms;
};

} // namespace

class Sam76SugarReference {
  // G4: зависимости меню — один список; Refresh из колбэка мастера.
  // Core-близнец — OnLoadCore (ручной fan-out, не вызывается).
  CMenuTab tab_ =
      Menu::Create("Sam76", "Sugar", "Reference").Icon(ui::Icon::Cog);
  CMenuGroup group_ = tab_.Create("Main").CreateGroup("Demo");
  CMenuSwitch master_ = group_.Switch("Enable Demo", true, ui::Icon::Check);
  CMenuSwitch dep_cast_ = group_.Switch("Cast Escape", true, ui::Icon::Check);
  CMenuSliderFloat dep_radius_ =
      group_.SliderDistance("Spot Radius", 400_u, 2400_u, 1200_u);
  MenuSync sync_{};

  // G2: подтверждение каста дедлайном; core-близнец — два поля ниже.
  fn::Confirm confirm_{};
  CItem blink_{};
  float core_due_ = 0.0f;
  bool core_armed_ = false;

  // F1+G1: ближайший живой враг в радиусе (core: ручной best-цикл ниже).
  void ThreatTick(CHero me) {
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    auto foes = ::dota::Entities::Heroes()
                    .EnemiesOf(me)
                    .Alive()
                    .NotDormant()
                    .ExcludeIllusions()
                    .InRadiusOf(me, Sam76Tuning::kFoeRadius);
    const CHero nearby = foes.MinBy([&](const CHero &e) noexcept {
      return my_pos.Dist2D(e.Pos().ValueOr(Vector{}));
    });
    (void)nearby;
  }

  void ThreatTickCore(CHero me) {
    // SAM-183: сырых указателей на сущности нет — лучший индекс вместо &e.
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    auto foes = ::dota::Entities::Heroes()
                    .EnemiesOf(me)
                    .Alive()
                    .NotDormant()
                    .ExcludeIllusions()
                    .InRadiusOf(me, Sam76Tuning::kFoeRadius);
    size_t nearby = foes.Size();
    float best = 0.0f;
    for (size_t i = 0; i < foes.Size(); ++i) {
      const float d = my_pos.Dist2D(foes[i].Pos().ValueOr(Vector{}));
      if (nearby == foes.Size() || d < best) {
        nearby = i;
        best = d;
      }
    }
    (void)nearby;
    (void)best;
  }

  // F2+G1+G3: лучший вард-спот по затухающему покрытию (core: SpotScore +
  // best-цикл + ручной LastSeen-гейт ниже).
  void SpotTick(CHero me) {
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    const auto *pick = fn::MaxOf(
        World::WardSpots(), [&](const map_data::MapWardSpot &s) noexcept {
          if (my_pos.Dist2D(s.pos) > dep_radius_.Get())
            return 0.0f;
          float sc = 0.0f;
          awareness::ForSeen(
              ::dota::Entities::Heroes().EnemiesOf(me).Alive(), Sam76Tuning::kMemory,
              [&](const CHero &, const awareness::LastSeenInfo &info) noexcept {
                const Vector at{info.pos.x, info.pos.y, info.pos.z};
                if (s.pos.Dist2D(at) > CWard::kDefaultObserverVision)
                  return;
                const float w =
                    1.0f - info.TimeSinceSeen().seconds /
                               Sam76Tuning::kMemory.seconds;
                sc += info.is_in_fow ? w * 0.6f : w;
              });
          return sc;
        });
    (void)pick;
  }

  void SpotTickCore(CHero me) {
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    const float max_r = dep_radius_.Get();
    const map_data::MapWardSpot *pick = nullptr;
    float best_score = 0.0f;
    for (const auto &s : World::WardSpots()) {
      if (my_pos.Dist2D(s.pos) > max_r)
        continue;
      float sc = 0.0f; // SpotScore: затухание по возрасту, штраф тумана.
      for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {
        auto seen = awareness::LastSeen(e);
        if (!seen || !seen->is_valid)
          continue;
        const float age = seen->TimeSinceSeen().seconds;
        if (age > Sam76Tuning::kMemory.seconds)
          continue;
        const Vector at{seen->pos.x, seen->pos.y, seen->pos.z};
        if (s.pos.Dist2D(at) > CWard::kDefaultObserverVision)
          continue;
        const float w = 1.0f - age / Sam76Tuning::kMemory.seconds;
        sc += seen->is_in_fow ? w * 0.6f : w;
      }
      if (pick == nullptr || sc > best_score) {
        pick = &s;
        best_score = sc;
      }
    }
    (void)pick;
    (void)best_score;
  }

  // F3+G2+G3: блинк от угрозы с подтверждением read-back (core: ручные
  // armed/due-поля + ручной LastSeen-гейт ниже).
  void EscapeTick(CHero me) {
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    bool threat = false;
    awareness::ForSeen(
        ::dota::Entities::Heroes().EnemiesOf(me).Alive(), 5.0_s,
        [&](const CHero &, const awareness::LastSeenInfo &info) noexcept {
          const Vector at{info.pos.x, info.pos.y, info.pos.z};
          if (my_pos.Dist2D(at) < Sam76Tuning::kThreatRadius.units)
            threat = true;
        });
    blink_ = dx::Item(me, ItemId::Blink, true);
    if (dep_cast_ && threat && blink_ && blink_.IsCastable()) {
      const Vector safe = World::AlliedFountainPos(me);
      blink_.CastPosition(safe, Enum::OrderPriority::EscapeMove);
      confirm_.Arm(Sam76Tuning::kConfirmWindow);
    }
    if (confirm_.Armed()) {
      switch (confirm_.Poll([&] { return blink_ && !blink_.IsCastable(); })) {
      case fn::ConfirmState::Ready:
        Log::Info("sam76: blink confirmed");
        break;
      case fn::ConfirmState::Expired:
        Log::Info("sam76: blink lost");
        break;
      case fn::ConfirmState::Waiting:
        break;
      }
    }
  }

  void EscapeTickCore(CHero me) {
    const Vector my_pos = me.Pos().ValueOr(Vector{});
    bool threat = false;
    for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {
      auto seen = awareness::LastSeen(e);
      if (!seen || !seen->is_valid)
        continue;
      if (seen->TimeSinceSeen() > 5_s)
        continue;
      const Vector at{seen->pos.x, seen->pos.y, seen->pos.z};
      if (my_pos.Dist2D(at) < Sam76Tuning::kThreatRadius.units)
        threat = true;
    }
    blink_ = dx::Item(me, ItemId::Blink, true);
    const float now = GameRules::GetGameTime();
    if (dep_cast_ && threat && blink_ && blink_.IsCastable()) {
      const Vector safe = World::AlliedFountainPos(me);
      blink_.CastPosition(safe, Enum::OrderPriority::EscapeMove);
      core_armed_ = true;
      core_due_ = now + Sam76Tuning::kConfirmWindow.seconds;
    }
    if (core_armed_) {
      if (blink_ && !blink_.IsCastable()) {
        core_armed_ = false;
        Log::Info("sam76: blink confirmed");
      } else if (now >= core_due_) {
        core_armed_ = false;
        Log::Info("sam76: blink lost");
      }
    }
  }

  // САХАР (активный путь).
  void Tick(CHero me) {
    ThreatTick(me);
    SpotTick(me);
    EscapeTick(me);
  }

  // CORE (та же логика без сахара; не вызывается, но компилируется рядом).
  void TickCore(CHero me) {
    ThreatTickCore(me);
    SpotTickCore(me);
    EscapeTickCore(me);
  }

public:
  bool OnLoad() {
    sync_.Follow(dep_cast_, master_);
    sync_.Follow(dep_radius_, master_);
    master_.SetCallback([this] { sync_.Refresh(); }, true);
    Log::Info("sam76 sugar reference loaded");
    return true;
  }

  // CORE-близнец меню: ручной fan-out (не вызывается, компилируется рядом).
  void OnLoadCore() {
    master_.SetCallback([this] {
      const bool off = !master_;
      dep_cast_.Disabled(off);
      dep_radius_.Disabled(off);
    }, true);
  }

  void OnUpdate() {
    if (!script::Playing() || !master_)
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    Tick(me);
  }
};

DOTA_SCRIPT(Sam76SugarReference)
