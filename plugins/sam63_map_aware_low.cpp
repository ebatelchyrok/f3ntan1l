// SAM-63 эталон (в-low): map-awareness целиком на low. Намеренно
// синхронен: линейный проход по срезу снапшота без dispatch-ветвления —
// самый быстрый путь; параллелизм набора покрывает эталон (г); см. §13.
//
// Только low:: — срез low::SnapshotNow читается напрямую из колонок
// SoA (позиции/команды/флаги) одним последовательным проходом (без fn::par),
// точка отхода проверяется low::Traversable, выдача — low::EmitOrder.
// Backpressure-курсор по тикам снапшота: один и тот же tick не обрабатывается
// дважды. Полный разбор телепортов/троп —
// core map_aware::PathDanger (см. sam63_map_aware.cpp).

#include <dota/low.hpp>
#include <dota/menu_and_callbacks.hpp>
#include <fn/parallel.hpp>

using namespace dota;

class Sam63MapAwareLow {
  uint32_t seen_tick_ = 0;

public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me))
      return;
    const low::SnapshotTick snap = low::SnapshotNow();
    if (!snap.has_tick || snap.tick == seen_tick_)
      return; // backpressure: tick уже обработан
    seen_tick_ = snap.tick;
    if (snap.cols.count == 0 || !snap.cols.positions || !snap.cols.teams ||
        !snap.cols.flags)
      return;

    const Vec3 here = low::UnitPos(me).ValueOr(Vec3{});
    const Enum::TeamNum my_team = low::UnitTeam(me);
    size_t n = snap.cols.count;
    if (n > 256)
      n = 256;

    // Ближайший живой враг-герой из снапшота (флаг kFlagHero).
    float best_d2 = 800.0f * 800.0f;
    bool danger = false;
    for (size_t i = 0; i < n; ++i) {
      const uint32_t f = snap.cols.flags[i];
      if (!(f & SoAEntityView::kFlagHero))
        continue;
      if (f & SoAEntityView::kFlagDormant)
        continue;
      if (!(f & SoAEntityView::kFlagAlive))
        continue;
      if (static_cast<Enum::TeamNum>(snap.cols.teams[i]) == my_team)
        continue;
      const Vec3 p = snap.cols.positions[i];
      const float dx = p.x - here.x;
      const float dy = p.y - here.y;
      if (dx * dx + dy * dy < best_d2) {
        best_d2 = dx * dx + dy * dy;
        danger = true;
      }
    }
    if (!danger)
      return;

    // Точка отхода: свой фонтан (каноническая геометрия dota::map, без core),
    // только по проходимой клетке, иначе остаёмся на месте.
    const Vector fountain = (my_team == Enum::TeamNum::Dire)
                                ? dota::map::kDireFountain
                                : dota::map::kRadiantFountain;
    Vec3 away{fountain.x, fountain.y, fountain.z};
    if (!low::Traversable(away))
      away = here;
    OrderEvent ev{};
    ev.order = OrderType::MoveToPosition;
    ev.issuer = me;
    ev.target_pos = away;
    ev.queue = false;
    ev.is_from_script = true;
    ev.show_effects = true;
    ev.execute_fast = false;
    low::EmitOrder(ev, (int32_t)Enum::OrderPriority::EscapeMove, 250);
  }
};

DOTA_SCRIPT(Sam63MapAwareLow)
