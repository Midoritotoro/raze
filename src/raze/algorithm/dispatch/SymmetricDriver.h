#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_SYMMETRICDRIVER_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_SYMMETRICDRIVER_H_
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/algorithm/dispatch/KernelTraits.h>
#include <src/raze/options/Unroller.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Kernel, class Tag>
concept symmetric_kernel_for = requires(Kernel& w, Tag tag, const typename Tag::value_type* p) {
    w.symmetric_bounds();
    w(symmetric_tag{}, tag, vx::load<Tag>(p));
};

template <class Traits, class Tag, class Kernel>
raze_always_inline decltype(auto) run_symmetric(Kernel& work) {
    auto [front_it, back_it] = work.symmetric_bounds();
    auto* front = algorithm::to_address(front_it);
    auto* back  = algorithm::to_address(back_it);

    using Elem = std::remove_cv_t<std::remove_pointer_t<decltype(front)>>;
    const sizetype step = vx::size<Tag>() * sizeof(Elem);
    const sizetype total_bytes = byte_length(front, back);
    const sizetype pairs = total_bytes / (2 * step);
    const auto tag = make_tag_arg<Tag>();

    options::unroller_t<Traits>::loop(pairs, [&] <sizetype N> (std::integral_constant<sizetype, N>) raze_always_inline_lambda {
        rewind_bytes(back, N * step);

        options::unroll_batched<N>(
            [front, step](auto i) raze_always_inline_lambda {
                return vx::load<Tag>(bytes_pointer_offset(front, i * step));
            },
            [back, step](auto i) raze_always_inline_lambda {
                return vx::load<Tag>(bytes_pointer_offset(back, (N - 1 - i) * step));
            },
            [front, step, &work, tag](auto i, auto&& v) raze_always_inline_lambda {
                vx::store(bytes_pointer_offset(front, i * step), work(symmetric_tag{}, tag, v));
            },
            [back, step, &work, tag](auto i, auto&& v) raze_always_inline_lambda {
                vx::store(bytes_pointer_offset(back, (N - 1 - i) * step), work(symmetric_tag{}, tag, v));
            });

        advance_bytes(front, N * step);
    });

    const sizetype rem = byte_length(front, back);
    if (rem == step) {
        vx::store(front, work(symmetric_tag{}, tag, vx::load<Tag>(front)));
        front = back;
    }
    else if (rem > step) {
        const auto vf = vx::load<Tag>(front);
        const auto vb = vx::load<Tag>(bytes_pointer_offset(back, -static_cast<std::ptrdiff_t>(step)));
        vx::store(front, work(symmetric_tag{}, tag, vb));
        vx::store(bytes_pointer_offset(back, -static_cast<std::ptrdiff_t>(step)), work(symmetric_tag{}, tag, vf));
        front = back;
    }

    using SourceType = typename Kernel::source_type;
    SourceType::from_ptr(front_it, front);
    SourceType::from_ptr(back_it, back);

    if constexpr (vx::vla_tag_type<Tag>) {
        if constexpr (Tag::lmul > 1) {
            if (front != back) {
                using M1Tag = vx::vla_tag<typename Tag::value_type, Tag::isa, 1>;
                using M1Traits = options::rebind_unroll_t<1, Traits>;
                return run_symmetric<M1Traits, M1Tag>(work);
            }
        }
    }

    if (front != back) work();

    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif

