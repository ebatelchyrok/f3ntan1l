// Golden-fixture mirror header: keeps C_Baz inside the loader mirror scope.
#pragma once
#include "../../schema_runtime.hpp"
namespace sdk {
struct C_Baz {
    SCHEMA_CLASS("server.dll", "C_Baz");
};
} // namespace sdk
