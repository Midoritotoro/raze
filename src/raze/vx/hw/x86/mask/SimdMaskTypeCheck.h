#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/traits/TypeCheck.h>
#include <src/raze/traits/IsVirtualBaseOf.h>
#include <src/raze/vx/Config.h>
#include <immintrin.h>

__RAZE_VX_NAMESPACE_BEGIN

template <sizetype N>
struct fixed_abi;

template <u64 N>
using mmask_for_elements_helper = std::conditional_t<N <= 8, __mmask8,
    std::conditional_t<N <= 16, __mmask16,
    std::conditional_t<N <= 32, __mmask32,
    std::conditional_t<N <= 64, __mmask64, void>>>>;

template <u64 N>
using mmask_for_elements_t = mmask_for_elements_helper<N>;

template <arch::ISA ISA>
constexpr auto default_width = arch::is_xmm_v<ISA> ? 128 : arch::is_ymm_v<ISA> ? 256 : arch::is_zmm_v<ISA> ? 512 : -1;

template <class T>
constexpr auto native_size = (default_width<target_isa()> / 8) / sizeof(T);

template <arch::ISA ISA>
constexpr auto vector_default_size = default_width<ISA>;

template <class T, class Abi = fixed_abi<native_size<T>>>
class simd_mask;

template <class M, class = void>
struct is_simd_mask :
	std::false_type
{};

template <class M>
struct is_simd_mask<
	M,
    std::void_t<simd_mask<typename M::element_type,
                typename M::abi_type>>>
    : std::bool_constant<
        traits::is_virtual_base_of_v<
            simd_mask<typename M::element_type,
                typename M::abi_type>,
            M> ||
        std::is_same_v<simd_mask<typename M::element_type,
				typename M::abi_type>,
            M>> 
{};

template <class M>
constexpr bool is_simd_mask_v = is_simd_mask<std::remove_cvref_t<M>>::value;

__RAZE_VX_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
