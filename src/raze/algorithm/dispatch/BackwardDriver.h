#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_BACKWARDDRIVER_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_BACKWARDDRIVER_H_
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/dispatch/KernelTraits.h>
#include <src/raze/options/Unroller.h>
#include <src/raze/vx/hw/configurable/mask/FirstN.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/ConditionalMemAccessNative.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Kernel, class Tag>
concept backward_batched_kernel_for = requires(Kernel& w, Tag tag, sizetype off) {
    w(backward_tag::store{}, tag, off, w(backward_tag::load{}, tag, off));
    w(backward_tag{}, off);
};

template <class Kernel, class Tag>
concept backward_step_kernel_for = requires(Kernel& w, Tag tag, sizetype off) {
    w(backward_tag{}, tag, off);
};

template <class Kernel, class Tag>
concept backward_predicated_kernel_for = requires(
    Kernel& w, Tag tag, sizetype off, const typename Tag::mask_type& pg, sizetype active)
{
    w(backward_tag{}, tag, off, pg, active);
};

template <class Kernel, class Tag>
concept backward_kernel_for =
    backward_batched_kernel_for<Kernel, Tag> ||
    backward_step_kernel_for<Kernel, Tag> ||
    (vx::vla_tag_type<Tag> && backward_predicated_kernel_for<Kernel, Tag>);

template <class Tag>
concept fixed_native_cond_access =
    vx::simd_type<Tag> &&
    vx::native_conditional_memory_access<vx::abi_t<Tag>::isa, typename Tag::value_type>;

template <class Kernel, class Tag>
concept backward_can_pred_tail =
    backward_predicated_kernel_for<Kernel, Tag> &&
    (vx::vla_tag_type<Tag> || fixed_native_cond_access<Tag>);

template <class Traits, bool HasEarlyExit, class StepFn>
raze_always_inline bool run_backward_steps(
    sizetype full_chunks, sizetype& rem, sizetype lanes, StepFn&& step_fn)
{
    if constexpr (HasEarlyExit) {
        return options::unroller_t<Traits>::loop(full_chunks, [&] <sizetype N> (std::integral_constant<sizetype, N>) raze_always_inline_lambda -> bool {
            const bool ok = options::unroll_seq_while<N>([&](auto i) raze_always_inline_lambda -> bool {
                return step_fn(rem - (i + 1) * lanes);
            });
            if (ok) rem -= N * lanes;
            return ok;
        });
    }
    else {
        options::unroller_t<Traits>::loop(full_chunks, [&] <sizetype N> (std::integral_constant<sizetype, N>) raze_always_inline_lambda {
            options::unroll_seq<N>([&](auto i) raze_always_inline_lambda {
                step_fn(rem - (i + 1) * lanes);
            });
            rem -= N * lanes;
        });
        return true;
    }
}

