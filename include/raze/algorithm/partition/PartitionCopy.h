#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_PARTITIONCOPY_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_PARTITIONCOPY_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_PARTITIONCOPY_H_ 1
#endif
#include <src/raze/algorithm/CompactStore.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>
#include <raze/options/Options.h>
#include <algorithm>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct partition_copy_t : Traits, dispatchable<partition_copy_t<Traits>> {
	template <source Source, destination DestTrue, destination DestFalse, class Predicate, class Projection>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using dest_true_type = std::remove_cvref_t<DestTrue>;
		using dest_false_type = std::remove_cvref_t<DestFalse>;

		using iterator_type = typename source_type::iterator_type;
		using out1_type = typename dest_true_type::iterator_type;
		using out2_type = typename dest_false_type::iterator_type;

		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using unchecked_out1_type = typename dest_true_type::unchecked_iterator_type;
		using unchecked_out2_type = typename dest_false_type::unchecked_iterator_type;

		using value_type = std::iter_value_t<unchecked_iterator_type>;
		using vector_value_type = value_type;
		using out1_value_type = destination_value_t<dest_true_type>;
		using out2_value_type = destination_value_t<dest_false_type>;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> &&
				contiguous_destination<dest_true_type> &&
				contiguous_destination<dest_false_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out1_type> &&
				!traits::is_iterator_volatile_v<out2_type> &&
				std::same_as<value_type, out1_value_type> &&
				std::same_as<value_type, out2_value_type> &&
				vectorizable_projection<Projection, unchecked_iterator_type> &&
				vectorizable_unary_predicate<Predicate, projected_simd_t<unchecked_iterator_type, Projection>>;
		}

		raze_no_unique_address source_type _source;
		raze_no_unique_address dest_true_type _dest_true;
		raze_no_unique_address dest_false_type _dest_false;
		unchecked_iterator_type _in;
		raze_no_unique_address unchecked_sentinel_type _sent;
		unchecked_out1_type _out_true;
		unchecked_out2_type _out_false;
		raze_no_unique_address Predicate _pred;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& src, DestTrue&& dt, DestFalse&& df, Predicate pred, Projection proj)
			: _source(std::forward<Source>(src)),
			  _dest_true(std::forward<DestTrue>(dt)),
			  _dest_false(std::forward<DestFalse>(df)),
			  _in(_source.ubegin()),
			  _sent(_source.uend()),
			  _out_true(_dest_true.ubegin()),
			  _out_false(_dest_false.ubegin()),
			  _pred(std::move(pred)),
			  _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			for (; _in != _sent; ++_in) {
				if (algorithm::invoke(_pred, algorithm::invoke(_proj, *_in))) {
					*_out_true = *_in;
					++_out_true;
				}
				else {
					*_out_false = *_in;
					++_out_false;
				}
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			auto* in_ptr = algorithm::to_address(_in);
			auto* t_ptr = algorithm::to_address(_out_true);
			auto* f_ptr = algorithm::to_address(_out_false);
			const auto aligned_end = bytes_pointer_offset(in_ptr, aligned_size);

			raze_disable_unrolling
			do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
				const auto loaded = vx::load<Tag>(in_ptr);
				const auto mask = vx::convert<vector_value_type>(_pred(_proj(loaded)));
				t_ptr = algorithm::compact_store<Traits, Tag>(t_ptr, loaded, vx::bit_not(mask));
				f_ptr = algorithm::compact_store<Traits, Tag>(f_ptr, loaded, mask);
				advance_bytes(in_ptr, sizeof(Tag));
			} while (in_ptr != aligned_end);

			source_type::from_ptr(_in, in_ptr);
			dest_true_type::from_ptr(_out_true, t_ptr);
			dest_false_type::from_ptr(_out_false, f_ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(vla_same_width_tag<Tag, Projection, iterator_type, vector_value_type>)
		{
			auto* in_ptr = algorithm::to_address(_in) + offset;
			auto* t_ptr = algorithm::to_address(_out_true);
			auto* f_ptr = algorithm::to_address(_out_false);
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
			const auto loaded = vx::load<Tag>[vx::safe][pg](in_ptr);
			const auto mask = vx::convert<vector_value_type>(
				algorithm::invoke_pred(_pred, algorithm::invoke_pred(_proj, loaded)));
			t_ptr = algorithm::compact_store_predicated<Traits, Tag>(t_ptr, loaded, vx::bit_not(mask), pg);
			f_ptr = algorithm::compact_store_predicated<Traits, Tag>(f_ptr, loaded, mask, pg);
			dest_true_type::from_ptr(_out_true, t_ptr);
			dest_false_type::from_ptr(_out_false, f_ptr);
		}

		raze_always_inline void operator()(predicated_tag) {
			source_type::from_ptr(_in, algorithm::to_address(_in) + static_cast<sizetype>(algorithm::iter_distance(_in, _sent)));
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		static consteval auto targets() {
			if constexpr (sizeof(vector_value_type) >= 4)
				return algorithm::targets<arch::ISA::AVX512F, arch::ISA::AVX2FASTBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
			else return algorithm::targets<arch::ISA::AVX512VBMI2, arch::ISA::AVX2, arch::ISA::SSSE3>{};
		}

		raze_nodiscard constexpr raze_always_inline
		std::ranges::partition_copy_result<iterator_type, out1_type, out2_type> result() {
			return {
				_source.wrap(std::move(_in)),
				_dest_true.wrap(std::move(_out_true)),
				_dest_false.wrap(std::move(_out_false))
			};
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent,
		std::weakly_incrementable Out1, std::weakly_incrementable Out2,
		class Predicate, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::partition_copy_result<It, Out1, Out2>
	operator()(It first, Sent last, Out1 out_true, Out2 out_false,
		Predicate pred, Proj proj = {}) const
			requires(std::indirectly_copyable<It, Out1> &&
				std::indirectly_copyable<It, Out2> &&
				std::indirect_unary_predicate<Predicate, std::projected<It, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			get_destination(std::move(out_true)), get_destination(std::move(out_false)),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R,
		std::weakly_incrementable Out1, std::weakly_incrementable Out2,
		class Predicate, class Proj = std::identity>
	constexpr raze_always_inline
	std::ranges::partition_copy_result<std::ranges::borrowed_iterator_t<R>, Out1, Out2>
	operator()(R&& r, Out1 out_true, Out2 out_false, Predicate pred, Proj proj = {}) const
		requires(std::indirectly_copyable<std::ranges::iterator_t<R>, Out1> &&
			std::indirectly_copyable<std::ranges::iterator_t<R>, Out2> &&
			std::indirect_unary_predicate<Predicate,
				std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			get_destination(std::move(out_true)), get_destination(std::move(out_false)),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_partition
 * @razeheader{raze/algorithm/partition/PartitionCopy.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Copies elements from a range into two separate output ranges according to a predicate.
 *
 * 1) Copies each element `*i` in `[first, last)` to `out_true` if `std::invoke(pred, std::invoke(proj, *i))`
 *    is `true`, or to `out_false` otherwise, preserving relative order in both output ranges.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `partition_copy(std::ranges::begin(r), std::ranges::end(r), std::move(out_true), std::move(out_false), pred, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           std::weakly_incrementable Out1, std::weakly_incrementable Out2,
 *           class Predicate, class Proj = std::identity >
 *   requires(std::indirectly_copyable<It, Out1> && std::indirectly_copyable<It, Out2> &&
 *            std::indirect_unary_predicate<Predicate, std::projected<It, Proj>>)
 * constexpr std::ranges::partition_copy_result<It, Out1, Out2>
 * partition_copy( It first, Sent last, Out1 out_true, Out2 out_false,
 *                 Predicate pred, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           std::weakly_incrementable Out1, std::weakly_incrementable Out2,
 *           class Predicate, class Proj = std::identity >
 *   requires(std::indirectly_copyable<std::ranges::iterator_t<R>, Out1> &&
 *            std::indirectly_copyable<std::ranges::iterator_t<R>, Out2> &&
 *            std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::partition_copy_result<std::ranges::borrowed_iterator_t<R>, Out1, Out2>
 * partition_copy( R&& r, Out1 out_true, Out2 out_false,
 *                 Predicate pred, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the source range of elements
 * - `r`             - the source range of elements
 * - `out_true`      - destination range for elements satisfying `pred`
 * - `out_false`     - destination range for elements not satisfying `pred`
 * - `pred`          - unary predicate partitioning elements
 * - `proj`          - projection applied to elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::ranges::partition_copy_result` `{in, out1, out2}` with the exhausted input iterator and
 * past-the-end iterators of both output ranges.
 *
 * ### Complexity
 * Linear: exactly `N` applications of `pred`, `proj`, and element copies.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <iterator>
 * #include <vector>
 * #include <raze/algorithm/partition/PartitionCopy.h>
 *
 * int main() {
 *     const std::vector<int> src{1, 2, 3, 4, 5, 6};
 *     std::vector<int> evens, odds;
 *     raze::algorithm::partition_copy(src, std::back_inserter(evens), std::back_inserter(odds),
 *         [](int x) { return x % 2 == 0; });
 *     std::cout << evens.size() << ' ' << odds.size() << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 3 3
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::partition`
 * - `raze::algorithm::copy_if`
 */
constexpr inline auto partition_copy = options::function_with_traits<partition_copy_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_PARTITIONCOPY_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/partition/PartitionCopy.h>
#  define RAZE_ALGO_TPL    partition_copy_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_PARTITIONCOPY_H_ 1
#endif
