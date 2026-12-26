#pragma once

// fn::ser — бинарный формат с номерами полей и версией схемы (план v3 F-18).
// Для снимков, replay, сохранений плагина и обмена контрактами между
// плагинами. Правила: новые поля только в конце, старые не удаляются
// (пропуск неизвестных по wire-типу); версия кадра новее Schema<T>::kVersion
// отвергается кодом (SchemaMismatch), старая принимается по append-only.
//
// Кадр: magic u32 LE + version u16 LE, затем теги varint (field << 3 | wire).
// Wire: 0 = varint, 1 = fixed32, 2 = fixed64, 3 = bytes (u32 LE длина).
// Знаковые целые — zigzag, float/double — fixed, строки и вложенные
// сообщения — bytes. Повторяемые поля пишутся несколькими тегами подряд.
//
// Композиции: Option<T>/Vec<T>/InplaceVec<T> — только с плоским T
// (скаляр, строка, enum, сообщение, EnumMap). Вложенные Option/Vec сквозь
// Setting отклоняются на компиляции (static_assert [SAM186-E01/E02]:
// repeated-теги без длины стирают границы элементов, отсутствующий None
// неотличим от пустого) — для таких схем использовать fn::json.

#include "fn/option.hpp"
#include "fn/reflect.hpp"
#include "fn/result.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string_view>
#include <type_traits>
#include <utility>

namespace fn {
namespace ser {

constexpr uint32_t kMagic = 0x46534552u;

enum class Wire : uint8_t {
    Varint = 0,
    Fixed32 = 1,
    Fixed64 = 2,
    Bytes = 3
};

enum class Err : uint8_t {
    None = 0,
    Overflow = 1,
    Truncated = 2,
    BadTag = 3,
    BadWire = 4,
    SchemaMismatch = 5
};

// What: текст ошибки кодека (статическая строка, never null).
// Low-level: чистый switch, ни во что не lowers.
// Cost: без аллокаций, constexpr.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(Err e) noexcept {
    switch (e) {
    case Err::None: return "ok";
    case Err::Overflow: return "buffer overflow";
    case Err::Truncated: return "truncated input";
    case Err::BadTag: return "bad tag";
    case Err::BadWire: return "bad wire type";
    case Err::SchemaMismatch: return "schema mismatch";
    }
    return "unknown ser error";
}

struct Error {
    Err code = Err::None;
    uint32_t field = 0;
};

struct Stats {
    uint16_t version = 0;
    uint32_t unknown_fields = 0;
};

template <typename T>
struct Schema {
    static constexpr uint16_t kVersion = 1;
};

struct Writer {
    uint8_t *buf = nullptr;
    std::size_t cap = 0;
    std::size_t pos = 0;
    Error err{};

    // What: счётный прогон (без буфера, только длина).
    // Low-level: те же методы с buf=nullptr, ни во что не lowers.
    // Cost: O(поля).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(поля).
    // Source: —
    // Since: —
    static Writer Counting() noexcept { return Writer{nullptr, 0xFFFFFFFFu}; }

    // What: писатель поверх буфера вызывающего.
    // Low-level: прямые записи LE/varint, ни во что не lowers.
    // Cost: O(байты); переполнение липкое (Overflow).
    // Thread: owning thread.
    explicit Writer(uint8_t *b, std::size_t c) noexcept : buf(b), cap(c) {}

    // What: всё ли записалось без переполнения.
    // Low-level: чтение кода, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    bool Ok() const noexcept { return err.code == Err::None; }

    // What: первая ошибка записи с номером поля.
    // Low-level: чтение полей, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    Error Status() const noexcept { return err; }

    // What: занятые байты буфера.
    // Low-level: чтение счётчика, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    std::size_t Size() const noexcept { return pos; }

