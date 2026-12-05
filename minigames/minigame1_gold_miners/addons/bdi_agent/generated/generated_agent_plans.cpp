#include <iostream>
#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Robot Cleaner pronto per le pulizie"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_1 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        {
        bdi::Literal query_lit("batteria", {
            bdi::Term("B", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
            bool ok = false; ok = left.as_double() > right.as_double();
            if (ok) { subst = current_subst; return true; }
        }
}
        }
}
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria sufficiente ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Inizio ispezione..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "pulisci_se_sporco", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_2 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        {
        bdi::Literal query_lit("batteria", {
            bdi::Term("B", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
            bool ok = false; ok = left.as_double() <= right.as_double();
            if (ok) { subst = current_subst; return true; }
        }
}
        }
}
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria bassa ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Vado a ricaricare."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_2>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_3 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("sporco", {
            bdi::Term("S", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Trovato sporco in: "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("pulisci", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 5;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("-" == "+") ctx.add_belief("sporco", args);
                else ctx.remove_belief("sporco", args);
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Stanza "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                args.push_back(bdi::Term(" pulita!"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_3>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_4 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("sporco", {
            bdi::Term("__anon_1", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
            return false;
        }()) {
            // Negazione fallita (l'espressione interna ha trovato soluzione)
        } else {
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Tutte le stanze sono pulite per Cleaner Robot. Riposo."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("soggiorno"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("cucina"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_4>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_5 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("posizione", {
            bdi::Term("caricabatterie"),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("In carica..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("ricarica", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("__anon_2", true), subst));
                if ("-" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if ("+" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Ricarica completata."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_5>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_cleaner_robot_6 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("posizione", {
            bdi::Term("caricabatterie"),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
            return false;
        }()) {
            // Negazione fallita (l'espressione interna ha trovato soluzione)
        } else {
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 1;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("__anon_3", true), subst));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_6>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Avvio dell'agente Smart Robot."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "clean_rooms", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_smart_robot_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_1 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("clean_rooms", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        {
        {
        bdi::Literal query_lit("dirt_detected", {
            bdi::Term("R", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        bdi::Literal query_lit("battery_level", {
            bdi::Term("B", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term(20.0), current_subst);
            bool ok = false; ok = left.as_double() > right.as_double();
            if (ok) { subst = current_subst; return true; }
        }
}
        }
}
        }
}
}
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Smart Robot: vado a pulire la stanza: "));
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("pulisci", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 3;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if ("-" == "+") ctx.add_belief("dirt_detected", args);
                else ctx.remove_belief("dirt_detected", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "clean_rooms", args));
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_smart_robot_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_2 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("clean_rooms", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        {
        bdi::Literal query_lit("battery_level", {
            bdi::Term("B", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term(20.0), current_subst);
            bool ok = false; ok = left.as_double() <= right.as_double();
            if (ok) { subst = current_subst; return true; }
        }
}
        }
}
}
        return false;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Attenzione! La batteria e' troppo bassa. Ritorno alla base di ricarica."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("ricarica", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 3;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("__anon_4", true), subst));
                if ("-" == "+") ctx.add_belief("battery_level", args);
                else ctx.remove_belief("battery_level", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if ("+" == "+") ctx.add_belief("battery_level", args);
                else ctx.remove_belief("battery_level", args);
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "clean_rooms", args));
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_smart_robot_2>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_3 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("clean_rooms", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Nessuna azione richiesta per Smart Robot. Mi metto in standby."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_smart_robot_3>(*this);
    }
};

