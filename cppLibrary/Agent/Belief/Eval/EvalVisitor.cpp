#include "EvalVisitor.h"
#include "../Nodes/SpecialOp.h"
#include <any>
#include <variant>
#include <cctype>

// Costruttore: inizializza il visitatore con le credenze dell'agente e usa la memoria interna.
EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief) 
    : agentBelief(agentBelief), memory(internalMemory), on_success(nullptr) {}

// Costruttore: inizializza con una memoria esterna (utile per passare bound tra contesti).
EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &externalMemory) 
    : agentBelief(agentBelief), memory(externalMemory), on_success(nullptr) {}

// Gestione dei Nodi Costanti (Stringhe/Variabili)
std::any EvalVisitor::operator()(CostantNode<std::string> &node) { 
    // Se il valore è già presente in memoria, lo restituiamo (variabile già legata)
    if(this->memory.count(node.GetValue())) {
        return this->memory[node.GetValue()];
    }
    // Convenzione Prolog: nomi che iniziano con Maiuscola o '_' sono variabili
    if (!node.GetValue().empty() && (isupper(node.GetValue()[0]) || node.GetValue()[0] == '_')) {
        return MemItem(node.GetValue(), node.GetValue() == "_" ? ANONYMOUS : VARIABLE);
    }
    // Altrimenti è un atomo o una stringa semplice
    return node.GetValue(); 
}

// Gestione dei Belief: delega la valutazione alla classe Belief stessa
std::any EvalVisitor::operator()(Belief &node) {
    return node.Evaluate(this->agentBelief, this->memory, this->on_success);
}

// Operatore NOT (Negation as Failure)
std::any EvalVisitor::operator()(NOT &node) {
    bool found = false;
    // Creiamo un sub-visitatore per testare il goal interno
    EvalVisitor subEval(this->agentBelief, this->memory);
    // Se il goal interno ha successo, settiamo found a true
    subEval.SetCallback([&](const auto& m) {
        found = true;
    });
    std::visit(subEval, *node.operand);
    
    // NOT ha successo solo se il goal interno NON ha mai chiamato il callback di successo
    if (!found) {
        if (this->on_success) this->on_success(this->memory);
        return true;
    }
    return false;
}

// Operatore EXIST: semplicemente valuta l'operando contenuto
std::any EvalVisitor::operator()(EXIST &node) {
    if (node.operand) return std::visit(*this, *node.operand);
    return {};
}

// Operatore AND (Congiunzione con Backtracking)
std::any EvalVisitor::operator()(AND &node) {
    bool overall_success = false;
    auto original_callback = this->on_success;
    
    // Valutiamo il lato sinistro
    EvalVisitor leftEval(this->agentBelief, this->memory);
    leftEval.SetCallback([&](const std::map<std::string, MemItem>& m1) {
        // Per ogni soluzione trovata a sinistra (backtracking), proviamo a valutare il lato destro
        // Creiamo una nuova memoria che include i legami (bindings) di m1
        std::map<std::string, MemItem> nextMemory = m1;
        EvalVisitor rightEval(this->agentBelief, nextMemory);
        rightEval.SetCallback(original_callback);
        if (std::any_cast<bool>(std::visit(rightEval, *node.right))) {
            overall_success = true;
        }
    });
    
    std::visit(leftEval, *node.left);
    return overall_success;
}

// Operatore OR (Disgiunzione)
std::any EvalVisitor::operator()(OR &node) {
    bool s1 = std::any_cast<bool>(std::visit(*this, *node.left));
    bool s2 = std::any_cast<bool>(std::visit(*this, *node.right));
    return s1 || s2;
}

// Operatori Aritmetici (SUM, SUB, MUL, DIV)
// Estraggono i valori, gestendo sia costanti che MemItem (variabili legate)
std::any EvalVisitor::operator()(SUM &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv + rv;
}

std::any EvalVisitor::operator()(SUB &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv - rv;
}

std::any EvalVisitor::operator()(MUL &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv * rv;
}

std::any EvalVisitor::operator()(DIV &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 1);
    return lv / rv;
}

