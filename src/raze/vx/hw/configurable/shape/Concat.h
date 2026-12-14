#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHAPE_CONCAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHAPE_CONCAT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/x86/shape/Concat.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T, class ... Ts>
using concatenated_simd = simd<typename T::value_type, resize_abi_t<typename T::abi_type,
    abi_t<T>::size + (abi_t<Ts>::size + ...)>>;

template <class ... Ts> 
concept effective_concatenation_available = same_abi_isa<Ts...> && !has_any_scalar_chunks<Ts...>;

template <class Options>
struct configurable_concat_t: options::conditional_callable<configurable_concat_t, Options> {
    template <simd_type T, class ... Ts>
    raze_nodiscard raze_always_inline concatenated_simd<T, Ts...> operator()(
        const T& x, const Ts& ... xs) const noexcept
            requires(sizeof...(Ts) > 0 && (simd_type<Ts> && ...) && same_abi_isa<T, Ts...>
                && (std::same_as<typename T::value_type, typename Ts::value_type> && ...))
    {
        return options::dispatch_call(*this, x, xs...);
    }

    template <simd_type T, class ... Ts>
    static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const T& x, const Ts& ... xs) noexcept {
        using Concatenated = concatenated_simd<T, Ts...>;
        using Value = typename Concatenated::value_type;
        using Abi = typename Concatenated::abi_type;

        Concatenated r;
        
        Value arr[Abi::size];
        Value* ptr = arr;

        store(ptr, x);
        ptr += x.size();

        ([&]() raze_always_inline_lambda { store(ptr, xs); ptr += xs.size(); }(), ...);
        r = load<Concatenated>(arr);

        return r;
    }
};

/**
 * @ingroup raze_vx_shape
 * @memberof raze::vx
 * @hideinitializer
 * @brief Concatenates multiple SIMD vectors into a single larger SIMD vector.
 *
 * Combines the elements of two or more SIMD vectors end-to-end. All input vectors
 * must share the same element type and ABI ISA. The resulting vector
 * has a width equal to the sum of the input lane counts.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type T, class ... Ts>
 * concatenated_simd<T, Ts...> operator()(const T& x, const Ts& ... xs) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The first SIMD type.
 * - `Ts...` — The remaining SIMD types.
 *
 * ### Parameters
 * - `x` — The first SIMD vector.
 * - `xs...` — The remaining SIMD vectors to concatenate.
 *
 * ### Constraints
 * - `sizeof...(Ts) > 0` — At least two vectors must be provided.
 * - `(simd_type<Ts> && ...)` — All remaining arguments must satisfy `simd_type`.
 * - `same_abi_isa<T, Ts...>` — All input types must share the same ABI ISA.
 * - `(std::same_as<typename T::value_type, typename Ts::value_type> && ...)` — All input vectors must have the same element type.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A SIMD vector of type `concatenated_simd<T, Ts...>` containing the elements of the inputs
 * in the order they were passed.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<int, 4> a{1, 2, 3, 4};
 *     const std::array<int, 4> b{5, 6, 7, 8};
 *     const auto x = raze::vx::load<V>(a.data());
 *     const auto y = raze::vx::load<V>(b.data());
 *
 *     const auto r = raze::vx::concat(x, y);
 *     std::cout << "concat:";
 *     for (int i = 0; i < r.size(); ++i) std::cout << ' ' << r[i];
 *     std::cout << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * concat: 1 2 3 4 5 6 7 8
 * ```
 *
 * ### See also
 * - `raze::vx::split`
 * - `raze::vx::split_by`
*/
constexpr inline auto concat = options::functor<configurable_concat_t>;

__RAZE_VX_NAMESPACE_END
#endif
