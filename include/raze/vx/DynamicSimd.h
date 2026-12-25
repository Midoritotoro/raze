#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#include <raze/vx/Simd.h>
#include <raze/vx/Mask.h>
#include <src/raze/vx/VlaTypes.h>
#include <iosfwd>

__RAZE_VX_NAMESPACE_BEGIN

template <class T, arch::ISA ISA = target_isa()>
using dabi = runtime_abi<ISA, (default_width<ISA> / 8) / sizeof(T)>;

/**
 * @ingroup raze_vx
 * @razeheader{raze/vx/DynamicSimd.h}
 * @brief Native-width runtime SIMD vector alias for the active ISA.
 *
 * Resolves to `simd<T, dabi<T, ISA>>` on fixed-width targets and to the native
 * sizeless vector type (`svfloat32_t`, `vint32m1_t`, etc.) on true ARM SVE /
 * RISC-V RVV VLA targets. Supports direct `std::basic_ostream` output (`operator<<`)
 * formatted as `[v0, v1, ...]` on both fixed-width and VLA backends.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::capped_dsimd<int, 16>;
 *     using M = raze::vx::capped_dmask<int, 16>;
 *     const V v = raze::vx::broadcast<V>(5);
 *     const M m = (v > 0);
 *     std::cout << std::boolalpha << v << ' ' << m << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * [5, 5, 5, 5] [true, true, true, true]
 * ```
 * @see raze::vx::dmask, raze::vx::capped_dsimd, raze::vx::size
 */
template <class T, arch::ISA ISA = target_isa()>
using dsimd = std::conditional_t<
    is_vla_isa_v<ISA>() && !std::is_void_v<vla_raw_simd_t<T>>,
    vla_raw_simd_t<T>,
    simd<T, dabi<T, ISA>>>;

/**
 * @ingroup raze_vx
 * @razeheader{raze/vx/DynamicSimd.h}
 * @brief Paired runtime SIMD mask alias for `dsimd<T, ISA>`.
 *
 * Resolves to `simd_mask<T, dabi<T, ISA>>` on fixed-width targets and to the native
 * sizeless predicate/mask type (`svbool_t`, `vbool*_t`) on true ARM SVE / RISC-V RVV
 * VLA targets. Supports direct `std::basic_ostream` output (`operator<<`) formatted
 * as `[m0, m1, ...]` respecting `std::boolalpha`.
 *
 * On ARM SVE, `svbool_t` is element-width-agnostic, so `std::cout << dmask<T>` prints
 * byte-predicate lanes, whereas `vla_pred<T>` prints lanes at `T` element granularity.
 * @see raze::vx::dsimd, raze::vx::capped_dmask
 */
template <class T, arch::ISA ISA = target_isa()>
using dmask = std::conditional_t<
    is_vla_isa_v<ISA>() && !std::is_void_v<vla_raw_mask_t<T>>,
    vla_raw_mask_t<T>,
    simd_mask<T, dabi<T, ISA>>>;

template <class T, arch::ISA ISA = target_isa()>
using dsimd_mask = dmask<T, ISA>;

/**
 * @ingroup raze_vx
 * @razeheader{raze/vx/DynamicSimd.h}
 * @brief Fixed-width `simd` alias capped at `MaxBytes` bytes for `ISA`.
 * @see raze::vx::dsimd, raze::vx::capped_dmask
 */
template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dsimd = simd<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

/**
 * @ingroup raze_vx
 * @razeheader{raze/vx/DynamicSimd.h}
 * @brief Fixed-width `simd_mask` alias paired with `capped_dsimd<T, MaxBytes, ISA>`.
 * @see raze::vx::dmask, raze::vx::capped_dsimd
 */
template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dmask = simd_mask<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

template <class T>
struct __vla_elem_type {
    using type = vla_value_type_t<T>;
};

template <class T> requires requires { typename T::value_type; }
struct __vla_elem_type<T> {
    using type = typename T::value_type;
};

