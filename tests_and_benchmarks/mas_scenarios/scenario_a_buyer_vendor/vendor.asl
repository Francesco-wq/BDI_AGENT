// Vendor Agent
stock("laptop", 75).
stock("phone", 500).

can_sell(Item, Price) :- stock(Item, MinPrice) & Price >= MinPrice .

+!request_quote(Item, OfferPrice) : can_sell(Item, OfferPrice) <-
    .print("Vendor: Offer for", Item, "of", OfferPrice, "ACCEPTED.");
    .send("buyer", "achieve", deal_accepted(Item, OfferPrice)).

+!request_quote(Item, OfferPrice) : not can_sell(Item, OfferPrice) <-
    .print("Vendor: Offer for", Item, "of", OfferPrice, "REJECTED. Insufficient price.").
