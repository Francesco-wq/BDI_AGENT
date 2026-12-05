// Initial beliefs
battery(100).
position(chargestation).
room(kitchen).
room(living_room).
dirty(living_room).

// Initial goal
+!start : true <- 
    .print("Cleaner Robot ready for cleaning");
    !inspect_rooms.

// Plan: Inspect rooms
+!inspect_rooms : battery(B) & B > 30 <-
    .print("Battery sufficient (", B, "%). Starting inspection...");
    !clean_if_dirty.

// Plan: Return to dock if battery is low
+!inspect_rooms : battery(B) & B <= 30 <-
    .print("Battery low (", B, "%). Returning to dock.");
    !recharge.

// Plan: Clean dirty rooms
+!clean_if_dirty : dirty(S) <-
    .print("Found dirt in: ", S);
    move_to(S);
    -position(chargestation);
    +position(S);
    clean_room(S);
    -dirty(S);
    .print("Room ", S, " cleaned!");
    !inspect_rooms.

+!clean_if_dirty : not dirty(_) <-
    .print("All rooms are clean for Cleaner Robot. Resting.");
    move_to(chargestation);
    -position(living_room);
    -position(kitchen);
    +position(chargestation).

// Plan: Recharge
+!recharge : position(chargestation) <-
    .print("Charging...");
    recharge(100);
    -battery(_);
    +battery(100);
    .print("Recharge completed.");
    !inspect_rooms.

+!recharge : not position(chargestation) <-
    move_to(chargestation);
    -position(_);
    +position(chargestation);
    !recharge.
