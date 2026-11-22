#pragma once
#ifndef FENTANYL_CODEGEN_DISCOVERY_HPP
#define FENTANYL_CODEGEN_DISCOVERY_HPP

// Input discovery shared by the emit commands and the self-test.
//
// Each helper returns an empty path when the input is absent; callers turn that
// into a SKIP instead of a failure (a machine without a dump or without wire
// blobs must not fabricate a registry).

#include "cli.hpp"

// Newest repository dump that carries a dezlock `_all-modules.json`.
fs::path FindRepoDumpDir(const fs::path &repo_root);

// Dump directory with a project-dumper `fenv-ir.json`.
fs::path FindFenvIrDumpDir(const Cli &cli);

// Directory with raw FileDescriptorProto blobs (`wire/*.bin`, `*.fdpb`).
fs::path FindWireBlobDir(const Cli &cli);

#endif // FENTANYL_CODEGEN_DISCOVERY_HPP
