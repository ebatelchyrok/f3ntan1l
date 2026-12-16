#pragma once

// fn::kv — разбор KeyValues и KV3 для своих данных плагина (план v3 F-18).
// Оба формата складываются в fn::json::Doc (арена вызывающего, без
// аллокаций); KV3-тело — это JSON, KeyValues — quoted-токены со скобками.
// Запись — обратно в текст; файлы только через kCapFiles снаружи.

#include "fn/json.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fn {
namespace kv {

namespace detail_kv {

template <std::size_t Cap>
struct Kv1Parser {
    std::string_view s{};
    std::size_t i = 0;
    uint32_t line = 1;
    uint32_t col = 1;
    ::fn::json::Doc<Cap> *doc = nullptr;
    ::fn::json::Error err{};

    void Advance() noexcept {
        if (i >= s.size()) return;
        if (s[i] == '\n') {
            ++line;
            col = 1;
        } else {
            ++col;
        }
        ++i;
    }
    void SkipWs() noexcept {
        while (i < s.size()) {
            const char c = s[i];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                Advance();
                continue;
            }
            if (c == '/' && i + 1 < s.size() && s[i + 1] == '/') {
                while (i < s.size() && s[i] != '\n') Advance();
                continue;
            }
            break;
        }
    }
    bool Fail(::fn::json::Err c) noexcept {
        if (err.code == ::fn::json::Err::None) {
            err.code = c;
            err.line = line;
            err.col = col;
        }
        return false;
    }
    bool ParseQuoted(std::string_view &out) noexcept {
        SkipWs();
        if (i >= s.size() || s[i] != '"')
            return Fail(::fn::json::Err::UnexpectedChar);
        Advance();
        const std::size_t start = i;
        while (i < s.size() && s[i] != '"') {
            if (s[i] == '\\') {
                Advance();
                if (i >= s.size()) return Fail(::fn::json::Err::Truncated);
                Advance();
            } else if (s[i] == '\n') {
                return Fail(::fn::json::Err::UnterminatedString);
            } else {
                Advance();
            }
        }
        if (i >= s.size()) return Fail(::fn::json::Err::Truncated);
        out = s.substr(start, i - start);
        Advance();
        return true;
    }
    bool ParseBlock(uint32_t parent) noexcept {
        int guard = 0;
        while (true) {
            if (++guard > 100000) return Fail(::fn::json::Err::Truncated);
            SkipWs();
            if (i >= s.size()) return Fail(::fn::json::Err::Truncated);
            if (s[i] == '}') {
                Advance();
                return true;
            }
            std::string_view key;
            if (!ParseQuoted(key)) return false;
            SkipWs();
            if (i < s.size() && s[i] == '{') {
                Advance();
                ::fn::json::Node n;
                n.type = ::fn::json::Type::Object;
                n.key = key;
                n.line = line;
                n.col = col;
                auto idx = doc->AppendChild(parent, n);
                if (!idx.HasValue()) return Fail(::fn::json::Err::Overflow);
                if (!ParseBlock(idx.Value())) return false;
            } else {
                std::string_view val;
                if (!ParseQuoted(val)) return false;
                ::fn::json::Node n;
                n.type = ::fn::json::Type::String;
                n.key = key;
                n.str = val;
                n.line = line;
                n.col = col;
                if (!doc->AppendChild(parent, n).HasValue())
                    return Fail(::fn::json::Err::Overflow);
            }
        }
    }
};

template <typename Buf>
void WriteIndent(Buf &buf, int indent) {
    for (int i = 0; i < indent; ++i) buf.Append("  ");
}

template <std::size_t Cap, typename Buf>
void WriteScalarKv1(const ::fn::json::Doc<Cap> &doc, uint32_t idx,
                    Buf &buf) {
    const ::fn::json::Node *m = doc.At(idx);
    if (m == nullptr) {
        buf.Append("\"\"");
        return;
    }
    buf.Append("\"");
    switch (m->type) {
    case ::fn::json::Type::Null: break;
    case ::fn::json::Type::Bool:
        buf.Append(m->boolean ? "true" : "false");
        break;
    case ::fn::json::Type::Int: buf.AppendInt(m->integer); break;
    case ::fn::json::Type::Double:
        buf.AppendFloatFmt(static_cast<float>(m->number), 6);
        break;
    case ::fn::json::Type::String: buf.Append(m->str); break;
    case ::fn::json::Type::Array:
    case ::fn::json::Type::Object: break;
    }
    buf.Append("\"");
}

template <std::size_t Cap, typename Buf>
void WriteChildrenKv1(const ::fn::json::Doc<Cap> &doc, uint32_t node,
                      Buf &buf, int indent) {
    for (uint32_t k = doc.ChildAt(node, 0);
         k != ::fn::json::Node::kNone;) {
        const ::fn::json::Node *m = doc.At(k);
        if (m == nullptr) break;
        const uint32_t next = m->next_sibling;
        WriteIndent(buf, indent);
        buf.Append("\"");
        buf.Append(m->key);
        buf.Append("\"");
        if (m->type == ::fn::json::Type::Object) {
            buf.Append("\n");
            WriteIndent(buf, indent);
            buf.Append("{\n");
            WriteChildrenKv1(doc, k, buf, indent + 1);
            WriteIndent(buf, indent);
            buf.Append("}\n");
        } else if (m->type == ::fn::json::Type::Array) {
            buf.Append("\n");
            WriteIndent(buf, indent);
            buf.Append("{\n");
            uint32_t n = 0;
            for (uint32_t c = doc.ChildAt(k, 0);
                 c != ::fn::json::Node::kNone;) {
                const ::fn::json::Node *e = doc.At(c);
                if (e == nullptr) break;
                const uint32_t enext = e->next_sibling;
                WriteIndent(buf, indent + 1);
                buf.Append("\"");
                buf.AppendInt(static_cast<int64_t>(n++));
                buf.Append("\" ");
                WriteScalarKv1(doc, c, buf);
                buf.Append("\n");
                c = enext;
            }
            WriteIndent(buf, indent);
            buf.Append("}\n");
        } else {
            buf.Append(" ");
            WriteScalarKv1(doc, k, buf);
            buf.Append("\n");
        }
        k = next;
    }
}

}  // namespace detail_kv

