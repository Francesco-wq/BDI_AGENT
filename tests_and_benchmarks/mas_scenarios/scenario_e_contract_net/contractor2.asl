// Contractor 2
distance(80).
workload(10).

+!cfp(TaskName, MaxBudget) : distance(D) & workload(C) <-
    .print("Contractor2: Evaluating CFP for", TaskName);
    .send("manager", "achieve", propose(TaskName, 90)).

+!accept_proposal(TaskName) : true <-
    .print("Contractor2: Awarded task", TaskName, "- Starting work!");
    !execute_task(TaskName).

+!execute_task(TaskName) : true <-
    .print("Contractor2: Task", TaskName, "COMPLETED successfully.").
