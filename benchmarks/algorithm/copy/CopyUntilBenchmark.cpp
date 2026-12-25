#include <raze/algorithm/copy/CopyUntil.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_copy_until(benchmark::State& state, Fn&& fn) {
    const auto src = rb::make_iota<T>(rb::arg_size(state));
    rb::bench_copy<T>(state, src, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    auto pred = [](auto x) { return x >= T(120); };
    rb::register_triplet<T>("CopyUntil",
        [=](benchmark::State& s) { run_copy_until<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::copy_until(in, out.begin(), pred); }); },
        [=](benchmark::State& s) { run_copy_until<T>(s, [=](const auto& in, auto& out) { auto o = out.begin(); for (const auto& x : in) { if (pred(x)) break; *o++ = x; } return o; }); },
        [=](benchmark::State& s) { run_copy_until<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::copy_until[raze::options::fscalar](in, out.begin(), pred); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

