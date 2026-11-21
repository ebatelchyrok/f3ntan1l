#pragma once
#ifndef FENTANYL_CODEGEN_KV_HPP
#define FENTANYL_CODEGEN_KV_HPP

// Source 2 KeyValues reader.
//
// Behaviourally identical to tools/gen_localization.py / gen_game_events.py as
// exercised by the prototype loader: quoted and bare tokens, `//` line
// comments, backslash escapes (`\"` -> `"`, `\n` -> `n`), nested blocks, and a
// UTF-8 BOM treated as whitespace anywhere. Duplicate keys replace earlier
// values (Python dict assignment semantics). The map keeps keys ordered, which
// makes every downstream table deterministic without a second sort.

#include <map>
#include <memory>
#include <string>
#include <string_view>

namespace fentanyl::codegen {

struct KvBlock;

struct KvEntry {
  std::string value;              // scalar text (empty for blocks)
  std::unique_ptr<KvBlock> child; // set when the entry is a block

  KvEntry() = default;
  KvEntry(KvEntry &&) noexcept = default;
  KvEntry &operator=(KvEntry &&) noexcept = default;
  KvEntry(const KvEntry &) = delete;
  KvEntry &operator=(const KvEntry &) = delete;

  bool IsBlock() const noexcept { return child != nullptr; }
};

struct KvBlock {
  std::map<std::string, KvEntry> items;

  const KvEntry *Find(std::string_view key) const;
  const KvBlock *FindBlock(std::string_view key) const;
  const std::string *FindScalar(std::string_view key) const;
};

KvBlock ParseKeyValues(std::string_view text);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_KV_HPP
