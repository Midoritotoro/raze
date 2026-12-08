#ifndef RAZE_GUARD_SRC_RAZE_MATH_MATHDISPATCH_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MATHDISPATCH_H_
#include <raze/math/BitCast.h>
#include <raze/vx/Simd.h>
#include <src/raze/vx/hw/vla/VlaMathOps.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>
#include <cmath>
#include <concepts>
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

template <class Kernel, class Options>
consteval bool kernel_vla_raw() noexcept {
    if constexpr (requires { Kernel::template vla_raw_v<Options>; })
        return Kernel::template vla_raw_v<Options>;
    else
        return false;
}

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

        template <vx::vla_fp_simd_type V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <vx::vla_fp_simd_type V>
        static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
            return vx::vla_apply_fp_val<Kernel::vla_op, kernel_vla_raw<Kernel, Options>(), Options>(opts, x);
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

        template <vx::vla_fp_simd_type V>
        raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <vx::vla_fp_simd_type V>
            requires (__no_mask_alternative<Options>)
        static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
            return vx::vla_apply_fp_pred<Kernel::vla_op, Options>(opts, x);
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
