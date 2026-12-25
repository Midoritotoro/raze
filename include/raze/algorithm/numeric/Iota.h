#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_IOTA_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_IOTA_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_IOTA_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <raze/options/Options.h>
#include <iterator>
#include <numeric>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(__cpp_lib_ranges_iota) && __cpp_lib_ranges_iota >= 202202L
template <class O, class T>
using iota_result = std::ranges::iota_result<O, T>;
#else
template <class O, class T>
struct out_value_result {
	raze_no_unique_address O out;
	raze_no_unique_address T value;

	template <class O2, class T2>
		requires std::convertible_to<const O&, O2> && std::convertible_to<const T&, T2>
	constexpr operator out_value_result<O2, T2>() const& {
		return { out, value };
	}

	template <class O2, class T2>
		requires std::convertible_to<O, O2> && std::convertible_to<T, T2>
	constexpr operator out_value_result<O2, T2>() && {
		return { std::move(out), std::move(value) };
	}
};

template <class O, class T>
using iota_result = out_value_result<O, T>;
#endif

template <class Traits>
struct iota_t : Traits, dispatchable<iota_t<Traits>> {
	template <source Source, class T>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		template <class It>
		static consteval auto deduce_vec_val() noexcept {
			if constexpr (std::indirectly_readable<It>) {
				using V = std::iter_value_t<It>;
				if constexpr (vectorizable_value_type<V> && std::integral<V> && std::same_as<V, std::remove_cvref_t<T>>)
					return std::type_identity<std::make_unsigned_t<V>>{};
				else
					return std::type_identity<void>{};
			}
			else
				return std::type_identity<void>{};
		}

		using vector_value_type = typename decltype(deduce_vec_val<unchecked_iterator_type>())::type;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!std::is_void_v<vector_value_type>;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _it;
		raze_no_unique_address unchecked_sentinel_type _sent;
		T _value;

		constexpr explicit kernel(Source&& src, T value)
			: _source(std::forward<Source>(src)),
			  _it(_source.ubegin()),
			  _sent(_source.uend()),
			  _value(std::move(value))
		{}

		raze_always_inline constexpr void operator()() {
			for (; _it != _sent; ++_it, ++_value)
				*_it = std::as_const(_value);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
			using U = vector_value_type;
			auto* ptr = algorithm::to_address(_it);
			const auto* const aligned_end = bytes_pointer_offset(ptr, aligned_size);
			constexpr sizetype W = Tag::size();

			alignas(64) U ramp[W];
			U cur = static_cast<U>(_value);
			for (sizetype i = 0; i < W; ++i)
				ramp[i] = static_cast<U>(cur + static_cast<U>(i));

			using UTag = vx::rebind_simd_lanes_t<U, Tag>;
			auto v = vx::load<UTag>(ramp);
			const auto step = vx::broadcast<UTag>(static_cast<U>(W));

			raze_disable_unrolling
			do {
				vx::store(reinterpret_cast<U*>(ptr), v);
				v = vx::add(v, step);
				ptr += W;
			} while (ptr != aligned_end);

			_value = static_cast<T>(static_cast<U>(_value) + static_cast<U>(aligned_size / sizeof(U)));
			source_type::from_ptr(_it, ptr);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		raze_nodiscard constexpr raze_always_inline iota_result<iterator_type, T> result() {
			return { _source.wrap(std::move(_it)), std::move(_value) };
		}
	};

	template <std::input_or_output_iterator Out, std::sentinel_for<Out> Sent,
		class T = iter_value_or_void_t<Out>>
	constexpr raze_always_inline iota_result<Out, T>
	operator()(Out first, Sent last, T value) const
		requires(std::weakly_incrementable<T> && std::indirectly_writable<Out, const T&>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)), std::move(value));
	}

	template <std::ranges::range R, class T = iter_value_or_void_t<std::ranges::iterator_t<R>>>
	constexpr raze_always_inline iota_result<std::ranges::borrowed_iterator_t<R>, T>
	operator()(R&& r, T value) const
		requires(std::weakly_incrementable<T> && std::ranges::output_range<R, const T&>)
	{
		return this->dispatch(get_source(std::forward<R>(r)), std::move(value));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/Iota.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Fills a range with sequentially increasing values starting from `value` (C++23).
 *
 * 1) Assigns `value`, `++value`, ... to successive elements of `[first, last)`.
 *
 * 2) Same as (1), but uses `r` as the destination range.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_or_output_iterator Out, std::sentinel_for<Out> Sent,
 *           class T = iter_value_or_void_t<Out> >
 *   requires(std::weakly_incrementable<T> && std::indirectly_writable<Out, const T&>)
 * constexpr std::ranges::iota_result<Out, T>
 * iota( Out first, Sent last, T value );
 *
 * // (2) Range overload
 * template< std::ranges::range R, class T = iter_value_or_void_t<std::ranges::iterator_t<R>> >
 *   requires(std::weakly_incrementable<T> && std::ranges::output_range<R, const T&>)
 * constexpr std::ranges::iota_result<std::ranges::borrowed_iterator_t<R>, T>
 * iota( R&& r, T value );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - destination range to fill
 * - `r`             - destination range to fill
 * - `value`         - starting value (incremented via `++value`; supports braced-init lists via C++26 P2248)
 *
 * ### Return value
 * A `std::ranges::iota_result` `{out, value}` with the past-the-end iterator and final incremented value.
 *
 * ### Complexity
 * Linear: exactly `N` assignments and increments.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/Iota.h>
 *
 * int main() {
 *     std::vector<int> v(5);
 *     raze::algorithm::iota(v, 10);
 *     for (int x : v) std::cout << x << ' ';
 *     std::cout << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 10 11 12 13 14 
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::iota_n`
 * - `raze::algorithm::fill`
 * - `raze::algorithm::generate`
 */
constexpr inline auto iota = options::function_with_traits<iota_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_IOTA_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/Iota.h>
#  define RAZE_ALGO_TPL    iota_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_IOTA_H_ 1
#endif
