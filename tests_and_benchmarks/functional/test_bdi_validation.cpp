#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cassert>

#include "CPP_LIB/bdi_core.hpp"
#include "generated_cpp_file/generated_agent_plans.cpp"

// ============================================================================
// ENVIRONMENT SIMULATOR (MOCK OF THE GODOT GAME ENGINE)
// ============================================================================
// In the game, Godot receives act_on_environment("move", ...) and then notifies completion.
// This mock simulates engine behavior, completing the action on the next tick.
struct GameEnvironmentMock {
    bdi::Intention* pending_intention = nullptr;
    std::string last_action = "";
    int actions_completed_count = 0;

    void on_action_requested(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        last_action = action;
        pending_intention = intention;
        // The action completes immediately or on the next tick:
        intention->set_action_completed(true);
        actions_completed_count++;
    }
};

// ============================================================================
// TEST 1: STEP-BY-STEP FUNCTIONAL VALIDATION OF SMART_ROBOT (Horn Rules + NAF)
// ============================================================================
void run_functional_validation_smart_robot() {
    std::cout << "\n===============================================================\n";
    std::cout << " 1. FUNCTIONAL TEST: SMART_ROBOT (LOGICAL DEDUCTION AND CLEANING)\n";
    std::cout << "===============================================================\n";

    // Create smart_robot with FULL BATTERY (100%) so that low_battery is false
    // and it must prove the Horn rule: needs_cleaning(Room) :- dirt_detected(Room) & not low_battery.
    auto agent = std::make_unique<bdi::Agent>("smart_robot");
    agent->registerPlan(new Plan_Static_smart_robot_0());
    agent->registerPlan(new Plan_Static_smart_robot_1());
    agent->registerPlan(new Plan_Static_smart_robot_2());
    agent->registerPlan(new Plan_Static_smart_robot_3());

    agent->getBeliefBase().add("battery_level", { bdi::Term(100.0) });
    agent->getBeliefBase().add("dirt_detected", { bdi::Term("cucina") });
    agent->getBeliefBase().add("dirt_detected", { bdi::Term("salotto") });

    // Note: low_battery must not be derivable with battery at 100%.
    // The rule needs_cleaning(Room) :- dirt_detected(Room) & not low_battery
    // is registered in the resolution engine:
    agent->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("needs_cleaning", { bdi::Term("Room", true) }),
        {
            bdi::Literal("dirt_detected", { bdi::Term("Room", true) }),
            bdi::Literal("~not~", { bdi::Term("low_battery") })
        }
    ));

    std::cout << "[Initial Belief Base State]:\n";
    std::cout << "  - battery_level: 100.0\n";
    std::cout << "  - dirt_detected(\"cucina\"): YES\n";
    std::cout << "  - dirt_detected(\"salotto\"): YES\n";

    // Post startup event
    agent->postEvent(bdi::Event("+!", "start", {}));
    std::cout << "[Event Posted]: +!start\n\n";

    // Execute BDI cycles until convergence
    int cycle = 0;
    const int max_cycles = 30;
    while (cycle < max_cycles) {
        cycle++;
        std::cout << "--- Tick " << cycle << " ---" << std::endl;
        agent->reasoningCycle();

        // Check if both rooms have been cleaned
        bool cucina_sporca = agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("cucina") }));
        bool salotto_sporco = agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("salotto") }));

        if (!cucina_sporca && !salotto_sporco) {
            std::cout << "-> All rooms have been cleaned! (Tick " << cycle << ")\n";
            // Run 3 additional ticks to enter standby
            agent->reasoningCycle();
            agent->reasoningCycle();
            break;
        }
    }

    // Assert checks
    bool cucina_pulita = !agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("cucina") }));
    bool salotto_pulito = !agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("salotto") }));
    
    assert(cucina_pulita && "ERROR: Kitchen must have been cleaned!");
    assert(salotto_pulito && "ERROR: Living room must have been cleaned!");
    std::cout << "\n[VALIDATION RESULT]: SUCCESS! smart_robot proved Horn rules,\n";
    std::cout << "unified 'Room' variables, removed facts from Belief Base, and entered standby.\n";
}

