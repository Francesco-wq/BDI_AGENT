// =============================================================================
// MINIGAME 2: SMART WAREHOUSE LOGISTICS & FAILURE RECOVERY - Dispatcher Agent
// Derived from scenario_f_warehouse_logistics/dispatcher.asl
// =============================================================================

// Initial Beliefs
hub_online(true).
active_bay(shipping_bay).

// Deductive Horn Rules
can_assign(Order) :- hub_online(true) & not dispatched(Order).

// Deliberative Plans
+!start : true <-
    +dispatcher_ready(true).

+!dispatch_order(Order, Shelf) : can_assign(Order) <-
    +dispatched(Order);
    assign_carrier(Order, Shelf);
    .send(warehouse_robot_1, achieve, deliver_pkg(Order, Shelf)).

+!reroute_order(Order, Shelf) : true <-
    log_reroute(Order, Shelf);
    .send(warehouse_robot_2, achieve, deliver_pkg(Order, Shelf)).

+delivery_done(Order) : true <-
    -delivery_done(Order);
    -dispatched(Order);
    complete_manifest(Order).

