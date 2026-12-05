// Buyer Agent
budget(100).
wanted("laptop", 80).

+!start : wanted(Item, Price) <-
    .print("Buyer: Requesting quote for", Item, "at max", Price);
    .send("vendor", "achieve", request_quote(Item, Price)).

+!deal_accepted(Item, FinalPrice) : budget(B) & B >= FinalPrice <-
    .print("Buyer: Accepting offer for", Item, "at price", FinalPrice);
    -budget(B);
    +budget(B - FinalPrice);
    .print("Buyer: Transaction complete. New budget:", B - FinalPrice).
