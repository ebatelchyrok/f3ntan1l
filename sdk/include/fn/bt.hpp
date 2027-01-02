#pragma once

// SAM-202 (plan_v3 Y-09): деревья поведения (BT) в ядре.
//
// Хост поставляет поведение, плагин — только данные: Spec из NodeDesc живёт
// в статической памяти плагина, Tree держит рантайм без кучи и потоков.
// Тикает вызывающий (Game или Worker — где разрешено); побочных эффектов
// кроме leaf-функций вызывающего нет, поэтому дерево в ветви мира даёт тот
// же результат, что на живом (детерминизм при тех же входах).
//
// Покрытие Y-09: Sequence/Selector/Parallel, декораторы Repeat/Retry/
// Timeout/Cooldown/Invert/Guard, реактивные условия (по умолчанию
// прерывают Running-ветвь со сбросом и записью в трассу), общая доска
// Board с типизированными ключами, подграфы (leaf тикает чужой Tree/Chart).
// Статус — общий fn::BrickStatus (Y-02): лист может быть автоматом
// (leaf тикает fn::chart::Chart), узел ждёт Task через fn::AsTask.
// Состояние сохраняется снимком через fn::ser поверх fn::reflect;
// схема выгружается в Graphviz/JSON.

#include "fn/bricks.hpp"
#include "fn/crt.hpp"
#include "fn/hash.hpp"
#include "fn/inplace_vec.hpp"
#include "fn/option.hpp"
#include "fn/reflect.hpp"
#include "fn/ser.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"
#include "fn/type_hash.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace fn {
namespace bt {

// What: предел узлов спеки (бенч приёмки — тик дерева из 100 узлов).
// Low-level: константа размера рантайм-массивов, без вербов.
// Cost: нет (compile time).
// Thread: любой.
inline constexpr uint16_t kBtMaxNodes = 128;

// What: флаг реактивного композита (переоценка с первого ребёнка каждый тик).
// Low-level: бит flags, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint8_t kBtReactive = 1u << 0;

// What: вид узла дерева.
// Low-level: enum, без вербов.
// Cost: нет.
// Thread: любой.
enum class Kind : uint8_t {
  Leaf = 0,     // действие плагина (LeafFn)
  Condition = 1,// предикат плагина (CondFn): true/false, никогда Running
  Sequence = 2, // все дети Success по порядку (память или реактивный)
  Selector = 3, // первый не-Failure (память или реактивный)
  Parallel = 4, // все дети каждый тик; param успехов (0 = все)
  Repeat = 5,   // ребёнок param раз подряд (провал ребёнка = провал)
  Retry = 6,    // повторы при провале (param попыток сверх первой)
  Timeout = 7,  // провал ребёнка по истечении budget_sec (со сбросом)
  Cooldown = 8, // не чаще раза в budget_sec (иначе Failure без тика ребёнка)
  Invert = 9,   // обмен Success/Failure ребёнка
  Guard = 10,   // предикат + ребёнок (ложь = Failure, Running-ветвь сброс)
};

// What: действие листа (вызывается из Tick вызывающего).
// Low-level: указатель плагина, без вербов хоста.
// Cost: вызов плагина, без аллокаций.
// Thread: поток Tick (Game или Worker — где тикает вызывающий).
// Unit: —
// Thread level: Any
// Phase: поток Tick (Game или Worker — где тикает вызывающий).
// Price: Costly — вызов плагина, без аллокаций.
// Source: —
// Since: —
using LeafFn = BrickStatus (*)(void *ctx, float now_sec, float dt_sec) noexcept;

// What: реактивное условие / предикат Guard (вызывается из Tick).
// Low-level: указатель плагина, без вербов хоста.
// Cost: вызов плагина, без аллокаций.
// Thread: поток Tick.
using CondFn = bool (*)(const void *ctx) noexcept;

// What: описание узла (статика плагина, переживает перезагрузку кода).
// Low-level: только данные, без вербов.
// Cost: нет.
// Thread: любой (только чтение).
struct NodeDesc {
  Kind kind = Kind::Leaf;
  uint64_t key = 0;         // fn::TypeId<Tag>() — имя в трассе, без строк
  int16_t first_child = -1; // индекс первого ребёнка (композиты/декораторы)
  uint8_t child_count = 0;  // число детей подряд (декораторы — ровно 1)
  uint8_t flags = 0;        // kBtReactive для Sequence/Selector
  uint16_t param = 0;       // Repeat/Retry счёт; Parallel требуемых успехов
  float budget_sec = 0.0f;  // Timeout/Cooldown секунды
  LeafFn leaf = nullptr;    // Leaf: действие
  CondFn cond = nullptr;    // Condition/Guard: предикат
};

// What: слот доски int64 (id + значение; id = ключ, 0 = свободный поиск не ведём).
// Low-level: агрегат для reflect/ser, без вербов.
// Cost: нет.
// Thread: owning thread доски.
struct I64Slot {
  uint64_t id = 0;
  int64_t value = 0;
};

// What: слот доски double.
// Low-level: агрегат для reflect/ser, без вербов.
// Cost: нет.
// Thread: owning thread доски.
struct F64Slot {
  uint64_t id = 0;
  double value = 0;
};

// What: слот доски bool.
// Low-level: агрегат для reflect/ser, без вербов.
// Cost: нет.
// Thread: owning thread доски.
struct BoolSlot {
  uint64_t id = 0;
  bool value = 0;
};

// What: типизированный ключ доски (тип значения — в типе ключа).
// Low-level: только id, без вербов.
// Cost: нет.
// Thread: любой.
template <typename T> struct Key {
  uint64_t id = 0;
};

// What: ключ из типа-тэга (ид без строк: TypeId<Tag>()).
// Low-level: TypeId, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
template <typename Tag, typename T> constexpr Key<T> TypeKey() noexcept {
  return Key<T>{TypeId<Tag>()};
}

// Общая доска (blackboard, Y-09): типизированные слоты без кучи.
// Линейный поиск по ≤16 слотам типа; отсутствие — пустой Option.
// Копируется в снимок целиком (Clone, см. Tree::Save).
class Board {
public:
  fn::InplaceVec<I64Slot, 16> i64;
  fn::InplaceVec<F64Slot, 16> f64;
  fn::InplaceVec<BoolSlot, 8> b;

