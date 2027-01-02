#pragma once

// fn::kv — разбор KeyValues и KV3 для своих данных плагина (план v3 F-18).
// Оба формата складываются в fn::json::Doc (арена вызывающего, без
// аллокаций); KV3-тело — это JSON, KeyValues — quoted-токены со скобками.
// Строки разворачиваются (escapes, \u) в арену дерева — как в JSON, writer
// экранирует обратно, round-trip стабилен. Вложенность ограничена 32
// (TooDeep, как в JSON). Вложенные контейнеры пишутся блоками (массивы —
// индексными; при перечитывании массив станет объектом: в KV1 массивы и
// есть объекты с числовыми ключами). Запись — обратно в текст; файлы только
// через kCapFiles снаружи.

#include "fn/json.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace fn {
namespace kv {

namespace detail_kv {

template <std::size_t Cap, std::size_t StrCap>
struct Kv1Parser {
    std::string_view s{};
    std::size_t i = 0;
    uint32_t line = 1;
    uint32_t col = 1;
    ::fn::json::Doc<Cap, StrCap> *doc = nullptr;
    ::fn::InplaceVec<char, StrCap> *strs = nullptr;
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
    // What: развернуть сырой quoted-срез в арену дерева.
    // Low-level: detail_json::InternStr, ни во что не lowers.
    // Cost: O(n); переполнение — Overflow через Fail вызывающего.
    // Thread: owning thread.
    bool Intern(std::string_view raw, std::string_view &out) noexcept {
        return ::fn::json::detail_json::InternStr(strs, raw, out,
                                                 err.code);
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
                // Как в JSON SAX (ParseString): \u требует ровно 4 hex-цифры;
                // битый escape — ошибка, а не молчаливый U+FFFD + литералы
                // из UnescapeTo.
                if (s[i] == 'u') {
                    for (int k = 0; k < 4; ++k) {
                        Advance();
                        if (i >= s.size())
                            return Fail(::fn::json::Err::Truncated);
                        const char c = s[i];
                        const bool hex =
                            (c >= '0' && c <= '9') ||
                            (c >= 'a' && c <= 'f') ||
                            (c >= 'A' && c <= 'F');
                        if (!hex)
                            return Fail(::fn::json::Err::UnterminatedString);
                    }
                    Advance();
                } else {
                    Advance();
                }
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
    bool ParseBlock(uint32_t parent, int depth) noexcept {
        // Рекурсия по каждой "{" — ограничить как в JSON, иначе вложенный
        // на ~10^5 вход валит стек (DoS на fuzz-цели).
        if (depth > ::fn::json::detail_json::kMaxDepth)
            return Fail(::fn::json::Err::TooDeep);
        int guard = 0;
        while (true) {
            if (++guard > 100000) return Fail(::fn::json::Err::Truncated);
            SkipWs();
            if (i >= s.size()) return Fail(::fn::json::Err::Truncated);
            if (s[i] == '}') {
                Advance();
                return true;
            }
            std::string_view key_raw;
            if (!ParseQuoted(key_raw)) return false;
            std::string_view key;
            if (!Intern(key_raw, key)) return false;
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
                if (!ParseBlock(idx.Value(), depth + 1)) return false;
            } else {
                std::string_view val_raw;
                if (!ParseQuoted(val_raw)) return false;
                std::string_view val;
                if (!Intern(val_raw, val)) return false;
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

// What: дописать строку с KV1-экранированием (кавычки, backslash, \n\r\t).
// Low-level: проход с заменами, ни во что не lowers.
// Cost: O(n); усечение — дело буфера.
// Thread: owning thread.
template <typename Buf>
void AppendKvEscaped(Buf &buf, std::string_view v) {
    for (char c : v) {
        if (c == '"') buf.Append("\\\"");
        else if (c == '\\') buf.Append("\\\\");
        else if (c == '\n') buf.Append("\\n");
        else if (c == '\r') buf.Append("\\r");
        else if (c == '\t') buf.Append("\\t");
        else buf.Append(std::string_view(&c, 1));
    }
}

template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteScalarKv1(const ::fn::json::Doc<Cap, StrCap> &doc, uint32_t idx,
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
    case ::fn::json::Type::Double: {
        char tmp[40]{};
        const uint32_t n = ::fn::json::FormatDouble(
            m->number, std::span<char>(tmp, 40), 17);
        buf.Append(std::string_view(tmp, n <= 40u ? n : 40u));
        break;
    }
    case ::fn::json::Type::String: AppendKvEscaped(buf, m->str); break;
    case ::fn::json::Type::Array:
    case ::fn::json::Type::Object: break;
    }
    buf.Append("\"");
}

template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteKvEntry(const ::fn::json::Doc<Cap, StrCap> &doc, uint32_t idx,
                  std::string_view key, Buf &buf, int indent);

template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteChildrenKv1(const ::fn::json::Doc<Cap, StrCap> &doc, uint32_t node,
                      Buf &buf, int indent, bool indexed) {
    uint32_t n = 0;
    for (uint32_t k = doc.ChildAt(node, 0);
         k != ::fn::json::Node::kNone;) {
        const ::fn::json::Node *m = doc.At(k);
        if (m == nullptr) break;
        const uint32_t next = m->next_sibling;
        if (indexed) {
            char nb[24]{};
            int nn = 0;
            uint32_t t = n++;
            if (t == 0) {
                nb[nn++] = '0';
            } else {
                char rev[10]{};
                int rn = 0;
                while (t > 0 && rn < 10) {
                    rev[rn++] = static_cast<char>('0' + (t % 10u));
                    t /= 10u;
                }
                while (rn > 0) nb[nn++] = rev[--rn];
            }
            WriteKvEntry(doc, k, std::string_view(nb, nn), buf, indent);
        } else {
            WriteKvEntry(doc, k, m->key, buf, indent);
        }
        k = next;
    }
}

template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteKvEntry(const ::fn::json::Doc<Cap, StrCap> &doc, uint32_t idx,
                  std::string_view key, Buf &buf, int indent) {
    const ::fn::json::Node *m = doc.At(idx);
    if (m == nullptr) return;
    WriteIndent(buf, indent);
    buf.Append("\"");
    AppendKvEscaped(buf, key);
    buf.Append("\"");
    if (m->type == ::fn::json::Type::Object) {
        // Вложенный блок; перечитывание даёт объект с теми же полями.
        buf.Append("\n");
        WriteIndent(buf, indent);
        buf.Append("{\n");
        WriteChildrenKv1(doc, idx, buf, indent + 1, false);
        WriteIndent(buf, indent);
        buf.Append("}\n");
    } else if (m->type == ::fn::json::Type::Array) {
        // Массивы в KV1 — индексные блоки; перечитывание даёт объект
        // (в KV1 это одно и то же: массивы и есть объекты с числовыми
        // ключами, значения при этом сохраняются).
        buf.Append("\n");
        WriteIndent(buf, indent);
        buf.Append("{\n");
        WriteChildrenKv1(doc, idx, buf, indent + 1, true);
        WriteIndent(buf, indent);
        buf.Append("}\n");
    } else {
        buf.Append(" ");
        WriteScalarKv1(doc, idx, buf);
        buf.Append("\n");
    }
}

}  // namespace detail_kv

// What: разобрать KeyValues1-текст в дерево (неявный корень-объект).
// Low-level: quoted-токены + скобки, комментарии //, ни во что не lowers.
// Cost: O(n + узлы); без аллокаций (переполнение -> Overflow).
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n + узлы); без аллокаций (переполнение -> Overflow).
// Source: —
// Since: —
template <std::size_t Cap, std::size_t StrCap = Cap * 16>
::fn::json::Error ParseKeyValues(::fn::json::Doc<Cap, StrCap> &doc,
                                 std::string_view text) noexcept {
    doc.nodes.Clear();
    doc.strs.Clear();
    doc.root = ::fn::json::Node::kNone;
    ::fn::json::Node n;
    n.type = ::fn::json::Type::Object;
    auto root = doc.AppendChild(::fn::json::Node::kNone, n);
    if (!root.HasValue())
        return ::fn::json::Error{::fn::json::Err::Overflow, 1, 1};
    detail_kv::Kv1Parser<Cap, StrCap> p;
    p.s = text;
    p.doc = &doc;
    p.strs = &doc.strs;
    p.SkipWs();
    while (p.i < p.s.size()) {
        std::string_view key_raw;
        if (!p.ParseQuoted(key_raw)) return p.err;
        std::string_view key;
        if (!p.Intern(key_raw, key)) return p.err;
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
            if (!p.ParseBlock(idx.Value(), 1)) return p.err;
        } else {
            std::string_view val_raw;
            if (!p.ParseQuoted(val_raw)) return p.err;
            std::string_view val;
            if (!p.Intern(val_raw, val)) return p.err;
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n + узлы); без аллокаций.
// Source: —
// Since: —
template <std::size_t Cap, std::size_t StrCap = Cap * 16>
::fn::json::Error ParseKv3(::fn::json::Doc<Cap, StrCap> &doc,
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(узлы x глубина); без аллокаций (усечение — дело буфера).
// Source: —
// Since: —
template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteKeyValues(const ::fn::json::Doc<Cap, StrCap> &doc, Buf &buf) {
    const uint32_t root = doc.Root();
    if (root == ::fn::json::Node::kNone) return;
    detail_kv::WriteChildrenKv1(doc, root, buf, 0, false);
}

// What: записать дерево как KV3-текст (шапка + JSON-тело).
// Low-level: шапка-константа + WriteDoc, ни во что не lowers.
// Cost: O(узлы); без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(узлы); без аллокаций.
// Source: —
// Since: —
template <std::size_t Cap, std::size_t StrCap, typename Buf>
void WriteKv3(const ::fn::json::Doc<Cap, StrCap> &doc, Buf &buf) {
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

using kv::ParseKeyValues;
using kv::ParseKv3;
using kv::WriteKeyValues;
using kv::WriteKv3;

}  // namespace fn
