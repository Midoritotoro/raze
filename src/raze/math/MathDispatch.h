#ifndef RAZE_GUARD_SRC_RAZE_MATH_MATHDISPATCH_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MATHDISPATCH_H_
#include <raze/math/BitCast.h>
#include <raze/vx/Simd.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>
#include <cmath>
#include <concepts>
#include <cstdlib>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

template <std::floating_point T>
struct fp_bits;

template <std::floating_point T>
    requires (sizeof(T) == 4)
struct fp_bits<T> {
    using uint_type = u32;
    static constexpr u32 sign_mask = 0x80000000u;
    static constexpr u32 exp_mask = 0x7F800000u;
    static constexpr u32 abs_mask = 0x7FFFFFFFu;
    static constexpr int sign_shift = 31;

    raze_nodiscard static raze_always_inline constexpr u32 to_bits(T x) noexcept {
        return math::bit_cast<u32>(x);
    }

    raze_nodiscard static raze_always_inline constexpr u32 abs_bits(T x) noexcept {
        return math::bit_cast<u32>(x) & abs_mask;
    }
};

template <std::floating_point T>
    requires (sizeof(T) == 8)
struct fp_bits<T> {
    using uint_type = u64;
    static constexpr u64 sign_mask = 0x8000000000000000ull;
    static constexpr u64 exp_mask = 0x7FF0000000000000ull;
    static constexpr u64 abs_mask = 0x7FFFFFFFFFFFFFFFull;
    static constexpr int sign_shift = 63;

    raze_nodiscard static raze_always_inline constexpr u64 to_bits(T x) noexcept {
        return math::bit_cast<u64>(x);
    }

    raze_nodiscard static raze_always_inline constexpr u64 abs_bits(T x) noexcept {
        return math::bit_cast<u64>(x) & abs_mask;
    }
};

template <class Kernel, class Options>
struct math_expr_op_base {};

template <class Kernel, class Options>
    requires requires { typename Kernel::template expr_op_t<Options>; }
struct math_expr_op_base<Kernel, Options> {
    using expr_op = typename Kernel::template expr_op_t<Options>;
};

template <class Kernel, class ... AllowedOptions>
struct unary_fp_value_factory {
    template <class Options>
    struct callable
        : options::conditional_callable<unary_fp_value_factory::template callable, Options, AllowedOptions...>
        , math_expr_op_base<Kernel, Options>
    {
        template <::raze::meta::expr_node E>
            requires requires { typename math_expr_op_base<Kernel, Options>::expr_op; }
        raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
            return ::raze::meta::make_expr<typename math_expr_op_base<Kernel, Options>::expr_op>(x);
        }

        template <vx::vla_ref_type R>
        raze_nodiscard raze_always_inline auto operator()(const R& x) const noexcept {
            if constexpr (vx::is_rvv_vla_active_v) {
                using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
                if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                    const auto _raze_pg = vx::vla_extract_pg(x);
                    if constexpr (requires { (*this)[_raze_pg](x._raw); })
                        return (*this)[_raze_pg](x._raw);
                }
            }
            return (*this)(x._raw);
        }

        template <vx::vla_fp_simd_type V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <vx::vla_fp_simd_type V>
        static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = vx::vla_value_type_t<V>;
            constexpr auto isa = vx::target_isa();

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return Kernel::template apply_vec<isa, Value, Options>(x, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
                else
                    return Kernel::template apply_vec<isa, Value, Options>(x, condition.mask());
            }
            else {
                return Kernel::template apply_vec<isa, Value, Options>(x);
            }
        }

        template <vx::floating_point_simd V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <std::floating_point T>
        raze_nodiscard raze_always_inline constexpr T operator()(const T& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <std::floating_point T>
        static raze_always_inline constexpr T deferred_call(auto opts, const T& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;

            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];
                const auto mask = condition.mask();

                if constexpr (Mask::has_alternative)
                    return mask ? Kernel::template apply_scalar<Options>(x) : static_cast<T>(condition.alternative());
                else
                    return mask ? Kernel::template apply_scalar<Options>(x) : T(0);
            }
            else {
                return Kernel::template apply_scalar<Options>(x);
            }
        }

        template <vx::floating_point_simd V>
        static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;

            V r = x;

            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = Kernel::template apply_vec<Abi::isa, Value, Options>(vx::ustorage(chunk), vx::ustorage<Args>(args)...);
            };

            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];

                if constexpr (Mask::has_alternative)
                    meta::for_each(chunk_op, r, condition.mask(), condition.alternative());
                else
                    meta::for_each(chunk_op, r, condition.mask());
            }
            else {
                meta::for_each(chunk_op, r);
            }

            return r;
        }
    };
};

