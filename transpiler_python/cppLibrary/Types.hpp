/**
 * @file Types.hpp
 * @brief Definizioni dei tipi base per la logica dell'agente (Il suo Vocabolario).
 * 
 * Questo file definisce i "mattoncini" fondamentali con cui l'agente 
 * costruisce i suoi pensieri: i Termini (parole, numeri, variabili) 
 * e i Letterali (intere frasi logiche). Contiene anche le regole per 
 * farli "incastrare" tra loro (Unificazione).
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <iostream>
#include <memory>

namespace bdi {

struct Literal; // Diciamo al compilatore: "Fidati, la struttura Literal esiste più giù"

/**
 * @struct Term
 * @brief Il mattoncino base del ragionamento (Un Termine).
 * 
 * Un Termine può essere di vari tipi:
 * - STRINGA (una parola, es: "mela")
 * - NUMERO (es: 42)
 * - VARIABILE (una scatola vuota con un'etichetta, es: "X", pronta a contenere qualcosa)
 * - LISTA (un trenino di altri mattoncini)
 * - COMPOSTO (una frase intera, chiamata Literal)
 */
struct Term {
    // I possibili tipi che questo mattoncino può assumere
    enum Type { STRING, NUMBER, VARIABLE, LIST, COMPOUND } type;
    
    // Il vero e proprio contenuto del mattoncino. 
    // Usiamo std::variant che è come una scatola magica che può contenere UNA SOLA 
    // di queste cose alla volta (o una stringa, o un numero, o una lista, o un letterale).
    std::variant<std::string, double, std::vector<Term>, std::shared_ptr<Literal>> term_value;

    // Costruttori: Modi diversi per creare un mattoncino
    Term() : type(STRING), term_value("") {}
    Term(std::string s, bool is_var = false) : type(is_var ? VARIABLE : STRING), term_value(std::move(s)) {}
    Term(double n) : type(NUMBER), term_value(n) {}
    Term(const char* s) : type(STRING), term_value(std::string(s)) {}
    Term(std::vector<Term> l) : type(LIST), term_value(std::move(l)) {}
    Term(const Literal& lit); // Costruttore speciale, spiegato più giù

    // Domande veloci per capire di che tipo di mattoncino si tratta
    bool is_variable() const { return type == VARIABLE; }
    bool is_list() const { return type == LIST; }
    bool is_number() const { return type == NUMBER; }
    bool is_compound() const { return type == COMPOUND; }
    
    // Funzioni per estrarre il contenuto (solo se si è sicuri del tipo!)
    std::string get_name() const { return std::get<std::string>(term_value); }
    const std::vector<Term>& get_list() const { return std::get<std::vector<Term>>(term_value); }
    const Literal& get_literal() const { return *std::get<std::shared_ptr<Literal>>(term_value); }
    
    double as_double() const { return type == NUMBER ? std::get<double>(term_value) : 0.0; }
    std::string as_string() const { return (type == STRING || type == VARIABLE) ? std::get<std::string>(term_value) : ""; }

    // Converte il mattoncino in un testo leggibile per gli umani (es. per stamparlo su schermo)
    std::string to_string() const; 

    // Regole per capire se due mattoncini sono perfettamente identici
    bool operator==(const Term& other) const; 
    bool operator!=(const Term& other) const { return !(*this == other); }
};

/** 
 * @brief Substitution: Il Dizionario delle Variabili.
 * È una mappa che ricorda cosa abbiamo messo dentro le scatole vuote.
 * Ad esempio, se capiamo che X è uguale a "mela", lo scriviamo qui: ["X" -> Term("mela")].
 */
using Substitution = std::map<std::string, Term>;

/**
 * @brief Segue il "filo rosso" delle variabili per scoprire il valore vero.
 * 
 * Esempio: se nel dizionario c'è scritto che X è uguale a Y, e Y è uguale a 5,
 * questa funzione parte da X e continua a cercare finché non trova il vero valore finale (5).
 */
inline Term find_root(const Term& t, Substitution& subst) {
    if (!t.is_variable()) return t; // Se non è una variabile (es. è già 5), restituiscilo subito.
    
    // Cerca la variabile nel dizionario
    auto it = subst.find(t.get_name());
    if (it == subst.end()) return t; // Se non c'è, restituisci la scatola vuota
    
    // Se c'è, scava più a fondo chiamando se stessa (ricorsione)
    Term root = find_root(it->second, subst);
    
    // Ottimizzazione: aggiorna il dizionario per accorciare il filo rosso la prossima volta
    if (root != it->second) subst[t.get_name()] = root;
    return root;
}

