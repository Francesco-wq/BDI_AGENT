#pragma once
#include <string>
#include <iostream>
#include "../Belief.h"
#include "../Plan.h"

// Tipi di eventi standard in un sistema BDI (AgentSpeak)
enum class EventType {
    BELIEF_ADDITION,        // +b
    BELIEF_DELETION,        // -b
    GOAL_ADDITION,          // +!g
    GOAL_DELETION,          // -!g
    TEST_GOAL_ADDITION,     // +?g
    TEST_GOAL_DELETION      // -?g
};

// Classe base puramente virtuale per gli Eventi
class Event {
public:
    virtual ~Event() = default;

    // Metodi che ogni evento deve implementare
    virtual EventType GetType() const = 0;

    // Questo è il metodo che "fa cose" specifiche per l'evento
    // Può essere sovrascritto dalle sottoclassi per logiche custom
    virtual void ExecuteAction() const = 0;
};

// =====================================================================
// 1. Aggiunta di una Credenza (+belief)
// Scatenato quando l'agente percepisce qualcosa o apprende un nuovo fatto
// =====================================================================
class BeliefAdditionEvent : public Event {
private:
    std::string belief;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::BELIEF_ADDITION; }
    void ExecuteAction() const override {
    }
};

// =====================================================================
// 2. Rimozione di una Credenza (-belief)
// Scatenato quando l'agente scopre che qualcosa non è più vero
// =====================================================================
class BeliefDeletionEvent : public Event {
private:
    std::string belief;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::BELIEF_DELETION; }
    void ExecuteAction() const override {
        std::cout << "[-b] L'agente ha perso una credenza: " << belief << std::endl;
    }
};

// =====================================================================
//  Il GoalAdditionEvent viene eseguito e creato in due momenti
//  1. Quando l'agente riceve un nuovo obiettivo 
//  2. Quando l'agente si aggiungi un belief
// =====================================================================
class GoalAdditionEvent : public Event {
private:
    std::string goal;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::GOAL_ADDITION; }
    void ExecuteAction() const override {
    }
};

// =====================================================================
// 4. Fallimento/Rimozione di un Goal di Achievement (-!goal)
// Scatenato quando un piano fallisce e l'agente non sa più come raggiungere il goal
// =====================================================================
class GoalDeletionEvent : public Event {
private:
    std::string goal;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::GOAL_DELETION; }
    void ExecuteAction() const override {
        std::cerr << "[-!g] Fallimento o abbandono del goal: " << goal << std::endl;
    }
};

// =====================================================================
// 5. Aggiunta di un Goal di Test (+?goal)
// Scatenato quando l'agente ha bisogno di testare o recuperare una credenza
// =====================================================================
class TestGoalAdditionEvent : public Event {
private:
    std::string goal;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::TEST_GOAL_ADDITION; }
    void ExecuteAction() const override {
    }
};

// =====================================================================
// 6. Fallimento di un Goal di Test (-?goal)
// Scatenato quando l'agente tenta di testare una credenza ma fallisce
// =====================================================================
class TestGoalDeletionEvent : public Event {
private:
    std::string goal;
    std::string annotations;
public:
    EventType GetType() const override { return EventType::TEST_GOAL_DELETION; }
    void ExecuteAction() const override {
    }
};