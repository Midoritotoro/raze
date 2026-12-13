#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_ROTATELEFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_ROTATELEFT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_left_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
{
    if constexpr (!RAZE_SVE_FIXED_VLEN) return rotate_left_(armneon_tag{}, x, p);

    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr sizetype shift = get_rotate_left_shift(p) % V::size();

    if constexpr (shift == 0) return x;
    else {
        constexpr u64 bytes = static_cast<u64>(shift * sizeof(T));
        auto r = x;
        auto& s = ustorage(meta::get<0>(r));

        const svuint8_t u = sve_u8(s);
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svext_u8(u, u, bytes));
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_left_(armsve_tag, const V& x, i32 shift) 
    requires (sve_native_simd<V>)
{
    using T = typename V::value_type;
    constexpr u32 N = static_cast<u32>(V::size());
    const u32 sh = static_cast<u32>(shift) % N;

    if (sh == 0) return x;
    const svbool_t pg = sve_ptrue<T>();
    V r = x;

    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if constexpr (sizeof(T) == 1) s = sve_ret<Intrin>(svtbl_u8(sve_u8(s), svand_n_u8_x(pg, svadd_n_u8_x(pg,
        svindex_u8(0, 1), static_cast<u8>(sh)), static_cast<u8>(N - 1u))));
    else if constexpr (sizeof(T) == 2) s = sve_ret<Intrin>(svtbl_u16(sve_u16(s), svand_n_u16_x(pg, 
        svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(sh)), static_cast<u16>(N - 1u))));
    else if constexpr (sizeof(T) == 4) s = sve_ret<Intrin>(svtbl_u32(sve_u32(s), svand_n_u32_x(pg,
        svadd_n_u32_x(pg, svindex_u32(0, 1), sh), N - 1u)));
    else s = sve_ret<Intrin>(svtbl_u64(sve_u64(s), svand_n_u64_x(pg, svadd_n_u64_x(pg, svindex_u64(0, 1),
        static_cast<u64>(sh)), static_cast<u64>(N - 1u))));
    
    return r;
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V rotate_left_(armsve_tag, V x, i32 shift) noexcept {
    const u64 n = sve_vl_for<V, T>();
    const u64 sh = (shift >= 0) ? (static_cast<u64>(shift) % n) : ((n - (static_cast<u64>(-shift) % n)) % n);
    if (sh == 0) return x;

    const u64 rem = n - sh;
    const svbool_t pg = sve_ptrue_for<V, T>();
    const svbool_t lo = sve_whilelt_for<V, T>(0ull, rem);

    if constexpr (sizeof(T) == 1) {
        const auto idx = svsel_u8(lo, svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(sh)),
            svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(rem)));
        return sve_reinterpret<T>(svtbl_u8(sve_reinterpret<u8>(x), idx));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = svsel_u16(lo, svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(sh)),
            svsub_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(rem)));
        return sve_reinterpret<T>(svtbl_u16(sve_reinterpret<u16>(x), idx));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto idx = svsel_u32(lo, svadd_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(sh)),
            svsub_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(rem)));
        return sve_reinterpret<T>(svtbl_u32(sve_reinterpret<u32>(x), idx));
    }
    else {
        const auto idx = svsel_u64(lo, svadd_n_u64_x(pg, svindex_u64(0, 1), sh),
            svsub_n_u64_x(pg, svindex_u64(0, 1), rem));
        return sve_reinterpret<T>(svtbl_u64(sve_reinterpret<u64>(x), idx));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype Shift>
raze_nodiscard raze_always_inline V rotate_left_(armsve_tag, V x, std::integral_constant<sizetype, Shift>) noexcept {
    if constexpr (Shift == 0) return x;
    else {
        const u64 n = sve_vl_for<V, T>();
        return rotate_left_<ISA, T>(armsve_tag{}, x, static_cast<i32>(Shift % n));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
