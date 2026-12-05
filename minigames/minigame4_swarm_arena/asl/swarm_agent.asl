// =============================================================================
// MINIGAME 4: BDI SWARM STRESS-TEST & PERCEPTION WAVE ARENA - Swarm Agent
// Derived from Jason examples/game-of-life/cell.asl & examples/room
// =============================================================================

// Initial Beliefs
state(calm).
energy_ok(true).

// Deductive Horn Rules
must_evacuate :- hazard_alert(core) & energy_ok(true).
can_stabilize :- anomaly_detected(core) & not hazard_alert(core).

// Deliberative Plans
+!start : true <-
    +agent_online(true).

+!react_wave(Zone) : must_evacuate <-
    -state(calm);
    +state(evacuating);
    swarm_evacuate(Zone).

+!react_wave(Zone) : can_stabilize <-
    -state(calm);
    +state(stabilizing);
    swarm_contain_anomaly(Zone).

+!react_wave(Zone) : true <-
    -state(evacuating);
    -state(stabilizing);
    +state(calm);
    swarm_patrol(Zone).

+!reset_calm : true <-
    -hazard_alert(core);
    -anomaly_detected(core);
    -state(evacuating);
    -state(stabilizing);
    +state(calm);
    swarm_return_formation.

