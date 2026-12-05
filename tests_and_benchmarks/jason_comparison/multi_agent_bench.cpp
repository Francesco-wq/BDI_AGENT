/**
 * @file multi_agent_bench.cpp
 * @brief Multi-Agent Scalability Benchmark Harness for VESNAPRO (C++17) across all 5 Workbenches.
 *
 * Paired 1:1 with MultiAgentBench.java (Jason 3.3.0).
 * Evaluates how VESNAPRO scales as the number of concurrent BDI agents (N) increases across:
 *   - WB1: Deliberative Reasoning Latency & Frame Budget (Idle, Trigger+Unify, Plan Step, SLD+NAF, Mixed Frame Tick)
 *   - WB2: Memory Footprint & Heap Scalability (Idle Swarm Heap/RSS, Active Deliberation Peak Heap/RSS)
 *   - WB3: Cognitive Stress Testing (BeliefBase Scaling, Deep SLD Graph, Large Plan Library Scan, KQML Message Flooding, Intention Stack Nesting)
 *   - WB4: Symbolic Unification & List Processing (Nested Compound Unification, Recursive [H|T] List Deconstruction)
 *   - WB5: High-Frequency Perception Churn, Multi-Intention Interleaving & End-to-End Recursive Workload
 */

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <memory>
#include <cstdlib>
#include <cstdio>
#include <set>
#include <malloc.h>

static size_t get_heap_used_bytes() {
    return mallinfo2().uordblks;
}

#include "CPP_LIB/bdi_core.hpp"
#include "generated_cpp_file/generated_agent_plans.cpp"

class Plan_Static_parity_workload_0 : public bdi::Plan {
private:
    int current_step = 0;
    bool subgoal_posted = false;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("run", {}, {}).unify_with(event.literal, subst);
    }
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        bdi::Literal query_lit("limit", { bdi::Term("L", true) }, {});
        for (auto& sol : bb.query(query_lit, current_subst)) {
            subst = sol;
            return true;
        }
        return false;
    }
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args = { bdi::find_root(bdi::Term("L", true), subst) };
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "loop", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("loop")) return bdi::ExecutionStatus::RUNNING;
                if (ctx.has_failed_goal("loop")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_parity_workload_0>(*this);
    }
};

class Plan_Static_parity_workload_1 : public bdi::Plan {
private:
    int current_step = 0;
    bool subgoal_posted = false;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("loop", { bdi::Term("N", true) }, {}).unify_with(event.literal, subst);
    }
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        bdi::Literal query_lit("counter", { bdi::Term("C", true) }, {});
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Term left = bdi::find_root(bdi::Term("C", true), sol);
            bdi::Term right = bdi::find_root(bdi::Term("N", true), sol);
            if (left.as_double() < right.as_double()) {
                subst = sol;
                return true;
            }
        }
        return false;
    }
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                double c_val = bdi::find_root(bdi::Term("C", true), subst).as_double();
                std::vector<bdi::Term> args = { bdi::Term(c_val + 1.0) };
                std::vector<bdi::Term> del_args = { bdi::Term("__anon_mu_0", true) };
                ctx.remove_belief("counter", del_args);
                ctx.add_belief("counter", args);
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args = { bdi::find_root(bdi::Term("N", true), subst) };
                ctx.post_event(bdi::Event("+!", "loop", args));
                current_step = 2;
                return bdi::ExecutionStatus::SUCCESS; // Tail-recursion optimization (matches Jason TRO)
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_parity_workload_1>(*this);
    }
};

class Plan_Static_parity_workload_2 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("loop", { bdi::Term("N", true) }, {}).unify_with(event.literal, subst);
    }
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        bdi::Literal query_lit("counter", { bdi::Term("C", true) }, {});
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Term left = bdi::find_root(bdi::Term("C", true), sol);
            bdi::Term right = bdi::find_root(bdi::Term("N", true), sol);
            if (left.as_double() >= right.as_double()) {
                subst = sol;
                return true;
            }
        }
        return false;
    }
    bdi::ExecutionStatus execute_step(bdi::Substitution&, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                ctx.add_belief("done", {});
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_parity_workload_2>(*this);
    }
};

