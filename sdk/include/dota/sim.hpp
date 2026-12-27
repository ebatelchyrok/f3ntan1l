#pragma once

// SAM-228 [plan v3 W-01…W-05, W-17; В6-1]: дешёвая ветка мира — Fork, Sim,
// модель симуляции и уровни точности.
//
// Fork снимка с копированием при записи: ветка держит указатель на родителя
// и журнал дельт (индекс + строка), Fork не обнуляет inline-массив (журнал
// переиспользуется без зануления; NRVO строит ребёнка прямо в слоте
// возврата) и копирует только шапку (сотни байт) плюс живые strikes;
// первая запись в строку копирует одну строку. Стоимость форка ограничена
// размером изменений: DirtyRows()/ForkCostBytes(). Память ветви — обычные
// байты значения: размещение через fn::mem::BranchHeap держит ветку в арене
// ветви (см. тест RunSuiteSam228). Уничтожение — забыть значение (арена
// сбрасывается целиком, обхода объектов нет).
//
// Borrow-правило (как Branch в value_kinds.hpp: ветвь не дольше выдавшего
// контекста): корень заморожен, пока жив хоть один форк; мутация корня при
// живых детях и чтение ветви после неё упираются в FN_ASSERT, который через
// PanicAbort обрывает плагин в любой сборке.
//
// Sim<T> (типизированный вид ветви, value_kinds.hpp) с этим миром связывается только
// явным преобразованием: Unit::FromFrozen(handle, snap.Frozen()) —
// неявных путей из Live/Now/Snap/Sim в World нет (ловушка AddUnit(T)
// с [SAM228-E01], негативный тест e52).
//
// Модель (W-03, scope задачи: шаг времени, движение, атаки, способности,
// откаты): движение по прямой, автоатаки (точка удара, интервал, полёт
// снаряда, броня, сопротивление магии, уклонение, крит), способности (точка
// каста, мана, перезарядка, круг-сплэш), модификаторы (стан, сало, слоу как
// абсолютные сроки), ресурсы (здоровье/мана/реген/щит). Откаты — абсолютные
// моменты времени, тикать нечего. Ветка только читает мир и считает прогноз;
// ордеров в игру не выпускает (нет вызовов Order_*: только данные).
//
// Уровни точности (W-04) выбираются задачей через SimConfig::fidelity:
// Coarse — движение по прямой, средний урон (первый удар сразу, дальше по
// одному на каждый интервал в горизонте), без снарядов (один прыжок);
// Normal — точки каста, полёт снарядов, модификаторы (подшаги по тикам);
// Fine — плюс детерминированный разброс через fn::Rng (крит/уклонение).
// Детерминизм (W-05): фиксированный порядок обхода, один и тот же сид —
// один и тот же Hash; Fork делит Rng через Rng::Fork.
//
// W-17 без правки хоста: неизвестная механика описывается данными
// (AbilitySpec::known == false → HasUnknown/UnknownCount, урон идёт как
// указано, уверенность снижает потребитель) или кодом через CastCustom
// (явная noexcept-функция вида (World&, caster, target): стан Хекса ниже
// в тестах — образец).
//
// shortcut: сетки проходимости нет (движение по прямой; прыжки Advance на
// большие dt точны именно поэтому; апгрейд — dota::nav как предикат клетки);
// shortcut: золота/опыта, вышек, лагерей, дня/ночи и тумана нет (вне scope
// задачи; апгрейд — новые поля Unit + строки в Advance); shortcut: слота
// CastAt(pos) нет — только Cast по цели + radius-сплэш (апгрейд — Strike
// с точкой вместо цели); shortcut: журнал дельт inline на kCapacity строк
// (переполнения нет: дельт не больше логических строк, апгрейд не нужен).
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, fn::Option/fn::Rng; без исключений/RTTI/
// STL-контейнеров, без статики, всё noexcept. Макросов нет (AGENTS.md §5).
// Все функции ниже — с 4-полевым doc-блоком (гейт tools/api_docs.py).

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "dota/value_kinds.hpp"
#include "fn/crt.hpp"
#include "fn/hash.hpp"
#include "fn/math.hpp"
#include "fn/option.hpp"
#include "fn/rand.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota::sim {

// What: индекс «нет цели» для attack_target (пустой приказ атаки).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kNoIndex = 0xFFFFFFFFu;

// What: число слотов способностей в строке (комбо умещается, строка ~230 Б).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kAbilitySlots = 4u;

// What: ёмкость мира (строк): драка 5х5 + крипы/варды/иллюзии в одном чанке.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kUnitCapacity = 24u;

// What: слотов в полёте (точки каста + снаряды); переполнение сбрасывает
// самый старый (детерминировано).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kStrikeCapacity = 8u;

// What: настраиваемые константы модели (AGENTS.md §2: механика — только
// через именованную структуру конфигурации, не литералы в коде).
// Low-level:plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct SimTuning {
  float tick_dt = 1.0f / 30.0f;
  float armor_factor = 0.06f;
  float default_move_speed = 300.0f;
  float default_attack_damage = 50.0f;
  float default_attack_range = 150.0f;
  float default_attack_point = 0.3f;
  float default_attack_interval = 1.7f;
  float default_projectile_speed = 900.0f;
  float default_crit_mult = 2.0f;
  float max_advance_sec = 30.0f;
  uint32_t max_substeps = 1024u;
};

// What: тюнинг модели по умолчанию (тик 30 Гц, формула брони Доты).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr SimTuning kDefaultTuning{};

// What: уровень точности модели (W-04): выбирается задачей в SimConfig.
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class Fidelity : uint8_t { Coarse = 0, Normal = 1, Fine = 2 };

// What: вид урона строки/способности (W-03: тип урона, сопротивление магии).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class DamageKind : uint8_t { Physical = 0, Magical = 1, Pure = 2 };

// What: итог попытки каста (текст ошибки — часть API: порядок проверок
// зафиксирован: BadSlot (диапазон), CasterDead, Stunned, Silenced,
// BadSlot (пустой слот), TargetDead, OutOfRange, NoMana, OnCooldown,
// затем Ok).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class CastVerdict : uint8_t {
  Ok = 0,
  BadSlot = 1,
  CasterDead = 2,
  Stunned = 3,
  Silenced = 4,
  TargetDead = 5,
  NoMana = 6,
  OnCooldown = 7,
  OutOfRange = 8
};

