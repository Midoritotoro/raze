#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/RotateRight.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>
#include <src/raze/vx/hw/arm/sve/shuffle/RotateLeft.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
{
    if constexpr (!RAZE_SVE_FIXED_VLEN) return rotate_right_(armneon_tag{}, x, p);

    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype shift = get_rotate_right_shift(p) % V::size();
    
    if constexpr (shift == 0) return x;
    else {
        constexpr u64 bytes = static_cast<u64>(sizeof(V) - shift * sizeof(T));
        auto r = x;
        auto& s = ustorage(meta::get<0>(r));
        
        const svuint8_t u = sve_u8(s);
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svext_u8(u, u, bytes));
        
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_right_(armsve_tag, const V& x, i32 shift) noexcept
    requires (sve_native_simd<V>)
{
    constexpr u32 N = static_cast<u32>(V::size());
    const u32 sh = static_cast<u32>(shift) % N;
    return rotate_left_(armsve_tag{}, x, static_cast<i32>((N - sh) & (N - 1u)));
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V rotate_right_(armsve_tag, V x, i32 shift) noexcept {
    const std::size_t vl = static_cast<std::size_t>(sve_vl_for<V, T>());
    if (vl <= 1) return x;
    const std::size_t sh = (shift >= 0)
        ? (static_cast<std::size_t>(shift) % vl)
        : ((vl - (static_cast<std::size_t>(-static_cast<std::int64_t>(shift)) % vl)) % vl);
    if (sh == 0) return x;
    return rotate_left_<ISA, T>(armsve_tag{}, x, static_cast<i32>(vl - sh));
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype Elements>
raze_nodiscard raze_always_inline V rotate_right_(armsve_tag, V x, std::integral_constant<sizetype, Elements>) noexcept {
    return rotate_right_<ISA, T>(armsve_tag{}, x, static_cast<i32>(Elements));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