template <class VTag>
raze_nodiscard raze_always_inline constexpr sizetype size() noexcept {
    using Clean = std::remove_cvref_t<VTag>;
    if constexpr (simd_type<Clean> || simd_mask_type<Clean>) {
        return Clean::size();
    }
    else if constexpr (vla_tag_type<Clean> || vla_simd_type<Clean> || vla_mask_type<Clean> || vla_pred_type<Clean>) {
        using Elem = typename __vla_elem_type<Clean>::type;
        static_assert(!std::is_void_v<Elem>, "vx::size<Tag>() requires an element-typed VLA type");
#if __RAZE_SVE_VLA_ACTIVE
        return static_cast<sizetype>(svcntb() / sizeof(Elem));
#elif __RAZE_RVV_VLA_ACTIVE
        if constexpr (vla_mask_type<Clean>) {
            if constexpr (std::is_same_v<Clean, vbool1_t>)       return static_cast<sizetype>(__riscv_vsetvlmax_e8m8());
            else if constexpr (std::is_same_v<Clean, vbool2_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m4());
            else if constexpr (std::is_same_v<Clean, vbool4_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m2());
            else if constexpr (std::is_same_v<Clean, vbool8_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m1());
            else if constexpr (std::is_same_v<Clean, vbool16_t>) return static_cast<sizetype>(__riscv_vsetvlmax_e16m1());
            else if constexpr (std::is_same_v<Clean, vbool32_t>) return static_cast<sizetype>(__riscv_vsetvlmax_e32m1());
            else                                                 return static_cast<sizetype>(__riscv_vsetvlmax_e64m1());
        }
        else {
            return static_cast<sizetype>(vla_ptrue_cnt<Elem, vla_lmul_v<Clean>>());
        }
#else
        return 0;
#endif
    }
    else {
        return 0;
    }
}

template <class V>
raze_nodiscard raze_always_inline constexpr sizetype size(const V& v) noexcept {
    using Clean = std::remove_cvref_t<V>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (vla_pred_type<Clean>) {
        using Elem = typename Clean::value_type;
        if constexpr (sizeof(Elem) == 1)      return static_cast<sizetype>(svcntp_b8(svptrue_b8(), v.raw));
        else if constexpr (sizeof(Elem) == 2) return static_cast<sizetype>(svcntp_b16(svptrue_b16(), v.raw));
        else if constexpr (sizeof(Elem) == 4) return static_cast<sizetype>(svcntp_b32(svptrue_b32(), v.raw));
        else                                  return static_cast<sizetype>(svcntp_b64(svptrue_b64(), v.raw));
    }
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<Clean>) {
        return v.vl;
    }
#endif
    (void)v;
    return __RAZE_VX_NS::size<Clean>();
}

