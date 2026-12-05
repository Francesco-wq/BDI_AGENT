/**
 * @file benchmark_reasoning_cycle.cpp
 * @brief Reasoning Cycle Latency, Micro-Operations, and Frame Budget Benchmark.
 *
 * Measures:
 * 1. Idle reasoning cycle latency (zero-load tick).
 * 2. Plan trigger matching, first-order logic unification, and context guard check.
 * 3. Discrete plan step execution and belief base mutations.
 * 4. Deductive SLD resolution (Horn rules and Negation As Failure).
 * 5. Full multi-agent execution loop and 60 FPS (16.6 ms) / 120 FPS (8.3 ms) budget compliance.
 */
#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "CPP_LIB/bdi_core.hpp"
#include "generated_cpp_file/generated_agent_plans.cpp"

// Statistical aggregation structure for high-resolution timing samples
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

    void print() const {
        std::cout << "\n=======================================================\n";
        std::cout << " BENCHMARK: " << name << "\n";
        std::cout << " (Samples: " << count << " cycles)\n";
        std::cout << "=======================================================\n";
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "  - Mean:                " << std::setw(10) << mean_us << " us (" << mean_us / 1000.0 << " ms)\n";
        std::cout << "  - Median (50%):        " << std::setw(10) << median_us << " us\n";
        std::cout << "  - Minimum:             " << std::setw(10) << min_us << " us\n";
        std::cout << "  - Maximum (Peak):      " << std::setw(10) << max_us << " us (" << max_us / 1000.0 << " ms)\n";
        std::cout << "  - 95th Percentile:     " << std::setw(10) << p95_us << " us\n";
        std::cout << "  - 99th Percentile:     " << std::setw(10) << p99_us << " us\n";
        std::cout << "  - Standard Deviation:  " << std::setw(10) << stddev_us << " us\n";
        
        // Frame Budget comparison with 60 FPS (16.66 ms) and 120 FPS (8.33 ms)
        double pct_60fps = (mean_us / 16666.67) * 100.0;
        double pct_120fps = (mean_us / 8333.33) * 100.0;
        double pct_ai_budget = (mean_us / 1500.0) * 100.0; // 1.5ms recommended AI budget
        
        std::cout << "  [FRAME RATE ANALYSIS]\n";
        std::cout << "    * 60 FPS Frame Impact (16.6 ms): " << std::setprecision(3) << pct_60fps << " %\n";
        std::cout << "    * 120 FPS Frame Impact (8.3 ms): " << std::setprecision(3) << pct_120fps << " %\n";
        std::cout << "    * AI Budget Impact (1.5 ms):     " << std::setprecision(3) << pct_ai_budget << " %\n";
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
    double stddev = std::sqrt(sq_sum / n);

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
    return s;
}

// Mock of the game environment (Godot Engine)
// Simulates completion of environment actions (e.g., move, clean)
struct GameEnvironmentMock {
    void on_action(const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        if (intention) {
            intention->set_action_completed(true);
        }
    }
};

static GameEnvironmentMock g_env_mock;

// Utility function to create a configured cleaner_robot
std::unique_ptr<bdi::Agent> create_cleaner_robot() {
    auto a = std::make_unique<bdi::Agent>("cleaner_robot");
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());

    a->getBeliefBase().add("battery", { bdi::Term(100.0) });
    a->getBeliefBase().add("position", { bdi::Term("chargestation") });
    a->getBeliefBase().add("room", { bdi::Term("kitchen") });
    a->getBeliefBase().add("room", { bdi::Term("living_room") });
    a->getBeliefBase().add("dirty", { bdi::Term("living_room") });

    // Connect real environment callback:
    a->setEnvActionCallback([](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        g_env_mock.on_action(act, args, intention);
    });

    return a;
}

// Utility function to create a smart_robot with Horn rules
std::unique_ptr<bdi::Agent> create_smart_robot() {
    auto a = std::make_unique<bdi::Agent>("smart_robot");
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());

    a->getBeliefBase().add("battery_level", { bdi::Term(15.0) });
    a->getBeliefBase().add("dirt_detected", { bdi::Term("kitchen") });
    a->getBeliefBase().add("dirt_detected", { bdi::Term("living_room") });

    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("low_battery", {}),
        { bdi::Literal("battery_level", { bdi::Term("B", true) }) }
    ));
    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("needs_cleaning", { bdi::Term("Room", true) }),
        {
            bdi::Literal("dirt_detected", { bdi::Term("Room", true) }),
            bdi::Literal("~not~", { bdi::Term("low_battery") })
        }
    ));
    return a;
}

