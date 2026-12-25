#include <raze/algorithm/partition/IsPartitionedUntil.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_is_part_until(benchmark::State& state, Fn&& fn) {
    const auto data = rb::make_partitioned_data<T>(rb::arg_size(state));
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    auto pred = [](auto x) { return x > T(100); };
    rb::register_triplet<T>("IsPartitionedUntil",
        [=](benchmark::State& s) { run_is_part_until<T>(s, [=](const auto& d) { return raze::algorithm::is_partitioned_until(d, pred); }); },
        [=](benchmark::State& s) { run_is_part_until<T>(s, [=](const auto& d) { auto it = std::ranges::find_if_not(d, pred); return std::ranges::find_if(it, d.end(), pred); }); },
        [=](benchmark::State& s) { run_is_part_until<T>(s, [=](const auto& d) { return raze::algorithm::is_partitioned_until[raze::options::fscalar](d, pred); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

