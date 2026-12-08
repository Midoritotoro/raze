#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_CONDITIONALMEMACCESSNATIVE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_CONDITIONALMEMACCESSNATIVE_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>

__RAZE_VX_NAMESPACE_BEGIN

#if defined(raze_processor_x86)
  template <arch::ISA ISA, class T>
  concept native_conditional_memory_access = arithmetic_type<T> && ((has_avx<ISA> && sizeof(T) >= 4) || has_avx512bw<ISA>);
#elif defined(raze_processor_arm_64)
  template <arch::ISA ISA, class T>
  concept native_conditional_memory_access = arithmetic_type<T> && has_sve<ISA>;
#elif defined(raze_processor_riscv)
  template <arch::ISA ISA, class T>
  concept native_conditional_memory_access = arithmetic_type<T> && has_rvv<ISA>;
#else
  template <arch::ISA ISA, class T>
  concept native_conditional_memory_access = false;
#endif

__RAZE_VX_NAMESPACE_END
#endif
