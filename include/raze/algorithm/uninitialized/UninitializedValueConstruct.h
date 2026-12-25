#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDVALUECONSTRUCT_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDVALUECONSTRUCT_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/memory/Memset.h>
#include <raze/algorithm/uninitialized/DestroyAt.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct uninitialized_value_construct_t : Traits, dispatchable<uninitialized_value_construct_t<Traits>> {
	template <source Source>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using value_type = std::iter_value_t<unchecked_iterator_type>;
		using vector_value_type = void;

		static consteval bool vectorizable() noexcept {
			return false;
		}

		static consteval bool native() noexcept {
			return contiguous_source<source_type>
				&& !traits::is_iterator_volatile_v<iterator_type>
				&& (std::is_arithmetic_v<value_type> || std::is_enum_v<value_type> || std::is_pointer_v<value_type>);
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _first;
		raze_no_unique_address unchecked_sentinel_type _sent;
		unchecked_iterator_type _cur;

		constexpr explicit kernel(Source&& src)
			: _source(std::forward<Source>(src)),
			  _first(_source.ubegin()),
			  _sent(_source.uend()),
			  _cur(_first)
		{}

		raze_always_inline constexpr void operator()() {
			detail::uninit_destroy_guard<unchecked_iterator_type> guard{ _first, _cur };
			for (; _cur != _sent; ++_cur)
				std::construct_at(std::addressof(*_cur));
			guard.active = false;
		}

		raze_always_inline void operator()(native_tag) requires(native()) {
			auto* ptr = algorithm::to_address(_first);
			const auto count = static_cast<sizetype>(algorithm::iter_distance(_first, _sent));
			if (count != 0) __raze_memset(ptr, 0, count * sizeof(value_type));
			source_type::from_ptr(_cur, ptr + count);
		}

		raze_nodiscard constexpr raze_always_inline iterator_type result() {
			return _source.wrap(std::move(_cur));
		}
	};

	template <detail::nothrow_forward_iterator It, detail::nothrow_sentinel_for<It> Sent>
	constexpr raze_always_inline It operator()(It first, Sent last) const
		requires(std::default_initializable<std::iter_value_t<It>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)));
	}

	template <detail::nothrow_forward_range R>
	constexpr raze_always_inline std::ranges::borrowed_iterator_t<R> operator()(R&& r) const
		requires(std::default_initializable<std::ranges::range_value_t<R>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)));
	}
};

/**
 * @ingroup raze_algo_uninitialized
 * @razeheader{raze/algorithm/uninitialized/UninitializedValueConstruct.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Value-constructs objects in an uninitialized memory range with strong exception safety.
 *
 * 1) Value-initializes every element in `[first, last)` via `std::construct_at`. If an exception is
 *    thrown, all previously constructed objects are destroyed before propagating the exception.
 *
 * 2) Same as (1), using range `r`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< nothrow_forward_iterator It, nothrow_sentinel_for<It> Sent >
 *   requires(std::default_initializable<std::iter_value_t<It>>)
 * constexpr It uninitialized_value_construct( It first, Sent last );
 *
 * // (2) Range overload
 * template< nothrow_forward_range R >
 *   requires(std::default_initializable<std::ranges::range_value_t<R>>)
 * constexpr std::ranges::borrowed_iterator_t<R> uninitialized_value_construct( R&& r );
 * ```
 *
 * ### Parameters
 * - `first`, `last`, `r` - range of uninitialized storage
 *
 * ### Return value
 * An iterator comparing equal to `last` (or `std::ranges::end(r)`).
 *
 * ### Complexity
 * Linear in `N`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <memory>
 * #include <span>
 * #include <raze/algorithm/uninitialized/UninitializedValueConstruct.h>
 *
 * int main() {
 *     std::allocator<int> alloc;
 *     auto* p = alloc.allocate(4);
 *
 *     raze::algorithm::uninitialized_value_construct(std::span(p, 4));
 *     for (int i = 0; i < 4; ++i) std::cout << p[i] << ' ';
 *     std::cout << '\n';
 *
 *     std::destroy_n(p, 4);
 *     alloc.deallocate(p, 4);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 0 0 0 0
 * ```
 *
 * ### See also
 * - `raze::algorithm::uninitialized_value_construct_n`
 * - `raze::algorithm::uninitialized_default_construct`
 * - `raze::algorithm::destroy`
 */
constexpr inline auto uninitialized_value_construct =
	options::function_with_traits<uninitialized_value_construct_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
