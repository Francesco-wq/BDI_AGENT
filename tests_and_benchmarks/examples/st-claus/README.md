# Results

The test for the `st-claus` example was partially successful.

1 out of the 3 agent files (`secretary.asl`) was successfully parsed, transpiled, and compiled into the `mas_app` binary.

However, `santa.asl` and `worker.asl` failed during the parsing phase. They use Jason concurrency synchronization features, such as `.wait` and `.count` internal actions with special dot syntax, which are not part of standard AgentSpeak(L).
