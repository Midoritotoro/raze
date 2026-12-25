#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ELEMENTWISE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ELEMENTWISE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/storage/ElementWise.h>
#include <src/raze/utility/UninitializedTag.h>
#include <raze/math/BitCast.h>
#include <src/raze/vx/VlaTypes.h>
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/cpu/Merge.h>
#if defined(raze_processor_arm_64)
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/construct/Broadcast.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskBroadcast.h>
#    include <src/raze/vx/hw/arm/sve/merge/Select.h>
#  endif
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/construct/Broadcast.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskBroadcast.h>
#  include <src/raze/vx/hw/riscv/merge/Select.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class T>
concept scalar_arithmetic_type = arithmetic_type<T> && !std::same_as<std::remove_cvref_t<T>, bool>;

template <class T>
concept scalar_integral_type = std::integral<std::remove_cvref_t<T>> && !std::same_as<std::remove_cvref_t<T>, bool>;

template <class T>
concept scalar_bitwise_type = arithmetic_type<T>;

template <class A, class B>
concept compatible_scalar_bitwise =
    (std::same_as<std::remove_cvref_t<A>, bool> && std::same_as<std::remove_cvref_t<B>, bool>) ||
    (scalar_integral_type<A> && scalar_integral_type<B>) ||
    (std::floating_point<std::remove_cvref_t<A>> && std::same_as<std::remove_cvref_t<A>, std::remove_cvref_t<B>>);

template <vla_simd_type V, class Alt>
raze_nodiscard raze_always_inline V vla_cast_alt(const Alt& alt) noexcept {
    using Elem = vla_value_type_t<V>;
    if constexpr (vla_simd_type<Alt>)
        return vla_reinterpret<Elem>(alt);
    else
        return broadcast_<target_isa(), V>(arch_tag<target_isa()>, static_cast<Elem>(alt));
}

template <vla_mask_type M, arithmetic_type Elem, class Alt>
raze_nodiscard raze_always_inline M vla_cast_mask_alt(const Alt& alt) noexcept {
    if constexpr (vla_mask_or_pred_type<Alt>)
        return vla_to_raw_mask(alt);
    else
        return mask_broadcast_<target_isa(), 0, M, Elem>(arch_tag<target_isa()>, static_cast<bool>(alt));
}

template <class Options, vla_simd_type V>
raze_nodiscard raze_always_inline V vla_apply_mask(const auto& opts, V r) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        using Elem = vla_value_type_t<V>;
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return select_<target_isa(), Elem>(arch_tag<target_isa()>, r, vla_cast_alt<V>(condition.alternative()), condition.mask());
        else
            return select_<target_isa(), Elem>(arch_tag<target_isa()>, r, condition.mask());
    }
    else {
        return r;
    }
}

template <class Options, class T, class Fn>
raze_nodiscard raze_always_inline constexpr T apply_scalar_options(const auto& opts, Fn&& fn) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if (static_cast<bool>(condition.mask()))
            return std::forward<Fn>(fn)();
        else if constexpr (Mask::has_alternative)
            return static_cast<T>(condition.alternative());
        else
            return T{};
    }
    else {
        return std::forward<Fn>(fn)();
    }
}

template <class T, class BinFn>
raze_nodiscard raze_always_inline constexpr T apply_scalar_bitwise_bin(T x, T y, BinFn fn) noexcept {
    if constexpr (std::same_as<T, bool>) {
        return static_cast<bool>(fn(x, y));
    }
    else {
        using U = typename IntegerForSizeof<T>::Unsigned;
        return math::bit_cast<T>(static_cast<U>(fn(math::bit_cast<U>(x), math::bit_cast<U>(y))));
    }
}

template <class T, class UnFn>
raze_nodiscard raze_always_inline constexpr T apply_scalar_bitwise_unary(T x, UnFn fn) noexcept {
    if constexpr (std::same_as<T, bool>) {
        return !x;
    }
    else {
        using U = typename IntegerForSizeof<T>::Unsigned;
        return math::bit_cast<T>(static_cast<U>(fn(math::bit_cast<U>(x))));
    }
}