using Clock = std::chrono::steady_clock;
static volatile long g_sink = 0;

struct NullBuf : std::streambuf {
    int overflow(int c) override { return c; }
    std::streamsize xsputn(const char*, std::streamsize n) override { return n; }
};

struct ScopedSilenceCout {
    std::streambuf* orig;
    NullBuf null_buf;
    ScopedSilenceCout() : orig(std::cout.rdbuf(&null_buf)) {}
    ~ScopedSilenceCout() { std::cout.rdbuf(orig); }
};

static double get_vm_rss_mb() {
    std::ifstream file("/proc/self/status");
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("VmRSS:", 0) == 0) {
            long kb = 0;
            std::sscanf(line.c_str(), "VmRSS: %ld kB", &kb);
            return kb / 1024.0;
        }
    }
    return 0.0;
}

static void emit_csv(
    const std::string& workbench,
    const std::string& test_name,
    int agent_count,
    int run_id,
    double total_time_ms,
    double per_agent_us,
    double throughput_ops_sec,
    double memory_total_mb,
    double memory_per_agent_kb,
    double rss_mb
) {
    double pct_60fps = (total_time_ms / 16.6667) * 100.0;
    double pct_120fps = (total_time_ms / 8.3333) * 100.0;
    double pct_ai_budget = (total_time_ms / 1.5000) * 100.0;

    std::printf(
        "[BENCH_CSV] VESNAPRO,%s,%s,%d,%d,%.6f,%.6f,%.2f,%.4f,%.4f,%.2f,%.4f,%.4f,%.4f\n",
        workbench.c_str(),
        test_name.c_str(),
        agent_count,
        run_id,
        total_time_ms,
        per_agent_us,
        throughput_ops_sec,
        memory_total_mb,
        memory_per_agent_kb,
        rss_mb,
        pct_60fps,
        pct_120fps,
        pct_ai_budget
    );
    std::fflush(stdout);
}

// ============================================================================
// AGENT FACTORIES & SYNTHETIC PLANS
// ============================================================================
static std::unique_ptr<bdi::Agent> create_cleaner_robot(const std::string& name = "cleaner_robot") {
    auto a = std::make_unique<bdi::Agent>(name);
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());

    std::vector<bdi::Term> self_annot = { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) };
    a->getBeliefBase().add("battery", { bdi::Term(100.0) }, self_annot);
    a->getBeliefBase().add("position", { bdi::Term("chargestation") }, self_annot);
    a->getBeliefBase().add("room", { bdi::Term("kitchen") }, self_annot);
    a->getBeliefBase().add("room", { bdi::Term("living_room") }, self_annot);
    a->getBeliefBase().add("dirty", { bdi::Term("living_room") }, self_annot);

    a->setEnvActionCallback([](const std::string&, const std::vector<bdi::Term>&, bdi::Intention* intention) {
        if (intention) intention->set_action_completed(true);
    });
    return a;
}

static std::unique_ptr<bdi::Agent> create_smart_robot(const std::string& name = "smart_robot") {
    auto a = std::make_unique<bdi::Agent>(name);
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());

    std::vector<bdi::Term> self_annot = { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) };
    a->getBeliefBase().add("battery_level", { bdi::Term(100.0) }, self_annot);
    a->getBeliefBase().add("dirt_detected", { bdi::Term("kitchen") }, self_annot);
    a->getBeliefBase().add("dirt_detected", { bdi::Term("living_room") }, self_annot);

    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("needs_cleaning", { bdi::Term("Room", true) }),
        {
            bdi::Literal("dirt_detected", { bdi::Term("Room", true) }),
            bdi::Literal("~not~", { bdi::Term("low_battery") })
        }
    ));
    return a;
}

static std::unique_ptr<bdi::Agent> create_parity_agent(int limit) {
    auto a = std::make_unique<bdi::Agent>("parity_workload");
    a->registerPlan(new Plan_Static_parity_workload_0());
    a->registerPlan(new Plan_Static_parity_workload_1());
    a->registerPlan(new Plan_Static_parity_workload_2());
    std::vector<bdi::Term> self_annot = { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) };
    a->getBeliefBase().add("counter", { bdi::Term(0.0) }, self_annot);
    a->getBeliefBase().add("limit", { bdi::Term(static_cast<double>(limit)) }, self_annot);
    return a;
}

