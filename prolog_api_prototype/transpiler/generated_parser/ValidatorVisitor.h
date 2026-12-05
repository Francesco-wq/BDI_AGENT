#pragma once

#include "antlr4-runtime.h"
#include "generated_parser/AslGrammarParser.h"
#include <vector>
#include <string>

class AslGrammarValidatorVisitor : public AslGrammarParserBaseVisitor {
private:
    std::vector<std::string> validationErrors;

    void addError(antlr4::ParserRuleContext* ctx, const std::string& message) {
        size_t line = ctx->getStart()->getLine();
        size_t charPositionInLine = ctx->getStart()->getCharPositionInLine();
        validationErrors.push_back("Riga " + std::to_string(line) + ":" + std::to_string(charPositionInLine) + " - " + message);
    }

public:
    // Verifica se ci sono stati errori di validazione
    bool isValid() const {
        return validationErrors.empty();
    }

    // Restituisce la lista degli errori riscontrati
    const std::vector<std::string>& getErrors() const {
        return validationErrors;
    }

    virtual std::any visitProg(AslGrammarParser::ProgContext *ctx) override {
        // Esempio: segnali un warning se il file non ha alcuna definizione (opzionale)
        if (ctx->initialGoal().empty() && ctx->initialBelief().empty() && ctx->plan().empty()) {
            addError(ctx, "Il programma e' vuoto, non ci sono goal, credenze o piani.");
        }
        return visitChildren(ctx);
    }

    virtual std::any visitInitialGoal(AslGrammarParser::InitialGoalContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitInitialBelief(AslGrammarParser::InitialBeliefContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitPlan(AslGrammarParser::PlanContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitTrigger(AslGrammarParser::TriggerContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitAtom(AslGrammarParser::AtomContext *ctx) override {
        // Esempio: validazione nome atomo (se serve aggiungerla)
        return visitChildren(ctx);
    }

    virtual std::any visitAnnots(AslGrammarParser::AnnotsContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitParams(AslGrammarParser::ParamsContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitContext(AslGrammarParser::ContextContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitLiteral(AslGrammarParser::LiteralContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitBody(AslGrammarParser::BodyContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitElement(AslGrammarParser::ElementContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitAction(AslGrammarParser::ActionContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitGoal(AslGrammarParser::GoalContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitUpdate(AslGrammarParser::UpdateContext *ctx) override {
        return visitChildren(ctx);
    }

    virtual std::any visitTerm(AslGrammarParser::TermContext *ctx) override {
        return visitChildren(ctx);
    }
};
