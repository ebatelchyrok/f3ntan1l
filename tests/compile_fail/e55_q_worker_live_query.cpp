// SAM-197: live world queries are unavailable on the worker; the worker
// carries Snap queries only (the error names the way out).
// EXPECT: [SAM197-E11]
#include "dota/context.hpp"

void Sam197E55WorkerLiveQuery(dota::ctx::WorkerCtx &w) { (void)w.Heroes(); }
