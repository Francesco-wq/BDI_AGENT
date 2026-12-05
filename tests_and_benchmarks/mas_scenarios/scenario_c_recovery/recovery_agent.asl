// Recovery Agent
connection(down).

+!start : true <-
    .print("RecoveryAgent: System startup...");
    !connect.

// Primary attempt: fails if connection is down
+!connect : connection(up) <-
    .print("RecoveryAgent: Primary connection active.").

// Fallback plan: triggered when primary is down
+!connect : connection(down) <-
    .print("RecoveryAgent: Primary connection FAILED. Activating emergency network.");
    !activate_emergency.

+!activate_emergency : true <-
    -connection(down);
    +connection(up);
    .print("RecoveryAgent: Emergency network ACTIVATED successfully.").
