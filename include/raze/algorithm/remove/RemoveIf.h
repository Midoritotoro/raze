#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REMOVE_REMOVEIF_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REMOVEIF_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REMOVE_REMOVEIF_H_ 1
#endif
#include <src/raze/algorithm/CompactStore.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <raze/algorithm/find/FindIf.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct remove_if_t : Traits, dispatchable<remove_if_t<Traits>> {
	template <source Source, class WriteIt, class Predicate, class Projection>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using vector_value_type = std::iter_value_t<unchecked_iterator_type>;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				vectorizable_projection<Projection, iterator_type> &&
				vectorizable_unary_predicate<Predicate, projected_simd_t<iterator_type, Projection>>;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _write_iterator;
		unchecked_iterator_type _in_iterator;
		raze_no_unique_address unchecked_sentinel_type _in_sentinel;
		raze_no_unique_address Predicate _predicate;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& source, WriteIt write_it, Predicate pred, Projection proj)
			: _source(std::forward<Source>(source)),
			  _write_iterator(std::move(write_it)), _in_iterator(_source.ubegin()),
			  _in_sentinel(_source.uend()), _predicate(std::move(pred)), _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			raze_disable_unrolling
			for (; _in_iterator != _in_sentinel; ++_in_iterator) {
				if (!algorithm::invoke(_predicate, algorithm::invoke(_proj, *_in_iterator))) {
					*_write_iterator = algorithm::iter_move(_in_iterator);
					++_write_iterator;
				}
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			auto* in_ptr = algorithm::to_address(_in_iterator);
			auto* out_ptr = algorithm::to_address(_write_iterator);
			const auto aligned_end = bytes_pointer_offset(in_ptr, aligned_size);

			raze_disable_unrolling
			do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
				const auto loaded = vx::load<Tag>(in_ptr);
				const auto mask = vx::convert<vector_value_type>(_predicate(_proj(loaded)));
				out_ptr = algorithm::compact_store<Traits, Tag, true>(out_ptr, loaded, mask);
				advance_bytes(in_ptr, sizeof(Tag));
			} while (in_ptr != aligned_end);

			source_type::from_ptr(_in_iterator, in_ptr);
			source_type::from_ptr(_write_iterator, out_ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(vla_same_width_tag<Tag, Projection, iterator_type, vector_value_type>)
		{
			auto* in_ptr  = algorithm::to_address(_in_iterator) + offset;
			auto* out_ptr = algorithm::to_address(_write_iterator);
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
			const auto loaded = vx::load<Tag>[vx::safe][pg](in_ptr);
			const auto mask = vx::convert<vector_value_type>(
				algorithm::invoke_pred(_predicate, algorithm::invoke_pred(_proj, loaded)));
			out_ptr = algorithm::compact_store_predicated<Traits, Tag>(out_ptr, loaded, mask, pg);
			source_type::from_ptr(_write_iterator, out_ptr);
		}

		raze_always_inline void operator()(predicated_tag) {
			source_type::from_ptr(_in_iterator, algorithm::to_address(_in_iterator) + static_cast<sizetype>(algorithm::iter_distance(_in_iterator, _in_sentinel)));
		}

		constexpr raze_always_inline std::ranges::subrange<iterator_type> result() const {
			return { _source.wrap(_write_iterator), _source.wrap(_in_iterator) };
		}

		constexpr raze_always_inline ::raze::algorithm::mt_subrange<iterator_type> mt_result() const
			requires(std::same_as<iterator_type, unchecked_iterator_type>)
		{
			return { _write_iterator, _in_iterator };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size() requires(constexpr_sized_source<Source>) {
			return Source::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		static consteval auto targets() {
			if constexpr (sizeof(vector_value_type) >= 4) return algorithm::targets<arch::ISA::AVX512F, arch::ISA::AVX2FASTBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
			else return algorithm::targets<arch::ISA::AVX512VBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
		}
	};

	template <std::permutable It, std::sentinel_for<It> Sent, class Pred, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::subrange<It> operator()(
		It first, Sent last, Pred pred, Proj proj = {}) const
			requires(std::indirect_unary_predicate<Pred, std::projected<It, Proj>>)
	{
		if constexpr (options::is_dense<Traits>() || options::is_compact<Traits>() || options::is_small<Traits>()) {
			auto src = get_source(std::move(first), std::move(last));
			auto write_it = src.ubegin();
			return this->dispatch(std::move(src), std::move(write_it), traits::fwd_fn(pred), traits::fwd_fn(proj));
		}
		else {
			auto found = ::raze::algorithm::find_if[options::drop_alignment(Traits::traits())](std::move(first), last, pred, proj);
			if (found == last) return { found, found };
			auto next = algorithm::next_iter(found);
			auto src = get_source(std::move(next), std::move(last));
			auto write_it = decltype(src)::unwrap(std::move(found));
			return this->dispatch(std::move(src), std::move(write_it), traits::fwd_fn(pred), traits::fwd_fn(proj));
		}
	}

	template <std::ranges::input_range R, class Pred, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::borrowed_subrange_t<R> operator()(
		R&& r, Pred pred, Proj proj = {}) const
			requires(std::permutable<std::ranges::iterator_t<R>> &&
				std::indirect_unary_predicate<Pred, std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r), traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_remove
 * @razeheader{raze/algorithm/remove/RemoveIf.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Removes all elements satisfying a predicate from a range in-place.
 *
 * 1) Removes all elements in `[first, last)` for which `bool(std::invoke(pred, std::invoke(proj, *i)))`
 *    evaluates to `true` by shifting the remaining elements forward while preserving their relative order.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `remove_if(std::ranges::begin(r), std::ranges::end(r), pred, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::permutable It, std::sentinel_for<It> Sent,
 *           class Pred, class Proj = std::identity >
 *   requires(std::indirect_unary_predicate<Pred, std::projected<It, Proj>>)
 * constexpr std::ranges::subrange<It>
 * remove_if( It first, Sent last, Pred pred, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           class Pred, class Proj = std::identity >
 *   requires(std::permutable<std::ranges::iterator_t<R>> &&
 *            std::indirect_unary_predicate<Pred, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::borrowed_subrange_t<R>
 * remove_if( R&& r, Pred pred, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to process
 * - `r`             - the range of elements to process
 * - `pred`          - unary predicate returning `true` for elements to remove
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::ranges::subrange` `[new_end, end)` spanning from the new logical end of the range
 * to the original end (`last` / `std::ranges::end(r)`), ready to be passed to a container's `erase()`.
 *
 * ### Complexity
 * Linear: exactly `std::ranges::distance(first, last)` (or `std::ranges::distance(r)`)
 * applications of `pred` and `proj`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Notes
 * - Removing shifts surviving elements forward without changing the underlying container's physical size;
 *   erase the returned tail subrange to shrink the container.
 * - Skips the leading kept prefix via `raze::algorithm::find_if`, then compacts contiguous ranges in-place
 *   with explicit SIMD `raze::vx::compress_store` (`AVX512F`/`AVX512VBMI2`, `AVX2`, `SSSE3`).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/remove/RemoveIf.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     std::vector<int> v{1, 2, 3, 4, 5, 6};
 *
 *     auto tail = raze::algorithm::remove_if(v, [](auto x) { return (x & 1) == 0; });
 *     v.erase(tail.begin(), tail.end());
 *
 *     println(v);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 1 3 5
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::remove`
 * - `raze::algorithm::remove_copy_if`
 * - `raze::algorithm::copy_if`
*/
constexpr inline auto remove_if = options::function_with_traits<remove_if_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REMOVEIF_H_)
#  define RAZE_ALGO_HEADER       <raze/algorithm/remove/RemoveIf.h>
#  define RAZE_ALGO_TPL          remove_if_t
#  define RAZE_ALGO_AVX2FASTBMI2 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_REMOVEIF_H_ 1
#endif
