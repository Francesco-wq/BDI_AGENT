# Results

The test for the `room` example failed.

None of the 3 agent files (`claustrophobe.asl`, `paranoid.asl`, and `porter.asl`) could be parsed.

This failure happened because all agents in this example make extensive use of strong negation (written with the tilde symbol `~`, like `~in(room)`). Our BDI transpiler implements standard Horn-clause semantics with Negation as Failure (NAF), so explicit strong negation is currently not supported in the grammar.
