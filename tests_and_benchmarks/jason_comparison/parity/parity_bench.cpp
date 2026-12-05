/**
 * @file parity_bench.cpp
 * @brief C++ side of the like-for-like comparison against Jason 3.3.0.
 *
 * Every workload here has an exact counterpart in ParityBench.java:
 *   - same terms / same rules / same ASL program (parity_workload.asl, cleaner_robot.asl),
 *   - data is pre-built OUTSIDE the timed region on both sides (no string parsing is timed),
 *   - micro-operations are timed in batches (total / N) so that clock overhead does not dominate,
 *   - warm-up is performed for every metric, results are medians over repeated runs,
 *   - nothing is hard-coded: if a metric cannot be produced the program fails.
 */
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <malloc.h>
#include <memory>
#include <string>
#include <vector>

#include "CPP_LIB/bdi_core.hpp"
#include "generated/generated_agent_plans.cpp"

using Clock = std::chrono::steady_clock;
static volatile long g_sink = 0;

// Discards everything written to it (the runtime logs plan triggers on std::cout).
struct NullBuf : std::streambuf {
    int overflow(int c) override { return c; }
    std::streamsize xsputn(const char*, std::streamsize n) override { return n; }
};

static double median(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}

static double vm_rss_kb() {
    std::ifstream f("/proc/self/status");
    std::string line;
    while (std::getline(f, line)) {
        if (line.rfind("VmRSS:", 0) == 0) return std::stod(line.substr(6));
    }
    return -1.0;
}

static void metric(const std::string& k, double v) {
    std::printf("[CPP_METRIC] %s: %.4f\n", k.c_str(), v);
}

// ---------------------------------------------------------------- 1. unification
static void bench_unification() {
    bdi::Term a(bdi::Literal("detect", { bdi::Term("target"), bdi::Term("X", true), bdi::Term(100.5) }));
    bdi::Term b(bdi::Literal("detect", { bdi::Term("target"), bdi::Term("enemy"), bdi::Term("Y", true) }));
    const int N = 1000000;
    for (int i = 0; i < 100000; ++i) { bdi::Substitution s; g_sink += bdi::unify(a, b, s); }
    std::vector<double> runs;
    for (int r = 0; r < 7; ++r) {
        auto t0 = Clock::now();
        for (int i = 0; i < N; ++i) { bdi::Substitution s; g_sink += bdi::unify(a, b, s); }
        auto t1 = Clock::now();
        runs.push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / N);
    }
    metric("UNIFY_NS", median(runs));
}

// ---------------------------------------------------------------- 2. belief base insertion
static void bench_belief_base() {
    const int N = 10000;
    std::vector<std::string> functors;
    std::vector<std::vector<bdi::Term>> args;
    for (int i = 0; i < N; ++i) {
        functors.push_back("entity_" + std::to_string(i % 500));
        args.push_back({ bdi::Term(static_cast<double>(i)), bdi::Term("active") });
    }
    std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
    auto once = [&]() {
        bdi::BeliefBase bb;
        auto t0 = Clock::now();
        for (int i = 0; i < N; ++i) bb.add(functors[i], args[i], annots);
        auto t1 = Clock::now();
        g_sink += static_cast<long>(bb.contains(bdi::Literal("entity_42", { bdi::Term("I", true), bdi::Term("active") })));
        return std::chrono::duration<double, std::milli>(t1 - t0).count();
    };
    for (int i = 0; i < 10; ++i) once();
    std::vector<double> runs;
    for (int r = 0; r < 30; ++r) runs.push_back(once());
    metric("BB_INSERT_MS_10000", median(runs));
}

