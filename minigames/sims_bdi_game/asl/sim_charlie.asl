// ==============================================================================
// AgentSpeak(L) Specification for Sim: Charlie
// Role: Estate Caretaker & Housekeeper ("Housekeeper & Maintenance")
// File: res://asl/sim_charlie_cleaner.asl
// ==============================================================================

// Initial Beliefs
role("housekeeper").
hunger(65).
energy(70).
hygiene(80).
fun(50).
social(55).
status("idle").
location("bathroom").
dirty_objects_count(0).

// Initial Goal
!live.

// ==============================================================================
// ROLE INFERENCE RULES (AgentSpeak Inference Rules)
// Formal syntax: Head :- Body.
// ==============================================================================

// 1. Rule: Priority sanitation emergency (dirty bathroom or dirty dishes)
urgent_sanitation :- bathroom_dirty | dirty_dishes.

// 2. Rule: Widespread disorder detected in the house
house_messy :- dirty_objects_count(D) & D >= 1.

// 3. Rule: Physical capacity to perform cleaning (sufficient energy)
ready_to_clean :- energy(E) & E >= 15.

// 4. Rule: Primary duty of active cleaning
duty_clean :- (urgent_sanitation | house_messy) & ready_to_clean.

// 5. Rule: Hungry roommate (Charlie also seeks food if served on the table)
food_served_ready :- food_ready_on_table.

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

// Priority 2: HOUSEKEEPER ROLE - Urgent sanitation of bathroom or dishes
+!evaluate_duties : urgent_sanitation & ready_to_clean <-
    !sanitize_urgent_area.

// Priority 3: HOUSEKEEPER ROLE - General cleaning and tidying
+!evaluate_duties : duty_clean <-
    !clean_and_organize_house.

// Priority 4: Hot meal served at table by Chef Alice
+!evaluate_duties : food_served_ready & hunger(H) & H < 70 <-
    !eat_served_meal.

// Priority 5: Sleep
+!evaluate_duties : energy(E) & E < 25 <-
    !satisfy_sleep.

// Priority 6: Personal hygiene
+!evaluate_duties : hygiene(Hy) & Hy < 35 <-
    !satisfy_hygiene.

// Fallback: Relax on the sofa
+!evaluate_duties : true <-
    !relax_sofa.

// ==============================================================================
// ACTION EXECUTION PLANS
// ==============================================================================

// Plan: Urgent sanitation (shower and sink)
+!sanitize_urgent_area : bathroom_dirty <-
    interact_object("shower");
    interact_object("sink");
    -bathroom_dirty.

+!sanitize_urgent_area : dirty_dishes <-
    interact_object("dining_table");
    interact_object("sink");
    -dirty_dishes.

// Plan: General cleaning and house tidying
+!clean_and_organize_house : true <-
    interact_object("dining_table");
    interact_object("sink");
    -dirty_objects_count(_);
    +dirty_objects_count(0).

// Plan: Eat the meal prepared by Alice
+!eat_served_meal : true <-
    interact_object("dining_table");
    -hunger(_);
    +hunger(100);
    +dirty_dishes.

// Plan: Personal hunger at the fridge
+!satisfy_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Plan: Sleep in bed
+!satisfy_sleep : true <-
    interact_object("bed_charlie");
    -energy(_);
    +energy(100).

// Plan: Personal shower
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Plan: Relaxation
+!relax_sofa : true <-
    interact_object("sofa");
    -fun(F);
    +fun(F + 25).

// Player command override
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