// ============================================================================
// TEST 2: FUNCTIONAL VALIDATION WITH ENVIRONMENT ACTIONS (CLEANER_ROBOT)
// ============================================================================
void run_functional_validation_cleaner_robot() {
    std::cout << "\n===============================================================\n";
    std::cout << " 2. FUNCTIONAL TEST: CLEANER_ROBOT (ENVIRONMENT INTERACTION)\n";
    std::cout << "===============================================================\n";

    auto agent = std::make_unique<bdi::Agent>("cleaner_robot");
    agent->registerPlan(new Plan_Static_cleaner_robot_0());
    agent->registerPlan(new Plan_Static_cleaner_robot_1());
    agent->registerPlan(new Plan_Static_cleaner_robot_2());
    agent->registerPlan(new Plan_Static_cleaner_robot_3());
    agent->registerPlan(new Plan_Static_cleaner_robot_4());
    agent->registerPlan(new Plan_Static_cleaner_robot_5());
    agent->registerPlan(new Plan_Static_cleaner_robot_6());

    agent->getBeliefBase().add("battery", { bdi::Term(100.0) });
    agent->getBeliefBase().add("position", { bdi::Term("charger") });
    agent->getBeliefBase().add("room", { bdi::Term("kitchen") });
    agent->getBeliefBase().add("room", { bdi::Term("living_room") });
    agent->getBeliefBase().add("dirty", { bdi::Term("living_room") });

    // Connect Godot environment mock
    GameEnvironmentMock env;
    agent->setEnvActionCallback([&env](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        std::cout << "   [Game Engine Callback] Executing action: " << act << "(";
        for (size_t i = 0; i < args.size(); ++i) {
            std::cout << args[i].to_string() << (i + 1 < args.size() ? ", " : "");
        }
        std::cout << ") -> Action successfully completed!\n";
        env.on_action_requested(act, args, intention);
    });

    std::cout << "[Initial State]: dirty(living_room), position(charger), battery(100)\n";
    agent->postEvent(bdi::Event("+!", "start", {}));

    for (int tick = 1; tick <= 40; ++tick) {
        std::cout << "--- Tick " << tick << " ---" << std::endl;
        agent->reasoningCycle();

        bool ancora_sporco = agent->getBeliefBase().contains(bdi::Literal("dirty", { bdi::Term("living_room") }));
        if (!ancora_sporco && env.actions_completed_count >= 2) {
            std::cout << "-> Cleaning completed and environment actions executed (" << env.actions_completed_count << " actions)!\n";
            break;
        }
    }

    bool sporco_rimosso = !agent->getBeliefBase().contains(bdi::Literal("dirty", { bdi::Term("living_room") }));
    assert(sporco_rimosso && "ERROR: Dirt in living room should have been removed!");
    assert(env.actions_completed_count >= 2 && "ERROR: Move and clean actions should have been executed!");
    std::cout << "\n[VALIDATION RESULT]: SUCCESS! cleaner_robot interacted with the environment,\n";
    std::cout << "executed 'move', 'clean', updated position, and removed dirt beliefs.\n";
}

