// Leader Agent
+!start : true <-
    .print("Leader: Starting broadcast transmission to all workers...");
    .broadcast("achieve", task("area_inspection")).
