#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_MASK_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_MASK_H_
#include <src/raze/vx/Storage.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskBroadcast.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/LoadMask.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/StoreMask.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskBroadcast.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/LoadMask.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/StoreMask.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/MaskBroadcast.h>
#  include <src/raze/vx/hw/ppc/mask/operations/LoadMask.h>
#  include <src/raze/vx/hw/ppc/mask/operations/StoreMask.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/MaskBroadcast.h>
#  include <src/raze/vx/hw/riscv/mask/operations/LoadMask.h>
#  include <src/raze/vx/hw/riscv/mask/operations/StoreMask.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/MaskBroadcast.h>
#  include <src/raze/vx/hw/wasm/mask/operations/LoadMask.h>
#  include <src/raze/vx/hw/wasm/mask/operations/StoreMask.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/MaskBroadcast.h>
#  include <src/raze/vx/hw/x86/mask/operations/LoadMask.h>
#  include <src/raze/vx/hw/x86/mask/operations/StoreMask.h>
#endif
#include <src/raze/vx/hw/configurable/bitwise/And.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/bitwise/Xor.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/traits/IteratorCheck.h>
#include <src/raze/vx/reference/SimdMaskReference.h>
#include <src/raze/utility/UninitializedTag.h>
#include <iosfwd>


__RAZE_VX_NAMESPACE_BEGIN

/**
 * @class simd_mask
 * @brief A fixed-size SIMD mask with ISA/ABI-aware backend dispatch.
 *
 * `simd_mask<T, Abi>` is the mask counterpart of `raze::vx::simd<T, Abi>`.
 * It has the same lane count as `simd<T, Abi>` and is used as the operand
 * type for masked overloads of vector primitives and algorithms, e.g.:
 *
 * ```cpp
 * auto m = (a < b);                 // simd_mask
 * auto r = raze::vx::add[m](a, b);  // masked add
 * ```
 *
 * A mask stores one boolean per lane. The in-register representation is
 * ABI-dependent (byte masks on SSE/AVX2, `k`-registers on AVX-512), but the
 * public interface is uniform and lane-indexed.
 *
 * ### Key characteristics
 * - Same lane count as the corresponding `simd<T, Abi>` (`size()`).
 * - **Default-constructs to all-false**, unlike `simd` which leaves lanes
 *   uninitialized. Use `simd_mask(uninitialized)` to skip initialization.
 * - Boolean operations (`&`, `|`, `^`, `!`) and comparisons (`==`, `!=`)
 *   operate element-wise and return `simd_mask`, not `bool`.
 *
 * ### Template parameters
 * @tparam T    The scalar element type of the paired `simd`.
 * @tparam Abi  ABI descriptor; must match the paired `simd<T, Abi>`.
 *
 * ### Type aliases
 * - `value_type`, `element_type` — `T`.
 * - `abi_type`                   — the `Abi` descriptor.
 * - `storage_type`               — low-level mask storage for the active ABI.
 * - `reference_type`             — proxy reference used by mutable `operator[]`.
*/
template <class T, class Abi>
class simd_mask : public mask_storage<T, Abi> {
	static_assert(traits::is_vector_type_supported_v<T>);
public:
	using storage_type = mask_storage<T, Abi>;
	using element_type = T;
	using reference_type = simd_mask_reference<simd_mask>;
	using value_type = T;
	using abi_type = Abi;

