/**
 * @file Types.hpp
 * @brief Definizioni dei tipi base per la logica BDI.
 * 
 * Questo file definisce le strutture dati fondamentali come Termini, Letterali
 * e il motore di unificazione necessario per il ragionamento simbolico.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <iostream>

namespace bdi {

/**
 * @struct Term
 * @brief Rappresenta un termine logico nel sistema BDI.
 * 
 * Un termine può essere una stringa costante, un numero, una variabile 
 * (usata per l'unificazione) o una lista ricorsiva di altri termini.
 */
struct Term {
    /** @enum Type Specifica il tipo di dato contenuto nel termine. */
    enum Type { STRING, NUMBER, VARIABLE, LIST } type;
    
    /** @var value Contenitore variant per i diversi tipi di dato supportati. */
    std::variant<std::string, double, std::vector<Term>> value;

    /** @brief Costruttore di default (crea una stringa vuota). */
    Term() : type(STRING), value("") {}
    
    /** 
     * @brief Costruttore per stringhe o variabili.
     * @param s Il valore testuale o il nome della variabile.
     * @param is_var Se true, il termine viene trattato come variabile logica.
     */
    Term(std::string s, bool is_var = false) : type(is_var ? VARIABLE : STRING), value(std::move(s)) {}
    
    /** @brief Costruttore per valori numerici. */
    Term(double n) : type(NUMBER), value(n) {}
    
    /** @brief Costruttore per costanti stringa letterali. */
    Term(const char* s) : type(STRING), value(std::string(s)) {}
    
    /** @brief Costruttore per liste di termini. */
    Term(std::vector<Term> l) : type(LIST), value(std::move(l)) {}

    /** @brief Verifica se il termine è una variabile. */
    bool is_variable() const { return type == VARIABLE; }
    /** @brief Verifica se il termine è una lista. */
    bool is_list() const { return type == LIST; }
    /** @brief Verifica se il termine è un numero. */
    bool is_number() const { return type == NUMBER; }
    
    /** @brief Restituisce il nome della variabile (valido solo se type == VARIABLE). */
    std::string get_name() const { return std::get<std::string>(value); }
    /** @brief Restituisce la lista di termini (valido solo se type == LIST). */
    const std::vector<Term>& get_list() const { return std::get<std::vector<Term>>(value); }
    
    /** @brief Converte in double (restituisce 0.0 se non è un numero). */
    double as_double() const { 
        return type == NUMBER ? std::get<double>(value) : 0.0; 
    }
    /** @brief Converte in stringa (restituisce "" se non è una stringa). */
    std::string as_string() const { 
        return type == STRING ? std::get<std::string>(value) : ""; 
    }

    /** @brief Operatore di uguaglianza strutturale. */
    bool operator==(const Term& other) const {
        return type == other.type && value == other.value;
    }
    
    /** @brief Operatore di disuguaglianza strutturale. */
    bool operator!=(const Term& other) const { return !(*this == other); }
};

/** @brief Tipo alias per rappresentare una mappa di sostituzione (Variable Name -> Value). */
using Substitution = std::map<std::string, Term>;

/**
 * @brief Trova il rappresentante finale (root) di un termine seguendo la catena di variabili.
 * 
 * Implementa la tecnica di "Path Compression": se una variabile punta a un'altra 
 * variabile, aggiorna il legame affinché punti direttamente al valore finale, 
 * velocizzando le ricerche future.
 * 
 * @param t Il termine da risolvere.
 * @param subst La mappa delle sostituzioni correnti.
 * @return Term Il termine risolto (una costante, una lista o una variabile libera).
 */
inline Term find_root(const Term& t, Substitution& subst) {
    if (!t.is_variable()) return t;
    
    auto it = subst.find(t.get_name());
    if (it == subst.end()) return t; // Variabile libera: è la radice di se stessa
    
    // Ricorsione per trovare la radice
    Term root = find_root(it->second, subst);
    
    // Path Compression: aggiorniamo la mappa per puntare direttamente alla radice
    if (root != it->second) {
        subst[t.get_name()] = root;
    }
    return root;
}

/**
 * @brief Algoritmo di unificazione ottimizzato con Union-Find.
 * 
 * Tenta di rendere uguali due termini aggiornando la mappa delle sostituzioni.
 * Utilizza find_root per operare sempre sui rappresentanti finali delle variabili.
 * 
 * @param t1 Primo termine.
 * @param t2 Secondo termine.
 * @param subst Mappa delle sostituzioni.
 * @return true Se l'unificazione ha successo.
 */
inline bool unify(Term t1, Term t2, Substitution& subst) {
    // 1. Risolviamo entrambi i termini ai loro rappresentanti finali
    t1 = find_root(t1, subst);
    t2 = find_root(t2, subst);
    
    // 2. Se sono già lo stesso termine, l'unificazione è fatta
    if (t1 == t2) return true;
    
    // 3. Se t1 è una variabile (libera, perché find_root non ha trovato valori)
    if (t1.is_variable()) {
        subst[t1.get_name()] = t2;
        return true;
    }
    
    // 4. Se t2 è una variabile
    if (t2.is_variable()) {
        subst[t2.get_name()] = t1;
        return true;
    }
    
    // 5. Se i tipi non corrispondono, fallisce
    if (t1.type != t2.type) return false;
    
    // 6. Gestione ricorsiva delle liste
    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i) {
            if (!unify(l1[i], l2[i], subst)) return false;
        }
        return true;
    }
    
    // 7. Confronto tra costanti
    return t1.value == t2.value;
}


/**
 * @struct Literal
 * @brief Rappresenta un letterale logico: funtore(argomenti)[annotazioni].
 */
struct Literal {
    std::string functor;             /**< Nome della relazione (es: "nemico"). */
    std::vector<Term> args;          /**< Lista degli argomenti (es: X, "lontano"). */
    std::vector<Term> annotations;   /**< Metadati opzionali (es: source(self)). */

    /** @brief Costruttore completo. */
    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {}) 
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /**
     * @brief Tenta di unificare questo letterale con un altro.
     * 
     * @param other Il letterale con cui confrontarsi.
     * @param subst La mappa delle sostituzioni da aggiornare.
     * @return true Se i letterali unificano (funtore, argomenti e annotazioni compatibili).
     */
    bool unify_with(const Literal& other, Substitution& subst) const {
        if (functor != other.functor || args.size() != other.args.size()) return false;
        
        Substitution temp_subst = subst;
        for (size_t i = 0; i < args.size(); ++i) {
            if (!unify(args[i], other.args[i], temp_subst)) return false;
        }
        
        // Verifica delle annotazioni come sottoinsieme
        for (const auto& our_annot : annotations) {
            bool found = false;
            for (const auto& their_annot : other.annotations) {
                Substitution annot_subst = temp_subst;
                if (unify(our_annot, their_annot, annot_subst)) {
                    temp_subst = std::move(annot_subst);
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        
        subst = std::move(temp_subst);
        return true;
    }

    /** @brief Operatore di uguaglianza esatta (non usa unificazione). */
    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }
};

} // namespace bdi

#endif
