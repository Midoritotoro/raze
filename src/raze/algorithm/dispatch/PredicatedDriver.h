#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_PREDICATEDDRIVER_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_PREDICATEDDRIVER_H_
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/dispatch/KernelTraits.h>
#include <src/raze/vx/VlaRef.h>
#include <src/raze/vx/hw/configurable/mask/FirstN.h>
#include <src/raze/vx/hw/configurable/mask/FindLastSet.h>
#include <raze/meta/EvalExpr.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Tag, bool Compact = false, class Fn>
raze_always_inline bool for_each_predicated(sizetype count, Fn&& fn) {
    if (count == 0) return true;
    sizetype offset = 0;
    if constexpr (vx::vla_tag_type<Tag>) {
#if __RAZE_SVE_VLA_ACTIVE
        const sizetype lanes = vx::size<Tag>();
        raze_disable_unrolling
        do {
            const auto raw_pg = vx::vla_whilelt<Tag>(offset, count);
            const typename Tag::mask_type pg{ raw_pg };
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += lanes;
        } while (offset < count);
#elif __RAZE_RVV_VLA_ACTIVE
        if constexpr (Compact) {
            raze_disable_unrolling
            do {
                const sizetype rem = count - offset;
                const auto raw_pg = vx::vla_first_n<Tag>(rem);
                const typename Tag::mask_type pg{ raw_pg };
                const sizetype step = vx::size(pg);
                if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                    if (!fn(offset, pg)) return false;
                }
                else {
                    fn(offset, pg);
                }
                offset += step;
            } while (offset < count);
        }
        else {
            const sizetype vlmax = vx::size<Tag>();
            const sizetype aligned = count & ~(vlmax - 1);
            if (aligned != 0) {
                const typename Tag::mask_type full_pg{ vlmax };
                raze_disable_unrolling
                do {
                    if constexpr (std::same_as<decltype(fn(offset, full_pg)), bool>) {
                        if (!fn(offset, full_pg)) return false;
                    }
                    else {
                        fn(offset, full_pg);
                    }
                    offset += vlmax;
                } while (offset < aligned);
            }
            if (offset < count) {
                const typename Tag::mask_type tail_pg{ count - offset };
                if constexpr (std::same_as<decltype(fn(offset, tail_pg)), bool>) {
                    if (!fn(offset, tail_pg)) return false;
                }
                else {
                    fn(offset, tail_pg);
                }
            }
        }
#else
        raze_disable_unrolling
        do {
            const sizetype rem = count - offset;
            const auto raw_pg = vx::vla_first_n<Tag>(rem);
            const typename Tag::mask_type pg{ raw_pg };
            const sizetype step = vx::size(pg);
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += step;
        } while (offset < count);
#endif
    }
    else {
        raze_disable_unrolling
        do {
            const sizetype rem = count - offset;
            constexpr sizetype lanes = Tag::size();
            const typename Tag::mask_type pg = vx::first_n(rem, options::as<typename Tag::mask_type>());
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += lanes;
        } while (offset < count);
    }
    return true;
}

