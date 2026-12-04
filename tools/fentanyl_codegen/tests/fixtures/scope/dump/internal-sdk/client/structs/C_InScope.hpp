// Scope-fixture mirror header: only C_InScope is declared; C_OutScope must
// be filtered out of the loaded IR with loud skip counters.
#pragma once
#include "../../schema_runtime.hpp"
namespace sdk {
struct C_InScope {
    SCHEMA_CLASS("client.dll", "C_InScope");
};
} // namespace sdk
