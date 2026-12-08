#ifndef RAZE_GUARD_SRC_RAZE_MATH_RSQRT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_RSQRT_H_
#include <src/raze/math/MathDispatch.h>
#include <src/raze/math/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/ppc/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/riscv/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/wasm/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/x86/arithmetic/Rsqrt.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct rsqrt_kernel {
    static constexpr vx::vla_fp_val_op vla_op = vx::vla_fp_val_op::rsqrt;

    template <class Options>
    static constexpr bool vla_raw_v = Options::contains(raw);

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::rsqrt_op<Options::contains(raw)>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return static_cast<T>(T(1) / std::sqrt(x));
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::rsqrt_<ISA, Value, Options::contains(raw)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise reciprocal square root (`1 / sqrt(x)`) of a floating-point scalar or SIMD vector.
 *
 * By default computes full-precision `1 / sqrt(x)`. Attach `[raze::math::raw]` to use the fast hardware
 * approximation (`rsqrtps` / `rsqrt14ps` / `rsqrt14pd`) on SIMD vectors.
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * V operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * constexpr T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
*/
constexpr inline auto rsqrt = options::functor<unary_fp_value_factory<rsqrt_kernel, raw_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
