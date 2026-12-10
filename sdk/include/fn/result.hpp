#pragma once

// Full Result<T,E> API (SAM-103): lean base + monadic/co_await extensions.
// Lean-only path: include fn/result_core.hpp directly. Docs: docs/fn_runtime.md §7.
#include "fn/option.hpp"
#include "fn/result_core.hpp"
#include "fn/result_ops.hpp"