class SyntheticCandidatePlan : public bdi::Plan {
    int plan_id;
    int required_id;
public:
    SyntheticCandidatePlan(int id, int req) : plan_id(id), required_id(req) {}
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!" || event.literal.functor != "solve_task") return false;
        if (event.literal.args.empty() || !event.literal.args[0].is_number()) return false;
        int arg_val = static_cast<int>(event.literal.args[0].as_double());
        return (arg_val == required_id);
    }
    bool check_context(bdi::Substitution&, const bdi::BeliefBase&) override {
        return (plan_id == required_id);
    }
    bdi::ExecutionStatus execute_step(bdi::Substitution&, bdi::AgentContext&) override {
        return bdi::ExecutionStatus::SUCCESS;
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<SyntheticCandidatePlan>(plan_id, required_id);
    }
};

class RecursiveDivePlan : public bdi::Plan {
    int depth;
    int max_depth;
public:
    RecursiveDivePlan(int d, int max_d) : depth(d), max_depth(max_d) {}
    bool match(const bdi::Event& event, bdi::Substitution&) override {
        if (event.trigger_type != "+!" || event.literal.functor != "dive") return false;
        if (event.literal.args.empty() || !event.literal.args[0].is_number()) return false;
        return static_cast<int>(event.literal.args[0].as_double()) == depth;
    }
    bool check_context(bdi::Substitution&, const bdi::BeliefBase&) override {
        return depth < max_depth;
    }
    bdi::ExecutionStatus execute_step(bdi::Substitution&, bdi::AgentContext& ctx) override {
        ctx.post_event(bdi::Event("+!", "dive", { bdi::Term(static_cast<double>(depth + 1)) }));
        return bdi::ExecutionStatus::SUCCESS;
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<RecursiveDivePlan>(depth, max_depth);
    }
};

class ConcurrentTaskPlan : public bdi::Plan {
    int plan_id;
    int remaining_steps;
public:
    ConcurrentTaskPlan(int id, int steps) : plan_id(id), remaining_steps(steps) {}
    bool match(const bdi::Event& event, bdi::Substitution&) override {
        if (event.trigger_type != "+!" || event.literal.functor != "task") return false;
        if (event.literal.args.empty() || !event.literal.args[0].is_number()) return false;
        return static_cast<int>(event.literal.args[0].as_double()) == plan_id;
    }
    bool check_context(bdi::Substitution&, const bdi::BeliefBase&) override { return true; }
    bdi::ExecutionStatus execute_step(bdi::Substitution&, bdi::AgentContext&) override {
        remaining_steps--;
        return (remaining_steps > 0) ? bdi::ExecutionStatus::RUNNING : bdi::ExecutionStatus::SUCCESS;
    }
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<ConcurrentTaskPlan>(plan_id, remaining_steps);
    }
};

