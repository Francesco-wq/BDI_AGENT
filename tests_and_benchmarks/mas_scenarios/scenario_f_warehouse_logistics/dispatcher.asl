// Warehouse Dispatcher
package("Package_A", "Zone_North").
package("Package_B", "Zone_South").

+!start : true <-
    .print("Dispatcher: Warehouse order assignment in progress...");
    !assign_orders.

+!assign_orders : package(P, Z) <-
    .print("Dispatcher: Assigning order:", P, "destined for:", Z);
    .send("robot_alpha", "achieve", transport(P, Z));
    -package(P, Z);
    !assign_orders.

+!assign_orders : not package(_, _) <-
    .print("Dispatcher: All warehouse packages have been assigned.").
