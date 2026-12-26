#pragma once


#include "fn/enum_map.hpp"
#include "fn/fixed_string.hpp"
#include "fn/inplace_vec.hpp"
#include "fn/option.hpp"
#include "fn/refined.hpp"
#include "fn/vec.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fn {
namespace reflect {
namespace detail {

struct ProbeArg {
    // Rvalue conversion so aggregate-arity probing also accepts move-only
    // members (e.g. SAM-192 Script/UnitScripts via movable CancelSource,
    // fn::InplaceVec: movable but not copyable); copyable members still
    // convert through the same function, and reference collapsing keeps
    // reference members probing as before.
    template <class T>
    constexpr operator T&&() const noexcept;
};

template <class T, std::size_t... I>
constexpr bool ProbeN(std::index_sequence<I...>) {
    return requires { T{((void)I, ProbeArg{})...}; };
}

template <class T, std::size_t N>
constexpr bool Probe() {
    return ProbeN<T>(std::make_index_sequence<N>{});
}

template <class T, std::size_t Lo, std::size_t Hi>
constexpr std::size_t CountFrom() {
    if constexpr (Lo == Hi) {
        return Lo;
    } else {
        constexpr std::size_t Mid = (Lo + Hi + 1) / 2;
        if constexpr (Probe<T, Mid>()) {
            return CountFrom<T, Mid, Hi>();
        } else {
            return CountFrom<T, Lo, Mid - 1>();
        }
    }
}

template <class T>
constexpr std::size_t RawCount() {
    if constexpr (!Probe<T, 0>()) {
        return 65;
    } else if constexpr (Probe<T, 65>()) {
        return 65;
    } else {
        return CountFrom<T, 0, 64>();
    }
}


template <std::size_t N>
struct TieAsTuple {
    template <class T>
    static constexpr auto Get(T& obj) {
        static_assert(N <= 64, "fn::reflect: aggregate has more than 64 fields, "
                               "split the struct (see docs/fn_runtime.md)");
        return std::tuple<>{};
    }
};

// BEGIN GENERATED TIE (tools/gen_reflect_tie.py - do not hand-edit)
template <>
struct TieAsTuple<0> {
    template <class T>
    static constexpr auto Get(T& obj) {
        return std::tuple<>();
    }
};
template <>
struct TieAsTuple<1> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0] = obj;
        return std::forward_as_tuple(r0);
    }
};
template <>
struct TieAsTuple<2> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1] = obj;
        return std::forward_as_tuple(r0, r1);
    }
};
template <>
struct TieAsTuple<3> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2] = obj;
        return std::forward_as_tuple(r0, r1, r2);
    }
};
template <>
struct TieAsTuple<4> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3);
    }
};
template <>
struct TieAsTuple<5> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4);
    }
};
template <>
struct TieAsTuple<6> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5);
    }
};
template <>
struct TieAsTuple<7> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6);
    }
};
template <>
struct TieAsTuple<8> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7);
    }
};
template <>
struct TieAsTuple<9> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8);
    }
};
template <>
struct TieAsTuple<10> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9);
    }
};
template <>
struct TieAsTuple<11> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10);
    }
};
template <>
struct TieAsTuple<12> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11);
    }
};
template <>
struct TieAsTuple<13> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12);
    }
};
template <>
struct TieAsTuple<14> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13);
    }
};
template <>
struct TieAsTuple<15> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14);
    }
};
template <>
struct TieAsTuple<16> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15);
    }
};
template <>
struct TieAsTuple<17> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16);
    }
};
template <>
struct TieAsTuple<18> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17);
    }
};
template <>
struct TieAsTuple<19> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18);
    }
};
template <>
struct TieAsTuple<20> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19);
    }
};
template <>
struct TieAsTuple<21> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20);
    }
};
template <>
struct TieAsTuple<22> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21);
    }
};
template <>
struct TieAsTuple<23> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22);
    }
};
template <>
struct TieAsTuple<24> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23);
    }
};
template <>
struct TieAsTuple<25> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24);
    }
};
template <>
struct TieAsTuple<26> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25);
    }
};
template <>
struct TieAsTuple<27> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26);
    }
};
template <>
struct TieAsTuple<28> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27);
    }
};
template <>
struct TieAsTuple<29> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28);
    }
};
template <>
struct TieAsTuple<30> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29);
    }
};
template <>
struct TieAsTuple<31> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30);
    }
};
template <>
struct TieAsTuple<32> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31);
    }
};
template <>
struct TieAsTuple<33> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32);
    }
};
template <>
struct TieAsTuple<34> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33);
    }
};
template <>
struct TieAsTuple<35> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34);
    }
};
template <>
struct TieAsTuple<36> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35);
    }
};
template <>
struct TieAsTuple<37> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36);
    }
};
template <>
struct TieAsTuple<38> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37);
    }
};
template <>
struct TieAsTuple<39> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38);
    }
};
template <>
struct TieAsTuple<40> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39);
    }
};
template <>
struct TieAsTuple<41> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40);
    }
};
template <>
struct TieAsTuple<42> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41);
    }
};
template <>
struct TieAsTuple<43> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42);
    }
};
template <>
struct TieAsTuple<44> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43);
    }
};
template <>
struct TieAsTuple<45> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44);
    }
};
template <>
struct TieAsTuple<46> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45);
    }
};
template <>
struct TieAsTuple<47> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46);
    }
};
template <>
struct TieAsTuple<48> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47);
    }
};
template <>
struct TieAsTuple<49> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48);
    }
};
template <>
struct TieAsTuple<50> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49);
    }
};
template <>
struct TieAsTuple<51> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50);
    }
};
template <>
struct TieAsTuple<52> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51);
    }
};
template <>
struct TieAsTuple<53> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52);
    }
};
template <>
struct TieAsTuple<54> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53);
    }
};
template <>
struct TieAsTuple<55> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54);
    }
};
template <>
struct TieAsTuple<56> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55);
    }
};
template <>
struct TieAsTuple<57> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56);
    }
};
template <>
struct TieAsTuple<58> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57);
    }
};
template <>
struct TieAsTuple<59> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58);
    }
};
template <>
struct TieAsTuple<60> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59);
    }
};
template <>
struct TieAsTuple<61> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60);
    }
};
template <>
struct TieAsTuple<62> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61);
    }
};
template <>
struct TieAsTuple<63> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61, r62] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61, r62);
    }
};
template <>
struct TieAsTuple<64> {
    template <class T>
    static constexpr auto Get(T& obj) {
        auto& [r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61, r62, r63] = obj;
        return std::forward_as_tuple(r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, r32, r33, r34, r35, r36, r37, r38, r39, r40, r41, r42, r43, r44, r45, r46, r47, r48, r49, r50, r51, r52, r53, r54, r55, r56, r57, r58, r59, r60, r61, r62, r63);
    }
};
// END GENERATED TIE

