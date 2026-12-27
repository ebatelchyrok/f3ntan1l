// SAM-205: опечатка в теге dota::timers::Timers::Next<Tag> обязана ломать
// сборку, а не молча возвращать sentinel Duration{-1}.
// EXPECT: [SAM205-E03]
#include "dota/timers.hpp"

struct TotallyNotATimerTag {};

void Sam205E61TimerTagTypo() {
  const dota::timers::Timers t{};
  (void)t.Next<TotallyNotATimerTag>();
}