// What: конфигурация ветви: точность, шаг Step(), плановый горизонт поиска
// и сид (W-04/W-05). Горизонт читает вызывающий код (длина Advance задаётся
// аргументом dt, Step берёт cfg.step); модель это поле не читает.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct SimConfig {
  Fidelity fidelity = Fidelity::Normal;
  Duration step = Duration{kDefaultTuning.tick_dt};
  Duration horizon = Duration{3.0f};
  uint64_t seed = 1u;
};

// What: описание способности данными (W-03/W-17): мана, откат, точка каста,
// урон, круг-сплэш, дальность (0 — без проверки дальности, иначе каст вне
// range даёт OutOfRange); known == false — механика модели неизвестна
// (урон идёт как указан, ветвь помечается HasUnknown).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AbilitySpec {
  Hash32 id = 0;
  float mana_cost = 0.0f;
  float cooldown = 0.0f;
  float cast_point = 0.0f;
  float damage = 0.0f;
  DamageKind kind = DamageKind::Magical;
  float radius = 0.0f;
  float range = 0.0f;
  bool known = true;
};

// What: строка симуляции (юнит ветви): позиция, приказы, ресурсы, кулдауны
// как абсолютные сроки, слоты способностей. Тривиально копируема, без vtable.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Unit {
  Handle id{};
  Vec3 pos{};
  Vec3 move_target{};
  bool has_move = false;
  bool alive = true;
  bool has_attack = false;
  uint8_t team = 0u;
  uint32_t attack_target = kNoIndex;
  float hp = 0.0f;
  float max_hp = 1.0f;
  float mana = 0.0f;
  float max_mana = 0.0f;
  float hp_regen = 0.0f;
  float mana_regen = 0.0f;
  float move_speed = kDefaultTuning.default_move_speed;
  float attack_damage = kDefaultTuning.default_attack_damage;
  float attack_range = kDefaultTuning.default_attack_range;
  float attack_point = kDefaultTuning.default_attack_point;
  float attack_interval = kDefaultTuning.default_attack_interval;
  float projectile_speed = kDefaultTuning.default_projectile_speed;
  float armor = 0.0f;
  float magic_resist = 0.0f;
  float evasion = 0.0f;
  float crit_chance = 0.0f;
  float crit_mult = kDefaultTuning.default_crit_mult;
  float shield = 0.0f;
  float attack_ready_at = 0.0f;
  float stun_until = 0.0f;
  float slow_until = 0.0f;
  float slow_factor = 1.0f;
  float silence_until = 0.0f;
  AbilitySpec abilities[kAbilitySlots]{};
  float ability_ready_at[kAbilitySlots]{};
  // What: явное преобразование замороженной строки снимка в строку ветви
  // (единственный путь Snap -> World: колонки есть, остальное — тюнинг
  // по умолчанию; caller уточняет поля напрямую — они публичные).
  // Low-level: копия полей FrozenRow + CurrentEpoch не читает (эпоху ставит
  // World::Capture); вербов не вызывает.
  // Cost: одна копия строки, без аллокаций и локов.
  // Thread: любой (FrozenRow — свои байты, без контекста).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия строки, без аллокаций и локов.
  // Source: —
  // Since: —
  static Unit FromFrozen(Handle id, const FrozenRow &row) noexcept {
    Unit u;
    u.id = id;
    u.pos = row.Pos();
    u.hp = row.Hp();
    u.max_hp = row.MaxHp() > 0.0f ? row.MaxHp() : 1.0f;
    u.mana = row.Mana();
    u.max_mana = row.Mana();
    u.team = row.Team();
    u.alive = row.HasRow() && row.Alive();
    return u;
  }
};

namespace detail {

// What: летящий урон (точка каста + снаряд): срабатывает в Advance, когда
// время ветви дойдёт до at; evaded заранее брошен в Fine.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any (внутри ветви).
struct Strike {
  float at = 0.0f;
  float damage = 0.0f;
  float radius = 0.0f;
  uint32_t target = kNoIndex;
  uint32_t caster = kNoIndex;
  DamageKind kind = DamageKind::Magical;
  bool evaded = false;
};

// What: подмешивание байтов скаляра в FNV-1a 64 (только семантические поля,
// паддинг структур никогда не хешируется — иначе Hash зависел бы от мусора).
// Low-level: побайтовый цикл, ни во что не lowers.
// Cost: O(n) по байтам, без аллокаций и локов.
// Thread: any.
inline uint64_t MixBytes(uint64_t h, const void *p, size_t n) noexcept {
  const unsigned char *b = static_cast<const unsigned char *>(p);
  for (size_t i = 0; i < n; ++i) {
    h ^= static_cast<uint64_t>(b[i]);
    h *= ::fn::kFnv1a64Prime;
  }
  return h;
}

// What: подмешивание скаляра (арифметика/enum) в хеш.
// Low-level: MixBytes над sizeof(T), ни во что не lowers.
// Cost: O(sizeof(T)), без аллокаций и локов.
// Thread: any.
template <typename T> inline uint64_t Mix(uint64_t h, const T &v) noexcept {
  static_assert(std::is_arithmetic_v<T> || std::is_enum_v<T>,
                "sim detail::Mix hashes scalars only");
  return MixBytes(h, &v, sizeof(T));
}

} // namespace detail

class World; // defined below (also re-syncs tools/api_docs.py depth tracking)

// Дешёвая ветка мира (W-01): корень — плотная таблица строк, форк — borrow
// родителя + журнал дельт. Тривиально копируема, без vtable (AGENTS.md §4).
// Ордеров в игру нет по построению (ни одного вызова Order_*).
class World {
  // What: метка приватного конструктора форка (журнал строк и очередь
  // остаются неинициализированными: Fork заполняет шапку, теги и только
  // живые strikes сам).
  // Low-level: пустой тип, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  struct ForkTag {
    explicit ForkTag() noexcept = default;
  };

  // What: заготовка форка (только для Fork): большой журнал НЕ обнуляется,
  // теги сбрасываются (дешёвая защита от чтения мусора), живые strikes
  // докладывает сам Fork.
  // Low-level: инициализация шапки + зануление тегов, вербов нет.
  // Cost: сотни байт, без аллокаций и локов.
  // Thread: owning thread.
  explicit World(ForkTag) noexcept
      : parent_(nullptr), pinned_version_(0u), version_(0u), epoch_(0u),
        time_(0.0f), cfg_{}, rng_{1u}, count_(0u), dirty_(0u), base_size_(0u),
        added_(0u), pending_count_(0u), unknown_(0u), dropped_strikes_(0u) {
    for (uint32_t i = 0; i < kUnitCapacity; ++i)
      tag_[i] = 0u;
  }