    // What: липкая первая ошибка записи с номером поля.
    // Low-level: запись полей, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool Fail(Err c, uint32_t field) noexcept {
        if (err.code == Err::None) {
            err.code = c;
            err.field = field;
        }
        return false;
    }
    // What: положить один байт (переполнение липкое).
    // Low-level: запись + счётчик, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool PutByte(uint8_t v, uint32_t field) noexcept {
        if (pos >= cap) return Fail(Err::Overflow, field);
        if (buf != nullptr) buf[pos] = v;
        ++pos;
        return true;
    }
    // What: положить сырые байты (переполнение липкое).
    // Low-level: копия + счётчик, ни во что не lowers.
    // Cost: O(n).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(n).
    // Source: —
    // Since: —
    bool PutBytes(const void *v, std::size_t n, uint32_t field) noexcept {
        if (pos + n < pos || pos + n > cap) return Fail(Err::Overflow, field);
        if (buf != nullptr && n > 0)
            for (std::size_t i = 0; i < n; ++i)
                buf[pos + i] = static_cast<const uint8_t *>(v)[i];
        pos += n;
        return true;
    }

    // What: записать varint (младшие группы по 7 бит, MSB = продолжение).
    // Low-level: цикл до 10 байт, ни во что не lowers.
    // Cost: O(байты).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(байты).
    // Source: —
    // Since: —
    bool WriteVarint(uint64_t v, uint32_t field = 0) noexcept {
        while (v >= 0x80u) {
            if (!PutByte(static_cast<uint8_t>(v | 0x80u), field)) return false;
            v >>= 7;
        }
        return PutByte(static_cast<uint8_t>(v), field);
    }

    // What: записать тег (field << 3 | wire) varint-ом.
    // Low-level: WriteVarint, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool WriteTag(uint32_t field, Wire wire, uint32_t ctx = 0) noexcept {
        if (field == 0 || field >= (1u << 29))
            return Fail(Err::BadTag, ctx);
        return WriteVarint((static_cast<uint64_t>(field) << 3) |
                               static_cast<uint64_t>(wire),
                           ctx);
    }

    // What: записать знаковое как zigzag-varint.
    // Low-level: сдвиг + WriteVarint, ни во что не lowers.
    // Cost: O(байты).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(байты).
    // Source: —
    // Since: —
    bool WriteZig32(int32_t v, uint32_t field = 0) noexcept {
        // Каст до сдвига: v << 1 в int32_t при |v| >= 2^30 — знаковое
        // переполнение/левый сдвиг отрицательного (UB, на MSVC молчит).
        // Маска знака — арифметический v >> 31 (C++20: все единицы для
        // отрицательных), значение — беззнаковый u << 1 (mod 2^32).
        const uint32_t u = static_cast<uint32_t>(v);
        return WriteVarint((u << 1) ^ static_cast<uint32_t>(v >> 31), field);
    }

    // What: записать 64-битное знаковое как zigzag-varint.
    // Low-level: сдвиг + WriteVarint, ни во что не lowers.
    // Cost: O(байты).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(байты).
    // Source: —
    // Since: —
    bool WriteZig64(int64_t v, uint32_t field = 0) noexcept {
        return WriteVarint((static_cast<uint64_t>(v >> 63)) ^
                               (static_cast<uint64_t>(v) << 1),
                           field);
    }

    // What: записать fixed32 little-endian (float через bit_cast).
    // Low-level: 4 байта LE, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool WriteFixed32(uint32_t v, uint32_t field = 0) noexcept {
        const uint8_t b[4] = {static_cast<uint8_t>(v),
                              static_cast<uint8_t>(v >> 8),
                              static_cast<uint8_t>(v >> 16),
                              static_cast<uint8_t>(v >> 24)};
        return PutBytes(b, 4, field);
    }

    // What: записать fixed64 little-endian (double через bit_cast).
    // Low-level: 8 байт LE, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool WriteFixed64(uint64_t v, uint32_t field = 0) noexcept {
        const uint8_t b[8] = {
            static_cast<uint8_t>(v),      static_cast<uint8_t>(v >> 8),
            static_cast<uint8_t>(v >> 16), static_cast<uint8_t>(v >> 24),
            static_cast<uint8_t>(v >> 32), static_cast<uint8_t>(v >> 40),
            static_cast<uint8_t>(v >> 48), static_cast<uint8_t>(v >> 56)};
        return PutBytes(b, 8, field);
    }

    // What: записать байты с u32 LE длиной.
    // Low-level: длина + копия, ни во что не lowers.
    // Cost: O(n).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(n).
    // Source: —
    // Since: —
    bool WriteBytes(std::string_view v, uint32_t field = 0) noexcept {
        if (v.size() > 0xFFFFFFFFu) return Fail(Err::Overflow, field);
        const uint32_t n = static_cast<uint32_t>(v.size());
        const uint8_t b[4] = {static_cast<uint8_t>(n),
                              static_cast<uint8_t>(n >> 8),
                              static_cast<uint8_t>(n >> 16),
                              static_cast<uint8_t>(n >> 24)};
        if (!PutBytes(b, 4, field)) return false;
        return PutBytes(v.data(), n, field);
    }

    // What: записать заголовок кадра (magic + version).
    // Low-level: fixed32 + 2 байта LE, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool WriteHeader(uint16_t version) noexcept {
        const uint8_t b[6] = {
            static_cast<uint8_t>(kMagic),
            static_cast<uint8_t>(kMagic >> 8),
            static_cast<uint8_t>(kMagic >> 16),
            static_cast<uint8_t>(kMagic >> 24),
            static_cast<uint8_t>(version),
            static_cast<uint8_t>(version >> 8)};
        return PutBytes(b, 6, 0);
    }
};

