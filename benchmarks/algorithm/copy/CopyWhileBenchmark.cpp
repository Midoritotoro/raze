#include <raze/algorithm/copy/CopyWhile.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_copy_while(benchmark::State& state, Fn&& fn) {
    const auto src = rb::make_iota<T>(rb::arg_size(state));
    rb::bench_copy<T>(state, src, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    auto pred = [](auto x) { return x < T(120); };
    rb::register_triplet<T>("CopyWhile",
        [=](benchmark::State& s) { run_copy_while<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::copy_while(in, out.begin(), pred); }); },
        [=](benchmark::State& s) { run_copy_while<T>(s, [=](const auto& in, auto& out) { auto o = out.begin(); for (const auto& x : in) { if (!pred(x)) break; *o++ = x; } return o; }); },
        [=](benchmark::State& s) { run_copy_while<T>(s, [=](const auto& in, auto& out) { return raze::algorithm::copy_while[raze::options::fscalar](in, out.begin(), pred); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

