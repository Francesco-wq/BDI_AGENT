package jason_comparison;

import jason.asSemantics.*;
import jason.asSyntax.*;
import jason.architecture.*;
import jason.bb.*;
import jason.runtime.Settings;
import java.io.*;
import java.nio.file.*;
import java.util.*;

/**
 * Multi-Agent Scalability Benchmark Harness for JASON 3.3.0 (Java 25) across all 5 Workbenches.
 *
 * Paired 1:1 with multi_agent_bench.cpp (VESNAPRO C++17).
 * Evaluates how Jason 3.3.0 scales as the number of concurrent BDI agents (N) increases across:
 *   - WB1: Deliberative Reasoning Latency & Frame Budget (Idle, Trigger+Unify, Plan Step, SLD+NAF, Mixed Frame Tick)
 *   - WB2: Memory Footprint & Heap Scalability (Idle Swarm Heap/RSS, Active Deliberation Peak Heap/RSS)
 *   - WB3: Cognitive Stress Testing (BeliefBase Scaling, Deep SLD Graph, Large Plan Library Scan, KQML Message Flooding, Intention Stack Nesting)
 *   - WB4: Symbolic Unification & List Processing (Nested Compound Unification, Recursive [H|T] List Deconstruction)
 *   - WB5: High-Frequency Perception Churn, Multi-Intention Interleaving & End-to-End Recursive Workload
 */
public class MultiAgentBench {

    static volatile long sink = 0;
    static final PrintStream ORIG_OUT = System.out;
    static final PrintStream NULL_OUT = new PrintStream(new OutputStream() {
        @Override public void write(int b) {}
        @Override public void write(byte[] b, int off, int len) {}
    });

    // Immediate environment action completion mock (matches C++ GameEnvironmentMock)
    static class FastEnvAgArch extends AgArch {
        @Override
        public void act(ActionExec action) {
            action.setResult(true);
            getTS().getC().addFeedbackAction(action);
        }
    }

    // Pre-parsed templates so agent creation does not hit disk I/O
    static List<Plan> cleanerPlans = new ArrayList<>();
    static List<Literal> cleanerBeliefs = new ArrayList<>();

    static List<Plan> smartPlans = new ArrayList<>();
    static List<Literal> smartBeliefs = new ArrayList<>();

    static List<Plan> parityPlans = new ArrayList<>();
    static List<Literal> parityBeliefs = new ArrayList<>();

    static List<Plan> candidatePlans50 = new ArrayList<>();
    static List<Plan> divePlans10 = new ArrayList<>();
    static List<Plan> concurrentTaskPlans5 = new ArrayList<>();

