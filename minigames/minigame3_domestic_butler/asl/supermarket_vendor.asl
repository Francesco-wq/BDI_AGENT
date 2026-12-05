// =============================================================================
// MINIGAME 3: DOMESTIC BUTLER, OWNER & SUPERMARKET - Supermarket Vendor Agent
// Derived from Jason examples/domestic-robot/supermarket.asl & scenario_a_buyer_vendor
// =============================================================================

// Initial Beliefs
warehouse_stock(100).
store_open(true).

// Deliberative Plans
+!start : true <-
    +vendor_online(true).

+!deliver_order(Item) : store_open(true) <-
    process_invoice(Item);
    dispatch_courier(Item);
    .send(butler_robot, tell, restock_arrived(Item)).

