#include "fentanyl/codegen/kv.hpp"

#include <cstddef>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace fentanyl::codegen {
namespace {

bool IsWhitespace(unsigned char c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

bool BomAt(std::string_view text, std::size_t at) {
  return at + 2 < text.size() && static_cast<unsigned char>(text[at]) == 0xEF &&
         static_cast<unsigned char>(text[at + 1]) == 0xBB &&
         static_cast<unsigned char>(text[at + 2]) == 0xBF;
}

// Token kinds mirror the prototype tokenizer: a structural brace or a text
// token. Text never contains braces or quotes.
struct Token {
  enum class Kind { Text, OpenBrace, CloseBrace } kind = Kind::Text;
  std::string text;
};

class Tokenizer {
public:
  explicit Tokenizer(std::string_view text) : text_(text) {}

  bool Next(Token &out) {
    const std::size_t n = text_.size();
    while (i_ < n) {
      const unsigned char c = static_cast<unsigned char>(text_[i_]);
      if (BomAt(text_, i_)) {
        i_ += 3;
        continue;
      }
      if (IsWhitespace(c)) {
        ++i_;
        continue;
      }
      if (c == '/' && i_ + 1 < n && text_[i_ + 1] == '/') {
        const std::size_t newline = text_.find('\n', i_);
        i_ = newline == std::string_view::npos ? n : newline + 1;
        continue;
      }
      if (c == '{' || c == '}') {
        out.kind = c == '{' ? Token::Kind::OpenBrace : Token::Kind::CloseBrace;
        out.text.clear();
        ++i_;
        return true;
      }
      if (c == '"') {
        out.kind = Token::Kind::Text;
        out.text.clear();
        std::size_t j = i_ + 1;
        while (j < n) {
          const char inner = text_[j];
          if (inner == '\\' && j + 1 < n) {
            out.text.push_back(text_[j + 1]);
            j += 2;
          } else if (inner == '"') {
            ++j;
            break;
          } else {
            out.text.push_back(inner);
            ++j;
          }
        }
        i_ = j;
        return true;
      }
      // Bare token: stop at whitespace, braces or a quote.
      const std::size_t begin = i_;
      while (i_ < n) {
        const char ch = text_[i_];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '{' ||
            ch == '}' || ch == '"') {
          break;
        }
        ++i_;
      }
      out.kind = Token::Kind::Text;
      out.text.assign(text_.substr(begin, i_ - begin));
      return true;
    }
    return false;
  }

private:
  std::string_view text_;
  std::size_t i_ = 0;
};

} // namespace

const KvEntry *KvBlock::Find(std::string_view key) const {
  const auto it = items.find(std::string(key));
  return it == items.end() ? nullptr : &it->second;
}

const KvBlock *KvBlock::FindBlock(std::string_view key) const {
  const KvEntry *entry = Find(key);
  return entry != nullptr && entry->IsBlock() ? entry->child.get() : nullptr;
}

const std::string *KvBlock::FindScalar(std::string_view key) const {
  const KvEntry *entry = Find(key);
  return entry != nullptr && !entry->IsBlock() ? &entry->value : nullptr;
}

KvBlock ParseKeyValues(std::string_view text) {
  KvBlock root;
  std::vector<KvBlock *> stack;
  stack.push_back(&root);

  bool have_key = false;
  std::string key;
  Token token;
  Tokenizer tokenizer(text);

  while (tokenizer.Next(token)) {
    switch (token.kind) {
    case Token::Kind::OpenBrace: {
      auto child = std::make_unique<KvBlock>();
      KvBlock *child_ptr = child.get();
      if (have_key) {
        KvEntry entry;
        entry.child = std::move(child);
        stack.back()->items.insert_or_assign(key, std::move(entry));
        have_key = false;
        key.clear();
      }
      stack.push_back(child_ptr);
      break;
    }
    case Token::Kind::CloseBrace:
      if (stack.size() > 1) {
        stack.pop_back();
      }
      have_key = false;
      key.clear();
      break;
    case Token::Kind::Text:
      if (!have_key) {
        key = std::move(token.text);
        token.text.clear();
        have_key = true;
      } else {
        KvEntry entry;
        entry.value = std::move(token.text);
        token.text.clear();
        stack.back()->items.insert_or_assign(key, std::move(entry));
        have_key = false;
        key.clear();
      }
      break;
    }
  }
  return root;
}

} // namespace fentanyl::codegen
