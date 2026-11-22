#pragma once
#ifndef FENTANYL_CODEGEN_COMMANDS_HPP
#define FENTANYL_CODEGEN_COMMANDS_HPP

// Entry points main.cpp dispatches to.
//
// Only the top-level actions live here; the per-family emitters are declared in
// emit_commands.hpp and are reached through CommandEmit.

#include "cli.hpp"

int CommandEmitManifest(const Cli &cli);
int CommandCheckDrift(const Cli &cli);
int CommandEmit(const Cli &cli);

#endif // FENTANYL_CODEGEN_COMMANDS_HPP