// Funzione helper per confrontare due oggetti di tipo std::any
static bool CompareAny(std::any a, std::any b) {
    if (a.type() == typeid(int) && b.type() == typeid(int)) return std::any_cast<int>(a) == std::any_cast<int>(b);
    if (a.type() == typeid(double) && b.type() == typeid(double)) return std::any_cast<double>(a) == std::any_cast<double>(b);
    if (a.type() == typeid(std::string) && b.type() == typeid(std::string)) return std::any_cast<std::string>(a) == std::any_cast<std::string>(b);
    if (a.type() == typeid(MemItem) && b.type() == typeid(MemItem)) {
        auto ma = std::any_cast<MemItem>(a);
        auto mb = std::any_cast<MemItem>(b);
        std::map<std::string, MemItem> dummy;
        return ma.Match(mb, dummy); // Strutturale (senza binding persistenti)
    }
    return false;
}

// Operatori di Confronto (EQ, NEQ, GT, LT, GE, LE)
std::any EvalVisitor::operator()(EQ &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    bool result = CompareAny(l, r);
    if (result && this->on_success) this->on_success(this->memory);
    return result;
}

std::any EvalVisitor::operator()(NEQ &node) {
    if (!node.left || !node.right) return true;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    
    bool are_unifiable = false;
    if (l.type() == typeid(MemItem) && r.type() == typeid(MemItem)) {
        std::map<std::string, MemItem> tempMemory = this->memory;
        // Verifica se i due termini sono unificabili
        are_unifiable = std::any_cast<MemItem>(l).Match(std::any_cast<MemItem>(r), tempMemory);
    } else {
        are_unifiable = CompareAny(l, r);
    }

    // NEQ ( \= ) ha successo se NON sono unificabili
    if (!are_unifiable) {
        if (this->on_success) this->on_success(this->memory);
        return true;
    }
    return false;
}

std::any EvalVisitor::operator()(GT &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv > rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(LT &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv < rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(GE &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv >= rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(LE &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv <= rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

// Operatore di Unificazione ( = )
std::any EvalVisitor::operator()(UNIFY &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(MemItem) && r.type() == typeid(MemItem)) {
        // Esegue il match che può aggiornare this->memory con nuovi binding
        if (std::any_cast<MemItem>(l).Match(std::any_cast<MemItem>(r), this->memory)) {
            if (this->on_success) this->on_success(this->memory);
            return true;
        }
    }
    return false;
}

// Operatore FINDALL (Raccoglie tutte le soluzioni di un goal in una lista)
std::any EvalVisitor::operator()(FINDALL &node) {
    std::vector<MemItem> results;
    
    // 1. Creiamo un visitatore per eseguire il goal
    EvalVisitor goalEval(this->agentBelief, this->memory);
    // 2. Il callback del goalEval raccoglierà ogni soluzione trovata
    goalEval.SetCallback([&](const std::map<std::string, MemItem>& m) {
        // Valutiamo il template 'term' con la memoria della soluzione corrente
        EvalVisitor termEval(this->agentBelief, const_cast<std::map<std::string, MemItem>&>(m));
        auto val = std::visit(termEval, *node.term);
        // Convertiamo il risultato in MemItem e lo aggiungiamo alla lista
        if (val.type() == typeid(MemItem)) {
            results.push_back(std::any_cast<MemItem>(val));
        } else if (val.type() == typeid(std::string)) {
            results.push_back(MemItem(std::any_cast<std::string>(val), LITERAL));
        } else if (val.type() == typeid(int)) {
            results.push_back(MemItem(std::to_string(std::any_cast<int>(val)), INT));
        } else if (val.type() == typeid(double)) {
            results.push_back(MemItem(std::to_string(std::any_cast<double>(val)), FLOAT));
        }
    });
    
    // Eseguiamo effettivamente il goal
    std::visit(goalEval, *node.goal);
    
    // 3. Creiamo la lista finale dei risultati
    MemItem resultList(results, VECTOR);
    
    // 4. Proviamo a unificare la lista ottenuta con il terzo argomento di findall (result)
    EvalVisitor unifyEval(this->agentBelief, this->memory);
    auto resNode = std::visit(unifyEval, *node.result);
    if (resNode.type() == typeid(MemItem)) {
        if (resultList.Match(std::any_cast<MemItem>(resNode), this->memory)) {
            if (this->on_success) this->on_success(this->memory);
            return true;
        }
    }
    
    return false;
}
