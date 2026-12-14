#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_BATCH_FOREACH_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_FOREACH_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_BATCH_FOREACH_H_ 1
#endif
#include <algorithm>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/EqualTo.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <raze/vx/Algorithm.h>
#include <src/raze/vx/VlaRef.h>
#include <cstring>
#include <src/raze/utility/Assert.h>
#include <memory>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct for_each_t : Traits, dispatchable<for_each_t<Traits>> {
	template <source Source, class F, class Proj>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using vector_value_type = std::iter_value_t<iterator_type>;
		using align = options::alignments<Traits, 1>;
		
		static consteval bool autovectorizable() noexcept {
			return contiguous_source<Source> && !traits::is_iterator_volatile_v<iterator_type>;
		}

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source> && modifiable_source<Source> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				vectorizable_projection<Proj, iterator_type> &&
				vectorizable_unary_function<F, projected_simd_t<iterator_type, Proj>>;
		}

		source_type _source;
		unchecked_iterator_type _iterator;
		raze_no_unique_address unchecked_sentinel_type _sentinel;
		raze_no_unique_address F _f;
		raze_no_unique_address Proj _proj;

		constexpr explicit kernel(Source&& src, F f, Proj proj):
			_source(std::forward<Source>(src)), _iterator(_source.ubegin()),
			_sentinel(_source.uend()), _f(std::move(f)), _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()(autovectorizable_tag)
			requires(contiguous_source<Source> && !traits::is_iterator_volatile_v<iterator_type>)
		{
			auto [first, last] = source_type::to_raw_range(_iterator, _sentinel);
			first = align::template assume<0>(first);

			constexpr bool copy_f = std::is_empty_v<F> || (traits::lightweight_callable<F> && std::is_copy_assignable_v<F>);

			std::conditional_t<copy_f, F, F&> func = _f;
			std::conditional_t<traits::lightweight_callable<Proj>, Proj, Proj&> proj = _proj;

			const auto sz = last - first;
			raze_vectorize for (std::remove_const_t<decltype(sz)> i = 0; i < sz; ++i)
				__RAZE_ALGORITHM_NS::invoke(func, __RAZE_ALGORITHM_NS::invoke(proj, first[i]));

			first += sz;

			if constexpr (copy_f && !std::is_empty_v<F>) _f = func; 
			source_type::from_ptr(_iterator, first);
		}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _iterator != _sentinel; ++_iterator), {
				__RAZE_ALGORITHM_NS::invoke(_f, __RAZE_ALGORITHM_NS::invoke(_proj, *_iterator));
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			constexpr auto alignment = align::template policy_for<0, Tag>;

			auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);
			const auto aligned_end = bytes_pointer_offset(ptr, aligned_size);

			raze_disable_unrolling do {
				auto loaded = vx::load<Tag>[alignment](ptr);
				auto&& projected = _proj(loaded);
				_f(projected);

				if constexpr (std::is_lvalue_reference_v<decltype(projected)>)
					vx::store[alignment](ptr, loaded);
				ptr += Tag::size();
			} while (ptr != aligned_end);

			source_type::from_ptr(_iterator, ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) {
			constexpr auto alignment = align::template policy_for<0, Tag>;
			auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);

			auto loaded = vx::load<Tag>[ignore][alignment](ptr);
			auto&& projected = _proj(loaded);
			_f(projected);

			if constexpr (std::is_lvalue_reference_v<decltype(projected)>)
				vx::store[ignore][alignment](ptr, loaded);

			ptr += ignore.tail_elements();
			source_type::from_ptr(_iterator, ptr);
		}

		template <class Tag>
		static consteval bool predicated_vla_ok() noexcept {
			if constexpr (!vx::vla_tag_type<Tag>) {
				return true;
			}
			else if constexpr (!same_width_proj<Proj, iterator_type, vector_value_type>) {
				return false;
			}
			else if constexpr (meta::is_lazy_callable<std::remove_cvref_t<F>> ||
							   meta::is_lazy_callable<std::remove_cvref_t<Proj>>) {
				return true;
			}
			else {
				using V = vx::vla_raw_simd_t<typename Tag::value_type>;
				return requires(F& fn, Proj& p, vx::vla_ref<V>& r) {
					__RAZE_ALGORITHM_NS::invoke_pred(fn, __RAZE_ALGORITHM_NS::invoke_pred(p, r));
				};
			}
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(predicated_vla_ok<Tag>())
		{
			constexpr auto alignment = align::template policy_for<0, Tag>;
			auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator) + offset;
			auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr);
			if constexpr (vx::vla_tag_type<Tag> &&
						  !meta::is_lazy_callable<std::remove_cvref_t<F>> &&
						  !meta::is_lazy_callable<std::remove_cvref_t<Proj>>) {
				vx::vla_ref<decltype(loaded)> ref{ loaded, pg };
				auto&& projected = invoke_pred(_proj, ref);
				invoke_pred(_f, projected);
				if constexpr (std::is_lvalue_reference_v<decltype(projected)>)
					vx::store[vx::safe][pg][alignment](ptr, loaded);
			}
			else {
				auto&& projected = invoke_pred(_proj, loaded);
				invoke_pred(_f, projected);
				if constexpr (std::is_lvalue_reference_v<decltype(projected)>)
					vx::store[vx::safe][pg][alignment](ptr, loaded);
			}
		}

		raze_always_inline void operator()(predicated_tag) {
			source_type::from_ptr(_iterator, bytes_pointer_offset(__RAZE_ALGORITHM_NS::to_address(_iterator), size()));
		}

		constexpr raze_always_inline auto result() {
			if constexpr (meta::is_lazy_callable<F>) return std::ranges::for_each_result<iterator_type,
				decltype(_f._orig)>{ _source.wrap(std::move(_iterator)), std::move(_f._orig) };
			else return std::ranges::for_each_result<iterator_type, F>{ _source.wrap(std::move(_iterator)), std::move(_f) };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<Source>)
		{
			return Source::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		constexpr void expects() const {
			align::verify(_source);
		}
	};

	template <std::input_iterator InIt, std::sentinel_for<InIt> Sent, class F, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::for_each_result<InIt, F> operator()(
		InIt first, Sent sent, F f, Proj proj = {}) const
			requires(std::indirectly_unary_invocable<F, std::projected<InIt, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(sent)),
			std::move(f), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R, class F, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::for_each_result<std::ranges::borrowed_iterator_t<R>, F> operator()(
		R&& r, F f, Proj proj = {}) const requires(std::indirectly_unary_invocable<F, std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)), std::move(f), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_batch
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Applies a function object to each element of a range.
 *
 * 1) Applies `f` to the result of dereferencing every iterator in the range `[first, sent)`,
 *    projected by `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `for_each(std::ranges::begin(r), std::ranges::end(r), std::move(f), proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator InIt, std::sentinel_for<InIt> Sent,
 *           class F, class Proj = std::identity >
 *   requires(std::indirectly_unary_invocable<F, std::projected<InIt, Proj>>)
 * constexpr std::ranges::for_each_result<InIt, F>
 * for_each( InIt first, Sent sent, F f, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R, class F, class Proj = std::identity >
 *   requires(std::indirectly_unary_invocable<F, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::for_each_result<std::ranges::borrowed_iterator_t<R>, F>
 * for_each( R&& r, F f, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `sent` - the range of elements to iterate over
 * - `r`             - the range of elements to iterate over
 * - `f`             - unary function object to apply to each projected element
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::ranges::for_each_result` containing:
 * - `in`: an iterator comparing equal to `sent` (or `std::ranges::end(r)`).
 * - `fun`: the function object `f`.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, sent)` (or `std::ranges::distance(r)`):
 * `N` applications of `f` and `proj` in the scalar and `autovec` paths, or one vector
 * application per SIMD chunk (including the masked tail) in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 * - **Auto-vectorization:** Provides an `autovec` kernel supporting scalar-typed callables, `const` ranges,
 *   and custom projections (see @ref autovec_behavior).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD requires a contiguous modifiable range, a `vx::simd`-compatible callable,
 *   and vectorizable projection; remaining elements are handled via masked SIMD tail loads/stores.
 * - For stateful or order-dependent callables, attach `raze::options::fscalar` (see @ref scalar_fallback).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/batch/ForEach.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     std::vector<int> v{1, 2, 3, 4, 5};
 *
 *     // Vectorized in-place transformation (`auto&` enables explicit SIMD / autovec)
 *     raze::algorithm::for_each(v, [](auto& x) { x *= 2; });
 *     println(v);
 *
 *     // Scalar-typed lambda on a contiguous range: automatically uses compiler
 *     // auto-vectorization on GCC/Clang/ICPX (scalar fallback on MSVC) without `fautovec`
 *     raze::algorithm::for_each(v, [](int& x) { if (x > 4) x += 1; });
 *     println(v);
 *
 *     // Drop-in migration of a generic (`auto&`) lambda with scalar-only branching:
 *     // `fautovec` skips `vx::simd` probing and routes to autovec (or scalar on MSVC)
 *     raze::algorithm::for_each[raze::options::fautovec](v, [](auto& x) {
 *         if (x > 6) x -= 1;
 *     });
 *     println(v);
 *
 *     // Strict scalar in-order execution (disables both SIMD and compiler autovec)
 *     int sum = 0;
 *     raze::algorithm::for_each[raze::options::fscalar](v, [&sum](const auto& x) { sum += x; });
 *     std::cout << "Sum: " << sum << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 2 4 6 8 10
 * 2 4 7 9 11
 * 2 4 6 8 10
 * Sum: 30
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::for_each_n`
*/
constexpr inline auto for_each = options::function_with_traits<for_each_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_FOREACH_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/batch/ForEach.h>
#  define RAZE_ALGO_TPL    for_each_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_FOREACH_H_ 1
#endif
