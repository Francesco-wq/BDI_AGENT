// Warehouse Robot Alpha
battery(100).
status("operational").

+!transport(Package, Zone) : battery(B) & B > 40 <-
    .print("RobotAlpha: Handling", Package, "for", Zone, ". Initial battery:", B);
    .wait(10);
    -battery(B);
    +battery(B - 35);
    .print("RobotAlpha: Delivery of", Package, "completed in", Zone, ". Remaining battery:", B - 35).

+!transport(Package, Zone) : battery(B) & B <= 40 <-
    .print("RobotAlpha: Battery critical (", B, "%). Starting emergency recharge.");
    !recharge;
    !transport(Package, Zone).

+!recharge : true <-
    .print("RobotAlpha: Rapid recharging...");
    .wait(10);
    -battery(_);
    +battery(100);
    .print("RobotAlpha: Recharge completed (100%).").
