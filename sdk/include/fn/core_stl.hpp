#pragma once

// REMOVED (SAM-61 round 1). fn/core_stl.hpp was a compatibility umbrella over
// T0+T1+variant and violated the tier rule ("one header must not pull more
// than its tier", docs/fn_runtime.md). All in-tree dota/ consumers now include
// granular headers directly (fn/option.hpp, fn/result.hpp, fn/vec.hpp, ...);
// dota/omni.hpp lists the full granular surface. Include those instead.
// This file is a tombstone: delete it at the next tree pass that can
// remove files (this session has no file-deletion tool).

#error "fn/core_stl.hpp removed in SAM-61: include granular fn/ headers (docs/fn_runtime.md)"
