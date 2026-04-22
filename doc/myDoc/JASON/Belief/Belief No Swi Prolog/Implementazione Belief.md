Ho deciso di implementare i Belief usando la seguente classe:

class Belief : class Node {
private:
	std::string name; // <-- nome del funtore
	 Node* rule;         // <-- contiene le varie possibili rule
	 std::vector<"Term"> terms; // <--contiene i vari termini
	 std::vector<"Annotation"> annotations; // <-- contiene i vari annotation         
};

La struttura base del Belief che mi aspetto che abbia alla fine è la seguente

---
Belief("prova", 
	 { Term("A", STRING), 
	   Term("termine", 
		   {Term("A", NUMBER)
		   }
	)})

