#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_DESTINATION_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_DESTINATION_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/traits/IteratorCheck.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class It, bool = std::contiguous_iterator<traits::unwrapped_iterator_type<It>>>
struct data_destination;

template <class It>
struct data_destination<It, false> {
	using iterator_type = It;
	using unchecked_iterator_type = traits::unwrapped_iterator_type<It>;

	constexpr explicit data_destination(It it):
		_it(std::move(it))
	{}

	raze_nodiscard raze_always_inline constexpr iterator_type begin() {
		if constexpr (std::copy_constructible<iterator_type>) return _it;
		else return std::move(_it);
	}

	raze_nodiscard raze_always_inline constexpr iterator_type begin() const
		requires(std::copy_constructible<iterator_type>)
	{
		return _it;
	}

	raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() {
		if constexpr (std::copy_constructible<iterator_type>) return traits::uiter(_it);
		else return traits::uiter(std::move(_it));
	}

	raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const
		requires(std::copy_constructible<iterator_type>)
	{
		return traits::uiter(_it);
	}

	template <class I>
	raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
		unwrap(I it) requires(std::same_as<I, iterator_type>)
	{
		return traits::uiter(std::move(it));
	}

	raze_nodiscard raze_always_inline constexpr iterator_type
		wrap(unchecked_iterator_type uit) const
	{
		if constexpr (std::same_as<iterator_type, unchecked_iterator_type>) {
			return uit;
		}
		else {
			iterator_type it = _it;
			traits::seek_iter(it, std::move(uit));
			return it;
		}
	}

	iterator_type _it;
};

template <class It>
struct data_destination<It, true> {
	using iterator_type = It;
	using unchecked_iterator_type = traits::unwrapped_iterator_type<It>;
	using value_type = std::iter_value_t<unchecked_iterator_type>;

	constexpr explicit data_destination(It it):
		_it(std::move(it))
	{}

	raze_nodiscard raze_always_inline constexpr iterator_type begin() const {
		return _it;
	}

	raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const {
		return traits::uiter(_it);
	}

	template <class I>
	raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
		unwrap(I it) requires(std::same_as<I, iterator_type>)
	{
		return traits::uiter(std::move(it));
	}

	raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type unwrap(value_type* ptr)
		requires std::is_pointer_v<unchecked_iterator_type>
	{
		return ptr;
	}

	raze_nodiscard raze_always_inline constexpr iterator_type
		wrap(unchecked_iterator_type uit) const
	{
		if constexpr (std::same_as<iterator_type, unchecked_iterator_type>) {
			return uit;
		}
		else {
			iterator_type it = _it;
			traits::seek_iter(it, std::move(uit));
			return it;
		}
	}

	template <class I>
	static raze_always_inline constexpr void from_ptr(I& it, value_type* ptr)
		requires(std::same_as<I, iterator_type> || std::same_as<I, unchecked_iterator_type>)
	{
		traits::seek_iter(it, ptr);
	}

	iterator_type _it;
};

template <class It>
raze_nodiscard raze_always_inline constexpr auto get_destination(It it) {
	return data_destination<It>(std::move(it));
}

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for an output iterator wrapper (`data_destination`) supporting iterator unwrapping/wrapping.
*/
template <class Destination>
concept destination = requires(
	Destination dest,
	typename Destination::iterator_type it)
{
	typename Destination::iterator_type;
	typename Destination::unchecked_iterator_type;

	{ dest.begin() } -> std::same_as<typename Destination::iterator_type>;
	{ dest.ubegin() } -> std::same_as<typename Destination::unchecked_iterator_type>;

	{ Destination::unwrap(std::move(it)) } -> std::same_as<
		typename Destination::unchecked_iterator_type>;
};

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for a @ref destination backed by contiguous storage, allowing direct SIMD stores
 *        and pointer-based re-seeking (`from_ptr`).
*/
template <class Destination>
concept contiguous_destination =
	destination<Destination> &&
	std::contiguous_iterator<typename Destination::iterator_type> &&
	std::contiguous_iterator<typename Destination::unchecked_iterator_type> &&
	requires(
		Destination dest,
		typename Destination::iterator_type it,
		typename Destination::unchecked_iterator_type uit,
		std::iter_value_t<typename Destination::unchecked_iterator_type>* ptr)
{
		{ dest.wrap(std::move(uit)) } -> std::same_as<
			typename Destination::iterator_type>;

		{ Destination::from_ptr(uit, ptr) } -> std::same_as<void>;
	};

template <class Dest>
struct destination_value_type {
	using type = void;
};

template <class Dest>
	requires contiguous_destination<std::remove_cvref_t<Dest>>
struct destination_value_type<Dest> {
	using type = typename std::remove_cvref_t<Dest>::value_type;
};

template <class Dest>
using destination_value_t = typename destination_value_type<Dest>::type;

__RAZE_ALGORITHM_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
