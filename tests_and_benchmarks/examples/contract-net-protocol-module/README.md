# Results

The test for the `contract-net-protocol-module` example failed.

None of the 6 agent files could be parsed by our transpiler.

This happened because this example uses modular namespaces (`{ begin namespace(...) }` and prefix notation like `+T::winner`), which were introduced in Jason 2.0+. These features are experimental module extensions that depend heavily on the Java runtime and are outside the standard AgentSpeak(L) grammar used in our project.
