// SAM-187: игровой глагол Orders доступен только из GameCtx: вызов из
// WorkerCtx не компилируется, ошибка называет глагол и подсказывает переход.
// EXPECT: [SAM114-E45]
#include "dota/context.hpp"

void Sam187WorkerOrders(dota::ctx::WorkerCtx &w) { w.Orders(); }
