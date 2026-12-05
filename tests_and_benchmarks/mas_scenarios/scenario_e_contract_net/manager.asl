// Manager Agent (Contract Net Protocol)
task("heavy_transport", 100).

+!start : task(TaskName, MaxBudget) <-
    .print("Manager: Starting Call For Proposal (CFP) for:", TaskName);
    .broadcast("achieve", cfp(TaskName, MaxBudget)).

+!propose(TaskName, BidAmount) : true <-
    .print("Manager: Received proposal with cost:", BidAmount);
    +offer(TaskName, BidAmount);
    !check_offers.

+!check_offers : offer(TaskName, Cost) & Cost <= 50 <-
    .print("Manager: Excellent offer received (", Cost, ") - Immediate assignment.");
    .broadcast("achieve", accept_proposal(TaskName)).

+!check_offers : true <-
    .print("Manager: Waiting for further offers...").
