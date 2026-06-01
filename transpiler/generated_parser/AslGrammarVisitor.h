
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "AslGrammarParser.h"



/**
 * This class defines an abstract visitor for a parse tree
 * produced by AslGrammarParser.
 */
class  AslGrammarVisitor : public antlr4::tree::AbstractParseTreeVisitor {
public:

  /**
   * Visit parse trees produced by AslGrammarParser.
   */
    virtual std::any visitProg(AslGrammarParser::ProgContext *context) = 0;

    virtual std::any visitInitialGoal(AslGrammarParser::InitialGoalContext *context) = 0;

    virtual std::any visitInitialBelief(AslGrammarParser::InitialBeliefContext *context) = 0;

    virtual std::any visitPlan(AslGrammarParser::PlanContext *context) = 0;

    virtual std::any visitTrigger(AslGrammarParser::TriggerContext *context) = 0;

    virtual std::any visitAtom(AslGrammarParser::AtomContext *context) = 0;

    virtual std::any visitAnnots(AslGrammarParser::AnnotsContext *context) = 0;

    virtual std::any visitParams(AslGrammarParser::ParamsContext *context) = 0;

    virtual std::any visitContext(AslGrammarParser::ContextContext *context) = 0;

    virtual std::any visitLiteral(AslGrammarParser::LiteralContext *context) = 0;

    virtual std::any visitBody(AslGrammarParser::BodyContext *context) = 0;

    virtual std::any visitElement(AslGrammarParser::ElementContext *context) = 0;

    virtual std::any visitAction(AslGrammarParser::ActionContext *context) = 0;

    virtual std::any visitGoal(AslGrammarParser::GoalContext *context) = 0;

    virtual std::any visitUpdate(AslGrammarParser::UpdateContext *context) = 0;

    virtual std::any visitTerm(AslGrammarParser::TermContext *context) = 0;


};

