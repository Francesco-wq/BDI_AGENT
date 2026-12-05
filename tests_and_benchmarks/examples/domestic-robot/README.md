# Results

The test for the `domestic-robot` example was partially successful.

All 3 agent files (`robot.asl`, `owner.asl`, and `supermarket.asl`) were parsed correctly by the AST parser, and the transpiler successfully generated the C++ code files.

However, the final C++ compilation with `g++` failed. This happened because the plan bodies contain complex chained arithmetic expressions (such as calculating product quantities and prices like `X * 5000 + 2000`). In the generated C++, these nested numeric expressions caused a type mismatch with the `bdi::Term` constructor. Furthermore, the complete scenario needs the external Java class `HouseEnv.java` to simulate the house environment.