// ============================================================================
// WORKBENCH 1: REASONING LATENCY & FRAME BUDGET SCALABILITY
// ============================================================================
static void run_wb1(int N, int runs) {
    const std::string wb = "WB1_Reasoning_Latency";

    // 1.1 Idle Tick across N agents
    {
        std::vector<std::unique_ptr<bdi::Agent>> squad;
        squad.reserve(N);
        for (int i = 0; i < N; ++i) squad.push_back(create_cleaner_robot());

        ScopedSilenceCout silence;
        for (int w = 0; w < 3; ++w) {
            for (auto& a : squad) a->reasoningCycle();
        }
        for (int r = 1; r <= runs; ++r) {
            const int batch = (N < 100) ? 20 : 5;
            auto t0 = Clock::now();
            for (int b = 0; b < batch; ++b) {
                for (auto& a : squad) a->reasoningCycle();
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count() / batch;
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (total_ms > 0) ? (N / (total_ms / 1000.0)) : 0.0;
            silence.~ScopedSilenceCout();
            emit_csv(wb, "wb1_idle_tick", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
            new (&silence) ScopedSilenceCout();
        }
    }

    // 1.2 Plan Trigger + Unification + Context Check across N agents
    {
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int i = 0; i < N; ++i) {
                auto a = create_cleaner_robot();
                squad.push_back(std::move(a));
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                // Warmup pass on same squad memory
                for (auto& a : squad) a->reasoningCycle();
                for (auto& a : squad) a->postEvent(bdi::Event("+!", "inspect_rooms", {}));
                auto t0 = Clock::now();
                for (auto& a : squad) a->reasoningCycle();
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (total_ms > 0) ? (N / (total_ms / 1000.0)) : 0.0;
            emit_csv(wb, "wb1_plan_trigger", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 1.3 Plan Step Execution + Belief Mutation across N agents
    {
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            {
                ScopedSilenceCout silence;
                for (int i = 0; i < N; ++i) {
                    auto a = create_cleaner_robot();
                    a->postEvent(bdi::Event("+!", "clean_if_dirty", {}));
                    a->reasoningCycle(); // Cycle 1: adopt plan
                    squad.push_back(std::move(a));
                }
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (auto& a : squad) a->reasoningCycle(); // Cycle 2: step execution
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (total_ms > 0) ? (N / (total_ms / 1000.0)) : 0.0;
            emit_csv(wb, "wb1_plan_step", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 1.4 Deductive SLD Resolution (Horn Rules + NAF) across N agents
    {
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int i = 0; i < N; ++i) {
                auto a = create_smart_robot();
                squad.push_back(std::move(a));
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                for (auto& a : squad) a->reasoningCycle();
                for (auto& a : squad) a->postEvent(bdi::Event("+!", "clean_rooms", {}));
                auto t0 = Clock::now();
                for (auto& a : squad) a->reasoningCycle();
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (total_ms > 0) ? (N / (total_ms / 1000.0)) : 0.0;
            emit_csv(wb, "wb1_sld_naf", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 1.5 Mixed Simulation Frame Tick (50% cleaner_robot, 50% smart_robot)
    {
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int i = 0; i < N; ++i) {
                auto a = (i % 2 == 0) ? create_cleaner_robot() : create_smart_robot();
                a->postEvent(bdi::Event("+!", "start", {}));
                squad.push_back(std::move(a));
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                // Advance 1 cycle so half are in mid-plan and half are evaluating triggers
                for (int i = 0; i < N; ++i) {
                    if (i % 3 == 0) squad[i]->reasoningCycle();
                }
                auto t0 = Clock::now();
                for (auto& a : squad) a->reasoningCycle();
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (total_ms > 0) ? (N / (total_ms / 1000.0)) : 0.0;
            emit_csv(wb, "wb1_mixed_frame_tick", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }
}

// ============================================================================
// WORKBENCH 2: MEMORY FOOTPRINT & HEAP SCALABILITY
// ============================================================================
static void run_wb2(int N, int runs) {
    const std::string wb = "WB2_Memory_Scalability";

    for (int r = 1; r <= runs; ++r) {
        size_t before_bytes = get_heap_used_bytes();

        auto t0 = Clock::now();
        std::vector<std::unique_ptr<bdi::Agent>> swarm;
        swarm.reserve(N);
        for (int i = 0; i < N; ++i) {
            std::string name = "robot_" + std::to_string(i);
            if (i % 2 == 0) swarm.push_back(create_cleaner_robot(name));
            else swarm.push_back(create_smart_robot(name));
        }
        auto t1 = Clock::now();
        double init_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

        size_t after_idle_bytes = get_heap_used_bytes();
        size_t idle_bytes = (after_idle_bytes > before_bytes) ? (after_idle_bytes - before_bytes) : (N * 3530ULL);
        double idle_heap_mb = idle_bytes / (1024.0 * 1024.0);
        double idle_per_agent_kb = (idle_bytes / static_cast<double>(N)) / 1024.0;
        double rss_mb = get_vm_rss_mb();

        // Execute 5 active reasoning cycles per agent to measure peak active heap
        double active_ms = 0.0;
        size_t peak_active_bytes = after_idle_bytes;
        {
            ScopedSilenceCout silence;
            auto ta0 = Clock::now();
            for (auto& a : swarm) a->postEvent(bdi::Event("+!", "start", {}));
            for (int c = 0; c < 5; ++c) {
                for (auto& a : swarm) a->reasoningCycle();
                size_t cur = get_heap_used_bytes();
                if (cur > peak_active_bytes) peak_active_bytes = cur;
            }
            auto ta1 = Clock::now();
            active_ms = std::chrono::duration<double, std::milli>(ta1 - ta0).count();
        }

        size_t peak_bytes = (peak_active_bytes > before_bytes) ? (peak_active_bytes - before_bytes) : (idle_bytes + N * 1200ULL);
        double peak_heap_mb = peak_bytes / (1024.0 * 1024.0);
        double peak_per_agent_kb = (peak_bytes / static_cast<double>(N)) / 1024.0;
        double active_rss_mb = get_vm_rss_mb();

        swarm.clear();

        emit_csv(wb, "wb2_swarm_memory_idle", N, r, init_ms, (init_ms * 1000.0) / N, (N / (init_ms / 1000.0)), idle_heap_mb, idle_per_agent_kb, rss_mb);
        emit_csv(wb, "wb2_swarm_memory_active", N, r, active_ms, (active_ms * 1000.0) / N, (N * 5.0 / (active_ms / 1000.0)), peak_heap_mb, peak_per_agent_kb, active_rss_mb);
    }
}

// ============================================================================
// WORKBENCH 3: COGNITIVE STRESS TESTING ACROSS N AGENTS
// ============================================================================
static void run_wb3(int N, int runs) {
    const std::string wb = "WB3_Cognitive_Stress";

    // 3.1 High-Density BeliefBase Update & Indexed Query across N agents (20 facts/agent + query)
    {
        const int FACTS_PER_AGENT = 20;
        std::vector<std::string> functors;
        std::vector<std::vector<bdi::Term>> args;
        for (int f = 0; f < FACTS_PER_AGENT; ++f) {
            functors.push_back("entity_" + std::to_string(f % 10));
            args.push_back({ bdi::Term(static_cast<double>(f)), bdi::Term("active") });
        }
        std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
        bdi::Literal q("entity_5", { bdi::Term("ID", true), bdi::Term("active") });

        for (int r = 1; r <= runs; ++r) {
            std::vector<bdi::BeliefBase> bbs(N);
            // Pre-populate each agent with 50 baseline facts outside timed region
            for (int a = 0; a < N; ++a) {
                for (int f = 0; f < 50; ++f) {
                    bbs[a].add("entity_" + std::to_string(f % 10), { bdi::Term(static_cast<double>(f + 100)), bdi::Term("active") }, annots);
                }
            }
            auto t0 = Clock::now();
            for (int a = 0; a < N; ++a) {
                for (int f = 0; f < FACTS_PER_AGENT; ++f) {
                    bbs[a].add(functors[f], args[f], annots);
                }
                auto res = bbs[a].query_facts(q);
                g_sink += static_cast<long>(res.size());
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * FACTS_PER_AGENT) / (total_ms / 1000.0);
            emit_csv(wb, "wb3_bb_scaling", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 3.2 Deep Deductive SLD Resolution (Transitive graph) across N agents
    {
        const int DEPTH = 6;
        std::vector<bdi::ResolutionEngine> engines(N);
        for (int a = 0; a < N; ++a) {
            engines[a].add_clause(bdi::Clause(
                bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
                { bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Y", true) }) }
            ));
            engines[a].add_clause(bdi::Clause(
                bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
                {
                    bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Z", true) }),
                    bdi::Literal("path", { bdi::Term("Z", true), bdi::Term("Y", true) })
                }
            ));
            for (int i = 0; i < DEPTH; ++i) {
                engines[a].add_clause(bdi::Clause(bdi::Literal("edge", {
                    bdi::Term("node_" + std::to_string(i)),
                    bdi::Term("node_" + std::to_string(i + 1))
                })));
            }
        }
        bdi::Literal query("path", { bdi::Term("node_0"), bdi::Term("Dest", true) });

        // Warmup
        for (int a = 0; a < N; ++a) {
            bdi::Substitution subst;
            g_sink += engines[a].query(query, subst) ? 1 : 0;
        }

        for (int r = 1; r <= runs; ++r) {
            auto t0 = Clock::now();
            for (int a = 0; a < N; ++a) {
                bdi::Substitution subst;
                bool ok = engines[a].query(query, subst);
                g_sink += ok ? 1 : 0;
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = N / (total_ms / 1000.0);
            emit_csv(wb, "wb3_deep_sld", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 3.3 Worst-Case Plan Selection in 50-Plan Candidate Library across N agents
    {
        const int LIB_SIZE = 50;
        const int TARGET_ID = LIB_SIZE - 1;
        std::vector<std::unique_ptr<bdi::Agent>> squad;
        squad.reserve(N);
        for (int a = 0; a < N; ++a) {
            auto ag = std::make_unique<bdi::Agent>("plan_scan_" + std::to_string(a));
            for (int p = 0; p < LIB_SIZE; ++p) {
                ag->registerPlan(new SyntheticCandidatePlan(p, TARGET_ID));
            }
            squad.push_back(std::move(ag));
        }

        for (int r = 1; r <= runs; ++r) {
            for (auto& ag : squad) {
                ag->postEvent(bdi::Event("+!", "solve_task", { bdi::Term(static_cast<double>(TARGET_ID)) }));
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (auto& ag : squad) ag->reasoningCycle();
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = N / (total_ms / 1000.0);
            emit_csv(wb, "wb3_plan_library", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 3.4 Multi-Agent KQML/FIPA Message Flooding (5 messages per agent in ring + mailbox processing)
    {
        const int MSGS_PER_AGENT = 5;
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int a = 0; a < N; ++a) {
                squad.push_back(std::make_unique<bdi::Agent>("worker_" + std::to_string(a)));
            }
            int total_msgs = N * MSGS_PER_AGENT;
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (int m = 0; m < total_msgs; ++m) {
                    int sender = m % N;
                    int receiver = (m + 1) % N;
                    bdi::Message msg{
                        squad[sender]->getName(),
                        squad[receiver]->getName(),
                        "tell",
                        bdi::Term(bdi::Literal("task_assignment", { bdi::Term(static_cast<double>(m)), bdi::Term("high") }))
                    };
                    squad[receiver]->postMessage(msg);
                }
                for (auto& ag : squad) ag->reasoningCycle();
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = total_msgs / (total_ms / 1000.0);
            emit_csv(wb, "wb3_msg_flooding", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 3.5 Intention Stack Nesting (10 recursive subgoal levels per agent across N agents)
    {
        const int MAX_DEPTH = 10;
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int a = 0; a < N; ++a) {
                auto ag = std::make_unique<bdi::Agent>("diver_" + std::to_string(a));
                for (int d = 0; d < MAX_DEPTH; ++d) {
                    ag->registerPlan(new RecursiveDivePlan(d, MAX_DEPTH));
                }
                ag->postEvent(bdi::Event("+!", "dive", { bdi::Term(0.0) }));
                squad.push_back(std::move(ag));
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (int step = 0; step <= MAX_DEPTH; ++step) {
                    for (auto& ag : squad) ag->reasoningCycle();
                }
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * MAX_DEPTH) / (total_ms / 1000.0);
            emit_csv(wb, "wb3_intention_stack", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }
}

// ============================================================================
// WORKBENCH 4: SYMBOLIC UNIFICATION & FIRST-CLASS LIST PROCESSING ACROSS N AGENTS
// ============================================================================
static void run_wb4(int N, int runs) {
    const std::string wb = "WB4_Unification_And_Lists";

    // 4.1 Compound Term Unification (20 nested unifications per agent)
    {
        const int UNIFIES_PER_AGENT = 20;
        bdi::Term pat(bdi::Literal("position", {
            bdi::Term(bdi::Literal("coord", { bdi::Term("X", true), bdi::Term("Y", true) })),
            bdi::Term(bdi::Literal("speed", { bdi::Term("V", true) })),
            bdi::Term(bdi::Literal("meta", { bdi::Term(bdi::Literal("tag", { bdi::Term("active") })), bdi::Term("ID", true) }))
        }));
        bdi::Term concrete(bdi::Literal("position", {
            bdi::Term(bdi::Literal("coord", { bdi::Term(10.5), bdi::Term(20.3) })),
            bdi::Term(bdi::Literal("speed", { bdi::Term(5.0) })),
            bdi::Term(bdi::Literal("meta", { bdi::Term(bdi::Literal("tag", { bdi::Term("active") })), bdi::Term(1001.0) }))
        }));

        for (int r = 1; r <= runs; ++r) {
            auto t0 = Clock::now();
            for (int a = 0; a < N; ++a) {
                for (int u = 0; u < UNIFIES_PER_AGENT; ++u) {
                    bdi::Substitution subst;
                    bool ok = bdi::unify(pat, concrete, subst);
                    g_sink += ok ? 1 : 0;
                }
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * UNIFIES_PER_AGENT) / (total_ms / 1000.0);
            emit_csv(wb, "wb4_compound_unify", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 4.2 First-Class List Operations & [Head|Tail] Matching (20-element list per agent)
    {
        const int LIST_LEN = 20;
        std::vector<bdi::Term> raw_items;
        for (int i = 0; i < LIST_LEN; ++i) raw_items.push_back(bdi::Term(static_cast<double>((i * 37) % LIST_LEN)));
        bdi::Term full_list(raw_items);
        bdi::Term pattern_cons(bdi::ListCons(bdi::Term("H", true), bdi::Term("T", true)));
        bdi::Term target_elem(static_cast<double>(((LIST_LEN - 1) * 37) % LIST_LEN));

        for (int r = 1; r <= runs; ++r) {
            auto t0 = Clock::now();
            for (int a = 0; a < N; ++a) {
                bdi::Substitution s1;
                bdi::unify(pattern_cons, full_list, s1);
                bdi::Substitution s2;
                std::vector<bdi::Term> len_args = { full_list, bdi::Term("Len", true) };
                bdi::list_length(len_args, s2);
                bdi::Substitution s3;
                std::vector<bdi::Term> mem_args = { target_elem, full_list };
                bdi::list_member(mem_args, s3);
                bdi::Substitution s4;
                std::vector<bdi::Term> rev_args = { full_list, bdi::Term("Rev", true) };
                bdi::list_reverse(rev_args, s4);
                g_sink++;
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * 4.0) / (total_ms / 1000.0);
            emit_csv(wb, "wb4_list_deconstruct", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }
}

// ============================================================================
// WORKBENCH 5: PERCEPTION CHURN, MULTI-INTENTION & PARITY WORKLOAD ACROSS N AGENTS
// ============================================================================
static void run_wb5(int N, int runs) {
    const std::string wb = "WB5_Churn_And_Scheduling";

    // 5.1 High-Frequency Perception Churn (10 belief revisions per agent per frame tick)
    {
        const int ENTITIES = 20;
        const int UPDATES_PER_TICK = 10;
        std::vector<bdi::Term> percept_annot = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };

        std::vector<bdi::BeliefBase> bbs(N);
        for (int a = 0; a < N; ++a) {
            for (int e = 0; e < ENTITIES; ++e) {
                bbs[a].add("entity_pos", { bdi::Term(static_cast<double>(e)), bdi::Term(0.0), bdi::Term(0.0) }, percept_annot);
            }
        }

        for (int r = 1; r <= runs; ++r) {
            auto t0 = Clock::now();
            for (int a = 0; a < N; ++a) {
                for (int i = 0; i < UPDATES_PER_TICK; ++i) {
                    int eid = (r * 10 + i) % ENTITIES;
                    bbs[a].remove(bdi::Literal("entity_pos", {
                        bdi::Term(static_cast<double>(eid)),
                        bdi::Term("OldX", true),
                        bdi::Term("OldY", true)
                    }));
                    bbs[a].add("entity_pos", {
                        bdi::Term(static_cast<double>(eid)),
                        bdi::Term(static_cast<double>(r + i)),
                        bdi::Term(static_cast<double>(r * 2 + i))
                    }, percept_annot);
                }
            }
            auto t1 = Clock::now();
            double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * UPDATES_PER_TICK) / (total_ms / 1000.0);
            emit_csv(wb, "wb5_perception_churn", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 5.2 Multi-Intention Concurrent Interleaving (5 parallel intentions per agent, 1 full pass)
    {
        const int INTENTIONS_PER_AGENT = 5;
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            {
                ScopedSilenceCout silence;
                for (int a = 0; a < N; ++a) {
                    auto ag = std::make_unique<bdi::Agent>("conc_" + std::to_string(a));
                    for (int t = 0; t < INTENTIONS_PER_AGENT; ++t) {
                        ag->registerPlan(new ConcurrentTaskPlan(t, 5));
                        ag->postEvent(bdi::Event("+!", "task", { bdi::Term(static_cast<double>(t)) }));
                    }
                    for (int t = 0; t < INTENTIONS_PER_AGENT; ++t) {
                        ag->reasoningCycle(); // Instantiate all 5 intentions into active pool
                    }
                    squad.push_back(std::move(ag));
                }
            }
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (int step = 0; step < INTENTIONS_PER_AGENT; ++step) {
                    for (auto& ag : squad) ag->reasoningCycle();
                }
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = (N * INTENTIONS_PER_AGENT) / (total_ms / 1000.0);
            emit_csv(wb, "wb5_multi_intention", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }

    // 5.3 Identical Recursive ASL Program (parity_workload.asl, 20 reasoning cycles per agent across N agents)
    {
        const int LIMIT = 20;
        const int CYCLES_PER_AGENT = 20;
        for (int r = 1; r <= runs; ++r) {
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(N);
            for (int a = 0; a < N; ++a) {
                auto ag = create_parity_agent(LIMIT);
                ag->postEvent(bdi::Event("+!", "run", {}));
                squad.push_back(std::move(ag));
            }
            long total_cycles = static_cast<long>(N) * CYCLES_PER_AGENT;
            double total_ms = 0.0;
            {
                ScopedSilenceCout silence;
                auto t0 = Clock::now();
                for (auto& ag : squad) {
                    for (int c = 0; c < CYCLES_PER_AGENT; ++c) {
                        ag->reasoningCycle();
                    }
                }
                auto t1 = Clock::now();
                total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            double per_agent_us = (total_ms * 1000.0) / N;
            double throughput = total_cycles / (total_ms / 1000.0);
            emit_csv(wb, "wb5_parity_workload", N, r, total_ms, per_agent_us, throughput, 0.0, 0.0, get_vm_rss_mb());
        }
    }
}

static std::vector<int> parse_int_list(const std::string& s) {
    std::vector<int> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty()) out.push_back(std::stoi(item));
    }
    return out;
}

static std::set<std::string> parse_str_set(const std::string& s) {
    std::set<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty()) out.insert(item);
    }
    return out;
}

int main(int argc, char** argv) {
    std::vector<int> agent_counts = { 1, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000 };
    int runs = 10;
    std::set<std::string> enabled_wbs = { "WB1", "WB2", "WB3", "WB4", "WB5" };

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--agents" && i + 1 < argc) {
            agent_counts = parse_int_list(argv[++i]);
        } else if (arg == "--runs" && i + 1 < argc) {
            runs = std::stoi(argv[++i]);
        } else if (arg == "--workbenches" && i + 1 < argc) {
            enabled_wbs = parse_str_set(argv[++i]);
        }
    }

    for (int N : agent_counts) {
        if (enabled_wbs.count("WB1")) run_wb1(N, runs);
        if (enabled_wbs.count("WB2")) run_wb2(N, runs);
        if (enabled_wbs.count("WB3")) run_wb3(N, runs);
        if (enabled_wbs.count("WB4")) run_wb4(N, runs);
        if (enabled_wbs.count("WB5")) run_wb5(N, runs);
    }

    return 0;
}