public:
  // What: пустой корень с конфигом по умолчанию (Normal, тик, сид 1).
  // Low-level: обнуление полей + Rng(seed), ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  World() noexcept : World(SimConfig{}) {}

  // What: пустой корень с заданной точностью/шагом/горизонтом/сидом
  // (таблицы обнуляются здесь — единственный платящий за это путь).
  // Low-level: копия конфига + Rng(seed) + зануление таблиц, вербов нет.
  // Cost: O(ёмкости), без аллокаций и локов.
  // Thread: any.
  explicit World(SimConfig cfg) noexcept
      : parent_(nullptr), pinned_version_(0u), version_(0u), epoch_(0u),
        time_(0.0f), cfg_(cfg), rng_(cfg.seed), count_(0u), dirty_(0u),
        base_size_(0u), added_(0u), pending_count_(0u), unknown_(0u),
        dropped_strikes_(0u) {
    for (uint32_t i = 0; i < kUnitCapacity; ++i) {
      units_[i] = Unit{};
      tag_[i] = 0u;
    }
    for (uint32_t s = 0; s < kStrikeCapacity; ++s)
      pending_[s] = detail::Strike{};
  }

  // What: снимок текущего мира в ветвь (Fork снимка, W-01): читает SoA-вид
  // хоста одним проходом (как FreezeRow, но батчем), строки без данных
  // колонок получают тюнинг по умолчанию; эпоха — тик хоста (0 — часов нет).
  // Low-level: World_GetSoAView + GameRules_GetTick, вербов мира больше нет.
  // Cost: один скан SoA-колонок, без аллокаций и локов.
  // Thread: игровой поток в фазе чтения тика (колонки — снимок этого тика).
  static World Capture(SimConfig cfg = SimConfig{}) noexcept;

  // What: конфиг ветви (точность/шаг/горизонт/сид).
  // Low-level: копия поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  SimConfig Config() const noexcept { return cfg_; }

  // What: меняет конфиг ветви (точность на выбор задачей, W-04); сид
  // применяется сразу — будущие Fine-броски идут от нового сида.
  // Low-level: копия поля + Rng::Seed + версия++, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: owning thread (корень — пока нет живых форков).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  void SetConfig(SimConfig cfg) noexcept {
    cfg_ = cfg;
    rng_.Seed(cfg.seed);
    BumpVersion();
  }

  // What: уровень точности ветви.
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  Fidelity FidelityLevel() const noexcept { return cfg_.fidelity; }

  // What: меняет точность на ходу (поиск начинает грубо, уточняет лучших).
  // Low-level: запись поля + версия++, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: owning thread (корень — пока нет живых форков).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  void SetFidelity(Fidelity f) noexcept {
    cfg_.fidelity = f;
    BumpVersion();
  }

  // What: число логических строк (корень: count_; ветвь: база + свои новые).
  // Low-level: чтение счётчиков, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return parent_ == nullptr ? count_ : base_size_ + added_;
  }

  // What: эпоха закрепления (тик захвата; 0 — часов хоста не было).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t Epoch() const noexcept { return epoch_; }

  // What: были ли у хоста часы тика (ложь — эпоха неизвестна, как
  // Snap::IsPinned: тик неотличим от непривязанного).
  // Low-level: сравнение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  bool HasClock() const noexcept { return epoch_ != 0u; }

  // What: время ветви (секунды симуляции от захвата).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  Duration Time() const noexcept { return Duration{time_}; }

  // What: тик ветви (30 Гц от времени; W-05: шаг равен тику игры;
  // округление — граница тика при fp-накоплении лежит на ±1e-6).
  // Low-level: деление времени на tick_dt, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t Tick() const noexcept {
    const float dt = kDefaultTuning.tick_dt;
    return dt > 0.0f ? static_cast<uint32_t>(time_ / dt + 0.5f) : 0u;
  }

  // What: версия мутаций (dev-сторож borrow-правила: чтение ветви сверяет
  // версию родителя с закреплённой на Fork).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t Version() const noexcept { return version_; }

  // What: строкa по логическому индексу (ветвь: своя дельта, иначе строка
  // родителя на момент Fork; корень-мутатор при живых детях — FN_ASSERT).
  // Low-level: скан журнала дельт + ссылка на поле, вербов нет.
  // Cost: O(дельт) сравнений, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дельт) сравнений, без аллокаций и локов.
  // Source: —
  // Since: —
  const Unit &Get(uint32_t i) const noexcept {
    if (parent_ != nullptr && parent_->version_ != pinned_version_) {
      FN_ASSERT(false, "sim::World::Get from a fork whose parent moved: "
                       "the root stays frozen while forks are alive");
    }
    if (i >= Size()) {
      FN_ASSERT(false, "sim::World::Get out of range");
      i = 0u;
    }
    if (parent_ == nullptr)
      return units_[i];
    for (uint32_t d = 0; d < dirty_; ++d) {
      if (tag_[d] == i)
        return units_[d];
    }
    return parent_->Get(i);
  }

  // What: добавляет строку (сущность ветви: вард, иллюзия, снаряд как юнит);
  // в ветви — дельтой поверх базы. Пусто, когда таблица полна.
  // Low-level: копия Unit в хвост + версия++, вербов нет.
  // Cost: одна копия строки, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия строки, без аллокаций и локов.
  // Source: —
  // Since: —
  fn::Option<uint32_t> AddUnit(const Unit &u) noexcept {
    if (Size() >= kUnitCapacity)
      return fn::Option<uint32_t>{};
    if (parent_ == nullptr) {
      units_[count_] = u;
      BumpVersion();
      return fn::Option<uint32_t>{count_++};
    }
    const uint32_t idx = base_size_ + added_;
    units_[dirty_] = u;
    tag_[dirty_] = idx;
    ++dirty_;
    ++added_;
    BumpVersion();
    return fn::Option<uint32_t>{idx};
  }

  // What: ловушка неявного смешения видов (Live/Now/Snap/Sim вместо строки):
  // в World попадают только явные строки Unit (FromFrozen + прямые поля).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename T> fn::Option<uint32_t> AddUnit(const T &) noexcept {
    static_assert(!sizeof(T),
                  "[SAM228-E01] sim::World takes explicit sim rows only: "
                  "build a dota::sim::Unit (Unit::FromFrozen(handle, "
                  "snap.Frozen()) plus explicit fields) instead of passing "
                  "Live/Now/Snap/Sim. See docs/value_kinds.md.");
    return fn::Option<uint32_t>{};
  }

  // What: приказ движения внутри ветви (цель — точка; интеграция в Advance;
  // сбрасывает приказ атаки, как новый ордер в игре). Ложь — плохой индекс
  // или юнит мёртв (стан не мешает отдать приказ, он мешает идти).
  // Low-level: копия точки в строку + версия++, вербов нет.
  // Cost: O(дельт) поиск + копия, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(дельт) поиск + копия, без аллокаций и локов.
  // Source: —
  // Since: —
  bool MoveTo(uint32_t i, Vec3 pos) noexcept {
    if (i >= Size() || !Get(i).alive)
      return false;
    Unit *u = EditRow(i);
    if (u == nullptr)
      return false;
    u->move_target = pos;
    u->has_move = true;
    u->has_attack = false;
    u->attack_target = kNoIndex;
    BumpVersion();
    return true;
  }

  // What: приказ атаки внутри ветви (цель — логический индекс; вне радиуса
  // юнит сближается сам, как attack-move; сбрасывает приказ движения).
  // Ложь — плохой индекс, мёртвый свой/чужой.
  // Low-level: запись цели в строку + версия++, вербов нет.
  // Cost: O(дельт) поиск + копия, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(дельт) поиск + копия, без аллокаций и локов.
  // Source: —
  // Since: —
  bool Attack(uint32_t i, uint32_t target) noexcept {
    if (i >= Size() || target >= Size())
      return false;
    if (!Get(i).alive || !Get(target).alive)
      return false;
    Unit *u = EditRow(i);
    if (u == nullptr)
      return false;
    u->attack_target = target;
    u->has_attack = true;
    u->has_move = false;
    BumpVersion();
    return true;
  }

  // What: способность ветви по слоту (W-03): проверки в порядке BadSlot
  // (слот вне диапазона), CasterDead, Stunned, Silenced, BadSlot (пустой
  // слот), TargetDead, OutOfRange, NoMana, OnCooldown; мана списывается, откат
  // ставится, урон летит Strike'ом (Coarse — сразу, иначе — после точки
  // каста; radius — круг-сплэш). Неизвестная механика (known == false)
  // кастуется как описано и помечает ветвь HasUnknown.
  // Low-level: чтение спеки + запись сроков + очередь Strike, вербов нет.
  // Cost: O(дельт) поиски, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(дельт) поиски, без аллокаций и локов.
  // Source: —
  // Since: —
  CastVerdict Cast(uint32_t i, uint32_t slot, uint32_t target) noexcept {
    if (slot >= kAbilitySlots)
      return CastVerdict::BadSlot;
    if (i >= Size())
      return CastVerdict::CasterDead;
    const Unit &ro = Get(i);
    if (!ro.alive)
      return CastVerdict::CasterDead;
    if (time_ < ro.stun_until)
      return CastVerdict::Stunned;
    if (time_ < ro.silence_until)
      return CastVerdict::Silenced;
    const AbilitySpec spec = ro.abilities[slot];
    if (spec.id == 0u)
      return CastVerdict::BadSlot;
    if (target >= Size() || !Get(target).alive)
      return CastVerdict::TargetDead;
    if (spec.range > 0.0f) {
      const Unit &tv = Get(target);
      const float rdx = tv.pos.x - ro.pos.x;
      const float rdy = tv.pos.y - ro.pos.y;
      if (rdx * rdx + rdy * rdy > spec.range * spec.range)
        return CastVerdict::OutOfRange;
    }
    if (ro.mana < spec.mana_cost)
      return CastVerdict::NoMana;
    if (time_ < ro.ability_ready_at[slot])
      return CastVerdict::OnCooldown;
    Unit *u = EditRow(i);
    if (u == nullptr)
      return CastVerdict::CasterDead;
    u->mana = ro.mana >= spec.mana_cost ? ro.mana - spec.mana_cost : 0.0f;
    u->ability_ready_at[slot] = time_ + spec.cooldown;
    if (!spec.known)
      ++unknown_;
    ScheduleStrike(i, target, spec.damage, spec.kind, spec.radius, spec.cast_point);
    BumpVersion();
    return CastVerdict::Ok;
  }

  // What: изменяемая строка для механик кодом (W-17): материализует дельту;
  // null — плохой индекс. Обычный код пользуется MoveTo/Attack/Cast.
  // Low-level: EditRow (копия строки при промахе) + версия++, вербов нет.
  // Cost: O(дельт) сравнений, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дельт) сравнений, без аллокаций и локов.
  // Source: —
  // Since: —
  Unit *Mutable(uint32_t i) noexcept {
    Unit *u = EditRow(i);
    if (u != nullptr)
      BumpVersion();
    return u;
  }

  // What: механика кодом без правки хоста (W-17): явная noexcept-функция
  // (World&, caster, target) применяется сразу (стан Хекса, развеивание);
  // строки меняет через Mutable, читает через Get.
  // Low-level: прямой вызов указателя, вербов нет.
  // Cost: вызов + версия++, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — вызов + версия++, без аллокаций и локов.
  // Source: —
  // Since: —
  void CastCustom(uint32_t caster, uint32_t target,
                  void (*mechanic)(World &, uint32_t, uint32_t) noexcept) noexcept {
    if (mechanic == nullptr)
      return;
    if (caster >= Size() || target >= Size())
      return;
    mechanic(*this, caster, target);
    BumpVersion();
  }

  // What: шаг времени ветви (W-05: тик 30 Гц; Coarse — один прыжок с серией
  // ударов (первый сразу + по одному на интервал в горизонте), Normal/Fine —
  // подшаги не крупнее тика; прыжок к событию бесплатен: препятствий нет,
  // движение линейно). Движение, сближение, триггеры атак, точки каста,
  // снаряды, реген, откаты — абсолютными сроками. dt свыше max_advance_sec
  // (30 с) урезается до него: вызывающий видит итог через Time().
  // Low-level: интегрирование строк + очередь Strike, вербов нет.
  // Cost: O(подшаги x строки + strikes), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(подшаги x строки + strikes), без аллокаций и локов.
  // Source: —
  // Since: —
  void Advance(Duration dt) noexcept {
    float h = dt.seconds > 0.0f ? dt.seconds : 0.0f;
    if (h <= 0.0f)
      return;
    if (h > kDefaultTuning.max_advance_sec)
      h = kDefaultTuning.max_advance_sec;
    if (cfg_.fidelity == Fidelity::Coarse) {
      const float t0 = time_;
      time_ += h;
      IntegrateMotion(h);
      TriggerAttacksCoarse(t0, h);
      ProcessStrikes();
      ApplyRegen(h);
      BumpVersion();
      return;
    }
    const float tick = kDefaultTuning.tick_dt;
    uint32_t n = tick > 0.0f ? static_cast<uint32_t>(h / tick + 0.999999f) : 1u;
    if (n < 1u)
      n = 1u;
    if (n > kDefaultTuning.max_substeps)
      n = kDefaultTuning.max_substeps;
    const float sub = h / static_cast<float>(n);
    for (uint32_t s = 0; s < n; ++s) {
      time_ += sub;
      IntegrateMotion(sub);
      TriggerAttacks();
      ProcessStrikes();
      ApplyRegen(sub);
    }
    BumpVersion();
  }

  // What: один шаг модели (cfg.step, по умолчанию тик 30 Гц).
  // Low-level: Advance(cfg.step), вербов нет.
  // Cost: как Advance на один тик, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — как Advance на один тик, без аллокаций и локов.
  // Source: —
  // Since: —
  void Step() noexcept { Advance(cfg_.step); }

  // What: дешёвый форк (W-01): ребёнок заимствует родителя (таблица ссылок),
  // строки общие до первой записи; Rng делится через Fork, эпоха и время
  // закрепляются, очередь в полёте и счётчики unknown/dropped наследуются
  // (состояние мира, не превышающее kStrikeCapacity). DirtyRows ребёнка — 0.
  // Только на lvalue: форк временного умирал бы вместе с родителем.
  // Low-level: шапка + Rng::Fork + только живые strikes (журнал строк не
  // зануляется и не копируется: NRVO строит ребёнка в слоте возврата),
  // вербов нет.
  // Cost: сотни байт, без аллокаций и локов.
  // Thread: owning thread (родитель после этого заморожен — borrow-правило).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — сотни байт, без аллокаций и локов.
  // Source: —
  // Since: —
  World Fork() const & noexcept {
    World child(ForkTag{});
    child.parent_ = this;
    child.pinned_version_ = version_;
    child.epoch_ = epoch_;
    child.time_ = time_;
    child.cfg_ = cfg_;
    child.rng_ = rng_.Fork("fork");
    child.base_size_ = Size();
    child.count_ = 0u;
    child.dirty_ = 0u;
    child.added_ = 0u;
    for (uint32_t s = 0; s < pending_count_; ++s)
      child.pending_[s] = pending_[s];
    child.pending_count_ = pending_count_;
    child.unknown_ = unknown_;
    child.dropped_strikes_ = dropped_strikes_;
    return child;
  }

  // What: изменённых строк в журнале (0 у свежего форка; мера «размера
  // изменений», которым ограничена стоимость форка).
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t DirtyRows() const noexcept { return parent_ == nullptr ? 0u : dirty_; }

  // What: байты стоимости форка (шапка + изменённые строки + strikes
  // в полёте): верхняя граница копирования при Fork/первых записях.
  // Low-level: арифметика счётчиков, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  size_t ForkCostBytes() const noexcept {
    size_t header = sizeof(World) - sizeof(units_) - sizeof(tag_) - sizeof(pending_);
    size_t dirty = parent_ == nullptr ? 0u : static_cast<size_t>(dirty_) * sizeof(Unit);
    return header + dirty + static_cast<size_t>(pending_count_) * sizeof(detail::Strike);
  }

  // What: ветвь содержит неизвестную механику (W-03/W-17: оценка должна
  // снизить уверенность, а не делать вид, что всё точно).
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  bool HasUnknown() const noexcept { return unknown_ != 0u; }

  // What: число применений неизвестных механик в ветви.
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t UnknownCount() const noexcept { return unknown_; }

  // What: strikes в полёте (Normal/Fine — точки каста и снаряды ждут своего
  // времени; Coarse — задержка нулевая, но strike живёт до ближайшего
  // Advance: сразу после Cast может быть 1, после Advance — снова 0).
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t PendingCount() const noexcept { return pending_count_; }

  // What: сброшенных strikes при переполнении очереди (счётчик профайлера
  // ветви: перебор, упирающийся в kStrikeCapacity, виден здесь).
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t DroppedStrikes() const noexcept { return dropped_strikes_; }

  // What: детерминированный отпечаток состояния (время, все семантические
  // поля строк, очередь strikes, unknown, Rng, конфиг): одна и та же ветка
  // + одни и те же вводы — один и тот же хеш (транспозиции поиска W-09,
  // тесты детерминизма). Миры с разным будущим (сало, приказы, слоу,
  // снаряды в полёте) дают разный хеш. Адреса не хешируются.
  // Low-level: FNV-1a 64 по семантическим полям (без паддинга), вербов нет.
  // Cost: O(строки + strikes), без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки + strikes), без аллокаций и локов.
  // Source: —
  // Since: —
  uint64_t Hash() const noexcept {
    uint64_t h = ::fn::kFnv1a64Offset;
    h = detail::Mix(h, time_);
    h = detail::Mix(h, Size());
    h = detail::Mix(h, static_cast<uint8_t>(cfg_.fidelity));
    h = detail::Mix(h, cfg_.seed);
    const uint32_t n = Size();
    for (uint32_t i = 0; i < n; ++i) {
      const Unit &u = Get(i);
      h = detail::Mix(h, u.id.raw);
      h = detail::Mix(h, u.pos.x);
      h = detail::Mix(h, u.pos.y);
      h = detail::Mix(h, u.pos.z);
      h = detail::Mix(h, u.move_target.x);
      h = detail::Mix(h, u.move_target.y);
      h = detail::Mix(h, u.move_target.z);
      h = detail::Mix(h, u.has_move);
      h = detail::Mix(h, u.alive);
      h = detail::Mix(h, u.has_attack);
      h = detail::Mix(h, u.team);
      h = detail::Mix(h, u.attack_target);
      h = detail::Mix(h, u.hp);
      h = detail::Mix(h, u.max_hp);
      h = detail::Mix(h, u.mana);
      h = detail::Mix(h, u.max_mana);
      h = detail::Mix(h, u.hp_regen);
      h = detail::Mix(h, u.mana_regen);
      h = detail::Mix(h, u.move_speed);
      h = detail::Mix(h, u.attack_damage);
      h = detail::Mix(h, u.attack_range);
      h = detail::Mix(h, u.attack_point);
      h = detail::Mix(h, u.attack_interval);
      h = detail::Mix(h, u.projectile_speed);
      h = detail::Mix(h, u.armor);
      h = detail::Mix(h, u.magic_resist);
      h = detail::Mix(h, u.evasion);
      h = detail::Mix(h, u.crit_chance);
      h = detail::Mix(h, u.crit_mult);
      h = detail::Mix(h, u.shield);
      h = detail::Mix(h, u.attack_ready_at);
      h = detail::Mix(h, u.stun_until);
      h = detail::Mix(h, u.slow_until);
      h = detail::Mix(h, u.slow_factor);
      h = detail::Mix(h, u.silence_until);
      for (uint32_t s = 0; s < kAbilitySlots; ++s) {
        h = detail::Mix(h, u.abilities[s].id);
        h = detail::Mix(h, u.abilities[s].mana_cost);
        h = detail::Mix(h, u.abilities[s].cooldown);
        h = detail::Mix(h, u.abilities[s].cast_point);
        h = detail::Mix(h, u.abilities[s].damage);
        h = detail::Mix(h, u.abilities[s].kind);
        h = detail::Mix(h, u.abilities[s].radius);
        h = detail::Mix(h, u.abilities[s].range);
        h = detail::Mix(h, u.abilities[s].known);
        h = detail::Mix(h, u.ability_ready_at[s]);
      }
    }
    h = detail::Mix(h, pending_count_);
    for (uint32_t k = 0; k < pending_count_; ++k) {
      const detail::Strike &s = pending_[k];
      h = detail::Mix(h, s.at);
      h = detail::Mix(h, s.damage);
      h = detail::Mix(h, s.radius);
      h = detail::Mix(h, s.target);
      h = detail::Mix(h, s.caster);
      h = detail::Mix(h, s.kind);
      h = detail::Mix(h, s.evaded);
    }
    h = detail::Mix(h, unknown_);
    const fn::RngState st = rng_.Save();
    h = detail::MixBytes(h, &st, sizeof(st));
    return h;
  }

