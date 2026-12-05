# Results

The test for the `contract-net-protocol` example was partially successful.

2 out of the 4 agent files (`pn.asl` and `pr.asl`) parsed correctly, and the transpiler generated C++ code that compiled successfully with `g++`.

However, `c.asl` and `p.asl` failed to parse. They use Jason-specific internal actions with custom arguments and nested parentheses that do not match our grammar. This example is purely logic-based and does not need any Java GUI, so the agents that followed standard AgentSpeak syntax worked as expected.
