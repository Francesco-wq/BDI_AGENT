/**
 * @file benchmark_unification_and_terms.cpp
 * @brief High-Precision Symbolic Unification, Compound Terms, DSU Substitutions & List Churn Benchmark.
 *
 * Evaluates:
 * 1. Micro-unification throughput across varying term complexities (atomic, nested compounds, deep DSU alias chains).
 * 2. Negative unification early-out rejection latency (functor, arity, and nested value mismatches).
 * 3. First-class list pattern matching and recursive [Head|Tail] cons cell deconstruction scalability.
 * 4. Standard library list algorithms (.length, .member, .reverse, .sort) throughput and memory overhead.
 * 5. High-volume substitution heap churn, dynamic allocations, and zero-leak verification across 50,000 cycles.
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <memory>
#include <new>
#include <cstdlib>

// ============================================================================
// GLOBAL HEAP ALLOCATION TRACKER (via overloaded operator new / delete)
// ============================================================================
struct MemoryTracker {
    size_t current_allocated = 0;
    size_t peak_allocated = 0;
    size_t total_allocations = 0;
    size_t total_deallocations = 0;
    bool tracking_enabled = false;

    void reset() {
        current_allocated = 0;
        peak_allocated = 0;
        total_allocations = 0;
        total_deallocations = 0;
    }
};

static MemoryTracker g_tracker;

void* operator new(size_t size) {
    if (g_tracker.tracking_enabled) {
        g_tracker.current_allocated += size;
        g_tracker.total_allocations++;
        if (g_tracker.current_allocated > g_tracker.peak_allocated) {
            g_tracker.peak_allocated = g_tracker.current_allocated;
        }
    }
    void* ptr = std::malloc(size + sizeof(size_t));
    if (!ptr) throw std::bad_alloc();
    *(reinterpret_cast<size_t*>(ptr)) = size;
    return reinterpret_cast<char*>(ptr) + sizeof(size_t);
}

void operator delete(void* ptr) noexcept {
    if (!ptr) return;
    void* orig_ptr = reinterpret_cast<char*>(ptr) - sizeof(size_t);
    size_t size = *(reinterpret_cast<size_t*>(orig_ptr));
    if (g_tracker.tracking_enabled) {
        g_tracker.current_allocated -= size;
        g_tracker.total_deallocations++;
    }
    std::free(orig_ptr);
}

void* operator new[](size_t size) { return ::operator new(size); }
void operator delete[](void* ptr) noexcept { ::operator delete(ptr); }
void operator delete(void* ptr, size_t) noexcept { ::operator delete(ptr); }
void operator delete[](void* ptr, size_t) noexcept { ::operator delete(ptr); }

#include "CPP_LIB/bdi_core.hpp"

// Statistical aggregation structure
struct BenchmarkStats {
    std::string name;
    size_t count;
    double min_us;
    double max_us;
    double mean_us;
    double median_us;
    double p95_us;
    double p99_us;
    double stddev_us;
    double ops_per_sec;

    void print() const {
        std::cout << "  - Mean Latency:        " << std::setw(10) << std::fixed << std::setprecision(4) << mean_us << " us (" << mean_us * 1000.0 << " ns)\n";
        std::cout << "  - Median (50%):        " << std::setw(10) << median_us << " us\n";
        std::cout << "  - Minimum / Maximum:   " << std::setw(10) << min_us << " us / " << max_us << " us\n";
        std::cout << "  - 95th / 99th Pct:     " << std::setw(10) << p95_us << " us / " << p99_us << " us\n";
        std::cout << "  - Standard Deviation:  " << std::setw(10) << stddev_us << " us\n";
        std::cout << "  - Throughput:          " << std::setw(10) << static_cast<long long>(ops_per_sec) << " ops/sec\n";
    }
};

BenchmarkStats compute_stats(const std::string& name, std::vector<double>& times_us) {
    std::sort(times_us.begin(), times_us.end());
    size_t n = times_us.size();
    double sum = std::accumulate(times_us.begin(), times_us.end(), 0.0);
    double mean = sum / n;

    double sq_sum = 0.0;
    for (double t : times_us) {
        sq_sum += (t - mean) * (t - mean);
    }
    double stddev = (n > 1) ? std::sqrt(sq_sum / (n - 1)) : 0.0;
    double ops = (mean > 0.0) ? (1000000.0 / mean) : 0.0;

    BenchmarkStats s;
    s.name = name;
    s.count = n;
    s.min_us = times_us.front();
    s.max_us = times_us.back();
    s.mean_us = mean;
    s.median_us = times_us[n / 2];
    s.p95_us = times_us[static_cast<size_t>(n * 0.95)];
    s.p99_us = times_us[static_cast<size_t>(n * 0.99)];
    s.stddev_us = stddev;
    s.ops_per_sec = ops;
    return s;
}

// ============================================================================
// 1. BENCHMARK: MICRO-UNIFICATION THROUGHPUT ACROSS TERM COMPLEXITY
// ============================================================================
void run_micro_unification_benchmark() {
    std::cout << "\n=======================================================================\n";
    std::cout << " BENCHMARK 1: MICRO-UNIFICATION THROUGHPUT & DSU VARIABLE RESOLUTION\n";
    std::cout << " (Evaluates MGU speed across atomic terms, nested compounds, & DSU chains)\n";
    std::cout << "=======================================================================\n";

    const int ITERATIONS = 50000;

    // 1.1 Atomic Unification: Number vs Variable
    {
        std::vector<double> times_us;
        times_us.reserve(ITERATIONS);
        bdi::Term t_const(42.5);

        for (int i = 0; i < ITERATIONS; ++i) {
            bdi::Substitution subst;
            bdi::Term t_var("X", true);
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = bdi::unify(t_var, t_const, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (!ok) std::cerr << "Unification failed unexpected!\n";
        }
        auto s = compute_stats("Atomic (Number vs Var)", times_us);
        std::cout << "\n[1.1] Atomic Unification (Number vs Variable, 50,000 iterations):\n";
        s.print();
    }

    // 1.2 Deep Nested Compound Term Unification
    // Pattern: position(coord(X, Y), speed(V), meta(tag("active"), id(ID)))
    // Target:  position(coord(10.5, 20.3), speed(5.0), meta(tag("active"), id(1001.0)))
    {
        std::vector<double> times_us;
        times_us.reserve(ITERATIONS);

        bdi::Term pat(bdi::Literal("position", {
            bdi::Term(bdi::Literal("coord", { bdi::Term("X", true), bdi::Term("Y", true) })),
            bdi::Term(bdi::Literal("speed", { bdi::Term("V", true) })),
            bdi::Term(bdi::Literal("meta", { bdi::Term(bdi::Literal("tag", { bdi::Term("active") })), bdi::Term("id", true) }))
        }));

        bdi::Term concrete(bdi::Literal("position", {
            bdi::Term(bdi::Literal("coord", { bdi::Term(10.5), bdi::Term(20.3) })),
            bdi::Term(bdi::Literal("speed", { bdi::Term(5.0) })),
            bdi::Term(bdi::Literal("meta", { bdi::Term(bdi::Literal("tag", { bdi::Term("active") })), bdi::Term(1001.0) }))
        }));

        for (int i = 0; i < ITERATIONS; ++i) {
            bdi::Substitution subst;
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = bdi::unify(pat, concrete, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (!ok) std::cerr << "Compound unification failed!\n";
        }
        auto s = compute_stats("Nested Compound Terms (4 Vars)", times_us);
        std::cout << "\n[1.2] Nested Compound Terms Unification (4 Variables, 50,000 iterations):\n";
        s.print();
    }

    // 1.3 Deep DSU Variable Alias Chains (Path Compression Stress)
    // Chain: V0 = V1, V1 = V2, ..., V(k-1) = Vk, then Vk = 999.0. Query find_root(V0).
    std::vector<int> chain_lengths = {5, 10, 25, 50, 100};
    std::cout << "\n[1.3] DSU Variable Aliasing & Path Compression (Chain Resolution):\n";
    std::cout << std::left 
              << std::setw(16) << "Chain Length" 
              << std::setw(18) << "Mean Time (us)" 
              << std::setw(18) << "Median (us)" 
              << std::setw(18) << "Peak Max (us)" 
              << std::setw(18) << "Throughput (ops/s)" 
              << "\n";
    std::cout << std::string(88, '-') << "\n";

    for (int k : chain_lengths) {
        std::vector<double> times_us;
        times_us.reserve(10000);

        for (int iter = 0; iter < 10000; ++iter) {
            bdi::Substitution subst;
            for (int i = 0; i < k; ++i) {
                bdi::Term v_curr("V_" + std::to_string(i), true);
                bdi::Term v_next("V_" + std::to_string(i + 1), true);
                bdi::unify(v_curr, v_next, subst);
            }
            bdi::Term v_last("V_" + std::to_string(k), true);
            bdi::Term final_val(999.0);
            bdi::unify(v_last, final_val, subst);

            bdi::Term v_first("V_0", true);
            bdi::Term query_var("Result", true);

            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = bdi::unify(v_first, query_var, subst);
            auto t1 = std::chrono::high_resolution_clock::now();

            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (!ok) std::cerr << "Chain unification failed!\n";
        }

        auto s = compute_stats("DSU_Chain_" + std::to_string(k), times_us);
        std::cout << std::left 
                  << std::setw(16) << (std::to_string(k) + " vars") 
                  << std::setw(18) << std::fixed << std::setprecision(4) << s.mean_us 
                  << std::setw(18) << s.median_us 
                  << std::setw(18) << s.max_us 
                  << std::setw(18) << static_cast<long long>(s.ops_per_sec) 
                  << "\n";
    }
}

// ============================================================================
// 2. BENCHMARK: EARLY-OUT NEGATIVE UNIFICATION & REJECTION LATENCY
// ============================================================================
void run_negative_unification_benchmark() {
    std::cout << "\n=======================================================================\n";
    std::cout << " BENCHMARK 2: NEGATIVE UNIFICATION EARLY-OUT REJECTION LATENCY\n";
    std::cout << " (Verifies fast-fail performance when filtering candidate plans)\n";
    std::cout << "=======================================================================\n";

    const int ITERATIONS = 100000;

    // 2.1 Functor Mismatch Early-Out: foo(...) vs bar(...)
    {
        bdi::Literal l1("patrol_area", { bdi::Term("SectorA"), bdi::Term(100.0) });
        bdi::Literal l2("clean_room", { bdi::Term("SectorA"), bdi::Term(100.0) });

        std::vector<double> times_us;
        times_us.reserve(ITERATIONS);

        for (int i = 0; i < ITERATIONS; ++i) {
            bdi::Substitution subst;
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = l1.unify_with(l2, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (ok) std::cerr << "Mismatched functor unified unexpectedly!\n";
        }
        auto s = compute_stats("Functor Mismatch", times_us);
        std::cout << "\n[2.1] Functor Mismatch Early-Out (100,000 iterations):\n";
        s.print();
    }

    // 2.2 Arity Mismatch Early-Out: pred(X, Y) vs pred(X, Y, Z)
    {
        bdi::Literal l1("target", { bdi::Term("ZoneA"), bdi::Term(10.0) });
        bdi::Literal l2("target", { bdi::Term("ZoneA"), bdi::Term(10.0), bdi::Term("HighPriority") });

        std::vector<double> times_us;
        times_us.reserve(ITERATIONS);

        for (int i = 0; i < ITERATIONS; ++i) {
            bdi::Substitution subst;
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = l1.unify_with(l2, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (ok) std::cerr << "Mismatched arity unified unexpectedly!\n";
        }
        auto s = compute_stats("Arity Mismatch", times_us);
        std::cout << "\n[2.2] Arity Mismatch Early-Out (100,000 iterations):\n";
        s.print();
    }

    // 2.3 Deep Leaf Mismatch: Compound terms identical except last leaf argument
    {
        bdi::Term t1(bdi::Literal("sensor_packet", {
            bdi::Term("lidar"),
            bdi::Term(bdi::Literal("status", { bdi::Term("online"), bdi::Term("calibrated") })),
            bdi::Term(bdi::Literal("checksum", { bdi::Term(123456.0) }))
        }));
        bdi::Term t2(bdi::Literal("sensor_packet", {
            bdi::Term("lidar"),
            bdi::Term(bdi::Literal("status", { bdi::Term("online"), bdi::Term("calibrated") })),
            bdi::Term(bdi::Literal("checksum", { bdi::Term(999999.0) })) // Mismatch here
        }));

        std::vector<double> times_us;
        times_us.reserve(ITERATIONS);

        for (int i = 0; i < ITERATIONS; ++i) {
            bdi::Substitution subst;
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = bdi::unify(t1, t2, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (ok) std::cerr << "Mismatched leaf unified unexpectedly!\n";
        }
        auto s = compute_stats("Deep Leaf Mismatch", times_us);
        std::cout << "\n[2.3] Deep Leaf Mismatch in Nested Compound (100,000 iterations):\n";
        s.print();
    }
}

// ============================================================================
// 3. BENCHMARK: FIRST-CLASS LISTS & RECURSIVE [Head|Tail] CONS DECONSTRUCTION
// ============================================================================
void run_list_processing_benchmark() {
    std::cout << "\n=======================================================================\n";
    std::cout << " BENCHMARK 3: FIRST-CLASS LISTS & RECURSIVE [Head|Tail] MATCHING\n";
    std::cout << " (Evaluates list cons decomposition across varying list sizes N)\n";
    std::cout << "=======================================================================\n";

    std::vector<size_t> list_sizes = {10, 50, 100, 500, 1000};

    std::cout << std::left 
              << std::setw(14) << "List Size" 
              << std::setw(18) << "Decons Time (us)" 
              << std::setw(18) << "Time/Element(ns)" 
              << std::setw(20) << "Allocations/Iter" 
              << std::setw(18) << "Bytes / List" 
              << "\n";
    std::cout << std::string(88, '-') << "\n";

    for (size_t N : list_sizes) {
        // Build a concrete list of N numbers
        std::vector<bdi::Term> raw_items;
        raw_items.reserve(N);
        for (size_t i = 0; i < N; ++i) {
            raw_items.push_back(bdi::Term(static_cast<double>(i)));
        }
        bdi::Term full_list(raw_items);

        // Measure memory of list
        g_tracker.reset();
        g_tracker.tracking_enabled = true;
        bdi::Term* mem_sample = new bdi::Term(raw_items);
        size_t list_bytes = g_tracker.current_allocated;
        delete mem_sample;
        g_tracker.tracking_enabled = false;

        // Measure recursive pattern matching [H|T] deconstructing the entire list
        bdi::Term pattern_cons(bdi::ListCons(bdi::Term("H", true), bdi::Term("T", true)));

        const int REPEAT = (N <= 100) ? 5000 : 1000;
        std::vector<double> times_us;
        times_us.reserve(REPEAT);

        size_t allocs_before = 0;
        size_t allocs_after = 0;

        for (int iter = 0; iter < REPEAT; ++iter) {
            bdi::Term current = full_list;
            
            if (iter == 0) {
                g_tracker.reset();
                g_tracker.tracking_enabled = true;
                allocs_before = g_tracker.total_allocations;
            }

            auto t0 = std::chrono::high_resolution_clock::now();
            size_t elements_extracted = 0;
            while (current.is_list() && !current.get_list().empty()) {
                bdi::Substitution subst;
                bool ok = bdi::unify(pattern_cons, current, subst);
                if (!ok) break;
                elements_extracted++;
                bdi::Term tail_term("T", true);
                current = bdi::find_root(tail_term, subst);
            }
            auto t1 = std::chrono::high_resolution_clock::now();

            if (iter == 0) {
                allocs_after = g_tracker.total_allocations;
                g_tracker.tracking_enabled = false;
            }

            times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            if (elements_extracted != N) {
                std::cerr << "Mismatch elements extracted: " << elements_extracted << " vs " << N << "\n";
            }
        }

        auto stats = compute_stats("list_" + std::to_string(N), times_us);
        double time_per_elem_ns = (stats.mean_us * 1000.0) / static_cast<double>(N);
        size_t total_allocs = allocs_after - allocs_before;

        std::cout << std::left 
                  << std::setw(14) << (std::to_string(N) + " items") 
                  << std::setw(18) << std::fixed << std::setprecision(3) << stats.mean_us 
                  << std::setw(18) << std::setprecision(1) << time_per_elem_ns 
                  << std::setw(20) << total_allocs 
                  << std::setw(18) << (std::to_string(list_bytes) + " B") 
                  << "\n";
    }
}

// ============================================================================
// 4. BENCHMARK: STDLIB LIST OPERATIONS THROUGHPUT (.length, .reverse, .sort)
// ============================================================================
void run_stdlib_list_operations_benchmark() {
    std::cout << "\n=======================================================================\n";
    std::cout << " BENCHMARK 4: STDLIB LIST OPERATIONS PERFORMANCE & CHURN\n";
    std::cout << " (Evaluates list_length, list_member, list_reverse, and list_sort)\n";
    std::cout << "=======================================================================\n";

    std::vector<size_t> test_sizes = {10, 100, 1000};

    for (size_t N : test_sizes) {
        std::vector<bdi::Term> items;
        items.reserve(N);
        for (size_t i = 0; i < N; ++i) {
            // Push pseudo-random numbers
            items.push_back(bdi::Term(static_cast<double>((i * 37) % N)));
        }
        bdi::Term target_list(items);

        std::cout << "\n--- Dataset Size: " << N << " Elements ---\n";

        // 4.1 list_length
        {
            std::vector<double> times_us;
            times_us.reserve(5000);
            for (int i = 0; i < 5000; ++i) {
                bdi::Substitution subst;
                std::vector<bdi::Term> args = { target_list, bdi::Term("Len", true) };
                auto t0 = std::chrono::high_resolution_clock::now();
                bdi::list_length(args, subst);
                auto t1 = std::chrono::high_resolution_clock::now();
                times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
            auto s = compute_stats("list_length", times_us);
            std::cout << "  * .length:  Mean = " << std::fixed << std::setprecision(4) << s.mean_us << " us | Throughput = " << static_cast<long long>(s.ops_per_sec) << " ops/s\n";
        }

        // 4.2 list_member (worst-case search for last element)
        {
            bdi::Term last_elem(static_cast<double>(( (N - 1) * 37) % N));
            std::vector<double> times_us;
            times_us.reserve(5000);
            for (int i = 0; i < 5000; ++i) {
                bdi::Substitution subst;
                std::vector<bdi::Term> args = { last_elem, target_list };
                auto t0 = std::chrono::high_resolution_clock::now();
                bdi::list_member(args, subst);
                auto t1 = std::chrono::high_resolution_clock::now();
                times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
            auto s = compute_stats("list_member", times_us);
            std::cout << "  * .member:  Mean = " << std::fixed << std::setprecision(4) << s.mean_us << " us | Throughput = " << static_cast<long long>(s.ops_per_sec) << " ops/s\n";
        }

        // 4.3 list_reverse
        {
            std::vector<double> times_us;
            times_us.reserve(5000);
            for (int i = 0; i < 5000; ++i) {
                bdi::Substitution subst;
                std::vector<bdi::Term> args = { target_list, bdi::Term("Rev", true) };
                auto t0 = std::chrono::high_resolution_clock::now();
                bdi::list_reverse(args, subst);
                auto t1 = std::chrono::high_resolution_clock::now();
                times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
            auto s = compute_stats("list_reverse", times_us);
            std::cout << "  * .reverse: Mean = " << std::fixed << std::setprecision(4) << s.mean_us << " us | Throughput = " << static_cast<long long>(s.ops_per_sec) << " ops/s\n";
        }

        // 4.4 list_sort
        {
            std::vector<double> times_us;
            times_us.reserve(2000);
            for (int i = 0; i < 2000; ++i) {
                bdi::Substitution subst;
                std::vector<bdi::Term> args = { target_list, bdi::Term("Sorted", true) };
                auto t0 = std::chrono::high_resolution_clock::now();
                bdi::list_sort(args, subst);
                auto t1 = std::chrono::high_resolution_clock::now();
                times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
            auto s = compute_stats("list_sort", times_us);
            std::cout << "  * .sort:    Mean = " << std::fixed << std::setprecision(4) << s.mean_us << " us | Throughput = " << static_cast<long long>(s.ops_per_sec) << " ops/s\n";
        }
    }
}

// ============================================================================
// 5. BENCHMARK: HIGH-VOLUME SUBSTITUTION HEAP CHURN & ZERO-LEAK VERIFICATION
// ============================================================================
void run_heap_churn_leak_verification() {
    std::cout << "\n=======================================================================\n";
    std::cout << " BENCHMARK 5: SUBSTITUTION HEAP CHURN & LEAK SAFETY (50,000 CYCLES)\n";
    std::cout << " (Validates memory reallocations, peak footprint, and complete deallocation)\n";
    std::cout << "=======================================================================\n";

    g_tracker.reset();
    g_tracker.tracking_enabled = true;

    size_t initial_heap = g_tracker.current_allocated;

    auto t0 = std::chrono::high_resolution_clock::now();

    const int ITERATIONS = 50000;
    for (int i = 0; i < ITERATIONS; ++i) {
        bdi::Substitution subst;
        bdi::Term t1(bdi::Literal("task_assignment", {
            bdi::Term("Worker", true),
            bdi::Term("priority_level", true),
            bdi::Term(bdi::Literal("payload", { bdi::Term(static_cast<double>(i)), bdi::Term("ready") }))
        }));
        bdi::Term t2(bdi::Literal("task_assignment", {
            bdi::Term("drone_alpha"),
            bdi::Term("high"),
            bdi::Term(bdi::Literal("payload", { bdi::Term(static_cast<double>(i)), bdi::Term("ready") }))
        }));

        bdi::unify(t1, t2, subst);
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    g_tracker.tracking_enabled = false;

    size_t net_unfreed = g_tracker.current_allocated - initial_heap;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  - Total Execution Time:         " << total_ms << " ms\n";
    std::cout << "  - Unification Throughput:       " << static_cast<int>((ITERATIONS / (total_ms / 1000.0))) << " unifications/sec\n";
    std::cout << "  - Total Heap Allocations Made:  " << g_tracker.total_allocations << "\n";
    std::cout << "  - Total Heap Deallocations:     " << g_tracker.total_deallocations << "\n";
    std::cout << "  - Peak Dynamic Memory Observed: " << g_tracker.peak_allocated << " Bytes (" << g_tracker.peak_allocated / 1024.0 << " KB)\n";
    std::cout << "  - Net Residual Unfreed Memory:  " << net_unfreed << " Bytes\n";

    if (net_unfreed == 0) {
        std::cout << "  - LEAK CHECK VERDICT:           PASSED (100% Leak-Free, Zero Residual Memory!)\n";
    } else {
        std::cout << "  - LEAK CHECK VERDICT:           FAILED (" << net_unfreed << " Bytes remaining!)\n";
    }
}

int main() {
    std::cout << "=========================================================================\n";
    std::cout << " ADVANCED SYMBOLIC UNIFICATION, TERMS & LIST CHURN BENCHMARK\n";
    std::cout << " (Micro-operations, MGU throughput, list processing, & leak verification)\n";
    std::cout << "=========================================================================\n";

    run_micro_unification_benchmark();
    run_negative_unification_benchmark();
    run_list_processing_benchmark();
    run_stdlib_list_operations_benchmark();
    run_heap_churn_leak_verification();

    std::cout << "\n=========================================================================\n";
    std::cout << " >>> ALL UNIFICATION & TERM BENCHMARKS COMPLETED SUCCESSFULLY! <<<\n";
    std::cout << "=========================================================================\n\n";

    return 0;
}
