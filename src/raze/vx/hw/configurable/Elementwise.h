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

__RAZE_VX_NAMESPACE_END
#endif
