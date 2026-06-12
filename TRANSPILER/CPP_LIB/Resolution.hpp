#ifndef BDI_RESOLUTION_HPP
#define BDI_RESOLUTION_HPP

#include "Literal.hpp"
#include <vector>
#include <string>

namespace bdi {

// ============================================================================
// 1. CLASS DEFINITIONS (Interfaces)
// ============================================================================

/**
 * @struct Clause
 * @brief Rappresenta una regola o un fatto nel database di risoluzione Prolog.
 * * Una clausola è la forma logica `Testa :- Corpo`. 
 * Se il corpo è vuoto (nessuna condizione), la clausola rappresenta un **fatto** sempre vero.
 * Se il corpo contiene dei letterali, rappresenta una **regola**: la Testa è vera se e solo se 
 * tutti i letterali nel Corpo possono essere dimostrati.
 */
struct Clause {
    Literal head;                 // La conclusione della regola (la "Testa")
    std::vector<Literal> body;    // Le precondizioni necessarie (il "Corpo"), in AND logico tra loro

    // Costruttore: accetta una testa e un corpo opzionale (se vuoto, è un Fatto)
    Clause(Literal h, std::vector<Literal> b = {});
};

/**
 * @class ResolutionEngine
 * @brief Motore di risoluzione logica Prolog-style (Horn Clauses).
 * * Implementa un sistema di dimostrazione automatica dei teoremi tramite DFS (Depth-First Search) 
 * e unificazione. È in grado di elaborare regole complesse per dedurre nuove informazioni 
 * a partire dalla `BeliefBase`. Utilizza il meccanismo di *Standardize Apart* per rinominare 
 * le variabili a ogni istanziazione di una regola, prevenendo collisioni.
 */
class ResolutionEngine {
private:
    std::vector<Clause> database;     // Il "Knowledge Base": vettore contenente tutti i fatti e le regole inseriti
    int variable_suffix_counter;      // Contatore globale incrementale per rinominare in modo univoco le variabili

    // Funzione privata: clona una clausola rinominando tutte le sue variabili per isolarla (Standardize Apart)
    Clause standardize_apart(const Clause& clause);
    
    // Il motore ricorsivo: esegue la ricerca in profondità (DFS) per dimostrare una lista di obiettivi (goals)
    bool resolve_dfs(std::vector<Literal> goals, Substitution& uf);

public:
    // Costruttore: inizializza il motore logico
    ResolutionEngine();

    /**
     * @brief Carica una nuova regola o un fatto nel database di risoluzione.
     * @param clause L'oggetto Clause da inserire (fatto o regola).
     */
    void add_clause(Clause clause);

