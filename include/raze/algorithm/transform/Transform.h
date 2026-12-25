#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_TRANSFORM_TRANSFORM_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_TRANSFORM_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_TRANSFORM_TRANSFORM_H_ 1
#endif
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>

#include <src/raze/math/MinMax.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <algorithm>
#include <src/raze/concurrency/ParallelDispatch.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class OutV, class VtOut>
concept vla_sized_simd =
	vx::vla_simd_type<std::remove_cvref_t<OutV>> &&
	(sizeof(vx::vla_value_type_t<std::remove_cvref_t<OutV>>) == sizeof(VtOut));

template <class P>
concept vla_simd_decay = vx::vla_simd_type<std::remove_cvref_t<P>>;

template <class Tag, class Function, class Projection, class It, class VtIn, class VtOut>
concept transform_vla_unary_ok =
	vx::vla_tag_type<Tag> &&
	same_width_proj<Projection, It, VtIn> &&
	requires(Function& fn, Projection& p, vx::vla_raw_simd_t<typename Tag::value_type> v) {
		{ algorithm::invoke_pred(fn, algorithm::invoke_pred(p, v)) } -> vla_sized_simd<VtOut>;
	};

template <class Tag, class Function, class Projection, class VtOut>
concept transform_fixed_unary_ok =
	!vx::vla_tag_type<Tag> &&
	vx::supports_fast_conversion<
		std::remove_cvref_t<decltype(std::declval<Function&>()(std::declval<Projection&>()(std::declval<Tag>())))>,
		VtOut>;

template <class CommonT, class Function, class VtOut>
concept transform_vla_common_fn_ok =
	(sizeof(CommonT) == sizeof(VtOut)) &&
	!std::is_void_v<vx::vla_raw_simd_t<CommonT>> &&
	requires(Function& fn, vx::vla_raw_simd_t<CommonT> a, vx::vla_raw_simd_t<CommonT> b) {
		{ algorithm::invoke_pred(fn, a, b) } -> vla_sized_simd<VtOut>;
	};

template <class Tag, class Projection1, class Projection2, class It1, class It2, class VtIn1, class VtIn2>
concept transform_vla_binary_projs_ok =
	vx::vla_tag_type<Tag> &&
	same_width_proj<Projection1, It1, VtIn1> &&
	same_width_proj<Projection2, It2, VtIn2> &&
	requires(Projection1& p1, Projection2& p2, vx::vla_raw_simd_t<typename Tag::value_type> v) {
		{ algorithm::invoke_pred(p1, v) } -> vla_simd_decay;
		{ algorithm::invoke_pred(p2, v) } -> vla_simd_decay;
	};

template <class Tag, class Function, class Projection1, class Projection2, class It1, class It2, class VtIn1, class VtIn2, class VtOut>
concept transform_vla_binary_ok =
	transform_vla_binary_projs_ok<Tag, Projection1, Projection2, It1, It2, VtIn1, VtIn2> &&
	transform_vla_common_fn_ok<
		std::common_type_t<
			vx::vla_value_type_t<std::remove_cvref_t<decltype(algorithm::invoke_pred(
				std::declval<Projection1&>(), std::declval<vx::vla_raw_simd_t<typename Tag::value_type>>()))>>,
			vx::vla_value_type_t<std::remove_cvref_t<decltype(algorithm::invoke_pred(
				std::declval<Projection2&>(), std::declval<vx::vla_raw_simd_t<typename Tag::value_type>>()))>>>,
		Function, VtOut>;

template <class Tag, class Function, class Projection1, class Projection2, class VtIn2, class VtOut>
concept transform_fixed_binary_ok =
	!vx::vla_tag_type<Tag> &&
	requires(Function& fn, Projection1& p1, Projection2& p2, Tag t1, vx::rebind_simd_lanes_t<VtIn2, Tag> t2) {
		requires vx::supports_fast_conversion<
			std::remove_cvref_t<decltype(p1(t1))>,
			common_type_or_void_t<
				typename std::remove_cvref_t<decltype(p1(t1))>::value_type,
				typename std::remove_cvref_t<decltype(p2(t2))>::value_type>>;
		requires vx::supports_fast_conversion<
			std::remove_cvref_t<decltype(p2(t2))>,
			common_type_or_void_t<
				typename std::remove_cvref_t<decltype(p1(t1))>::value_type,
				typename std::remove_cvref_t<decltype(p2(t2))>::value_type>>;
		requires vx::supports_fast_conversion<
			std::remove_cvref_t<decltype(fn(
				std::declval<vx::rebind_simd_lanes_t<common_type_or_void_t<
					typename std::remove_cvref_t<decltype(p1(t1))>::value_type,
					typename std::remove_cvref_t<decltype(p2(t2))>::value_type>, Tag>>(),
				std::declval<vx::rebind_simd_lanes_t<common_type_or_void_t<
					typename std::remove_cvref_t<decltype(p1(t1))>::value_type,
					typename std::remove_cvref_t<decltype(p2(t2))>::value_type>, Tag>>()))>,
			VtOut>;
	};

