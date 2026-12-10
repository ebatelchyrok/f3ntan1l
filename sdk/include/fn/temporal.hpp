#pragma once

// fn/temporal.hpp — темпоральные примитивы состояния (SAM-75, часть B).
//
// Убирают ручные флаги/таймеры и дребезг порогов из скриптов. Все объекты —
// маленькие POD, тривиально копируемые, HotState-совместимые: состояние —
// только явным объектом-членом скрипта, никаких static внутри хелперов,
// никаких колбэков — только опрос (Update) из тика скрипта.
//
// Часы — те же, что у fn::Sleeper (игровое время хоста через
// fn::detail::g_Crt->GameTime; 0 при несвязанном CRT). script::Every и
// fn::Sleeper не дублируются и не ломаются: это уровень-состояния поверх
// тех же часов, не ещё один таймер.
//
// Low-level эквивалент Edge::Rising:
//
//   // bool prev_ — член скрипта; now — GameRules::GetGameTime()
//   bool Rising(bool v) noexcept {
//     const bool edge = v && !prev_;  // первый вызов при v=true: prev_=false
//     prev_ = v;                     // => edge=true; семантику первого вызова
//     return edge;                   // см. ниже: фронта от начального true НЕТ,
//   }                                // объект стартует снятым (armed=false).
//
// Вне скоупа (зафиксировано для PR): Debounce и Changed<T> — в тот же заголовок
// без раздувания не легли; фронт bool покрывает Edge, удержание — Latch.

#include "dota/units.hpp"
#include "fn/crt.hpp"

#include <type_traits>

namespace fn {

namespace temporal_detail {

inline float Now() noexcept {
  return (detail::g_Crt && detail::g_Crt->GameTime)
             ? detail::g_Crt->GameTime()
             : 0.0f;
}

} // namespace temporal_detail

// Фронт bool-сигнала. Первый вызов фронта НЕ даёт: объект стартует снятым и
// первый вызов только взводит состояние (Rising(true) в первом тике == false).
// Опрос — один раз в тик одним и тем же значением (Rising/Falling/Charged
// делят состояние; повторный вызов с другим значением в том же тике —
// ошибка автора, а не два независимых фронта).
class Edge {
  bool armed_ = false;
  bool prev_ = false;

public:
  constexpr Edge() noexcept = default;

  bool Rising(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = v && !prev_;
    prev_ = v;
    return edge;
  }
  bool Falling(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = !v && prev_;
    prev_ = v;
    return edge;
  }
  bool Changed(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = v != prev_;
    prev_ = v;
    return edge;
  }
  void Reset() noexcept {
    armed_ = false;
    prev_ = false;
  }
};

// Гистерезис порога: вход/выход без флипа на границе. Направление определяется
// самими порогами: enter <= exit — нижний триггер (ретрит по hp: активен пока
// value <= enter, сброс при value >= exit); enter > exit — верхний триггер
// (активен пока value >= enter, сброс при value <= exit).
// Update возвращает состояние ПОСЛЕ обновления; чтение без обновления —
// IsActive()/operator bool.
template <typename T> struct Hysteresis {
  T enter_{};
  T exit_{};
  bool active_ = false;

  constexpr Hysteresis() noexcept = default;
  constexpr Hysteresis(T enter, T exit) noexcept : enter_(enter), exit_(exit) {}

  bool Update(T v) noexcept {
    if (!active_) {
      // Вход: нижний триггер — value <= enter; верхний — value >= enter.
      const bool low_band = !(exit_ < enter_);
      active_ = low_band ? !(enter_ < v) : !(v < enter_);
    } else {
      // Выход: нижний триггер — value >= exit; верхний — value <= exit.
      const bool low_band = !(exit_ < enter_);
      if (low_band ? !(v < exit_) : !(exit_ < v)) {
        active_ = false;
      }
    }
    return active_;
  }
  void Reset() noexcept { active_ = false; }
  bool IsActive() const noexcept { return active_; }
  constexpr explicit operator bool() const noexcept { return active_; }
};

// Latch<T>: держит значение заданную Duration, пока выполняется условие
// удержания (предикат из dota::pred или лямбда вида bool(const T&)).
// По истечении окна или нарушении условия — перезахват из нового кандидата;
// если и кандидат условию не удовлетворяет — сброс и возврат кандидата.
// Явный Release() сбрасывает удержание. Возврат Hold — значение на этот тик.
template <typename T> struct Latch {
  T value_{};
  dota::Duration window_{};
  float hold_until_ = 0.0f;
  bool has_ = false;

  constexpr Latch() noexcept = default;
  constexpr explicit Latch(dota::Duration window) noexcept : window_(window) {}

  template <typename Pred> T Hold(const T &candidate, Pred &&pred) noexcept {
    const float now = temporal_detail::Now();
    if (has_ && now < hold_until_ && static_cast<bool>(pred(value_))) {
      return value_;
    }
    if (static_cast<bool>(pred(candidate))) {
      value_ = candidate;
      hold_until_ = now + window_.seconds;
      has_ = true;
      return value_;
    }
    has_ = false;
    return candidate;
  }
  void Release() noexcept { has_ = false; }
  bool Has() const noexcept { return has_; }
  constexpr explicit operator bool() const noexcept { return has_; }
};

// StableFor: true только если условие непрерывно истинно заданную Duration.
// Первое true стартует окно; первый false сбрасывает. Опрос — раз в тик.
struct StableFor {
  dota::Duration need_{};
  float since_ = 0.0f;
  bool running_ = false;