    /**
     * @brief Interroga il sistema per dimostrare un goal logico iniziale.
     * * Il motore cercherà nel database una clausola la cui testa unifica con la query.
     * Se la clausola è una regola, proverà ricorsivamente a risolvere tutti i subgoal
     * presenti nel corpo della regola (DFS). Gestisce il backtracking in caso di vicoli ciechi.
     * * @param query Il letterale da dimostrare (es. `nonno(X, "andrea")`).
     * @param uf Struttura `UnionFind` passata per riferimento che conterrà i binding finali in caso di successo.
     * @return true se il goal può essere dimostrato, false altrimenti.
     */
    bool query(const Literal& query, Substitution& uf);
};

// ============================================================================
// 2. FREE FUNCTIONS DECLARATIONS (Funzioni di supporto esterne)
// ============================================================================

// Funzione ricorsiva che attraversa un Termine (variabile, lista, atomo) e ne rinomina le variabili
Term rename_term_vars(const Term& t, int suffix);

// Funzione che attraversa un intero Letterale e applica la ridenominazione ai suoi argomenti/annotazioni
Literal rename_literal_vars(const Literal& lit, int suffix);

// ============================================================================
// 3. INLINE IMPLEMENTATIONS (Implementazione effettiva del codice)
// ============================================================================

// --- Clause Implementations ---

// Inizializza la clausola spostando i parametri (std::move) per ottimizzare le prestazioni della memoria
inline Clause::Clause(Literal h, std::vector<Literal> b) 
    : head(std::move(h)), body(std::move(b)) {}

// --- Free Functions Implementations ---

/**
 * @brief Rinomina ricorsivamente le variabili all'interno di un singolo termine.
 * @param t Il termine corrente da analizzare.
 * @param suffix Il numero identificativo da appendere alla variabile.
 */
inline Term rename_term_vars(const Term& t, int suffix) {
    // CASO 1: Il termine è una variabile (es: X)
    if (t.is_variable()) {
        // Genera un nuovo nome fondendo il vecchio nome con il suffisso (es: X diventa X_1)
        // Il secondo parametro 'true' indica al costruttore di Term che questo è un oggetto variabile
        return Term(t.get_name() + "_" + std::to_string(suffix), true);
    }
    
    // CASO 2: Il termine è una lista Prolog-style (es: [H|T] o [1, 2, 3])
    if (t.is_list()) {
        std::vector<Term> new_list;
        new_list.reserve(t.get_list().size()); // Alloca la memoria necessaria per efficienza
        
        // Esplora ricorsivamente ogni elemento all'interno della lista
        for (const auto& item : t.get_list()) {
            new_list.push_back(rename_term_vars(item, suffix));
        }
        return Term(new_list); // Ritorna la nuova lista con le variabili rinominate
    }
    
    // CASO 3: Il termine è composto/strutturato (es: data(Giorno, Mese, 2026))
    if (t.is_compound()) {
        const auto& lit = t.get_literal(); // Estrae il letterale interno al termine composto
        
        // Sviluppa e rinomina i suoi argomenti posizionali
        std::vector<Term> new_args;
        new_args.reserve(lit.args.size());
        for (const auto& arg : lit.args) {
            new_args.push_back(rename_term_vars(arg, suffix));
        }
        
        // Sviluppa e rinomina le sue annotazioni (meta-dati AgentSpeak tipo [source(self)])
        std::vector<Term> new_anns;
        new_anns.reserve(lit.annotations.size());
        for (const auto& ann : lit.annotations) {
            new_anns.push_back(rename_term_vars(ann, suffix));
        }
        
        // Ricostruisce il termine composto con le nuove sotto-strutture aggiornate
        return Term(Literal(lit.functor, new_args, new_anns));
    }
    
    // CASO 4: Il termine è una costante atomica (stringa, numero costante). 
    // Non contiene variabili, quindi lo restituisce inalterato.
    return t; 
}

/**
 * @brief Rinomina le variabili all'interno di un intero letterale (funtore + argomenti).
 */
inline Literal rename_literal_vars(const Literal& lit, int suffix) {
    // Processa ricorsivamente tutti gli argomenti del letterale
    std::vector<Term> new_args;
    new_args.reserve(lit.args.size());
    for (const auto& arg : lit.args) {
        new_args.push_back(rename_term_vars(arg, suffix));
    }
    
    // Processa ricorsivamente tutte le annotazioni del letterale
    std::vector<Term> new_anns;
    new_anns.reserve(lit.annotations.size());
    for (const auto& ann : lit.annotations) {
        new_anns.push_back(rename_term_vars(ann, suffix));
    }
    
    // Restituisce un nuovo letterale con lo stesso nome (functor) ma con variabili rinominate
    return Literal(lit.functor, new_args, new_anns);
}

// --- ResolutionEngine Implementations ---

// Il costruttore azzera il contatore dei suffissi
inline ResolutionEngine::ResolutionEngine() : variable_suffix_counter(0) {}

/**
 * @brief Implementa lo "Standardize Apart". Prende una regola statica dal database
 * e genera una copia "fresca" con variabili temporanee uniche al mondo.
 */
inline Clause ResolutionEngine::standardize_apart(const Clause& clause) {
    int suffix = ++variable_suffix_counter; // Incrementa il contatore per ottenere un ID unico
    
    // Rinomina la testa della regola
    Literal new_head = rename_literal_vars(clause.head, suffix);
    
    // Rinomina tutti i letterali presenti nel corpo della regola
    std::vector<Literal> new_body;
    new_body.reserve(clause.body.size());
    for (const auto& body_lit : clause.body) {
        new_body.push_back(rename_literal_vars(body_lit, suffix));
    }
    
    // Restituisce la clausola istanziata e isolata
    return Clause(new_head, new_body);
}

/**
 * @brief Cuore algoritmico: Risoluzione tramite Ricerca in Profondità (DFS) con Backtracking.
 * @param goals Lista di obiettivi logici che devono essere contemporaneamente dimostrati veri.
 * @param uf Struttura dati (Sostituzione/UnionFind) che mappa i valori correnti delle variabili.
 */
inline bool ResolutionEngine::resolve_dfs(std::vector<Literal> goals, Substitution& uf) {
    // CASO BASE (SUCCESSO): Se la lista dei goal è vuota, significa che siamo riusciti a
    // dimostrare tutto l'albero sintattico. Abbiamo trovato una soluzione!
    if (goals.empty()) {
        return true; 
    }

    // Estrae il primo obiettivo in cima alla coda da elaborare in questo step
    Literal current_goal = goals.front();
    // Copia i restanti obiettivi da rimandare ai passaggi successivi
    std::vector<Literal> remaining_goals(goals.begin() + 1, goals.end());

    // SCANSIONE DEL DATABASE: Prova a far combaciare l'obiettivo corrente con ogni clausola inserita
    for (const auto& clause : database) {
        
        // PREDISPONE IL BACKTRACKING: Salva lo stato attuale dei vincoli delle variabili (un checkpoint).
        // Se questa strada fallirà, potremo annullare le modifiche e resettare le variabili a questo istante.
        size_t checkpoint = uf.save_point();
        
        // Applica lo 'standardize_apart' per evitare che le variabili di questa regola 
        // interferiscano con quelle già registrate nell'ambiente globale 'uf'
        Clause fresh_clause = standardize_apart(clause);

        // TENTATIVO DI UNIFICAZIONE: Controlla se l'obiettivo corrente può combaciare con la Testa della clausola.
        // Se unificano, la funzione 'unify_with' aggiorna automaticamente l'ambiente delle variabili 'uf'
        // (Es: unificando il goal `fratello(X)` con la testa `fratello(mario)`, X viene legato a "mario")
        if (current_goal.unify_with(fresh_clause.head, uf)) {
            
            // Se la clausola è una regola, per considerare vera la testa dobbiamo prima dimostrare il suo CORPO.
            // Creiamo una nuova coda di sotto-obiettivi prendendo le condizioni della regola...
            std::vector<Literal> next_goals = fresh_clause.body;
            // ...e appendendo in coda i vecchi obiettivi rimanenti che dovevamo ancora completare
            next_goals.insert(next_goals.end(), remaining_goals.begin(), remaining_goals.end());

            // AVANZAMENTO RICORSIVO (Depth-First): Chiama se stesso per tentare di risolvere la nuova lista espansa di goal.
            if (resolve_dfs(next_goals, uf)) {
                return true; // Se la ricorsione profonda ha successo, propaga il 'true' verso l'alto ed esce!
            }
        }
        
        // LINEA DI BACKTRACKING: Se l'unificazione è fallita, o se la ricorsione profonda successiva ha dato esito negativo,
        // significa che questa specifica clausola del database ha portato a un vicolo cieco.
        // Cancelliamo istantaneamente TUTTI i legami sulle variabili creati in questo ciclo, ripristinando il checkpoint.
        uf.rollback(checkpoint);
        
        // Il ciclo for prosegue e tenta con la prossima clausola presente nel database.
    }
    
    // Se abbiamo scansionato l'intero database e nessuna clausola è stata in grado di dimostrare
    // il goal corrente, allora l'obiettivo è indimostrabile (Falso per "Assunzione di Mondo Chiuso").
    return false;
}

/**
 * @brief Inserisce stabilmente un fatto o una regola nel database dell'agente.
 */
inline void ResolutionEngine::add_clause(Clause clause) {
    database.push_back(std::move(clause));
}

/**
 * @brief Interfaccia pubblica per avviare un'interrogazione logica (Query).
 */
inline bool ResolutionEngine::query(const Literal& query_lit, Substitution& uf) {
    // Prende la domanda singola passata dall'utente (es: ?incendiato(X)) e la inserisce
    // all'interno di un vettore trasformandola nel primo obiettivo da risolvere.
    std::vector<Literal> goals = { query_lit };
    
    // Avvia la macchina ricorsiva DFS. Se restituisce vero, l'ambiente 'uf' conterrà
    // al suo interno i valori scoperti (es: X = cucina).
    return resolve_dfs(goals, uf);
}

} // namespace bdi

#endif // BDI_RESOLUTION_HPP