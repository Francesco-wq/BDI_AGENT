// =============================================================================
// MINIGAME 3: DOMESTIC BUTLER, OWNER & SUPERMARKET - House Owner Agent
// Derived from Jason examples/domestic-robot/owner.asl
// =============================================================================

// Initial Beliefs
mood(relaxed).
thirsty(true).

// Deliberative Plans
+!start : true <-
    +owner_at(sofa).

+!request_drink : true <-
    ask_butler_for_beer;
    .send(butler_robot, achieve, bring_beer).

+beer_delivered(Temp) : true <-
    -beer_delivered(Temp);
    drink_beer(Temp);
    -thirsty(true).

+water_delivered(Kind) : true <-
    -water_delivered(Kind);
    drink_water(Kind);
    -thirsty(true).