/**
 * @brief Promessa che più giù ci sarà la funzione magica per incastrare due cose.
 */
inline bool unify(Term t1, Term t2, Substitution& subst);

/**
 * @struct Literal
 * @brief Rappresenta un'intera frase logica (es: macchina(x, guasta)[oggi]).
 * 
 * È composta da:
 * - functor: il nome o "verbo" (es. "macchina")
 * - args: gli argomenti tra parentesi (es. "x", "guasta")
 * - annotations: note aggiuntive opzionali (es. "oggi")
 */
struct Literal {
    std::string functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {}) 
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /**
     * @brief Prova a incastrare questa frase con un'altra frase.
     * È il cuore della logica!
     */
    bool unify_with(const Literal& other, Substitution& subst) const {
        // Se i nomi sono diversi o hanno un numero diverso di argomenti, l'incastro fallisce subito!
        if (functor != other.functor || args.size() != other.args.size()) return false;
        
        // Crea un dizionario di prova. Se l'incastro fallisce a metà strada, 
        // non sporchiamo il dizionario originale.
        Substitution temp_subst = subst;
        
        // Prova a incastrare gli argomenti uno ad uno
        for (size_t i = 0; i < args.size(); ++i) {
            if (!unify(args[i], other.args[i], temp_subst)) return false; // Se anche uno solo fallisce, tutto fallisce!
        }
        
        // (La logica delle annotazioni è un po' più complessa: basta che ci sia almeno 
        // un'annotazione che combacia da entrambe le parti)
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
        
        // Se tutto è andato bene, salva i nuovi legami delle variabili nel dizionario vero
        subst = std::move(temp_subst);
        return true;
    }

    // Converte la frase in testo (utile per i messaggi a schermo)
    std::string to_string() const {
        std::string s = functor;
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) {
                s += args[i].to_string() + (i == args.size() - 1 ? "" : ",");
            }
            s += ")";
        }
        return s;
    }

    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }
};

// Costruttore che crea un mattoncino contenente una frase intera
inline Term::Term(const Literal& lit) : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

// Trasforma i vari tipi di mattoncino in testo leggibile
inline std::string Term::to_string() const {
    if (type == STRING || type == VARIABLE) return std::get<std::string>(term_value);
    if (type == NUMBER) {
        std::string s = std::to_string(std::get<double>(term_value));
        s.erase(s.find_last_not_of('0') + 1, std::string::npos); // Toglie gli zeri inutili alla fine
        if (!s.empty() && s.back() == '.') s.pop_back();         // Toglie il punto decimale se è inutile
        return s;
    }
    if (type == LIST) {
        std::string s = "[";
        const auto& l = get_list();
        for (size_t i = 0; i < l.size(); ++i) {
            s += l[i].to_string() + (i == l.size() - 1 ? "" : ",");
        }
        return s + "]";
    }
    if (type == COMPOUND) return get_literal().to_string(); // Se è una frase, usa la to_string() della frase
    return "";
}

inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    if (type == COMPOUND) return get_literal() == other.get_literal();
    return term_value == other.term_value;
}

/**
 * @brief La vera e propria magia dell'Incastro (Unificazione tra due mattoncini).
 * 
 * Guarda i due mattoncini e decide se possono combaciare. Se uno dei due è 
 * una variabile vuota, la riempie con l'altro mattoncino.
 */
inline bool unify(Term t1, Term t2, Substitution& subst) {
    // Prima cosa: cerchiamo i veri valori (seguiamo il filo rosso)
    t1 = find_root(t1, subst);
    t2 = find_root(t2, subst);
    
    // Se sono già identici, abbiamo finito!
    if (t1 == t2) return true;
    
    // Se il primo è una variabile vuota, si trasforma nel secondo (e lo salviamo nel dizionario)
    if (t1.is_variable()) { subst[t1.get_name()] = t2; return true; }
    // Se il secondo è una variabile vuota, si trasforma nel primo
    if (t2.is_variable()) { subst[t2.get_name()] = t1; return true; }
    
    // Se hanno forme diverse e non sono variabili (es. un numero e una parola), l'incastro fallisce.
    if (t1.type != t2.type) return false;
    
    // Se sono entrambe liste, incastriamo gli elementi uno ad uno.
    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i) {
            if (!unify(l1[i], l2[i], subst)) return false;
        }
        return true;
    }
    
    // Se sono entrambe frasi composte (Literal), chiediamo alla frase di provare a incastrarsi.
    if (t1.type == Term::COMPOUND) return t1.get_literal().unify_with(t2.get_literal(), subst);
    // Controllo finale di sicurezza
    return t1.term_value == t2.term_value;
}

} // namespace bdi

#endif
