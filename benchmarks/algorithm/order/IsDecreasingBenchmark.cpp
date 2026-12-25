#include <raze/algorithm/order/IsDecreasing.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_is_decreasing(benchmark::State& state, Fn&& fn) {
    const auto data = rb::make_sorted<T>(rb::arg_size(state), true);
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("IsDecreasing",
        [](benchmark::State& s) { run_is_decreasing<T>(s, [](const auto& d) { return raze::algorithm::is_decreasing(d); }); },
        [](benchmark::State& s) { run_is_decreasing<T>(s, [](const auto& d) { return std::ranges::is_sorted(d, std::greater<>{}); }); },
        [](benchmark::State& s) { run_is_decreasing<T>(s, [](const auto& d) { return raze::algorithm::is_decreasing[raze::options::fscalar](d); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

