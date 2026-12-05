// =============================================================================
// MINIGAME 1: GOLD MINERS & CONTRACT-NET AUCTION - Autonomous Miner Agent
// Derived from Jason examples/gold-miners/miner.asl
// =============================================================================

// Initial Beliefs
at(depot).
battery(100).
carrying(none).

// Deductive Horn Rules
low_battery :- battery(15).
bag_free :- carrying(none) & not low_battery.
bag_full :- not carrying(none).

// Deliberative Plans
+!start : true <-
    !patrol_mine.

+!patrol_mine : low_battery <-
    !recharge_miner.

+!patrol_mine : true <-
    scan_for_gold.

+!collect_gold(Sector) : low_battery <-
    report_low_battery(Sector);
    !recharge_miner;
    !collect_gold(Sector).

+!collect_gold(Sector) : bag_free <-
    move_to_sector(Sector);
    pick_up_gold(Sector);
    -carrying(none);
    +carrying(Sector);
    move_to_sector(depot);
    deposit_gold(Sector);
    -carrying(Sector);
    +carrying(none);
    .send(miner_leader, tell, deposit_confirmed(Sector)).

+!collect_gold(Sector) : bag_full <-
    delegate_to_leader(Sector);
    .send(miner_leader, achieve, report_gold_found(Sector)).

+!recharge_miner : true <-
    move_to_sector(dock);
    recharge_battery;
    -battery(15);
    +battery(100).

