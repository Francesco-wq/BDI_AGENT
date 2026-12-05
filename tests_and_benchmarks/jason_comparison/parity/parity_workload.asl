// Identical workload executed by Jason 3.3.0 and by the AgentSpeak->C++17 transpiler.
// Only belief-base updates, arithmetic, context guards and recursive subgoals are used
// (no external actions, no I/O), so that both runtimes execute exactly the same semantics.
// The belief limit(N) is injected by the harness (N is a benchmark parameter);
// the run is finished when the belief done is asserted.
counter(0).

+!run : limit(L) <- !loop(L).

+!loop(N) : counter(C) & C < N <- -+counter(C+1); !loop(N).
+!loop(N) : counter(C) & C >= N <- +done.