template <class Traits, class Tag, class Kernel>
raze_always_inline decltype(auto) run_backward(Kernel& work) {
    using Value = typename Kernel::vector_value_type;
    const sizetype count = work.size() / sizeof(Value);
    if (count == 0) {
        if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
        else return;
    }

    const sizetype lanes = vx::size<Tag>();
    sizetype rem = count;
    const sizetype full_chunks = rem / lanes;
    const auto tag = make_tag_arg<Tag>();

    constexpr bool use_batched = backward_batched_kernel_for<Kernel, Tag>;
    constexpr bool use_step = !use_batched && backward_step_kernel_for<Kernel, Tag>;
    constexpr bool use_vla_pred_loop = !use_batched && !use_step &&
        vx::vla_tag_type<Tag> && backward_predicated_kernel_for<Kernel, Tag>;

    bool completed = true;

    if constexpr (use_batched) {
        options::unroller_t<Traits>::loop(full_chunks, [&] <sizetype N> (std::integral_constant<sizetype, N>) raze_always_inline_lambda {
            const sizetype base_rem = rem;
            options::unroll_batched<N>(
                [&work, tag, base_rem, lanes](auto i) raze_always_inline_lambda {
                    return work(backward_tag::load{}, tag, base_rem - (i + 1) * lanes);
                },
                [&work, tag, base_rem, lanes](auto i, auto&& v) raze_always_inline_lambda {
                    work(backward_tag::store{}, tag, base_rem - (i + 1) * lanes, v);
                });
            rem -= N * lanes;
        });
    }
    else if constexpr (use_step) {
        constexpr bool has_early_exit = std::same_as<
            decltype(work(backward_tag{}, tag, sizetype{})),
            bool>;

        completed = run_backward_steps<Traits, has_early_exit>(full_chunks, rem, lanes,
            [&work, tag](sizetype off) raze_always_inline_lambda {
                return work(backward_tag{}, tag, off);
            });
    }
    else if constexpr (use_vla_pred_loop) {
        constexpr bool has_early_exit = std::same_as<
            decltype(work(backward_tag{}, tag, sizetype{}, std::declval<const typename Tag::mask_type&>(), sizetype{})),
            bool>;

        if (full_chunks != 0) {
            const auto raw_full_pg = vx::vla_all_true<Tag>();
            const typename Tag::mask_type full_pg{ raw_full_pg };
            completed = run_backward_steps<Traits, has_early_exit>(full_chunks, rem, lanes,
                [&work, tag, &full_pg, lanes](sizetype off) raze_always_inline_lambda {
                    return work(backward_tag{}, tag, off, full_pg, lanes);
                });
        }
    }

    if (!completed) {
        if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
        else return;
    }

    if (rem != 0) {
        if constexpr (backward_can_pred_tail<Kernel, Tag>) {
            auto run_tail_pg = [&](const typename Tag::mask_type& tail_pg) raze_always_inline_lambda -> bool {
                if constexpr (std::same_as<decltype(work(backward_tag{}, tag, sizetype{}, tail_pg, rem)), bool>) {
                    return work(backward_tag{}, tag, sizetype{ 0 }, tail_pg, rem);
                }
                else {
                    work(backward_tag{}, tag, sizetype{ 0 }, tail_pg, rem);
                    return true;
                }
            };

            const bool tail_ok = [&]() raze_always_inline_lambda -> bool {
                if constexpr (vx::vla_tag_type<Tag>) {
                    const auto raw_tail_pg = vx::vla_first_n<Tag>(rem);
                    const typename Tag::mask_type tail_pg{ raw_tail_pg };
                    return run_tail_pg(tail_pg);
                }
                else {
                    const auto tail_pg = vx::first_n(static_cast<i32>(rem), options::as<typename Tag::mask_type>());
                    return run_tail_pg(tail_pg);
                }
            }();

            if (!tail_ok) {
                if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
                else return;
            }
            rem = 0;
        }
    }

    if constexpr (requires { work(backward_tag{}, count - rem); })
        work(backward_tag{}, count - rem);

    if (rem != 0)
        work();

    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
}

template <class Tag, class Kernel>
raze_always_inline decltype(auto) run_backward_tail(sizetype tail_size, Kernel& work) {
    using Value = typename Kernel::vector_value_type;
    const sizetype rem = tail_size / sizeof(Value);
    if (rem == 0) {
        if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
        else return;
    }

    if constexpr (backward_can_pred_tail<Kernel, Tag>) {
        const auto tag = make_tag_arg<Tag>();
        const auto tail_pg = vx::first_n(static_cast<i32>(rem), options::as<typename Tag::mask_type>());

        if constexpr (std::same_as<decltype(work(backward_tag{}, tag, sizetype{}, tail_pg, rem)), bool>) {
            if (!work(backward_tag{}, tag, sizetype{ 0 }, tail_pg, rem)) {
                if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
                else return;
            }
        }
        else {
            work(backward_tag{}, tag, sizetype{ 0 }, tail_pg, rem);
        }

        if constexpr (requires { work(backward_tag{}, rem); })
            work(backward_tag{}, rem);
    }
    else {
        work();
    }

    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif

