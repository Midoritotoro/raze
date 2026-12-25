#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_TRANSFORM_HEXLOWER_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_HEXLOWER_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_TRANSFORM_HEXLOWER_H_ 1
#endif
#include <src/raze/algorithm/transform/HexCommon.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct hex_lower_t : Traits, dispatchable<hex_lower_t<Traits>> {
	template <source Source, destination Destination>
	struct kernel : hex_encode_kernel<false, Traits>::template kernel<Source, Destination> {
		using base_type = typename hex_encode_kernel<false, Traits>::template kernel<Source, Destination>;
		constexpr explicit kernel(Source&& src, Destination&& dst)
			: base_type(std::forward<Source>(src), std::forward<Destination>(dst)) {}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent, std::weakly_incrementable Out>
	constexpr raze_always_inline std::ranges::in_out_result<It, Out>
	operator()(It first, Sent last, Out out) const {
		return this->dispatch(get_source(std::move(first), std::move(last)), get_destination(std::move(out)));
	}

	template <std::ranges::input_range R, std::weakly_incrementable Out>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, Out>
	operator()(R&& r, Out out) const {
		return this->dispatch(get_source(std::forward<R>(r)), get_destination(std::move(out)));
	}
};

/**
 * @ingroup raze_algo_transform
 * @razeheader{raze/algorithm/transform/HexLower.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Encodes a sequence of bytes or integers into lowercase hexadecimal characters.
 *
 * Accelerated with SSSE3/AVX2 `pshufb` LUT on contiguous 1-byte buffers.
 */
constexpr inline auto hex_lower = options::function_with_traits<hex_lower_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_HEXLOWER_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/transform/HexLower.h>
#  define RAZE_ALGO_TPL    hex_lower_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_HEXLOWER_H_ 1
#endif
