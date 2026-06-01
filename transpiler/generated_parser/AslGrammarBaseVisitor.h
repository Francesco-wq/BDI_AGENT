
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "AslGrammarVisitor.h"


/**
 * This class provides an empty implementation of AslGrammarVisitor, which can be
 * extended to create a visitor which only needs to handle a subset of the available methods.
 */
class  AslGrammarBaseVisitor : public AslGrammarVisitor {
public:

  virtual std::any visitProg(AslGrammarParser::ProgContext *ctx) override {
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

