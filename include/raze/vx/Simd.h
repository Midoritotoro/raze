#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_SIMD_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_SIMD_H_
#include <src/raze/vx/reference/SimdElementReference.h>
#include <raze/vx/Mask.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/arithmetic/Sub.h>
#include <src/raze/vx/hw/configurable/arithmetic/Mul.h>
#include <src/raze/vx/hw/configurable/arithmetic/Div.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rem.h>
#include <src/raze/vx/hw/configurable/arithmetic/Negate.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftRight.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftLeft.h>
#include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsGreater.h>
#include <src/raze/vx/hw/configurable/compare/IsGreaterEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsLess.h>
#include <src/raze/vx/hw/configurable/compare/IsLessEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsNotEqual.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <iosfwd>


raze_disable_warning_msvc(26495)


__RAZE_VX_NAMESPACE_BEGIN

template <class V, class L, class R>
concept correct_simd_binary_op = simd_type<V> &&
    ((std::same_as<std::remove_cvref_t<L>, V> && (
        std::convertible_to<std::remove_cvref_t<R>, typename V::value_type> ||
        std::same_as<std::remove_cvref_t<R>, V>)) ||
    (std::same_as<std::remove_cvref_t<R>, V> && (
        std::convertible_to<std::remove_cvref_t<L>, typename V::value_type> ||
        std::same_as<std::remove_cvref_t<L>, V>)));

/**
 * @class simd
 * @brief A fixed-size SIMD vector abstraction with ISA/ABI‑aware backend dispatch.
 *
 * The `simd` class provides a high-level, type-safe interface for performing
 * vectorized arithmetic, logical, comparison, and shift operations across
 * multiple hardware instruction sets (SSE2, SSE4.1, AVX2, AVX‑512, etc.).
 * It wraps architecture-specific intrinsic types and exposes a uniform API
 * that behaves consistently across all supported ABIs.
 *
 * ### Key characteristics
 * - Represents a vector of `value_type` elements stored in a native SIMD register.
 * - Preserves triviality (`std::is_trivial_v<simd> == true`) while supporting both
 *   scalar broadcast (`V{v}`) and per-lane brace initialization (`V{x, y, z, ...}`, zero-filling
 *   any trailing omitted lanes).
 * - All operations are performed element-wise.
 *
 * ### Template parameters
 * @tparam T    Scalar element type (e.g., `i32`, `f32`, `f64`).
 * @tparam Abi  ABI descriptor specifying ISA and register width (`fixed_abi`, `runtime_abi`, or `native_abi`).
*/

template <class T, class Abi>
class simd : public vector_storage<T, Abi> {
    static_assert(traits::is_vector_type_supported_v<std::decay_t<T>>, "Unsupported element type. ");
public:
    static constexpr auto isa = Abi::isa;
    static constexpr auto width = (Abi::size * sizeof(T) * 8);
    static constexpr auto has_scalar_chunks = []() consteval {
        using Tuple = typename vector_storage<T, Abi>::tuple_type;
        if constexpr (meta::size_v<Tuple> == 0)
            return false;
        else
            return !intrin_type<typename meta::element_t<meta::size_v<Tuple> - 1, Tuple>::unwrapped_type>;
    }();

    using storage_type  = vector_storage<T, Abi>;
    using reference     = simd_element_reference<simd>;
    using value_type    = T;
    using mask_type     = simd_mask<T, Abi>;
    using abi_type      = Abi;
 
    raze_no_stack_protector simd() noexcept = default;
    raze_no_stack_protector ~simd() noexcept = default;
    raze_no_stack_protector simd(const simd&) noexcept = default;
    raze_no_stack_protector simd(simd&&) noexcept = default;
    raze_no_stack_protector simd& operator=(const simd&) noexcept = default;
    raze_no_stack_protector simd& operator=(simd&&) noexcept = default;
    raze_no_stack_protector simd(uninitialized_tag) noexcept {}

    /**
     * @brief Constructs a SIMD vector by broadcasting a scalar value.
     *
     * @param v  The scalar value to broadcast into all lanes.
    */
    raze_no_stack_protector raze_always_inline explicit(false) simd(value_type v) noexcept
        : simd(broadcast<simd>(v))
    {}

