#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_CLAMPRANGE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_CLAMPRANGE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_CLAMPRANGE_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <raze/algorithm/extreme/Clamp.h>
#include <functional>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Comp, class T>
inline constexpr bool is_default_less_cmp_v =
	std::same_as<std::remove_cvref_t<Comp>, std::less<>> ||
	std::same_as<std::remove_cvref_t<Comp>, std::less<std::remove_cvref_t<T>>> ||
	std::same_as<std::remove_cvref_t<Comp>, std::ranges::less>;

template <class Traits>
struct clamp_range_t : Traits, dispatchable<clamp_range_t<Traits>> {
	template <source Source, destination Destination, class T, class Comp, class Proj>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using dest_type = std::remove_cvref_t<Destination>;
		using iterator_type = typename source_type::iterator_type;
		using out_iterator_type = typename dest_type::iterator_type;
		using unchecked_it = typename source_type::unchecked_iterator_type;
		using unchecked_sent = typename source_type::unchecked_sentinel_type;
		using unchecked_out = typename dest_type::unchecked_iterator_type;

		using in_t = std::iter_value_t<unchecked_it>;
		using out_t = destination_value_t<dest_type>;
		using vector_value_type = in_t;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> && contiguous_destination<dest_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out_iterator_type> &&
				vectorizable_value_type<in_t> &&
				std::same_as<std::remove_cvref_t<in_t>, std::remove_cvref_t<out_t>> &&
				std::same_as<std::remove_cvref_t<in_t>, std::remove_cvref_t<T>> &&
				is_default_less_cmp_v<Comp, in_t> &&
				meta::target_identity_like<std::remove_cvref_t<Proj>>;
		}

		raze_no_unique_address source_type _source;
		raze_no_unique_address dest_type _dest;
		unchecked_it _in;
		raze_no_unique_address unchecked_sent _sent;
		unchecked_out _out;
		T _lo;
		T _hi;
		raze_no_unique_address Comp _comp;
		raze_no_unique_address Proj _proj;

		constexpr explicit kernel(Source&& src, Destination&& dst, T lo, T hi, Comp comp, Proj proj)
			: _source(std::forward<Source>(src)), _dest(std::forward<Destination>(dst)),
			  _in(_source.ubegin()), _sent(_source.uend()), _out(_dest.ubegin()),
			  _lo(std::move(lo)), _hi(std::move(hi)),
			  _comp(std::move(comp)), _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			for (; _in != _sent; ++_in, ++_out) {
				if (algorithm::invoke(_comp, algorithm::invoke(_proj, *_in), algorithm::invoke(_proj, _lo)))
					*_out = _lo;
				else if (algorithm::invoke(_comp, algorithm::invoke(_proj, _hi), algorithm::invoke(_proj, *_in)))
					*_out = _hi;
				else
					*_out = *_in;
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) {
			auto* in_ptr = algorithm::to_address(_in);
			auto* out_ptr = algorithm::to_address(_out);
			const auto* const aligned_end = bytes_pointer_offset(in_ptr, aligned_size);
			const auto vlo = vx::broadcast<Tag>(_lo);
			const auto vhi = vx::broadcast<Tag>(_hi);

			raze_disable_unrolling
			do {
				const auto v = vx::load<Tag>(in_ptr);
				if constexpr (std::is_floating_point_v<in_t>)
					vx::store(out_ptr, vx::select(v < vlo, vlo, vx::select(vhi < v, vhi, v)));
				else
					vx::store(out_ptr, vx::vertical_min(vhi, vx::vertical_max(vlo, v)));
				in_ptr += Tag::size();
				out_ptr += Tag::size();
			} while (in_ptr != aligned_end);

			source_type::from_ptr(_in, in_ptr);
			dest_type::from_ptr(_out, out_ptr);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		raze_nodiscard constexpr raze_always_inline std::ranges::in_out_result<iterator_type, out_iterator_type> result() const {
			return { _source.wrap(_in), _dest.wrap(_out) };
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent, std::weakly_incrementable Out,
		class T = std::iter_value_t<It>, class Comp = std::less<>, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::in_out_result<It, Out>
	operator()(It first, Sent last, Out out, const T& lo, const T& hi, Comp comp = {}, Proj proj = {}) const
		requires(std::indirectly_writable<Out, std::iter_reference_t<It>> &&
			std::indirectly_writable<Out, const T&> &&
			std::indirect_strict_weak_order<Comp, std::projected<const T*, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			get_destination(std::move(out)), lo, hi, traits::fwd_fn(comp), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R, std::weakly_incrementable Out,
		class T = std::ranges::range_value_t<R>, class Comp = std::less<>, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, Out>
	operator()(R&& r, Out out, const T& lo, const T& hi, Comp comp = {}, Proj proj = {}) const
		requires(std::indirectly_writable<Out, std::ranges::range_reference_t<R>> &&
			std::indirectly_writable<Out, const T&> &&
			std::indirect_strict_weak_order<Comp, std::projected<const T*, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			get_destination(std::move(out)), lo, hi, traits::fwd_fn(comp), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_extreme
 * @razeheader{raze/algorithm/extreme/ClampRange.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Clamps every element in a range to `[lo, hi]` and writes the results to `out`.
 *
 * Explicit multi-target SIMD uses `vertical_min(hi, vertical_max(lo, x))`. Works safely in-place (`out == first`).
 */
constexpr inline auto clamp_range = options::function_with_traits<clamp_range_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_CLAMPRANGE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/ClampRange.h>
#  define RAZE_ALGO_TPL    clamp_range_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_CLAMPRANGE_H_ 1
#endif
