#pragma once

// Internal detail header: JsonWriter is a toolchain/host serializer, not part of
// the public plugin fn:: surface (SDK-DESIGN-RU.md ch. 5.2). Kept in namespace fn
// for existing callers (fn/json.hpp, fn/kv.hpp, fn/bt.hpp, fn/chart.hpp,
// fn/bench.hpp, fn/estimate.hpp, tests).

#include <cstdint>
#include <string_view>

namespace fn {

template <typename Buf>
struct JsonWriter {
  // Глубина запятых покрывает kJsonMaxDepth = 32 (как парсер fn::json).
  // Глубже — fail-closed: поддерево заменяется null, взводится Overflowed,
  // лишние begin/end проглатываются до баланса; эмит всегда валидный JSON.
  static constexpr uint8_t kJsonMaxDepth = 32;
  Buf* b_ = nullptr;
  uint8_t depth_ = 0;
  bool first_[33]{};
  bool expect_value_ = false;
  bool overflow_ = false;
  uint32_t clipped_ = 0;

  JsonWriter() noexcept = default;
  explicit JsonWriter(Buf& b) noexcept { reset(b); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void reset(Buf& b) noexcept { b_ = &b; depth_ = 0; first_[0] = true; expect_value_ = false; overflow_ = false; clipped_ = 0; }

  // What: было ли отсечение слишком глубокого поддерева (см. класс).
  // Low-level: чтение липкого флага (сбрасывается только reset),
  // ни во что не lowers.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool Overflowed() const noexcept { return overflow_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void preValue() noexcept {
    if (b_ == nullptr) return;
    if (expect_value_) { expect_value_ = false; return; }
    if (!first_[depth_]) b_->Append(",");
    first_[depth_] = false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void key(std::string_view k) noexcept {
    if (b_ == nullptr || clipped_ != 0) return;
    preValue();
    appendQuoted(k);
    b_->Append(":");
    expect_value_ = true;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void beginObject() noexcept { beginComposite("{"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void endObject() noexcept { endComposite("}"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void beginArray() noexcept { beginComposite("["); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void endArray() noexcept { endComposite("]"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(std::string_view v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); appendQuoted(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(int64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendInt(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(uint64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendUInt(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(int32_t v) noexcept { value(static_cast<int64_t>(v)); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(uint32_t v) noexcept { value(static_cast<uint64_t>(v)); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(float v, int prec = 2) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendFloatFmt(v, prec); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(double v, int prec = 2) noexcept { value(static_cast<float>(v), prec); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(bool v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(v ? "true" : "false"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void null() noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append("null"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void raw(std::string_view already_json) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(already_json); }

  // What: открыть контейнер или null-заглушку за лимитом глубины.
  // Low-level: запятая родителя + "{" / "[" либо "null" + проглатывание.
  // Cost: O(1) + Append.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + Append.
  // Source: —
  // Since: —
  void beginComposite(std::string_view open) noexcept {
    if (b_ == nullptr) return;
    if (clipped_ != 0) {
      if (clipped_ != 0xFFFFFFFFu) ++clipped_;
      return;
    }
    preValue();
    if (depth_ < kJsonMaxDepth) {
      b_->Append(open);
      ++depth_;
      first_[depth_] = true;
      return;
    }
    // Лимит глубины: null-заглушка вместо поддерева, дальше — проглатывание
    // до парного закрытия (clipped_ считает вложенные открытия обоих видов).
    b_->Append("null");
    overflow_ = true;
    clipped_ = 1;
  }
  // What: закрыть контейнер (за лимитом — проглотить до баланса).
  // Low-level: счётчик clipped_ либо "}" / "]" + depth--.
  // Cost: O(1) + Append.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + Append.
  // Source: —
  // Since: —
  void endComposite(std::string_view close) noexcept {
    if (b_ == nullptr) return;
    if (clipped_ != 0) {
      --clipped_;
      return;
    }
    if (depth_ > 0) --depth_;
    b_->Append(close);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void appendQuoted(std::string_view s) noexcept {
    static constexpr char kH[] = "0123456789abcdef";
    b_->Append("\"");
    for (char c : s) {
      if (c == '"') b_->Append("\\\"");
      else if (c == '\\') b_->Append("\\\\");
      else if (c == '\n') b_->Append("\\n");
      else if (c == '\r') b_->Append("\\r");
      else if (c == '\t') b_->Append("\\t");
      else if (static_cast<unsigned char>(c) < 0x20) {
        b_->Append("\\u00");
        b_->Append(std::string_view(&kH[(c >> 4) & 0xF], 1));
        b_->Append(std::string_view(&kH[c & 0xF], 1));
      } else {
        b_->Append(std::string_view(&c, 1));
      }
    }
    b_->Append("\"");
  }
};

} // namespace fn
