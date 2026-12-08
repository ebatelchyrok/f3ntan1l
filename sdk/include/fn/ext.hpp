#pragma once

// REMOVED (SAM-61). fn/ext.hpp was an umbrella over T0+T1 and violated the
// tier rule ("one header must not pull more than its tier", docs/fn_runtime.md).
// Its only consumer (dota/omni.hpp) now includes the granular headers
// explicitly. Include those instead:
//   fn/algo.hpp, fn/bits.hpp, fn/bitset.hpp, fn/fixed.hpp,
//   fn/hash.hpp, fn/rand.hpp, fn/scratch.hpp, fn/str.hpp
// This file is a tombstone: delete it at the next tree pass that can
// remove files (this session has no file-deletion tool).

#error "fn/ext.hpp removed in SAM-61: include granular fn/ headers (docs/fn_runtime.md)"
