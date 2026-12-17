// SAM-189: Game-глагол из воркера не собирается: гейт читает настоящий
// дескриптор Order_Submit из сгенерированной таблицы, выдача из WorkerCtx
// падает здесь с [SAM189-E01], а не у рантайм-сторожа хоста.
// EXPECT: [SAM189-E01]
#include "dota/context.hpp"

void Sam189WorkerIssuesOrder(dota::ctx::WorkerCtx &w) {
  dota::OrderEvent ev{};
  dota::ctx::Orders::Submit(w, ev);
}
