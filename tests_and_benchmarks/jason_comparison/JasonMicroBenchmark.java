package jason_comparison;

import jason.asSemantics.*;
import jason.asSyntax.*;
import jason.architecture.*;
import jason.bb.*;
import java.io.*;
import java.util.*;

public class JasonMicroBenchmark {

    public static void main(String[] args) throws Exception {
        System.setProperty("jason.mindinspector.web", "false");
        java.util.logging.LogManager.getLogManager().reset();

        System.out.println("=========================================================================");
        System.out.println(" JASON 3.3.0 - EMPIRICAL COMPARATIVE MICRO-BENCHMARK");
        System.out.println("=========================================================================");

        // JVM Warmup
        warmup();

        // 1. Unification Benchmark
        benchmarkUnification();

        // 2. BeliefBase Benchmark (Insertion and Retrieval with pre-parsed literals)
        benchmarkBeliefBase();

        // 3. BDI Reasoning Cycle Benchmark (cleaner_robot.asl)
        benchmarkReasoningCycle();

        // 4. Horn SLD Resolution Benchmark (Transitive path query)
        benchmarkSLDResolution();

        // 5. Memory Profiling (Resident Set and Heap footprint across 1,000 agents)
        benchmarkMemory();

        System.out.println("\n[COMPLETED] Jason benchmark finished successfully.");
        System.exit(0);
    }

    private static void warmup() throws Exception {
        Unifier u = new Unifier();
        Literal p1 = ASSyntax.parseLiteral("detect(target, X, 100.5)[source(self)]");
        Literal p2 = ASSyntax.parseLiteral("detect(target, enemy, Y)[source(self)]");
        for (int i = 0; i < 100000; ++i) {
            u.clear();
            u.unifies(p1, p2);
        }
    }

    private static void benchmarkUnification() throws Exception {
        Literal l1 = ASSyntax.parseLiteral("detect(target, X, 100.5)[source(self)]");
        Literal l2 = ASSyntax.parseLiteral("detect(target, enemy, Y)[source(self)]");
        Unifier u = new Unifier();

        int iterations = 100000;
        long t0 = System.nanoTime();
        for (int i = 0; i < iterations; ++i) {
            u.clear();
            u.unifies(l1, l2);
        }
        long t1 = System.nanoTime();
        double meanUs = ((t1 - t0) / 1000.0) / iterations;

        System.out.printf("[JASON_METRIC] UNIFY_MEAN_US: %.4f\n", meanUs);
    }

    private static void benchmarkBeliefBase() throws Exception {
        int[] sizes = {100, 1000, 5000, 10000};
        for (int N : sizes) {
            Literal[] preParsed = new Literal[N];
            for (int i = 0; i < N; ++i) {
                preParsed[i] = ASSyntax.parseLiteral("entity_" + (i % 500) + "(" + i + ", active)[source(percept)]");
            }

            DefaultBeliefBase bb = new DefaultBeliefBase();
            long tIns0 = System.nanoTime();
            for (int i = 0; i < N; ++i) {
                bb.add(preParsed[i]);
            }
            long tIns1 = System.nanoTime();
            double insMs = (tIns1 - tIns0) / 1_000_000.0;

            // Query lookup
            Literal query = ASSyntax.parseLiteral("entity_42(ID, active)");
            int queryIters = 500;
            long tQ0 = System.nanoTime();
            for (int q = 0; q < queryIters; ++q) {
                Iterator<Literal> it = bb.getCandidateBeliefs(query, new Unifier());
                while (it != null && it.hasNext()) {
                    it.next();
                }
            }
            long tQ1 = System.nanoTime();
            double qMeanUs = ((tQ1 - tQ0) / 1000.0) / queryIters;

            System.out.printf("[JASON_METRIC] BB_INS_MS_%d: %.2f\n", N, insMs);
            System.out.printf("[JASON_METRIC] BB_QUERY_US_%d: %.4f\n", N, qMeanUs);
        }
    }

