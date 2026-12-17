#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_ALGOUNROLLER_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_ALGOUNROLLER_H_
#include <src/raze/algorithm/dispatch/SymmetricDriver.h>
#include <src/raze/algorithm/dispatch/BackwardDriver.h>
#include <src/raze/options/Unroller.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class F, class Tag>
concept algo_unroller_supported =
    std::same_as<Tag, vx::scalar_tag> ||
    symmetric_kernel_for<F, Tag> ||
    backward_kernel_for<F, Tag> ||
    requires(F& fn, sizetype n) { fn(Tag{ ::raze::uninitialized }, n); };

template <class Traits>
struct algo_unroller_t {
    template <class Tag>
    struct impl {
        constexpr impl() noexcept = default;
        constexpr ~impl() noexcept = default;

        template <class F>
        static consteval bool supports() noexcept {
            return algo_unroller_supported<F, Tag>;
        }

        template <class F>
        constexpr raze_always_inline auto operator()(sizetype aligned_size, sizetype tail_size, F& f) const
            requires(!std::same_as<Tag, vx::scalar_tag>)
        {
            if constexpr (symmetric_kernel_for<F, Tag>) {
                return algorithm::run_symmetric<Traits, Tag>(f);
            }
            else if constexpr (backward_kernel_for<F, Tag>) {
                return algorithm::run_backward<Traits, Tag>(f);
            }
            else {
                return typename options::unroller_t<Traits>::template impl<Tag>{}(aligned_size, tail_size, f);
            }
        }

        template <class F>
        constexpr raze_always_inline auto operator()(sizetype tail_size, F& f) const
            requires(!std::same_as<Tag, vx::scalar_tag>)
        {
            if constexpr (symmetric_kernel_for<F, Tag>) {
                f();
                if constexpr (requires { f.result(); }) return algorithm::kernel_result(f);
            }
            else if constexpr (backward_kernel_for<F, Tag>) {
                return algorithm::run_backward_tail<Tag>(tail_size, f);
            }
            else {
                return typename options::unroller_t<Traits>::template impl<Tag>{}(tail_size, f);
            }
        }

        template <class F>
        constexpr raze_always_inline auto operator()(F& f) const
            requires(std::same_as<Tag, vx::scalar_tag>)
        {
            return typename options::unroller_t<Traits>::template impl<vx::scalar_tag>{}(f);
        }
    };
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif

