// Controller Agent for Jason-style epistemic source verification:
// 1. Initial belief 'status(active).' -> implicitly receives [source(self)]
// 2. Belief 'obstacle(D)[source(Sender)]' -> unifies 'Sender' source from tell message
// 3. Belief 'temperature(T)' -> verifies asymmetric matching (no annotation required)
//    and context check with explicit query on 'status(S)[source(self)]'
// 4. Goal 'start_monitoring[source(Sender)]' -> tracks sender source for achieve performatives

// Implicit initial belief (will become status(active)[source(self)])
status(active).

+!start : true <-
    .print("Controller: System active and awaiting sensor signals...").

// Plan for belief received with source unified into variable M
+obstacle(D)[source(M)] : true <-
    .print("Controller: Detected obstacle in direction: ", D);
    .print("Controller: Epistemic source unified for obstacle: ", M);
    .print("Controller: [TEST PASSED 1] Dynamic source unification from tell succeeded!").

// Plan for temperature: demonstrates asymmetric subset matching and context check with source(self)
+temperature(T) : status(S)[source(self)] <-
    .print("Controller: Received temperature reading: ", T);
    .print("Controller: Verified internal status with source(self): ", S);
    .print("Controller: [TEST PASSED 2] Asymmetric subset matching and source(self) query succeeded!").

// Plan for achieve goal with sender source tracking
+!start_monitoring[source(M)] : true <-
    .print("Controller: Received monitoring goal sent by: ", M);
    .print("Controller: [TEST PASSED 3] Epistemic tracking in achieve goal succeeded!");
    .print("Controller: ALL EPISTEMIC VERIFICATIONS SCENARIO H COMPLETED SUCCESSFULLY.").
