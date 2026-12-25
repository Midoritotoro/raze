#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISPALINDROME_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ISPALINDROME_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISPALINDROME_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/mask/AllOf.h>
#include <src/raze/vx/hw/configurable/shuffle/Reverse.h>
#include <functional>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct is_palindrome_t : Traits, dispatchable<is_palindrome_t<Traits>> {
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
		unchecked_iterator_type _front;
		unchecked_iterator_type _back;
		raze_no_unique_address Predicate _pred;
		raze_no_unique_address Projection _proj;
		bool _result = true;

		constexpr explicit kernel(Source&& src, Predicate pred, Projection proj)
			: _source(std::forward<Source>(src)),
			  _front(_source.ubegin()),
			  _back(algorithm::next_iter(_front, _source.uend())),
			  _pred(std::move(pred)),
			  _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			while (_front != _back) {
				--_back;
				if (_front == _back) break;
				if (!algorithm::invoke(_pred, algorithm::invoke(_proj, *_front), algorithm::invoke(_proj, *_back))) {
					_result = false;
					return;
				}
				++_front;
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline bool operator()(Tag, sizetype aligned_size) {
			auto* front_ptr = algorithm::to_address(_front);
			auto* back_ptr = algorithm::to_address(_back);
			const auto* const aligned_end = bytes_pointer_offset(front_ptr, aligned_size);

			raze_disable_unrolling
			do {
				back_ptr -= Tag::size();
				const auto left = _proj(vx::load<Tag>(front_ptr));
				const auto right = _proj(vx::reverse(vx::load<Tag>(back_ptr)));
				if (!vx::all_of(_pred(left, right))) {
					_result = false;
					return false;
				}
				front_ptr += Tag::size();
			} while (front_ptr != aligned_end);

			source_type::from_ptr(_front, front_ptr);
			source_type::from_ptr(_back, back_ptr);
			return true;
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			constexpr sizetype count = source_type::static_size() / sizeof(value_type);
			return std::integral_constant<sizetype, (count / 2) * sizeof(value_type)>{};
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto count = _source.size() / sizeof(value_type);
			return (count / 2) * sizeof(value_type);
		}

		raze_nodiscard constexpr raze_always_inline bool result() const noexcept {
			return _result;
		}
	};

	template <std::bidirectional_iterator It, std::sentinel_for<It> Sent,
		class Predicate = std::equal_to<>, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool
	operator()(It first, Sent last, Predicate pred = {}, Proj proj = {}) const
		requires(std::indirect_binary_predicate<Predicate, std::projected<It, Proj>, std::projected<It, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}

	template <std::ranges::bidirectional_range R,
		class Predicate = std::equal_to<>, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool
	operator()(R&& r, Predicate pred = {}, Proj proj = {}) const
		requires(std::indirect_binary_predicate<Predicate,
			std::projected<std::ranges::iterator_t<R>, Proj>,
			std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_order
 * @razeheader{raze/algorithm/order/IsPalindrome.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks whether a bidirectional range reads the same forward and backward.
 *
 * Explicit multi-target SIMD compares mirrored chunks using `raze::vx::reverse`.
 */
constexpr inline auto is_palindrome = options::function_with_traits<is_palindrome_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ISPALINDROME_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/order/IsPalindrome.h>
#  define RAZE_ALGO_TPL    is_palindrome_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_ISPALINDROME_H_ 1
#endif