template <class T>
inline constexpr T kFieldInstance{};

template <class T>
struct BaseOnlyProbe {
    template <class U>
        requires(std::is_base_of_v<U, T> && !std::is_same_v<U, T>)
    constexpr operator U() const noexcept;
};

template <class T>
constexpr bool HasBaseElement() {
    if constexpr (!std::is_aggregate_v<T> || std::is_union_v<T> ||
                  std::is_array_v<T>) {
        return false;
    } else {
        return requires { T{BaseOnlyProbe<T>{}}; };
    }
}

template <class T>
constexpr bool IsReflectable =
    std::is_aggregate_v<T> && !std::is_union_v<T> && !std::is_array_v<T> &&
    std::is_default_constructible_v<T> && (RawCount<T>() <= 64) &&
    !HasBaseElement<T>();

template <class T, const auto* Ptr>
constexpr std::string_view PtrSignature() noexcept {
#if defined(_MSC_VER)
    return __FUNCSIG__;
#else
    return __PRETTY_FUNCTION__;
#endif
}

constexpr bool IsNameChar(char c) noexcept {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

constexpr std::string_view ParseFieldName(std::string_view sig) noexcept {
    std::size_t begin = 0;
    for (std::size_t i = 0; i < sig.size(); ++i) {
        const char c = sig[i];
        if (c == '.') {
            begin = i + 1;
        } else if (c == ':' && i + 1 < sig.size() && sig[i + 1] == ':') {
            begin = i + 2;
            ++i;
        } else if (c == '-' && i + 1 < sig.size() && sig[i + 1] == '>') {
            begin = i + 2;
            ++i;
        }
    }
    std::size_t end = begin;
    while (end < sig.size() && IsNameChar(sig[end])) {
        ++end;
    }
    return sig.substr(begin, end - begin);
}

}  // namespace detail
}  // namespace reflect

