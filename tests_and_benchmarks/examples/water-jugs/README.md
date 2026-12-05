# Results

The test for the `water-jugs` example failed.

None of the 3 agent files could be parsed by our transpiler.

The reason for this failure is that this example uses proprietary Jason Java bindings. In particular, it uses `register_function("search.h", 2, "h")` to call an external Java heuristic A* search library directly inside AgentSpeak plans, as well as arithmetic expressions inside trigger events. These are JVM-specific extensions rather than pure declarative AgentSpeak(L).
