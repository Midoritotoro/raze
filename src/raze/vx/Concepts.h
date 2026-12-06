#ifndef RAZE_GUARD_SRC_RAZE_VX_CONCEPTS_H_
#define RAZE_GUARD_SRC_RAZE_VX_CONCEPTS_H_
#include <raze/meta/Meta.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <raze/vx/Abi.h>

__RAZE_VX_NAMESPACE_BEGIN

struct scalar_tag {};


template <arch::ISA ISA>
constexpr auto default_width = arch::is_zmm_v<ISA> ? 512 : arch::is_ymm_v<ISA> ? 256 : 128;

template <class T>
constexpr auto native_size = (default_width<target_isa()> / 8) / sizeof(T);

template <arch::ISA ISA>
constexpr auto vector_default_size = default_width<ISA>;

template <class T, class Abi = fixed_abi<native_size<T>>>
class simd;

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

template <class V, class = void>
struct is_valid_simd: 
	std::false_type
{};

template <class V>
struct is_valid_simd<
    V,
    std::void_t<simd<typename V::value_type,
        typename V::abi_type>>>
    : std::bool_constant<
        traits::is_virtual_base_of_v<
            simd<typename V::value_type,
                    typename V::abi_type>,
            V> ||
        std::is_same_v<
            simd<typename V::value_type,
                    typename V::abi_type>,
            V>> 
{};

template <class V>
constexpr bool is_valid_simd_v = is_valid_simd<std::remove_cvref_t<V>>::value;

template <class T>
concept simd_type = is_valid_simd_v<T>;

template <simd_type T>
struct tail_tag {
	using original_type = T;
};

template <class T>
concept simd_or_arithmetic_type = simd_type<T> || arithmetic_type<T>;

template <class T>
concept integral_simd = simd_type<T> && std::integral<typename T::value_type>;

template <class T>
concept floating_point_simd = simd_type<T> && std::floating_point<typename T::value_type>;

template <class T>
concept floating_point_simd_or_scalar_type = floating_point_simd<T> || std::floating_point<T>;

template <class T>
concept simd_mask_type = is_simd_mask_v<T>;

template <class T>
concept simd_or_mask_type = simd_mask_type<T> || simd_type<T>;

template <class Policy>
concept alignment_policy_type = requires {
	{ std::remove_cvref_t<Policy>::alignment } -> std::convertible_to<bool>;
};

template <simd_type V>
using abi_t = typename V::abi_type;

template <simd_type V>
constexpr auto has_scalar_chunks_v = V::has_scalar_chunks;

template <class ... Ts>
concept has_any_scalar_chunks = (has_scalar_chunks_v<Ts> || ...);

template <class ... Ts>
concept same_abi_isa = ((abi_t<Ts>::isa == abi_t<std::tuple_element_t<0, std::tuple<Ts...>>>::isa) && ...);

template <class T>
concept trivially_chunk_swappable = simd_type<T> && (T::size() != 0 && (T::size() & (T::size() - 1)) == 0);

template <class T>
concept native = simd_type<T> && T::is_native();

template <class T>
concept index_simd_type = simd_type<T> && std::is_unsigned_v<typename T::value_type>;

template <class Idx, class T>
concept index_type_for = simd_type<T> && index_simd_type<Idx> && (T::size() == Idx::size())
	&& (sizeof(typename Idx::value_type) == sizeof(typename T::value_type));

template <simd_type V>
struct zeroupper_at_destroy_guard {
	zeroupper_at_destroy_guard() noexcept = default;
	zeroupper_at_destroy_guard(const zeroupper_at_destroy_guard&) noexcept = delete;
	zeroupper_at_destroy_guard(zeroupper_at_destroy_guard&&) noexcept = default;

	~zeroupper_at_destroy_guard() noexcept {
#if defined(raze_processor_x86)
		if constexpr (has_avx<abi_t<V>::isa>)
			_mm256_zeroupper();
#endif
	}

	zeroupper_at_destroy_guard& operator=(const zeroupper_at_destroy_guard&) noexcept = delete;
	zeroupper_at_destroy_guard& operator=(zeroupper_at_destroy_guard&&) noexcept = default;
};

template <simd_type V>
raze_nodiscard raze_always_inline zeroupper_at_destroy_guard<V> make_guard() noexcept {
	return {};
}

__RAZE_VX_NAMESPACE_END
#endif