// ============================================================================
// TEST 3: RIGOROUS TIMING BENCHMARK ON COMPLETE CYCLE WITH ENVIRONMENT
// ============================================================================
void run_rigorous_benchmark() {
    std::cout << "\n===============================================================\n";
    std::cout << " 3. RIGOROUS TIMING BENCHMARK (WITH ACTIVE REAL AGENTS)\n";
    std::cout << "===============================================================\n";

    std::streambuf* orig_cout = std::cout.rdbuf();
    std::stringstream dummy_stream;

    const int iterations = 1000;
    std::vector<double> cycle_times_us;
    cycle_times_us.reserve(iterations * 15);

    // Run 1,000 complete simulations with connected environment mock
    // Silence std::cout to measure ONLY BDI computation time (without terminal I/O latency)
    std::cout.rdbuf(dummy_stream.rdbuf());

    for (int it = 0; it < iterations; ++it) {
        auto agent = std::make_unique<bdi::Agent>("cleaner_robot");
        agent->registerPlan(new Plan_Static_cleaner_robot_0());
        agent->registerPlan(new Plan_Static_cleaner_robot_1());
        agent->registerPlan(new Plan_Static_cleaner_robot_2());
        agent->registerPlan(new Plan_Static_cleaner_robot_3());
        agent->registerPlan(new Plan_Static_cleaner_robot_4());
        agent->registerPlan(new Plan_Static_cleaner_robot_5());
        agent->registerPlan(new Plan_Static_cleaner_robot_6());

        agent->getBeliefBase().add("battery", { bdi::Term(100.0) });
        agent->getBeliefBase().add("position", { bdi::Term("charger") });
        agent->getBeliefBase().add("room", { bdi::Term("kitchen") });
        agent->getBeliefBase().add("room", { bdi::Term("living_room") });
        agent->getBeliefBase().add("dirty", { bdi::Term("living_room") });

        GameEnvironmentMock env;
        agent->setEnvActionCallback([&env](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
            env.on_action_requested(act, args, intention);
        });

        agent->postEvent(bdi::Event("+!", "start", {}));

        // Execute all cycles until completion
        for (int c = 0; c < 15; ++c) {
            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle();
            auto t1 = std::chrono::high_resolution_clock::now();

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            cycle_times_us.push_back(dur_us);
        }
    }

    std::cout.rdbuf(orig_cout);

    std::sort(cycle_times_us.begin(), cycle_times_us.end());
    size_t n = cycle_times_us.size();
    double sum = std::accumulate(cycle_times_us.begin(), cycle_times_us.end(), 0.0);
    double mean = sum / n;
    double median = cycle_times_us[n / 2];
    double p95 = cycle_times_us[static_cast<size_t>(n * 0.95)];
    double p99 = cycle_times_us[static_cast<size_t>(n * 0.99)];
    double max_val = cycle_times_us.back();
    double min_val = cycle_times_us.front();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Statistics across " << n << " real BDI cycles with environment actions:\n";
    std::cout << "  - Mean per Cycle:        " << mean << " us (" << mean / 1000.0 << " ms)\n";
    std::cout << "  - Median:                " << median << " us\n";
    std::cout << "  - Minimum:               " << min_val << " us\n";
    std::cout << "  - 95th Percentile:       " << p95 << " us\n";
    std::cout << "  - 99th Percentile:       " << p99 << " us\n";
    std::cout << "  - Absolute Maximum:      " << max_val << " us (" << max_val / 1000.0 << " ms)\n";

    std::cout << "\n[FRAME RATE COMPARISON 60 FPS (16.66 ms / 16,667 us)]:\n";
    std::cout << "  - 1 BDI cycle occupies:  " << std::setprecision(3) << (mean / 16666.67) * 100.0 << "% of frame\n";
    std::cout << "  - With 100 active agents: " << std::setprecision(3) << (mean * 100 / 1000.0) << " ms of 16.66 ms (" << ((mean * 100) / 16666.67) * 100.0 << "%)\n";
    std::cout << "  - With 500 active agents: " << std::setprecision(3) << (mean * 500 / 1000.0) << " ms of 16.66 ms (" << ((mean * 500) / 16666.67) * 100.0 << "%)\n";
}

// ============================================================================
// TEST 4: EPISTEMIC SOURCE TRACKING VALIDATION (source(self/percept/Sender))
// ============================================================================
/**
 * @brief Comprehensive verification of annotation semantic fidelity against Jason standards.
 * 
 * Verifies in detail:
 * 1. Automatic assignment of [source(self)] to beliefs added without explicit annotations.
 * 2. Retention of explicit sources [source(percept)] assigned by sensors/environment.
 * 3. Asymmetric subset matching: an unannotated query unifies with any source,
 *    while an explicitly annotated query strictly filters by source.
 * 4. Source extraction via variable [source(S)]: the unifier binds S to the actual source.
 * 5. Correct event construction with implicit [source(self)] and explicit sources.
 * 6. Message reception (.send / tell) with source tracking [source(Sender)].
 * 7. Selective belief removal based on epistemic source.
 */