template <u8 Op, class T>
raze_nodiscard raze_always_inline constexpr T apply_scalar_ternarylogic(T x, T y, T z) noexcept {
    if constexpr (std::same_as<T, bool>) {
        return ((Op >> ((static_cast<int>(x) << 2) | (static_cast<int>(y) << 1) | static_cast<int>(z))) & 1) != 0;
    }
    else {
        using U = typename IntegerForSizeof<T>::Unsigned;
        const U ax = math::bit_cast<U>(x);
        const U ay = math::bit_cast<U>(y);
        const U az = math::bit_cast<U>(z);
        U acc = 0;
        if constexpr ((Op & 0x01u) != 0) acc |= static_cast<U>(~ax & ~ay & ~az);
        if constexpr ((Op & 0x02u) != 0) acc |= static_cast<U>(~ax & ~ay &  az);
        if constexpr ((Op & 0x04u) != 0) acc |= static_cast<U>(~ax &  ay & ~az);
        if constexpr ((Op & 0x08u) != 0) acc |= static_cast<U>(~ax &  ay &  az);
        if constexpr ((Op & 0x10u) != 0) acc |= static_cast<U>( ax & ~ay & ~az);
        if constexpr ((Op & 0x20u) != 0) acc |= static_cast<U>( ax & ~ay &  az);
        if constexpr ((Op & 0x40u) != 0) acc |= static_cast<U>( ax &  ay & ~az);
        if constexpr ((Op & 0x80u) != 0) acc |= static_cast<U>( ax &  ay &  az);
        return math::bit_cast<T>(acc);
    }
}

template <sizetype I, class Arg>
raze_always_inline constexpr decltype(auto) __chunk_arg(Arg&& arg) noexcept {
    if constexpr (meta::tuple_like<Arg>) {
        using std::get;
        return ustorage(get<I>(std::forward<Arg>(arg)));
    }
    else {
        return std::forward<Arg>(arg);
    }
}

template <class Ret, class DstChunk, class Kernel, class ... Args>
raze_always_inline decltype(auto) __invoke_chunk_kernel(Kernel&& kernel, Args&& ... args) noexcept {
    constexpr auto isa = Ret::abi_type::isa;
    using value_t = typename Ret::value_type;

    if constexpr (requires { kernel.template operator() < DstChunk > (std::forward<Args>(args)...); }) {
        return kernel.template operator() < DstChunk > (std::forward<Args>(args)...);
    }
    else if constexpr (requires { kernel.template operator() < isa, value_t > (std::forward<Args>(args)...); }) {
        return kernel.template operator() < isa, value_t > (std::forward<Args>(args)...);
    }
    else {
        return std::forward<Kernel>(kernel)(std::forward<Args>(args)...);
    }
}

template <class Ret, class Opts, class Kernel, class ... Args>
raze_nodiscard raze_always_inline Ret __eval_chunks(Opts opts, Kernel&& kernel, const Args& ... args) noexcept {
    using Options = std::remove_cvref_t<Opts>;
    using Mask = options::fetch_t<options::condition_key, Options>;

    Ret result;

    auto run = [&] <class ... Extra> (const Extra& ... extra) raze_always_inline_lambda {
        meta::for_each_index([&] <sizetype I, class DstChunk> (meta::index_t<I>, DstChunk & dst) raze_always_inline_lambda {
            assign_chunk(dst, __invoke_chunk_kernel<Ret, DstChunk>(
                kernel, __chunk_arg<I>(args)..., __chunk_arg<I>(extra)...));
        }, result);
    };

    if constexpr (options::complete_mask<Mask>) {
        auto condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative) run(condition.mask(), condition.alternative());
        else run(condition.mask());
    }
    else run();

    return result;
}

template <class T> struct any_element : std::true_type {};
template <class T> struct integral_element : std::bool_constant<std::integral<T>> {};
template <class T> struct floating_element : std::bool_constant<std::floating_point<T>> {};

template <class V> using same_result = V;
template <class V> using mask_result = typename V::mask_type;

template <bool AllowMask, class ... Args>
struct __first_vector {
    using type = void;
};

template <bool AllowMask, class Head, class ... Tail>
struct __first_vector<AllowMask, Head, Tail...> {
private:
    using clean_t = std::remove_cvref_t<Head>;
    static constexpr bool is_vec = AllowMask ? (simd_or_mask_type<clean_t> || vla_simd_or_mask_type<clean_t>) : (simd_type<clean_t> || vla_simd_type<clean_t>);
public:
    using type = std::conditional_t<is_vec, clean_t, typename __first_vector<AllowMask, Tail...>::type>;
};

template <bool AllowMask, class ... Args>
using __first_vector_t = typename __first_vector<AllowMask, Args...>::type;

template <class V>
struct __elem_value_type {
    using type = typename V::value_type;
};

template <vla_simd_or_mask_type V>
struct __elem_value_type<V> {
    using type = vla_value_type_t<V>;
};

