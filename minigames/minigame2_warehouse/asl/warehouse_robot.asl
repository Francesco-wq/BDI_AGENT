// =============================================================================
// MINIGAME 2: SMART WAREHOUSE LOGISTICS & FAILURE RECOVERY - Carrier Robot
// Derived from scenario_f_warehouse_logistics/robot_alpha.asl & scenario_c_recovery
// =============================================================================

// Initial Beliefs
at(hub).
battery(100).
path_clear(corridor_a).

// Deductive Horn Rules
low_power :- battery(15).
route_safe :- path_clear(corridor_a) & not low_power.

// Deliberative & Failure Recovery Plans
+!start : true <-
    +carrier_ready(true).

+!deliver_pkg(Order, Shelf) : low_power <-
    !emergency_charge;
    !deliver_pkg(Order, Shelf).

+!deliver_pkg(Order, Shelf) : true <-
    navigate_to(Shelf);
    grab_package(Order, Shelf);
    navigate_to(shipping_bay);
    drop_package(Order);
    .send(warehouse_dispatcher, tell, delivery_done(Order)).

// Goal Deletion / Failure Recovery Plan (-!goal) triggered when an action fails!
-!deliver_pkg(Order, Shelf) : true <-
    +obstacle_detected(Shelf);
    execute_recovery_protocol(Order, Shelf);
    navigate_to(hub);
    .send(warehouse_dispatcher, achieve, reroute_order(Order, Shelf)).

+!emergency_charge : true <-
    navigate_to(charging_station);
    fast_charge;
    -battery(15);
    +battery(100).

