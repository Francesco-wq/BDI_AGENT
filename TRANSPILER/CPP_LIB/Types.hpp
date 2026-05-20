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
#include <memory>

namespace bdi {

struct Literal; // Diciamo al compilatore: "Fidati, la struttura Literal esiste più giù"

/**
 * @struct Term
 * @brief Il mattoncino base del ragionamento (Un Termine).
 * 
 * Un Termine può essere di vari tipi:
 * - STRINGA
 * - NUMERO
 * - VARIABILE
 * - LISTA
 * - COMPOSTO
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

    // Costruttore speciale, spiegato più giù
    Term(const Literal& lit); 

    // Domande veloci per capire di che tipo di mattoncino si tratta
    bool is_variable()   const { return type == VARIABLE; }
    bool is_list()       const { return type == LIST; }
    bool is_number()     const { return type == NUMBER; }
    bool is_compound()   const { return type == COMPOUND; }
    
    // Funzioni per estrarre il contenuto (solo se si è sicuri del tipo!)
    std::string               get_name()               const { return std::get<std::string>(term_value); }
    const std::vector<Term>&  get_list()               const { return std::get<std::vector<Term>>(term_value); }
    const Literal&            get_literal()            const { return *std::get<std::shared_ptr<Literal>>(term_value); }
    
    double as_double()       const { return type == NUMBER ? std::get<double>(term_value) : 0.0; }
    std::string as_string()  const { return (type == STRING || type == VARIABLE) ? std::get<std::string>(term_value) : ""; }

    // Converte il mattoncino in un testo leggibile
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
    // Se non è una variabile (es. è già 5), restituiscilo subito.
    if (!t.is_variable()) return t; 
    
    // Cerca la variabile nel dizionario 
    // Controlla se la variabile è presente o meno 
    // all'interno del dizionario, nel caso in cui non dovesse 
    // essere presente significa che deve ancora essere inserita 
    // e quidni si ritorna il valore di default, ovvero la variabile stessa. 
    auto it = subst.find(t.get_name());
    if (it == subst.end()) return t; 
    
    // Se c'è, scava più a fondo chiamando se stessa (ricorsione)
    Term root = find_root(it->second, subst);
    
    // Aggiorna il dizionario per accorciare il filo rosso la prossima volta
    if (root != it->second) subst[t.get_name()] = root;
    return root;
}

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
     */
    bool unify_with(const Literal& other, Substitution& subst) const {

        // Verifico che il nome del funtore sia lo stesso di quello 
        // passato, per poi guardare se il numero di argomenti è lo stesso. 
        // In caso contrario, l'incastro non può avvenire e torno false
        if (functor != other.functor || args.size() != other.args.size()) return false;
        
        // Creo un dizionario temporaneo. 
        // Se l'incastro fallisce a metà strada, 
        // non sporchiamo il dizionario originale.
        Substitution temp_subst = subst;
        
        // Eseguo il ciclo sugli argomenti per provare ad incastrare uno ad uno.
        for (size_t i = 0; i < args.size(); ++i) {
            if (!unify(args[i], other.args[i], temp_subst)) return false;
        }
        
        // Eseguo il ciclo sulle annotazioni per provare 
        // ad incastrare le annotazioni. 
        // In questo caso le annotazioni vengono provate a far 
        // coincidere con le annotazioni di other. 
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

    // Converte il literal in questione in testo 
    // per farlo chiama in modo iterativo sia i
    // vari elementi presenti in args che quelli 
    // presenti in annotations
    std::string to_string() const {
        std::string s = functor;
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) 
                s += args[i].to_string() + (i == args.size() - 1 ? "" : ",");
            s += ")";
        }
        if (!annotations.empty()) {
            s += "[";
            for (size_t i = 0; i < annotations.size(); ++i) 
                s += annotations[i].to_string() + (i == annotations.size() - 1 ? "" : ",");
            s += "]";
        }
        return s;
    }

    // Override del metodo di uguaglianza per i 
    // vari Literal, se il funtore, gli argomenti e le annotazioni
    // del Literal sono uguali, allora i due literal sono uguali.
    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }
};

// Costruttore che crea un mattoncino contenente una frase intera
inline Term::Term(const Literal& lit) : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

// Trasforma i vari tipi di mattoncino in testo leggibile
inline std::string Term::to_string() const {

    // Se il tipo è Stringa o Variabile,  
    // restituisce direttamente il valore contenuto nel termine
    if (type == STRING || type == VARIABLE) return std::get<std::string>(term_value);
    
    // Se il tipo è un Numero, lo converte in Stringa
    if (type == NUMBER) {
        std::string s = std::to_string(std::get<double>(term_value));
        s.erase(s.find_last_not_of('0') + 1, std::string::npos);
        if (!s.empty() && s.back() == '.') s.pop_back();
        return s;
    }

    // Se il tipo è una lista chiam il to_string() 
    // su tutti gli elementi che la compongono e li unisce
    // Le liste e le struct sono trattate in modo uguale dal sistema
    if (type == LIST) {
        std::string s = "[";
        const auto& l = get_list();
        for (size_t i = 0; i < l.size(); ++i) {
            s += l[i].to_string() + (i == l.size() - 1 ? "" : ",");
        }
        return s + "]";
    }
    if (type == COMPOUND) return get_literal().to_string();
    return "";
}

// Override del metodo di uguaglianza per i 
// vari Term, se il tipo e il valore del termine sono uguali, 
// allora i due termini sono uguali, altrimenti non lo sono.
inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    if (type == COMPOUND) return get_literal() == other.get_literal();
    return term_value == other.term_value;
}

/**
 * @brief La vera e propria magia dell'Incastro (Unificazione tra due mattoncini).
 * @param t1: il primo termine
 * @param t2: il secondo termine
 * @param subst: il dizionario che contiene i legami tra le variabili 
 * 
 * Guarda i due mattoncini e decide se possono combaciare. Se uno dei due è 
 * una variabile vuota, la riempie con l'altro mattoncino.
 */
inline bool unify(Term t1, Term t2, Substitution& subst) {
    // Prima cosa: cerchiamo i veri valori (seguiamo il filo rosso)
    t1 = find_root(t1, subst);
    t2 = find_root(t2, subst);
    
    // Se i due termini sono identici tra di loro, si ritorna true 
    // e si finisce così l'unificazione. 
    // Se il primo termine è una variabile vuota, 
    // si trasforma nel secondo e lo salviamo nel dizionario.
    // Se il secondo termine è una variabile vuota, 
    // si trasforma nel primo e lo salviamo nel dizionario.
    // Se hanno tipi diversi e non sono variabili, l'incastro fallisce.
    if (t1 == t2) return true;
    if (t1.is_variable()) { subst[t1.get_name()] = t2; return true; }
    if (t2.is_variable()) { subst[t2.get_name()] = t1; return true; }
    if (t1.type != t2.type) return false;
    
    // Se sono entrambe liste, incastriamo gli elementi uno ad uno. 
    // Se le liste non hanno la stessa dimensione l'unificazione fallisce.
    // Se almento uno degli elementi delle liste non è unificabile  
    // allora l'unificazione fallisce.
    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i) if (!unify(l1[i], l2[i], subst)) return false;
        
        return true;
    }
    
    // Se sono entrambe frasi composte (Literal), chiediamo alla frase di provare a incastrarsi.
    if (t1.type == Term::COMPOUND) return t1.get_literal().unify_with(t2.get_literal(), subst);
    // Controllo finale di sicurezza
    return t1.term_value == t2.term_value;
}

} // namespace bdi

#endif