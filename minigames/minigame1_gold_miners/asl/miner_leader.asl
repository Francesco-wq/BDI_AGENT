// =============================================================================
// MINIGAME 1: GOLD MINERS & CONTRACT-NET AUCTION - Leader Agent
// Derived from Jason examples/gold-miners & examples/contract-net-protocol
// =============================================================================

// Initial Beliefs
depot_at(depot).
leader_status(ready).
available_miner(gold_miner_1).
available_miner(gold_miner_2).
available_miner(gold_miner_3).

// Deductive Horn Rules
can_dispatch(Sector) :- gold_reported(Sector) & not assigned(Sector).

// Reactive & Deliberative Plans
+!start : true <-
    +leader_status(online).

+!report_gold_found(Sector) : true <-
    +gold_reported(Sector);
    !allocate_sector(Sector).

+!allocate_sector(Sector) : can_dispatch(Sector) & available_miner(Miner) <-
    +assigned(Sector);
    -available_miner(Miner);
    announce_contract(Miner, Sector);
    .send(Miner, achieve, collect_gold(Sector)).

+!allocate_sector(Sector) : true <-
    broadcast_cfp(Sector).

+deposit_confirmed(Sector) : true <-
    -deposit_confirmed(Sector);
    -gold_reported(Sector);
    -assigned(Sector);
    +available_miner(gold_miner_1);
    +available_miner(gold_miner_2);
    +available_miner(gold_miner_3);
    record_gold(Sector).

