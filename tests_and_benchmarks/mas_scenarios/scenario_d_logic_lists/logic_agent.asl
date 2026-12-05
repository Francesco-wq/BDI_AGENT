// Logic & Lists Agent
value(10).
value(5).
value(20).

greater_than_eight(X) :- value(X) & X > 8 .

+!start : true <-
    .print("LogicAgent: Starting logic and lists test...");
    !test_findall;
    !test_lists.

+!test_findall : true <-
    .findall(X, greater_than_eight(X), ResultList);
    .count(greater_than_eight(_), C);
    .print("LogicAgent: Elements found > 8:", ResultList, "Count:", C).

+!test_lists : true <-
    .length([10, 20, 30], L);
    .sort([30, 10, 20], Sorted);
    .print("LogicAgent: List length:", L, "Sorted list:", Sorted).
