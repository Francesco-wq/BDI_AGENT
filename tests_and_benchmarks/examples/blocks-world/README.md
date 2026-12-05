# Results

The test for the `blocks-world` example was mostly successful.

4 out of the 5 agent files (`agent.asl`, `agent_c.asl`, `agent_g.asl`, and `agent_p.asl`) were parsed and transpiled into C++ without problems. The generated C++ application also compiled successfully with `g++`.

The only file that failed was `agent_o.asl`. This happened because it uses a specific Jason internal action (`.find_all`) with an inline syntax and dot notation that is not supported by our declarative Lark grammar. Additionally, the original simulation relies on a Java environment class to display the blocks graphically.
