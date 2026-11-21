/**
 * fenv-schema - Steam library discovery
 *
 * Finds Dota 2's `game\\bin\\win64` directory without hardcoding machine paths:
 *   1. `FENTANYL_DOTA2_BIN_DIR` environment variable;
 *   2. Steam installation root from the registry (HKCU `SteamPath`, then
 *      HKLM `InstallPath`);
 *   3. every library listed in `<steam>\\steamapps\\libraryfolders.vdf`.
 *
 * A candidate is accepted only if it actually contains `schemasystem.dll`, so a
 * stale VDF entry cannot silently redirect the scan.
 */
#pragma once
#ifndef FENV_GAME_LOCATE_HPP
#define FENV_GAME_LOCATE_HPP

#include <filesystem>
#include <string>
#include <vector>

namespace fenv {

struct LocateResult {
  std::filesystem::path bin_dir;  // empty when nothing matched
  std::vector<std::string> tried; // provenance trail for diagnostics
};

// Returns the first candidate directory that contains `schemasystem.dll`.
LocateResult LocateDotaBinDir();

// Extracts the `"path" "<value>"` entries of a Steam `libraryfolders.vdf` body.
// Public so the self-test and future tooling can reuse the parser.
std::vector<std::filesystem::path>
ParseLibraryFolders(const std::string &vdf_text);

} // namespace fenv

#endif // FENV_GAME_LOCATE_HPP
