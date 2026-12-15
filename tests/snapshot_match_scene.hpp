#pragma once

// SAM-157: каноническая сцена «полный матч» — генератор нагрузки для
// MockWorld и бенча (план v3 R-05 шаг 1, Z-03 п.1).
//
// Параметры по умолчанию обязаны совпадать один в один с
// bench/snapshot_match.json (schema 1): файл — канон, здешние значения —
// его копия для сборок без чтения файла. Расхождение ломает тест
// RunSuiteSam157 (литералы 310/11470) — так задумано.
//
// Детерминизм: единственный источник вариативности — fn::Pcg32 с сидом из
// конфига; вся геометрия, кроме джиттера, — целочисленные формулы.
// Порядок розыгрыша фиксирован: линии 0..2, внутри линии крипы 0..79,
// на крипа два Range(0,301) (сначала dx, затем dy); затем лагери 0..1,
// внутри слоты 0..9, на крипа снова два Range(0,301) (dx, затем dy).
// Целочисленная арифметика бит-в-бит одинакова на MSVC/Clang, поэтому два
// запуска с одним сидом дают одинаковые байты колонок в любом бинаре.

#include <dota/dota.hpp>
#include <dota/generated/domain_ids.gen.hpp>
#include <fn/rand.hpp>

#include <cstddef>
#include <cstdint>

