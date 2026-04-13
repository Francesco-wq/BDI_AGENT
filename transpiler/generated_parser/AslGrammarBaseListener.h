
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "AslGrammarListener.h"


/**
 * This class provides an empty implementation of AslGrammarListener,
 * which can be extended to create a listener which only needs to handle a subset
 * of the available methods.
 */
class  AslGrammarBaseListener : public AslGrammarListener {
public:

  virtual void enterProg(AslGrammarParser::ProgContext * /*ctx*/) override { }
  virtual void exitProg(AslGrammarParser::ProgContext * /*ctx*/) override { }

  virtual void enterInitialGoal(AslGrammarParser::InitialGoalContext * /*ctx*/) override { }
  virtual void exitInitialGoal(AslGrammarParser::InitialGoalContext * /*ctx*/) override { }

  virtual void enterInitialBelief(AslGrammarParser::InitialBeliefContext * /*ctx*/) override { }
  virtual void exitInitialBelief(AslGrammarParser::InitialBeliefContext * /*ctx*/) override { }

  virtual void enterPlan(AslGrammarParser::PlanContext * /*ctx*/) override { }
  virtual void exitPlan(AslGrammarParser::PlanContext * /*ctx*/) override { }

  virtual void enterTrigger(AslGrammarParser::TriggerContext * /*ctx*/) override { }
  virtual void exitTrigger(AslGrammarParser::TriggerContext * /*ctx*/) override { }

  virtual void enterAtom(AslGrammarParser::AtomContext * /*ctx*/) override { }
  virtual void exitAtom(AslGrammarParser::AtomContext * /*ctx*/) override { }

  virtual void enterAnnots(AslGrammarParser::AnnotsContext * /*ctx*/) override { }
  virtual void exitAnnots(AslGrammarParser::AnnotsContext * /*ctx*/) override { }

  virtual void enterParams(AslGrammarParser::ParamsContext * /*ctx*/) override { }
  virtual void exitParams(AslGrammarParser::ParamsContext * /*ctx*/) override { }

  virtual void enterContext(AslGrammarParser::ContextContext * /*ctx*/) override { }
  virtual void exitContext(AslGrammarParser::ContextContext * /*ctx*/) override { }

  virtual void enterLiteral(AslGrammarParser::LiteralContext * /*ctx*/) override { }
  virtual void exitLiteral(AslGrammarParser::LiteralContext * /*ctx*/) override { }

  virtual void enterBody(AslGrammarParser::BodyContext * /*ctx*/) override { }
  virtual void exitBody(AslGrammarParser::BodyContext * /*ctx*/) override { }

  virtual void enterElement(AslGrammarParser::ElementContext * /*ctx*/) override { }
  virtual void exitElement(AslGrammarParser::ElementContext * /*ctx*/) override { }

  virtual void enterAction(AslGrammarParser::ActionContext * /*ctx*/) override { }
  virtual void exitAction(AslGrammarParser::ActionContext * /*ctx*/) override { }

  virtual void enterGoal(AslGrammarParser::GoalContext * /*ctx*/) override { }
  virtual void exitGoal(AslGrammarParser::GoalContext * /*ctx*/) override { }

  virtual void enterUpdate(AslGrammarParser::UpdateContext * /*ctx*/) override { }
  virtual void exitUpdate(AslGrammarParser::UpdateContext * /*ctx*/) override { }

  virtual void enterTerm(AslGrammarParser::TermContext * /*ctx*/) override { }
  virtual void exitTerm(AslGrammarParser::TermContext * /*ctx*/) override { }


  virtual void enterEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void exitEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void visitTerminal(antlr4::tree::TerminalNode * /*node*/) override { }
  virtual void visitErrorNode(antlr4::tree::ErrorNode * /*node*/) override { }

};

