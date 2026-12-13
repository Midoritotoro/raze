#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Reverse.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Reverse.h>
#include <src/raze/vx/hw/ppc/shuffle/Reverse.h>
#include <src/raze/vx/hw/riscv/shuffle/Reverse.h>
#include <src/raze/vx/hw/wasm/shuffle/Reverse.h>
#include <src/raze/vx/hw/x86/shuffle/Reverse.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_reverse_t: options::conditional_callable<configurable_reverse_t, Options> {
    RAZE_LAZY_UNARY_OP(reverse_op)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_simd_type V>
    raze_nodiscard static raze_always_inline V deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
        return reverse_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    raze_nodiscard static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
        return reverse_(arch_tag<abi_t<V>::isa>, x, make_reversed_pattern<V>{});
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Reverses the order of elements in a SIMD vector.
 *
 * Returns a vector of type `V` where the lanes are ordered in reverse (i.e., lane `0` receives
 * the value of lane `V::size() - 1`, lane `1` receives `V::size() - 2`, and so on).
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * V operator()(const V& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector to reverse.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with the elements in reverse order.
*/
constexpr inline auto reverse = options::functor<configurable_reverse_t>;

__RAZE_VX_NAMESPACE_END
#endif