template <class Arg, class V>
concept __compatible_op_arg = std::same_as<std::remove_cvref_t<Arg>, V> ||
    (simd_type<V> && std::convertible_to<std::remove_cvref_t<Arg>, typename V::value_type>) ||
    (simd_mask_type<V> && std::same_as<std::remove_cvref_t<Arg>, bool>) ||
    (vla_simd_type<V> && std::convertible_to<std::remove_cvref_t<Arg>, vla_value_type_t<V>>) ||
    (vla_mask_type<V> && std::same_as<std::remove_cvref_t<Arg>, bool>);

template <bool AllowMask, template <class> class ElemPred, class ... Args>
concept __valid_elementwise_args = (!std::is_void_v<__first_vector_t<AllowMask, Args...>>) &&
    ElemPred<typename __elem_value_type<__first_vector_t<AllowMask, Args...>>::type>::value &&
    (__compatible_op_arg<Args, __first_vector_t<AllowMask, Args...>> && ...);

template <class V, class Arg>
raze_always_inline decltype(auto) __normalize_arg(const Arg& arg) noexcept {
    if constexpr (std::same_as<std::remove_cvref_t<Arg>, V>) return arg;
    else if constexpr (vla_mask_type<V>) {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<V>>, u8, vla_value_type_t<V>>;
        return mask_broadcast_<target_isa(), 0, V, Elem>(arch_tag<target_isa()>, static_cast<bool>(arg));
    }
    else if constexpr (vla_simd_type<V>) {
        return broadcast_<target_isa(), V>(arch_tag<target_isa()>, static_cast<vla_value_type_t<V>>(arg));
    }
    else if constexpr (simd_mask_type<V>) return V(static_cast<bool>(arg));
    else return V(static_cast<typename V::value_type>(arg));
}

template <class K>
struct kernel_expr_op { using type = void; };

template <class K> requires requires { typename K::expr_op; }
struct kernel_expr_op<K> { using type = typename K::expr_op; };

template <class Kernel, sizetype Arity, template <class> class ResultOf = same_result,
    template <class> class ElemPred = any_element, bool AllowMask = false>
struct elementwise_factory {
    template <class Options>
    struct callable : options::conditional_callable<elementwise_factory::template callable, Options> {
        template <class ... Args>
         raze_nodiscard raze_always_inline auto operator()(const Args& ... args) const noexcept 
             requires((sizeof...(Args) == Arity) && __valid_elementwise_args<AllowMask, ElemPred, Args...>)
        {
            using V = __first_vector_t<AllowMask, Args...>;
            return options::dispatch_call(*this, __normalize_arg<V>(args)...);
        }

         using expr_op = typename kernel_expr_op<Kernel>::type;

         template <class ... Args>
             requires((sizeof...(Args) == Arity) && ::raze::meta::any_expr_node_v<Args...> &&
         !std::is_void_v<expr_op> &&
             !((::raze::vx::simd_or_mask_type<Args> || ::raze::vx::vla_simd_or_mask_type<Args>) || ...))
             raze_nodiscard raze_always_inline constexpr auto operator()(const Args& ... args) const noexcept {
             return ::raze::meta::make_expr<expr_op>(args...);
         }

        template <class Opts, class V, class ... Rest>
        static raze_always_inline auto deferred_call(Opts opts, const V& first, const Rest& ... rest) noexcept 
            requires((sizeof...(Rest) + 1 == Arity) && (std::same_as<V, Rest> && ...))
        {
            if constexpr (vla_simd_type<V> || vla_mask_type<V>) {
                using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<V>>, u8, vla_value_type_t<V>>;
                constexpr auto isa = target_isa();
                using Mask = options::fetch_t<options::condition_key, std::remove_cvref_t<Opts>>;
                if constexpr (options::complete_mask<Mask>) {
                    const auto& condition = opts[options::condition_key];
                    if constexpr (Mask::has_alternative && vla_simd_type<V>)
                        return Kernel{}.template operator()<isa, Elem>(first, rest..., condition.mask(), vla_cast_alt<V>(condition.alternative()));
                    else if constexpr (Mask::has_alternative)
                        return Kernel{}.template operator()<isa, Elem>(first, rest..., condition.mask(), vla_to_raw_mask(condition.alternative()));
                    else
                        return Kernel{}.template operator()<isa, Elem>(first, rest..., condition.mask());
                }
                else {
                    return Kernel{}.template operator()<isa, Elem>(first, rest...);
                }
            }
            else {
                return __eval_chunks<ResultOf<V>>(opts, Kernel{}, first, rest...);
            }
        }
    };
};

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_unary_op = options::functor<elementwise_factory<Kernel, 1, same_result, ElemPred, false>::template callable>;

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_binary_op = options::functor<elementwise_factory<Kernel, 2, same_result, ElemPred, false>::template callable>;

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_ternary_op = options::functor<elementwise_factory<Kernel, 3, same_result, ElemPred, false>::template callable>;

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_compare_op = options::functor<elementwise_factory<Kernel, 2, mask_result, ElemPred, false>::template callable>;

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_bitwise_unary_op = options::functor<elementwise_factory<Kernel, 1, same_result, ElemPred, true>::template callable>;