    static void initTemplates() throws Exception {
        // 1. Cleaner Robot template (matches cleaner_robot.asl)
        cleanerPlans.add(ASSyntax.parsePlan("+!start : true <- .print(\"Robot ready for cleaning\"); !inspect_rooms."));
        cleanerPlans.add(ASSyntax.parsePlan("+!inspect_rooms : battery(B) & B > 30 <- .print(\"Battery sufficient (\"); !clean_if_dirty."));
        cleanerPlans.add(ASSyntax.parsePlan("+!inspect_rooms : battery(B) & B <= 30 <- .print(\"Battery low\"); !recharge."));
        cleanerPlans.add(ASSyntax.parsePlan("+!clean_if_dirty : dirty(S) <- .print(\"Found dirt in: \", S); move_to(S); -position(chargestation); +position(S); clean_room(S); -dirty(S); .print(\"Room cleaned!\"); !inspect_rooms."));
        cleanerPlans.add(ASSyntax.parsePlan("+!clean_if_dirty : not dirty(_) <- .print(\"All rooms are clean.\"); move_to(chargestation); -position(living_room); -position(kitchen); +position(chargestation)."));
        cleanerPlans.add(ASSyntax.parsePlan("+!recharge : position(chargestation) <- .print(\"Charging...\"); -battery(_); +battery(100); !inspect_rooms."));
        cleanerPlans.add(ASSyntax.parsePlan("+!recharge : not position(chargestation) <- move_to(chargestation); -position(_); +position(chargestation); !recharge."));

        cleanerBeliefs.add(ASSyntax.parseLiteral("battery(100)[source(self)]"));
        cleanerBeliefs.add(ASSyntax.parseLiteral("position(chargestation)[source(self)]"));
        cleanerBeliefs.add(ASSyntax.parseLiteral("room(kitchen)[source(self)]"));
        cleanerBeliefs.add(ASSyntax.parseLiteral("room(living_room)[source(self)]"));
        cleanerBeliefs.add(ASSyntax.parseLiteral("dirty(living_room)[source(self)]"));

        // 2. Smart Robot template (matches smart_robot.asl)
        smartPlans.add(ASSyntax.parsePlan("+!start : true <- .print(\"Starting intelligent agent.\"); !clean_rooms."));
        smartPlans.add(ASSyntax.parsePlan("+!clean_rooms : needs_cleaning(R) <- .print(\"Going to clean room: \", R); -dirt_detected(R); !clean_rooms."));
        smartPlans.add(ASSyntax.parsePlan("+!clean_rooms : low_battery <- .print(\"Warning! Battery is too low.\")."));
        smartPlans.add(ASSyntax.parsePlan("+!clean_rooms : true <- .print(\"No action required.\")."));

        smartBeliefs.add(ASSyntax.parseLiteral("battery_level(100)[source(self)]"));
        smartBeliefs.add(ASSyntax.parseLiteral("dirt_detected(\"kitchen\")[source(self)]"));
        smartBeliefs.add(ASSyntax.parseLiteral("dirt_detected(\"living_room\")[source(self)]"));
        smartBeliefs.add(ASSyntax.parseRule("low_battery :- battery_level(B) & B <= 20."));
        smartBeliefs.add(ASSyntax.parseRule("needs_cleaning(Room) :- dirt_detected(Room) & not low_battery."));

        // 3. Parity Workload template (matches parity_workload.asl)
        parityPlans.add(ASSyntax.parsePlan("+!run : limit(L) <- !loop(L)."));
        parityPlans.add(ASSyntax.parsePlan("+!loop(N) : counter(C) & C < N <- -+counter(C+1); !loop(N)."));
        parityPlans.add(ASSyntax.parsePlan("+!loop(N) : counter(C) & C >= N <- +done."));
        parityBeliefs.add(ASSyntax.parseLiteral("counter(0)[source(self)]"));

        // 4. 50-Plan candidate library (worst-case match on plan 49)
        for (int p = 0; p < 50; ++p) {
            candidatePlans50.add(ASSyntax.parsePlan("+!solve_task(" + p + ") : true <- true."));
        }

        // 5. 10-Level recursive dive subgoal plans
        for (int d = 0; d < 10; ++d) {
            divePlans10.add(ASSyntax.parsePlan("+!dive(" + d + ") : true <- !dive(" + (d + 1) + ")."));
        }
        divePlans10.add(ASSyntax.parsePlan("+!dive(10) : true <- true."));

        // 6. 5 Multi-step concurrent intention plans
        for (int t = 0; t < 5; ++t) {
            concurrentTaskPlans5.add(ASSyntax.parsePlan(
                "+!task(" + t + ") : true <- +step1(" + t + "); +step2(" + t + "); +step3(" + t + "); +step4(" + t + "); +step5(" + t + ")."
            ));
        }
    }

    static Agent createCleanerAgent() throws Exception {
        Agent ag = new Agent();
        new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
        ag.initAg();
        for (Plan p : cleanerPlans) ag.getPL().add((Plan) p.clone());
        for (Literal b : cleanerBeliefs) ag.getBB().add((Literal) b.copy());
        return ag;
    }

    static Agent createSmartAgent() throws Exception {
        Agent ag = new Agent();
        new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
        ag.initAg();
        for (Plan p : smartPlans) ag.getPL().add((Plan) p.clone());
        for (Literal b : smartBeliefs) ag.getBB().add((Literal) b.copy());
        return ag;
    }

    static Agent createParityAgent(int limit) throws Exception {
        Agent ag = new Agent();
        new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
        ag.initAg();
        for (Plan p : parityPlans) ag.getPL().add((Plan) p.clone());
        for (Literal b : parityBeliefs) ag.getBB().add((Literal) b.copy());
        ag.getBB().add(ASSyntax.parseLiteral("limit(" + limit + ")[source(self)]"));
        return ag;
    }