    /**
     * @brief Constructs a SIMD vector from per-lane values (`{x, y, z, ...}`).
     *
     * Initializes lanes `0 .. 1 + sizeof...(Rest)` with the provided values converted
     * to `value_type`, and zero-initializes any remaining lanes up to `size()`.
     * Uses two leading parameters before the variadic pack so `2 <= arity <= size()`
     * is enforced structurally without breaking triviality (`std::is_trivial_v<simd> == true`)
     * or single-argument scalar broadcast (`simd(value_type)`).
     *
     * @tparam A0    First lane initializer type convertible to `value_type`.
     * @tparam A1    Second lane initializer type convertible to `value_type`.
     * @tparam Rest  Remaining lane initializer types convertible to `value_type`.
     * @param  a0    Value for lane `0`.
     * @param  a1    Value for lane `1`.
     * @param  rest  Values for lanes `2 .. size() - 1` (`sizeof...(Rest) + 2 <= size()`).
    */
    template <class A0, class A1, class... Rest>
        requires ((sizeof...(Rest) + 2 <= Abi::size) &&
                  std::convertible_to<A0, value_type> &&
                  std::convertible_to<A1, value_type> &&
                  (std::convertible_to<Rest, value_type> && ...))
    raze_no_stack_protector raze_always_inline explicit(false)
    simd(A0&& a0, A1&& a1, Rest&&... rest) noexcept
        : simd(__make_from_lanes(
            static_cast<value_type>(std::forward<A0>(a0)),
            static_cast<value_type>(std::forward<A1>(a1)),
            static_cast<value_type>(std::forward<Rest>(rest))...))
    {}

    raze_no_stack_protector raze_always_inline simd(const storage_type& s) noexcept :
        storage_type(s)
    {}

    /**
     * @brief Element-wise left shift.
     * @see raze::vx::bit_shl
     * @return The result of `bit_shl(x, shift)`.
    */
    raze_always_inline friend simd operator<<(const simd& x, u32 shift) noexcept {
        return bit_shl(x, shift);
    }

    /**
     * @brief Element-wise right shift.
     * @see raze::vx::bit_shr
     * @return The result of `bit_shr(x, shift)`.
    */
    raze_always_inline friend simd operator>>(const simd& x, u32 shift) noexcept {
        return bit_shr(x, shift);
    }

    /**
     * @brief Element-wise subtraction.
     * @see raze::vx::sub
     * @return The result of `sub(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator-(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return sub(x, y);
    }

    /**
     * @brief Element-wise addition.
     * @see raze::vx::add
     * @return The result of `add(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator+(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return add(x, y);
    }

    /**
     * @brief Element-wise multiplication.
     * @see raze::vx::mul
     * @return The result of `mul(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator*(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return mul(x, y);
    }

    /**
     * @brief Element-wise division.
     * @see raze::vx::div
     * @return The result of `div(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator/(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return div(x, y);
    }

    /**
     * @brief Element-wise remainder (modulo).
     * @see raze::vx::rem
     * @return The result of `rem(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator%(const L& x, const R& y) noexcept
        requires(std::integral<T> && correct_simd_binary_op<simd, L, R>)
    {
        return rem(x, y);
    }

    /**
     * @brief Element-wise bitwise AND.
     * @see raze::vx::bit_and
     * @return The result of `bit_and(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator&(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return bit_and(x, y);
    }

    /**
     * @brief Element-wise bitwise OR.
     * @see raze::vx::bit_or
     * @return The result of `bit_or(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator|(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return bit_or(x, y);
    }

    /**
     * @brief Element-wise bitwise XOR.
     * @see raze::vx::bit_xor
     * @return The result of `bit_xor(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator^(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return bit_xor(x, y);
    }

    /**
     * @brief Element-wise bitwise NOT.
     * @see raze::vx::bit_not
     * @return The result of `bit_not(*this)`.
    */
    raze_always_inline simd operator~() const noexcept {
        return bit_not(*this);
    }

    /**
     * @brief Element-wise bitwise NOT.
     * @see raze::vx::bit_not
     * @return The result of `bit_not(*this)`.
    */
    raze_always_inline simd operator!() const noexcept {
        return bit_not(*this);
    }

