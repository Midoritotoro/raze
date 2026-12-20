#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REPLACE_REPLACEIF_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REPLACEIF_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_REPLACE_REPLACEIF_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/bitwise/And.h>
#include <src/raze/vx/hw/configurable/mask/AnyOf.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/VlaRef.h>
#include <src/raze/concurrency/ParallelDispatch.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct replace_if_t : Traits, dispatchable<replace_if_t<Traits>> {
	template <source Source, class Predicate, class Projection, class Value>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;

		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using vector_value_type = std::iter_value_t<iterator_type>;
		using align = options::alignments<Traits, 1>;
		static_assert(sizeof(align) > 0);

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source> && modifiable_source<Source> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				std::convertible_to<const Value&, vector_value_type> &&
				vectorizable_projection<Projection, iterator_type> &&
				vectorizable_unary_predicate<Predicate, projected_simd_t<iterator_type, Projection>>;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _iterator;
		raze_no_unique_address unchecked_sentinel_type _sentinel;
		raze_no_unique_address Predicate _predicate;
		raze_no_unique_address Projection _proj;
		const Value& _new_value;

		constexpr kernel(Source&& src, Predicate pred, Projection proj, const Value& new_val):
			_source(std::forward<Source>(src)), _iterator(_source.ubegin()), _sentinel(_source.uend()),
			_predicate(std::move(pred)), _proj(std::move(proj)), _new_value(new_val)
		{}

		constexpr void expects() const {
			align::verify(_source);
		}

		raze_always_inline constexpr void operator()(autovectorizable_tag)
			requires(contiguous_source<Source> && modifiable_source<Source> &&
				!traits::is_iterator_volatile_v<iterator_type>)
		{
			auto [first, last] = source_type::to_raw_range(_iterator, _sentinel);
			first = align::template assume<0>(first);

			auto [pred, proj, newv] = algorithm::localize(_predicate, _proj, _new_value);

			for_noalias(first, last, [&pred, &proj, &newv,
				in = first](auto i) raze_always_inline_lambda {
					if (algorithm::invoke(pred, algorithm::invoke(proj, in[i])))
						in[i] = newv;
				});

			source_type::from_ptr(_iterator, first);
		}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _iterator != _sentinel; ++_iterator), {
				if (algorithm::invoke(_predicate, algorithm::invoke(_proj, *_iterator)))
					*_iterator = _new_value;
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			constexpr auto alignment = align::template policy_for<0, Tag>;
			auto* ptr = algorithm::to_address(_iterator);

			const auto aligned_end = bytes_pointer_offset(ptr, aligned_size);
			const auto broadcasted = Tag(static_cast<vector_value_type>(_new_value));

			raze_disable_unrolling do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(ptr);
				const auto data = vx::load<Tag>[alignment](ptr);
				const auto mask = vx::convert<vector_value_type>(_predicate(_proj(data)));
				if constexpr (options::is_sparse<Traits>()) {
					if (vx::any_of(mask))
						vx::store[alignment](ptr, vx::select[mask][data](broadcasted));
				}
				else {
					vx::store[alignment](ptr, vx::select[mask][data](broadcasted));
				}
				advance_bytes(ptr, sizeof(Tag));
			} while (ptr != aligned_end);

			source_type::from_ptr(_iterator, ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) {
			if (ignore.tail_bytes() == 0) return;

			constexpr auto alignment = align::template policy_for<0, Tag>;
			auto* ptr = algorithm::to_address(_iterator);
			const auto mask = vx::convert<vector_value_type>(_predicate(_proj(vx::load<Tag>[ignore][alignment](ptr)))) & ignore();
			vx::store[mask][alignment](ptr, Tag(static_cast<vector_value_type>(_new_value)));

			advance_bytes(ptr, ignore.tail_bytes());
			source_type::from_ptr(_iterator, ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(vla_same_width_tag<Tag, Projection, iterator_type, vector_value_type>)
		{
			constexpr auto alignment = align::template policy_for<0, Tag>;
			auto* ptr = algorithm::to_address(_iterator) + offset;
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(ptr);
			const auto data = vx::load<Tag>[vx::safe][pg][alignment](ptr);
			decltype(auto) ref = vx::vla_wrap(data, pg);
			const auto hit = vx::convert<vector_value_type>(
				algorithm::invoke_pred(_predicate, algorithm::invoke_pred(_proj, ref)));
			if constexpr (options::is_sparse<Traits>()) {
				if (!vx::any_of[pg](hit))
					return;
			}
			if constexpr (vx::vla_tag_type<Tag>) {
				const auto replaced = vx::select[hit][data](vx::broadcast<Tag>(static_cast<vector_value_type>(_new_value)));
				vx::store[vx::safe][pg][alignment](ptr, replaced);
			}
			else {
				vx::store[vx::safe][vx::bit_and(hit, pg)][alignment](ptr, vx::broadcast<Tag>(static_cast<vector_value_type>(_new_value)));
			}
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				std::is_copy_constructible_v<Value> &&
				std::is_copy_constructible_v<Predicate> &&
				std::is_copy_constructible_v<Projection>)
		{
			if constexpr (is_algo_equal_to_v<Predicate>) {
				if constexpr (!Predicate::by_value && std::is_copy_constructible_v<typename Predicate::__mt_value_type>) {
					const typename Predicate::__mt_value_type old_copy(_predicate._v);
					Predicate pred_copy(old_copy);
					par::map1_proj<replace_if_t>(tr, _iterator, count, _proj, pred_copy, Value(_new_value));
					return;
				}
			}
			par::map1_proj<replace_if_t>(tr, _iterator, count, _proj, _predicate, Value(_new_value));
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size() requires(constexpr_sized_source<Source>) {
			return Source::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}
	};

	template <std::input_iterator Iterator, std::sentinel_for<Iterator> Sentinel,
		class Predicate, class Value = std::iter_value_t<Iterator>, class Projection = std::identity>
	constexpr raze_always_inline void operator()(Iterator first, Sentinel sent,
		Predicate pred, const Value& new_value, Projection proj = {}) const
			requires(std::indirect_unary_predicate<Predicate, std::projected<Iterator, Projection>> &&
				std::indirectly_writable<Iterator, const Value&>)
	{
		this->dispatch(get_source(std::move(first), std::move(sent)),
			traits::fwd_fn(pred), traits::fwd_fn(proj), new_value);
	}

	template <std::ranges::input_range Range, class Predicate,
		class Value = std::ranges::range_value_t<Range>, class Projection = std::identity>
	constexpr raze_always_inline void operator()(Range&& r, Predicate pred,
		const Value& new_value, Projection proj = {}) const
			requires(std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>> &&
				std::indirectly_writable<std::ranges::iterator_t<Range>, const Value&>)
	{
		this->dispatch(get_source(r),
			traits::fwd_fn(pred), traits::fwd_fn(proj), new_value);
	}
};


/**
 * @ingroup raze_algo_replace
 * @razeheader{raze/algorithm/replace/ReplaceIf.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Replaces all elements satisfying a specific predicate in a range with a new value.
 *
 * 1) Replaces each element `*i` in `[first, sent)` with `new_value` if
 *    `bool(std::invoke(pred, std::invoke(proj, *i)))` evaluates to `true`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `replace_if(std::ranges::begin(r), std::ranges::end(r), pred, new_value, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator Iterator, std::sentinel_for<Iterator> Sentinel,
 *           class Predicate, class Value, class Projection = std::identity >
 *   requires(std::indirect_unary_predicate<Predicate, std::projected<Iterator, Projection>> &&
 *            std::indirectly_writable<Iterator, const Value&>)
 * constexpr void replace_if( Iterator first, Sentinel sent,
 *                            Predicate pred, const Value& new_value, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range Range,
 *           class Predicate, class Value, class Projection = std::identity >
 *   requires(std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>> &&
 *            std::indirectly_writable<std::ranges::iterator_t<Range>, const Value&>)
 * constexpr void replace_if( Range&& r,
 *                            Predicate pred, const Value& new_value, Projection proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `sent` - the range of elements to modify
 * - `r`             - the range of elements to modify
 * - `pred`          - unary predicate returning `true` for elements to replace
 * - `new_value`     - the replacement value
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * (none)
 *
 * ### Complexity
 * Linear: exactly `std::ranges::distance(first, sent)` (or `std::ranges::distance(r)`)
 * applications of `pred` and `proj`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 * - **Auto-vectorization:** Provides an `autovec` kernel (see @ref autovec_behavior).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD uses `raze::vx::select` for full chunks and masked vector stores for remaining tail elements.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/replace/ReplaceIf.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     std::vector<int> v{5, 7, 4, 2, 8, 6, 1, 9, 0, 3};
 *     println(v);
 *
 *     // Replace all odd numbers with 0
 *     raze::algorithm::replace_if(v, [](auto n) { return (n & 1) != 0; }, 0);
 *     println(v);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 5 7 4 2 8 6 1 9 0 3
 * 0 0 4 2 8 6 0 0 0 0
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::replace`
 * - `raze::algorithm::replace_copy_if`
 * - `raze::algorithm::replace_copy`
*/
constexpr inline auto replace_if = options::function_with_traits<replace_if_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REPLACEIF_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/replace/ReplaceIf.h>
#  define RAZE_ALGO_TPL    replace_if_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_REPLACEIF_H_ 1
#endif
