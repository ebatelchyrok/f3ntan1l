#pragma once


#include <array>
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
    // members (e.g. SAM-192 Script/UnitScripts via movable CancelSource);
    // copyable members still convert through the same function.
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

namespace reflect {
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

// True when T{} is a constant expression (constant init + destruction:
// exactly what `kFieldInstance<T>` needs; MSVC C2131 otherwise, e.g. SAM-192
// Plugin owning dota::Script). Others take the index-name fallback below.
template <class T>
concept ConstexprMaterializable = requires {
    typename std::bool_constant<(T{}, true)>;
};

constexpr std::size_t IndexDigits(std::size_t v) noexcept {
    std::size_t n = 1;
    while (v >= 10) {
        v /= 10;
        ++n;
    }
    return n;
}

// Fallback name ("#0", ...) for non-constexpr aggregates; unique per field.
// TickFields/StopFields ignore names, real names are unaffected.
template <std::size_t I>
struct IndexFieldName {
    static constexpr std::array<char, 24> kText = [] {
        std::array<char, 24> b{};
        b[0] = '#';
        std::size_t v = I;
        const std::size_t n = IndexDigits(I);
        for (std::size_t k = n; k > 0; --k) {
            b[k] = static_cast<char>('0' + (v % 10));
            v /= 10;
        }
        return b;
    }();
    static constexpr std::string_view value{kText.data(), 1 + IndexDigits(I)};
};

template <class T, std::size_t I>
constexpr std::string_view RealFieldName(std::true_type) {
    return ParseFieldName(
        PtrSignature<T, &std::get<I>(Tie(kFieldInstance<T>))>());
}

template <class T, std::size_t I>
constexpr std::string_view RealFieldName(std::false_type) {
    return IndexFieldName<I>::value;
}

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
        RealFieldName<T, I>(std::bool_constant<ConstexprMaterializable<T>>{});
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

}  // namespace reflect
}  // namespace fn
