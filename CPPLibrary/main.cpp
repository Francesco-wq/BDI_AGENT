#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;

// Forward declaration per Agent, così il codice compila anche
// senza includere i file che potrebbero avere errori in corso di sviluppo.
class Agent;

// Variabili globali per la sincronizzazione del round robin
mutex mtx;
condition_variable cv;
int current_turn = 0;
bool stop_simulation = false;
const int NUM_AGENTS = 3;

// Funzione che sarà eseguita da ogni thread
void run_agent(int agent_id, Agent* agent) {
    while (true) {
        unique_lock<mutex> lock(mtx);
        
        // Aspetta finché non è il proprio turno o la simulazione è finita
        cv.wait(lock, [agent_id] { 
            return current_turn == agent_id || stop_simulation; 
        });

        if (stop_simulation) {
            break; // Esci se la simulazione è terminata
        }

        // --- INIZIO ESECUZIONE ATTUALE DELL'AGENTE ---
        cout << "Agent " << agent_id << " in esecuzione." << endl;
        
        // Qui si richiamerebbero i metodi dell'agente, es:
        // agent->executeStep(); 
        
        // Simula il tempo di elaborazione di un passo dell'agente
        this_thread::sleep_for(chrono::milliseconds(200)); 
        // --- FINE ESECUZIONE DELL'AGENTE ---

        // Passa il turno al prossimo agente nel round robin
        current_turn = (current_turn + 1) % NUM_AGENTS;
        
        // Notifica tutti gli altri thread (si sveglierà quello col turno corretto)
        cv.notify_all();
    }
}

int main(int argc, char **argv) { 
    // Tot secondi di default o passati da riga di comando
    int tot_secondi = 5;
    if (argc > 1) {
        try {
            tot_secondi = stoi(argv[1]);
        } catch (...) {
            cerr << "Argomento non valido, uso il default di " << tot_secondi << " secondi." << endl;
        }
    }

    // Creiamo un array di puntatori ad agenti. Nella pratica 
    // sostituirai i nullptr con le vere istanze della classe Agent.
    Agent* agents[NUM_AGENTS] = {nullptr, nullptr, nullptr};
    vector<thread> threads;

    cout << "====== AVVIO SIMULAZIONE ======" << endl;
    cout << "Numero Agenti: " << NUM_AGENTS << endl;
    cout << "Durata della simulazione: " << tot_secondi << " secondi\n" << endl;
    
    // Creazione ed avvio dei thread
    for (int i = 0; i < NUM_AGENTS; ++i) {
        threads.push_back(thread(run_agent, i, agents[i]));
    }

    // Il thread principale aspetta per il tempo specificato
    this_thread::sleep_for(chrono::seconds(tot_secondi));

    // Scaduto il tempo "tot", segnaliamo ai thread di interrompersi
    {
        lock_guard<mutex> lock(mtx);
        stop_simulation = true;
    }
    
    cout << "\n====== TERMINE TEMPO - CHIUSURA THREAD ======" << endl;
    cv.notify_all(); // Rilasciamo eventuali thread in wait per farli uscire

    // Attendiamo in modo pulito che ogni thread concluda l'esecuzione
    for (int i = 0; i < NUM_AGENTS; ++i) {
        if (threads[i].joinable()) {
            threads[i].join();
            cout << "Thread dell'Agente " << i << " terminato." << endl;
        }
    }

    cout << "Simulazione conclusa con successo." << endl;
    return 0; 
}