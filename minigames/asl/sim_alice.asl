// ==============================================================================
// AgentSpeak(L) Specification for Sim: Alice
// Role: Executive Chef & Pantry Manager ("House Chef")
// File: res://asl/sim_alice_chef.asl
// ==============================================================================

// Initial Beliefs
role("chef").
cooking_skill(5).
hunger(80).
energy(75).
hygiene(85).
fun(55).
social(65).
status("idle").
location("living_room").
fridge_stocked.

// Initial Goal
!live.

// ==============================================================================
// ROLE INFERENCE RULES (AgentSpeak Inference Rules)
// Formal syntax: Head :- Body.
// ==============================================================================

// 1. Rule: Duty to cook if roommates are hungry and fridge is stocked
duty_cook :- household_hungry & fridge_stocked & kitchen_clean.

// 2. Rule: Roommates in need of food
household_hungry :- hungry_roommates(N) & N >= 1.

// 3. Rule: Pantry is empty and requires restocking using family funds
needs_groceries :- fridge_empty & family_funds(F) & F >= 40.

// 4. Rule: Kitchen is clean and safe for cooking
kitchen_clean :- not stove_dirty.

// 5. Rule: Alice is exhausted and must rest
exhausted :- energy(E) & E < 25.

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
// Priority 1: Urgent personal survival (critical hunger)
+!evaluate_duties : hunger(H) & H < 30 <-
    !satisfy_personal_hunger.

// Priority 2: Critical sleep
+!evaluate_duties : exhausted <-
    !satisfy_sleep.

// Priority 3: CHEF ROLE - Cook for the whole household if hungry
+!evaluate_duties : duty_cook <-
    !cook_family_feast.

// Priority 4: CHEF ROLE - Buy groceries to restock pantry
+!evaluate_duties : needs_groceries <-
    !restock_pantry.

// Priority 5: Personal hygiene
+!evaluate_duties : hygiene(Hy) & Hy < 30 <-
    !satisfy_hygiene.

// Priority 6: Leisure and recreation
+!evaluate_duties : fun(F) & F < 40 <-
    !satisfy_fun.

// Fallback: Relax or wander
+!evaluate_duties : true <-
    !idle_activity.

// ==============================================================================
// ACTION EXECUTION PLANS
// ==============================================================================

// Plan: Cook a feast for the whole household
+!cook_family_feast : true <-
    interact_object("stove");
    serve_meal_on("dining_table");
    -household_hungry;
    +food_ready_on_table.

// Plan: Restock pantry
+!restock_pantry : true <-
    buy_groceries(40);
    interact_object("fridge");
    -fridge_empty;
    +fridge_stocked.

// Plan: Personal hunger
+!satisfy_personal_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Plan: Sleep
+!satisfy_sleep : true <-
    interact_object("bed_alice");
    -energy(_);
    +energy(100).

// Plan: Hygiene
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Plan: Leisure
+!satisfy_fun : true <-
    interact_object("tv");
    -fun(_);
    +fun(100).

// Plan: Leisure activity at home
+!idle_activity : true <-
    interact_object("sofa").

// Player command override
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
