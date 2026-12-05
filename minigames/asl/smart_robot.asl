// Base facts (explicit beliefs)
battery_level(80).
dirt_detected(kitchen).
dirt_detected(living_room).

+!start : true <-
    .print("Starting Smart Robot agent.");
    !clean_rooms.

+!clean_rooms : dirt_detected(R) & battery_level(B) & B > 20 <-
    .print("Smart Robot: heading to clean room: ", R);
    move_to(R);
    clean_room(R);
    -dirt_detected(R);
    !clean_rooms.

+!clean_rooms : battery_level(B) & B <= 20 <-
    .print("Warning! Battery is too low. Returning to charging dock.");
    move_to(chargestation);
    recharge(100);
    -battery_level(_);
    +battery_level(100);
    !clean_rooms.

+!clean_rooms : true <-
    .print("No action required for Smart Robot. Entering standby.");
    move_to(chargestation).
