#include <SWI-Prolog.h>
#include <iostream>

int main() {
    // Prova a inizializzare il motore Prolog
    char *av[] = {(char*)"test_prolog", NULL};
    if (PL_initialise(1, av)) {
        std::cout << "Prolog inizializzato con successo!" << std::endl;
        PL_halt(0);
    } else {
        std::cerr << "Errore nell'inizializzazione" << std::endl;
    }
    return 0;
}