#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/vec.hpp"

namespace fn {

struct KvNode {
    std::string_view key{};
    std::string_view val{};
    KvNode*          children     = nullptr;
    size_t           child_count  = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const KvNode* Get(std::string_view k) const noexcept {
        for (size_t i = 0; i < child_count; ++i) {
            if (children[i].key == k) return &children[i];
        }
        return nullptr;
    }

    std::string_view AsStr(std::string_view fallback = {}) const noexcept {
        return val.empty() ? fallback : val;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    int64_t AsInt(int64_t fallback = 0) const noexcept {
        if (val.empty()) return fallback;
        int64_t res = 0;
        bool neg = false;
        size_t i = 0;
        if (val[0] == '-') { neg = true; i = 1; }
        if (i >= val.size()) return fallback;
        for (; i < val.size(); ++i) {
            if (val[i] < '0' || val[i] > '9') break;
            res = res * 10 + (val[i] - '0');
        }
        return neg ? -res : res;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float AsFloat(float fallback = 0.0f) const noexcept {
        if (val.empty()) return fallback;
        bool neg = (val[0] == '-');
        size_t i = neg ? 1 : 0;
        float int_part = 0.0f;
        float frac_part = 0.0f;
        float div = 1.0f;
        bool in_frac = false;
        for (; i < val.size(); ++i) {
            char c = val[i];
            if (c == '.') { in_frac = true; continue; }
            if (c < '0' || c > '9') break;
            if (!in_frac) int_part = int_part * 10.0f + static_cast<float>(c - '0');
            else { div *= 10.0f; frac_part += static_cast<float>(c - '0') / div; }
        }
        float out = int_part + frac_part;
        return neg ? -out : out;
    }
};

namespace detail_kv {

inline void SkipWs(std::string_view s, size_t& i) noexcept {
    while (i < s.size()) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ',' || c == ':') {
            ++i;
            continue;
        }
        if (c == '/' && i + 1 < s.size() && s[i + 1] == '/') {
            while (i < s.size() && s[i] != '\n') ++i;
            continue;
        }
        break;
    }
}

inline std::string_view ParseToken(std::string_view s, size_t& i) noexcept {
    SkipWs(s, i);
    if (i >= s.size()) return {};
    if (s[i] == '"') {
        size_t start = ++i;
        while (i < s.size() && s[i] != '"') ++i;
        std::string_view tok = (i >= start && start <= s.size())
                                   ? std::string_view(s.data() + start, i - start)
                                   : std::string_view{};
        if (i < s.size()) ++i;
        return tok;
    }
    size_t start = i;
    while (i < s.size()) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
            c == '{' || c == '}' || c == ':' || c == ',' || c == '"') {
            break;
        }
        ++i;
    }
    return (i >= start && start <= s.size())
               ? std::string_view(s.data() + start, i - start)
               : std::string_view{};
}

inline void ParseBlock(std::string_view s, size_t& i, KvNode& out_parent) {
    Vec<KvNode, 16, ScratchPolicy> kids;
    while (i < s.size()) {
        SkipWs(s, i);
        if (i >= s.size()) break;
        if (s[i] == '}') { ++i; break; }
        if (s[i] == '{') { ++i; continue; }

        std::string_view key = ParseToken(s, i);
        if (key.empty()) break;

        SkipWs(s, i);
        KvNode child{};
        child.key = key;
        if (i < s.size() && s[i] == '{') {
            ++i;
            ParseBlock(s, i, child);
        } else if (i < s.size() && s[i] != '}') {
            child.val = ParseToken(s, i);
        }
        kids.Push(child);
    }

    if (kids.Size() > 0) {
        KvNode* arr = static_cast<KvNode*>(ScratchPolicy::Alloc(kids.Size() * sizeof(KvNode), alignof(KvNode)));
        for (size_t k = 0; k < kids.Size(); ++k) arr[k] = kids[k];
        out_parent.children    = arr;
        out_parent.child_count = kids.Size();
    }
}

} // namespace detail_kv

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline KvNode* ParseKvOrJson(std::string_view text) {
    KvNode* root = static_cast<KvNode*>(ScratchPolicy::Alloc(sizeof(KvNode), alignof(KvNode)));
    *root = KvNode{};
    root->key = "root";
    size_t i = 0;
    detail_kv::ParseBlock(text, i, *root);
    return root;
}

} // namespace fn