template <class Kernel, template <class> class ElemPred = any_element>
constexpr inline auto make_bitwise_binary_op = options::functor<elementwise_factory<Kernel, 2, same_result, ElemPred, true>::template callable>;

// Compact dispatch bases for configurable compare / arithmetic / bitwise ops.
#define __RAZE_ELEMWISE_LAZY_BINARY(OP_TYPE)                                              \
    using expr_op = OP_TYPE;                                                              \
    template <class A, class B>                                                           \
        requires (::raze::meta::any_expr_node_v<A, B> &&                                  \
                  !::raze::vx::simd_or_mask_type<A> && !::raze::vx::simd_or_mask_type<B> && \
                  !::raze::vx::vla_simd_or_mask_type<A> && !::raze::vx::vla_simd_or_mask_type<B>) \
    raze_nodiscard raze_always_inline constexpr auto operator()(                          \
        const A& x, const B& y) const noexcept                                            \
    {                                                                                     \
        return ::raze::meta::make_expr<expr_op>(x, y);                                    \
    }                                                                                     \
    template <class A, class B>                                                           \
        requires ((::raze::vx::vla_ref_type<A> || ::raze::vx::vla_ref_type<B>) &&         \
                  !::raze::meta::any_expr_node_v<A, B>)                                   \
    raze_nodiscard raze_always_inline auto operator()(                                    \
        const A& x, const B& y) const noexcept                                            \
    {                                                                                     \
        if constexpr (::raze::vx::is_rvv_vla_active_v) {                                  \
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;          \
            if constexpr (!::raze::options::complete_mask<::raze::options::fetch_t<::raze::options::condition_key, _raze_opts_t>>) {\
                const auto _raze_pg = ::raze::vx::vla_extract_pg(x, y);                   \
                if constexpr (requires { (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y)); })\
                    return (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y));\
            }                                                                             \
        }                                                                                 \
        return (*this)(::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y));             \
    }

