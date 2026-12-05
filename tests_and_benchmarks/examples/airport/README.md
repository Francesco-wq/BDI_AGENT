# Results

The test for the `airport` example was partially successful.

Only 1 out of the 3 agent files (`cph.asl`) was successfully parsed by our grammar. The transpiler generated the C++ code for this agent, and the C++ project compiled without any errors (`mas_app`).

However, the other two agents (`bd.asl` and `mds.asl`) failed during parsing:
- `bd.asl` uses strong negation with the tilde symbol (`~`), which is an extended Jason feature that is not included in our standard AgentSpeak(L) grammar.
- `mds.asl` uses complex nested terms with parentheses in a format not recognized by our parser.

Also, the complete example in Jason relies on an external Java graphical environment (`AirportModel.java`), which cannot run in pure standalone C++.