    static double getVmRssMb() {
        try {
            for (String line : Files.readAllLines(Paths.get("/proc/self/status"))) {
                if (line.startsWith("VmRSS:")) {
                    return Double.parseDouble(line.replaceAll("[^0-9]", "")) / 1024.0;
                }
            }
        } catch (Exception ignored) {}
        return 0.0;
    }

    static long getUsedHeapBytes(boolean forceGc) {
        if (forceGc) {
            for (int i = 0; i < 2; ++i) {
                System.gc();
                try { Thread.sleep(15); } catch (Exception ignored) {}
            }
        }
        Runtime rt = Runtime.getRuntime();
        return Math.max(0L, rt.totalMemory() - rt.freeMemory());
    }

    static void emitCsv(
        String workbench,
        String testName,
        int agentCount,
        int runId,
        double totalTimeMs,
        double perAgentUs,
        double throughputOpsSec,
        double memoryTotalMb,
        double memoryPerAgentKb,
        double rssMb
    ) {
        double pct60fps = (totalTimeMs / 16.6667) * 100.0;
        double pct120fps = (totalTimeMs / 8.3333) * 100.0;
        double pctAiBudget = (totalTimeMs / 1.5000) * 100.0;

        ORIG_OUT.printf(
            Locale.ROOT,
            "[BENCH_CSV] JASON,%s,%s,%d,%d,%.6f,%.6f,%.2f,%.4f,%.4f,%.2f,%.4f,%.4f,%.4f%n",
            workbench,
            testName,
            agentCount,
            runId,
            totalTimeMs,
            perAgentUs,
            throughputOpsSec,
            memoryTotalMb,
            memoryPerAgentKb,
            rssMb,
            pct60fps,
            pct120fps,
            pctAiBudget
        );
        ORIG_OUT.flush();
    }

