#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ELEMENTWISE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ELEMENTWISE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/storage/ElementWise.h>
#include <src/raze/utility/UninitializedTag.h>
#include <src/raze/vx/hw/vla/VlaOps.h>


__RAZE_VX_NAMESPACE_BEGIN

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
    else if constexpr (vla_mask_type<V>) return vla_mask_broadcast<V>(static_cast<bool>(arg));
    else if constexpr (vla_simd_type<V>) return vla_broadcast<vla_value_type_t<V>>(static_cast<vla_value_type_t<V>>(arg));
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
            if constexpr (Arity == 2 && vla_simd_type<V> &&
                          std::same_as<typename kernel_expr_op<Kernel>::type, ::raze::meta::expr_ops::add_op> &&
                          !options::complete_mask<options::fetch_t<options::condition_key, Options>> &&
                          !(std::same_as<std::remove_cvref_t<Args>, V> && ...)) {
                auto fast_scalar = []<class A, class B>(const A& a, const B& b) raze_always_inline_lambda {
                    if constexpr (std::same_as<std::remove_cvref_t<A>, V>)
                        return vla_bin_vs<vla_bin_kind::add>(a, b);
                    else
                        return vla_bin_sv<vla_bin_kind::add>(a, b);
                };
                return fast_scalar(args...);
            }
            else {
                return options::dispatch_call(*this, __normalize_arg<V>(args)...);
            }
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
            if constexpr (vla_simd_type<V> && std::same_as<expr_op, ::raze::meta::expr_ops::add_op>) {
                return vla_apply_bin<vla_bin_kind::add, std::remove_cvref_t<Opts>>(opts, first, rest...);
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
