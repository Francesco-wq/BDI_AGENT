// Contractor 1
distance(40).
workload(5).

+!cfp(TaskName, MaxBudget) : distance(D) & workload(C) <-
    .print("Contractor1: Evaluating CFP for", TaskName);
    .send("manager", "achieve", propose(TaskName, 45)).

+!accept_proposal(TaskName) : true <-
    .print("Contractor1: Awarded task", TaskName, "- Starting work!");
    !execute_task(TaskName).

+!execute_task(TaskName) : true <-
    .print("Contractor1: Task", TaskName, "COMPLETED successfully.").