template <class Tag, class Fn>
raze_always_inline void for_each_predicated_backward(sizetype count, Fn&& fn) {
    if (count == 0) return;
    sizetype rem = count;
    if constexpr (vx::vla_tag_type<Tag>) {
#if __RAZE_SVE_VLA_ACTIVE
        const sizetype lanes = vx::size<Tag>();
        raze_disable_unrolling
        do {
            const sizetype active = rem > lanes ? lanes : rem;
            const auto raw_pg = vx::vla_first_n<Tag>(active);
            const typename Tag::mask_type pg{ raw_pg };
            rem -= active;
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
#elif __RAZE_RVV_VLA_ACTIVE
        const sizetype vlmax = vx::size<Tag>();
        if (rem >= vlmax) {
            const typename Tag::mask_type full_pg{ vlmax };
            raze_disable_unrolling
            do {
                rem -= vlmax;
                if constexpr (std::same_as<decltype(fn(rem, full_pg, vlmax)), bool>) {
                    if (!fn(rem, full_pg, vlmax)) return;
                }
                else {
                    fn(rem, full_pg, vlmax);
                }
            } while (rem >= vlmax);
        }
        if (rem != 0) {
            const typename Tag::mask_type tail_pg{ rem };
            fn(0, tail_pg, rem);
        }
#else
        raze_disable_unrolling
        do {
            const auto raw_pg = vx::vla_first_n<Tag>(rem);
            const typename Tag::mask_type pg{ raw_pg };
            const sizetype active = vx::size(pg);
            rem -= active;
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
#endif
    }
    else {
        raze_disable_unrolling
        do {
            constexpr sizetype lanes = Tag::size();
            const sizetype active = rem > lanes ? lanes : rem;
            rem -= active;
            const auto pg = vx::first_n(active, options::as<typename Tag::mask_type>());
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
    }
}

template <class Tag, class Mask, class Pred>
raze_nodiscard raze_always_inline sizetype last_set_in_pg(const Mask& mask, const Pred& pg, sizetype) noexcept {
    if constexpr (vx::vla_tag_type<Tag>)
        return vx::size<Tag>() - 1 - static_cast<sizetype>(vx::find_last_set[vx::not_null][pg](mask));
    else
        return Tag::size() - 1 - static_cast<sizetype>(vx::find_last_set[vx::not_null](mask & pg));
}

template <class F, class... Args>
raze_nodiscard raze_always_inline decltype(auto) invoke_pred(F& fn, Args&&... args) noexcept {
    using CleanF = std::remove_cvref_t<F>;
    constexpr bool has_vla = ((vx::vla_simd_or_mask_type<std::remove_cvref_t<Args>> || vx::vla_ref_type<std::remove_cvref_t<Args>>) || ...);
    constexpr bool has_ref = (vx::vla_ref_type<std::remove_cvref_t<Args>> || ...);

    if constexpr (sizeof...(Args) == 1 && meta::target_identity_like<CleanF>) {
        return meta::target_identity{}(std::forward<Args>(args)...);
    }
    else if constexpr (!has_vla || meta::target_identity_like<CleanF>) {
        return fn(std::forward<Args>(args)...);
    }
    else if constexpr (meta::is_lazy_callable<CleanF>) {
        return fn(std::forward<Args>(args)...);
    }
    else if constexpr (sizeof...(Args) == 1 && std::invocable<const CleanF&, meta::placeholder<0>>) {
        using Probe = std::remove_cvref_t<decltype(fn(meta::placeholder<0>{}))>;
        if constexpr (meta::expr_node<Probe>) {
            if constexpr (has_ref && vx::is_rvv_vla_active_v)
                return meta::eval_expr_pred(vx::vla_extract_pg(args...), fn(meta::placeholder<0>{}), vx::vla_unwrap(std::forward<Args>(args))...);
            else
                return meta::eval_expr(fn(meta::placeholder<0>{}), vx::vla_unwrap(std::forward<Args>(args))...);
        }
        else if constexpr (!has_ref) {
            return fn(std::forward<Args>(args)...);
        }
        else if constexpr (std::invocable<F&, Args&&...>) {
            return fn(std::forward<Args>(args)...);
        }
        else {
            return fn(vx::vla_unwrap(std::forward<Args>(args))...);
        }
    }
    else if constexpr (sizeof...(Args) == 2 && std::invocable<const CleanF&, meta::placeholder<0>, meta::placeholder<1>>) {
        using Probe = std::remove_cvref_t<decltype(fn(meta::placeholder<0>{}, meta::placeholder<1>{}))>;
        if constexpr (meta::expr_node<Probe>) {
            if constexpr (has_ref && vx::is_rvv_vla_active_v)
                return meta::eval_expr_pred(vx::vla_extract_pg(args...), fn(meta::placeholder<0>{}, meta::placeholder<1>{}), vx::vla_unwrap(std::forward<Args>(args))...);
            else
                return meta::eval_expr(fn(meta::placeholder<0>{}, meta::placeholder<1>{}), vx::vla_unwrap(std::forward<Args>(args))...);
        }
        else if constexpr (!has_ref) {
            return fn(std::forward<Args>(args)...);
        }
        else if constexpr (std::invocable<F&, Args&&...>) {
            return fn(std::forward<Args>(args)...);
        }
        else {
            return fn(vx::vla_unwrap(std::forward<Args>(args))...);
        }
    }
    else if constexpr (!has_ref || std::invocable<F&, Args...>) {
        return fn(std::forward<Args>(args)...);
    }
    else {
        return fn(vx::vla_unwrap(std::forward<Args>(args))...);
    }
}

template <class Fn, class Proj, class Val, class StoreFn>
raze_always_inline constexpr void apply_projected(Fn& fn, Proj& proj, Val&& val, StoreFn&& store_fn) {
    auto&& projected = algorithm::invoke_pred(proj, val);
    algorithm::invoke_pred(fn, projected);
    if constexpr (std::is_lvalue_reference_v<decltype(projected)>)
        std::forward<StoreFn>(store_fn)();
}

template <class PredTag, bool Compact = false, class Kernel>
raze_always_inline decltype(auto) run_predicated(Kernel& work) {
    using Value = typename PredTag::value_type;
    using Mask = typename PredTag::mask_type;
    const sizetype count = work.size() / sizeof(Value);

    constexpr bool has_early_exit = std::same_as<
        decltype(work(predicated_tag{}, PredTag{}, sizetype{}, std::declval<const Mask&>())),
        bool>;

    const bool completed = for_each_predicated<PredTag, Compact>(count, [&](sizetype offset, const Mask& pg) raze_always_inline_lambda {
        if constexpr (vx::vla_tag_type<PredTag>) {
            if constexpr (has_early_exit) return work(predicated_tag{}, PredTag{}, offset, pg);
            else                          work(predicated_tag{}, PredTag{}, offset, pg);
        }
        else {
            if constexpr (has_early_exit) return work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg);
            else                          work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg);
        }
    });

    if (completed) {
        if constexpr (requires { work(predicated_tag{}); })
            work(predicated_tag{});
    }

    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