struct Reader {
    const uint8_t *p = nullptr;
    std::size_t size = 0;
    std::size_t pos = 0;
    Error err{};

    // What: читатель поверх среза вызывающего (без копий).
    // Low-level: курсор по срезу, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    explicit Reader(const uint8_t *b, std::size_t n) noexcept
        : p(b), size(n) {}

    // What: всё ли прочиталось без ошибок.
    // Low-level: чтение кода, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    bool Ok() const noexcept { return err.code == Err::None; }

    // What: первая ошибка чтения с номером поля.
    // Low-level: чтение полей, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    Error Status() const noexcept { return err; }

    // What: непрочитанный остаток в байтах.
    // Low-level: вычитание курсоров, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    std::size_t Remaining() const noexcept {
        return pos <= size ? size - pos : 0;
    }

    // What: липкая первая ошибка чтения с номером поля.
    // Low-level: запись полей, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool Fail(Err c, uint32_t field) noexcept {
        if (err.code == Err::None) {
            err.code = c;
            err.field = field;
        }
        return false;
    }

    // What: прочитать varint (до 10 байт, обрыв = Truncated).
    // Low-level: цикл с MSB-продолжением, ни во что не lowers.
    // Cost: O(байты).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(байты).
    // Source: —
    // Since: —
    bool ReadVarint(uint64_t &v, uint32_t field = 0) noexcept {
        v = 0;
        for (int i = 0; i < 10; ++i) {
            if (pos >= size) return Fail(Err::Truncated, field);
            const uint8_t b = p[pos++];
            // 10-й байт сдвигается на 63 бита: живым бывает только бит 0
            // (значение < 2^64); старшие биты — обрезанный переполненный
            // varint, а не значение: только BadTag (fail-closed).
            if (i == 9 && (b & 0xFEu) != 0u)
                return Fail(Err::BadTag, field);
            v |= static_cast<uint64_t>(b & 0x7Fu) << (7 * i);
            if ((b & 0x80u) == 0u) return true;
        }
        return Fail(Err::BadTag, field);
    }

    // What: прочитать тег (номер поля + wire-тип).
    // Low-level: ReadVarint + маски, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool ReadTag(uint32_t &field, Wire &wire) noexcept {
        uint64_t t = 0;
        if (!ReadVarint(t, 0)) return false;
        field = static_cast<uint32_t>(t >> 3);
        const unsigned w = static_cast<unsigned>(t & 7u);
        if (field == 0 || w > 3u) return Fail(Err::BadTag, field);
        wire = static_cast<Wire>(w);
        return true;
    }

    // What: прочитать fixed32 little-endian.
    // Low-level: 4 байта LE, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool ReadFixed32(uint32_t &v, uint32_t field = 0) noexcept {
        if (Remaining() < 4) return Fail(Err::Truncated, field);
        v = static_cast<uint32_t>(p[pos]) |
            (static_cast<uint32_t>(p[pos + 1]) << 8) |
            (static_cast<uint32_t>(p[pos + 2]) << 16) |
            (static_cast<uint32_t>(p[pos + 3]) << 24);
        pos += 4;
        return true;
    }

    // What: прочитать fixed64 little-endian.
    // Low-level: 8 байт LE, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool ReadFixed64(uint64_t &v, uint32_t field = 0) noexcept {
        if (Remaining() < 8) return Fail(Err::Truncated, field);
        v = 0;
        for (int i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(p[pos + i]) << (8 * i);
        pos += 8;
        return true;
    }

    // What: прочитать байты с u32 LE длиной (вид в исходный срез).
    // Low-level: длина + подсрез, ни во что не lowers.
    // Cost: O(1) + потребление.
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1) + потребление.
    // Source: —
    // Since: —
    bool ReadBytes(std::string_view &v, uint32_t field = 0) noexcept {
        if (Remaining() < 4) return Fail(Err::Truncated, field);
        const uint32_t n = static_cast<uint32_t>(p[pos]) |
                           (static_cast<uint32_t>(p[pos + 1]) << 8) |
                           (static_cast<uint32_t>(p[pos + 2]) << 16) |
                           (static_cast<uint32_t>(p[pos + 3]) << 24);
        pos += 4;
        if (Remaining() < n) return Fail(Err::Truncated, field);
        v = std::string_view(reinterpret_cast<const char *>(p + pos), n);
        pos += n;
        return true;
    }

    // What: пропустить поле по wire-типу (для неизвестных номеров).
    // Low-level: varint/fixed — курсор, bytes — длина, ни во что не lowers.
    // Cost: O(пропуск).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(пропуск).
    // Source: —
    // Since: —
    bool Skip(Wire wire, uint32_t field = 0) noexcept {
        switch (wire) {
        case Wire::Varint: {
            uint64_t v = 0;
            return ReadVarint(v, field);
        }
        case Wire::Fixed32: {
            uint32_t v = 0;
            return ReadFixed32(v, field);
        }
        case Wire::Fixed64: {
            uint64_t v = 0;
            return ReadFixed64(v, field);
        }
        case Wire::Bytes: {
            std::string_view v;
            return ReadBytes(v, field);
        }
        }
        return Fail(Err::BadWire, field);
    }

    // What: прочитать и проверить заголовок кадра (magic + version).
    // Low-level: 6 байт LE + сравнение magic, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool ReadHeader(uint16_t &version) noexcept {
        if (Remaining() < 6) return Fail(Err::Truncated, 0);
        const uint32_t m = static_cast<uint32_t>(p[pos]) |
                           (static_cast<uint32_t>(p[pos + 1]) << 8) |
                           (static_cast<uint32_t>(p[pos + 2]) << 16) |
                           (static_cast<uint32_t>(p[pos + 3]) << 24);
        version = static_cast<uint16_t>(p[pos + 4] |
                                        (p[pos + 5] << 8));
        pos += 6;
        if (m != kMagic) return Fail(Err::SchemaMismatch, 0);
        return true;
    }
};

