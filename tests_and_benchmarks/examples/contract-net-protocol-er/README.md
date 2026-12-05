# Results

The test for the `contract-net-protocol-er` example was partially successful.

2 out of 5 agent files (`pn.asl` and `pr.asl`) were successfully parsed and compiled into the C++ executable.

On the other hand, `c.asl` and `c_alt.asl` failed during parsing. In particular, `c.asl` contains procedural imperative programming constructs, such as `for (...) { if (...) }` loops inside plan bodies. These constructs are proprietary Java extensions introduced in Jason and do not belong to the formal declarative AgentSpeak(L) specification, which our transpiler strictly follows.
