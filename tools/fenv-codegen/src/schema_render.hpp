#pragma once
#ifndef FENTANYL_CODEGEN_SCHEMA_RENDER_HPP
#define FENTANYL_CODEGEN_SCHEMA_RENDER_HPP

// Private contract between the schema table resolver and the family
// renderers. Each renderer owns one artifact and appends complete lines; the
// shared helpers only format scalars so all four files agree on hex casing and
// width (0x%08X, uppercase).

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>

#include "fentanyl/codegen/emit_schema.hpp"

namespace fentanyl::codegen {

inline void AppendHex32(std::string &out, std::uint32_t value) {
  char buffer[16];
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08X",
                                    static_cast<unsigned>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

inline void AppendU32(std::string &out, std::uint32_t value) {
  char buffer[16];
  const int written =
      std::snprintf(buffer, sizeof(buffer), "%u", static_cast<unsigned>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

inline void AppendBool(std::string &out, bool value) {
  out.append(value ? "true" : "false");
}

// One artifact per family. `error` is reserved for internal inconsistencies
// (the tables are already validated by BuildSchemaTables).
bool RenderSchemaFields(const SchemaTables &tables, std::string &out,
                        std::string &error);
bool RenderSchemaArrays(const SchemaTables &tables, std::string &out,
                        std::string &error);
bool RenderSchemaBlobs(const SchemaTables &tables, std::string &out,
                       std::string &error);
bool RenderSchemaStrings(const SchemaTables &tables, std::string &out,
                         std::string &error);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_SCHEMA_RENDER_HPP