namespace detail_ser {

template <typename T>
constexpr bool IsBoolV =
    std::is_same_v<std::remove_cvref_t<T>, bool>;

template <typename T>
constexpr bool IsSignedIntV =
    std::is_integral_v<std::remove_cvref_t<T>> &&
    std::is_signed_v<std::remove_cvref_t<T>> && !IsBoolV<T>;

template <typename T>
constexpr bool IsUnsignedIntV =
    std::is_integral_v<std::remove_cvref_t<T>> &&
    std::is_unsigned_v<std::remove_cvref_t<T>> && !IsBoolV<T>;

template <typename T>
constexpr bool IsFloatV = std::is_floating_point_v<std::remove_cvref_t<T>>;

template <typename T>
constexpr bool IsStringViewV =
    std::is_same_v<std::remove_cvref_t<T>, std::string_view>;

// Прямые объявления пути записи: двухфазный lookup (clang) связывает
// не-ADL имена в шаблонах в точке определения, MSVC — в точке
// инстанцирования; без них MeasureValue/WriteValue/WriteFields видят друг
// друга только на снисходительности MSVC.
template <class T>
bool WriteValue(Writer &w, uint32_t field, const T &v);
template <class T>
bool WriteBareValue(Writer &w, const T &v);
template <class T>
uint32_t MeasureMessage(const T &v);
template <class T>
bool WriteFields(Writer &w, const T &v);

template <class T>
uint32_t MeasureValue(const T &v) {
    Writer c = Writer::Counting();
    WriteValue(c, 1, v);
    return static_cast<uint32_t>(c.Size());
}

template <class T>
bool WriteValue(Writer &w, uint32_t field, const T &v) {
    using Raw = std::remove_cvref_t<T>;
    if (!w.Ok()) return false;
    if constexpr (::fn::reflect::IsAnnotationV<Raw>) {
        return true;
    } else if constexpr (::fn::reflect::IsSettingV<Raw>) {
        return WriteValue(w, field, v.value);
    } else if constexpr (IsBoolV<Raw>) {
        return w.WriteTag(field, Wire::Varint) &&
               w.WriteVarint(v ? 1u : 0u, field);
    } else if constexpr (IsSignedIntV<Raw>) {
        if (!w.WriteTag(field, Wire::Varint)) return false;
        if constexpr (sizeof(Raw) <= 4)
            return w.WriteZig32(static_cast<int32_t>(v), field);
        else
            return w.WriteZig64(static_cast<int64_t>(v), field);
    } else if constexpr (IsUnsignedIntV<Raw>) {
        return w.WriteTag(field, Wire::Varint) &&
               w.WriteVarint(static_cast<uint64_t>(v), field);
    } else if constexpr (IsFloatV<Raw>) {
        if constexpr (sizeof(Raw) <= 4) {
            return w.WriteTag(field, Wire::Fixed32) &&
                   w.WriteFixed32(std::bit_cast<uint32_t>(
                                      static_cast<float>(v)),
                                  field);
        } else {
            return w.WriteTag(field, Wire::Fixed64) &&
                   w.WriteFixed64(std::bit_cast<uint64_t>(
                                      static_cast<double>(v)),
                                  field);
        }
    } else if constexpr (IsStringViewV<Raw>) {
        return w.WriteTag(field, Wire::Bytes) && w.WriteBytes(v, field);
    } else if constexpr (std::is_enum_v<Raw>) {
        return w.WriteTag(field, Wire::Varint) &&
               w.WriteVarint(static_cast<uint64_t>(
                                 static_cast<std::underlying_type_t<Raw>>(v)),
                             field);
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        using U = typename Raw::value_type;
        // Setting — прозрачная обёртка (.value пишется напрямую), поэтому
        // форма проверяется после снятия слоёв: иначе Option<Setting<Vec>>
        // обходит запрет и тихо теряет все элементы кроме последнего.
        using S = ::fn::reflect::StripSettingT<U>;
        static_assert(!::fn::reflect::IsVecV<S> &&
                          !::fn::reflect::IsInplaceVecV<S> &&
                          !::fn::reflect::IsOptionV<S>,
                      "fn::ser: Option<Vec/InplaceVec/Option> loses data in "
                      "the binary codec (repeated tags overwrite each other, "
                      "nested None is invisible); use fn::json or restructure "
                      "the schema [SAM186-E01]");
        if (!v.HasValue()) return true;
        return WriteValue(w, field, v.Value());
    } else if constexpr (::fn::reflect::IsVecV<Raw> ||
                         ::fn::reflect::IsInplaceVecV<Raw>) {
        using E = typename Raw::value_type;
        using S = ::fn::reflect::StripSettingT<E>;
        static_assert(!::fn::reflect::IsOptionV<S> &&
                          !::fn::reflect::IsVecV<S> &&
                          !::fn::reflect::IsInplaceVecV<S>,
                      "fn::ser: Vec<Option/Vec/InplaceVec> loses data in the "
                      "binary codec (absent None is invisible, nested "
                      "repeated tags erase element boundaries); use fn::json "
                      "or restructure the schema [SAM186-E02]");
        for (std::size_t i = 0; i < v.Size(); ++i)
            if (!WriteValue(w, field, v[i])) return false;
        return true;
    } else if constexpr (::fn::reflect::IsEnumMapV<Raw>) {
        using Key = typename ::fn::reflect::detail::EnumKeyOf<Raw>::Type;
        Writer c = Writer::Counting();
        for (std::size_t i = 0; i < Raw::size(); ++i)
            if (!WriteBareValue(c, v[static_cast<Key>(i)])) return false;
        const uint32_t n = static_cast<uint32_t>(c.Size());
        if (n > 0xFFFFFFFFu) return w.Fail(Err::Overflow, field);
        if (!w.WriteTag(field, Wire::Bytes)) return false;
        uint8_t lb[4] = {static_cast<uint8_t>(n),
                         static_cast<uint8_t>(n >> 8),
                         static_cast<uint8_t>(n >> 16),
                         static_cast<uint8_t>(n >> 24)};
        if (!w.PutBytes(lb, 4, field)) return false;
        for (std::size_t i = 0; i < Raw::size(); ++i)
            if (!WriteBareValue(w, v[static_cast<Key>(i)])) return false;
        return true;
    } else if constexpr (::fn::Reflectable<Raw>) {
        const uint32_t n = MeasureMessage(v);
        if (!w.WriteTag(field, Wire::Bytes)) return false;
        uint8_t lb[4] = {static_cast<uint8_t>(n),
                         static_cast<uint8_t>(n >> 8),
                         static_cast<uint8_t>(n >> 16),
                         static_cast<uint8_t>(n >> 24)};
        if (!w.PutBytes(lb, 4, field)) return false;
        return WriteFields(w, v);
    } else {
        static_assert(!sizeof(Raw),
                      "fn::ser: unsupported field type (add a branch in "
                      "detail_ser::WriteValue)");
        return false;
    }
}

template <class T>
bool WriteBareValue(Writer &w, const T &v) {
    using Raw = std::remove_cvref_t<T>;
    if (!w.Ok()) return false;
    if constexpr (IsBoolV<Raw>) {
        return w.WriteVarint(v ? 1u : 0u);
    } else if constexpr (IsSignedIntV<Raw>) {
        if constexpr (sizeof(Raw) <= 4)
            return w.WriteZig32(static_cast<int32_t>(v));
        else
            return w.WriteZig64(static_cast<int64_t>(v));
    } else if constexpr (IsUnsignedIntV<Raw>) {
        return w.WriteVarint(static_cast<uint64_t>(v));
    } else if constexpr (IsFloatV<Raw>) {
        if constexpr (sizeof(Raw) <= 4)
            return w.WriteFixed32(
                std::bit_cast<uint32_t>(static_cast<float>(v)));
        else
            return w.WriteFixed64(
                std::bit_cast<uint64_t>(static_cast<double>(v)));
    } else if constexpr (IsStringViewV<Raw>) {
        return w.WriteBytes(v);
    } else if constexpr (std::is_enum_v<Raw>) {
        return w.WriteVarint(static_cast<uint64_t>(
            static_cast<std::underlying_type_t<Raw>>(v)));
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        if (!v.HasValue()) return w.WriteVarint(0u);
        return w.WriteVarint(1u) && WriteBareValue(w, v.Value());
    } else {
        static_assert(!sizeof(Raw),
                      "fn::ser: EnumMap needs a scalar/string/Option value "
                      "type (aggregates are not positional)");
        return false;
    }
}

template <class T>
bool ReadBareValue(Reader &r, T &out, uint32_t field) {
    using Raw = std::remove_cvref_t<T>;
    if (!r.Ok()) return false;
    if constexpr (IsBoolV<Raw>) {
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        out = (v != 0u);
        return true;
    } else if constexpr (IsSignedIntV<Raw>) {
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        const uint64_t neg = v & 1u;
        const uint64_t mag = v >> 1;
        // Zigzag: !neg даёт m, neg даёт -m-1; оба влезают ровно при
        // mag <= max(Raw) (для int8: 127 не 0x7FFFFFFF — иначе молчаливое
        // усечение широкого значения вместо BadWire).
        constexpr uint64_t kMax =
            static_cast<uint64_t>(std::numeric_limits<Raw>::max());
        if (mag > kMax) return r.Fail(Err::BadWire, field);
        if constexpr (sizeof(Raw) <= 4) {
            const int32_t m = static_cast<int32_t>(mag);
            out = static_cast<Raw>(neg ? -m - 1 : m);
        } else {
            const int64_t m = static_cast<int64_t>(mag);
            out = static_cast<Raw>(neg ? -m - 1 : m);
        }
        return true;
    } else if constexpr (IsUnsignedIntV<Raw>) {
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        // Широкий varint в узкое поле — усечение: только BadWire.
        if constexpr (sizeof(Raw) < 8) {
            if (v > static_cast<uint64_t>(std::numeric_limits<Raw>::max()))
                return r.Fail(Err::BadWire, field);
        }
        out = static_cast<Raw>(v);
        return true;
    } else if constexpr (IsFloatV<Raw>) {
        if constexpr (sizeof(Raw) <= 4) {
            uint32_t v = 0;
            if (!r.ReadFixed32(v, field)) return false;
            out = static_cast<Raw>(std::bit_cast<float>(v));
        } else {
            uint64_t v = 0;
            if (!r.ReadFixed64(v, field)) return false;
            out = static_cast<Raw>(std::bit_cast<double>(v));
        }
        return true;
    } else if constexpr (IsStringViewV<Raw>) {
        return r.ReadBytes(out, field);
    } else if constexpr (std::is_enum_v<Raw>) {
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        using U = std::underlying_type_t<Raw>;
        if constexpr (std::is_signed_v<U>) {
            // Знаковый underlying: валидны [min..max] и их представление
            // как беззнакового (дополнение до 2^64 для отрицательных).
            constexpr uint64_t kHi =
                static_cast<uint64_t>(std::numeric_limits<U>::max());
            constexpr uint64_t kLo =
                static_cast<uint64_t>(std::numeric_limits<U>::min());
            if (v > kHi && v < kLo) return r.Fail(Err::BadWire, field);
        } else {
            if (v > static_cast<uint64_t>(std::numeric_limits<U>::max()))
                return r.Fail(Err::BadWire, field);
        }
        out = static_cast<Raw>(static_cast<U>(v));
        if (::fn::reflect::EnumNames<Raw>::kCount > 0 &&
            !::fn::reflect::EnumIsValid(out))
            return r.Fail(Err::BadWire, field);
        return true;
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        if (v == 0u) {
            out.Reset();
            return true;
        }
        typename Raw::value_type tmp{};
        if (!ReadBareValue(r, tmp, field)) return false;
        out = std::move(tmp);
        return true;
    } else {
        static_assert(!sizeof(Raw),
                      "fn::ser: EnumMap needs a scalar/string/Option value "
                      "type (aggregates are not positional)");
        return false;
    }
}

template <class T>
uint32_t MeasureMessage(const T &v) {
    Writer c = Writer::Counting();
    WriteFields(c, v);
    return static_cast<uint32_t>(c.Size());
}

template <class T>
bool WriteFields(Writer &w, const T &v) {
    uint32_t field_no = 0;
    ::fn::reflect::ForEachField(v, [&](std::string_view,
                                       const auto &field) {
        using F = std::remove_cvref_t<decltype(field)>;
        if constexpr (::fn::reflect::IsAnnotationV<F>) {
            return;
        } else {
            ++field_no;
            WriteValue(w, field_no, field);
        }
    });
    return w.Ok();
}

template <class T>
bool ReadValueInto(Reader &r, Wire wire, T &out, uint32_t field,
                   uint32_t &unknown);

template <class T>
bool ReadMessageFields(Reader &r, T &out, uint32_t &unknown) {
    while (r.Remaining() > 0 && r.Ok()) {
        uint32_t field = 0;
        Wire wire = Wire::Varint;
        if (!r.ReadTag(field, wire)) return false;
        bool found = false;
        uint32_t no = 0;
        ::fn::reflect::ForEachField(out, [&](std::string_view,
                                             auto &slot) {
            using F = std::remove_cvref_t<decltype(slot)>;
            if constexpr (::fn::reflect::IsAnnotationV<F>) {
                return;
            } else if (!found && r.Ok()) {
                ++no;
                if (no == field) {
                    found = true;
                    ReadValueInto(r, wire, slot, field, unknown);
                }
            }
        });
        if (!found) {
            if (!r.Skip(wire, field)) return false;
            ++unknown;
        }
        if (!r.Ok()) return false;
    }
    return r.Ok();
}

template <class T>
bool ReadValueInto(Reader &r, Wire wire, T &out, uint32_t field,
                   uint32_t &unknown) {
    using Raw = std::remove_cvref_t<T>;
    if (!r.Ok()) return false;
    if constexpr (::fn::reflect::IsAnnotationV<Raw>) {
        return r.Skip(wire, field);
    } else if constexpr (::fn::reflect::IsSettingV<Raw>) {
        if (!ReadValueInto(r, wire, out.value, field, unknown)) return false;
        // Аннотация-предикат проверяется на чтении недоверенного входа.
        if (!::fn::reflect::SettingCheck(out))
            return r.Fail(Err::BadWire, field);
        return true;
    } else if constexpr (IsBoolV<Raw>) {
        if (wire != Wire::Varint) return r.Fail(Err::BadWire, field);
        uint64_t v = 0;
        if (!r.ReadVarint(v, field)) return false;
        out = (v != 0u);
        return true;
    } else if constexpr (IsSignedIntV<Raw>) {
        if (wire != Wire::Varint) return r.Fail(Err::BadWire, field);
        return ReadBareValue(r, out, field);
    } else if constexpr (IsUnsignedIntV<Raw>) {
        if (wire != Wire::Varint) return r.Fail(Err::BadWire, field);
        return ReadBareValue(r, out, field);
    } else if constexpr (IsFloatV<Raw>) {
        if constexpr (sizeof(Raw) <= 4) {
            if (wire != Wire::Fixed32) return r.Fail(Err::BadWire, field);
        } else {
            if (wire != Wire::Fixed64) return r.Fail(Err::BadWire, field);
        }
        return ReadBareValue(r, out, field);
    } else if constexpr (IsStringViewV<Raw>) {
        if (wire != Wire::Bytes) return r.Fail(Err::BadWire, field);
        return r.ReadBytes(out, field);
    } else if constexpr (std::is_enum_v<Raw>) {
        if (wire != Wire::Varint) return r.Fail(Err::BadWire, field);
        return ReadBareValue(r, out, field);
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        using U = typename Raw::value_type;
        using S = ::fn::reflect::StripSettingT<U>;
        static_assert(!::fn::reflect::IsVecV<S> &&
                          !::fn::reflect::IsInplaceVecV<S> &&
                          !::fn::reflect::IsOptionV<S>,
                      "fn::ser: Option<Vec/InplaceVec/Option> loses data in "
                      "the binary codec (repeated tags overwrite each other, "
                      "nested None is invisible); use fn::json or restructure "
                      "the schema [SAM186-E01]");
        typename Raw::value_type tmp{};
        if (!ReadValueInto(r, wire, tmp, field, unknown)) return false;
        out = std::move(tmp);
        return true;
    } else if constexpr (::fn::reflect::IsVecV<Raw> ||
                         ::fn::reflect::IsInplaceVecV<Raw>) {
        using E = typename Raw::value_type;
        using S = ::fn::reflect::StripSettingT<E>;
        static_assert(!::fn::reflect::IsOptionV<S> &&
                          !::fn::reflect::IsVecV<S> &&
                          !::fn::reflect::IsInplaceVecV<S>,
                      "fn::ser: Vec<Option/Vec/InplaceVec> loses data in the "
                      "binary codec (absent None is invisible, nested "
                      "repeated tags erase element boundaries); use fn::json "
                      "or restructure the schema [SAM186-E02]");
        typename Raw::value_type tmp{};
        if (!ReadValueInto(r, wire, tmp, field, unknown)) return false;
        if constexpr (::fn::reflect::IsVecV<Raw>) {
            out.Push(std::move(tmp));
        } else {
            if (out.Push(std::move(tmp)).IsErr())
                return r.Fail(Err::Overflow, field);
        }
        return true;
    } else if constexpr (::fn::reflect::IsEnumMapV<Raw>) {
        if (wire != Wire::Bytes) return r.Fail(Err::BadWire, field);
        std::string_view payload;
        if (!r.ReadBytes(payload, field)) return false;
        Reader sub(reinterpret_cast<const uint8_t *>(payload.data()),
                   payload.size());
        using Key = typename ::fn::reflect::detail::EnumKeyOf<Raw>::Type;
        for (std::size_t i = 0; i < Raw::size(); ++i) {
            // Ошибка вложенного ридера — в родительский: иначе битый
            // payload давал бы успех с частично заполненным EnumMap.
            if (!ReadBareValue(sub, out[static_cast<Key>(i)], field)) {
                const Err sub_code = sub.Status().code;
                return r.Fail(sub_code == Err::None ? Err::Truncated
                                                    : sub_code,
                              field);
            }
        }
        if (sub.Remaining() != 0) return r.Fail(Err::BadWire, field);
        return true;
    } else if constexpr (::fn::Reflectable<Raw>) {
        if (wire != Wire::Bytes) return r.Fail(Err::BadWire, field);
        std::string_view payload;
        if (!r.ReadBytes(payload, field)) return false;
        Reader sub(reinterpret_cast<const uint8_t *>(payload.data()),
                   payload.size());
        if (!ReadMessageFields(sub, out, unknown)) {
            r.Fail(sub.Status().code, field);
            return false;
        }
        if (sub.Remaining() != 0) return r.Fail(Err::BadWire, field);
        return true;
    } else {
        static_assert(!sizeof(Raw),
                      "fn::ser: unsupported field type (add a branch in "
                      "detail_ser::ReadValueInto)");
        return false;
    }
}

}  // namespace detail_ser

