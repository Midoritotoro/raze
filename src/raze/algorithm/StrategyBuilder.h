#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_STRATEGYBUILDER_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/CompilerDetection.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

enum class strategy_mode : u8 {
    manual,
    autovec,
    scalar
};

template <strategy_mode GCC = strategy_mode::manual,
    strategy_mode Clang = strategy_mode::manual,
    strategy_mode MSVC = strategy_mode::manual,
    strategy_mode ICPX = strategy_mode::manual>
struct strategy {
    static constexpr strategy_mode gcc = GCC;
    static constexpr strategy_mode clang = Clang;
    static constexpr strategy_mode msvc = MSVC;
    static constexpr strategy_mode icpx = ICPX;

    static constexpr strategy_mode effective() noexcept {
#if defined(raze_cpp_icpx)
        return ICPX;
#elif defined(raze_cpp_clang)
        return Clang;
#elif defined(raze_cpp_gnu)
        return GCC;
#elif defined(raze_cpp_msvc)
        return MSVC;
#else
        return strategy_mode::manual;
#endif
    }

    static constexpr bool is_autovec() noexcept {
        return effective() == strategy_mode::autovec;
    }

    static constexpr bool is_scalar() noexcept {
        return effective() == strategy_mode::scalar;
    }

    static constexpr bool is_manual() noexcept {
        return effective() == strategy_mode::manual;
    }

    template <strategy_mode M>
    constexpr auto for_gcc() const noexcept {
        return strategy<M, Clang, MSVC, ICPX>{};
    }

    template <strategy_mode M>
    constexpr auto for_clang() const noexcept {
        return strategy<GCC, M, MSVC, ICPX>{};
    }

    template <strategy_mode M>
    constexpr auto for_msvc() const noexcept {
        return strategy<GCC, Clang, M, ICPX>{};
    }

    template <strategy_mode M>
    constexpr auto for_icpx() const noexcept {
        return strategy<GCC, Clang, MSVC, M>{};
    }

    template <strategy_mode M>
    constexpr auto for_all() const noexcept {
        return strategy<M, M, M, M>{};
    }
};

__RAZE_ALGORITHM_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
