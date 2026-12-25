#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REMOVE_UNIQUE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_UNIQUE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REMOVE_UNIQUE_H_ 1
#endif
#include <src/raze/algorithm/CompactStore.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>
#include <raze/algorithm/find/AdjacentFind.h>
#include <raze/options/Options.h>
#include <utility>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct unique_t : Traits, dispatchable<unique_t<Traits>> {
	template <source Source, class Predicate, class Projection>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using value_type = std::iter_value_t<unchecked_iterator_type>;
		using vector_value_type = value_type;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				vectorizable_projection<Projection, unchecked_iterator_type> &&
				vectorizable_binary_predicate<Predicate, projected_simd_t<unchecked_iterator_type, Projection>>;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _write;
		unchecked_iterator_type _read;
		raze_no_unique_address unchecked_sentinel_type _sent;
		raze_no_unique_address Predicate _pred;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& src, Predicate pred, Projection proj)
			: _source(std::forward<Source>(src)),
			  _write(_source.ubegin()),
			  _read(algorithm::next_iter(_write, 2)),
			  _sent(_source.uend()),
			  _pred(std::move(pred)),
			  _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			while (_read != _sent) {
				if (!algorithm::invoke(_pred, algorithm::invoke(_proj, *_write), algorithm::invoke(_proj, *_read))) {
					++_write;
					*_write = algorithm::iter_move(_read);
				}
				++_read;
			}
			++_write;
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			auto* write_ptr = algorithm::to_address(_write) + 1;
			auto* read_ptr = algorithm::to_address(_read);
			const auto aligned_end = bytes_pointer_offset(read_ptr, aligned_size);

			raze_disable_unrolling
			do {
				const auto curr = vx::load<Tag>(read_ptr);
				const auto prev = vx::load<Tag>(read_ptr - 1);
				const auto eq_mask = vx::convert<vector_value_type>(_pred(_proj(prev), _proj(curr)));
				write_ptr = algorithm::compact_store<Traits, Tag, true>(write_ptr, curr, eq_mask);
				advance_bytes(read_ptr, sizeof(Tag));
			} while (read_ptr != aligned_end);

			source_type::from_ptr(_write, write_ptr - 1);
			source_type::from_ptr(_read, read_ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(vla_same_width_tag<Tag, Projection, iterator_type, vector_value_type>)
		{
			auto* read_ptr = algorithm::to_address(_read) + offset;
			auto* write_ptr = algorithm::to_address(_write) + 1;
			const auto curr = vx::load<Tag>[vx::safe][pg](read_ptr);
			const auto prev = vx::load<Tag>[vx::safe][pg](read_ptr - 1);
			const auto eq_mask = vx::convert<vector_value_type>(
				algorithm::invoke_pred(_pred, algorithm::invoke_pred(_proj, prev), algorithm::invoke_pred(_proj, curr)));
			write_ptr = algorithm::compact_store_predicated<Traits, Tag>(write_ptr, curr, eq_mask, pg);
			source_type::from_ptr(_write, write_ptr - 1);
		}

		raze_always_inline void operator()(predicated_tag) {
			source_type::from_ptr(_read, algorithm::to_address(_read) + static_cast<sizetype>(algorithm::iter_distance(_read, _sent)));
			++_write;
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			constexpr sizetype total = source_type::static_size();
			return std::integral_constant<sizetype, (total > 2 * sizeof(value_type) ? total - 2 * sizeof(value_type) : 0)>{};
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto total = _source.size();
			return total > 2 * sizeof(value_type) ? total - 2 * sizeof(value_type) : sizetype(0);
		}

		static consteval auto targets() {
			if constexpr (sizeof(vector_value_type) >= 4)
				return algorithm::targets<arch::ISA::AVX512F, arch::ISA::AVX2FASTBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
			else return algorithm::targets<arch::ISA::AVX512VBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
		}

		raze_nodiscard constexpr raze_always_inline std::ranges::subrange<iterator_type> result() {
			return { _source.wrap(std::move(_write)), _source.wrap(std::move(_read)) };
		}

		raze_nodiscard constexpr raze_always_inline ::raze::algorithm::mt_subrange<iterator_type> mt_result() const
			requires(std::same_as<iterator_type, unchecked_iterator_type>)
		{
			return { _write, _read };
		}
	};

	template <std::permutable It, std::sentinel_for<It> Sent,
		class Predicate = std::equal_to<>, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::subrange<It>
	operator()(It first, Sent last, Predicate pred = {}, Proj proj = {}) const
		requires(std::indirect_equivalence_relation<Predicate, std::projected<It, Proj>>)
	{
		if (first == last) return { first, first };

		auto found = ::raze::algorithm::adjacent_find[options::drop_alignment(Traits::traits())](first, last, pred, proj);
		if (found == last) return { found, found };

		auto read = algorithm::next_iter(found, 2);
		if (read == last) return { algorithm::next_iter(found), read };

		return this->dispatch(get_source(std::move(found), std::move(last)),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}

	template <std::ranges::forward_range R,
		class Predicate = std::equal_to<>, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::borrowed_subrange_t<R>
	operator()(R&& r, Predicate pred = {}, Proj proj = {}) const
		requires(std::permutable<std::ranges::iterator_t<R>> &&
			std::indirect_equivalence_relation<Predicate,
				std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_remove
 * @razeheader{raze/algorithm/remove/Unique.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Eliminates consecutive equivalent elements from a range in-place.
 *
 * 1) Removes all but the first element from every consecutive group of equivalent elements in
 *    `[first, last)` under equivalence relation `pred` and projection `proj`, preserving the
 *    relative order of retained elements.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `unique(std::ranges::begin(r), std::ranges::end(r), pred, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::permutable It, std::sentinel_for<It> Sent,
 *           class Predicate = std::equal_to<>, class Proj = std::identity >
 *   requires(std::indirect_equivalence_relation<Predicate, std::projected<It, Proj>>)
 * constexpr std::ranges::subrange<It>
 * unique( It first, Sent last, Predicate pred = {}, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::forward_range R,
 *           class Predicate = std::equal_to<>, class Proj = std::identity >
 *   requires(std::permutable<std::ranges::iterator_t<R>> &&
 *            std::indirect_equivalence_relation<Predicate, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::borrowed_subrange_t<R>
 * unique( R&& r, Predicate pred = {}, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to process
 * - `r`             - the range of elements to process
 * - `pred`          - binary equivalence predicate (defaults to `std::equal_to<>`)
 * - `proj`          - projection applied to elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::ranges::subrange` `{new_last, last}` representing the tail of removed elements.
 *
 * ### Complexity
 * Linear: `max(N - 1, 0)` applications of `pred` and at most `2 * max(N - 1, 0)` projections.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/remove/Unique.h>
 *
 * int main() {
 *     std::vector<int> v{1, 2, 2, 3, 3, 3, 2, 1, 1};
 *     auto tail = raze::algorithm::unique(v);
 *     v.erase(tail.begin(), tail.end());
 *     for (int x : v) std::cout << x << ' ';
 *     std::cout << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 1 2 3 2 1
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::unique_copy`
 * - `raze::algorithm::adjacent_find`
 * - `raze::algorithm::remove`
 */
constexpr inline auto unique = options::function_with_traits<unique_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_UNIQUE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/remove/Unique.h>
#  define RAZE_ALGO_TPL    unique_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_UNIQUE_H_ 1
#endif
