// =============================================================================
// MINIGAME 3: DOMESTIC BUTLER, OWNER & SUPERMARKET - Butler Robot Agent
// Derived from Jason examples/domestic-robot/robot.asl
// =============================================================================

// Initial Beliefs
at(dock).
stock_available(beer).
health_limit_ok(owner).

// Deductive Horn Rules
can_serve_owner :- stock_available(beer) & health_limit_ok(owner).
needs_restock :- not stock_available(beer).
limit_exceeded :- not health_limit_ok(owner).

// Deliberative Plans
+!start : true <-
    +butler_ready(true).

+!bring_beer : can_serve_owner <-
    walk_to(fridge);
    open_fridge_take_beer;
    walk_to(sofa);
    hand_beer_to_owner;
    .send(house_owner, tell, beer_delivered(cold)).

+!bring_beer : needs_restock <-
    notify_fridge_empty;
    .send(supermarket_vendor, achieve, deliver_order(beer)).

+!bring_beer : limit_exceeded <-
    refuse_health_limit;
    walk_to(kitchen);
    bring_water_instead;
    .send(house_owner, tell, water_delivered(healthy)).

+restock_arrived(Item) : true <-
    -restock_arrived(Item);
    walk_to(door);
    collect_delivery(Item);
    walk_to(fridge);
    refill_fridge(Item);
    +stock_available(beer);
    !bring_beer.

