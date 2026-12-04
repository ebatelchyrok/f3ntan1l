// Golden-fixture mirror header: keeps C_Foo inside the loader mirror scope.
// Only the SCHEMA_CLASS declaration matters for scope; FIELD rows here are
// illustrative and are never parsed for row data (rows come from the dump).
#pragma once
#include "../../schema_runtime.hpp"
namespace sdk {
struct C_Foo {
    SCHEMA_CLASS("client.dll", "C_Foo");
};
} // namespace sdk