// What: записать кадр сообщения (заголовок + поля) поверх буфера.
// Low-level: WriteHeader + теги по порядку (аннотации номеров не тратят).
// Cost: два прохода (замер + запись); без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — два прохода (замер + запись); без аллокаций.
// Source: —
// Since: —
template <typename T>
::fn::Result<Stats, Error> WriteMessage(Writer &w, const T &v,
                                        uint16_t version =
                                            Schema<T>::kVersion) {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>,
                  "fn::ser::WriteMessage needs a reflectable aggregate");
    if (!w.WriteHeader(version))
        return ::fn::Result<Stats, Error>::MakeErr(w.Status());
    if (!detail_ser::WriteFields(w, v))
        return ::fn::Result<Stats, Error>::MakeErr(w.Status());
    Stats s{};
    s.version = version;
    return ::fn::Result<Stats, Error>::MakeOk(s);
}

// What: разобрать кадр (magic + версия, чужие поля — счётчик).
// Low-level: курсор + пропуск по wire-типу; правило append-only.
// Cost: O(байты); без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(байты); без аллокаций.
// Source: —
// Since: —
template <typename T>
::fn::Result<Stats, Error> ParseMessage(Reader &r, T &out) {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>,
                  "fn::ser::ParseMessage needs a reflectable aggregate");
    uint16_t version = 0;
    if (!r.ReadHeader(version))
        return ::fn::Result<Stats, Error>::MakeErr(r.Status());
    Stats s{};
    s.version = version;
    // Версия новее известной: контракт не прочитать — SchemaMismatch
    // (fail-closed). Старая версия принимается: правило append-only
    // гарантирует префикс-совместимость, новые поля остаются дефолтными.
    if (version > Schema<T>::kVersion)
        return ::fn::Result<Stats, Error>::MakeErr(
            Error{Err::SchemaMismatch, 0});
    if (!detail_ser::ReadMessageFields(r, out, s.unknown_fields))
        return ::fn::Result<Stats, Error>::MakeErr(r.Status());
    if (r.Remaining() != 0)
        return ::fn::Result<Stats, Error>::MakeErr(
            Error{Err::BadTag, 0});
    return ::fn::Result<Stats, Error>::MakeOk(s);
}

}  // namespace ser
}  // namespace fn