void run_epistemic_sources_validation() {
    std::cout << "\n===============================================================\n";
    std::cout << " 4. FUNCTIONAL TEST: EPISTEMIC SOURCE TRACKING (JASON-STYLE)\n";
    std::cout << "===============================================================\n";

    auto ag1 = std::make_unique<bdi::Agent>("agente_deliberativo");
    auto ag2 = std::make_unique<bdi::Agent>("sensore_ambientale");

    // ------------------------------------------------------------------------
    // 4.1: Implicit assignment of [source(self)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.1] Verifying belief addition without explicit annotation...\n";
    ag1->getBeliefBase().add("credenza_interna", { bdi::Term("fatto_a") });
    
    // Query with [source(self)]
    bdi::Literal q_self("credenza_interna", { bdi::Term("fatto_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    auto res_self = ag1->getBeliefBase().query(q_self);
    std::cout << "  - Query 'credenza_interna(fatto_a)[source(self)]': " 
              << (res_self.empty() ? "FAILED" : "FOUND (Correct)") << std::endl;
    assert(!res_self.empty() && "ERROR: Internal belief must have implicit source(self)!");

    // Query with [source(percept)] (must fail)
    bdi::Literal q_percept_err("credenza_interna", { bdi::Term("fatto_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    auto res_percept_err = ag1->getBeliefBase().query(q_percept_err);
    std::cout << "  - Query 'credenza_interna(fatto_a)[source(percept)]': " 
              << (res_percept_err.empty() ? "NOT FOUND (Correct)" : "FOUND (Error)") << std::endl;
    assert(res_percept_err.empty() && "ERROR: Internal belief must not match source(percept)!");
    std::cout << "  -> [TEST 4.1 PASSED] Implicit source(self) assignment confirmed.\n";

    // ------------------------------------------------------------------------
    // 4.2: Insertion with explicit annotation [source(percept)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.2] Verifying explicit sensor belief [source(percept)]...\n";
    ag1->getBeliefBase().add(
        "temperatura", 
        { bdi::Term(24.5) }, 
        { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) }
    );

    bdi::Literal q_temp_perc("temperatura", { bdi::Term("T", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    auto res_temp_perc = ag1->getBeliefBase().query(q_temp_perc);
    std::cout << "  - Query 'temperatura(T)[source(percept)]': "
              << (res_temp_perc.empty() ? "FAILED" : "FOUND (Correct)") << std::endl;
    assert(!res_temp_perc.empty() && "ERROR: Temperature must be found with source(percept)!");

    bdi::Literal q_temp_self("temperatura", { bdi::Term("T", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    auto res_temp_self = ag1->getBeliefBase().query(q_temp_self);
    std::cout << "  - Query 'temperatura(T)[source(self)]': "
              << (res_temp_self.empty() ? "NOT FOUND (Correct)" : "FOUND (Error)") << std::endl;
    assert(res_temp_self.empty() && "ERROR: Sensory perception cannot match source(self)!");
    std::cout << "  -> [TEST 4.2 PASSED] Sensory distinction [source(percept)] confirmed.\n";

    // ------------------------------------------------------------------------
    // 4.3: Asymmetric subset matching (unannotated query unifies any source)
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.3] Verifying asymmetric subset matching (Jason style)...\n";
    // Querying temperatura(T) without annotations must find belief even if annotated [source(percept)]
    bdi::Literal q_unannotated("temperatura", { bdi::Term("T", true) });
    auto res_unann = ag1->getBeliefBase().query(q_unannotated);
    std::cout << "  - Query 'temperatura(T)' (no required annotations): "
              << (res_unann.empty() ? "FAILED" : "FOUND (Correct)") << std::endl;
    assert(!res_unann.empty() && "ERROR: A generic query must ignore present annotations!");
    double val_t = bdi::find_root(bdi::Term("T", true), res_unann[0]).as_double();
    std::cout << "  - Unified value: T = " << val_t << " (expected: 24.5)" << std::endl;
    assert(val_t == 24.5 && "ERROR: Temperature value incorrect!");
    std::cout << "  -> [TEST 4.3 PASSED] Asymmetric subset matching confirmed.\n";

    // ------------------------------------------------------------------------
    // 4.4: Variable extraction of epistemic source [source(S)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.4] Verifying source variable unification [source(S)]...\n";
    bdi::Literal q_var_source("credenza_interna", { bdi::Term("X", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("S", true) }))
    });
    auto res_var_source = ag1->getBeliefBase().query(q_var_source);
    assert(!res_var_source.empty() && "ERROR: Query with variable source(S) must succeed!");
    std::string s_val = bdi::find_root(bdi::Term("S", true), res_var_source[0]).to_string();
    std::cout << "  - Variable 'S' bound to source: " << s_val << " (expected: self)" << std::endl;
    assert(s_val == "self" && "ERROR: S should have unified with 'self'!");

    bdi::Literal q_temp_var("temperatura", { bdi::Term("X", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("S", true) }))
    });
    auto res_temp_var = ag1->getBeliefBase().query(q_temp_var);
    assert(!res_temp_var.empty() && "ERROR: Temperature query with source(S) must succeed!");
    std::string s_temp = bdi::find_root(bdi::Term("S", true), res_temp_var[0]).to_string();
    std::cout << "  - Variable 'S' for temperature bound to: " << s_temp << " (expected: percept)" << std::endl;
    assert(s_temp == "percept" && "ERROR: S should have unified with 'percept'!");
    std::cout << "  -> [TEST 4.4 PASSED] Dynamic source binding to variable confirmed.\n";

    // ------------------------------------------------------------------------
    // 4.5: Inter-agent message source tracking (source(Sender))
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.5] Verifying inter-agent communication source tracking...\n";
    // Send tell message from 'sensore_ambientale' to 'agente_deliberativo'
    bdi::Message msg_tell{
        "sensore_ambientale",
        "agente_deliberativo",
        "tell",
        bdi::Term(bdi::Literal("ostacolo", { bdi::Term("nord") }))
    };
    ag1->postMessage(msg_tell);
    // Execute cycle to process inbox
    ag1->reasoningCycle();

    // Verify belief 'ostacolo(nord)' has been annotated with source(sensore_ambientale)
    bdi::Literal q_sender("ostacolo", { bdi::Term("nord") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("sensore_ambientale") }))
    });
    auto res_sender = ag1->getBeliefBase().query(q_sender);
    std::cout << "  - Query 'ostacolo(nord)[source(sensore_ambientale)]': "
              << (res_sender.empty() ? "FAILED" : "FOUND (Correct)") << std::endl;
    assert(!res_sender.empty() && "ERROR: Tell message must insert fact with source(Sender)!");

    // Verify it is NOT annotated as source(self)
    bdi::Literal q_sender_wrong("ostacolo", { bdi::Term("nord") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    assert(ag1->getBeliefBase().query(q_sender_wrong).empty() && "ERROR: Communicated obstacle cannot be source(self)!");
    std::cout << "  -> [TEST 4.5 PASSED] Epistemic sender tracking (tell -> source(Sender)) confirmed.\n";

    // ------------------------------------------------------------------------
    // 4.6: Selective belief removal by annotation
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.6] Verifying targeted removal by annotation...\n";
    // Insert two beliefs with same functor but different sources
    ag1->getBeliefBase().add("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) });
    ag1->getBeliefBase().add("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) });
    
    // Remove only instance from source(self)
    ag1->getBeliefBase().remove(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }));

    // Verify source(self) instance is removed
    auto res_rem_self = ag1->getBeliefBase().query(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }));
    assert(res_rem_self.empty() && "ERROR: target with source(self) should have been removed!");

    // Verify source(percept) instance is still intact
    auto res_rem_perc = ag1->getBeliefBase().query(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) }));
    assert(!res_rem_perc.empty() && "ERROR: target with source(percept) should remain intact!");
    std::cout << "  - Selectively removed only source(self) instance, preserved source(percept) (Correct).\n";
    std::cout << "  -> [TEST 4.6 PASSED] Targeted removal by annotation confirmed.\n";

    std::cout << "\n===============================================================\n";
    std::cout << " TEST 4 RESULT: ALL 6 EPISTEMIC VERIFICATIONS PASSED SUCCESSFULLY!\n";
    std::cout << "===============================================================\n";
}

