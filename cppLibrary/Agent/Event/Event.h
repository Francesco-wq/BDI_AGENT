#pragma once
#include <string>
#include <iostream>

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
    virtual std::string GetHead() const = 0;
    virtual std::string GetAnnots() const = 0;

    // Questo è il metodo che "fa cose" specifiche per l'evento
    // Può essere sovrascritto dalle sottoclassi per logiche custom
    virtual void ExecuteAction() const {
        std::cout << "[Event] Esecuzione generica per l'evento: " << GetHead() << std::endl;
    }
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
    BeliefAdditionEvent(std::string b, std::string annots = "[]") : belief(b), annotations(annots) {}
    EventType GetType() const override { return EventType::BELIEF_ADDITION; }
    std::string GetHead() const override { return "+" + belief; }
    std::string GetAnnots() const override { return annotations; }
    void ExecuteAction() const override {
        std::cout << "[+b] L'agente ha appreso una nuova credenza: " << belief << std::endl;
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
    BeliefDeletionEvent(std::string b, std::string annots = "[]") : belief(b), annotations(annots) {}
    EventType GetType() const override { return EventType::BELIEF_DELETION; }
    std::string GetHead() const override { return "-" + belief; }
    std::string GetAnnots() const override { return annotations; }
    void ExecuteAction() const override {
        std::cout << "[-b] L'agente ha perso una credenza: " << belief << std::endl;
    }
};

// =====================================================================
// 3. Aggiunta di un Goal di Achievement (+!goal)
// Scatenato quando l'agente decide o riceve l'ordine di raggiungere un obiettivo
// =====================================================================
class GoalAdditionEvent : public Event {
private:
    std::string goal;
    std::string annotations;
public:
    GoalAdditionEvent(std::string g, std::string annots = "[]") : goal(g), annotations(annots) {}
    EventType GetType() const override { return EventType::GOAL_ADDITION; }
    std::string GetHead() const override { return "+!" + goal; }
    std::string GetAnnots() const override { return annotations; }
    void ExecuteAction() const override {
        std::cout << "[+!g] L'agente si è impegnato a raggiungere il goal: " << goal << std::endl;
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
    GoalDeletionEvent(std::string g, std::string annots = "[]") : goal(g), annotations(annots) {}
    EventType GetType() const override { return EventType::GOAL_DELETION; }
    std::string GetHead() const override { return "-!" + goal; }
    std::string GetAnnots() const override { return annotations; }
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
    TestGoalAdditionEvent(std::string g, std::string annots = "[]") : goal(g), annotations(annots) {}
    EventType GetType() const override { return EventType::TEST_GOAL_ADDITION; }
    std::string GetHead() const override { return "+?" + goal; }
    std::string GetAnnots() const override { return annotations; }
    void ExecuteAction() const override {
        std::cout << "[+?g] L'agente sta verificando il goal di test: " << goal << std::endl;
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
    TestGoalDeletionEvent(std::string g, std::string annots = "[]") : goal(g), annotations(annots) {}
    EventType GetType() const override { return EventType::TEST_GOAL_DELETION; }
    std::string GetHead() const override { return "-?" + goal; }
    std::string GetAnnots() const override { return annotations; }
    void ExecuteAction() const override {
        std::cerr << "[-?g] Fallimento del test per: " << goal << std::endl;
    }
};