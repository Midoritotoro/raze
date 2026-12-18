#pragma once

#include <src/raze/concurrency/Config.h>
#include <concepts>
#include <iterator>
#include <type_traits>

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

template <class It>
constexpr inline bool has_proxy_reference_iter_v =
	!std::is_reference_v<std::iter_reference_t<It>>;

template <class It>
constexpr inline bool is_contiguous_non_bool_iter_v =
	std::contiguous_iterator<It> &&
	!std::same_as<std::remove_cvref_t<std::iter_value_t<It>>, bool>;

enum class memory_overlap : u8 {
	disjoint          = 0,
	same_element_wise = 1,
	partial_backward  = 2,
	partial_forward   = 3
};

template <class InPtr, class OutPtr>
raze_nodiscard raze_always_inline memory_overlap classify_memory_overlap(
	const InPtr* in_base,
	const OutPtr* out_base,
	sizetype count
) noexcept {
	if (count == 0)
		return memory_overlap::disjoint;

	const auto in_start  = reinterpret_cast<uintptr>(static_cast<const void*>(in_base));
	const auto in_end    = in_start + count * sizeof(InPtr);
	const auto out_start = reinterpret_cast<uintptr>(static_cast<const void*>(out_base));
	const auto out_end   = out_start + count * sizeof(OutPtr);

	const bool aliases = (in_start < out_end) && (out_start < in_end);
	if (!aliases)
		return memory_overlap::disjoint;
	if (static_cast<const void*>(in_base) == static_cast<const void*>(out_base) &&
		sizeof(InPtr) == sizeof(OutPtr))
	{
		return memory_overlap::same_element_wise;
	}
	if (out_start > in_start || (out_start == in_start && sizeof(OutPtr) > sizeof(InPtr)))
		return memory_overlap::partial_backward;
	return memory_overlap::partial_forward;
}

__RAZE_CONCURRENCY_NAMESPACE_END

