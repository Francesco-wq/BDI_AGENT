/**
 * @file Plan.hpp
 * @brief Definizione della classe base per i piani BDI.
 */

#ifndef BDI_PLAN_HPP
#define BDI_PLAN_HPP

#include <memory>
#include "AgentContext.hpp"
#include "BeliefBase.hpp"

namespace bdi {

/**
 * @class Plan
 * @brief Classe base astratta per un piano AgentSpeak.
 * 
 * Un piano rappresenta il "saper fare" (know-how) dell'agente. Ogni piano
 * specifica a quale evento (trigger) è in grado di rispondere, quali condizioni
 * aggiuntive devono essere vere (context) affinché sia applicabile, e le azioni
 * da intraprendere (body).
 * Ogni piano generato dal transpiler eredita da questa classe e implementa
 * la logica specifica di matching, verifica del contesto ed esecuzione dei passi
 * tramite costrutti C++ auto-generati.
 */
class Plan {
public:
    virtual ~Plan() = default;

    /**
     * @brief Verifica se il piano è attivabile da un dato evento.
     * @param event L'evento occorso.
     * @param subst Mappa delle variabili da popolare in caso di match.
     * @return true Se il trigger del piano unifica con l'evento.
     */
    virtual bool match(const Event& event, Substitution& subst) = 0;

    /**
     * @brief Verifica se le pre-condizioni (context) del piano sono soddisfatte.
     * @param subst Sostituzioni correnti (possono essere aggiornate dal contesto).
     * @param bb La base di conoscenza dell'agente.
     * @return true Se il contesto è logicamente vero.
     */
    virtual bool check_context(Substitution& subst, const BeliefBase& bb) = 0;

    /**
     * @brief Esegue un singolo passo del piano.
     * @param subst Variabili correnti dell'intenzione.
     * @param ctx Contesto dell'agente per interagire con il mondo.
     * @return ExecutionStatus Lo stato dopo l'esecuzione del passo (RUNNING, SUCCESS, FAILED).
     */
    virtual ExecutionStatus execute_step(Substitution& subst, AgentContext& ctx) = 0;

    /** @brief Crea una copia profonda del piano. */
    virtual std::unique_ptr<Plan> clone() const = 0;
};

} // namespace bdi

#endif