    /**
     * @brief Element-wise equality comparison.
     * @see raze::vx::is_equal
     * @return The result of `is_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator==(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_equal(x, y);
    }

    /**
     * @brief Element-wise inequality comparison.
     * @see raze::vx::is_not_equal
     * @return The result of `is_not_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator!=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_not_equal(x, y);
    }

    /**
     * @brief Element-wise less-than comparison.
     * @see raze::vx::is_less
     * @return The result of `is_less(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator<(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_less(x, y);
    }

    /**
     * @brief Element-wise less-or-equal comparison.
     * @see raze::vx::is_less_equal
     * @return The result of `is_less_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator<=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return is_less_equal(x, y);
    }

    /**
     * @brief Element-wise greater-than comparison.
     * @see raze::vx::is_greater
     * @return The result of `is_greater(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator>(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return is_greater(x, y);
    }

    /**
     * @brief Element-wise greater-or-equal comparison.
     * @see raze::vx::is_greater_equal
     * @return The result of `is_greater_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator>=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_greater_equal(x, y);
    }

    /**
     * @brief In-place element-wise right shift.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator>>=(u32 shift) noexcept {
        return *this = (*this >> shift);
    }

    /**
     * @brief In-place element-wise left shift.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator<<=(u32 shift) noexcept {
        return *this = (*this << shift);
    }

    /**
     * @brief In-place element-wise bitwise AND.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator&=(const simd& other) noexcept {
        return *this = (*this & other);
    }

    /**
     * @brief In-place element-wise bitwise OR.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator|=(const simd& other) noexcept {
        return *this = (*this | other);
    }

    /**
     * @brief In-place element-wise bitwise XOR.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator^=(const simd& other) noexcept {
        return *this = (*this ^ other);
    }

    /**
     * @brief In-place element-wise addition.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator+=(const simd& other) noexcept {
        return *this = (*this + other);
    }

    /**
     * @brief In-place element-wise subtraction.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator-=(const simd& other) noexcept {
        return *this = (*this - other);
    }

    /**
     * @brief In-place element-wise multiplication.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator*=(const simd& other) noexcept {
        return *this = (*this * other);
    }

    /**
     * @brief In-place element-wise division.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator/=(const simd& other) noexcept {
        return *this = (*this / other);
    }

    /**
     * @brief In-place element-wise remainder (modulo).
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator%=(const simd& other) noexcept
        requires(std::integral<T>)
    {
        return *this = (*this % other);
    }

    /**
     * @brief In-place element-wise remainder (modulo) with a scalar divisor.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator%=(value_type other) noexcept
        requires(std::integral<T>)
    {
        return *this = (*this % other);
    }

    /**
     * @brief Unary plus: returns a copy of `*this`.
     * @return A copy of `*this`.
    */
    raze_always_inline simd operator+() const noexcept {
        return *this;
    }

    /**
     * @brief Element-wise negation.
     * @see raze::vx::neg
     * @return The result of `neg(*this)`.
    */
    raze_always_inline simd operator-() const noexcept {
        return neg(*this);
    }

    /**
     * @brief Postfix increment: returns a copy, then adds 1 to every lane.
     * @return A copy of `*this` before the increment.
    */
    raze_nodiscard raze_always_inline simd operator++(int) noexcept {
        simd self = *this;
        *this += simd(1);
        return self;
    }
    
    /**
     * @brief Prefix increment: adds 1 to every lane, returns `*this`.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator++() noexcept {
        return *this += simd(1);
    }

    /**
     * @brief Postfix decrement: returns a copy, then subtracts 1 from every lane.
     * @return A copy of `*this` before the decrement.
    */
    raze_always_inline simd operator--(int) noexcept {
        simd self = *this;
        *this -= simd(1);
        return self;
    }

    /**
     * @brief Prefix decrement: subtracts 1 from every lane, returns `*this`.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator--() noexcept {
        return *this -= simd(1);
    }

    /**
     * @brief Returns the value of lane `i` (runtime index, read-only).
     *
     * @param i  Lane index; must satisfy `0 <= i < size()`.
     * @return The scalar value stored in lane `i`.
    */
    raze_nodiscard raze_always_inline T operator[](i32 i) const noexcept {
        return __extract(i);
    }