template <class Traits>
struct transform_t : Traits, dispatchable<transform_t<Traits>> {
	template <class... Ts>
	struct kernel;

	template <source Source, destination Destination, class Function, class Projection>
	kernel(Source&&, Destination&&, Function, Projection)
		-> kernel<Source, Destination, Function, Projection>;

	template <source Source1, source Source2, destination Destination,
		class Function, class Projection1, class Projection2>
	kernel(Source1&&, Source2&&, Destination&&, Function, Projection1, Projection2)
		-> kernel<Source1, Source2, Destination, Function, Projection1, Projection2>;

	template <source Source, destination Destination, class Function, class Projection>
	struct kernel<Source, Destination, Function, Projection> {
		using source_type = std::remove_cvref_t<Source>;
		using destination_type = std::remove_cvref_t<Destination>;

		using iterator_type = typename source_type::iterator_type;
		using destination_iterator_type = typename destination_type::iterator_type;

		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using unchecked_destination_type = typename destination_type::unchecked_iterator_type;

		using vt_in = std::iter_value_t<unchecked_iterator_type>;
		using vt_out = destination_value_t<destination_type>;

		using vector_value_type = vt_in;
		using align = options::alignments<Traits, 2>;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source> && contiguous_destination<Destination> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<destination_iterator_type> &&
				vectorizable_value_type<vt_out> &&
				vectorizable_projection<Projection, iterator_type> &&
				vectorizable_unary_function<Function, projected_simd_t<iterator_type, Projection>> &&
				has_common_type<vector_value_type, vt_out>;
		}

