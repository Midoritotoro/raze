#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MASK_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/math/CountLeadingZeros.h>
#include <src/raze/math/CountTrailingZeros.h>
#include <src/raze/math/PopulationCount.h>
#include <src/raze/math/IntegralTypesConversions.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <sizetype N>
consteval u64 cpu_n_bit_mask() noexcept {
    if constexpr (N >= 64) return ~u64(0);
    else return (u64(1) << N) - 1ull;
}

template <arch::ISA ISA, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(cpu_tag) noexcept {
    M m{};
    std::memset(&m, 0, sizeof(M));
    return m;
}

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(cpu_tag, bool v) noexcept {
    return cpu_pack_mask<M, T, N>(v ? cpu_n_bit_mask<N>() : 0ull);
}

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(cpu_tag, const bool* mem, Policy = Policy{}) noexcept {
    u64 bits = 0;
    for (u32 i = 0; i < N; ++i)
        if (mem[i])
            bits |= (u64(1) << i);
    return cpu_pack_mask<M, T, N>(bits);
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(cpu_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    for (u32 i = 0; i < N; ++i)
        mem[i] = ((bits >> i) & 1ull) != 0;
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline auto to_mask_(cpu_tag, M x) noexcept {
    using CleanM = std::remove_cvref_t<M>;
    if constexpr (std::is_integral_v<CleanM>) {
        return x;
    }
    else {
        constexpr sizetype N = sizeof(CleanM) / sizeof(T);
        using MaskType = mmask_for_elements_t<N>;
        return static_cast<MaskType>(cpu_unpack_mask<T, N>(x));
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline auto to_bitmask_(cpu_tag, V x) noexcept {
    return to_mask_<ISA, T>(cpu_tag{}, x);
}

template <arch::ISA ISA, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline auto to_bitmask_(cpu_tag, M x) noexcept {
    return x;
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline auto to_vector_(cpu_tag, M mask) noexcept {
    if constexpr (intrin_type<M>) {
        return as<V>(mask);
    }
    else {
        constexpr sizetype N = sizeof(V) / sizeof(T);
        return cpu_pack_mask<V, T, N>(static_cast<u64>(mask));
    }
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_and_(cpu_tag, M x, M y) noexcept {
    constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
    return cpu_pack_mask<M, T, N>(cpu_unpack_mask<T, N>(x) & cpu_unpack_mask<T, N>(y));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(cpu_tag, M x, M y, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, mask_and_<ISA, T>(cpu_tag{}, x, y), static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(cpu_tag, M x, M y, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_and_<ISA, T>(cpu_tag{}, x, y), src, static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_or_(cpu_tag, M x, M y) noexcept {
    constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
    return cpu_pack_mask<M, T, N>(cpu_unpack_mask<T, N>(x) | cpu_unpack_mask<T, N>(y));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_or_(cpu_tag, M x, M y, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, mask_or_<ISA, T>(cpu_tag{}, x, y), static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_or_(cpu_tag, M x, M y, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_or_<ISA, T>(cpu_tag{}, x, y), src, static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_xor_(cpu_tag, M x, M y) noexcept {
    constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
    return cpu_pack_mask<M, T, N>(cpu_unpack_mask<T, N>(x) ^ cpu_unpack_mask<T, N>(y));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_xor_(cpu_tag, M x, M y, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, mask_xor_<ISA, T>(cpu_tag{}, x, y), static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_xor_(cpu_tag, M x, M y, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_xor_<ISA, T>(cpu_tag{}, x, y), src, static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_andnot_(cpu_tag, M x, M y) noexcept {
    constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
    return cpu_pack_mask<M, T, N>((~cpu_unpack_mask<T, N>(x)) & cpu_unpack_mask<T, N>(y));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(cpu_tag, M x, M y, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, mask_andnot_<ISA, T>(cpu_tag{}, x, y), static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(cpu_tag, M x, M y, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_andnot_<ISA, T>(cpu_tag{}, x, y), src, static_cast<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_not_(cpu_tag, M x) noexcept {
    return cpu_pack_mask<M, T, N>((~cpu_unpack_mask<T, N>(x)) & cpu_n_bit_mask<N>());
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(cpu_tag, M x, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, mask_not_<ISA, N, T>(cpu_tag{}, x), static_cast<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(cpu_tag, M x, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_not_<ISA, N, T>(cpu_tag{}, x), src, static_cast<M>(mask));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_bitselect_(cpu_tag, M x, M src, M mask) noexcept {
    constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
    const u64 bx = cpu_unpack_mask<T, N>(x);
    const u64 bsrc = cpu_unpack_mask<T, N>(src);
    const u64 bm = cpu_unpack_mask<T, N>(mask);
    return cpu_pack_mask<M, T, N>((bx & bm) | (bsrc & (~bm)));
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_bitselectz_(cpu_tag, M x, M mask) noexcept {
    return mask_and_<ISA, T>(cpu_tag{}, x, mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(cpu_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    return ternarylogic_emulated_(x, y, z, op,
        [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(cpu_tag{}, a); },
        [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(cpu_tag{}); });
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(cpu_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_bitselectz_<ISA, T>(cpu_tag{}, mask_ternarylogic_<ISA, N, T>(cpu_tag{}, x, y, z, op), static_cast<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(cpu_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(cpu_tag{}, mask_ternarylogic_<ISA, N, T>(cpu_tag{}, x, y, z, op), src, static_cast<M>(mask));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_lshift_(cpu_tag, M x, i32 shift) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return (shift == 0) ? x : false;
    }
    else {
        if (shift >= static_cast<i32>(N))
            return mask_zero_<ISA, M>(cpu_tag{});
        const u64 bits = (cpu_unpack_mask<T, N>(x) << shift) & cpu_n_bit_mask<N>();
        return cpu_pack_mask<M, T, N>(bits);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M mask_rshift_(cpu_tag, M x, i32 shift) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return (shift == 0) ? x : false;
    }
    else {
        if (shift >= static_cast<i32>(N))
            return mask_zero_<ISA, M>(cpu_tag{});
        const u64 bits = (cpu_unpack_mask<T, N>(x) & cpu_n_bit_mask<N>()) >> shift;
        return cpu_pack_mask<M, T, N>(bits);
    }
}

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x;
    else return (cpu_unpack_mask<T, N>(x) & cpu_n_bit_mask<N>()) == cpu_n_bit_mask<N>();
}

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return !mask || x;
    else {
        const u64 bx = cpu_unpack_mask<T, N>(x) & cpu_n_bit_mask<N>();
        const u64 bm = cpu_unpack_mask<T, N>(mask) & cpu_n_bit_mask<N>();
        return (bx & bm) == bm;
    }
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x;
    else {
        constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
        return cpu_unpack_mask<T, N>(x) != 0;
    }
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return mask && x;
    else {
        constexpr sizetype N = intrin_type<M> ? (sizeof(M) / sizeof(T)) : 64;
        return (cpu_unpack_mask<T, N>(x) & cpu_unpack_mask<T, N>(mask)) != 0;
    }
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline bool none_of_(cpu_tag, M x) noexcept {
    return !any_of_<ISA, T>(cpu_tag{}, x);
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline bool none_of_(cpu_tag, M x, ControlMask mask) noexcept {
    return !any_of_<ISA, T>(cpu_tag{}, x, mask);
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline i32 count_set_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x ? 1 : 0;
    else return math::popcnt_n_bits<ISA, N>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 count_set_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return (mask && x) ? 1 : 0;
    else return math::popcnt_n_bits<ISA, N>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x) & cpu_unpack_mask<T, N>(mask)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(cpu_tag, M mask, i32 n, i32 k) noexcept {
    if (k <= n) return true;
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return mask != 0;
    else {
        const u64 bits = cpu_unpack_mask<T, N>(mask);
        const auto len = static_cast<u32>(k - n);
        const u64 window = (len >= 64) ? ~u64(0) : ((u64(1) << len) - 1ull);
        return ((bits >> static_cast<u32>(n)) & window) == window;
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x ? 0 : 1;
    else return math::ctz_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return (mask && x) ? 0 : 1;
    else return math::ctz_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x) & cpu_unpack_mask<T, N>(mask)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(cpu_tag, M x, u32 shift) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return shift == 0 ? (x ? 0 : 1) : 1;
    else {
        const u64 mask = cpu_unpack_mask<T, N>(x);
        const u64 mask_after = (shift == 0) ? mask : (shift >= 64 ? 0ull : (mask & (~u64(0) << shift)));
        return math::ctz_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(mask_after));
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_not_set_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x ? 1 : 0;
    else return math::ctz_not_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_not_set_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return (!mask || x) ? 1 : 0;
    else {
        const u64 bits = cpu_unpack_mask<T, N>(x) | (~cpu_unpack_mask<T, N>(mask));
        return math::ctz_not_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(bits));
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_set_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x ? 0 : -1;
    else return math::clz_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_set_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return (mask && x) ? 0 : -1;
    else return math::clz_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x) & cpu_unpack_mask<T, N>(mask)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_not_set_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x ? -1 : 0;
    else return math::clz_not_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(cpu_unpack_mask<T, N>(x)));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M, raw_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_not_set_(cpu_tag, M x, ControlMask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return (!mask || x) ? -1 : 0;
    else {
        const u64 bits = cpu_unpack_mask<T, N>(x) | (~cpu_unpack_mask<T, N>(mask));
        return math::clz_not_n_bits<ISA, N, Unsafe>(static_cast<mmask_for_elements_t<N>>(bits));
    }
}

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline M clear_first_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return false;
    }
    else {
        const u64 bits = cpu_unpack_mask<T, N>(x);
        return cpu_pack_mask<M, T, N>(bits & (bits - 1ull));
    }
}

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, raw_mask_type M>
raze_nodiscard raze_always_inline M clear_last_(cpu_tag, M x) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return false;
    }
    else {
        const u64 bits = cpu_unpack_mask<T, N>(x) & cpu_n_bit_mask<N>();
        if constexpr (!Unsafe) {
            if (bits == 0)
                return mask_zero_<ISA, M>(cpu_tag{});
        }
        const auto pos = static_cast<u32>(find_last_set_<ISA, N, T, Unsafe>(cpu_tag{}, static_cast<mmask_for_elements_t<N>>(bits)));
        return cpu_pack_mask<M, T, N>(bits & (~(u64(1) << pos)));
    }
}

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(cpu_tag, u64 elements) noexcept {
    const u32 clamped = (elements > N) ? N : static_cast<u32>(elements);
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return clamped != 0;
    }
    else {
        const u64 bits = (clamped == 0) ? 0ull : ((clamped >= 64) ? ~u64(0) : ((u64(1) << clamped) - 1ull));
        return cpu_pack_mask<M, T, N>(bits);
    }
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M slide_left_(cpu_tag, M x, i32 shift) noexcept {
    constexpr i32 size = static_cast<i32>(sizeof(V) / sizeof(T));
    return mask_rshift_<ISA, static_cast<u32>(size), T>(cpu_tag{}, x, shift);
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_left_(cpu_tag, M x, std::integral_constant<i32, Shift>) noexcept {
    return slide_left_<ISA, V, T>(cpu_tag{}, x, Shift);
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline M slide_right_(cpu_tag, M x, i32 shift) noexcept {
    constexpr i32 size = static_cast<i32>(sizeof(V) / sizeof(T));
    return mask_lshift_<ISA, static_cast<u32>(size), T>(cpu_tag{}, x, shift);
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_right_(cpu_tag, M x, std::integral_constant<i32, Shift>) noexcept {
    return slide_right_<ISA, V, T>(cpu_tag{}, x, Shift);
}

__RAZE_VX_NAMESPACE_END
#endif