  // What: прочитать слот (пусто — ключа нет).
  // Low-level: линейный скан id, без вербов.
  // Cost: O(слоты), без аллокаций.
  // Thread: owning thread доски.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(слоты), без аллокаций.
  // Source: —
  // Since: —
  template <typename T> fn::Option<T> Get(Key<T> key) const noexcept {
    if constexpr (std::is_same_v<T, int64_t>) {
      for (uint32_t i = 0; i < i64.Size(); ++i)
        if (i64[i].id == key.id)
          return fn::Option<T>{i64[i].value};
    } else if constexpr (std::is_same_v<T, double>) {
      for (uint32_t i = 0; i < f64.Size(); ++i)
        if (f64[i].id == key.id)
          return fn::Option<T>{f64[i].value};
    } else if constexpr (std::is_same_v<T, bool>) {
      for (uint32_t i = 0; i < b.Size(); ++i)
        if (b[i].id == key.id)
          return fn::Option<T>{b[i].value};
    } else {
      static_assert(!sizeof(T), "fn::bt::Board supports int64_t/double/bool");
    }
    return fn::Option<T>{};
  }

  // What: записать слот (false — нет места; старое значение затирается).
  // Low-level: скан + Push/перезапись, без вербов.
  // Cost: O(слоты), без аллокаций.
  // Thread: owning thread доски.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(слоты), без аллокаций.
  // Source: —
  // Since: —
  template <typename T> bool Set(Key<T> key, T value) noexcept {
    if constexpr (std::is_same_v<T, int64_t>) {
      for (uint32_t i = 0; i < i64.Size(); ++i)
        if (i64[i].id == key.id) {
          i64[i].value = value;
          return true;
        }
      return i64.Push(I64Slot{key.id, value}).IsOk();
    } else if constexpr (std::is_same_v<T, double>) {
      for (uint32_t i = 0; i < f64.Size(); ++i)
        if (f64[i].id == key.id) {
          f64[i].value = value;
          return true;
        }
      return f64.Push(F64Slot{key.id, value}).IsOk();
    } else if constexpr (std::is_same_v<T, bool>) {
      for (uint32_t i = 0; i < b.Size(); ++i)
        if (b[i].id == key.id) {
          b[i].value = value;
          return true;
        }
      return b.Push(BoolSlot{key.id, value}).IsOk();
    } else {
      static_assert(!sizeof(T), "fn::bt::Board supports int64_t/double/bool");
      return false;
    }
  }

  // What: сбросить все слоты (дерево начинает с чистой доски).
  // Low-level: Clear трёх векторов, без вербов.
  // Cost: O(слоты).
  // Thread: owning thread доски.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(слоты).
  // Source: —
  // Since: —
  void Clear() noexcept {
    i64.Clear();
    f64.Clear();
    b.Clear();
  }

  // What: число занятых слотов (диагностика переполнения доской).
  // Low-level: сумма Size, без вербов.
  // Cost: нет.
  // Thread: owning thread доски.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return i64.Size() + f64.Size() + b.Size();
  }
};

// What: снимок рантайма для перезагрузки (reflect + ser, append-only).
// Low-level: агрегат с InplaceVec-полями (паттерн Sam186Cfg).
// Cost: ~1 КБ сериализованных.
// Thread: owning thread дерева.
struct TreeSnapshot {
  uint64_t spec = 0; // SpecId спеки (чужой снимок отвергается)
  uint8_t root_status = 0; // BrickStatus корня
  fn::InplaceVec<uint8_t, kBtMaxNodes> status;
  fn::InplaceVec<int16_t, kBtMaxNodes> cursor;
  fn::InplaceVec<float, kBtMaxNodes> stamp;
  Board board;
};

namespace detail {

// What: причина записи трассы (плохая спека без Validate).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonBadSpec = fn::Fnv1a64("bt.bad-spec");

// What: причина записи трассы (прерывание Running-ветви условием).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonPreempt = fn::Fnv1a64("bt.preempt");

// What: причина записи трассы (таймаут декоратора).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonTimeout = fn::Fnv1a64("bt.timeout");

// What: причина записи трассы (сброс/построение).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonReset = fn::Fnv1a64("bt.reset");

} // namespace detail

// What: FNV-свёртка спеки (привязка снимка к статике; смена спеки = сброс).
// Low-level: HashCombine над полями дескрипторов, без вербов.
// Cost: O(узлы), без аллокаций.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(узлы), без аллокаций.
// Source: —
// Since: —
inline uint64_t ComputeSpecId(const NodeDesc *nodes, uint16_t n) noexcept {
  const uint16_t lim =
      nodes == nullptr ? 0 : (n <= kBtMaxNodes ? n : kBtMaxNodes);
  uint64_t h = fn::kFnv1a64Offset;
  for (uint16_t i = 0; i < lim; ++i) {
    h = HashCombine(h, static_cast<uint64_t>(nodes[i].kind));
    h = HashCombine(h, nodes[i].key);
    h = HashCombine(h, static_cast<uint64_t>(static_cast<uint16_t>(nodes[i].first_child)));
    h = HashCombine(h, static_cast<uint64_t>(nodes[i].child_count));
    h = HashCombine(h, static_cast<uint64_t>(nodes[i].flags));
    h = HashCombine(h, static_cast<uint64_t>(nodes[i].param));
    h = HashCombine(h, HashValue(nodes[i].budget_sec));
  }
  return h;
}

