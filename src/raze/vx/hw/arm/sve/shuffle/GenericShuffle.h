#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_GENERICSHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_GENERICSHUFFLE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/GenericShuffle.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Reverse.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Splat.h>
#include <src/raze/vx/hw/arm/sve/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/arm/sve/shuffle/RotateRight.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SlideRight.h>
#include <array>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
consteval bool sve_is_swap_adjacent_pairs(Pattern p) noexcept {
    constexpr sizetype n = Pattern::size();
    if constexpr ((n & 1) != 0 || n == 0) return false;
    for (sizetype i = 0; i < n; ++i)
        if (p[i] != (i ^ 1))
            return false;
    return true;
}

template <class Pattern>
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    if constexpr (is_identity(p))          return x;
    else if constexpr (is_reverse(p))      return reverse_(armsve_tag{}, x, p);
    else if constexpr (is_splat(p))        return splat_(armsve_tag{}, x, p);
    else if constexpr (is_rotate_left(p))  return rotate_left_(armsve_tag{}, x, p);
    else if constexpr (is_rotate_right(p)) return rotate_right_(armsve_tag{}, x, p);
    else if constexpr (is_slide_left(p))   return slide_left_(armsve_tag{}, x, p);
    else if constexpr (is_slide_right(p))  return slide_right_(armsve_tag{}, x, p);
    else if constexpr (sve_is_swap_adjacent_pairs(p) && sizeof(T) <= 4) {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        if constexpr (sizeof(T) == 1)      s = sve_ret<Intrin>(svrevb_u16_x(svptrue_b16(), sve_u16(s)));
        else if constexpr (sizeof(T) == 2) s = sve_ret<Intrin>(svrevh_u32_x(svptrue_b32(), sve_u32(s)));
        else                               s = sve_ret<Intrin>(svrevw_u64_x(svptrue_b64(), sve_u64(s)));
        return r;
    }
    else {
        using IdxType = std::conditional_t<sizeof(T) == 1, u16, typename IntegerForSizeof<T>::Unsigned>;
        alignas(64) static constexpr auto tbl = sve_make_shuffle_indices_<Pattern, IdxType>();

        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        constexpr sizetype N = V::size();

        if constexpr (sizeof(T) == 1) {
            const svbool_t pg16 = svptrue_b16();
            const svuint8_t src = sve_u8(s);
            const svuint16_t lo_i = svld1_u16(pg16, tbl.data());
            const svuint16_t hi_i = svld1_u16(pg16, tbl.data() + N / 2);
            const svuint8_t idx8 = svuzp1_u8(svreinterpret_u8_u16(lo_i), svreinterpret_u8_u16(hi_i));
            const svuint8_t raw_res = svtbl_u8(src, idx8);
            if constexpr (N == 256) {
                alignas(64) static constexpr auto oob_tbl = []() consteval {
                    std::array<u8, 32> bits{};
                    for (sizetype i = 0; i < 256; ++i)
                        if (Pattern::idxs[i] < 256)
                            bits[i >> 3] |= static_cast<u8>(1u << (i & 7));
                    return bits;
                }();
                const svuint8_t lane_idx = svindex_u8(0, 1);
                const svuint8_t byte_i = svlsr_n_u8_x(svptrue_b8(), lane_idx, 3);
                const svuint8_t bit_i  = svand_n_u8_x(svptrue_b8(), lane_idx, 7u);
                const svuint8_t mb = svtbl_u8(svld1_u8(svptrue_b8(), oob_tbl.data()), byte_i);
                const svbool_t ok = svcmpne_n_u8(svptrue_b8(), svand_u8_x(svptrue_b8(), mb, svlsl_u8_x(svptrue_b8(), svdup_n_u8(1u), bit_i)), 0u);
                s = sve_ret<Intrin>(svand_u8_z(ok, raw_res, raw_res));
            }
            else {
                s = sve_ret<Intrin>(raw_res);
            }
        }
        else if constexpr (sizeof(T) == 2) {
            const svuint16_t idx16 = svreinterpret_u16_u8(svld1_u8(svptrue_b8(), reinterpret_cast<const uint8_t*>(tbl.data())));
            s = sve_ret<Intrin>(svtbl_u16(sve_u16(s), idx16));
        }
        else if constexpr (sizeof(T) == 4) {
            const svuint32_t idx32 = svreinterpret_u32_u8(svld1_u8(svptrue_b8(), reinterpret_cast<const uint8_t*>(tbl.data())));
            s = sve_ret<Intrin>(svtbl_u32(sve_u32(s), idx32));
        }
        else {
            const svuint64_t idx64 = svreinterpret_u64_u8(svld1_u8(svptrue_b8(), reinterpret_cast<const uint8_t*>(tbl.data())));
            s = sve_ret<Intrin>(svtbl_u64(sve_u64(s), idx64));
        }
        return r;
    }
}

template <simd_type V, index_simd_type Index>
    requires (sve_native_simd<V> && index_type_for<Index, V>)
raze_nodiscard raze_always_inline V generic_shuffle_(armsve_tag, const V& x, const Index& idx) noexcept {
    using T = typename V::value_type;
    const auto sx = ustorage(meta::get<0>(x));
    const auto sidx = ustorage(meta::get<0>(idx));
    V r = x;
    auto& dst = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(dst)>;

    if constexpr (sizeof(T) == 1)      dst = sve_ret<Intrin>(svtbl_u8(sve_u8(sx), sve_u8(sidx)));
    else if constexpr (sizeof(T) == 2) dst = sve_ret<Intrin>(svtbl_u16(sve_u16(sx), sve_u16(sidx)));
    else if constexpr (sizeof(T) == 4) dst = sve_ret<Intrin>(svtbl_u32(sve_u32(sx), sve_u32(sidx)));
    else                               dst = sve_ret<Intrin>(svtbl_u64(sve_u64(sx), sve_u64(sidx)));
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif
