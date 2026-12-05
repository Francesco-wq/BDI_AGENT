/**
 * @file bdi_core.hpp
 * @brief Master header of the Core BDI Agent Library (C++).
 * 
 * @mainpage BDI Agent Core Library
 * 
 * This library provides a lightweight, high-performance, and data-oriented
 * implementation of a BDI (Belief-Desire-Intention) logical reasoning engine
 * inspired by the AgentSpeak language.
 * 
 * @section features Key Features:
 * - **Unification Engine**: Near-linear algorithm based on Union-Find with path compression, supporting compound terms and lists.
 * - **Indexed Belief Base**: Contiguous storage `BeliefBase` with hash multimap index for O(1) fact lookup and logical backtracking.
 * - **Round-Robin Reasoning Cycle**: Fair, thread-safe scheduling of active intentions with timed suspension support.
 * - **Modular Architecture**: Clear separation across logical data representation (`types/`), execution core (`agent/`), resolution engine (`resolution/`), and standard actions library (`stdlib/`).
 * 
 * @section architecture System Architecture & UML:
 * Consult the full architectural documentation and UML diagrams:
 * - @ref architecture_uml "Architettura Software e Schemi UML Completi"
 * 
 * \dot
 * digraph MainOverview {
 *   rankdir=LR;
 *   node [shape=box, fontname=Helvetica, fontsize=9, style="filled,rounded", fillcolor="#e7f5ff", color="#1c7ed6"];
 *   ASL [label="AgentSpeak\n(.asl)", shape=note, fillcolor="#d0ebff"];
 *   Transpiler [label="Transpiler\n(Python AST)", fillcolor="#fff3bf", color="#f08c00"];
 *   CppCore [label="C++ BDI Engine\n(bdi::Agent)", fillcolor="#d3f9d8", color="#2f9e44"];
 *   Godot [label="Godot Engine\n(GDExtension 60Hz)", fillcolor="#ffc9c9", color="#e03131"];
 *   ASL -> Transpiler -> CppCore -> Godot;
 * }
 * \enddot
 * 
 * @section components Core Components:
 * - @ref bdi::Agent : Autonomous entity orchestrating the BDI reasoning cycle and event processing.
 * - @ref bdi::BeliefBase : Knowledge and world-state memory manager for the agent.
 * - @ref bdi::Intention : Execution call stack representation for active plans.
 * - @ref bdi::Term : Unified representation of logical expressions, atoms, variables, and lists.
 * - @ref bdi::ResolutionEngine : Inference engine for logical queries and Prolog-style Horn rules.
 */

#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include "types/Types.hpp"
#include "agent/AgentContext.hpp"
#include "agent/BeliefBase.hpp"
#include "agent/Plan.hpp"
#include "agent/Event.hpp"
#include "agent/Agent.hpp"
#include "agent/Intention.hpp"
#include "resolution/Resolution.hpp"
#include "stdlib/Stdlib.hpp"

#endif // BDI_CORE_HPP