    // ========================================================================
    // WORKBENCH 1: REASONING LATENCY & FRAME BUDGET SCALABILITY
    // ========================================================================
    static void runWb1(int N, int runs) throws Exception {
        final String wb = "WB1_Reasoning_Latency";

        // 1.1 Idle Tick across N agents
        {
            List<Agent> squad = new ArrayList<>(N);
            for (int i = 0; i < N; ++i) squad.add(createCleanerAgent());

            System.setOut(NULL_OUT);
            for (int w = 0; w < 3; ++w) {
                for (Agent a : squad) a.getTS().reasoningCycle();
            }
            for (int r = 1; r <= runs; ++r) {
                int batch = (N < 100) ? 20 : 5;
                long t0 = System.nanoTime();
                for (int b = 0; b < batch; ++b) {
                    for (Agent a : squad) a.getTS().reasoningCycle();
                }
                long t1 = System.nanoTime();
                double totalMs = ((t1 - t0) / 1_000_000.0) / batch;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (totalMs > 0) ? (N / (totalMs / 1000.0)) : 0.0;
                emitCsv(wb, "wb1_idle_tick", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
            System.setOut(ORIG_OUT);
        }

        // 1.2 Plan Trigger + Unification + Context Check across N agents
        {
            Literal goalInspect = ASSyntax.parseLiteral("inspect_rooms");
            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                for (int i = 0; i < N; ++i) {
                    Agent a = createCleanerAgent();
                    a.getTS().getC().addAchvGoal(goalInspect.copy(), null);
                    squad.add(a);
                }
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (Agent a : squad) a.getTS().reasoningCycle();
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (totalMs > 0) ? (N / (totalMs / 1000.0)) : 0.0;
                emitCsv(wb, "wb1_plan_trigger", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 1.3 Plan Step Execution + Belief Mutation across N agents
        {
            Literal goalClean = ASSyntax.parseLiteral("clean_if_dirty");
            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                System.setOut(NULL_OUT);
                for (int i = 0; i < N; ++i) {
                    Agent a = createCleanerAgent();
                    a.getTS().getC().addAchvGoal(goalClean.copy(), null);
                    a.getTS().reasoningCycle(); // Cycle 1: adopt plan
                    squad.add(a);
                }
                long t0 = System.nanoTime();
                for (Agent a : squad) a.getTS().reasoningCycle(); // Cycle 2: step execution
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (totalMs > 0) ? (N / (totalMs / 1000.0)) : 0.0;
                emitCsv(wb, "wb1_plan_step", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 1.4 Deductive SLD Resolution (Horn Rules + NAF) across N agents
        {
            Literal goalCleanRooms = ASSyntax.parseLiteral("clean_rooms");
            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                for (int i = 0; i < N; ++i) {
                    Agent a = createSmartAgent();
                    a.getTS().getC().addAchvGoal(goalCleanRooms.copy(), null);
                    squad.add(a);
                }
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (Agent a : squad) a.getTS().reasoningCycle();
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (totalMs > 0) ? (N / (totalMs / 1000.0)) : 0.0;
                emitCsv(wb, "wb1_sld_naf", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 1.5 Mixed Simulation Frame Tick (50% cleaner_robot, 50% smart_robot)
        {
            Literal goalStart = ASSyntax.parseLiteral("start");
            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                System.setOut(NULL_OUT);
                for (int i = 0; i < N; ++i) {
                    Agent a = (i % 2 == 0) ? createCleanerAgent() : createSmartAgent();
                    a.getTS().getC().addAchvGoal(goalStart.copy(), null);
                    if (i % 3 == 0) a.getTS().reasoningCycle();
                    squad.add(a);
                }
                long t0 = System.nanoTime();
                for (Agent a : squad) a.getTS().reasoningCycle();
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (totalMs > 0) ? (N / (totalMs / 1000.0)) : 0.0;
                emitCsv(wb, "wb1_mixed_frame_tick", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }
    }

    // ========================================================================
    // WORKBENCH 2: MEMORY FOOTPRINT & HEAP SCALABILITY
    // ========================================================================
    static void runWb2(int N, int runs) throws Exception {
        final String wb = "WB2_Memory_Scalability";
        Literal goalStart = ASSyntax.parseLiteral("start");

        for (int r = 1; r <= runs; ++r) {
            // Live-heap measurement: GC is always forced before each reading so that the figure is
            // comparable with the C++ side (mallinfo2().uordblks = live allocated bytes). No artificial
            // lower bound is applied: the reported value is exactly the measured heap delta.
            long beforeBytes = getUsedHeapBytes(true);

            long t0 = System.nanoTime();
            List<Agent> swarm = new ArrayList<>(N);
            for (int i = 0; i < N; ++i) {
                if (i % 2 == 0) swarm.add(createCleanerAgent());
                else swarm.add(createSmartAgent());
            }
            long t1 = System.nanoTime();
            double initMs = (t1 - t0) / 1_000_000.0;

            long afterIdleBytes = getUsedHeapBytes(true);
            long deltaIdle = afterIdleBytes - beforeBytes;
            double idleHeapMb = deltaIdle / (1024.0 * 1024.0);
            double idlePerAgentKb = (deltaIdle / (double) N) / 1024.0;
            double rssMb = getVmRssMb();

            System.setOut(NULL_OUT);
            long ta0 = System.nanoTime();
            for (Agent a : swarm) a.getTS().getC().addAchvGoal(goalStart.copy(), null);
            for (int c = 0; c < 5; ++c) {
                for (Agent a : swarm) a.getTS().reasoningCycle();
            }
            long ta1 = System.nanoTime();
            System.setOut(ORIG_OUT);
            double activeMs = (ta1 - ta0) / 1_000_000.0;

            long afterActiveBytes = getUsedHeapBytes(true);
            long deltaActive = afterActiveBytes - beforeBytes;
            double activeHeapMb = deltaActive / (1024.0 * 1024.0);
            double activePerAgentKb = (deltaActive / (double) N) / 1024.0;
            double activeRssMb = getVmRssMb();

            sink += swarm.size();
            swarm.clear();

            emitCsv(wb, "wb2_swarm_memory_idle", N, r, initMs, (initMs * 1000.0) / N, (N / (initMs / 1000.0)), idleHeapMb, idlePerAgentKb, rssMb);
            emitCsv(wb, "wb2_swarm_memory_active", N, r, activeMs, (activeMs * 1000.0) / N, (N * 5.0 / (activeMs / 1000.0)), activeHeapMb, activePerAgentKb, activeRssMb);
        }
    }

    // ========================================================================
    // WORKBENCH 3: COGNITIVE STRESS TESTING ACROSS N AGENTS
    // ========================================================================
    static void runWb3(int N, int runs) throws Exception {
        final String wb = "WB3_Cognitive_Stress";

        // 3.1 High-Density BeliefBase Update & Indexed Query across N agents
        {
            final int FACTS_PER_AGENT = 20;
            Literal[] preParsedBatch = new Literal[FACTS_PER_AGENT];
            for (int f = 0; f < FACTS_PER_AGENT; ++f) {
                preParsedBatch[f] = ASSyntax.parseLiteral("entity_" + (f % 10) + "(" + f + ".0, active)[source(percept)]");
            }
            Literal[] baselineFacts = new Literal[50];
            for (int f = 0; f < 50; ++f) {
                baselineFacts[f] = ASSyntax.parseLiteral("entity_" + (f % 10) + "(" + (f + 100) + ".0, active)[source(percept)]");
            }
            Literal query = ASSyntax.parseLiteral("entity_5(ID, active)");

            for (int r = 1; r <= runs; ++r) {
                DefaultBeliefBase[] bbs = new DefaultBeliefBase[N];
                for (int a = 0; a < N; ++a) {
                    bbs[a] = new DefaultBeliefBase();
                    bbs[a].init(null, null);
                    for (int f = 0; f < 50; ++f) {
                        bbs[a].add(baselineFacts[f].copy());
                    }
                }
                long t0 = System.nanoTime();
                for (int a = 0; a < N; ++a) {
                    for (int f = 0; f < FACTS_PER_AGENT; ++f) {
                        bbs[a].add(preParsedBatch[f].copy());
                    }
                    Iterator<Literal> it = bbs[a].getCandidateBeliefs(query, new Unifier());
                    while (it != null && it.hasNext()) {
                        it.next();
                        sink++;
                    }
                }
                long t1 = System.nanoTime();
                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * FACTS_PER_AGENT) / (totalMs / 1000.0);
                emitCsv(wb, "wb3_bb_scaling", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 3.2 Deep Deductive SLD Resolution (Transitive graph) across N agents
        {
            final int DEPTH = 6;
            Rule r1 = ASSyntax.parseRule("path(X, Y) :- edge(X, Y).");
            Rule r2 = ASSyntax.parseRule("path(X, Y) :- edge(X, Z) & path(Z, Y).");
            Literal[] edges = new Literal[DEPTH];
            for (int i = 0; i < DEPTH; ++i) {
                edges[i] = ASSyntax.parseLiteral("edge(node_" + i + ", node_" + (i + 1) + ")");
            }
            Literal query = ASSyntax.parseLiteral("path(node_0, node_" + DEPTH + ")");

            List<Agent> squad = new ArrayList<>(N);
            for (int a = 0; a < N; ++a) {
                Agent ag = new Agent();
                new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
                ag.initAg();
                ag.getBB().add((Literal) r1.copy());
                ag.getBB().add((Literal) r2.copy());
                for (int i = 0; i < DEPTH; ++i) ag.getBB().add(edges[i].copy());
                squad.add(ag);
            }

            // Warmup
            for (Agent ag : squad) {
                if (ag.believes(query, new Unifier())) sink++;
            }

            for (int r = 1; r <= runs; ++r) {
                long t0 = System.nanoTime();
                for (Agent ag : squad) {
                    if (ag.believes(query, new Unifier())) sink++;
                }
                long t1 = System.nanoTime();
                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = N / (totalMs / 1000.0);
                emitCsv(wb, "wb3_deep_sld", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 3.3 Worst-Case Plan Selection in 50-Plan Candidate Library across N agents
        {
            Literal targetGoal = ASSyntax.parseLiteral("solve_task(49)");
            List<Agent> squad = new ArrayList<>(N);
            for (int a = 0; a < N; ++a) {
                Agent ag = new Agent();
                new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
                ag.initAg();
                for (Plan p : candidatePlans50) ag.getPL().add((Plan) p.clone());
                squad.add(ag);
            }

            for (int r = 1; r <= runs; ++r) {
                for (Agent ag : squad) {
                    ag.getTS().getC().addAchvGoal(targetGoal.copy(), null);
                }
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (Agent ag : squad) ag.getTS().reasoningCycle();
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = N / (totalMs / 1000.0);
                emitCsv(wb, "wb3_plan_library", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 3.4 Multi-Agent KQML/FIPA Message Flooding (5 messages per agent in ring + mailbox processing)
        {
            final int MSGS_PER_AGENT = 5;
            int totalMsgs = N * MSGS_PER_AGENT;
            Literal payloadTemplate = ASSyntax.parseLiteral("task_assignment(1.0, high)");

            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                for (int a = 0; a < N; ++a) {
                    Agent ag = new Agent();
                    new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
                    ag.initAg();
                    squad.add(ag);
                }
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (int m = 0; m < totalMsgs; ++m) {
                    int sender = m % N;
                    int receiver = (m + 1) % N;
                    Message msg = new Message("tell", "worker_" + sender, "worker_" + receiver, payloadTemplate.copy());
                    squad.get(receiver).getTS().getC().addMsg(msg);
                }
                for (Agent ag : squad) {
                    Circumstance c = ag.getTS().getC();
                    while (!c.getMailBox().isEmpty()) {
                        Message msg = c.getMailBox().poll();
                        if (msg != null && msg.getPropCont() instanceof Literal) {
                            Literal content = ((Literal) msg.getPropCont()).copy();
                            ag.getBB().add(content);
                        }
                    }
                    ag.getTS().reasoningCycle();
                }
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = totalMsgs / (totalMs / 1000.0);
                emitCsv(wb, "wb3_msg_flooding", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 3.5 Intention Stack Nesting (10 recursive subgoal levels per agent across N agents)
        {
            final int MAX_DEPTH = 10;
            Literal dive0 = ASSyntax.parseLiteral("dive(0)");
            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                for (int a = 0; a < N; ++a) {
                    Agent ag = new Agent();
                    new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
                    ag.initAg();
                    for (Plan p : divePlans10) ag.getPL().add((Plan) p.clone());
                    ag.getTS().getC().addAchvGoal(dive0.copy(), null);
                    squad.add(ag);
                }
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (int step = 0; step <= MAX_DEPTH; ++step) {
                    for (Agent ag : squad) ag.getTS().reasoningCycle();
                }
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * MAX_DEPTH) / (totalMs / 1000.0);
                emitCsv(wb, "wb3_intention_stack", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }
    }

    // ========================================================================
    // WORKBENCH 4: SYMBOLIC UNIFICATION & FIRST-CLASS LIST PROCESSING ACROSS N AGENTS
    // ========================================================================
    static void runWb4(int N, int runs) throws Exception {
        final String wb = "WB4_Unification_And_Lists";

        // 4.1 Compound Term Unification (20 nested unifications per agent)
        {
            final int UNIFIES_PER_AGENT = 20;
            Literal pat = ASSyntax.parseLiteral("position(coord(X, Y), speed(V), meta(tag(active), ID))");
            Literal concrete = ASSyntax.parseLiteral("position(coord(10.5, 20.3), speed(5.0), meta(tag(active), 1001.0))");

            for (int r = 1; r <= runs; ++r) {
                long t0 = System.nanoTime();
                for (int a = 0; a < N; ++a) {
                    for (int u = 0; u < UNIFIES_PER_AGENT; ++u) {
                        Unifier unifier = new Unifier();
                        if (unifier.unifies(pat, concrete)) sink++;
                    }
                }
                long t1 = System.nanoTime();
                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * UNIFIES_PER_AGENT) / (totalMs / 1000.0);
                emitCsv(wb, "wb4_compound_unify", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 4.2 First-Class List Operations & [Head|Tail] Matching (20-element list per agent)
        {
            final int LIST_LEN = 20;
            StringBuilder sb = new StringBuilder("[");
            for (int i = 0; i < LIST_LEN; ++i) {
                if (i > 0) sb.append(",");
                sb.append((i * 37) % LIST_LEN);
            }
            sb.append("]");
            ListTerm fullList = ASSyntax.parseList(sb.toString());
            ListTerm patternCons = ASSyntax.parseList("[H|T]");
            Term targetElem = ASSyntax.parseTerm(String.valueOf(((LIST_LEN - 1) * 37) % LIST_LEN));
            InternalAction iaLen = new jason.stdlib.length();
            InternalAction iaMem = new jason.stdlib.member();
            InternalAction iaRev = new jason.stdlib.reverse();
            Term[] lenArgs = new Term[] { fullList, new VarTerm("Len") };
            Term[] memArgs = new Term[] { targetElem, fullList };
            Term[] revArgs = new Term[] { fullList, new VarTerm("Rev") };

            for (int r = 1; r <= runs; ++r) {
                long t0 = System.nanoTime();
                for (int a = 0; a < N; ++a) {
                    Unifier u1 = new Unifier();
                    u1.unifies(patternCons, fullList.cloneLT());
                    Unifier u2 = new Unifier();
                    iaLen.execute(null, u2, lenArgs);
                    Unifier u3 = new Unifier();
                    Object mRes = iaMem.execute(null, u3, memArgs);
                    if (mRes instanceof Iterator && ((Iterator<?>) mRes).hasNext()) ((Iterator<?>) mRes).next();
                    Unifier u4 = new Unifier();
                    iaRev.execute(null, u4, revArgs);
                    sink += u1.size() + u2.size() + u4.size();
                }
                long t1 = System.nanoTime();
                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * 4.0) / (totalMs / 1000.0);
                emitCsv(wb, "wb4_list_deconstruct", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }
    }

    // ========================================================================
    // WORKBENCH 5: PERCEPTION CHURN, MULTI-INTENTION & PARITY WORKLOAD ACROSS N AGENTS
    // ========================================================================
    static void runWb5(int N, int runs) throws Exception {
        final String wb = "WB5_Churn_And_Scheduling";

        // 5.1 High-Frequency Perception Churn (10 belief revisions per agent per frame tick)
        {
            final int ENTITIES = 20;
            final int UPDATES_PER_TICK = 10;
            Literal[] initEntities = new Literal[ENTITIES];
            Literal[] abolishPatterns = new Literal[ENTITIES];
            Literal[] updatedEntities = new Literal[ENTITIES];
            for (int e = 0; e < ENTITIES; ++e) {
                initEntities[e] = ASSyntax.parseLiteral("entity_pos(" + e + ", 0.0, 0.0)[source(percept)]");
                abolishPatterns[e] = ASSyntax.parseLiteral("entity_pos(" + e + ", OldX, OldY)[source(percept)]");
                updatedEntities[e] = ASSyntax.parseLiteral("entity_pos(" + e + ", 10.0, 20.0)[source(percept)]");
            }

            DefaultBeliefBase[] bbs = new DefaultBeliefBase[N];
            for (int a = 0; a < N; ++a) {
                bbs[a] = new DefaultBeliefBase();
                bbs[a].init(null, null);
                for (int e = 0; e < ENTITIES; ++e) bbs[a].add(initEntities[e].copy());
            }

            for (int r = 1; r <= runs; ++r) {
                long t0 = System.nanoTime();
                for (int a = 0; a < N; ++a) {
                    for (int i = 0; i < UPDATES_PER_TICK; ++i) {
                        int eid = (r * 10 + i) % ENTITIES;
                        Iterator<Literal> it = bbs[a].getCandidateBeliefs(abolishPatterns[eid], new Unifier());
                        if (it != null) {
                            List<Literal> toRem = new ArrayList<>();
                            while (it.hasNext()) {
                                Literal cand = it.next();
                                if (new Unifier().unifies(abolishPatterns[eid], cand)) {
                                    toRem.add(cand);
                                }
                            }
                            for (Literal rem : toRem) bbs[a].remove(rem);
                        }
                        bbs[a].add(updatedEntities[eid].copy());
                    }
                }
                long t1 = System.nanoTime();
                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * UPDATES_PER_TICK) / (totalMs / 1000.0);
                emitCsv(wb, "wb5_perception_churn", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 5.2 Multi-Intention Concurrent Interleaving (5 parallel intentions per agent, 1 full pass)
        {
            final int INTENTIONS_PER_AGENT = 5;
            Literal[] taskGoals = new Literal[INTENTIONS_PER_AGENT];
            for (int t = 0; t < INTENTIONS_PER_AGENT; ++t) {
                taskGoals[t] = ASSyntax.parseLiteral("task(" + t + ")");
            }

            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                System.setOut(NULL_OUT);
                for (int a = 0; a < N; ++a) {
                    Agent ag = new Agent();
                    new TransitionSystem(ag, new Circumstance(), new Settings(), new FastEnvAgArch());
                    ag.initAg();
                    for (Plan p : concurrentTaskPlans5) ag.getPL().add((Plan) p.clone());
                    for (int t = 0; t < INTENTIONS_PER_AGENT; ++t) {
                        ag.getTS().getC().addAchvGoal(taskGoals[t].copy(), null);
                    }
                    for (int t = 0; t < INTENTIONS_PER_AGENT; ++t) {
                        ag.getTS().reasoningCycle(); // Instantiate all 5 intentions into active pool
                    }
                    squad.add(ag);
                }
                long t0 = System.nanoTime();
                for (int step = 0; step < INTENTIONS_PER_AGENT; ++step) {
                    for (Agent ag : squad) ag.getTS().reasoningCycle();
                }
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = (N * INTENTIONS_PER_AGENT) / (totalMs / 1000.0);
                emitCsv(wb, "wb5_multi_intention", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }

        // 5.3 Identical Recursive ASL Program (parity_workload.asl, 20 reasoning cycles per agent across N agents)
        {
            final int LIMIT = 20;
            final int CYCLES_PER_AGENT = 20;
            Literal goalRun = ASSyntax.parseLiteral("run");

            for (int r = 1; r <= runs; ++r) {
                List<Agent> squad = new ArrayList<>(N);
                for (int a = 0; a < N; ++a) {
                    Agent ag = createParityAgent(LIMIT);
                    ag.getTS().getC().addAchvGoal(goalRun.copy(), null);
                    squad.add(ag);
                }
                long totalCycles = (long) N * CYCLES_PER_AGENT;
                System.setOut(NULL_OUT);
                long t0 = System.nanoTime();
                for (Agent ag : squad) {
                    TransitionSystem ts = ag.getTS();
                    for (int c = 0; c < CYCLES_PER_AGENT; ++c) {
                        ts.reasoningCycle();
                    }
                }
                long t1 = System.nanoTime();
                System.setOut(ORIG_OUT);

                double totalMs = (t1 - t0) / 1_000_000.0;
                double perAgentUs = (totalMs * 1000.0) / N;
                double throughput = totalCycles / (totalMs / 1000.0);
                emitCsv(wb, "wb5_parity_workload", N, r, totalMs, perAgentUs, throughput, 0.0, 0.0, getVmRssMb());
            }
        }
    }

    static List<Integer> parseIntList(String s) {
        List<Integer> out = new ArrayList<>();
        for (String part : s.split(",")) {
            if (!part.trim().isEmpty()) out.add(Integer.parseInt(part.trim()));
        }
        return out;
    }

    static Set<String> parseStrSet(String s) {
        Set<String> out = new HashSet<>();
        for (String part : s.split(",")) {
            if (!part.trim().isEmpty()) out.add(part.trim());
        }
        return out;
    }

    public static void main(String[] args) throws Exception {
        System.setProperty("jason.mindinspector.web", "false");
        java.util.logging.LogManager.getLogManager().reset();

        List<Integer> agentCounts = Arrays.asList(1, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000);
        int runs = 10;
        Set<String> enabledWbs = new HashSet<>(Arrays.asList("WB1", "WB2", "WB3", "WB4", "WB5"));

        for (int i = 0; i < args.length; ++i) {
            if ("--agents".equals(args[i]) && i + 1 < args.length) {
                agentCounts = parseIntList(args[++i]);
            } else if ("--runs".equals(args[i]) && i + 1 < args.length) {
                runs = Integer.parseInt(args[++i]);
            } else if ("--workbenches".equals(args[i]) && i + 1 < args.length) {
                enabledWbs = parseStrSet(args[++i]);
            }
        }

        initTemplates();

        // Warmup JVM JIT (C2 compiler) before timed measurements
        {
            System.setOut(NULL_OUT);
            Agent warmAg = createCleanerAgent();
            Literal g = ASSyntax.parseLiteral("inspect_rooms");
            for (int i = 0; i < 1000; ++i) {
                warmAg.getTS().getC().addAchvGoal(g.copy(), null);
                warmAg.getTS().reasoningCycle();
            }
            System.setOut(ORIG_OUT);
        }

        for (int N : agentCounts) {
            if (enabledWbs.contains("WB1")) runWb1(N, runs);
            if (enabledWbs.contains("WB2")) runWb2(N, runs);
            if (enabledWbs.contains("WB3")) runWb3(N, runs);
            if (enabledWbs.contains("WB4")) runWb4(N, runs);
            if (enabledWbs.contains("WB5")) runWb5(N, runs);
        }

        System.exit(0);
    }
}
