// Compile-only probe: the whole public SDK surface must still compile under
// /std:c++23preview, in both DOTA_BUILD_DLL and DOTA_BUILD_COFF flavours
// (flags come from tools/cxx23_probe.py, mirroring bzl/dota_rules.bzl).
#include "dota/omni.hpp"