    /**
     * @brief Returns a mutable proxy referring to lane `i` (runtime index).
     *
     * @param i  Lane index; must satisfy `0 <= i < size()`.
     * @return A proxy referring to lane `i` of `*this`.
    */
    raze_nodiscard raze_always_inline reference operator[](i32 i) noexcept {
        return reference(*this, i);
    }

    /**
     * @brief Returns a mutable proxy referring to lane `I` (compile-time index).
     *
     * @tparam I  Compile-time lane index; must satisfy `0 <= I < size()`.
     * @return A proxy referring to lane `I` of `*this`.
    */
    template <sizetype I>
    raze_nodiscard raze_always_inline reference operator[](std::integral_constant<sizetype, I>) noexcept {
        return reference(*this, I);
    }

    /**
     * @brief Returns the value of lane `I` (compile-time index, read-only).
     *
     * @tparam I  Compile-time lane index; must satisfy `0 <= I < size()`.
     * @return The scalar value stored in lane `I`.
    */
    template <sizetype I>
    raze_nodiscard raze_always_inline T operator[](std::integral_constant<sizetype, I> i) const noexcept {
        return __extract(i);
    }

    raze_nodiscard static raze_always_inline constexpr i32 size() noexcept {
        return abi_type::size;
    }

    raze_nodiscard static raze_always_inline constexpr i32 length() noexcept {
        return size();
    }

    raze_nodiscard static constexpr bool is_native() noexcept {
        return storage_type::is_native();
    }

    /**
     * @brief Streams the vector lanes formatted as `[v0, v1, ...]`.
     *
     * Promotes 1-byte integer elements (`i8`, `u8`) to numeric values and respects
     * stream formatting flags (`std::hex`, `std::fixed`, `std::setprecision`, etc.).
     *
     * @param os  Output stream to write to.
     * @param v   Vector to print.
     * @return Reference to `os`.
    */
    template <class CharT, class Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(
        std::basic_ostream<CharT, Traits>& os, const simd& v)
    {
        os.put(os.widen('['));
        for (i32 i = 0; i < static_cast<i32>(size()); ++i) {
            if (i > 0) {
                os.put(os.widen(','));
                os.put(os.widen(' '));
            }
            if constexpr (sizeof(T) == 1 && std::integral<T>) os << +v[i];
            else os << v[i];
        }
        os.put(os.widen(']'));
        return os;
    }
private:
    template <class... Ts>
    raze_nodiscard static raze_always_inline simd __make_from_lanes(Ts... xs) noexcept {
        alignas(alignof(simd)) const value_type lanes[Abi::size]{ xs... };
        return load<simd>[aligned](lanes);
    }

    raze_always_inline void __insert(i32 position, value_type value) noexcept {
        storage_type::insert(position, value);
    }

    raze_nodiscard raze_always_inline T __extract(i32 i) const noexcept {
        return storage_type::extract(i);
    }

    template <sizetype I>
    raze_nodiscard raze_always_inline T __extract(std::integral_constant<sizetype, I> i) const noexcept {
        return storage_type::extract(i);
    }

    friend simd_element_reference<simd>;
};

template <arithmetic_type T, simd_type V>
using rebind_simd_width_t = simd<T, resize_abi_t<abi_t<V>, sizeof(V) / sizeof(T)>>;

template <arithmetic_type T, simd_type V>
using rebind_simd_lanes_t = simd<T, abi_t<V>>;

__RAZE_VX_NAMESPACE_END

/// @cond
template <class T, class Abi>
struct std::tuple_size<__RAZE_VX_NS::simd<T, Abi>> :
    std::tuple_size<typename __RAZE_VX_NS::simd<T, Abi>::storage_type>
{};

template <std::size_t I, class T, class Abi>
    requires (I < std::tuple_size_v<typename __RAZE_VX_NS::simd<T, Abi>::storage_type>)
struct std::tuple_element<I, __RAZE_VX_NS::simd<T, Abi>> :
    std::tuple_element<I, typename __RAZE_VX_NS::simd<T, Abi>::storage_type>
{};
/// @endcond
#endif
