#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARCHTAG_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARCHTAG_H_
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/vx/Config.h>

__RAZE_VX_NAMESPACE_BEGIN

struct cpu_tag {};

struct x86_tag     : cpu_tag {};

struct arm_tag     : cpu_tag {};
struct armneon_tag : arm_tag {};
struct armsve_tag  : armneon_tag {};

struct ppc_tag     : cpu_tag {};
struct vmx_tag     : ppc_tag {};
struct vsx_tag     : vmx_tag {};

struct riscv_tag   : cpu_tag {};
struct wasm_tag    : cpu_tag {};

template <arch::ISA ISA>
consteval auto arch_tag_of() noexcept {
    if constexpr (arch::is_x86_isa<ISA>)
        return x86_tag{};
    else if constexpr (arch::is_arm_sve_isa<ISA>)
        return armsve_tag{};
    else if constexpr (arch::is_arm_neon_isa<ISA>)
        return armneon_tag{};
    else if constexpr (arch::is_ppc_vsx_isa<ISA>)
        return vsx_tag{};
    else if constexpr (arch::is_ppc_vmx_isa<ISA>)
        return vmx_tag{};
    else if constexpr (arch::is_riscv_isa<ISA>)
        return riscv_tag{};
    else if constexpr (arch::is_wasm_isa<ISA>)
        return wasm_tag{};
    else
        return cpu_tag{};
}

template <arch::ISA ISA>
using arch_tag_t = decltype(arch_tag_of<ISA>());

template <arch::ISA ISA>
constexpr inline arch_tag_t<ISA> arch_tag{};

__RAZE_VX_NAMESPACE_END
#endif
