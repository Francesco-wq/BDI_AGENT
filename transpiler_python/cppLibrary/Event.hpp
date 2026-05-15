/**
 * @file Event.hpp
 * @brief Definizione degli eventi nel sistema BDI.
 * 
 * Gli eventi rappresentano i cambiamenti nel mondo o negli obiettivi 
 * dell'agente che innescano l'attivazione dei piani.
 */

#ifndef BDI_EVENT_HPP
#define BDI_EVENT_HPP

#include "Types.hpp"

namespace bdi {

/**
 * @struct Event
 * @brief Rappresenta un evento BDI (es: aggiunta di una credenza o di un obiettivo).
 */
struct Event {
    /** 
     * @enum Type
     * @brief Specifica il tipo di evento AgentSpeak.
     */
    enum class Type {
        ADD_BELIEF,    /**< +belief: Aggiunta di una credenza. */
        DEL_BELIEF,    /**< -belief: Rimozione di una credenza. */
        ADD_GOAL,      /**< +!goal: Nuovo obiettivo di realizzazione. */
        DEL_GOAL,      /**< -!goal: Rimozione di un obiettivo. */
        ADD_TEST,      /**< +?goal: Nuovo obiettivo di test. */
        DEL_TEST       /**< -?goal: Rimozione di un obiettivo di test. */
    };

    /** @var trigger_type Stringa grezza del trigger (es: "+!", "+"). */
    std::string trigger_type; 
    /** @var literal Il contenuto logico dell'evento. */
    Literal literal;

    /** 
     * @brief Costruttore dell'evento.
     * @param t Stringa del trigger (es: "+!", "+").
     * @param f Funtore del letterale.
     * @param a Lista degli argomenti.
     */
    Event(std::string t, std::string f, std::vector<Term> a) 
        : trigger_type(std::move(t)), literal(std::move(f), std::move(a)) {}
        
    /** @brief Costruttore dell'evento tramite Letterale già esistente. */
    Event(std::string t, Literal lit) 
        : trigger_type(std::move(t)), literal(std::move(lit)) {}
};

} // namespace bdi

#endif
