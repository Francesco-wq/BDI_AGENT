/**
 * @file bdi_core.hpp
 * @brief Master header della libreria Core per Agenti BDI.
 * 
 * @mainpage Libreria BDI Agent Core
 * 
 * Questo insieme di file fornisce un'implementazione leggera ed efficiente di un motore
 * di ragionamento BDI (Belief-Desire-Intention) ispirato al linguaggio AgentSpeak.
 * 
 * @section features Caratteristiche principali:
 * - **Motore di Unificazione**: Supporto completo per variabili logiche e liste.
 * - **Belief Base Indicizzata**: Ricerca efficiente dei fatti e backtracking logico.
 * - **Ciclo di Ragionamento Round-Robin**: Scheduling equo delle intenzioni attive.
 * - **Architettura Modulare**: Suddivisione in componenti riutilizzabili.
 * 
 * @section components Componenti:
 * - @ref bdi::Agent : Il cuore del sistema.
 * - @ref bdi::BeliefBase : Gestione della conoscenza.
 * - @ref bdi::Intention : Esecuzione dei piani attivi.
 * - @ref bdi::Term : Rappresentazione dei dati logici.
 */

#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include "Types.hpp"
#include "Stdlib.hpp"
#include "Resolution.hpp"
#include "AgentContext.hpp"
#include "BeliefBase.hpp"
#include "Plan.hpp"
#include "Agent.hpp"
#include "Event.hpp"
#include "Intention.hpp"

#endif