template <class Kernel, class ... AllowedOptions>
struct binary_fp_value_factory {
    template <class Options>
    struct callable
        : options::conditional_callable<binary_fp_value_factory::template callable, Options, AllowedOptions...>
        , math_expr_op_base<Kernel, Options>
    {
        template <class A, class B>
            requires (::raze::meta::any_expr_node_v<A, B> &&
                      requires { typename math_expr_op_base<Kernel, Options>::expr_op; } &&
                      !vx::floating_point_simd<A> && !vx::floating_point_simd<B> &&
                      !vx::vla_fp_simd_type<A> && !vx::vla_fp_simd_type<B>)
        raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
            return ::raze::meta::make_expr<typename math_expr_op_base<Kernel, Options>::expr_op>(x, y);
        }

        template <class A, class B>
            requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B>) && !::raze::meta::any_expr_node_v<A, B>)
        raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
            if constexpr (vx::is_rvv_vla_active_v) {
                using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
                if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                    const auto _raze_pg = vx::vla_extract_pg(x, y);
                    if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y)); })
                        return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y));
                }
            }
            return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(y));
        }

        template <class A, class B>
            requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
        raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
            using V = vx::__first_vector_t<false, A, B>;
            return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y));
        }

        template <std::floating_point T1, std::floating_point T2>
        raze_nodiscard raze_always_inline constexpr std::common_type_t<T1, T2>
            operator()(const T1& x, const T2& y) const noexcept
        {
            using T = std::common_type_t<T1, T2>;
            return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
        }

        template <std::floating_point T>
        static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];
                const auto mask = condition.mask();
                if constexpr (Mask::has_alternative)
                    return mask ? Kernel::template apply_scalar<Options>(x, y) : static_cast<T>(condition.alternative());
                else
                    return mask ? Kernel::template apply_scalar<Options>(x, y) : T(0);
            }
            else return Kernel::template apply_scalar<Options>(x, y);
        }

        template <vx::vla_fp_simd_type V>
        static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = vx::vla_value_type_t<V>;
            constexpr auto isa = vx::target_isa();
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return Kernel::template apply_vec<isa, Value, Options>(x, y, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
                else
                    return Kernel::template apply_vec<isa, Value, Options>(x, y, condition.mask());
            }
            else return Kernel::template apply_vec<isa, Value, Options>(x, y);
        }

        template <vx::floating_point_simd V>
        static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;
            V r = x;
            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = Kernel::template apply_vec<Abi::isa, Value, Options>(vx::ustorage(chunk), vx::ustorage<Args>(args)...);
            };
            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
                else
                    meta::for_each(chunk_op, r, y, condition.mask());
            }
            else meta::for_each(chunk_op, r, y);
            return r;
        }
    };
};

template <class Kernel, class ... AllowedOptions>
struct ternary_fp_value_factory {
    template <class Options>
    struct callable
        : options::conditional_callable<ternary_fp_value_factory::template callable, Options, AllowedOptions...>
        , math_expr_op_base<Kernel, Options>
    {
        template <class A, class B, class C>
            requires (::raze::meta::any_expr_node_v<A, B, C> &&
                      requires { typename math_expr_op_base<Kernel, Options>::expr_op; } &&
                      !vx::floating_point_simd<A> && !vx::floating_point_simd<B> && !vx::floating_point_simd<C> &&
                      !vx::vla_fp_simd_type<A> && !vx::vla_fp_simd_type<B> && !vx::vla_fp_simd_type<C>)
        raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y, const C& z) const noexcept {
            return ::raze::meta::make_expr<typename math_expr_op_base<Kernel, Options>::expr_op>(x, y, z);
        }

