import jason.asSemantics.*;
import jason.asSyntax.*;
import jason.architecture.*;
import jason.bb.*;
import jason.runtime.Settings;
import java.io.*;
import java.nio.file.*;
import java.util.*;

/**
 * Java side of the like-for-like comparison against the C++ runtime (see parity_bench.cpp).
 * Same terms, same rules, same ASL programs; all data is pre-built outside the timed regions;
 * micro-operations are timed in batches; warm-up for every metric; medians over repeated runs.
 * Nothing is hard-coded: a failed measurement aborts the run.
 */
public class ParityBench {
    static volatile long sink = 0;
    static String parityAsl, cleanerAsl;

    static void metric(String k, double v) { System.out.printf(Locale.ROOT, "[JASON_METRIC] %s: %.4f%n", k, v); }

    static double median(List<Double> l) { Collections.sort(l); return l.get(l.size() / 2); }

    static double vmRssKb() throws IOException {
        for (String line : Files.readAllLines(Paths.get("/proc/self/status")))
            if (line.startsWith("VmRSS:")) return Double.parseDouble(line.replaceAll("[^0-9]", ""));
        return -1;
    }

    static Agent newAgent(String aslPath) throws Exception {
        Agent ag = new Agent();
        new TransitionSystem(ag, new Circumstance(), new Settings(), new AgArch());
        ag.initAg();
        if (aslPath != null) {
            ag.loadInitialAS(aslPath);
        }
        return ag;
    }

    // 1. unification --------------------------------------------------------
    static void benchUnification() throws Exception {
        Literal l1 = ASSyntax.parseLiteral("detect(target, X, 100.5)");
        Literal l2 = ASSyntax.parseLiteral("detect(target, enemy, Y)");
        final int N = 1_000_000;
        for (int i = 0; i < 200_000; i++) { Unifier u = new Unifier(); if (u.unifies(l1, l2)) sink++; }
        List<Double> runs = new ArrayList<>();
        for (int r = 0; r < 7; r++) {
            long t0 = System.nanoTime();
            for (int i = 0; i < N; i++) { Unifier u = new Unifier(); if (u.unifies(l1, l2)) sink++; }
            runs.add((System.nanoTime() - t0) / (double) N);
        }
        metric("UNIFY_NS", median(runs));
    }

    // 2. belief base insertion ---------------------------------------------
    static double insertOnce(Literal[] lits) throws Exception {
        DefaultBeliefBase bb = new DefaultBeliefBase();
        bb.init(null, null);
        long t0 = System.nanoTime();
        for (Literal l : lits) bb.add(l.copy());
        double ms = (System.nanoTime() - t0) / 1e6;
        sink += bb.size();
        return ms;
    }

    static void benchBeliefBase() throws Exception {
        final int N = 10000;
        Literal[] lits = new Literal[N];
        for (int i = 0; i < N; i++)   // parsed ONCE, outside every timed region
            lits[i] = ASSyntax.parseLiteral("entity_" + (i % 500) + "(" + i + ".0, active)[source(percept)]");
        for (int i = 0; i < 10; i++) insertOnce(lits);
        List<Double> runs = new ArrayList<>();
        for (int r = 0; r < 30; r++) runs.add(insertOnce(lits));
        metric("BB_INSERT_MS_10000", median(runs));
    }

    // 3. SLD resolution (rules in the belief base, ground query) --------------
    static void benchSld(int depth) throws Exception {
        Agent ag = newAgent(null);
        ag.getBB().add(ASSyntax.parseRule("path(X,Y) :- edge(X,Y)."));
        ag.getBB().add(ASSyntax.parseRule("path(X,Y) :- edge(X,Z) & path(Z,Y)."));
        for (int i = 0; i < depth; i++) ag.getBB().add(ASSyntax.parseLiteral("edge(node_" + i + ", node_" + (i + 1) + ")"));
        Literal q = ASSyntax.parseLiteral("path(node_0, node_" + depth + ")");
        if (!ag.believes(q, new Unifier())) throw new IllegalStateException("SLD query failed at depth " + depth);
        final int N = 5000;
        for (int i = 0; i < 5000; i++) if (ag.believes(q, new Unifier())) sink++;
        List<Double> runs = new ArrayList<>();
        for (int r = 0; r < 7; r++) {
            long t0 = System.nanoTime();
            for (int i = 0; i < N; i++) if (ag.believes(q, new Unifier())) sink++;
            runs.add((System.nanoTime() - t0) / 1e3 / N);
        }
        metric("SLD_US_DEPTH_" + depth, median(runs));
    }

    // 4. identical ASL program run to completion ----------------------------
    static long lastCycles;

    static double workloadOnce(int limit) throws Exception {
        Agent ag = newAgent(parityAsl);
        ag.addBel(ASSyntax.parseLiteral("limit(" + limit + ")"));
        TransitionSystem ts = ag.getTS();
        ts.getC().addAchvGoal(ASSyntax.parseLiteral("run"), null);
        Literal done = ASSyntax.parseLiteral("done");
        long c = 0;
        long t0 = System.nanoTime();
        while (!ag.believes(done, new Unifier())) {
            ts.reasoningCycle();
            if (++c > 5_000_000) throw new IllegalStateException("workload did not terminate");
        }
        double ms = (System.nanoTime() - t0) / 1e6;
        lastCycles = c;
        return ms;
    }

    static void benchWorkload() throws Exception {
        for (int limit : new int[] { 250, 500, 1000, 2000 }) {
            for (int i = 0; i < 3; i++) workloadOnce(limit);
            List<Double> runs = new ArrayList<>();
            for (int r = 0; r < 15; r++) runs.add(workloadOnce(limit));
            metric("WORKLOAD_MS_N" + limit, median(runs));
            metric("WORKLOAD_CYCLES_N" + limit, lastCycles);
        }
    }

    // 5. memory per agent (cleaner_robot.asl) --------------------------------
    static long usedHeap() {
        for (int i = 0; i < 4; i++) { System.gc(); try { Thread.sleep(100); } catch (Exception ignored) { } }
        Runtime rt = Runtime.getRuntime();
        return rt.totalMemory() - rt.freeMemory();
    }

    static void benchMemory() throws Exception {
        final int N = 1000;
        List<Agent> agents = new ArrayList<>(N);
        newAgent(cleanerAsl);                       // class loading / static init outside the measurement
        long before = usedHeap();
        for (int i = 0; i < N; i++) agents.add(newAgent(cleanerAsl));
        long after = usedHeap();
        metric("MEM_PER_AGENT_KB", (after - before) / (double) N / 1024.0);
        sink += agents.size();
    }

    public static void main(String[] args) throws Exception {
        System.setProperty("jason.mindinspector.web", "false");
        parityAsl = args[0];
        cleanerAsl = args[1];
        java.util.logging.LogManager.getLogManager().reset();
        metric("PROCESS_RSS_BASELINE_MB", vmRssKb() / 1024.0);
        benchUnification();
        benchBeliefBase();
        benchSld(5);
        benchSld(10);
        benchSld(20);
        benchWorkload();
        benchMemory();
        System.exit(0);
    }
}
