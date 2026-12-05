// ==============================================================================
// AgentSpeak(L) Specification for Sim: Bob
// Role: Tech Freelancer & Software Engineer ("Freelance Programmer")
// File: res://asl/sim_bob_coder.asl
// ==============================================================================

// Initial Beliefs
role("coder").
hunger(70).
energy(65).
hygiene(80).
fun(40).
social(40).
status("idle").
location("office").
sprint_progress(30).
coffee_consumed(0).

// Initial Goal
!live.

// ==============================================================================
// ROLE INFERENCE RULES (AgentSpeak Inference Rules)
// Formal syntax: Head :- Body.
// ==============================================================================

// 1. Rule: Urgent programming deadline
deadline_urgent :- sprint_progress(P) & P < 70.

// 2. Rule: Fit to work on code (sufficient energy and not in burnout)
can_code :- energy(E) & E >= 20 & not mental_burnout.

// 3. Rule: Mental burnout due to lack of fun
mental_burnout :- fun(F) & F < 25.

// 4. Rule: Need caffeine to support night sprint
needs_caffeine :- energy(E) & E < 50 & deadline_urgent.

// 5. Rule: Primary duty to code and earn simoleons
duty_work :- deadline_urgent & can_code.

// ==============================================================================
// COGNITIVE BDI PLANS (AgentSpeak Plans)
// Formal syntax: TriggerEvent : ContextGuard <- PlanBody.
// ==============================================================================

// Main life cycle
+!live : true <-
    !evaluate_duties;
    .wait(1000);
    !live.

// Deliberative priority selection:
// Priority 1: Personal survival (critical hunger)
+!evaluate_duties : hunger(H) & H < 30 <-
    !satisfy_hunger.

// Priority 2: Mental burnout -> Mandatory gaming break
+!evaluate_duties : mental_burnout <-
    !recover_burnout.

// Priority 3: Need caffeine before programming
+!evaluate_duties : needs_caffeine <-
    !drink_espresso.

// Priority 4: CODER ROLE - Complete the software sprint
+!evaluate_duties : duty_work <-
    !develop_software_sprint.

// Priority 5: Sleep
+!evaluate_duties : energy(E) & E < 20 <-
    !satisfy_sleep.

// Priority 6: Hygiene
+!evaluate_duties : hygiene(Hy) & Hy < 30 <-
    !satisfy_hygiene.

// Fallback: Continued work or relaxation
+!evaluate_duties : true <-
    !idle_activity.

// ==============================================================================
// ACTION EXECUTION PLANS
// ==============================================================================

// Plan: Work on computer and earn family funds
+!develop_software_sprint : true <-
    interact_object("computer");
    earn_funds(120);
    -sprint_progress(P);
    +sprint_progress(100).

// Plan: Drink espresso for energy and focus
+!drink_espresso : true <-
    interact_object("coffee_machine");
    -energy(E);
    +energy(E + 35);
    -fun(F);
    +fun(F + 15).

// Plan: Gaming break to fight burnout
+!recover_burnout : true <-
    interact_object("tv");
    -fun(_);
    +fun(100).

// Plan: Eat at fridge or dining table
+!satisfy_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Plan: Sleep in bed
+!satisfy_sleep : true <-
    interact_object("bed_bob");
    -energy(_);
    +energy(100).

// Plan: Shower
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Plan: Idle activity
+!idle_activity : true <-
    interact_object("computer").

// Player command override
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