private:
  const World *parent_ = nullptr;
  uint32_t pinned_version_ = 0u;
  uint32_t version_ = 0u;
  uint32_t epoch_ = 0u;
  float time_ = 0.0f;
  SimConfig cfg_{};
  fn::Rng rng_{1u};
  // Без NSDMI: обычный корень обнуляет их в World(SimConfig), форк через
  // ForkTag оставляет журнал и очередь неинициализированными (дешёвый Fork).
  Unit units_[kUnitCapacity];
  uint32_t tag_[kUnitCapacity];
  uint32_t count_ = 0u;
  uint32_t dirty_ = 0u;
  uint32_t base_size_ = 0u;
  uint32_t added_ = 0u;
  detail::Strike pending_[kStrikeCapacity];
  uint32_t pending_count_ = 0u;
  uint32_t unknown_ = 0u;
  uint32_t dropped_strikes_ = 0u;

  // What: счётчик мутаций (сторож borrow-правила для живых форков).
  // Low-level: инкремент поля, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  void BumpVersion() noexcept { ++version_; }

  // What: локальная строка для записи (COW: первая запись копирует строку
  // родителя в журнал; null — плохой индекс или мёртвый юнит... нет:
  // null только при плохом индексе; мёртвые строки пишутся (труп — данные)).
  // Low-level: скан журнала + копия строки при промахе, вербов нет.
  // Cost: O(дельт) сравнений, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дельт) сравнений, без аллокаций и локов.
  // Source: —
  // Since: —
  Unit *EditRow(uint32_t i) noexcept {
    if (i >= Size())
      return nullptr;
    if (parent_ == nullptr)
      return &units_[i];
    for (uint32_t d = 0; d < dirty_; ++d) {
      if (tag_[d] == i)
        return &units_[d];
    }
    units_[dirty_] = parent_->Get(i);
    tag_[dirty_] = i;
    return &units_[dirty_++];
  }

  // What: скорость с учётом замедления (стан обрабатывается вызывающим:
  // стоящий не идёт и не бьёт).
  // Low-level: чтение сроков, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  float SpeedNow(const Unit &u) const noexcept {
    if (time_ < u.slow_until)
      return u.move_speed * u.slow_factor;
    return u.move_speed;
  }

  // What: множитель брони (формула Доты через именованный тюнинг).
  // Low-level: арифметика, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  static float ArmorMult(float armor) noexcept {
    const float k = kDefaultTuning.armor_factor;
    float a = armor >= 0.0f ? armor : -armor;
    float m = 1.0f - k * armor / (1.0f + k * a);
    return m > 0.0f ? m : 0.0f;
  }

  // What: зажим сопротивления магии в [0, 1] (1 — полный иммунитет).
  // Low-level: арифметика, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  static float ResistClamp(float r) noexcept {
    if (r < 0.0f)
      return 0.0f;
    return r < 1.0f ? r : 1.0f;
  }

  // What: кладёт Strike в очередь (переполнение сбрасывает самый старый,
  // детерминировано; Coarse обнуляет задержку сам — урон мгновенный).
  // Low-level: сдвиг очереди при переполнении, вербов нет.
  // Cost: O(strikes), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(strikes), без аллокаций и локов.
  // Source: —
  // Since: —
  void ScheduleStrike(uint32_t caster, uint32_t target, float damage,
                      DamageKind kind, float radius, float delay) noexcept {
    if (cfg_.fidelity == Fidelity::Coarse)
      delay = 0.0f;
    detail::Strike s;
    s.caster = caster;
    s.target = target;
    s.damage = damage;
    s.kind = kind;
    s.radius = radius;
    s.at = time_ + (delay > 0.0f ? delay : 0.0f);
    s.evaded = false;
    if (cfg_.fidelity == Fidelity::Fine && damage > 0.0f && target < Size()) {
      const Unit &victim = Get(target);
      if (victim.alive && victim.evasion > 0.0f) {
        if (rng_.NextFloat01() < victim.evasion)
          s.evaded = true;
      }
      if (!s.evaded && caster < Size()) {
        const Unit &src = Get(caster);
        if (src.alive && src.crit_chance > 0.0f && src.crit_mult > 1.0f) {
          if (rng_.NextFloat01() < src.crit_chance)
            s.damage = damage * src.crit_mult;
        }
      }
    }
    if (pending_count_ >= kStrikeCapacity) {
      for (uint32_t k = 1; k < kStrikeCapacity; ++k)
        pending_[k - 1] = pending_[k];
      pending_[kStrikeCapacity - 1] = s;
      ++dropped_strikes_;
      return;
    }
    pending_[pending_count_++] = s;
  }

  // What: наносит урон одной строке (щит, броня/сопротивление, смерть).
  // Low-level: чтение/запись строки через EditRow, вербов нет.
  // Cost: O(дельт) поиск, без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(дельт) поиск, без аллокаций и локов.
  // Source: —
  // Since: —
  void DealDamage(uint32_t target, float amount, DamageKind kind) noexcept {
    if (amount <= 0.0f || target >= Size())
      return;
    Unit *v = EditRow(target);
    if (v == nullptr || !v->alive)
      return;
    float dmg = amount;
    if (kind == DamageKind::Physical)
      dmg *= ArmorMult(v->armor);
    else if (kind == DamageKind::Magical)
      dmg *= 1.0f - ResistClamp(v->magic_resist);
    if (v->shield > 0.0f) {
      if (v->shield >= dmg) {
        v->shield -= dmg;
        return;
      }
      dmg -= v->shield;
      v->shield = 0.0f;
    }
    v->hp -= dmg;
    if (v->hp <= 0.0f) {
      v->hp = 0.0f;
      v->alive = false;
      v->has_move = false;
      v->has_attack = false;
    }
  }

  // What: сплэш круга (W-03 области): первичная цель + все живые враждебные
  // в радиусе от её позиции на момент удара (своя команда не задевается).
  // Low-level: проход по строкам через DealDamage, вербов нет.
  // Cost: O(строки), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки), без аллокаций и локов.
  // Source: —
  // Since: —
  void DealSplash(uint32_t caster, uint32_t primary, float amount,
                  DamageKind kind, float radius, Vec3 center) noexcept {
    const uint8_t foe = caster < Size() ? Get(caster).team : 0u;
    DealDamage(primary, amount, kind);
    if (radius <= 0.0f)
      return;
    const float r2 = radius * radius;
    const uint32_t n = Size();
    for (uint32_t i = 0; i < n; ++i) {
      if (i == primary)
        continue;
      const Unit &u = Get(i);
      if (!u.alive || u.team == foe)
        continue;
      const float dx = u.pos.x - center.x;
      const float dy = u.pos.y - center.y;
      if (dx * dx + dy * dy <= r2)
        DealDamage(i, amount, kind);
    }
  }

  // What: движение и сближение за подшаг (прямая; недолёт — дальше, перелёт —
  // встать в точку; стан — стоять; attack-move — к живой цели, если вне
  // радиуса; мёртвая цель погоню не держит — идёт приказ движения).
  // Low-level: интегрирование позиций строк, вербов нет.
  // Cost: O(строки), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки), без аллокаций и локов.
  // Source: —
  // Since: —
  void IntegrateMotion(float h) noexcept {
    const uint32_t n = Size();
    for (uint32_t i = 0; i < n; ++i) {
      const Unit &ro = Get(i);
      if (!ro.alive || time_ < ro.stun_until)
        continue;
      Vec3 goal{};
      bool go = false;
      const bool chase = ro.has_attack && ro.attack_target < n &&
                         Get(ro.attack_target).alive;
      if (chase) {
        const Unit &t = Get(ro.attack_target);
        const float dx = t.pos.x - ro.pos.x;
        const float dy = t.pos.y - ro.pos.y;
        if (dx * dx + dy * dy > ro.attack_range * ro.attack_range) {
          goal = t.pos;
          go = true;
        }
      } else if (ro.has_move) {
        goal = ro.move_target;
        go = true;
      }
      if (!go)
        continue;
      Unit *u = EditRow(i);
      if (u == nullptr)
        continue;
      const float dx = goal.x - u->pos.x;
      const float dy = goal.y - u->pos.y;
      const float dist2 = dx * dx + dy * dy;
      if (dist2 <= 1.0f) {
        u->has_move = false;
        continue;
      }
      const float dist = ::fn::Sqrt(dist2);
      float step = SpeedNow(*u) * h;
      if (step >= dist) {
        u->pos.x = goal.x;
        u->pos.y = goal.y;
        u->has_move = false;
      } else if (dist > 0.0f) {
        u->pos.x += dx / dist * step;
        u->pos.y += dy / dist * step;
      }
    }
  }

  // What: серия автоатак Coarse за прыжок [t0, t0 + h]: готовый и доставший
  // (дальность — по конечным позициям) бьёт сразу, дальше — по одному на
  // интервал; урон — напрямую через DealDamage, мимо очереди (снарядов нет,
  // щит считается честно по ударам). Стан/откат сдвигают первый удар.
  // Low-level: счётчик ударов + DealDamage, вербов нет.
  // Cost: O(строки x удары), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки x удары), без аллокаций и локов.
  // Source: —
  // Since: —
  void TriggerAttacksCoarse(float t0, float h) noexcept {
    const uint32_t n = Size();
    const float tend = t0 + h;
    for (uint32_t i = 0; i < n; ++i) {
      const Unit &ro = Get(i);
      if (!ro.alive || !ro.has_attack || ro.attack_target >= n ||
          ro.attack_target == i)
        continue;
      float start = t0;
      if (ro.attack_ready_at > start)
        start = ro.attack_ready_at;
      if (ro.stun_until > start)
        start = ro.stun_until;
      if (start > tend)
        continue;
      const Unit &t = Get(ro.attack_target);
      if (!t.alive)
        continue;
      const float dx = t.pos.x - ro.pos.x;
      const float dy = t.pos.y - ro.pos.y;
      if (dx * dx + dy * dy > ro.attack_range * ro.attack_range)
        continue;
      const float dmg = ro.attack_damage;
      const float iv = ro.attack_interval;
      const uint32_t tgt = ro.attack_target;
      uint32_t count = 1u;
      if (iv > 0.0f)
        count = 1u + static_cast<uint32_t>((tend - start) / iv);
      uint32_t fired = 0u;
      for (uint32_t k = 0; k < count; ++k) {
        if (!Get(tgt).alive)
          break;
        DealDamage(tgt, dmg, DamageKind::Physical);
        ++fired;
      }
      if (Unit *u = EditRow(i); u != nullptr)
        u->attack_ready_at =
            iv > 0.0f ? start + static_cast<float>(fired) * iv : tend;
    }
  }

  // What: триггеры автоатак Normal/Fine (в радиусе, откат готов: Strike
  // с точкой удара и полётом снаряда; Coarse идёт через TriggerAttacksCoarse).
  // Low-level: очередь Strike + сроки готовности, вербов нет.
  // Cost: O(строки), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки), без аллокаций и локов.
  // Source: —
  // Since: —
  void TriggerAttacks() noexcept {
    const uint32_t n = Size();
    for (uint32_t i = 0; i < n; ++i) {
      const Unit &ro = Get(i);
      if (!ro.alive || !ro.has_attack || ro.attack_target >= n)
        continue;
      if (time_ < ro.stun_until)
        continue;
      if (time_ < ro.attack_ready_at)
        continue;
      const Unit &t = Get(ro.attack_target);
      if (!t.alive)
        continue;
      const float dx = t.pos.x - ro.pos.x;
      const float dy = t.pos.y - ro.pos.y;
      const float dist2 = dx * dx + dy * dy;
      if (dist2 > ro.attack_range * ro.attack_range)
        continue;
      const float dist = ::fn::Sqrt(dist2);
      float delay = ro.attack_point;
      if (cfg_.fidelity != Fidelity::Coarse && ro.projectile_speed > 0.0f)
        delay += dist / ro.projectile_speed;
      ScheduleStrike(i, ro.attack_target, ro.attack_damage, DamageKind::Physical, 0.0f, delay);
      if (Unit *u = EditRow(i); u != nullptr)
        u->attack_ready_at = time_ + ro.attack_interval;
    }
  }

  // What: созревшие strikes (at <= time): урон/сплэш через DealSplash.
  // Low-level: проход очереди со swap-remove, вербов нет.
  // Cost: O(strikes), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(strikes), без аллокаций и локов.
  // Source: —
  // Since: —
  void ProcessStrikes() noexcept {
    for (uint32_t k = 0; k < pending_count_;) {
      if (pending_[k].at > time_) {
        ++k;
        continue;
      }
      const detail::Strike s = pending_[k];
      pending_[k] = pending_[pending_count_ - 1];
      --pending_count_;
      if (s.evaded)
        continue;
      if (s.target >= Size() || s.caster >= Size())
        continue;
      if (s.radius > 0.0f) {
        const Vec3 center = Get(s.target).pos;
        DealSplash(s.caster, s.target, s.damage, s.kind, s.radius, center);
      } else {
        DealDamage(s.target, s.damage, s.kind);
      }
    }
  }

  // What: реген живых за подшаг (зажим в максимум).
  // Low-level: арифметика по строкам, вербов нет.
  // Cost: O(строки), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(строки), без аллокаций и локов.
  // Source: —
  // Since: —
  void ApplyRegen(float h) noexcept {
    const uint32_t n = Size();
    for (uint32_t i = 0; i < n; ++i) {
      const Unit &ro = Get(i);
      if (!ro.alive)
        continue;
      if ((ro.hp_regen != 0.0f && ro.hp < ro.max_hp) ||
          (ro.mana_regen != 0.0f && ro.mana < ro.max_mana)) {
        if (Unit *u = EditRow(i); u != nullptr) {
          u->hp += u->hp_regen * h;
          if (u->hp > u->max_hp)
            u->hp = u->max_hp;
          u->mana += u->mana_regen * h;
          if (u->mana > u->max_mana)
            u->mana = u->max_mana;
        }
      }
    }
  }
};

