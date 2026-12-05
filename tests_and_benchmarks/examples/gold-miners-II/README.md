# Results

The test for the `gold-miners-II` example was partially successful.

1 out of the 9 agent files was parsed and transpiled into C++, and the resulting project compiled into `mas_app`.

The other 8 agent files failed during the parsing step. They rely heavily on advanced Jason features such as custom include directives, plan failure handlers with multiple triggers, and custom arithmetic operators in plan contexts. These constructs are specific to the Jason engine and are not part of pure AgentSpeak(L).
