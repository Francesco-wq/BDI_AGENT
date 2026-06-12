/**
 * @file bdi_core.hpp
 * @brief Master header della libreria Core per Agenti BDI.
 *
 * @mainpage Libreria BDI Agent Core
 *
 * Implementazione leggera di un motore di ragionamento BDI ispirato ad AgentSpeak.
 *
 * @section order Ordine di inclusione (rispetta le dipendenze per layer):
 *
 *  Layer 1 – Tipi base (nessuna dipendenza interna)
 *    ListCons.hpp  ← include Term.hpp
 *    Term.hpp      ← solo fwd decl di Literal, ListCons
 *    UnionFind.hpp ← include Term.hpp
 *    Literal.hpp   ← include Term.hpp + UnionFind.hpp; in coda include Term_impl.hpp
 *    Unify.hpp     ← include UnionFind.hpp + Literal.hpp
 *    Types.hpp     ← shim che include i quattro sopra
 *
 *  Layer 2 – Strutture BDI (dipendono dai tipi base)
 *    Event.hpp         ← include Types.hpp
 *    AgentContext.hpp  ← include Types.hpp + Event.hpp
 *    BeliefBase.hpp    ← include Literal.hpp
 *    Plan.hpp          ← include AgentContext.hpp + BeliefBase.hpp
 *    Resolution.hpp    ← include Literal.hpp
 *
 *  Layer 3 – Runtime (dipende dal layer 2)
 *    Intention.hpp ← include AgentContext.hpp + Plan.hpp
 *    Agent.hpp     ← include tutti i layer 2 + Intention.hpp
 *                    definisce inline i metodi di Intention che usano Agent
 *
 *  Layer 4 – Libreria standard (dipende dal runtime)
 *    Stdlib.hpp ← include AgentContext.hpp + Unify.hpp
 */

#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include "Term.hpp"
#include "UnionFind.hpp"
#include "Literal.hpp"
#include "Unify.hpp"
#include "Types.hpp"

#include "Event.hpp"
#include "AgentContext.hpp"
#include "BeliefBase.hpp"
#include "Plan.hpp"
#include "Resolution.hpp"

#include "Intention.hpp"
#include "Agent.hpp"

#include "Stdlib.hpp"

#endif // BDI_CORE_HPP
