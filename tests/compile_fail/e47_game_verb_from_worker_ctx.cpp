// SAM-189: уровень глагола перенесён в тип — Game-глагол (как Order_Submit)
// принимается только из Game-контекста; выдача из WorkerCtx не компилируется.
// EXPECT: [SAM189-E01]
#include "dota/context.hpp"
#include "dota/detail/api_verbs.hpp"

template <typename Ctx> void Sam189IssueOrder(Ctx &c) {
  static_assert(dota::abi::kVerbAllows<dota::abi::ApiVerbLevel::Game,
                                       typename Ctx::level_tag>,
      "[SAM189-E01] Order_Submit is a Game-level verb: issue it from "
      "dota::ctx::GameCtx (co_await w.On<fn::Game>()), not from a worker");
  (void)c;
}

void Sam189WorkerIssuesOrder(dota::ctx::WorkerCtx &w) { Sam189IssueOrder(w); }
