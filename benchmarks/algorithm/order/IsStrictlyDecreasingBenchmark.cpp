#include <raze/algorithm/order/IsStrictlyDecreasing.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_is_strictly_dec(benchmark::State& state, Fn&& fn) {
    const auto n = rb::arg_size(state);
    std::vector<T> data(n);
    for (std::size_t i = 0; i < n; ++i) data[i] = static_cast<T>(n - i);
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_one<T>("BM_RazeIsStrictlyDecreasing",
        [](benchmark::State& s) { run_is_strictly_dec<T>(s, [](const auto& d) { return raze::algorithm::is_strictly_decreasing(d); }); });
    rb::register_one<T>("BM_RazeIsStrictlyDecreasingScalar",
        [](benchmark::State& s) { run_is_strictly_dec<T>(s, [](const auto& d) { return raze::algorithm::is_strictly_decreasing[raze::options::fscalar](d); }); });
}

void RegisterAll() { rb::register_all_types<rb::type_list<raze::i32, raze::i64, raze::f32, raze::f64>>([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

