# Results

The test for the `gold-miners` example failed.

Neither of the 2 agent files (`leader.asl` and `miner.asl`) could be parsed by our parser.

The reason is that these files use non-standard Jason syntax extensions. Specifically, they include inline annotations on plan actions and custom directives that our declarative grammar does not support. In addition, the simulation requires the graphical grid environment implemented in Java.