	raze_always_inline simd_mask() noexcept {
		meta::for_each([] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
			chunk = mask_zero_<abi_type::isa, typename Chunk::unwrapped_type>(arch_tag<abi_type::isa>);
		}, static_cast<storage_type&>(*this));
	}

	simd_mask(const simd_mask&) = default;
	simd_mask(simd_mask&&) = default;
	~simd_mask() = default;

	raze_always_inline simd_mask& operator=(const simd_mask& other) noexcept = default;
	raze_always_inline simd_mask& operator=(simd_mask&&) noexcept = default;

	raze_always_inline simd_mask(uninitialized_tag) noexcept {}
	
	/**
	 * @brief Constructs a mask with every lane set to `v`.
	 *
	 * @param v  Value broadcast to all lanes.
	*/
	raze_no_stack_protector raze_always_inline explicit simd_mask(bool v) noexcept {
		meta::for_each([v] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
			chunk = mask_broadcast_<abi_type::isa, Chunk::size, typename Chunk::unwrapped_type, value_type>(arch_tag<abi_type::isa>, v);
		}, static_cast<storage_type&>(*this));
	}

	/**
	 * @brief Constructs a mask by copying lane values from an iterator range.
	 *
	 * Equivalent to default-constructing and then calling `copy_from(it, policy)`.
	 * Reads exactly `size()` elements from `it`.
	 *
	 * @tparam FwdIt   Forward iterator; `std::iter_value_t<FwdIt>` must be
	 *                 convertible to `bool`.
	 * @tparam Policy  Access policy; defaults to `unaligned_policy`.
	 * @param it       Iterator to the first lane value.
	 * @param policy   Access policy forwarded to `copy_from`.
	*/
	template <std::forward_iterator FwdIt, class Policy = unaligned_policy>
	raze_no_stack_protector raze_always_inline simd_mask(FwdIt it, Policy policy = {}) noexcept {
		copy_from(it, policy);
	}

	/**
	 * @brief Overwrites every lane of `*this` from an iterator range.
	 *
	 * Reads exactly `size()` elements starting at `it` and stores them lane-wise.
	 *
	 * @tparam FwdIt   Forward iterator; `std::iter_value_t<FwdIt>` must be
	 *                 convertible to `bool`.
	 * @tparam Policy  Access policy; defaults to `unaligned_policy`. Forwarded to
	 *                 `load_mask_` on the fast path; ignored on the fallback.
	 * @param it       Iterator to the first lane value.
	 * @param policy   Access policy.
	*/
	template <std::forward_iterator FwdIt, class Policy = unaligned_policy>
	raze_no_stack_protector raze_always_inline void copy_from(FwdIt it, Policy policy = {}) noexcept
		requires(std::convertible_to<std::iter_value_t<FwdIt>, bool>)
	{
		using Unwrapped = traits::unwrapped_iterator_type<FwdIt>;
		using Value = std::iter_value_t<Unwrapped>;

		if constexpr (std::contiguous_iterator<Unwrapped> && std::same_as<std::remove_cv_t<Value>, bool>) {
			auto current = reinterpret_cast<const bool*>(std::to_address(it));

			meta::for_each([&] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
				chunk = load_mask_<abi_type::isa, Chunk::size, typename Chunk::unwrapped_type, value_type>(arch_tag<abi_type::isa>, current, policy);
				current += Chunk::size;
			}, static_cast<storage_type&>(*this));
		}
		else {
			for (auto i = 0; i < size(); ++i)
				__insert(i, static_cast<bool>(*it++));
		}
	}

	/**
	 * @brief Writes every lane of `*this` to an output iterator range.
	 *
	 * Writes exactly `size()` boolean values starting at `out`.
	 *
	 * @tparam OutIt   Output iterator.
	 * @tparam Policy  Access policy; defaults to `unaligned_policy`. 
	 * @param out      Output iterator to the first destination slot.
	 * @param policy   Access policy.
	*/
	template <class OutIt, class Policy = unaligned_policy>
	raze_always_inline void copy_to(OutIt out, Policy policy = {}) const noexcept {
		using Unwrapped = traits::unwrapped_iterator_type<OutIt>;

		if constexpr (std::contiguous_iterator<Unwrapped>) {
			using Value = std::iter_value_t<Unwrapped>;
			if constexpr (std::same_as<std::remove_cv_t<Value>, bool>) {
				auto current = reinterpret_cast<bool*>(std::to_address(out));

				meta::for_each([&current, policy] <class Chunk> (const Chunk& chunk) raze_always_inline_lambda {
					store_mask_<abi_type::isa, Chunk::size, value_type>(arch_tag<abi_type::isa>, current, chunk.data(), policy);
					current += Chunk::size;
				}, static_cast<const storage_type&>(*this));
				return;
			}
		}
		for (auto i = 0; i < size(); ++i)
			*out++ = __extract(i);
	}

	/**
	 * @brief Returns lane `i` as `bool` (runtime index, read-only).
	 *
	 * @param i  Lane index; must satisfy `0 <= i < size()`.
	 * @return `true` if lane `i` is set.
	 * 
	 * @note No bounds checking; out-of-range `i` is undefined behavior.
	*/
	raze_always_inline bool operator[](i32 i) const noexcept {
		return __extract(i);
	}

	/**
	 * @brief Returns a mutable proxy referring to lane `i` (runtime index).
	 *
	 * The proxy is a `simd_mask_reference<simd_mask>`; it supports `m[i] = true;`
	 * and read-through, but is not a `bool&`.
	 *
	 * @param i  Lane index; must satisfy `0 <= i < size()`.
	 * @return A proxy referring to lane `i` of `*this`.
	 *
	 * @note No bounds checking; out-of-range `i` is undefined behavior.
	*/
	raze_always_inline auto operator[](i32 i) noexcept {
		return reference_type(*this, i);
	}

	/**
	 * @brief Returns the number of lanes (`= Abi::size`).
	 *
	 * Matches the lane count of the paired `simd<T, Abi>`.
	*/
	raze_nodiscard raze_always_inline static constexpr auto size() noexcept {
		return abi_type::size;
	}
	
	/**
	 * @brief Element-wise bitwise AND.
	 * @return Mask with lane `i` set if `x[i] && y[i]`.
	*/
	friend raze_always_inline simd_mask operator&(const simd_mask& x, const simd_mask& y) noexcept {
		return bit_and(x, y);
	}

	/**
	 * @brief Element-wise bitwise OR.
	 * @return Mask with lane `i` set if `x[i] || y[i]`.
	*/
	friend raze_always_inline simd_mask operator|(const simd_mask& x, const simd_mask& y) noexcept {
		return bit_or(x, y);
	}
	
	/**
	 * @brief Element-wise bitwise XOR.
	 * @return Mask with lane `i` set if `x[i] != y[i]`.
	*/
	friend raze_always_inline simd_mask operator^(const simd_mask& x, const simd_mask& y) noexcept {
		return bit_xor(x, y);
	}

	/**
	 * @brief Element-wise logical OR; boolean-friendly alias for `operator|`.
	 *
	 * For every lane `i`, the result lane is `x[i] || y[i]`. Because each lane
	 * of `simd_mask` is a boolean, the result is bit-identical to `x | y`. 
	 *
	 * @param x  Left mask operand.
	 * @param y  Right mask operand.
	 * @return `simd_mask` with lane `i` set if `x[i] || y[i]`.
	 *
	 * @code
	 * simd_mask either = (a < b) || (c < d);
	 * @endcode
	*/
	friend raze_always_inline simd_mask operator||(const simd_mask& x, const simd_mask& y) noexcept {
		return x | y;
	}

	/**
	 * @brief Element-wise logical AND; boolean-friendly alias for `operator&`.
	 *
	 * For every lane `i`, the result lane is `x[i] && y[i]`. Because each lane
	 * of `simd_mask` is a boolean, the result is
	 * bit-identical to `x & y`.
	 *
	 * @param x  Left mask operand.
	 * @param y  Right mask operand.
	 * @return `simd_mask` with lane `i` set if `x[i] && y[i]`.
	 *
	 * @code
	 * simd_mask both = (a < b) && (c < d);
	 * @endcode
	*/
	friend raze_always_inline simd_mask operator&&(const simd_mask& x, const simd_mask& y) noexcept {
		return x & y;
	}

	/**
	 * @brief In-place element-wise AND.
	 * Equivalent to `*this = *this & other`.
	 * @return Reference to `*this`.
	*/
	raze_always_inline simd_mask& operator&=(const simd_mask& other) noexcept {
		return *this = (*this & other);
	}

	/**
	 * @brief In-place element-wise OR.
	 * Equivalent to `*this = *this | other`.
	 * @return Reference to `*this`.
	*/
	raze_always_inline simd_mask& operator|=(const simd_mask& other) noexcept {
		return *this = (*this | other);
	}

	/**
	 * @brief In-place element-wise XOR.
	 * Equivalent to `*this = *this ^ other`.
	 * @return Reference to `*this`.
	*/
	raze_always_inline simd_mask& operator^=(const simd_mask& other) noexcept {
		return *this = (*this ^ other);
	}

	/**
	 * @brief Element-wise logical NOT.
	 * @return Mask with lane `i` set if `(*this)[i]` is `false`.
	 *
	 * @code
	 * simd_mask m = (a < b);
	 * simd_mask n = !m;   // lanes where a >= b
	 * @endcode
	*/
	raze_always_inline simd_mask operator!() const noexcept {
		return bit_not(*this);
	}

	raze_always_inline simd_mask operator~() const noexcept {
		return !(*this);
	}

	/**
	 * @brief Element-wise mask inequality.
	 *
	 * Returns a mask whose lane `i` is set if `x[i] != y[i]`, i.e. the lanes
	 * where the two masks disagree.
	 *
	 * @return Mask of lanes where `x` and `y` differ.
	*/
	friend raze_always_inline simd_mask operator!=(const simd_mask& x, const simd_mask& y) noexcept {
		return bit_xor(x, y);
	}

	/**
	 * @brief Element-wise mask equality.
	 *
	 * Returns a mask whose lane `i` is set if `x[i] == y[i]`, i.e. the lanes
	 * where the two masks agree.
	 *
	 * @return Mask of lanes where `x` and `y` are equal.
	*/
	friend raze_always_inline simd_mask operator==(const simd_mask& x, const simd_mask& y) noexcept {
		return !(x != y);
	}

	/**
	 * @brief Streams the mask lanes formatted as `[m0, m1, ...]`.
	 *
	 * Respects stream formatting flags such as `std::boolalpha` / `std::noboolalpha`.
	 *
	 * @param os  Output stream to write to.
	 * @param m   Mask to print.
	 * @return Reference to `os`.
	*/
	template <class CharT, class Traits>
	friend std::basic_ostream<CharT, Traits>& operator<<(
		std::basic_ostream<CharT, Traits>& os, const simd_mask& m)
	{
		os.put(os.widen('['));
		for (i32 i = 0; i < static_cast<i32>(size()); ++i) {
			if (i > 0) {
				os.put(os.widen(','));
				os.put(os.widen(' '));
			}
			os << m[i];
		}
		os.put(os.widen(']'));
		return os;
	}

	raze_nodiscard raze_always_inline static constexpr bool is_native() noexcept {
		return storage_type::is_native();
	}

	raze_always_inline void __insert(i32 i, bool v) noexcept {
		storage_type::insert(i, v);
	}

	raze_nodiscard raze_always_inline bool __extract(i32 i) const noexcept {
		return storage_type::extract(i);
	}
};