namespace snapshot_match {

struct Config {
  uint64_t seed = 157;
  uint32_t heroes = 10;
  uint32_t illusions_per_hero = 3;
  uint32_t lane_creeps = 240;  // 3 линии x 80
  uint32_t neutrals = 20;      // 2 лагеря x 10
  uint32_t towers = 8;         // 4 + 4 стоящих
  uint32_t couriers = 2;
  uint32_t tracking_projectiles = 60;
  uint32_t mutate_creeps = 24;  // первые N крипов получают урон на тике B
  // Параметры мутации тика B и нарезки — один в один с mutate_per_tick /
  // chunk_sizes из bench/snapshot_match.json (файл — канон).
  uint32_t drifting_hero_rows = 40;  // первые N геройских строк дрейфуют
  float hp_damage = 50.0f;          // урон каждой строке из mutate_creeps
  float drift_dx = 16.0f;           // drift_xy[0]
  float drift_dy = -16.0f;          // drift_xy[1]
  bool late_game = true;            // поздняя игра (уровень 25, разводка)
  size_t chunk_sizes[3] = {4096, 8192, 16384};
};

inline constexpr size_t kHeroRows(const Config& c) noexcept {
  return static_cast<size_t>(c.heroes) +
         static_cast<size_t>(c.heroes) * c.illusions_per_hero;
}

// Строки снимка в порядке раскладки SoA хоста: герои (включая иллюзии),
// затем крипы, башни, курьеры (см. RebuildSoACacheLocked). Формула повторяет
// циклы BuildFullMatchInfos один в один (целочисленное деление включительно).
inline constexpr size_t Rows(const Config& c) noexcept {
  return kHeroRows(c) + 3 * (c.lane_creeps / 3) + 2 * (c.neutrals / 2) +
         c.towers + c.couriers;
}

// Байт на строку SoA: Handle(8) + Vec3(12) + hp/max_hp/mana(4x3) +
// team(1) + flags(4) = 37.
inline constexpr size_t kBytesPerRow =
    sizeof(dota::Handle) + sizeof(dota::Vec3) + 3 * sizeof(float) +
    sizeof(uint8_t) + sizeof(uint32_t);

inline constexpr size_t ColumnBytes(const Config& c) noexcept {
  return Rows(c) * kBytesPerRow;
}

static_assert(sizeof(dota::Handle) == 8, "SoA handle row width");
static_assert(sizeof(dota::Vec3) == 12, "SoA position row width");
static_assert(kBytesPerRow == 37, "SAM-157 scene budget pins 37 B/row");
// Канон: 10 + 30 + 240 + 20 + 8 + 2 = 310 строк, 310 * 37 = 11470 байт.
static_assert(Rows(Config{}) == 310, "full-match scene is 310 rows");
static_assert(ColumnBytes(Config{}) == 11470, "full-match columns are 11470 B");

inline void UnitNames(dota::EntityKind kind, const char*& unit_name,
                      const char*& class_name) noexcept {
  switch (kind) {
    case dota::EntityKind::Tower:
      unit_name = "C_DOTA_BaseNPC_Tower";
      class_name = "C_DOTA_BaseNPC_Tower";
      return;
    case dota::EntityKind::Courier:
      unit_name = "npc_dota_courier";
      class_name = "C_DOTA_Unit_Courier";
      return;
    case dota::EntityKind::Creep:
      unit_name = "C_DOTA_BaseNPC_Creep_Lane";
      class_name = "C_DOTA_BaseNPC_Creep_Lane";
      return;
    default:
      unit_name = "npc_dota_hero_sam157";
      class_name = "C_DOTA_BaseNPC_Hero";
      return;
  }
}

inline dota::Hash32 UnitNameHash(dota::EntityKind kind, bool neutral) noexcept {
  using dota::UnitClassId;
  if (kind == dota::EntityKind::Tower)
    return static_cast<dota::Hash32>(UnitClassId::Tower);
  if (kind == dota::EntityKind::Courier)
    return static_cast<dota::Hash32>(UnitClassId::Courier);
  if (kind == dota::EntityKind::Creep)
    return static_cast<dota::Hash32>(neutral ? UnitClassId::CreepNeutral
                                             : UnitClassId::CreepLane);
  return 0;
}

// Поздняя игра: герои 25 уровня разведены по карте, иллюзии рядом.
inline void HeroPos(uint32_t i, int& x, int& y) noexcept {
  static const int kPos[10][2] = {{-6400, -6200}, {-2000, -1800},
                                  {1500, 1200},   {4200, -800},
                                  {-800, 3400},   {6200, 6000},
                                  {1800, 2200},   {-1600, -1400},
                                  {-4300, 900},   {900, -3600}};
  x = kPos[i % 10][0];
  y = kPos[i % 10][1];
}

// Заполняет out[0, cap) дескрипторами юнитов сцены. Возвращает число
// записанных (<= Rows(cfg)); при тесном буфере пишет префикс по порядку
// раскладки SoA. Пик крипов: волны по 20 вдоль трёх диагоналей.
inline size_t BuildFullMatchInfos(dota::HeroInfo* out, size_t cap,
                                 const Config& cfg) noexcept {
  if (!out || cap == 0)
    return 0;
  fn::Pcg32 rng(cfg.seed);
  size_t w = 0;
  auto emit = [&](const dota::HeroInfo& in) {
    if (w < cap)
      out[w++] = in;
  };
  for (uint32_t i = 0; i < cfg.heroes; ++i) {
    dota::HeroInfo h{};
    h.kind = dota::EntityKind::Hero;
    h.team = i < 5 ? dota::Team::Radiant : dota::Team::Dire;
    h.is_alive = true;
    int x = 0, y = 0;
    HeroPos(i, x, y);
    h.pos = dota::Vec3{static_cast<float>(x), static_cast<float>(y), 128.0f};
    h.hp = static_cast<float>(1800 + (i * 137u) % 600u);
    h.max_hp = 2400.0f;
    h.mana = 1200.0f;
    h.max_mana = 1500.0f;
    h.level = 25;
    h.move_speed = 300.0f;
    emit(h);
    for (uint32_t k = 0; k < cfg.illusions_per_hero; ++k) {
      dota::HeroInfo ill = h;
      ill.is_illusion = true;
      ill.hp = 600.0f;
      ill.max_hp = 600.0f;
      ill.pos.x += static_cast<float>(static_cast<int>(k) - 1) * 128.0f;
      ill.pos.y += static_cast<float>(static_cast<int>(k % 2u) * 128 - 64);
      emit(ill);
    }
  }
  const uint32_t per_lane = cfg.lane_creeps / 3;
  for (uint32_t l = 0; l < 3; ++l) {
    const int off = static_cast<int>(l) - 1;
    for (uint32_t j = 0; j < per_lane; ++j) {
      const int jx = static_cast<int>(rng.Range(0u, 301u)) - 150;
      const int jy = static_cast<int>(rng.Range(0u, 301u)) - 150;
      const int t = -6300 + static_cast<int>(j) * 160;
      dota::HeroInfo cr{};
      cr.kind = dota::EntityKind::Creep;
      cr.name_hash = UnitNameHash(dota::EntityKind::Creep, false);
      cr.team = ((j / 20u) % 2u == 0) ? dota::Team::Radiant : dota::Team::Dire;
      cr.is_alive = true;
      cr.pos = dota::Vec3{static_cast<float>(t + off * 1200 + jx),
                          static_cast<float>(t - off * 1200 + jy), 128.0f};
      cr.hp = static_cast<float>(300 + (j * 53u + l * 17u) % 251u);
      cr.max_hp = 550.0f;
      cr.move_speed = 325.0f;
      cr.level = 1;
      emit(cr);
    }
  }
  for (uint32_t c = 0; c < 2; ++c) {
    const int bx = c == 0 ? -1800 : 2000;
    const int by = c == 0 ? 1800 : -2200;
    for (uint32_t s = 0; s < cfg.neutrals / 2; ++s) {
      const int jx = static_cast<int>(rng.Range(0u, 301u)) - 150;
      const int jy = static_cast<int>(rng.Range(0u, 301u)) - 150;
      dota::HeroInfo nc{};
      nc.kind = dota::EntityKind::Creep;
      nc.name_hash = UnitNameHash(dota::EntityKind::Creep, true);
      nc.team = dota::Team::Neutral;
      nc.is_alive = true;
      nc.pos = dota::Vec3{
          static_cast<float>(bx + static_cast<int>(s % 5u) * 128 + jx),
          static_cast<float>(by + static_cast<int>(s / 5u) * 128 + jy),
          128.0f};
      nc.hp = 400.0f;
      nc.max_hp = 400.0f;
      nc.move_speed = 300.0f;
      nc.level = 1;
      emit(nc);
    }
  }
  static const int kTowers[8][2] = {{-6600, -6400}, {-4600, -4800},
                                    {0, -3000},     {3000, 0},
                                    {6600, 6400},   {4600, 4800},
                                    {0, 3000},      {-3000, 0}};
  for (uint32_t i = 0; i < cfg.towers; ++i) {
    dota::HeroInfo tw{};
    tw.kind = dota::EntityKind::Tower;
    tw.name_hash = UnitNameHash(dota::EntityKind::Tower, false);
    tw.team = i < 4 ? dota::Team::Radiant : dota::Team::Dire;
    tw.is_alive = true;
    tw.pos = dota::Vec3{static_cast<float>(kTowers[i % 8][0]),
                        static_cast<float>(kTowers[i % 8][1]), 256.0f};
    tw.hp = 1800.0f;
    tw.max_hp = 1800.0f;
    tw.attack_range = 750.0f;
    emit(tw);
  }
  for (uint32_t i = 0; i < cfg.couriers; ++i) {
    dota::HeroInfo co{};
    co.kind = dota::EntityKind::Courier;
    co.name_hash = UnitNameHash(dota::EntityKind::Courier, false);
    co.team = i == 0 ? dota::Team::Radiant : dota::Team::Dire;
    co.is_alive = true;
    co.pos = dota::Vec3{i == 0 ? -6600.0f : 6600.0f,
                        i == 0 ? -6100.0f : 6100.0f, 128.0f};
    co.hp = 150.0f;
    co.max_hp = 150.0f;
    co.move_speed = 350.0f;
    emit(co);
  }
  return w;
}

// Мутация тика B: первые drifting_hero_rows геройских строк дрейфуют на
// (drift_dx, drift_dy), первые mutate_creeps крипов получают -hp_damage hp.
// Значения — из cfg (канон — mutate_per_tick в bench/snapshot_match.json).
// Детерминирована (формулы, без RNG).
inline void MutateFullMatchInfos(dota::HeroInfo* infos, size_t n,
                                const Config& cfg) noexcept {
  if (!infos)
    return;
  const size_t heroes = kHeroRows(cfg);
  size_t drift_n = cfg.drifting_hero_rows;
  if (drift_n > heroes)
    drift_n = heroes;
  for (size_t i = 0; i < n && i < drift_n; ++i) {
    infos[i].pos.x += cfg.drift_dx;
    infos[i].pos.y += cfg.drift_dy;
  }
  for (size_t k = 0; k < cfg.mutate_creeps && heroes + k < n; ++k) {
    float& hp = infos[heroes + k].hp;
    const float floor = cfg.hp_damage + 1.0f;
    hp = hp > floor ? hp - cfg.hp_damage : 1.0f;
  }
}

}  // namespace snapshot_match