template <class T>
concept Reflectable =
    reflect::detail::IsReflectable<std::remove_cvref_t<T>>;

// ---- SAM-186 (F-17): menu-visible setting + field annotations ----
struct AlwaysPass {
    constexpr bool operator()(auto) const noexcept { return true; }
};

template <typename T, typename Check = AlwaysPass>
struct Setting {
    T value{};
    using Predicate = Check;
};

template <FixedString S>
struct Doc {
    static constexpr std::string_view kText{S.View()};
};

template <FixedString S>
struct Since {
    static constexpr std::string_view kText{S.View()};
};

template <FixedString S>
struct Group {
    static constexpr std::string_view kText{S.View()};
};

struct Hidden {};

namespace reflect {

enum class FieldKind : uint8_t {
    Scalar = 0,
    Aggregate = 1,
    Option = 2,
    Vec = 3,
    InplaceVec = 4,
    EnumMap = 5,
    Setting = 6,
    Annotation = 7
};

// Контракт специализации EnumNames<E>: плотное 0-based отображение —
// kCount значений, kValues[i] — имя значения i. Разреженные и отрицательные
// enum этим механизмом не покрываются: EnumParse принимает только имена из
// таблицы (иначе пусто), EnumIsValid — только [0, kCount), а int-чтение
// кодеков (json/ser) отвергает значения вне underlying type и вне таблицы
// при kCount > 0.
template <class E>
struct EnumNames {
    static constexpr std::size_t kCount = 0;
    static constexpr std::string_view kValues[1] = {};
};

namespace detail {

template <class T>
struct FieldCountOf {
    static_assert(::fn::Reflectable<T>, "fn::reflect: type must be an aggregate "
                                        "struct with public fields only: no base "
                                        "classes, no bitfields, no reference "
                                        "members, default-constructible, no "
                                        "union/array wrapper, at most 64 fields "
                                        "(see docs/fn_runtime.md)");
    static constexpr std::size_t value = RawCount<T>();
};

}  // namespace detail

template <class T>
constexpr std::size_t FieldCount =
    detail::FieldCountOf<std::remove_cvref_t<T>>::value;

template <class T>
    requires (!std::is_const_v<T>)
constexpr auto Tie(T& obj) {
    using Raw = std::remove_cvref_t<T>;
    static_assert(::fn::Reflectable<Raw>, "fn::reflect: type must be an aggregate "
                                          "struct with public fields only: no base "
                                          "classes, no bitfields, no reference "
                                          "members, default-constructible, no "
                                          "union/array wrapper, at most 64 fields "
                                          "(see docs/fn_runtime.md)");
    return detail::TieAsTuple<FieldCount<Raw>>::Get(obj);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class T>
constexpr auto Tie(const T& obj) {
    using Raw = std::remove_cvref_t<T>;
    static_assert(::fn::Reflectable<Raw>, "fn::reflect: type must be an aggregate "
                                          "struct with public fields only: no base "
                                          "classes, no bitfields, no reference "
                                          "members, default-constructible, no "
                                          "union/array wrapper, at most 64 fields "
                                          "(see docs/fn_runtime.md)");
    return detail::TieAsTuple<FieldCount<Raw>>::Get(obj);
}

namespace detail {

template <class T, std::size_t I>
struct NameOf {
    static_assert(::fn::Reflectable<T>, "fn::reflect: type must be an aggregate "
                                        "struct with public fields only: no base "
                                        "classes, no bitfields, no reference "
                                        "members, default-constructible, no "
                                        "union/array wrapper, at most 64 fields "
                                        "(see docs/fn_runtime.md)");
    static_assert(I < FieldCountOf<T>::value, "fn::reflect: field index out of "
                                              "range for this aggregate "
                                              "(see docs/fn_runtime.md)");
    static constexpr std::string_view value =
        ParseFieldName(PtrSignature<T, &std::get<I>(Tie(kFieldInstance<T>))>());
    static_assert(!value.empty(), "fn::reflect: cannot derive a field name from "
                                  "the compiler signature; the type is outside "
                                  "the supported set (see docs/fn_runtime.md)");
};

}  // namespace detail

template <class T, std::size_t I>
constexpr std::string_view FieldName =
    detail::NameOf<std::remove_cvref_t<T>, I>::value;

namespace detail {

template <class T, class F, std::size_t... I>
constexpr void ForEachImpl(T& obj, F&& f, std::index_sequence<I...>) {
    using Raw = std::remove_cvref_t<T>;
    auto tied = Tie(obj);
    ((void)f(FieldName<Raw, I>, std::get<I>(tied)), ...);
}

}  // namespace detail

template <class T, class F>
    requires (!std::is_const_v<T>)
constexpr void ForEachField(T& obj, F&& f) {
    using Raw = std::remove_cvref_t<T>;
    static_assert(::fn::Reflectable<Raw>, "fn::reflect: type must be an aggregate "
                                          "struct with public fields only: no base "
                                          "classes, no bitfields, no reference "
                                          "members, default-constructible, no "
                                          "union/array wrapper, at most 64 fields "
                                          "(see docs/fn_runtime.md)");
    detail::ForEachImpl(obj, static_cast<F&&>(f),
                        std::make_index_sequence<FieldCount<Raw>>{});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class T, class F>
constexpr void ForEachField(const T& obj, F&& f) {
    using Raw = std::remove_cvref_t<T>;
    static_assert(::fn::Reflectable<Raw>, "fn::reflect: type must be an aggregate "
                                          "struct with public fields only: no base "
                                          "classes, no bitfields, no reference "
                                          "members, default-constructible, no "
                                          "union/array wrapper, at most 64 fields "
                                          "(see docs/fn_runtime.md)");
    detail::ForEachImpl(obj, static_cast<F&&>(f),
                        std::make_index_sequence<FieldCount<Raw>>{});
}

namespace detail {

template <class T>
struct IsOptionImpl : std::false_type {};
template <class T>
struct IsOptionImpl<::fn::Option<T>> : std::true_type {};

template <class T>
struct IsVecImpl : std::false_type {};
template <class T, std::size_t N, class P>
struct IsVecImpl<::fn::Vec<T, N, P>> : std::true_type {};

template <class T>
struct IsInplaceVecImpl : std::false_type {};
template <class T, std::size_t N>
struct IsInplaceVecImpl<::fn::InplaceVec<T, N>> : std::true_type {};

template <class T>
struct IsEnumMapImpl : std::false_type {};
template <class E, class T, std::size_t N>
struct IsEnumMapImpl<::fn::EnumMap<E, T, N>> : std::true_type {};

template <class T>
struct IsSettingImpl : std::false_type {};
template <class T, class C>
struct IsSettingImpl<::fn::Setting<T, C>> : std::true_type {};

template <class T>
struct IsAnnotationImpl : std::false_type {};
template <FixedString S>
struct IsAnnotationImpl<::fn::Doc<S>> : std::true_type {};
template <FixedString S>
struct IsAnnotationImpl<::fn::Since<S>> : std::true_type {};
template <FixedString S>
struct IsAnnotationImpl<::fn::Group<S>> : std::true_type {};
template <>
struct IsAnnotationImpl<::fn::Hidden> : std::true_type {};

template <class P>
struct RangeBoundsImpl {
    static constexpr bool kHas = false;
};
template <auto Lo, auto Hi>
struct RangeBoundsImpl<::fn::Range<Lo, Hi>> {
    static constexpr bool kHas = true;
    static constexpr auto kLo = Lo;
    static constexpr auto kHi = Hi;
};

template <class M>
struct EnumKeyOf;
template <class E, class T, std::size_t N>
struct EnumKeyOf<::fn::EnumMap<E, T, N>> {
    using Type = E;
};

template <class F, class V>
constexpr void VisitDeepValue(std::string_view name, V& value, F& f,
                              int depth) {
    f(name, value, depth);
    using Raw = std::remove_cvref_t<V>;
    if constexpr (IsSettingImpl<Raw>::value) {
        VisitDeepValue(name, value.value, f, depth);
    } else if constexpr (IsOptionImpl<Raw>::value) {
        if (value.HasValue()) VisitDeepValue(name, value.Value(), f, depth + 1);
    } else if constexpr (IsVecImpl<Raw>::value ||
                         IsInplaceVecImpl<Raw>::value) {
        for (std::size_t i = 0; i < value.Size(); ++i)
            VisitDeepValue(name, value[i], f, depth + 1);
    } else if constexpr (IsEnumMapImpl<Raw>::value) {
        using Key = typename EnumKeyOf<Raw>::Type;
        for (std::size_t i = 0; i < Raw::size(); ++i)
            VisitDeepValue(name, value[static_cast<Key>(i)], f, depth + 1);
    } else if constexpr (::fn::Reflectable<Raw>) {
        ForEachField(value, [&](std::string_view sub, auto& field) {
            VisitDeepValue(sub, field, f, depth + 1);
        });
    }
}

}  // namespace detail

template <class T>
constexpr bool IsOptionV = detail::IsOptionImpl<std::remove_cvref_t<T>>::value;
template <class T>
constexpr bool IsVecV = detail::IsVecImpl<std::remove_cvref_t<T>>::value;
template <class T>
constexpr bool IsInplaceVecV =
    detail::IsInplaceVecImpl<std::remove_cvref_t<T>>::value;
template <class T>
constexpr bool IsEnumMapV =
    detail::IsEnumMapImpl<std::remove_cvref_t<T>>::value;
template <class T>
constexpr bool IsSettingV =
    detail::IsSettingImpl<std::remove_cvref_t<T>>::value;

// What: тип поля без слоёв Setting (кодек пишет .value напрямую).
// Low-level: рекурсивное снятие Setting<T, C>, ни во что не lowers.
// Cost: compile time only.
// Thread: any.
template <class T>
struct StripSetting {
    using Type = std::remove_cvref_t<T>;
};
template <class T, class C>
struct StripSetting<::fn::Setting<T, C>> {
    using Type = typename StripSetting<T>::Type;
};
// value_type контейнеров может быть const-квалифицированным
// (Option<const Setting<...>> / Vec<const Setting<...>>): без этих веток
// Type оставался Setting-обёрткой и запреты E01/E02 её не видели.
template <class T, class C>
struct StripSetting<const ::fn::Setting<T, C>> {
    using Type = typename StripSetting<T>::Type;
};
template <class T, class C>
struct StripSetting<volatile ::fn::Setting<T, C>> {
    using Type = typename StripSetting<T>::Type;
};
template <class T, class C>
struct StripSetting<const volatile ::fn::Setting<T, C>> {
    using Type = typename StripSetting<T>::Type;
};
template <class T>
using StripSettingT = typename StripSetting<T>::Type;
template <class T>
constexpr bool IsAnnotationV =
    detail::IsAnnotationImpl<std::remove_cvref_t<T>>::value;
template <class P>
constexpr bool HasRangeV = detail::RangeBoundsImpl<P>::kHas;

// What: проверить значение Setting предикатом Check (читающий путь).
// Low-level: вызов Check над .value, ни во что не lowers.
// Cost: предикат (обычно пара сравнений).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: предикат (обычно пара сравнений).
// Source: —
// Since: —
template <class T, class C>
constexpr bool SettingCheck(const Setting<T, C> &s) noexcept {
    return C{}(s.value);
}

// What: нижняя граница Setting (только Range).
// Low-level: константа предиката.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <class S>
    requires HasRangeV<typename S::Predicate>
constexpr auto SettingLo() noexcept {
    return detail::RangeBoundsImpl<typename S::Predicate>::kLo;
}

// What: верхняя граница Setting (только Range).
// Low-level: константа предиката.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <class S>
    requires HasRangeV<typename S::Predicate>
constexpr auto SettingHi() noexcept {
    return detail::RangeBoundsImpl<typename S::Predicate>::kHi;
}

// What: текстовая аннотация поля (Doc/Since/Group), пусто для остальных.
// Low-level: чтение kText, ни во что не lowers.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <FixedString S>
constexpr std::string_view AnnotationText(const Doc<S> &) noexcept {
    return Doc<S>::kText;
}

// What: текстовая аннотация поля Since (см. AnnotationText для Doc).
// Low-level: чтение kText, ни во что не lowers.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <FixedString S>
constexpr std::string_view AnnotationText(const Since<S> &) noexcept {
    return Since<S>::kText;
}

// What: текстовая аннотация поля Group (см. AnnotationText для Doc).
// Low-level: чтение kText, ни во что не lowers.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <FixedString S>
constexpr std::string_view AnnotationText(const Group<S> &) noexcept {
    return Group<S>::kText;
}

// What: аннотация Hidden — текста нет (см. AnnotationText для Doc).
// Low-level: пустой view, ни во что не lowers.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
constexpr std::string_view AnnotationText(const Hidden &) noexcept {
    return {};
}

// What: поле без текстовой аннотации — пусто (см. AnnotationText для Doc).
// Low-level: пустой view, ни во что не lowers.
// Cost: compile time.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time.
// Source: —
// Since: —
template <class A>
constexpr std::string_view AnnotationText(const A &) noexcept {
    return {};
}

// What: kind of a field type for format dispatch (json/kv/ser).
// Low-level: compile-time trait fold, ни во что не lowers.
// Cost: compile time only.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only.
// Source: —
// Since: —
template <class T>
constexpr FieldKind FieldKindOf() noexcept {
    using Raw = std::remove_cvref_t<T>;
    if constexpr (IsAnnotationV<Raw>) return FieldKind::Annotation;
    else if constexpr (IsSettingV<Raw>) return FieldKind::Setting;
    else if constexpr (IsOptionV<Raw>) return FieldKind::Option;
    else if constexpr (IsVecV<Raw>) return FieldKind::Vec;
    else if constexpr (IsInplaceVecV<Raw>) return FieldKind::InplaceVec;
    else if constexpr (IsEnumMapV<Raw>) return FieldKind::EnumMap;
    else if constexpr (::fn::Reflectable<Raw>) return FieldKind::Aggregate;
    else return FieldKind::Scalar;
}

// What: visit every field, recursing into Setting/Option/containers/aggs.
// Low-level: ForEachField + index loops, ни во что не lowers.
// Cost: O(fields x depth); без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(fields x depth); без аллокаций.
// Source: —
// Since: —
template <class T, class F>
constexpr void ForEachDeep(T& obj, F&& f, int depth = 0) {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>);
    ForEachField(obj, [&](std::string_view name, auto& field) {
        detail::VisitDeepValue(name, field, f, depth);
    });
}

// What: const deep visit (read-only traversal of nested fields).
// Low-level: ForEachField + index loops, ни во что не lowers.
// Cost: O(fields x depth); без аллокаций.
// Thread: any while the object is not mutated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(fields x depth); без аллокаций.
// Source: —
// Since: —
template <class T, class F>
constexpr void ForEachDeep(const T& obj, F&& f, int depth = 0) {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>);
    ForEachField(obj, [&](std::string_view name, const auto& field) {
        detail::VisitDeepValue(name, field, f, depth);
    });
}

// What: enum name by value (empty when out of range or unmapped).
// Low-level: bounds check + table lookup, ни во что не lowers.
// Cost: O(1).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1).
// Source: —
// Since: —
template <class E>
constexpr std::string_view EnumToString(E e) noexcept {
    using U = std::underlying_type_t<E>;
    const auto i = static_cast<std::size_t>(static_cast<U>(e));
    if (i >= EnumNames<E>::kCount) return {};
    return EnumNames<E>::kValues[i];
}

// What: whether the enum value is inside the mapped range.
// Low-level: integer compare, ни во что не lowers.
// Cost: O(1).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1).
// Source: —
// Since: —
template <class E>
constexpr bool EnumIsValid(E e) noexcept {
    return static_cast<std::size_t>(static_cast<std::underlying_type_t<E>>(e)) <
           EnumNames<E>::kCount;
}

// What: parse an enum name back to value (empty Option when unknown).
// Low-level: linear scan over kValues, ни во что не lowers.
// Cost: O(count x len); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(count x len); без аллокаций.
// Source: —
// Since: —
template <class E>
constexpr ::fn::Option<E> EnumParse(std::string_view s) noexcept {
    for (std::size_t i = 0; i < EnumNames<E>::kCount; ++i) {
        if (EnumNames<E>::kValues[i] == s)
            return ::fn::Option<E>{
                static_cast<E>(static_cast<std::underlying_type_t<E>>(i))};
    }
    return {};
}

}  // namespace reflect
}  // namespace fn