// ---------------------------------------------------------------- 3. SLD resolution (ground query forces the full chain)
static void bench_sld(int depth) {
    bdi::ResolutionEngine re;
    re.add_clause(bdi::Clause(bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
                              { bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Y", true) }) }));
    re.add_clause(bdi::Clause(bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
                              { bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Z", true) }),
                                bdi::Literal("path", { bdi::Term("Z", true), bdi::Term("Y", true) }) }));
    for (int i = 0; i < depth; ++i)
        re.add_clause(bdi::Clause(bdi::Literal("edge", { bdi::Term("node_" + std::to_string(i)),
                                                         bdi::Term("node_" + std::to_string(i + 1)) })));
    bdi::Literal q("path", { bdi::Term("node_0"), bdi::Term("node_" + std::to_string(depth)) });
    const int N = 5000;
    for (int i = 0; i < 500; ++i) { bdi::Substitution s; g_sink += re.query(q, s); }
    std::vector<double> runs;
    bool proven = true;
    for (int r = 0; r < 7; ++r) {
        auto t0 = Clock::now();
        for (int i = 0; i < N; ++i) { bdi::Substitution s; proven &= re.query(q, s); }
        auto t1 = Clock::now();
        runs.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count() / N);
    }
    if (!proven) { std::fprintf(stderr, "SLD query failed at depth %d\n", depth); std::exit(1); }
    metric("SLD_US_DEPTH_" + std::to_string(depth), median(runs));
}

// ---------------------------------------------------------------- 4. identical ASL program run to completion
static std::unique_ptr<bdi::Agent> make_parity_agent(int limit) {
    auto a = std::make_unique<bdi::Agent>("parity_workload");
    a->registerPlan(new Plan_Static_parity_workload_0());
    a->registerPlan(new Plan_Static_parity_workload_1());
    a->registerPlan(new Plan_Static_parity_workload_2());
    std::vector<bdi::Term> self = { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) };
    a->getBeliefBase().add("counter", { bdi::Term(0.0) }, self);
    a->getBeliefBase().add("limit", { bdi::Term(static_cast<double>(limit)) }, self);
    return a;
}

static void bench_workload() {
    bdi::Literal done("done", {});
    for (int limit : { 250, 500, 1000, 2000 }) {
        long cycles = 0;
        auto once = [&]() {
            auto a = make_parity_agent(limit);
            a->postEvent(bdi::Event("+!", "run", {}));
            long c = 0;
            NullBuf null_buf;
            std::streambuf* orig = std::cout.rdbuf(&null_buf);   // keep console I/O out of the timed region
            auto t0 = Clock::now();
            while (!a->getBeliefBase().contains(done)) {
                a->reasoningCycle();
                if (++c > 50000000) { std::cout.rdbuf(orig); std::fprintf(stderr, "workload did not terminate\n"); std::exit(1); }
            }
            auto t1 = Clock::now();
            std::cout.rdbuf(orig);
            cycles = c;
            return std::chrono::duration<double, std::milli>(t1 - t0).count();
        };
        for (int i = 0; i < 3; ++i) once();
        std::vector<double> runs;
        for (int r = 0; r < 15; ++r) runs.push_back(once());
        metric("WORKLOAD_MS_N" + std::to_string(limit), median(runs));
        metric("WORKLOAD_CYCLES_N" + std::to_string(limit), static_cast<double>(cycles));
    }
}

// ---------------------------------------------------------------- 5. memory per agent (cleaner_robot.asl)
static std::unique_ptr<bdi::Agent> make_cleaner() {
    auto a = std::make_unique<bdi::Agent>("cleaner_robot");
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());
    std::vector<bdi::Term> self = { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) };
    a->getBeliefBase().add("battery", { bdi::Term(100.0) }, self);
    a->getBeliefBase().add("position", { bdi::Term("chargestation") }, self);
    a->getBeliefBase().add("room", { bdi::Term("kitchen") }, self);
    a->getBeliefBase().add("room", { bdi::Term("living_room") }, self);
    a->getBeliefBase().add("dirty", { bdi::Term("living_room") }, self);
    return a;
}

static void bench_memory() {
    const int N = 1000;
    std::vector<std::unique_ptr<bdi::Agent>> agents;
    agents.reserve(N);
    size_t before = mallinfo2().uordblks;
    for (int i = 0; i < N; ++i) agents.push_back(make_cleaner());
    size_t after = mallinfo2().uordblks;
    metric("MEM_PER_AGENT_KB", static_cast<double>(after - before) / N / 1024.0);
    g_sink += static_cast<long>(agents.size());
}

int main() {
    metric("PROCESS_RSS_BASELINE_MB", vm_rss_kb() / 1024.0);
    bench_unification();
    bench_belief_base();
    bench_sld(5);
    bench_sld(10);
    bench_sld(20);
    bench_workload();
    bench_memory();
    return 0;
}