__RAZE_VX_NAMESPACE_END

template <class T, class Abi>
struct std::tuple_size<__RAZE_VX_NS::simd_mask<T, Abi>> :
    std::tuple_size<typename __RAZE_VX_NS::simd_mask<T, Abi>::storage_type>
{};

template <std::size_t I, class T, class Abi>
    requires (I < std::tuple_size_v<typename __RAZE_VX_NS::simd_mask<T, Abi>::storage_type>)
struct std::tuple_element<I, __RAZE_VX_NS::simd_mask<T, Abi>> :
    std::tuple_element<I, typename __RAZE_VX_NS::simd_mask<T, Abi>::storage_type>
{};

/**
 * @page mask_semantics Mask semantics in `raze::vx`
 *
 * Configurable primitives in `raze::vx` (`add`, `sub`, `mul`, `broadcast`,
 * `select`, `load`, `store`, etc.) and `raze::math` accept both **per-lane vector masks**
 * and **scalar `bool` conditions** through `operator[]`.
 *
 * @see @ref raze_options
 * @see @ref raze_vx_options
 *
 * ---
 *
 * @section mask_call_forms Call Forms
 *
 * #### 1. Per-lane vector masks (`simd_mask` / VLA predicates)
 *
 * ```cpp
 * op(...);                  // (1) unmasked
 * op[m](...);               // (2) zero-masked (maskz)
 * op[m][src](...);          // (3) merge-masked (C++20 and C++23; mask precedes src)
 * op[m, src](...);          // (3') merge-masked (C++23)
 * op[src, m](...);          // (3'') merge-masked, any order (C++23)
 * op[options::or_(m, src)]; // (3''') explicit merge (C++20 and C++23)
 * ```
 *
 * - **Unmasked (1):** Every lane receives the operation result.
 * - **Zero-masked (2):** Lane `i` receives the operation result if `m[i]` is `true`, otherwise `0`.
 * - **Merge-masked (3)–(3'''):** Lane `i` receives the operation result if `m[i]` is `true`,
 *   otherwise `src[i]`. In `op[m][src]`, `m` must precede `src`; in C++23 bracket syntax
 *   (`[m, src]` / `[src, m]`), either order is accepted.
 *
 * #### 2. Scalar `bool` conditions (scalar calls)
 *
 * A runtime or `constexpr` `bool` predicate `cond` selects conditionally on scalar
 * overloads of configurable primitives:
 *
 * ```cpp
 * op[cond](...);            // (4) zero-conditional: returns op(...) if cond, else 0
 * op[cond][fallback](...);  // (5) merge-conditional (C++20/23): returns op(...) if cond, else fallback
 * op[cond, fallback](...);  // (5') merge-conditional (C++23; cond & fallback in either order)
 * ```
 *
 * @section mask_example Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 20, 30, 40};
 *     const V vsrc{99, 98, 97, 96};
 *     const auto mask = vx > 20; // [false, false, true, true]
 *
 *     std::cout << std::boolalpha;
 *     std::cout << "mask    : " << mask << '\n';
 *     std::cout << "unmasked: " << raze::vx::add(vx, 1) << '\n';
 *     std::cout << "maskz   : " << raze::vx::add[mask](vx, 1) << '\n';
 *     std::cout << "merged  : " << raze::vx::add[mask, vsrc](vx, 1) << '\n';
 *     std::cout << "scalar  : " << raze::vx::add[false](10, 5)
 *               << ", " << raze::vx::add[true, -1](10, 5)
 *               << ", " << raze::vx::add[false, -1](10, 5) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * mask    : [false, false, true, true]
 * unmasked: [11, 21, 31, 41]
 * maskz   : [0, 0, 31, 41]
 * merged  : [99, 98, 31, 41]
 * scalar  : 0, 15, -1
 * ```
*/
#endif
