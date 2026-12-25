#include <raze/algorithm/order/IsPalindrome.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_is_palindrome(benchmark::State& state, Fn&& fn) {
    const auto n = rb::arg_size(state);
    std::vector<T> data(n);
    for (std::size_t i = 0; i < n; ++i) data[i] = static_cast<T>(std::min(i, n - 1 - i) % 100);
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("IsPalindrome",
        [](benchmark::State& s) { run_is_palindrome<T>(s, [](const auto& d) { return raze::algorithm::is_palindrome(d); }); },
        [](benchmark::State& s) { run_is_palindrome<T>(s, [](const auto& d) { return std::equal(d.begin(), d.begin() + d.size() / 2, d.rbegin()); }); },
        [](benchmark::State& s) { run_is_palindrome<T>(s, [](const auto& d) { return raze::algorithm::is_palindrome[raze::options::fscalar](d); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

