#pragma once

// REMOVED (SAM-61 round 1). nx/core_stl.hpp was an alias edge for the removed
// fn/core_stl.hpp umbrella (see that tombstone). The nx:: alias itself lives
// on (namespace nx = ::fn, see dota/entities.hpp); only this umbrella edge
// is gone. Include granular fn/ headers directly.
// This file is a tombstone: delete it at the next tree pass that can
// remove files (this session has no file-deletion tool).

#error "nx/core_stl.hpp removed in SAM-61: include granular fn/ headers (docs/fn_runtime.md)"
