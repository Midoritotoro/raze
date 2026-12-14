#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_ABI_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_ABI_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/vx/Config.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <type_traits>


__RAZE_VX_NAMESPACE_BEGIN

/**
 * @brief ABI descriptor enabling single-pass runtime ISA dispatch.
 *
 * @tparam ISA       Maximum instruction set architecture that the dispatcher is permitted to use.
 * @tparam Elements  Lane count for the maximum native register width of `ISA`.
 *
 * `runtime_abi` is used primarily by `raze::vx::dsimd` / `raze::vx::dmask` and
 * `SizedSimdDispatcher` when compiling with single-pass inline CPUID dispatch (most
 * notably MSVC), allowing a single binary to select SSE2, AVX2, or AVX-512 code paths
 * dynamically at runtime.
 *
 * On multi-target compilers (`GCC`, `Clang`, `Intel ICPX`, `Clang-CL`, `AOCC`), algorithms
 * replay target-attributed passes automatically via `multitarget_dispatcher` using
 * compile-time target ABIs per pass; explicit `runtime_abi` overrides are only needed for
 * single-pass dispatchers. See @ref dynamic_dispatch and @ref dispatch_compiler_model.
*/
template <arch::ISA	ISA, sizetype Elements>
struct runtime_abi {
	static constexpr auto dynamic = true;
	static constexpr auto size = Elements;
	static constexpr auto isa = ISA;
};

template <sizetype Elements>
struct fixed_abi {
	static constexpr auto dynamic = false;
	static constexpr auto size = Elements;
	static constexpr auto isa = target_isa();
};

using default_abi = fixed_abi<4>;

template <class Abi, sizetype Elements>
struct resize_abi {
	using type = std::conditional_t<Abi::dynamic, runtime_abi<Abi::isa, Elements>, fixed_abi<Elements>>;
};

template <class	Abi, sizetype Elements>
using resize_abi_t = typename resize_abi<Abi, Elements>::type;

template <arch::ISA ISA>
constexpr auto default_width = max_isa_width_v<ISA> != 0 ? max_isa_width_v<ISA> : 128;

template <class T>
constexpr auto native_size = (default_width<target_isa()> / 8) / sizeof(T);

template <arch::ISA ISA>
constexpr auto vector_default_size = default_width<ISA>;

template <class Type>
using native_abi = fixed_abi<native_size<Type>>;

__RAZE_VX_NAMESPACE_END
#endif