int main() {
    // -------------------------------------------------------------------------
    // CONSOLE I/O REDIRECTION
    // To prevent terminal printing overhead from artificially inflating the
    // sub-microsecond timing measurements, std::cout is redirected to an
    // in-memory dummy stream during timed loops.
    // -------------------------------------------------------------------------
    std::streambuf* orig_cout = std::cout.rdbuf();
    std::stringstream dummy_stream;

    std::cout << "===============================================================\n";
    std::cout << "   SCIENTIFIC BENCHMARK: BDI REASONING LATENCY (VESNAPRO)      \n";
    std::cout << "   Suitability Verification for 60 FPS and 120 FPS Game Loops  \n";
    std::cout << "===============================================================\n";

    // =========================================================================
    // EVALUATION 1: IDLE REASONING CYCLE (ZERO-LOAD TICK)
    // Measures the baseline cost of an inactive agent tick when no events,
    // active intentions, or pending goals require processing.
    // Sample size: 100,000 cycles.
    // =========================================================================
    {
        auto agent = create_cleaner_robot();
        const int iterations = 100000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf()); // Silence console output during timing
        for (int i = 0; i < iterations; ++i) {
            auto t0 = std::chrono::high_resolution_clock::now(); // START TIMER
            agent->reasoningCycle();                             // EXECUTE TICK
            auto t1 = std::chrono::high_resolution_clock::now(); // STOP TIMER
            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout); // Restore console output for reporting

        // Compute and display statistical distribution (mean, median, p95, p99, max)
        auto stats = compute_stats("1. Idle Cycle (Zero Load Tick)", times_us);
        stats.print();
    }

    // =========================================================================
    // EVALUATION 2: PLAN TRIGGER MATCHING, UNIFICATION & CONTEXT CHECK
    // Measures the complete cognitive selection phase when an external event is
    // received: trigger pattern matching, Tarjan Disjoint-Set term unification,
    // logical context guard check against the BeliefBase, and intention adoption.
    // Sample size: 10,000 independent agent evaluations.
    // =========================================================================
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "inspect_rooms", {})); // Post triggering event

            auto t0 = std::chrono::high_resolution_clock::now(); // START TIMER
            agent->reasoningCycle();                             // TRIGGER MATCH + UNIFICATION + CONTEXT CHECK
            auto t1 = std::chrono::high_resolution_clock::now(); // STOP TIMER

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("2. Plan Trigger Matching + Unification + Context Check", times_us);
        stats.print();
    }

    // =========================================================================
    // EVALUATION 3: DISCRETE PLAN STEP EXECUTION & BELIEF MUTATION
    // Measures the latency of advancing an adopted intention by one step in the
    // synthesized C++ finite-state machine (switch-case dispatcher) and updating
    // mental state (inserting/removing beliefs from the BeliefBase).
    // Sample size: 10,000 cycles.
    // =========================================================================
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "clean_if_dirty", {}));
            agent->reasoningCycle(); // Cycle 1 (un-timed): trigger matching & plan adoption

            auto t0 = std::chrono::high_resolution_clock::now(); // START TIMER
            agent->reasoningCycle();                             // Cycle 2 (timed): execute step & mutate beliefs
            auto t1 = std::chrono::high_resolution_clock::now(); // STOP TIMER

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("3. Plan Step Execution (run_step + Belief Mutation)", times_us);
        stats.print();
    }

    // =========================================================================
    // EVALUATION 4: DEDUCTIVE SLD RESOLUTION (HORN RULES + NAF)
    // Evaluates embedded Prolog-style resolution on recursive Horn rules with
    // Negation As Failure (NAF) checks over the agent's ResolutionEngine.
    // Sample size: 10,000 cycles.
    // =========================================================================
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_smart_robot();
            agent->postEvent(bdi::Event("+!", "clean_rooms", {})); // Triggers plan with Horn rule guard

            auto t0 = std::chrono::high_resolution_clock::now(); // START TIMER
            agent->reasoningCycle();                             // SLD RESOLUTION ON HORN RULES
            auto t1 = std::chrono::high_resolution_clock::now(); // STOP TIMER

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("4. Deductive SLD Resolution (Horn Rules + NAF)", times_us);
        stats.print();
    }

    // =========================================================================
    // EVALUATION 5: FULL AGENT SIMULATION (MIXED COGNITIVE PHASES)
    // Profiles real multi-cycle operational missions (start -> inspect -> clean)
    // across 1,000 independent agent runs of 30 consecutive ticks each
    // (total of 30,000 measured deliberative cycles).
    // =========================================================================
    {
        const int agent_runs = 1000;
        std::vector<double> all_cycles_us;
        all_cycles_us.reserve(agent_runs * 30);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int r = 0; r < agent_runs; ++r) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "start", {}));

            for (int c = 0; c < 30; ++c) {
                auto t0 = std::chrono::high_resolution_clock::now(); // START TIMER
                agent->reasoningCycle();                             // FULL MISSION DELIBERATION
                auto t1 = std::chrono::high_resolution_clock::now(); // STOP TIMER
                double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
                all_cycles_us.push_back(dur_us);
            }
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("5. Full Agent Simulation (Mixed Cycles)", all_cycles_us);
        stats.print();
    }

    // =========================================================================
    // EVALUATION 6: PER-FRAME MULTI-AGENT SCALABILITY (60 / 120 FPS BUDGETS)
    // Simulates concurrent agent populations (1 to 1,000 agents) executing
    // simultaneously within a single game engine frame tick (200 frame repetitions).
    // Measures total deliberation time per frame and percentage of a 60 FPS
    // budget (16.66 ms) consumed by the entire agent squad.
    // =========================================================================
    std::cout << "\n=======================================================\n";
    std::cout << " 6. MULTI-AGENT SCALABILITY IN THE SAME FRAME TICK\n";
    std::cout << " (Verifies how many agents can run within a single frame)\n";
    std::cout << "=======================================================\n";
    std::cout << std::left << std::setw(15) << "Agent Count"
              << std::setw(20) << "Frame Time (us)"
              << std::setw(20) << "Frame Time (ms)"
              << std::setw(20) << "% of 16.6ms (60 FPS)"
              << std::setw(20) << "Within Budget?" << "\n";
    std::cout << "---------------------------------------------------------------------------------------\n";

    std::vector<int> agent_counts = {1, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000};
    const int frame_repetitions = 100;

    std::cout.rdbuf(dummy_stream.rdbuf());
    for (int count : agent_counts) {
        std::vector<double> frame_times_us;
        frame_times_us.reserve(frame_repetitions);

        for (int rep = 0; rep < frame_repetitions; ++rep) {
            // Instantiate the squad outside the frame timer:
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(count);
            for (int i = 0; i < count; ++i) {
                auto a = (i % 2 == 0) ? create_cleaner_robot() : create_smart_robot();
                if (rep == 0) {
                    a->postEvent(bdi::Event("+!", "start", {}));
                } else if (rep % 2 == 0) {
                    a->postEvent(bdi::Event("+!", "inspect_rooms", {}));
                }
                squad.push_back(std::move(a));
            }

            // Time exclusively the synchronous single-frame tick across all agents:
            auto t0 = std::chrono::high_resolution_clock::now(); // START FRAME TIMER
            for (auto& a : squad) {
                a->reasoningCycle();                             // EXECUTE 1 COGNITIVE TICK PER AGENT
            }
            auto t1 = std::chrono::high_resolution_clock::now(); // STOP FRAME TIMER
            double frame_dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            frame_times_us.push_back(frame_dur_us);
        }

        // Aggregate frame statistics across the 200 repetitions
        double avg_frame_us = std::accumulate(frame_times_us.begin(), frame_times_us.end(), 0.0) / frame_times_us.size();
        double avg_frame_ms = avg_frame_us / 1000.0;
        double pct_60fps = (avg_frame_us / 16666.67) * 100.0;
        bool ok = avg_frame_ms <= 1.5; // Compliant with recommended 1.5 ms AI frame slice

        std::cout.rdbuf(orig_cout);
        std::cout << std::left << std::setw(15) << count
                  << std::fixed << std::setprecision(2)
                  << std::setw(20) << avg_frame_us
                  << std::setw(20) << avg_frame_ms
                  << std::setw(20) << pct_60fps
                  << (ok ? "YES (Optimal)" : (avg_frame_ms <= 16.6 ? "YES (High Load)" : "NO (Exceeds Frame)")) << "\n";
        std::cout.rdbuf(dummy_stream.rdbuf());
    }
    std::cout.rdbuf(orig_cout);

    std::cout << "\n=======================================================\n";
    std::cout << " BENCHMARK EXECUTION COMPLETED SUCCESSFULLY.\n";
    std::cout << "=======================================================\n";

    return 0;
}