  constexpr StableFor() noexcept = default;
  constexpr explicit StableFor(dota::Duration need) noexcept : need_(need) {}

  bool Update(bool ok) noexcept {
    const float now = temporal_detail::Now();
    if (!ok) {
      running_ = false;
      return false;
    }
    if (!running_) {
      running_ = true;
      since_ = now;
    }
    return (now - since_) >= need_.seconds;
  }
  void Reset() noexcept { running_ = false; }
  bool Running() const noexcept { return running_; }
};

// Polling-подтверждение с дедлайном (SAM-76, high sugar): опросный близнец
// async-сендера dota::WaitUntil (тот же смысл окна, те же часы
// temporal_detail::Now). Arm — в момент отправки ордера/старта канала;
// Poll(verify) — раз в тик: Ready при первом истинном verify (окно снимается),
// Expired при выходе за дедлайн без подтверждения, иначе Waiting.
// Покрывает ручные pending-структуры вида {active, due} + Check*Canceled +
// ExpireStale (см. plugins/tinker_brain.cpp: pending rearm/keen,
// plugins/sam68_tinker_farm.cpp: ConfirmLedger/ExpireStale) и реестр П8.
//
// Low-level эквивалент (ручной due-слот — член скрипта; now — GameTime):
//
//   // float due_ = 0.0f; bool armed_ = false;
//   Arm:                       armed_ = true; due_ = Now() + window.seconds;
//   Poll:                      if (!armed_) return Expired;
//                              if (verify()) { armed_ = false; return Ready; }
//                              if (Now() >= due_) { armed_ = false; return Expired; }
//                              return Waiting;
//
// Poll без Arm — Expired (fail closed: забытое взведение никогда не даёт
// ложного Ready). Состояние — только этот объект-член скрипта (8 байт POD,
// HotState-совместим); static/скрытых аллокаций нет.
enum class ConfirmState : uint8_t { Waiting = 0, Ready = 1, Expired = 2 };

class Confirm {
  float due_ = 0.0f;
  bool armed_ = false;

public:
  constexpr Confirm() noexcept = default;

  void Arm(dota::Duration window) noexcept {
    due_ = temporal_detail::Now() + window.seconds;
    armed_ = true;
  }
  template <typename Pred>
  ConfirmState Poll(Pred &&verify) noexcept(std::is_nothrow_invocable_v<Pred>) {
    if (!armed_) {
      return ConfirmState::Expired;
    }
    if (static_cast<bool>(verify())) {
      armed_ = false;
      return ConfirmState::Ready;
    }
    if (temporal_detail::Now() >= due_) {
      armed_ = false;
      return ConfirmState::Expired;
    }
    return ConfirmState::Waiting;
  }
  void Reset() noexcept { armed_ = false; }
  bool Armed() const noexcept { return armed_; }
  constexpr explicit operator bool() const noexcept { return armed_; }
};

} // namespace fn
