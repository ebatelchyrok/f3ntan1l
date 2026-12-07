#pragma once

#include "dota/async.hpp"
#include "fn/stop_token.hpp"

namespace sdk::async {

using ::dota::async::Task;
using ::dota::async::WaitTicks;
using ::dota::async::WaitSeconds;
using ::dota::async::WaitDuration;
using ::dota::async::WaitUntil;
using ::dota::async::CastSender;
using ::fn::StopSource;
using ::fn::StopToken;

} // namespace sdk::async