		raze_no_unique_address destination_type _destination;
		raze_no_unique_address source_type _source;
		unchecked_iterator_type _in_iterator;
		raze_no_unique_address unchecked_sentinel_type _in_sentinel;
		raze_no_unique_address unchecked_destination_type _out_iterator;
		raze_no_unique_address Function _function;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& source, Destination&& dest, Function f, Projection proj)
			: _destination(std::forward<Destination>(dest)),
			  _source(std::forward<Source>(source)),
			  _in_iterator(_source.ubegin()),
			  _in_sentinel(_source.uend()),
			  _out_iterator(_destination.ubegin()),
			  _function(std::move(f)),
			  _proj(std::move(proj))
		{}

		constexpr void expects() const {
			align::verify(_source, _destination);
		}

		raze_always_inline constexpr void operator()(autovectorizable_tag)
			requires(contiguous_source<Source> && contiguous_destination<Destination> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<destination_iterator_type>)
		{
			auto [first, last] = source_type::to_raw_range(_in_iterator, _in_sentinel);
			auto dest = algorithm::to_address(_out_iterator);
			const auto len = last - first;

			first = align::template assume<0>(first);
			dest  = align::template assume<1>(dest);

			auto [func, proj] = algorithm::localize(_function, _proj);

			for_noalias(first, last, [&func, &proj,
				dst = dest, in = first](auto i) raze_always_inline_lambda {
					dst[i] = algorithm::invoke(func, algorithm::invoke(proj, in[i]));
				});

			source_type::from_ptr(_in_iterator, first);
			destination_type::from_ptr(_out_iterator, dest + len);
		}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _in_iterator != _in_sentinel; ++_in_iterator, ++_out_iterator), {
				*_out_iterator = algorithm::invoke(_function, algorithm::invoke(_proj, *_in_iterator));
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size)
			requires(vx::supports_fast_conversion<
				std::remove_cvref_t<decltype(_function(_proj(std::declval<Tag>())))>, vt_out>)
		{
			using ResTag = std::remove_cvref_t<decltype(_function(_proj(std::declval<Tag>())))>;
			using OutTag = decltype(vx::convert<vt_out>(std::declval<ResTag>()));
			constexpr auto in_policy  = align::template policy_for<0, Tag>;
			constexpr auto out_policy = align::template policy_for<1, OutTag>;

			constexpr bool is_res = options::is_restrict<Traits>();
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_in_iterator))>  in_ptr  = algorithm::to_address(_in_iterator);
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_out_iterator))> out_ptr = algorithm::to_address(_out_iterator);
			const auto aligned_end = bytes_pointer_offset(in_ptr, aligned_size);

			raze_disable_unrolling do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
				vx::store[out_policy](out_ptr, vx::convert<vt_out>(_function(_proj(vx::load<Tag>[in_policy](in_ptr)))));
				in_ptr  += Tag::size();
				out_ptr += Tag::size();
			} while (in_ptr != aligned_end);

			source_type::from_ptr(_in_iterator, in_ptr);
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore)
			requires(std::same_as<vt_out, vt_in> &&
				vx::supports_fast_conversion<std::remove_cvref_t<decltype(_function(_proj(std::declval<Tag>())))>, vt_out>)
		{
			if (ignore.tail_bytes() == 0) return;

			constexpr auto in_policy  = align::template policy_for<0, Tag>;
			constexpr auto out_policy = align::template policy_for<1, Tag>;

			auto* in_ptr = algorithm::to_address(_in_iterator);
			auto* out_ptr = algorithm::to_address(_out_iterator);

			const auto data = vx::load<Tag>[ignore][in_policy](in_ptr);
			vx::store[ignore][out_policy](out_ptr, vx::convert<vt_out>(_function(_proj(data))));

			source_type::from_ptr(_in_iterator, in_ptr + ignore.tail_elements());
			destination_type::from_ptr(_out_iterator, out_ptr + ignore.tail_elements());
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(std::same_as<vt_out, vt_in> &&
				(transform_vla_unary_ok<Tag, Function, Projection, iterator_type, vt_in, vt_out> ||
				 transform_fixed_unary_ok<Tag, Function, Projection, vt_out>))
		{
			constexpr auto in_policy  = align::template policy_for<0, Tag>;
			constexpr auto out_policy = align::template policy_for<1, Tag>;
			auto* in_ptr  = algorithm::to_address(_in_iterator) + offset;
			auto* out_ptr = algorithm::to_address(_out_iterator) + offset;
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
			const auto data = vx::load<Tag>[vx::safe][pg][in_policy](in_ptr);
			decltype(auto) ref = vx::vla_wrap(data, pg);
			vx::store[vx::safe][pg][out_policy](out_ptr, vx::convert<vt_out>(vx::vla_unwrap(
				algorithm::invoke_pred(_function, algorithm::invoke_pred(_proj, ref)))));
		}

		raze_always_inline void operator()(predicated_tag) {
			const auto count = size() / sizeof(vt_in);
			source_type::from_ptr(_in_iterator, algorithm::to_address(_in_iterator) + count);
			destination_type::from_ptr(_out_iterator, algorithm::to_address(_out_iterator) + count);
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				par::writable_it<unchecked_destination_type> &&
				std::is_copy_constructible_v<Function> && std::is_copy_constructible_v<Projection>)
		{
			if (options::is_restrict<ParTraits>() || par::disjoint_or_same(_in_iterator, _out_iterator, count)) {
				par::map2_proj<transform_t>(tr, _in_iterator, _out_iterator, count, _proj, _function);
				_in_iterator  += static_cast<std::iter_difference_t<unchecked_iterator_type>>(count);
				_out_iterator += static_cast<std::iter_difference_t<unchecked_destination_type>>(count);
				return;
			}
			auto res = options::rebind_algo<transform_t>(options::drop_par(tr))(
				_in_iterator, _in_sentinel, _out_iterator, _function, _proj);
			_in_iterator = std::move(res.in);
			_out_iterator = std::move(res.out);
		}

		constexpr raze_always_inline std::ranges::unary_transform_result<iterator_type, destination_iterator_type> result() {
			return { _source.wrap(std::move(_in_iterator)), _destination.wrap(std::move(_out_iterator)) };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size() requires(constexpr_sized_source<Source>) {
			return Source::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}
	};

	template <source Source1, source Source2, destination Destination, class Function, class Projection1, class Projection2>
	struct kernel<Source1, Source2, Destination, Function, Projection1, Projection2> {
		using source1_type = std::remove_cvref_t<Source1>;
		using source2_type = std::remove_cvref_t<Source2>;
		using destination_type = std::remove_cvref_t<Destination>;

		using iterator1_type = typename source1_type::iterator_type;
		using iterator2_type = typename source2_type::iterator_type;
		using destination_iterator_type = typename destination_type::iterator_type;

		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
		using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;
		using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;
		using unchecked_destination_type = typename destination_type::unchecked_iterator_type;

		using vt_in1 = std::iter_value_t<unchecked_iterator1_type>;
		using vt_in2 = std::iter_value_t<unchecked_iterator2_type>;
		using vt_out = destination_value_t<destination_type>;

		template <class Tag>
		using projected_v1_t = std::remove_cvref_t<decltype(std::declval<Projection1&>()(std::declval<Tag>()))>;
		template <class Tag>
		using projected_v2_t = std::remove_cvref_t<decltype(std::declval<Projection2&>()(
			std::declval<vx::rebind_simd_lanes_t<vt_in2, Tag>>()))>;
		template <class Tag>
		using common_proj_t = common_type_or_void_t<
			typename projected_v1_t<Tag>::value_type,
			typename projected_v2_t<Tag>::value_type>;

		using vector_value_type = vt_in1;
		using align = options::alignments<Traits, 3>;
		static_assert(sizeof(align) > 0);

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source1> && contiguous_source<Source2> && contiguous_destination<Destination> &&
				!traits::is_iterator_volatile_v<iterator1_type> && !traits::is_iterator_volatile_v<iterator2_type> &&
				!traits::is_iterator_volatile_v<destination_iterator_type> &&
				vectorizable_value_type<vt_out> &&
				vectorizable_projection<Projection1, iterator1_type> &&
				vectorizable_projection<Projection2, iterator2_type> &&
				(options::is_strict_types<options::unwrap_traits_t<Traits>>()
					? vectorizable_binary_function<Function,
						projected_simd_t<iterator1_type, Projection1>,
						projected_simd_t<iterator2_type, Projection2>>
					: vectorizable_binary_common_function<Function,
						projected_simd_t<iterator1_type, Projection1>,
						projected_simd_t<iterator2_type, Projection2>>) &&
				has_common_type<vt_in1, vt_out> && has_common_type<vt_in2, vt_out>;
		}

		raze_no_unique_address destination_type _destination;
		raze_no_unique_address source1_type _source1;
		raze_no_unique_address source2_type _source2;
		unchecked_iterator1_type _in1_iterator;
		raze_no_unique_address unchecked_sentinel1_type _in1_sentinel;
		unchecked_iterator2_type _in2_iterator;
		raze_no_unique_address unchecked_sentinel2_type _in2_sentinel;
		raze_no_unique_address unchecked_destination_type _out_iterator;
		raze_no_unique_address Function _function;
		raze_no_unique_address Projection1 _proj1;
		raze_no_unique_address Projection2 _proj2;

		constexpr explicit kernel(Source1&& source1, Source2&& source2, Destination&& dest,
		         Function f, Projection1 proj1, Projection2 proj2)
			: _destination(std::forward<Destination>(dest)),
			  _source1(std::forward<Source1>(source1)),
			  _source2(std::forward<Source2>(source2)),
			  _in1_iterator(_source1.ubegin()),
			  _in1_sentinel(_source1.uend()),
			  _in2_iterator(_source2.ubegin()),
			  _in2_sentinel(_source2.uend()),
			  _out_iterator(_destination.ubegin()),
			  _function(std::move(f)),
			  _proj1(std::move(proj1)),
			  _proj2(std::move(proj2))
		{}

		constexpr void expects() const {
			align::verify(_source1, _source2, _destination);
		}

		raze_always_inline constexpr void operator()(autovectorizable_tag)
			requires(contiguous_source<Source1> && contiguous_source<Source2> &&
				contiguous_destination<Destination> &&
				!traits::is_iterator_volatile_v<iterator1_type> &&
				!traits::is_iterator_volatile_v<iterator2_type> &&
				!traits::is_iterator_volatile_v<destination_iterator_type>)
		{
			auto [first1, last1] = source1_type::to_raw_range(_in1_iterator, _in1_sentinel);
			auto [first2, last2] = source2_type::to_raw_range(_in2_iterator, _in2_sentinel);
			auto dest = algorithm::to_address(_out_iterator);
			const auto len = math::min(last1 - first1, last2 - first2);

			first1 = align::template assume<0>(first1);
			first2 = align::template assume<1>(first2);
			dest   = align::template assume<2>(dest);

			auto [func, proj1, proj2] = algorithm::localize(_function, _proj1, _proj2);

			for_noalias2(first1, last1, first2, last2, [&func, &proj1, &proj2,
				dst = dest, in1 = first1, in2 = first2](auto i) raze_always_inline_lambda {
					dst[i] = algorithm::invoke(func, algorithm::invoke(proj1, in1[i]), algorithm::invoke(proj2, in2[i]));
				});

			source1_type::from_ptr(_in1_iterator, first1);
			source2_type::from_ptr(_in2_iterator, first2);
			destination_type::from_ptr(_out_iterator, dest + len);
		}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _in1_iterator != _in1_sentinel && _in2_iterator != _in2_sentinel; ++_in1_iterator, ++_in2_iterator, ++_out_iterator), {
				*_out_iterator = algorithm::invoke(_function, algorithm::invoke(_proj1, *_in1_iterator), algorithm::invoke(_proj2, *_in2_iterator));
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size)
			requires(vx::supports_fast_conversion<projected_v1_t<Tag>, common_proj_t<Tag>> &&
				vx::supports_fast_conversion<projected_v2_t<Tag>, common_proj_t<Tag>> &&
				vx::supports_fast_conversion<
					std::remove_cvref_t<decltype(_function(std::declval<vx::rebind_simd_lanes_t<common_proj_t<Tag>, Tag>>(),
						std::declval<vx::rebind_simd_lanes_t<common_proj_t<Tag>, Tag>>()))>,
					vt_out>)
		{
			using V1 = Tag;
			using V2 = vx::rebind_simd_lanes_t<vt_in2, Tag>;
			using CommonT = common_proj_t<Tag>;
			using CommonV = vx::rebind_simd_lanes_t<CommonT, Tag>;
			using ResV = std::remove_cvref_t<decltype(_function(std::declval<CommonV>(), std::declval<CommonV>()))>;
			using OutV = decltype(vx::convert<vt_out>(std::declval<ResV>()));

			constexpr auto in1_policy = align::template policy_for<0, V1>;
			constexpr auto in2_policy = align::template policy_for<1, V2>;
			constexpr auto out_policy = align::template policy_for<2, OutV>;

			constexpr bool is_res = options::is_restrict<Traits>();
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_in1_iterator))> in1_ptr = algorithm::to_address(_in1_iterator);
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_in2_iterator))> in2_ptr = algorithm::to_address(_in2_iterator);
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_out_iterator))> out_ptr = algorithm::to_address(_out_iterator);
			const auto aligned_end = bytes_pointer_offset(in1_ptr, aligned_size);

			raze_disable_unrolling do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in1_ptr);
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in2_ptr);
				const auto v1 = vx::convert<CommonT>(_proj1(vx::load<V1>[in1_policy](in1_ptr)));
				const auto v2 = vx::convert<CommonT>(_proj2(vx::load<V2>[in2_policy](in2_ptr)));
				vx::store[out_policy](out_ptr, vx::convert<vt_out>(_function(v1, v2)));
				in1_ptr += Tag::size();
				in2_ptr += Tag::size();
				out_ptr += Tag::size();
			} while (in1_ptr != aligned_end);

			source1_type::from_ptr(_in1_iterator, in1_ptr);
			source2_type::from_ptr(_in2_iterator, in2_ptr);
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore)
			requires(std::same_as<vt_out, vt_in1> && std::same_as<vt_out, vt_in2> &&
				vx::supports_fast_conversion<projected_v1_t<Tag>, common_proj_t<Tag>> &&
				vx::supports_fast_conversion<projected_v2_t<Tag>, common_proj_t<Tag>> &&
				vx::supports_fast_conversion<
					std::remove_cvref_t<decltype(_function(std::declval<vx::rebind_simd_lanes_t<common_proj_t<Tag>, Tag>>(),
						std::declval<vx::rebind_simd_lanes_t<common_proj_t<Tag>, Tag>>()))>,
					vt_out>)
		{
			if (ignore.tail_bytes() == 0) return;

			using CommonT = common_proj_t<Tag>;
			constexpr auto in1_policy = align::template policy_for<0, Tag>;
			constexpr auto in2_policy = align::template policy_for<1, Tag>;
			constexpr auto out_policy = align::template policy_for<2, Tag>;

			auto* in1_ptr = algorithm::to_address(_in1_iterator);
			auto* in2_ptr = algorithm::to_address(_in2_iterator);
			auto* out_ptr = algorithm::to_address(_out_iterator);

			const auto data1 = vx::load<Tag>[ignore][in1_policy](in1_ptr);
			const auto data2 = vx::load<Tag>[ignore][in2_policy](in2_ptr);
			vx::store[ignore][out_policy](out_ptr, vx::convert<vt_out>(
				_function(vx::convert<CommonT>(_proj1(data1)), vx::convert<CommonT>(_proj2(data2)))));

			const auto tail_len = ignore.tail_elements();
			source1_type::from_ptr(_in1_iterator, in1_ptr + tail_len);
			source2_type::from_ptr(_in2_iterator, in2_ptr + tail_len);
			destination_type::from_ptr(_out_iterator, out_ptr + tail_len);
		}

		template <class Tag>
		static consteval auto predicated_common_type() {
			if constexpr (vx::vla_tag_type<Tag>) {
				using V = vx::vla_raw_simd_t<typename Tag::value_type>;
				using P1 = std::remove_cvref_t<decltype(algorithm::invoke_pred(std::declval<Projection1&>(), std::declval<V>()))>;
				using P2 = std::remove_cvref_t<decltype(algorithm::invoke_pred(std::declval<Projection2&>(), std::declval<V>()))>;
				return std::type_identity<std::common_type_t<vx::vla_value_type_t<P1>, vx::vla_value_type_t<P2>>>{};
			}
			else return std::type_identity<common_proj_t<Tag>>{};
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(std::same_as<vt_out, vt_in1> && std::same_as<vt_out, vt_in2> &&
				(transform_vla_binary_ok<Tag, Function, Projection1, Projection2, iterator1_type, iterator2_type, vt_in1, vt_in2, vt_out> ||
				 transform_fixed_binary_ok<Tag, Function, Projection1, Projection2, vt_in2, vt_out>))
		{
			using CommonT = typename decltype(predicated_common_type<Tag>())::type;
			constexpr auto in1_policy = align::template policy_for<0, Tag>;
			constexpr auto in2_policy = align::template policy_for<1, Tag>;
			constexpr auto out_policy = align::template policy_for<2, Tag>;
			auto* in1_ptr = algorithm::to_address(_in1_iterator) + offset;
			auto* in2_ptr = algorithm::to_address(_in2_iterator) + offset;
			auto* out_ptr = algorithm::to_address(_out_iterator) + offset;
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in1_ptr);
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in2_ptr);
			const auto data1 = vx::load<Tag>[vx::safe][pg][in1_policy](in1_ptr);
			const auto data2 = vx::load<Tag>[vx::safe][pg][in2_policy](in2_ptr);
			const auto c1 = vx::convert<CommonT>(vx::vla_unwrap(algorithm::invoke_pred(_proj1, vx::vla_wrap(data1, pg))));
			const auto c2 = vx::convert<CommonT>(vx::vla_unwrap(algorithm::invoke_pred(_proj2, vx::vla_wrap(data2, pg))));
			vx::store[vx::safe][pg][out_policy](out_ptr, vx::convert<vt_out>(vx::vla_unwrap(
				algorithm::invoke_pred(_function, vx::vla_wrap(c1, pg), vx::vla_wrap(c2, pg)))));
		}

		raze_always_inline void operator()(predicated_tag) {
			const auto count = size() / sizeof(vt_in1);
			source1_type::from_ptr(_in1_iterator, algorithm::to_address(_in1_iterator) + count);
			source2_type::from_ptr(_in2_iterator, algorithm::to_address(_in2_iterator) + count);
			destination_type::from_ptr(_out_iterator, algorithm::to_address(_out_iterator) + count);
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator1_type, unchecked_sentinel1_type> &&
				par::can_read_iter<unchecked_iterator2_type, unchecked_sentinel2_type> &&
				par::writable_it<unchecked_destination_type> &&
				std::is_copy_constructible_v<Function> &&
				std::is_copy_constructible_v<Projection1> && std::is_copy_constructible_v<Projection2>)
		{
			if (options::is_restrict<ParTraits>() ||
			    (par::disjoint_or_same(_in1_iterator, _out_iterator, count) &&
			     par::disjoint_or_same(_in2_iterator, _out_iterator, count)))
			{
				par::map3_proj2<transform_t>(
					tr, _in1_iterator, _in2_iterator, _out_iterator, count, _proj1, _proj2, _function);
				_in1_iterator += static_cast<std::iter_difference_t<unchecked_iterator1_type>>(count);
				_in2_iterator += static_cast<std::iter_difference_t<unchecked_iterator2_type>>(count);
				_out_iterator += static_cast<std::iter_difference_t<unchecked_destination_type>>(count);
				return;
			}
			auto res = options::rebind_algo<transform_t>(options::drop_par(tr))(
				_in1_iterator, _in1_sentinel, _in2_iterator, _in2_sentinel, _out_iterator, _function, _proj1, _proj2);
			_in1_iterator = std::move(res.in1);
			_in2_iterator = std::move(res.in2);
			_out_iterator = std::move(res.out);
		}

		constexpr raze_always_inline std::ranges::binary_transform_result<iterator1_type, iterator2_type, destination_iterator_type> result() {
			return { _source1.wrap(std::move(_in1_iterator)), _source2.wrap(std::move(_in2_iterator)), _destination.wrap(std::move(_out_iterator)) };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<Source1> && constexpr_sized_source<Source2>)
		{
			constexpr sizetype n1 = sizetype(Source1::static_size()) / sizeof(vt_in1);
			constexpr sizetype n2 = sizetype(Source2::static_size()) / sizeof(vt_in2);
			constexpr sizetype n = n1 < n2 ? n1 : n2;
			return std::integral_constant<sizetype, n * sizeof(vt_in1)>{};
		}

		raze_nodiscard constexpr raze_always_inline sizetype size() const {
			const auto n1 = _source1.size() / sizeof(vt_in1);
			const auto n2 = _source2.size() / sizeof(vt_in2);
			return math::min(n1, n2) * sizeof(vt_in1);
		}
	};

	template <std::input_iterator InIt, std::sentinel_for<InIt> Sent,
	    std::weakly_incrementable OutIt, class Function, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::unary_transform_result<InIt, OutIt> operator()(
		InIt first, Sent last, OutIt out, Function f, Proj proj = {}) const
			requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function, std::projected<InIt, Proj>>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			get_destination(std::move(out)), traits::fwd_fn(f), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R, std::weakly_incrementable OutIt,
	    class Function, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::unary_transform_result<std::ranges::borrowed_iterator_t<R>, OutIt>
		operator()(R&& r, OutIt out, Function f, Proj proj = {}) const
			requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
				std::projected<std::ranges::iterator_t<R>, Proj>>>)
	{
		return this->dispatch(get_source(r),
			get_destination(std::move(out)), traits::fwd_fn(f), traits::fwd_fn(proj));
	}

	template <std::input_iterator InIt1, std::sentinel_for<InIt1> Sent1,
		std::input_iterator InIt2, std::sentinel_for<InIt2> Sent2, std::weakly_incrementable OutIt,
		class Function, class Proj1 = std::identity, class Proj2 = std::identity>
	constexpr raze_always_inline std::ranges::binary_transform_result<InIt1, InIt2, OutIt> operator()(
		InIt1 first1, Sent1 last1, InIt2 first2, Sent2 last2, OutIt out,
		Function f, Proj1 proj1 = {}, Proj2 proj2 = {}) const
			requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
				std::projected<InIt1, Proj1>, std::projected<InIt2, Proj2>>>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			get_source(std::move(first2), std::move(last2)), get_destination(std::move(out)),
			traits::fwd_fn(f), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}

	template <std::ranges::input_range R1, std::ranges::input_range R2,
		std::weakly_incrementable OutIt, class Function, class Proj1 = std::identity,
		class Proj2 = std::identity>
	constexpr raze_always_inline std::ranges::binary_transform_result<
		std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>, OutIt> operator()(
		R1&& r1, R2&& r2, OutIt out, Function f, Proj1 proj1 = {}, Proj2 proj2 = {}) const
			requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
				std::projected<std::ranges::iterator_t<R1>, Proj1>, std::projected<std::ranges::iterator_t<R2>, Proj2>>>)
	{
		return this->dispatch(get_source(r1), get_source(r2),
			get_destination(std::move(out)), traits::fwd_fn(f), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}
};


