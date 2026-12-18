#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

#include "Splay_Tree.hpp"

using heritage::ScopedTimer;
using heritage::TreeMetrics;

struct TrialResult {
    TreeMetrics metrics{};
    uint64_t checksum{0};
};

typedef unsigned int uint;

// Runs 1 warm-up + `trials` measured runs; returns the median by elapsed_us.
template <typename Fn>
static TrialResult run_median(int trials, Fn&& fn, uint64_t& sink) {
    sink += fn().checksum; // warm-up

    std::vector<TrialResult> runs;
    runs.reserve(static_cast<std::size_t>(trials));
    for (int i = 0; i < trials; ++i) {
        runs.push_back(fn());
        sink += runs.back().checksum;
    }

    std::sort(runs.begin(), runs.end(),
              [](const TrialResult& a, const TrialResult& b) {
                  return a.metrics.elapsed_us < b.metrics.elapsed_us;
              });
    return runs[runs.size() / 2];
}

static void print_row(const char* workload, uint n, uint ops,
                      const TreeMetrics& m) {
    const double d_ops = static_cast<double>(ops);
    std::cout << workload << ',' << n << ',' << ops << ','
              << m.key_compares << ',' << m.rotations << ','
              << m.max_depth << ',' << m.node_allocs << ','
              << std::fixed << std::setprecision(3) << m.elapsed_us << ','
              << std::setprecision(2) << (static_cast<double>(m.key_compares) / d_ops) << ','
              << std::setprecision(4) << (m.elapsed_us / d_ops) << '\n';
}

static SearchTree build_tree(const std::vector<int>& keys) {
    SearchTree t;
    TreeMetrics setup_m;
    for (int k : keys) {
        t.insert(k, k, setup_m);
    }
    return t;
}

int main() {
    const uint sizes[] = {1024, 4096, 16384, 65536, 262144};
    const uint trials = 5;
    const uint query_ops = 20000;
    const uint insert_ops = 1000;
    const uint32_t base_seed = 42u;

    uint64_t sink = 0;

    // Record methodology and build metadata on stderr (kept separate from CSV)
    std::cerr << "=== Benchmark Methodology ===\n"
              << "Compiler:   " << __VERSION__ << '\n'
              << "Node size:  " << sizeof(Node) << " bytes\n"
              << "Seed:       " << base_seed << " (mt19937)\n"
              << "Trials:     1 warm-up + " << trials << " timed (median reported)\n"
              << "Query ops:  " << query_ops << ", Insert/Update ops: " << insert_ops << '\n';

    std::cout << "workload,n,ops,key_compares,rotations,max_depth,"
                 "node_allocs,elapsed_us,compares_per_op,us_per_op\n";

    for (uint n : sizes) {
        std::cerr << "Running n = " << n << " (~"
                  << (n * sizeof(Node)) / 1024
                  << " KB)...\n";

        // Generate n distinct even keys {0, 2, ..., 2n-2} in fixed random order
        std::vector<int> base_keys(n);
        for (uint i = 0; i < n; ++i) {
            base_keys[i] = i * 2;
        }
        std::mt19937 rng(base_seed);
        std::shuffle(base_keys.begin(), base_keys.end(), rng);

        // 1. Uniform random lookups (comparisons, constant factors, cache scaling)
        {
            std::mt19937 q_rng(100u);
            std::uniform_int_distribution<uint> dist(0, n - 1);
            std::vector<int> queries(query_ops);
            for (int& q : queries) {
                q = base_keys[dist(q_rng)];
            }

            auto res = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                int out = 0;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    for (int q : queries) {
                        if (t.find(q, out, r.metrics)) {
                            r.checksum += static_cast<uint64_t>(out);
                        }
                    }
                }
                return r;
            }, sink);
            print_row("uniform_find", n, query_ops, res.metrics);
        }

        // 2. Skewed lookups: 90% hit 1% hot keys (memory locality & splaying)
        {
            std::mt19937 q_rng(200u);
            const uint hot_count = std::max(1u, n / 100);
            std::uniform_int_distribution<uint> hot_dist(0, hot_count - 1);
            std::uniform_int_distribution<uint> all_dist(0, n - 1);
            std::uniform_int_distribution<uint> pct(0, 99);

            std::vector<int> queries(query_ops);
            for (int& q : queries) {
                uint idx = (pct(q_rng) < 90) ? hot_dist(q_rng) : all_dist(q_rng);
                q = base_keys[idx];
            }

            auto res = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                int out = 0;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    for (int q : queries) {
                        if (t.find(q, out, r.metrics)) {
                            r.checksum += static_cast<uint64_t>(out);
                        }
                    }
                }
                return r;
            }, sink);
            print_row("skewed_find", n, query_ops, res.metrics);
        }

        // 3. Allocation cost: insert new odd keys vs. update existing even keys
        {
            auto res_new = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    for (uint i = 0; i < insert_ops; ++i) {
                        int k = base_keys[i] + 1;
                        t.insert(k, k, r.metrics);
                    }
                }
                r.checksum = r.metrics.node_allocs;
                return r;
            }, sink);
            print_row("insert_new", n, insert_ops, res_new.metrics);

            auto res_upd = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    for (uint i = 0; i < insert_ops; ++i) {
                        int k = base_keys[i];
                        t.insert(k, k + 1, r.metrics);
                    }
                }
                r.checksum = r.metrics.key_compares;
                return r;
            }, sink);
            print_row("insert_update", n, insert_ops, res_upd.metrics);
        }

        // 4. Extremes: sorted insert (Theta(1)/op -> chain) + worst-case find(0) (Theta(n))
        {
            auto res_ins = run_median(trials, [&]() {
                SearchTree t;
                TrialResult r;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    for (uint i = 0; i < n; ++i) {
                        t.insert(i, i, r.metrics);
                    }
                }
                r.checksum = r.metrics.node_allocs;
                return r;
            }, sink);
            print_row("sorted_insert", n, n, res_ins.metrics);

            auto res_worst = run_median(trials, [&]() {
                SearchTree t;
                TreeMetrics setup_m;
                for (uint i = 0; i < n; ++i) t.insert(i, i, setup_m);

                TrialResult r;
                int out = 0;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    if (t.find(0, out, r.metrics)) {
                        r.checksum += static_cast<uint64_t>(out);
                    }
                }
                return r;
            }, sink);
            print_row("worst_find", n, 1, res_worst.metrics);
        }

        // 5. Recursion vs. iteration/deallocation: recursive size() vs. iterative clear()
        {
            auto res_size = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                std::size_t sz = 0;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    sz = t.size();
                }
                r.checksum = static_cast<uint64_t>(sz);
                return r;
            }, sink);
            print_row("size_recursive", n, n, res_size.metrics);

            auto res_clear = run_median(trials, [&]() {
                SearchTree t = build_tree(base_keys);
                TrialResult r;
                {
                    ScopedTimer timer(r.metrics.elapsed_us);
                    t.clear();
                }
                return r;
            }, sink);
            print_row("clear_iterative", n, n, res_clear.metrics);
        }
    }

    std::cerr << "Done. Checksum: " << sink << '\n';
    return 0;
}