// What: разобрать KeyValues1-текст в дерево (неявный корень-объект).
// Low-level: quoted-токены + скобки, комментарии //, ни во что не lowers.
// Cost: O(n + узлы); без аллокаций (переполнение -> Overflow).
// Thread: owning thread.
template <std::size_t Cap>
::fn::json::Error ParseKeyValues(::fn::json::Doc<Cap> &doc,
                                 std::string_view text) noexcept {
    doc.nodes.Clear();
    doc.root = ::fn::json::Node::kNone;
    ::fn::json::Node n;
    n.type = ::fn::json::Type::Object;
    auto root = doc.AppendChild(::fn::json::Node::kNone, n);
    if (!root.HasValue())
        return ::fn::json::Error{::fn::json::Err::Overflow, 1, 1};
    detail_kv::Kv1Parser<Cap> p;
    p.s = text;
    p.doc = &doc;
    p.SkipWs();
    while (p.i < p.s.size()) {
        std::string_view key;
        if (!p.ParseQuoted(key)) return p.err;
        p.SkipWs();
        if (p.i < p.s.size() && p.s[p.i] == '{') {
            p.Advance();
            ::fn::json::Node block;
            block.type = ::fn::json::Type::Object;
            block.key = key;
            block.line = p.line;
            block.col = p.col;
            auto idx = doc.AppendChild(root.Value(), block);
            if (!idx.HasValue())
                return ::fn::json::Error{::fn::json::Err::Overflow, p.line,
                                         p.col};
            if (!p.ParseBlock(idx.Value())) return p.err;
        } else {
            std::string_view val;
            if (!p.ParseQuoted(val)) return p.err;
            ::fn::json::Node leaf;
            leaf.type = ::fn::json::Type::String;
            leaf.key = key;
            leaf.str = val;
            leaf.line = p.line;
            leaf.col = p.col;
            if (!doc.AppendChild(root.Value(), leaf).HasValue())
                return ::fn::json::Error{::fn::json::Err::Overflow, p.line,
                                         p.col};
        }
        p.SkipWs();
    }
    return ::fn::json::Error{};
}

// What: разобрать KV3-текст (шапка <!-- ... --> + JSON-тело) в дерево.
// Low-level: пропуск шапки до -->, затем Doc::Parse, ни во что не lowers.
// Cost: O(n + узлы); без аллокаций.
// Thread: owning thread.
template <std::size_t Cap>
::fn::json::Error ParseKv3(::fn::json::Doc<Cap> &doc,
                           std::string_view text) noexcept {
    std::size_t i = 0;
    while (i < text.size() && (text[i] == ' ' || text[i] == '\t' ||
                               text[i] == '\r' || text[i] == '\n'))
        ++i;
    if (text.size() - i < 4 || text.substr(i, 4) != "<!--")
        return ::fn::json::Error{::fn::json::Err::UnexpectedChar, 1, 1};
    std::size_t end = text.find("-->", i);
    if (end == std::string_view::npos)
        return ::fn::json::Error{::fn::json::Err::Truncated, 1, 1};
    return doc.Parse(text.substr(end + 3));
}

// What: записать дерево как KeyValues1-текст (массивы — индексные блоки).
// Low-level: quoted-ключи и отступы, числа/bool как строки, ни во что не lowers.
// Cost: O(узлы x глубина); без аллокаций (усечение — дело буфера).
// Thread: owning thread.
template <std::size_t Cap, typename Buf>
void WriteKeyValues(const ::fn::json::Doc<Cap> &doc, Buf &buf) {
    const uint32_t root = doc.Root();
    if (root == ::fn::json::Node::kNone) return;
    detail_kv::WriteChildrenKv1(doc, root, buf, 0);
}

// What: записать дерево как KV3-текст (шапка + JSON-тело).
// Low-level: шапка-константа + WriteDoc, ни во что не lowers.
// Cost: O(узлы); без аллокаций.
// Thread: owning thread.
template <std::size_t Cap, typename Buf>
void WriteKv3(const ::fn::json::Doc<Cap> &doc, Buf &buf) {
    buf.Append("<!-- kv3 encoding:text:version{fn-kv3:1} -->\n");
    const uint32_t root = doc.Root();
    if (root == ::fn::json::Node::kNone) {
        buf.Append("null");
        return;
    }
    ::fn::JsonWriter<Buf> w(buf);
    ::fn::json::WriteDoc(w, doc, root);
}

}  // namespace kv
}  // namespace fn