        template <class A, class B, class C>
            requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B> || vx::vla_ref_type<C>) && !::raze::meta::any_expr_node_v<A, B, C>)
        raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
            if constexpr (vx::is_rvv_vla_active_v) {
                using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
                if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                    const auto _raze_pg = vx::vla_extract_pg(x, y, z);
                    if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z)); })
                        return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
                }
            }
            return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
        }

        template <class A, class B, class C>
            requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B, C>)
        raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
            using V = vx::__first_vector_t<false, A, B, C>;
            return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y), vx::__normalize_arg<V>(z));
        }

        template <std::floating_point T1, std::floating_point T2, std::floating_point T3>
        raze_nodiscard raze_always_inline constexpr std::common_type_t<T1, T2, T3>
            operator()(const T1& x, const T2& y, const T3& z) const noexcept
        {
            using T = std::common_type_t<T1, T2, T3>;
            return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y), static_cast<T>(z));
        }

        template <std::floating_point T>
        static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y, const T& z) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];
                const auto mask = condition.mask();
                if constexpr (Mask::has_alternative)
                    return mask ? Kernel::template apply_scalar<Options>(x, y, z) : static_cast<T>(condition.alternative());
                else
                    return mask ? Kernel::template apply_scalar<Options>(x, y, z) : T(0);
            }
            else return Kernel::template apply_scalar<Options>(x, y, z);
        }

        template <vx::vla_fp_simd_type V>
        static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = vx::vla_value_type_t<V>;
            constexpr auto isa = vx::target_isa();
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return Kernel::template apply_vec<isa, Value, Options>(x, y, z, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
                else
                    return Kernel::template apply_vec<isa, Value, Options>(x, y, z, condition.mask());
            }
            else return Kernel::template apply_vec<isa, Value, Options>(x, y, z);
        }

        template <vx::floating_point_simd V>
        static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;
            V r = x;
            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = Kernel::template apply_vec<Abi::isa, Value, Options>(vx::ustorage(chunk), vx::ustorage<Args>(args)...);
            };
            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    meta::for_each(chunk_op, r, y, z, condition.mask(), condition.alternative());
                else
                    meta::for_each(chunk_op, r, y, z, condition.mask());
            }
            else meta::for_each(chunk_op, r, y, z);
            return r;
        }
    };
};

template <class Options>
concept __no_mask_alternative = (!options::complete_mask<options::fetch_t<options::condition_key, Options>>) ||
    (!options::fetch_t<options::condition_key, Options>::has_alternative);

template <class Kernel>
struct unary_fp_predicate_factory {
    template <class Options>
    struct callable
        : options::conditional_callable<unary_fp_predicate_factory::template callable, Options>
        , math_expr_op_base<Kernel, Options>
    {
        template <::raze::meta::expr_node E>
            requires requires { typename math_expr_op_base<Kernel, Options>::expr_op; }
        raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
            return ::raze::meta::make_expr<typename math_expr_op_base<Kernel, Options>::expr_op>(x);
        }

        template <vx::vla_ref_type R>
        raze_nodiscard raze_always_inline auto operator()(const R& x) const noexcept {
            if constexpr (vx::is_rvv_vla_active_v) {
                using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
                if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                    const auto _raze_pg = vx::vla_extract_pg(x);
                    if constexpr (requires { (*this)[_raze_pg](x._raw); })
                        return (*this)[_raze_pg](x._raw);
                }
            }
            return (*this)(x._raw);
        }

        template <vx::vla_fp_simd_type V>
        raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <vx::vla_fp_simd_type V>
            requires (__no_mask_alternative<Options>)
        static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = vx::vla_value_type_t<V>;
            constexpr auto isa = vx::target_isa();

            if constexpr (options::complete_mask<Mask>)
                return Kernel::template apply_vec<isa, Value>(x, opts[options::condition_key].mask());
            else
                return Kernel::template apply_vec<isa, Value>(x);
        }

        template <vx::floating_point_simd V>
        raze_nodiscard raze_always_inline vx::simd_mask<typename V::value_type, vx::abi_t<V>>
            operator()(const V& x) const noexcept
        {
            return options::dispatch_call(*this, x);
        }

        template <std::floating_point T>
        raze_nodiscard raze_always_inline constexpr bool operator()(const T& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <std::floating_point T>
            requires (__no_mask_alternative<Options>)
        static raze_always_inline constexpr bool deferred_call(auto opts, const T& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;

            if constexpr (options::complete_mask<Mask>)
                return opts[options::condition_key].mask() && Kernel::apply_scalar(x);
            else
                return Kernel::apply_scalar(x);
        }

        template <vx::floating_point_simd V>
            requires (__no_mask_alternative<Options>)
        static raze_always_inline vx::simd_mask<typename V::value_type, vx::abi_t<V>>
            deferred_call(auto opts, const V& x) noexcept
        {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;

            vx::simd_mask<Value, Abi> r(uninitialized);

            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = Kernel::template apply_vec<Abi::isa, Value>(vx::ustorage<Args>(args)...);
            };

            if constexpr (options::complete_mask<Mask>)
                meta::for_each(chunk_op, r, x, opts[options::condition_key].mask());
            else
                meta::for_each(chunk_op, r, x);

            return r;
        }
    };
};

__RAZE_MATH_NAMESPACE_END
#endif
