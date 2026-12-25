#include <raze/algorithm/find/AllOfEqual.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_all_of_equal(benchmark::State& state, Fn&& fn) {
    const std::vector<T> data(rb::arg_size(state), T(7));
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("AllOfEqual",
        [](benchmark::State& s) { run_all_of_equal<T>(s, [](const auto& d) { return raze::algorithm::all_of_equal(d, T(7)); }); },
        [](benchmark::State& s) { run_all_of_equal<T>(s, [](const auto& d) { return std::ranges::all_of(d, [](T x) { return x == T(7); }); }); },
        [](benchmark::State& s) { run_all_of_equal<T>(s, [](const auto& d) { return raze::algorithm::all_of_equal[raze::options::fscalar](d, T(7)); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