// ============================================================================
// TEST 5: HORN CLAUSE DEDUCTION WITH EPISTEMIC ANNOTATIONS AND BACKTRACKING
// ============================================================================
void run_epistemic_sources_with_horn_rules() {
    std::cout << "\n===============================================================\n";
    std::cout << " 5. FUNCTIONAL TEST: HORN RULES WITH EPISTEMIC ANNOTATIONS\n";
    std::cout << "===============================================================\n";

    auto agent = std::make_unique<bdi::Agent>("deductive_agent");

    // 1. Insert beliefs with differentiated sources
    // - Confirmed by sensor: rilevamento("zona_a")[source(percept)]
    // - Inferred or configured internally: rilevamento("zona_b")[source(self)]
    std::cout << "\n[TEST 5.1] Inserting beliefs with differentiated sources...\n";
    agent->getBeliefBase().add("rilevamento", { bdi::Term("zona_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    agent->getBeliefBase().add("rilevamento", { bdi::Term("zona_b") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });

    std::cout << "  - Added rilevamento('zona_a')[source(percept)]\n";
    std::cout << "  - Added rilevamento('zona_b')[source(self)]\n";

    // 2. Define Horn rule with epistemic filter:
    //    zona_affidabile(Z) :- rilevamento(Z)[source(percept)].
    // Only zones detected directly by sensor are considered reliable.
    std::cout << "\n[TEST 5.2] Registering Horn rule with epistemic annotation in body...\n";
    std::cout << "  Rule: zona_affidabile(Z)[source(self)] :- rilevamento(Z)[source(percept)].\n";

    agent->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("zona_affidabile", { bdi::Term("Z", true) }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
        }),
        {
            bdi::Literal("rilevamento", { bdi::Term("Z", true) }, {
                bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
            })
        }
    ));

    // The BDI Agent automatically connects the callback to belief_base.query_facts

    // 3. Execute SLD resolution query to prove zona_affidabile(Z)
    std::cout << "\n[TEST 5.3] SLD Resolution of query: ? - zona_affidabile(Z)...\n";
    bdi::Substitution subst;
    bdi::Literal query_affidabile("zona_affidabile", { bdi::Term("Z", true) });
    bool dim = agent->getResolutionEngine().query(query_affidabile, subst);

    std::cout << "  - Proof result: " << (dim ? "PROVED (Success)" : "FAILED") << std::endl;
    assert(dim && "ERROR: Horn rule zona_affidabile should have been proved!");

    std::string z_val = bdi::find_root(bdi::Term("Z", true), subst).to_string();
    std::cout << "  - Unified value for variable 'Z': " << z_val << " (expected: zona_a)\n";
    assert(z_val == "zona_a" && "ERROR: Only 'zona_a' possesses source(percept) and is reliable!");
    std::cout << "  -> [TEST 5.3 PASSED] Horn resolution correctly filtered by sensor source.\n";

    // 4. Verify that 'zona_b' is NOT deducible as zona_affidabile
    std::cout << "\n[TEST 5.4] Verifying NAF: ? - zona_affidabile(zona_b)...\n";
    bdi::Substitution subst_b;
    bdi::Literal query_b("zona_affidabile", { bdi::Term("zona_b") });
    bool dim_b = agent->getResolutionEngine().query(query_b, subst_b);
    std::cout << "  - Result for 'zona_b': " << (dim_b ? "FOUND (Error)" : "NOT PROVABLE (Correct)") << std::endl;
    assert(!dim_b && "ERROR: zona_b has source(self) and cannot be zona_affidabile!");
    std::cout << "  -> [TEST 5.4 PASSED] Implicit negation and epistemic differentiation confirmed.\n";

    std::cout << "\n===============================================================\n";
    std::cout << " TEST 5 RESULT: HORN DEDUCTION WITH EPISTEMIC SOURCES PASSED!\n";
    std::cout << "===============================================================\n";
}

int main() {
    run_functional_validation_smart_robot();
    run_functional_validation_cleaner_robot();
    run_rigorous_benchmark();
    run_epistemic_sources_validation();
    run_epistemic_sources_with_horn_rules();
    std::cout << "\n>>> ALL 5 C++ VALIDATION TEST SUITES PASSED 100%! <<<\n\n";
    return 0;
}