template <class VTag>
raze_always_inline constexpr sizetype resize(sizetype remaining) noexcept {
    using Clean = std::remove_cvref_t<VTag>;
#if __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_tag_type<Clean> || vla_simd_type<Clean> || vla_mask_type<Clean> || vla_pred_type<Clean>) {
        using Elem = typename __vla_elem_type<Clean>::type;
        static_assert(!std::is_void_v<Elem>, "vx::resize<Tag>() requires an element-typed VLA type");
#  if defined(raze_cpp_gnu) && !defined(raze_cpp_clang) && (__GNUC__ <= 14)
        const sizetype vlmax = __RAZE_VX_NS::size<Clean>();
        return remaining < vlmax ? remaining : vlmax;
#  else
        constexpr sizetype Lmul = vla_lmul_v<Clean>;
#define RAZE_DS_VSETVL_CASE(L) \
        if constexpr (Lmul == L) { \
            if constexpr (sizeof(Elem) == 1)      return static_cast<sizetype>(__riscv_vsetvl_e8m##L(remaining)); \
            else if constexpr (sizeof(Elem) == 2) return static_cast<sizetype>(__riscv_vsetvl_e16m##L(remaining)); \
            else if constexpr (sizeof(Elem) == 4) return static_cast<sizetype>(__riscv_vsetvl_e32m##L(remaining)); \
            else                                  return static_cast<sizetype>(__riscv_vsetvl_e64m##L(remaining)); \
        }
        RAZE_DS_VSETVL_CASE(1)
        else RAZE_DS_VSETVL_CASE(2)
        else RAZE_DS_VSETVL_CASE(4)
        else RAZE_DS_VSETVL_CASE(8)
#undef RAZE_DS_VSETVL_CASE
#  endif
    }
    else {
        (void)remaining;
        return __RAZE_VX_NS::size<Clean>();
    }
#else
    (void)remaining;
    return __RAZE_VX_NS::size<Clean>();
#endif
}

template <class NewElem, class Tag>
struct rebind_tag {
    using type = simd<NewElem, resize_abi_t<typename Tag::abi_type, Tag::size()>>;
};

template <class NewElem, class T, arch::ISA ISA, sizetype Lmul>
struct rebind_tag<NewElem, vla_tag<T, ISA, Lmul>> {
    using type = vla_tag<NewElem, ISA, Lmul>;
};

template <class NewElem, class Tag>
using rebind_tag_t = typename rebind_tag<NewElem, std::remove_cvref_t<Tag>>::type;

template <class V>
raze_always_inline constexpr sizetype resize(const V&, sizetype remaining) noexcept {
    return __RAZE_VX_NS::resize<V>(remaining);
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_first_n(sizetype remaining) noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svwhilelt_b8_u64(0ull, static_cast<u64>(remaining));
    else if constexpr (sizeof(Elem) == 2) return svwhilelt_b16_u64(0ull, static_cast<u64>(remaining));
    else if constexpr (sizeof(Elem) == 4) return svwhilelt_b32_u64(0ull, static_cast<u64>(remaining));
    else                                  return svwhilelt_b64_u64(0ull, static_cast<u64>(remaining));
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_pred<Elem, Tag::lmul>{ __RAZE_VX_NS::resize<Tag>(remaining) };
#else
    (void)remaining;
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_whilelt(sizetype i, sizetype n) noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svwhilelt_b8_u64(static_cast<u64>(i), static_cast<u64>(n));
    else if constexpr (sizeof(Elem) == 2) return svwhilelt_b16_u64(static_cast<u64>(i), static_cast<u64>(n));
    else if constexpr (sizeof(Elem) == 4) return svwhilelt_b32_u64(static_cast<u64>(i), static_cast<u64>(n));
    else                                  return svwhilelt_b64_u64(static_cast<u64>(i), static_cast<u64>(n));
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_first_n<Tag>(n - i);
#else
    (void)i; (void)n;
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_all_true() noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svptrue_b8();
    else if constexpr (sizeof(Elem) == 2) return svptrue_b16();
    else if constexpr (sizeof(Elem) == 4) return svptrue_b32();
    else                                  return svptrue_b64();
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_pred<Elem, Tag::lmul>{ __RAZE_VX_NS::size<Tag>() };
#else
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

__RAZE_VX_NAMESPACE_END

#if (__RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE) && !defined(RAZE_TARGET_NAMESPACE)
template <class CharT, class Traits, ::raze::vx::vla_simd_type V>
inline std::basic_ostream<CharT, Traits>& operator<<(
    std::basic_ostream<CharT, Traits>& os, V v)
{
    using Elem = ::raze::vx::vla_value_type_t<V>;
    using CElem = ::raze::vx::vla_c_elem_t<Elem>;

    os.put(os.widen('['));
#if __RAZE_SVE_VLA_ACTIVE
    const auto n = static_cast<::raze::sizetype>(svcntb() / sizeof(Elem));
    alignas(16) CElem buf[256 / sizeof(Elem)]{};
    svst1_u8(svptrue_b8(), reinterpret_cast<std::uint8_t*>(buf),
        ::raze::vx::vla_reinterpret<::raze::u8>(v));
    for (::raze::sizetype i = 0; i < n; ++i) {
        if (i > 0) {
            os.put(os.widen(','));
            os.put(os.widen(' '));
        }
        if constexpr (sizeof(Elem) == 1 && std::integral<Elem>) os << +buf[i];
        else os << buf[i];
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const auto n = ::raze::vx::size<V>();
    constexpr ::raze::sizetype Lmul = ::raze::vx::vla_lmul_v<V>;
    auto store_lane = [&](::raze::sizetype idx) raze_always_inline_lambda -> CElem {
        CElem elem{};
        if constexpr (sizeof(Elem) == 1) {
            const auto raw = ::raze::vx::vla_reinterpret<::raze::u8>(v);
            auto sl = __riscv_vslidedown(raw, static_cast<std::size_t>(idx), n);
            __riscv_vse8(reinterpret_cast<std::uint8_t*>(&elem), sl, 1);
        }
        else if constexpr (sizeof(Elem) == 2) {
            const auto raw = ::raze::vx::vla_reinterpret<::raze::u16>(v);
            auto sl = __riscv_vslidedown(raw, static_cast<std::size_t>(idx), n);
            __riscv_vse16(reinterpret_cast<std::uint16_t*>(&elem), sl, 1);
        }
        else if constexpr (sizeof(Elem) == 4) {
            const auto raw = ::raze::vx::vla_reinterpret<::raze::u32>(v);
            auto sl = __riscv_vslidedown(raw, static_cast<std::size_t>(idx), n);
            __riscv_vse32(reinterpret_cast<std::uint32_t*>(&elem), sl, 1);
        }
        else {
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
            const auto raw = ::raze::vx::vla_reinterpret<::raze::u64>(v);
            auto sl = __riscv_vslidedown(raw, static_cast<std::size_t>(idx), n);
            __riscv_vse64(reinterpret_cast<std::uint64_t*>(&elem), sl, 1);
#  endif
        }
        (void)Lmul;
        return elem;
    };
    for (::raze::sizetype i = 0; i < n; ++i) {
        if (i > 0) {
            os.put(os.widen(','));
            os.put(os.widen(' '));
        }
        const CElem elem = store_lane(i);
        if constexpr (sizeof(Elem) == 1 && std::integral<Elem>) os << +elem;
        else os << elem;
    }
#endif
    os.put(os.widen(']'));
    return os;
}

template <class CharT, class Traits, ::raze::vx::vla_mask_type M>
inline std::basic_ostream<CharT, Traits>& operator<<(
    std::basic_ostream<CharT, Traits>& os, M m)
{
    os.put(os.widen('['));
#if __RAZE_SVE_VLA_ACTIVE
    const auto n = static_cast<::raze::sizetype>(svcntb());
    std::uint8_t buf[256]{};
    svst1_u8(svptrue_b8(), buf, svdup_n_u8_z(m, 1u));
    for (::raze::sizetype i = 0; i < n; ++i) {
        if (i > 0) {
            os.put(os.widen(','));
            os.put(os.widen(' '));
        }
        os << static_cast<bool>(buf[i] != 0);
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const auto n = ::raze::vx::size<M>();
    auto to_u8 = [&]() raze_always_inline_lambda {
        if constexpr (std::is_same_v<M, vbool1_t>)       return __riscv_vmerge_vxm_u8m8(__riscv_vmv_v_x_u8m8(0u, n), 1u, m, n);
        else if constexpr (std::is_same_v<M, vbool2_t>)  return __riscv_vmerge_vxm_u8m4(__riscv_vmv_v_x_u8m4(0u, n), 1u, m, n);
        else if constexpr (std::is_same_v<M, vbool4_t>)  return __riscv_vmerge_vxm_u8m2(__riscv_vmv_v_x_u8m2(0u, n), 1u, m, n);
        else if constexpr (std::is_same_v<M, vbool8_t>)  return __riscv_vmerge_vxm_u8m1(__riscv_vmv_v_x_u8m1(0u, n), 1u, m, n);
        else if constexpr (std::is_same_v<M, vbool16_t>) return __riscv_vmerge_vxm_u8mf2(__riscv_vmv_v_x_u8mf2(0u, n), 1u, m, n);
        else if constexpr (std::is_same_v<M, vbool32_t>) return __riscv_vmerge_vxm_u8mf4(__riscv_vmv_v_x_u8mf4(0u, n), 1u, m, n);
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
        else                                             return __riscv_vmerge_vxm_u8mf8(__riscv_vmv_v_x_u8mf8(0u, n), 1u, m, n);
#  endif
    };
    const auto bytes = to_u8();
    for (::raze::sizetype i = 0; i < n; ++i) {
        if (i > 0) {
            os.put(os.widen(','));
            os.put(os.widen(' '));
        }
        std::uint8_t b = 0;
        auto sl = __riscv_vslidedown(bytes, static_cast<std::size_t>(i), n);
        __riscv_vse8(&b, sl, 1);
        os << static_cast<bool>(b != 0);
    }
#endif
    os.put(os.widen(']'));
    return os;
}
#endif
#endif