    private static void benchmarkReasoningCycle() throws Exception {
        File aslFile = new File("TRANSPILER/cleaner_robot.asl");
        if (!aslFile.exists()) {
            aslFile = new File("../TRANSPILER/cleaner_robot.asl");
        }
        if (!aslFile.exists()) {
            aslFile = new File("../../TRANSPILER/cleaner_robot.asl");
        }

        Agent ag = new Agent();
        new TransitionSystem(ag, new Circumstance(), new jason.runtime.Settings(), new AgArch());
        ag.initAg();
        ag.loadInitialAS(aslFile.getAbsolutePath());

        // Warmup
        for (int i = 0; i < 500; ++i) {
            ag.getTS().getC().addAchvGoal(ASSyntax.parseLiteral("start"), null);
            ag.getTS().reasoningCycle();
        }

        int iterations = 2000;
        double[] timesUs = new double[iterations];

        for (int i = 0; i < iterations; ++i) {
            ag.getTS().getC().addAchvGoal(ASSyntax.parseLiteral("start"), null);
            long t0 = System.nanoTime();
            ag.getTS().reasoningCycle();
            long t1 = System.nanoTime();
            timesUs[i] = (t1 - t0) / 1000.0;
        }

        Arrays.sort(timesUs);
        double sum = 0.0;
        for (double t : timesUs) sum += t;
        double mean = sum / iterations;
        double median = timesUs[iterations / 2];

        System.out.printf("[JASON_METRIC] REASONING_CYCLE_MEAN_US: %.4f\n", mean);
        System.out.printf("[JASON_METRIC] REASONING_CYCLE_MEDIAN_US: %.4f\n", median);
    }

    private static void benchmarkSLDResolution() throws Exception {
        Agent ag = new Agent();
        ag.initAg();

        ag.getBB().add(ASSyntax.parseRule("path(X, Y) :- edge(X, Y)."));
        ag.getBB().add(ASSyntax.parseRule("path(X, Y) :- edge(X, Z) & path(Z, Y)."));

        int depth = 10;
        for (int i = 0; i < depth; ++i) {
            ag.getBB().add(ASSyntax.parseLiteral("edge(node_" + i + ", node_" + (i + 1) + ")"));
        }

        Literal query = ASSyntax.parseLiteral("path(node_0, node_" + depth + ")");

        // Warmup
        for (int i = 0; i < 1000; ++i) {
            ag.believes(query, new Unifier());
        }

        int iters = 5000;
        long t0 = System.nanoTime();
        for (int iter = 0; iter < iters; ++iter) {
            ag.believes(query, new Unifier());
        }
        long t1 = System.nanoTime();
        double meanUs = ((t1 - t0) / 1000.0) / iters;

        System.out.printf("[JASON_METRIC] SLD_RESOLUTION_MEAN_US: %.4f\n", meanUs);
    }

    private static void benchmarkMemory() throws Exception {
        // Measure baseline VmRSS
        double baselineRssMb = 0.0;
        try {
            for (String line : java.nio.file.Files.readAllLines(java.nio.file.Paths.get("/proc/self/status"))) {
                if (line.startsWith("VmRSS:")) {
                    baselineRssMb = Double.parseDouble(line.replaceAll("[^0-9]", "")) / 1024.0;
                    break;
                }
            }
        } catch (Exception ignored) {}

        File aslFile = new File("TRANSPILER/cleaner_robot.asl");
        if (!aslFile.exists()) aslFile = new File("../TRANSPILER/cleaner_robot.asl");
        if (!aslFile.exists()) aslFile = new File("../../TRANSPILER/cleaner_robot.asl");

        for (int i = 0; i < 4; ++i) {
            System.gc();
            Thread.sleep(100);
        }

        Runtime rt = Runtime.getRuntime();
        long memBefore = rt.totalMemory() - rt.freeMemory();

        int agentCount = 1000;
        List<Agent> agents = new ArrayList<>(agentCount);
        for (int i = 0; i < agentCount; ++i) {
            Agent a = new Agent();
            new TransitionSystem(a, new Circumstance(), new jason.runtime.Settings(), new AgArch());
            a.initAg();
            if (aslFile.exists()) {
                a.loadInitialAS(aslFile.getAbsolutePath());
            }
            agents.add(a);
        }

        for (int i = 0; i < 4; ++i) {
            System.gc();
            Thread.sleep(100);
        }

        long memAfter = rt.totalMemory() - rt.freeMemory();
        double perAgentKb = (memAfter - memBefore) / (agentCount * 1024.0);

        System.out.printf("[JASON_METRIC] JVM_BASELINE_RAM_MB: %.2f\n", baselineRssMb);
        System.out.printf("[JASON_METRIC] PER_AGENT_RAM_KB: %.2f\n", perAgentKb);
    }
}
