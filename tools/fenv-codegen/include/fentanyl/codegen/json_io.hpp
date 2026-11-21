#pragma once
#ifndef FENTANYL_CODEGEN_JSON_IO_HPP
#define FENTANYL_CODEGEN_JSON_IO_HPP

// JSON input/output helpers.
//
// Input and the manifest object model use the vendored nlohmann/json
// (source2-dump/dezlock-dump/vendor/json.hpp) as instructed by PROTOTYPE.md.
// nlohmann's object type is an ordered std::map, so iteration is already
// sorted by key; the renderer below still spells the ordering out and applies
// the prototype's byte rules:
//
//   * object keys sorted by UTF-8 bytes (std::map order) at every depth;
//   * arrays in IR order;
//   * 2-space indent, `": "` after keys, `[]`/`{}` for empty containers;
//   * ASCII only: non-ASCII escaped as \uXXXX (surrogate pairs above BMP);
//   * integers only (hashes, counts, RVAs), no floats;
//   * LF line endings, exactly one trailing newline.

#include <string>
#include <string_view>

#include <json.hpp> // vendored nlohmann/json (JSON_NOEXCEPTION in this build)

namespace fentanyl::codegen {

using Json = nlohmann::json;

// Renders `value` in Python `json.dumps(indent=2, sort_keys=True,
// ensure_ascii=True)` layout plus the contract's single trailing newline.
// Returns false (with an explanation) for values outside the contract, e.g.
// floating point.
bool RenderJson(const Json &value, std::string &out, std::string &error);

// Parses without exceptions (nlohmann's allow_exceptions=false). Trailing
// whitespace is tolerated the same way Python's json.loads tolerates it.
bool ParseJson(std::string_view text, Json &out);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_JSON_IO_HPP
