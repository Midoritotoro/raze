#include <raze/algorithm/order/IsIncreasing.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_is_increasing(benchmark::State& state, Fn&& fn) {
    const auto data = rb::make_sorted<T>(rb::arg_size(state), false);
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("IsIncreasing",
        [](benchmark::State& s) { run_is_increasing<T>(s, [](const auto& d) { return raze::algorithm::is_increasing(d); }); },
        [](benchmark::State& s) { run_is_increasing<T>(s, [](const auto& d) { return std::ranges::is_sorted(d); }); },
        [](benchmark::State& s) { run_is_increasing<T>(s, [](const auto& d) { return raze::algorithm::is_increasing[raze::options::fscalar](d); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

