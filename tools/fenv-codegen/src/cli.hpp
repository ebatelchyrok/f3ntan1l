#pragma once
#ifndef FENTANYL_CODEGEN_CLI_HPP
#define FENTANYL_CODEGEN_CLI_HPP

// CLI contract shared by the fenv-codegen entry point and the per-domain TUs.
//
// main.cpp owns the dispatch table only. Every command and self-test
// translation unit links against this contract instead of re-declaring the
// flags, exit codes and resolved paths, so the CLI surface cannot drift
// between the entry point and a domain TU.

#include <cstdio>
#include <filesystem>
#include <string>

inline constexpr char kTool[] = "fenv-codegen";
inline constexpr char kVersion[] = "0.4.0";

inline constexpr int kExitOk = 0;
inline constexpr int kExitFailure = 1;
inline constexpr int kExitUsage = 2;
inline constexpr int kExitUnimplemented = 3;

namespace fs = std::filesystem;

enum class Action {
  None,
  Help,
  Version,
  SelfTest,
  EmitManifest,
  CheckDrift,
  Emit,
};

struct Cli {
  Action action = Action::None;
  fs::path repo_root;
  fs::path dump_dir;
  fs::path vpk_dir;
  fs::path vpk_cache;
  fs::path map_vpk;
  fs::path out;
  fs::path out_dir;
  fs::path manifest;
  fs::path golden;
  fs::path lua_lib;
  fs::path wrapper_zip;
  std::string family;
  bool allow_env = true;
  std::string error;
};

// Parses argv into `cli`, resolving defaults and the repository root.
bool ParseCli(int argc, char **argv, Cli &cli);

// Prints the usage block; the same text goes to stdout (--help) and stderr
// (usage errors).
void PrintUsage(std::FILE *stream);

#endif // FENTANYL_CODEGEN_CLI_HPP
