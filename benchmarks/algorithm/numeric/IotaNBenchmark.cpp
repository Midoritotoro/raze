#include <raze/algorithm/numeric/IotaN.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T>
static void register_type() {
    rb::register_triplet<T>("IotaN",
        [](benchmark::State& s) { std::vector<T> d(rb::arg_size(s)); rb::bench_inplace<T>(s, d, [](auto& v) { return raze::algorithm::iota_n(v.begin(), v.size(), T(0)); }); },
        [](benchmark::State& s) { std::vector<T> d(rb::arg_size(s)); rb::bench_inplace<T>(s, d, [](auto& v) { std::iota(v.begin(), v.end(), T(0)); return v.end(); }); },
        [](benchmark::State& s) { std::vector<T> d(rb::arg_size(s)); rb::bench_inplace<T>(s, d, [](auto& v) { return raze::algorithm::iota_n[raze::options::fscalar](v.begin(), v.size(), T(0)); }); });
}

void RegisterAll() { rb::register_all_types<rb::type_list<raze::i8, raze::i16, raze::i32, raze::i64>>([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

