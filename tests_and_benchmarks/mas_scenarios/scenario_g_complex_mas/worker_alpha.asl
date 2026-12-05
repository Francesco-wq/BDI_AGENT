// Worker Alpha ASL
+team_member[source(M)] : true <-
    .print("WorkerAlpha: Registered team signal from coordinator: ", M).

+!execute_task(T) : true <-
    .print("WorkerAlpha: Received cons task: ", T);
    .add_annot(T, completed, TAnnotated);
    .print("WorkerAlpha: Applied annotation to task: ", TAnnotated).