/**
 * @ingroup raze_algo_transform
 * @razeheader{raze/algorithm/transform/Transform.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Applies a given function to a range (or a pair of ranges) and stores the result in another range.
 *
 * 1) **Unary transform (iterator-sentinel)**: Applies the unary function `f` to each element in `[first, last)`
 *    projected by `proj`, and writes the results to the destination range beginning at `out`.
 *
 * 2) **Unary transform (range)**: Same as (1), but uses `r` as the input range, as if by:
 *    `transform(std::ranges::begin(r), std::ranges::end(r), std::move(out), f, proj)`.
 *
 * 3) **Binary transform (iterator-sentinel)**: Applies the binary function `f` to pairs of elements from
 *    `[first1, last1)` and `[first2, last2)` projected by `proj1` and `proj2` respectively, and writes the results
 *    to `out`. Evaluation stops when either input range reaches its end.
 *
 * 4) **Binary transform (range)**: Same as (3), but uses `r1` and `r2` as the input ranges, as if by:
 *    `transform(std::ranges::begin(r1), std::ranges::end(r1), std::ranges::begin(r2), std::ranges::end(r2), std::move(out), f, proj1, proj2)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Unary iterator-sentinel overload
 * template< std::input_iterator InIt, std::sentinel_for<InIt> Sent,
 *           std::weakly_incrementable OutIt, class Function, class Proj = std::identity >
 *   requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function, std::projected<InIt, Proj>>>)
 * constexpr std::ranges::unary_transform_result<InIt, OutIt>
 * transform( InIt first, Sent last, OutIt out, Function f, Proj proj = {} );
 *
 * // (2) Unary range overload
 * template< std::ranges::input_range R, std::weakly_incrementable OutIt,
 *           class Function, class Proj = std::identity >
 *   requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
 *            std::projected<std::ranges::iterator_t<R>, Proj>>>)
 * constexpr std::ranges::unary_transform_result<std::ranges::borrowed_iterator_t<R>, OutIt>
 * transform( R&& r, OutIt out, Function f, Proj proj = {} );
 *
 * // (3) Binary iterator-sentinel overload
 * template< std::input_iterator InIt1, std::sentinel_for<InIt1> Sent1,
 *           std::input_iterator InIt2, std::sentinel_for<InIt2> Sent2,
 *           std::weakly_incrementable OutIt, class Function,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
 *            std::projected<InIt1, Proj1>, std::projected<InIt2, Proj2>>>)
 * constexpr std::ranges::binary_transform_result<InIt1, InIt2, OutIt>
 * transform( InIt1 first1, Sent1 last1, InIt2 first2, Sent2 last2, OutIt out,
 *            Function f, Proj1 proj1 = {}, Proj2 proj2 = {} );
 *
 * // (4) Binary range overload
 * template< std::ranges::input_range R1, std::ranges::input_range R2,
 *           std::weakly_incrementable OutIt, class Function,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::indirectly_writable<OutIt, std::indirect_result_t<Function,
 *            std::projected<std::ranges::iterator_t<R1>, Proj1>, std::projected<std::ranges::iterator_t<R2>, Proj2>>>)
 * constexpr std::ranges::binary_transform_result<std::ranges::borrowed_iterator_t<R1>,
 *                                                std::ranges::borrowed_iterator_t<R2>, OutIt>
 * transform( R1&& r1, R2&& r2, OutIt out,
 *            Function f, Proj1 proj1 = {}, Proj2 proj2 = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last`          - the input range of elements to transform (unary)
 * - `r`                      - the input range of elements to transform (unary)
 * - `first1`, `last1`        - the first input range of elements to transform (binary)
 * - `first2`, `last2`        - the second input range of elements to transform (binary)
 * - `r1`                     - the first input range of elements to transform (binary)
 * - `r2`                     - the second input range of elements to transform (binary)
 * - `out`                    - the beginning of the destination range
 * - `f`                      - transformation function object (unary or binary)
 * - `proj`, `proj1`, `proj2` - projections to apply to input elements (default to `std::identity`)
 *
 * ### Return value
 * - For **unary overloads** (1, 2): a `std::ranges::unary_transform_result` containing:
 *   - `in`: an iterator comparing equal to `last` (or `std::ranges::end(r)`).
 *   - `out`: an iterator pointing past the last written element in the destination range.
 * - For **binary overloads** (3, 4): a `std::ranges::binary_transform_result` containing:
 *   - `in1`: an iterator pointing past the last consumed element in the first range.
 *   - `in2`: an iterator pointing past the last consumed element in the second range.
 *   - `out`: an iterator pointing past the last written element in the destination range.
 *
 * ### Complexity
 * - Unary: linear — `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`) applications of `f` and `proj`.
 * - Binary: linear — `N = min(std::ranges::distance(first1, last1), std::ranges::distance(first2, last2))`
 *   (or `min(std::ranges::distance(r1), std::ranges::distance(r2))`) applications of `f`, `proj1`, and `proj2`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<...>`:** Supports broadcast `aligned<N>`, unary positional `aligned<In, Out>`
 *   (2 ranges), and binary positional `aligned<In1, In2, Out>` (3 ranges).
 * - **`raze::options::strict_types`:** For binary overloads, disables implicit `std::common_type_t` promotion
 *   so mixed-type inputs fall back to scalar execution rather than promoting before calling `f`.
 * - **Auto-vectorization:** Provides `autovec` kernels for both unary and binary overloads (see @ref autovec_behavior).
 *
 * ### Notes
 * - Binary overloads safely accept ranges of unequal lengths, stopping as soon as either input range reaches its end.
 * - Explicit `raze::vx` SIMD supports cross-type conversions via `raze::vx::convert` (when
 *   `raze::vx::supports_fast_conversion` holds) and masked tail handling when input and output types match.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <functional>
 * #include <raze/algorithm/transform/Transform.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     const std::vector<int> a{1, 2, 3, 4, 5};
 *     const std::vector<int> b{10, 20, 30, 40, 50, 60, 70};
 *     std::vector<int> res(a.size());
 *
 *     // Unary transform: square each element of `a`
 *     raze::algorithm::transform(a, res.begin(), [](auto x) { return x * x; });
 *     println(res);
 *
 *     // Binary transform: pairwise addition of `a` and `b` up to min(a.size(), b.size())
 *     raze::algorithm::transform(a, b, res.begin(), std::plus<>{});
 *     println(res);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 1 4 9 16 25
 * 11 22 33 44 55
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::for_each`
 * - `raze::algorithm::replace_copy_if`
 * - `raze::algorithm::copy`
*/
constexpr inline auto transform = options::function_with_traits<transform_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_TRANSFORM_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/transform/Transform.h>
#  define RAZE_ALGO_TPL    transform_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_TRANSFORM_H_ 1
#endif
