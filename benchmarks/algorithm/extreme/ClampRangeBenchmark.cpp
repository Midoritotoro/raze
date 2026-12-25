#include <raze/algorithm/extreme/ClampRange.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_clamp_range(benchmark::State& state, Fn&& fn) {
    const auto src = rb::make_extreme_data<T>(rb::arg_size(state));
    rb::bench_copy<T>(state, src, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    const T lo = static_cast<T>(-50);
    const T hi = static_cast<T>(50);
    rb::register_triplet<T>("ClampRange",
        [=](benchmark::State& s) { run_clamp_range<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::clamp_range(in, out.begin(), lo, hi); }); },
        [=](benchmark::State& s) { run_clamp_range<T>(s, [=](const auto& in, auto& out) { return std::ranges::transform(in, out.begin(), [=](T x) { return std::clamp(x, lo, hi); }); }); },
        [=](benchmark::State& s) { run_clamp_range<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::clamp_range[raze::options::fscalar](in, out.begin(), lo, hi); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

