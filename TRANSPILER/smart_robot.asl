// Base facts (explicit beliefs)
battery_level(15).
dirt_detected("kitchen").
dirt_detected("living_room").

// RULE 1: Deduces if the agent is in "low_battery" state based on numerical level
low_battery :- battery_level(B) & B <= 20 .

// RULE 2: A room needs cleaning if dirt is detected AND we are NOT in low_battery
// This rule queries a fact (dirt_detected) and a rule (low_battery)
needs_cleaning(Room) :- dirt_detected(Room) & not low_battery.

// PLANS
+!start : true <-
    .print("Starting intelligent agent.");
    !clean_rooms.

// If a room needs cleaning, clean it
+!clean_rooms : needs_cleaning(R) <-
    .print("Going to clean room: ", R);
    -dirt_detected(R); // Remove fact "dirt detected"
    !clean_rooms.      // Search for next room

// If in low_battery, the 'needs_cleaning' rule will fail,
// and the resolution engine will evaluate this condition.
+!clean_rooms : low_battery <-
    .print("Warning! Battery is too low. Returning to recharge base.").

// If no rooms need cleaning and battery is not low
+!clean_rooms : true <-
    .print("No action required. Going into standby.").
