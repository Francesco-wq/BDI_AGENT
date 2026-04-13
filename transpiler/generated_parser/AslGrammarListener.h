
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "AslGrammarParser.h"


/**
 * This interface defines an abstract listener for a parse tree produced by AslGrammarParser.
 */
class  AslGrammarListener : public antlr4::tree::ParseTreeListener {
public:

  virtual void enterProg(AslGrammarParser::ProgContext *ctx) = 0;
  virtual void exitProg(AslGrammarParser::ProgContext *ctx) = 0;

  virtual void enterInitialGoal(AslGrammarParser::InitialGoalContext *ctx) = 0;
  virtual void exitInitialGoal(AslGrammarParser::InitialGoalContext *ctx) = 0;

  virtual void enterInitialBelief(AslGrammarParser::InitialBeliefContext *ctx) = 0;
  virtual void exitInitialBelief(AslGrammarParser::InitialBeliefContext *ctx) = 0;

  virtual void enterPlan(AslGrammarParser::PlanContext *ctx) = 0;
  virtual void exitPlan(AslGrammarParser::PlanContext *ctx) = 0;

  virtual void enterTrigger(AslGrammarParser::TriggerContext *ctx) = 0;
  virtual void exitTrigger(AslGrammarParser::TriggerContext *ctx) = 0;

  virtual void enterAtom(AslGrammarParser::AtomContext *ctx) = 0;
  virtual void exitAtom(AslGrammarParser::AtomContext *ctx) = 0;

  virtual void enterAnnots(AslGrammarParser::AnnotsContext *ctx) = 0;
  virtual void exitAnnots(AslGrammarParser::AnnotsContext *ctx) = 0;

  virtual void enterParams(AslGrammarParser::ParamsContext *ctx) = 0;
  virtual void exitParams(AslGrammarParser::ParamsContext *ctx) = 0;

  virtual void enterContext(AslGrammarParser::ContextContext *ctx) = 0;
  virtual void exitContext(AslGrammarParser::ContextContext *ctx) = 0;

  virtual void enterLiteral(AslGrammarParser::LiteralContext *ctx) = 0;
  virtual void exitLiteral(AslGrammarParser::LiteralContext *ctx) = 0;

  virtual void enterBody(AslGrammarParser::BodyContext *ctx) = 0;
  virtual void exitBody(AslGrammarParser::BodyContext *ctx) = 0;

  virtual void enterElement(AslGrammarParser::ElementContext *ctx) = 0;
  virtual void exitElement(AslGrammarParser::ElementContext *ctx) = 0;

  virtual void enterAction(AslGrammarParser::ActionContext *ctx) = 0;
  virtual void exitAction(AslGrammarParser::ActionContext *ctx) = 0;

  virtual void enterGoal(AslGrammarParser::GoalContext *ctx) = 0;
  virtual void exitGoal(AslGrammarParser::GoalContext *ctx) = 0;

  virtual void enterUpdate(AslGrammarParser::UpdateContext *ctx) = 0;
  virtual void exitUpdate(AslGrammarParser::UpdateContext *ctx) = 0;

  virtual void enterTerm(AslGrammarParser::TermContext *ctx) = 0;
  virtual void exitTerm(AslGrammarParser::TermContext *ctx) = 0;


};