// Дерево поведения без кучи и потоков (plan_v3 Y-09).
// Spec — заимствованная статика плагина; ctx — данные вызывающего для
// leaf/cond (Game или Worker — где тикает вызывающий). Рекурсия Tick идёт
// по глубине дерева (не по числу узлов); лимит глубины — число узлов спеки.
// Каждый Tick — полный прогон от корня (завершённые поддеревья выполняются
// заново; Running продолжается); вложенный Chart сбрасывает владелец через
// chart.Reset. Подграф — отдельный Tree, тикаемый из leaf (общий узел в
// спеке запрещён — алиасинг статусов). Кап: 128 узлов. Потокобезопасности
// нет: одно дерево тикает один владелец.
class Tree {
public:
  // What: построить дерево над статикой спеки (валидация — Validate).
  // Low-level: указатели + подсчёт SpecId, статусы Idle, без вербов.
  // Cost: O(узлы) один раз.
  // Thread: owning thread.
  Tree(const NodeDesc *nodes, uint16_t n, uint64_t name) noexcept
      : nodes_(nodes), n_(n), spec_id_(ComputeSpecId(nodes, n)),
        node_(name) {
    for (uint16_t i = 0; i < kBtMaxNodes; ++i) {
      status_[i] = static_cast<uint8_t>(BrickStatus::Idle);
      cursor_[i] = -1;
      stamp_[i] = 0.0f;
    }
  }

  Tree(const Tree &) = delete;
  Tree &operator=(const Tree &) = delete;

  // What: структурная проверка спеки (диапазоны, арности, счётчики,
  // ацикличность: спека — дерево/лес, цикл уходит в бесконечную рекурсию).
  // Low-level: сканы массива + итеративный DFS, без вербов.
  // Cost: O(узлы^2), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлы^2), без аллокаций.
  // Source: —
  // Since: —
  bool Validate() const noexcept {
    if (nodes_ == nullptr || n_ == 0 || n_ > kBtMaxNodes)
      return false;
    for (uint16_t i = 0; i < n_; ++i) {
      uint16_t parents = 0;
      for (uint16_t p = 0; p < n_; ++p) {
        const NodeDesc &pd = nodes_[p];
        for (uint8_t c = 0; c < pd.child_count; ++c)
          if (pd.first_child + c == static_cast<int16_t>(i))
            ++parents;
      }
      if (parents > 1)
        return false; // спека — дерево, общие подграфы запрещены (алиасинг статусов)
    }
    for (uint16_t i = 0; i < n_; ++i) {
      const NodeDesc &d = nodes_[i];
      if (d.child_count > 0 &&
          (d.first_child < 0 ||
           static_cast<uint16_t>(d.first_child) + d.child_count > n_))
        return false;
      switch (d.kind) {
      case Kind::Leaf:
        if (d.leaf == nullptr || d.child_count != 0)
          return false;
        break;
      case Kind::Condition:
        if (d.cond == nullptr || d.child_count != 0)
          return false;
        break;
      case Kind::Sequence:
      case Kind::Selector:
        if (d.child_count == 0)
          return false;
        break;
      case Kind::Parallel:
        if (d.child_count == 0)
          return false;
        if (d.param > d.child_count)
          return false;
        break;
      case Kind::Repeat:
      case Kind::Retry:
        if (d.child_count != 1 || d.param == 0)
          return false;
        break;
      case Kind::Timeout:
      case Kind::Cooldown:
        if (d.child_count != 1 || d.budget_sec <= 0.0f)
          return false;
        break;
      case Kind::Invert:
      case Kind::Guard:
        if (d.child_count != 1)
          return false;
        if (d.kind == Kind::Guard && d.cond == nullptr)
          return false;
        break;
      default:
        return false; // неизвестный Kind: Tick молча отдал бы Failure
      }
    }
    // Ацикличность (итеративный DFS от каждого узла — спека может быть лесом;
    // самоподчинение ловится как цикл длиной 1).
    uint8_t mark[kBtMaxNodes] = {}; // 0 — новый, 1 — в стеке, 2 — готов
    int16_t stack[kBtMaxNodes] = {};
    uint8_t next[kBtMaxNodes] = {};
    for (uint16_t r = 0; r < n_; ++r) {
      if (mark[r] != 0)
        continue;
      uint16_t sp = 0;
      stack[0] = static_cast<int16_t>(r);
      next[0] = 0;
      mark[r] = 1;
      while (true) {
        const uint16_t i = static_cast<uint16_t>(stack[sp]);
        const NodeDesc &d = nodes_[i];
        if (next[sp] < d.child_count) {
          const uint16_t c =
              static_cast<uint16_t>(d.first_child + next[sp]++);
          if (mark[c] == 1)
            return false;
          if (mark[c] == 0) {
            if (sp + 1 >= kBtMaxNodes)
              return false;
            ++sp;
            stack[sp] = static_cast<int16_t>(c);
            next[sp] = 0;
            mark[c] = 1;
          }
        } else {
          mark[i] = 2;
          if (sp == 0)
            break;
          --sp;
        }
      }
    }
    return true;
  }

  // What: FNV-свёртка спеки (привязка снимков и дампов).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint64_t SpecId() const noexcept { return spec_id_; }

