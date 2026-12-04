// Golden-fixture mirror header: keeps C_Bar inside the loader mirror scope.
#pragma once
#include "../../schema_runtime.hpp"
namespace sdk {
struct C_Bar {
    SCHEMA_CLASS("client.dll", "C_Bar");
};
} // namespace sdk