template <template <class> class Self, class Kernel, class ExprOp, class Options>
struct compare_bin_base : options::conditional_callable<Self, Options> {
    __RAZE_ELEMWISE_LAZY_BINARY(ExprOp)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <class A, class B>
        requires (vla_simd_type<A> || vla_simd_type<B>)
    static raze_always_inline auto deferred_call(auto opts, const A& x, const B& y) noexcept {
        using V = std::conditional_t<vla_simd_type<A>, A, B>;
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            return Kernel{}.template operator()<isa, Elem>(x, y, opts[options::condition_key].mask());
        }
        else
            return Kernel{}.template operator()<isa, Elem>(x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, abi_t<V>>
        operator()(const V& x, const V& y) const noexcept
    {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type>
        operator()(const V& x, typename V::value_type y) const noexcept
    {
        return options::dispatch_call(*this, x, V(y));
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type>
        operator()(typename V::value_type x, const V& y) const noexcept
    {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        simd_mask<Value, Abi> r(uninitialized);
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = Kernel{}.template operator()<Abi::isa, Value>(ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            meta::for_each(chunk_op, r, x, y, opts[options::condition_key].mask());
        }
        else
            meta::for_each(chunk_op, r, x, y);
        return r;
    }
};

template <class Kernel, class Options, class DefaultOp>
struct __resolve_arith_expr_op { using type = DefaultOp; };

template <class Kernel, class Options, class DefaultOp>
    requires requires { typename Kernel::template expr_op_t<Options>; }
struct __resolve_arith_expr_op<Kernel, Options, DefaultOp> {
    using type = typename Kernel::template expr_op_t<Options>;
};

template <template <class> class Self, class Kernel, class ExprOp, class Options, class ... AllowedOptions>
struct arithmetic_bin_base : options::conditional_callable<Self, Options, AllowedOptions...> {
    using __resolved_expr_op = typename __resolve_arith_expr_op<Kernel, Options, ExprOp>::type;
    __RAZE_ELEMWISE_LAZY_BINARY(__resolved_expr_op)

    template <scalar_arithmetic_type A, scalar_arithmetic_type B>
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::common_type_t<A, B>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            if constexpr (requires { Kernel::template scalar<Options>(x, y); })
                return Kernel::template scalar<Options>(x, y);
            else
                return Kernel::scalar(x, y);
        });
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <class A, class B>
        requires (vla_simd_type<A> || vla_simd_type<B>)
    static raze_always_inline auto deferred_call(auto opts, const A& x, const B& y) noexcept {
        using V = std::conditional_t<vla_simd_type<A>, A, B>;
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        auto invoke = [&]<class ... Args>(Args&& ... args) raze_always_inline_lambda {
            if constexpr (requires { Kernel{}.template operator()<isa, Elem, Options>(std::forward<Args>(args)...); })
                return Kernel{}.template operator()<isa, Elem, Options>(std::forward<Args>(args)...);
            else
                return Kernel{}.template operator()<isa, Elem>(std::forward<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return invoke(x, y, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return invoke(x, y, condition.mask());
        }
        else {
            return invoke(x, y);
        }
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, typename V::value_type y) const noexcept {
        return options::dispatch_call(*this, x, V(y));
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(typename V::value_type x, const V& y) const noexcept {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r(uninitialized);
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (requires { Kernel{}.template operator()<Abi::isa, Value, Options>(ustorage<Args>(args)...); })
                chunk = Kernel{}.template operator()<Abi::isa, Value, Options>(ustorage<Args>(args)...);
            else
                chunk = Kernel{}.template operator()<Abi::isa, Value>(ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, x, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, x, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, x, y);
        }
        return r;
    }
};

template <template <class> class Self, class Kernel, class ExprOp, class Options>
struct bitwise_bin_base : options::conditional_callable<Self, Options> {
    __RAZE_ELEMWISE_LAZY_BINARY(ExprOp)

    template <scalar_bitwise_type A, scalar_bitwise_type B>
        requires (compatible_scalar_bitwise<A, B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::conditional_t<std::same_as<A, bool>, bool, std::common_type_t<A, B>>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_bitwise_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return apply_scalar_bitwise_bin(x, y, [](auto a, auto b) raze_always_inline_lambda { return Kernel::scalar(a, b); });
        });
    }

    template <vla_simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, vla_value_type_t<T> y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(vla_value_type_t<T> x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, bool y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, x, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, y));
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(bool x, const T& y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, x), y);
    }

    template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
        requires (vla_pred_type<A> || vla_pred_type<B>) && (!vla_mask_type<A> || !vla_mask_type<B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        return options::dispatch_call(*this, vla_to_raw_mask(x), vla_to_raw_mask(y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(const P& x, bool y) const noexcept {
        const auto m = vla_to_raw_mask(x);
        return options::dispatch_call(*this, m, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(bool x, const P& y) const noexcept {
        const auto m = vla_to_raw_mask(y);
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, x), m);
    }

    template <class A, class B>
        requires ((vla_simd_or_mask_type<A> || vla_simd_or_mask_type<B>) &&
                  !(simd_or_mask_type<A> || simd_or_mask_type<B>))
    static raze_always_inline auto deferred_call(auto opts, const A& x, const B& y) noexcept {
        using T = std::conditional_t<vla_simd_or_mask_type<A>, A, B>;
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (vla_mask_type<T>) {
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                using CondT = std::remove_cvref_t<decltype(condition.mask())>;
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>,
                    std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
                if constexpr (Mask::has_alternative)
                    return Kernel::template mask<isa, Elem>(x, y, condition.mask(), vla_cast_mask_alt<T, Elem>(condition.alternative()));
                else
                    return Kernel::template mask<isa, Elem>(x, y, condition.mask());
            }
            else {
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>, u8>;
                return Kernel::template mask<isa, Elem>(x, y);
            }
        }
        else {
            using Elem = vla_value_type_t<T>;
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return Kernel::template vec<isa, Elem>(x, y, condition.mask(), vla_cast_alt<T>(condition.alternative()));
                else
                    return Kernel::template vec<isa, Elem>(x, y, condition.mask());
            }
            else {
                return Kernel::template vec<isa, Elem>(x, y);
            }
        }
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, typename T::value_type y) const noexcept {
        return options::dispatch_call(*this, x, T(y));
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(typename T::value_type x, const T& y) const noexcept {
        return options::dispatch_call(*this, T(x), y);
    }

    template <simd_or_mask_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x, const T& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;
        T r = x;
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (simd_mask_type<T>) chunk = Kernel::template mask<Abi::isa, Value>(ustorage(chunk), ustorage<Args>(args)...);
            else chunk = Kernel::template vec<Abi::isa, Value>(ustorage(chunk), ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y);
        }
        return r;
    }
};

__RAZE_VX_NAMESPACE_END
#endif
