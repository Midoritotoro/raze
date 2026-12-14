#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHAPE_SPLIT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHAPE_SPLIT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
using pair_type = std::pair<simd<typename V::value_type, resize_abi_t<abi_t<V>, V::size() / 2>>,
    simd<typename V::value_type, resize_abi_t<abi_t<V>, V::size() - (V::size() / 2)>>>;

template <class Options>
struct configurable_split_t : options::conditional_callable<configurable_split_t, Options> {
    template <simd_type V>
    raze_nodiscard raze_always_inline pair_type<V> operator()(const V& x) const noexcept
        requires(V::size() > 1)
    {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    static raze_always_inline pair_type<V> deferred_call(auto, const V& x) noexcept {
        using First = typename pair_type<V>::first_type;
        using Second = typename pair_type<V>::second_type;
        
        alignas(64) typename V::value_type arr[V::size()];
        vx::store[vx::aligned](arr, x);

        return { vx::load<First>[vx::aligned](arr), vx::load<Second>(arr + First::size()) };
    }
};

/**
 * @ingroup raze_vx_shape
 * @memberof raze::vx
 * @hideinitializer
 * @brief Splits a SIMD vector into two smaller SIMD vectors.
 *
 * Divides the input vector `x` into two halves and returns them as a `std::pair`.
 * If `V::size()` is odd, the first vector contains `V::size() / 2` elements,
 * and the second vector contains the remaining `V::size() - (V::size() / 2)` elements.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * pair_type<V> operator()(const V& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The source SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector to split.
 *
 * ### Constraints
 * - `V::size() > 1` — The input vector must contain at least two elements.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A `std::pair` containing two SIMD vectors (`pair_type<V>`). The sum of their lane counts equals `V::size()`.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * void print_vec(const char* label, const auto& v) {
 *     std::cout << label << ':';
 *     for (int i = 0; i < v.size(); ++i) std::cout << ' ' << v[i];
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<int, 4> a{10, 20, 30, 40};
 *     const auto x = raze::vx::load<V>(a.data());
 *     const auto [lo, hi] = raze::vx::split(x);
 *
 *     print_vec("lo", lo);
 *     print_vec("hi", hi);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * lo: 10 20
 * hi: 30 40
 * ```
 *
 * ### See also
 * - `raze::vx::split_by`
 * - `raze::vx::concat`
*/
constexpr inline auto split = options::functor<configurable_split_t>;

__RAZE_VX_NAMESPACE_END
#endif