// What: тело World::Capture (определение вне класса — однострочные ctor
// с пустым телом иначе склеиваются с ним в tools/api_docs.py).
// Low-level: World_GetSoAView + GameRules_GetTick, вербов мира больше нет.
// Cost: один скан SoA-колонок, без аллокаций и локов.
// Thread: игровой поток в фазе чтения тика (колонки — снимок этого тика).
// Unit: —
// Thread level: Game
// Phase: игровой поток в фазе чтения тика (колонки — снимок этого тика).
// Price: Cheap — один скан SoA-колонок, без аллокаций и локов.
// Source: —
// Since: —
inline World World::Capture(SimConfig cfg) noexcept {
  World w(cfg);
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->World_GetSoAView)
    return w;
  if (::dota::detail::g_Api->GameRules_GetTick)
    w.epoch_ = ::dota::detail::g_Api->GameRules_GetTick();
  const SoAEntityView v = ::dota::detail::g_Api->World_GetSoAView();
  for (size_t i = 0; i < v.count && w.count_ < kUnitCapacity; ++i) {
    if (!v.handles)
      break;
    Unit u;
    u.id = v.handles[i];
    if (v.positions)
      u.pos = v.positions[i];
    if (v.healths)
      u.hp = v.healths[i];
    if (v.max_healths)
      u.max_hp = v.max_healths[i] > 0.0f ? v.max_healths[i] : 1.0f;
    if (v.manas) {
      u.mana = v.manas[i];
      u.max_mana = v.manas[i];
    }
    if (v.teams)
      u.team = v.teams[i];
    if (v.flags)
      u.alive = (v.flags[i] & SoAEntityView::kFlagAlive) != 0u;
    else
      u.alive = false;
    w.units_[w.count_++] = u;
  }
  return w;
}

} // namespace dota::sim

static_assert(std::is_trivially_copyable_v<dota::sim::Unit>,
              "sim::Unit must stay a trivially copyable row (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::World>,
              "sim::World must stay a trivially copyable value (AGENTS.md p.4)");
static_assert(sizeof(dota::sim::World) <= 8u * 1024u,
              "sim::World must fit one 8 KiB branch chunk (W-01)");

