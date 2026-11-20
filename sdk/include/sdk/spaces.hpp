#pragma once

#include "dota/spaces.hpp"

namespace sdk {

using ::dota::GameClockTag;
using ::dota::EngineClockTag;
using ::dota::RealClockTag;
using ::dota::ClockDuration;
using ::dota::Timestamp;
using ::dota::GameTime;
using ::dota::EngineTime;
using ::dota::RealTime;
using ::dota::GameDur;
using ::dota::EngineDur;
using ::dota::RealDur;

using ::dota::WorldSpace;
using ::dota::ScreenSpace;
using ::dota::MinimapSpace;
using ::dota::HudLocalSpace;
using ::dota::Point2D;
using ::dota::WorldPos;
using ::dota::ScreenPos;
using ::dota::MinimapPos;
using ::dota::HudLocalPos;

namespace Clocks  = ::dota::Clocks;
namespace Project = ::dota::Project;

} // namespace sdk
