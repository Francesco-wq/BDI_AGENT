test(1).

+!start : true <-
    .length([1,2,3,4], Len);
    .print("Lunghezza:", Len);
    .nth(2, [a,b,c,d], Elem);
    .print("Elemento 2:", Elem);
    .append([1,2], [3,4], App);
    .print("Append:", App);
    .reverse([1,2,3], Rev);
    .print("Reverse:", Rev).
