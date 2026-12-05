// Coordinator ASL
+!start : true <-
    .print("Coordinator: Starting complex MAS system...");
    .broadcast(tell, team_member);
    .length([10, 20, 30, 40], N);
    .print("Coordinator: Calculated input list length: ", N);
    .list_reverse([10, 20, 30, 40], RevResult);
    .print("Coordinator: Reversed list via internal action: ", RevResult);
    !!supervise;
    !assign_group(["heavy_task", "light_task"]).

+!assign_group([H|T]) : true <-
    .print("Coordinator: Assigning task from head of cons list: ", H);
    .send(worker_alpha, achieve, execute_task(H));
    !assign_group(T).

+!assign_group([]) : true <-
    .print("Coordinator: All tasks in the cons list have been distributed!").

+!supervise : true <-
    .print("Coordinator: Background supervision activated (parallel goal)!");
    .findall(W, team_member[source(W)], Members);
    .length(Members, Count);
    .print("Coordinator: Found group members via findall: ", Members, " total: ", Count).