  // What: трасса узла (общий формат Y-23; fn::AsTask(trace) ждёт дерево).
  // Low-level: доступ к Node, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  fn::Node &Trace() noexcept { return node_; }

  // What: трасса узла (константный доступ для инспектора).
  // Low-level: доступ к Node, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const fn::Node &Trace() const noexcept { return node_; }

  // What: общая доска дерева (ключи плагина, значения перетиков).
  // Low-level: доступ к Board, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  Board &BoardRef() noexcept { return board_; }

  // What: общая доска дерева (константный доступ).
  // Low-level: доступ к Board, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const Board &BoardRef() const noexcept { return board_; }

  // What: последний статус узла (живые статусы для инспектора U).
  // Low-level: чтение массива, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  BrickStatus NodeStatus(uint16_t i) const noexcept {
    FN_ASSERT(i < n_, "fn::bt::NodeStatus out of range");
    return static_cast<BrickStatus>(status_[i]);
  }

  // What: сбросить поддерево в Idle (прерывание Running-ветви).
  // Low-level: рекурсия по детям, без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  void Reset(uint16_t root) noexcept {
    if (!Usable() || root >= n_)
      return;
    ResetSubtree(root, 0.0f, 0);
  }

  // What: тикнуть дерево от корня (рекурсия по глубине, не по числу узлов).
  // Low-level: обход с хуками плагина, статусы в массивы, без вербов хоста.
  // Cost: O(посещённые узлы) — обычно активная ветвь, без аллокаций.
  // Thread: поток вызывающего (Game или Worker); своих потоков нет.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(посещённые узлы) — обычно активная ветвь, без аллокаций.
  // Source: —
  // Since: —
  BrickStatus Tick(uint16_t root, void *ctx, float now_sec,
                   float dt_sec) noexcept {
    if (!Usable() || root >= n_) {
      node_.Fail(detail::kReasonBadSpec, now_sec);
      return BrickStatus::Failure;
    }
    tick_root_ = root;
    const BrickStatus s = TickNode(root, ctx, now_sec, dt_sec);
    tick_root_ = 0;
    if (node_.Status() != s)
      node_.SetStatus(s, 0, nodes_[root].key, now_sec, nodes_[root].key);
    return s;
  }

  // What: сохранить рантайм в буфер вызывающего (перезагрузка K).
  // Low-level: ser::WriteMessage поверх reflect-агрегата, без вербов.
  // Cost: O(узлы + слоты), два прохода; без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(узлы + слоты), два прохода; без аллокаций.
  // Source: —
  // Since: —
  bool Save(uint8_t *buf, size_t cap, size_t &out_n,
            uint16_t root = 0) const noexcept {
    if (!Usable() || root >= n_)
      return false;
    TreeSnapshot snap{};
    snap.spec = spec_id_;
    snap.root_status = status_[root];
    for (uint16_t i = 0; i < n_; ++i) {
      if (snap.status.Push(status_[i]).IsErr())
        return false;
      if (snap.cursor.Push(cursor_[i]).IsErr())
        return false;
      if (snap.stamp.Push(stamp_[i]).IsErr())
        return false;
    }
    snap.board.i64 = board_.i64.Clone();
    snap.board.f64 = board_.f64.Clone();
    snap.board.b = board_.b.Clone();
    if (buf == nullptr && cap == 0) {
      ser::Writer c = ser::Writer::Counting();
      if (ser::WriteMessage(c, snap).IsErr())
        return false;
      out_n = c.Size();
      return true;
    }
    ser::Writer w(buf, cap);
    if (ser::WriteMessage(w, snap).IsErr())
      return false;
    out_n = w.Size();
    return true;
  }

  // What: восстановить рантайм (чужой/битый снимок — false, живой конфиг
  // и доска не меняются).
  // Low-level: ser::ParseMessage + полная проверка до мутации, без вербов.
  // Cost: O(узлы + слоты), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлы + слоты), без аллокаций.
  // Source: —
  // Since: —
  bool Restore(const uint8_t *buf, size_t n, uint16_t root,
               float now_sec) noexcept {
    if (!Usable() || buf == nullptr || root >= n_)
      return false;
    TreeSnapshot snap{};
    ser::Reader r(buf, n);
    if (ser::ParseMessage(r, snap).IsErr())
      return false;
    if (snap.spec != spec_id_)
      return false;
    if (snap.status.Size() != n_ || snap.cursor.Size() != n_ ||
        snap.stamp.Size() != n_)
      return false;
    if (snap.root_status > static_cast<uint8_t>(BrickStatus::Cancelled))
      return false;
    if (snap.board.i64.Size() > 16 || snap.board.f64.Size() > 16 ||
        snap.board.b.Size() > 8)
      return false;
    // Сначала валидируем весь снимок, только потом мутируем: иначе битый
    // статус на i>0 возвращал бы false с уже заменёнными узлами 0..i-1
    // (смешанное состояние вместо атомарного отказа).
    for (uint16_t i = 0; i < n_; ++i) {
      if (snap.status[i] > static_cast<uint8_t>(BrickStatus::Cancelled))
        return false;
      // cursor обязан лежать в диапазоне своего вида: мусор из битого снимка
      // Tick-гарды переживёт, но исказит память/повторы (Sequence — индекс,
      // Repeat/Retry — счётчик, остальным положены только -1/0).
      const Kind k = nodes_[i].kind;
      uint16_t bound = 1; // -1..0
      if (k == Kind::Sequence || k == Kind::Selector)
        bound = nodes_[i].child_count;
      else if (k == Kind::Repeat || k == Kind::Retry)
        bound = nodes_[i].param;
      if (snap.cursor[i] < -1 ||
          snap.cursor[i] >= static_cast<int16_t>(bound))
        return false;
    }
    for (uint16_t i = 0; i < n_; ++i) {
      status_[i] = snap.status[i];
      cursor_[i] = snap.cursor[i];
      stamp_[i] = snap.stamp[i];
    }
    board_.Clear();
    for (uint32_t i = 0; i < snap.board.i64.Size(); ++i)
      if (board_.i64.Push(snap.board.i64[i]).IsErr())
        return false;
    for (uint32_t i = 0; i < snap.board.f64.Size(); ++i)
      if (board_.f64.Push(snap.board.f64[i]).IsErr())
        return false;
    for (uint32_t i = 0; i < snap.board.b.Size(); ++i)
      if (board_.b.Push(snap.board.b[i]).IsErr())
        return false;
    if (root < n_ && node_.Status() != static_cast<BrickStatus>(snap.root_status))
      node_.SetStatus(static_cast<BrickStatus>(snap.root_status), 0,
                      nodes_[root].key, now_sec, detail::kReasonReset);
    return true;
  }

  // What: выгрузить схему в Graphviz dot (документация, Y: "одной командой").
  // Low-level: Append в StrBuf вызывающего, ид — десятичные, без вербов.
  // Cost: O(узлы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлы), без аллокаций.
  // Source: —
  // Since: —
  template <size_t N> void WriteDot(fn::StrBuf<N> &sb) const noexcept {
    if (!Usable())
      return;
    sb.Append("digraph bt {\n");
    for (uint16_t i = 0; i < n_; ++i) {
      sb.Append("n");
      sb.AppendUInt(static_cast<uint64_t>(i));
      sb.Append(" [label=\"");
      sb.AppendUInt(static_cast<uint64_t>(nodes_[i].kind));
      sb.Append(":");
      sb.AppendUInt(nodes_[i].key);
      sb.Append("\"];\n");
      for (uint8_t c = 0; c < nodes_[i].child_count; ++c) {
        sb.Append("n");
        sb.AppendUInt(static_cast<uint64_t>(i));
        sb.Append(" -> n");
        sb.AppendUInt(static_cast<uint64_t>(nodes_[i].first_child + c));
        sb.Append(";\n");
      }
    }
    sb.Append("}\n");
  }

  // What: выгрузить схему, рантайм и доску в JSON (инспектор U).
  // Low-level: JsonWriter вызывающего, без вербов.
  // Cost: O(узлы + слоты + трасса), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлы + слоты + трасса), без аллокаций.
  // Source: —
  // Since: —
  template <typename Buf> void WriteJson(fn::JsonWriter<Buf> &w) const noexcept {
    if (!Usable())
      return;
    w.beginObject();
    w.key("spec");
    w.value(spec_id_);
    w.key("nodes");
    w.beginArray();
    for (uint16_t i = 0; i < n_; ++i) {
      w.beginObject();
      w.key("kind");
      w.value(static_cast<uint64_t>(nodes_[i].kind));
      w.key("key");
      w.value(nodes_[i].key);
      w.key("status");
      w.value(static_cast<uint64_t>(status_[i]));
      w.key("cursor");
      w.value(static_cast<int64_t>(cursor_[i]));
      w.endObject();
    }
    w.endArray();
    w.key("board");
    w.beginObject();
    w.key("i64");
    w.beginArray();
    for (uint32_t i = 0; i < board_.i64.Size(); ++i) {
      w.beginObject();
      w.key("id");
      w.value(board_.i64[i].id);
      w.key("v");
      w.value(board_.i64[i].value);
      w.endObject();
    }
    w.endArray();
    w.key("f64");
    w.beginArray();
    for (uint32_t i = 0; i < board_.f64.Size(); ++i) {
      w.beginObject();
      w.key("id");
      w.value(board_.f64[i].id);
      w.key("v");
      w.value(board_.f64[i].value, 3);
      w.endObject();
    }
    w.endArray();
    w.key("b");
    w.beginArray();
    for (uint32_t i = 0; i < board_.b.Size(); ++i) {
      w.beginObject();
      w.key("id");
      w.value(board_.b[i].id);
      w.key("v");
      w.value(board_.b[i].value);
      w.endObject();
    }
    w.endArray();
    w.key("trace");
    w.beginArray();
    for (uint8_t i = 0; i < node_.TraceSize(); ++i) {
      const NodeTrace &t = node_.TraceAt(i);
      w.beginObject();
      w.key("node");
      w.value(t.node);
      w.key("status");
      w.value(static_cast<uint64_t>(t.status));
      w.key("time");
      w.value(t.time_sec, 3);
      w.key("reason");
      w.value(t.reason);
      w.endObject();
    }
    w.endArray();
    w.endObject();
    w.endObject();
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
  // What: спека влезает в капы рантайма (дешёвый гард без полного Validate).
  // Low-level: сравнения счётчиков, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  bool Usable() const noexcept {
    return nodes_ != nullptr && n_ > 0 && n_ <= kBtMaxNodes;
  }

  const NodeDesc *nodes_ = nullptr;
  uint16_t n_ = 0;
  uint64_t spec_id_ = 0;
  uint16_t tick_root_ = 0;
  fn::Node node_;
  Board board_;
  uint8_t status_[kBtMaxNodes]{};
  int16_t cursor_[kBtMaxNodes]{};
  float stamp_[kBtMaxNodes]{};

  // What: записать смену статуса узла (Running — только корень/аборты).
  // Low-level: сравнение + SetStatus, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Note(uint16_t i, BrickStatus s, float now_sec, uint64_t reason) noexcept {
    const uint8_t v = static_cast<uint8_t>(s);
    const bool changed = status_[i] != v;
    status_[i] = v;
    if (!changed)
      return;
    const bool noisy =
        (s == BrickStatus::Running) && (reason != detail::kReasonPreempt);
    if (noisy && i != tick_root_)
      return; // промежуточные Running — только в массиве, не в кольце
    node_.SetStatus(s, nodes_[i].key, nodes_[i].key, now_sec, reason);
  }

  // What: сбросить поддерево (аборт Running-ветви условием).
  // Low-level: рекурсия по детям + запись Cancelled, без вербов.
  // Cost: O(поддерево).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(поддерево).
  // Source: —
  // Since: —
  void ResetSubtree(uint16_t i, float now_sec, uint64_t reason,
                    uint16_t depth = 0) noexcept {
    if (i >= n_ || depth > n_)
      return; // битая спека без Validate: игнор вместо OOB/рекурсии
    const NodeDesc &d = nodes_[i];
    for (uint8_t c = 0; c < d.child_count; ++c)
      ResetSubtree(static_cast<uint16_t>(d.first_child + c), now_sec, reason,
                   depth + 1);
    cursor_[i] = -1;
    if (d.kind == Kind::Timeout || d.kind == Kind::Cooldown)
      stamp_[i] = 0.0f;
    const BrickStatus was = static_cast<BrickStatus>(status_[i]);
    if (was == BrickStatus::Running) {
      status_[i] = static_cast<uint8_t>(BrickStatus::Cancelled);
      node_.SetStatus(BrickStatus::Cancelled, d.key, d.key, now_sec,
                      reason != 0 ? reason : detail::kReasonPreempt);
    } else {
      status_[i] = static_cast<uint8_t>(BrickStatus::Idle);
    }
  }

  // What: тикнуть узел (диспетч по Kind, рекурсия по глубине).
  // Low-level: switch + хуки плагина, без вербов хоста.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  BrickStatus TickNode(uint16_t i, void *ctx, float now_sec, float dt_sec,
                       uint16_t depth = 0) noexcept {
    if (i >= n_ || depth > n_) {
      // Битая спека без Validate (цикл/мусор) либо переполнение глубины:
      // диагностируем в трассу, а не молчим.
      if (i < n_)
        Note(i, BrickStatus::Failure, now_sec, nodes_[i].key);
      return BrickStatus::Failure;
    }
    const NodeDesc &d = nodes_[i];
    switch (d.kind) {
    case Kind::Leaf: {
      if (d.leaf == nullptr) {
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure;
      }
      const BrickStatus s = d.leaf(ctx, now_sec, dt_sec);
      Note(i, s, now_sec, d.key);
      return s;
    }
    case Kind::Condition: {
      const bool ok = d.cond != nullptr && d.cond(ctx);
      const BrickStatus s =
          ok ? BrickStatus::Success : BrickStatus::Failure;
      Note(i, s, now_sec, d.key);
      return s;
    }
    // Хелперы получают тот же depth, детям отдают depth+1: +1 на уровень
    // спеки (раньше было +2 — глубокие валидные спеки упирались в гард).
    case Kind::Sequence:
      return TickSequence(i, ctx, now_sec, dt_sec, /*select=*/false, depth);
    case Kind::Selector:
      return TickSequence(i, ctx, now_sec, dt_sec, /*select=*/true, depth);
    case Kind::Parallel:
      return TickParallel(i, ctx, now_sec, dt_sec, depth);
    case Kind::Repeat:
      return TickRepeat(i, ctx, now_sec, dt_sec, depth);
    case Kind::Retry:
      return TickRetry(i, ctx, now_sec, dt_sec, depth);
    case Kind::Timeout:
      return TickTimeout(i, ctx, now_sec, dt_sec, depth);
    case Kind::Cooldown:
      return TickCooldown(i, ctx, now_sec, dt_sec, depth);
    case Kind::Invert: {
      const BrickStatus s = TickNode(static_cast<uint16_t>(d.first_child), ctx,
                                     now_sec, dt_sec, depth + 1);
      BrickStatus out = s;
      if (s == BrickStatus::Success)
        out = BrickStatus::Failure;
      else if (s == BrickStatus::Failure)
        out = BrickStatus::Success;
      Note(i, out, now_sec, d.key);
      return out;
    }
    case Kind::Guard: {
      const uint16_t c = static_cast<uint16_t>(d.first_child);
      if (c >= n_) {
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure; // битая спека без Validate
      }
      const bool ok = d.cond != nullptr && d.cond(ctx);
      if (!ok) {
        // Сброс всегда, а не только Running: иначе ранее успешный ребёнок
        // остаётся Success в NodeStatus/инспекторе под упавшим Guard.
        ResetSubtree(c, now_sec, detail::kReasonPreempt);
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure;
      }
      const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
      Note(i, s, now_sec, d.key);
      return s;
    }
    }
    Note(i, BrickStatus::Failure, now_sec, d.key);
    return BrickStatus::Failure;
  }

  // What: Sequence/Selector (память или реактивный с прерыванием).
  // Low-level: цикл по детям, сброс вытесненных, без вербов хоста.
  // Cost: O(дети + сбросы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дети + сбросы), без аллокаций.
  // Source: —
  // Since: —
  BrickStatus TickSequence(uint16_t i, void *ctx, float now_sec, float dt_sec,
                          bool select, uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const bool reactive = (d.flags & kBtReactive) != 0;
    int16_t begin = 0;
    if (!reactive && cursor_[i] >= 0 &&
        cursor_[i] < static_cast<int16_t>(d.child_count))
      begin = cursor_[i];
    const int16_t prev = cursor_[i];
    for (int16_t k = begin; k < static_cast<int16_t>(d.child_count); ++k) {
      const uint16_t c = static_cast<uint16_t>(d.first_child + k);
      if (c >= n_) {
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure; // битая спека без Validate
      }
      const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
      if (s == BrickStatus::Running) {
        if (reactive && prev >= 0 && prev != k)
          ResetSubtree(static_cast<uint16_t>(d.first_child + prev), now_sec,
                       detail::kReasonPreempt);
        cursor_[i] = k;
        Note(i, BrickStatus::Running, now_sec, d.key);
        return BrickStatus::Running;
      }
      // Idle/Cancelled от листа — нарушение контракта (лист обязан вернуть
      // Running/Success/Failure): это Failure с записью, а не молчаливый
      // проход (Sequence) или тихий вклад в общий Failure (Selector).
      if (s == BrickStatus::Idle || s == BrickStatus::Cancelled) {
        AbortSiblings(i, k, now_sec);
        cursor_[i] = -1;
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure;
      }
      const bool terminal =
          select ? (s == BrickStatus::Success) : (s == BrickStatus::Failure);
      if (terminal) {
        AbortSiblings(i, k, now_sec);
        cursor_[i] = -1;
        Note(i, s, now_sec, d.key);
        return s;
      }
    }
    cursor_[i] = -1;
    const BrickStatus done =
        select ? BrickStatus::Failure : BrickStatus::Success;
    Note(i, done, now_sec, d.key);
    return done;
  }

  // What: сбросить всех Running-детей (решение Parallel принято).
  // Low-level: цикл + ResetSubtree, без вербов.
  // Cost: O(дети), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дети), без аллокаций.
  // Source: —
  // Since: —
  void AbortRunning(uint16_t i, float now_sec) noexcept {
    const NodeDesc &d = nodes_[i];
    for (int16_t k = 0; k < static_cast<int16_t>(d.child_count); ++k) {
      const uint16_t c = static_cast<uint16_t>(d.first_child + k);
      if (c < n_ &&
          static_cast<BrickStatus>(status_[c]) == BrickStatus::Running)
        ResetSubtree(c, now_sec, d.key);
    }
  }

  // What: сбросить Running-братьев (условие опередило работающую ветвь).
  // Low-level: цикл + ResetSubtree, без вербов.
  // Cost: O(братья), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(братья), без аллокаций.
  // Source: —
  // Since: —
  void AbortSiblings(uint16_t i, int16_t except, float now_sec) noexcept {
    const NodeDesc &d = nodes_[i];
    for (int16_t k = 0; k < static_cast<int16_t>(d.child_count); ++k) {
      if (k == except)
        continue;
      const uint16_t c = static_cast<uint16_t>(d.first_child + k);
      if (c < n_ &&
          static_cast<BrickStatus>(status_[c]) == BrickStatus::Running)
        ResetSubtree(c, now_sec, detail::kReasonPreempt);
    }
  }

  // What: Parallel (всех детей каждый тик; успех при succ>=need; Idle или
  // Cancelled ребёнка — нарушение контракта и Failure с записью).
  // Low-level: цикл по детям, сброс остальных по решению, без вербов.
  // Cost: O(дети + сбросы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(дети + сбросы), без аллокаций.
  // Source: —
  // Since: —
  BrickStatus TickParallel(uint16_t i, void *ctx, float now_sec, float dt_sec,
                           uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const uint16_t need =
        d.param != 0 ? d.param : static_cast<uint16_t>(d.child_count);
    uint16_t succ = 0;
    uint16_t live = 0;
    for (int16_t k = 0; k < static_cast<int16_t>(d.child_count); ++k) {
      const uint16_t c = static_cast<uint16_t>(d.first_child + k);
      if (c >= n_) {
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure; // битая спека без Validate
      }
      const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
      if (s == BrickStatus::Success) {
        ++succ;
      } else if (s == BrickStatus::Running) {
        ++live;
      } else if (s == BrickStatus::Idle || s == BrickStatus::Cancelled) {
        // Нарушение контракта листа (обязан вернуть Running/Success/Failure):
        // считать живым — вечный Running без Failure-записи; диагностируем
        // как Failure, как в TickSequence.
        AbortRunning(i, now_sec);
        cursor_[i] = -1;
        Note(i, BrickStatus::Failure, now_sec, d.key);
        return BrickStatus::Failure;
      }
      // Failure: не успех и не живой — добьёт порог ниже.
    }
    if (succ >= need) {
      AbortRunning(i, now_sec);
      cursor_[i] = -1;
      Note(i, BrickStatus::Success, now_sec, d.key);
      return BrickStatus::Success;
    }
    if (succ + live < need) {
      AbortRunning(i, now_sec);
      cursor_[i] = -1;
      Note(i, BrickStatus::Failure, now_sec, d.key);
      return BrickStatus::Failure;
    }
    cursor_[i] = -1;
    Note(i, BrickStatus::Running, now_sec, d.key);
    return BrickStatus::Running;
  }

  // What: Repeat (ребёнок param раз подряд; провал ребёнка, его Idle или
  // Cancelled = провал).
  // Low-level: счётчик в cursor_, сброс по терминалу, без вербов.
  // Cost: O(1) + тик ребёнка.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + тик ребёнка.
  // Source: —
  // Since: —
  BrickStatus TickRepeat(uint16_t i, void *ctx, float now_sec, float dt_sec,
                       uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const uint16_t c = static_cast<uint16_t>(d.first_child);
    const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
    if (s == BrickStatus::Running) {
      Note(i, BrickStatus::Running, now_sec, d.key);
      return BrickStatus::Running;
    }
    // Idle/Cancelled — нарушение контракта листа: не успех итерации, а провал
    // (диагностируется записью, как в TickSequence).
    if (s == BrickStatus::Failure || s == BrickStatus::Idle ||
        s == BrickStatus::Cancelled) {
      cursor_[i] = -1;
      ResetSubtree(c, now_sec, d.key);
      Note(i, BrickStatus::Failure, now_sec, d.key);
      return BrickStatus::Failure;
    }
    const int16_t done =
        static_cast<int16_t>((cursor_[i] < 0 ? 0 : cursor_[i]) + 1);
    cursor_[i] = done;
    ResetSubtree(c, now_sec, d.key);
    if (static_cast<uint16_t>(done) >= d.param) {
      cursor_[i] = -1;
      Note(i, BrickStatus::Success, now_sec, d.key);
      return BrickStatus::Success;
    }
    Note(i, BrickStatus::Running, now_sec, d.key);
    return BrickStatus::Running;
  }

  // What: Retry (повторы при провале; param попыток сверх первой).
  // Low-level: счётчик в cursor_, сброс ребёнка, без вербов.
  // Cost: O(1) + тик ребёнка.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + тик ребёнка.
  // Source: —
  // Since: —
  BrickStatus TickRetry(uint16_t i, void *ctx, float now_sec, float dt_sec,
                      uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const uint16_t c = static_cast<uint16_t>(d.first_child);
    const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
    if (s == BrickStatus::Running) {
      Note(i, BrickStatus::Running, now_sec, d.key);
      return BrickStatus::Running;
    }
    if (s == BrickStatus::Success) {
      cursor_[i] = -1;
      ResetSubtree(c, now_sec, d.key);
      Note(i, BrickStatus::Success, now_sec, d.key);
      return BrickStatus::Success;
    }
    if (s == BrickStatus::Idle || s == BrickStatus::Cancelled) {
      // Нарушение контракта листа (обязан Running/Success/Failure): не
      // тихая трата попытки, а диагностированный Failure (как в Repeat).
      cursor_[i] = -1;
      ResetSubtree(c, now_sec, d.key);
      Note(i, BrickStatus::Failure, now_sec, d.key);
      return BrickStatus::Failure;
    }
    const int16_t used = static_cast<int16_t>(cursor_[i] + 1);
    cursor_[i] = used;
    ResetSubtree(c, now_sec, d.key);
    if (static_cast<uint16_t>(used) >= d.param) {
      cursor_[i] = -1;
      Note(i, BrickStatus::Failure, now_sec, d.key);
      return BrickStatus::Failure;
    }
    Note(i, BrickStatus::Running, now_sec, d.key);
    return BrickStatus::Running;
  }

  // What: Timeout (провал ребёнка по истечении budget_sec, со сбросом).
  // Low-level: старт в stamp_, сброс по сроку, без вербов.
  // Cost: O(1) + тик ребёнка.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + тик ребёнка.
  // Source: —
  // Since: —
  BrickStatus TickTimeout(uint16_t i, void *ctx, float now_sec, float dt_sec,
                        uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const uint16_t c = static_cast<uint16_t>(d.first_child);
    if (cursor_[i] < 0) {
      stamp_[i] = now_sec;
      cursor_[i] = 0;
    }
    if (now_sec - stamp_[i] > d.budget_sec) {
      ResetSubtree(c, now_sec, detail::kReasonTimeout);
      cursor_[i] = -1;
      Note(i, BrickStatus::Failure, now_sec, detail::kReasonTimeout);
      return BrickStatus::Failure;
    }
    const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
    if (s == BrickStatus::Running) {
      Note(i, BrickStatus::Running, now_sec, d.key);
      return BrickStatus::Running;
    }
    cursor_[i] = -1;
    Note(i, s, now_sec, d.key);
    return s;
  }

  // What: Cooldown (не чаще раза в budget_sec; в окне — Failure со сбросом
  // ребёнка, без его тика).
  // Low-level: метка в stamp_, ребёнок не тикает в окне, без вербов.
  // Cost: O(1) (+ тик ребёнка вне окна).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) (+ тик ребёнка вне окна).
  // Source: —
  // Since: —
  BrickStatus TickCooldown(uint16_t i, void *ctx, float now_sec, float dt_sec,
                           uint16_t depth = 0) noexcept {
    const NodeDesc &d = nodes_[i];
    const uint16_t c = static_cast<uint16_t>(d.first_child);
    if (cursor_[i] >= 0 && now_sec - stamp_[i] < d.budget_sec) {
      // Сброс ребёнка, как в Guard: иначе ранее успешный ребёнок остаётся
      // Success в NodeStatus под упавшим Cooldown.
      ResetSubtree(c, now_sec, d.key);
      Note(i, BrickStatus::Failure, now_sec, d.key);
      return BrickStatus::Failure;
    }
    const BrickStatus s = TickNode(c, ctx, now_sec, dt_sec, depth + 1);
    if (s == BrickStatus::Running) {
      Note(i, BrickStatus::Running, now_sec, d.key);
      return BrickStatus::Running;
    }
    stamp_[i] = now_sec;
    cursor_[i] = 0;
    Note(i, s, now_sec, d.key);
    return s;
  }
};

static_assert(std::is_trivially_copyable_v<NodeDesc>,
              "fn::bt::NodeDesc must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<I64Slot>,
              "fn::bt::I64Slot must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<F64Slot>,
              "fn::bt::F64Slot must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<BoolSlot>,
              "fn::bt::BoolSlot must stay trivially copyable");

} // namespace bt
} // namespace fn
