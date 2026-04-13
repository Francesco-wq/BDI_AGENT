
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2


#include "AslGrammarListener.h"
#include "AslGrammarVisitor.h"

#include "AslGrammarParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct AslGrammarParserStaticData final {
  AslGrammarParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  AslGrammarParserStaticData(const AslGrammarParserStaticData&) = delete;
  AslGrammarParserStaticData(AslGrammarParserStaticData&&) = delete;
  AslGrammarParserStaticData& operator=(const AslGrammarParserStaticData&) = delete;
  AslGrammarParserStaticData& operator=(AslGrammarParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag aslgrammarParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<AslGrammarParserStaticData> aslgrammarParserStaticData = nullptr;

void aslgrammarParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (aslgrammarParserStaticData != nullptr) {
    return;
  }
#else
  assert(aslgrammarParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<AslGrammarParserStaticData>(
    std::vector<std::string>{
      "prog", "initialGoal", "initialBelief", "plan", "trigger", "atom", 
      "annots", "params", "context", "literal", "body", "element", "action", 
      "goal", "update", "term"
    },
    std::vector<std::string>{
      "", "'!'", "'.'", "':'", "'<-'", "'+'", "'-'", "'\\u003F'", "'['", 
      "','", "']'", "'('", "')'", "'true'", "'&'", "'not'", "';'"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
      "ID", "VAR", "NUMBER", "STRING", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,21,146,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,1,0,1,0,5,0,35,8,0,10,0,12,0,38,9,0,1,0,5,0,41,8,0,10,0,
  	12,0,44,9,0,1,0,1,0,1,1,1,1,1,1,1,1,1,2,1,2,1,2,1,3,1,3,1,3,3,3,58,8,
  	3,1,3,1,3,1,3,1,3,1,4,1,4,3,4,66,8,4,1,4,1,4,1,5,1,5,3,5,72,8,5,1,5,3,
  	5,75,8,5,1,6,1,6,1,6,1,6,5,6,81,8,6,10,6,12,6,84,9,6,1,6,1,6,1,7,1,7,
  	1,7,1,7,5,7,92,8,7,10,7,12,7,95,9,7,1,7,1,7,1,8,1,8,1,8,1,8,5,8,103,8,
  	8,10,8,12,8,106,9,8,3,8,108,8,8,1,9,3,9,111,8,9,1,9,1,9,1,10,1,10,1,10,
  	5,10,118,8,10,10,10,12,10,121,9,10,1,11,1,11,1,11,3,11,126,8,11,1,12,
  	1,12,1,12,3,12,131,8,12,1,13,1,13,1,13,1,14,1,14,1,14,1,15,1,15,1,15,
  	1,15,1,15,3,15,144,8,15,1,15,0,0,16,0,2,4,6,8,10,12,14,16,18,20,22,24,
  	26,28,30,0,2,1,0,5,6,2,0,1,1,7,7,149,0,36,1,0,0,0,2,47,1,0,0,0,4,51,1,
  	0,0,0,6,54,1,0,0,0,8,63,1,0,0,0,10,69,1,0,0,0,12,76,1,0,0,0,14,87,1,0,
  	0,0,16,107,1,0,0,0,18,110,1,0,0,0,20,114,1,0,0,0,22,125,1,0,0,0,24,127,
  	1,0,0,0,26,132,1,0,0,0,28,135,1,0,0,0,30,143,1,0,0,0,32,35,3,2,1,0,33,
  	35,3,4,2,0,34,32,1,0,0,0,34,33,1,0,0,0,35,38,1,0,0,0,36,34,1,0,0,0,36,
  	37,1,0,0,0,37,42,1,0,0,0,38,36,1,0,0,0,39,41,3,6,3,0,40,39,1,0,0,0,41,
  	44,1,0,0,0,42,40,1,0,0,0,42,43,1,0,0,0,43,45,1,0,0,0,44,42,1,0,0,0,45,
  	46,5,0,0,1,46,1,1,0,0,0,47,48,5,1,0,0,48,49,3,10,5,0,49,50,5,2,0,0,50,
  	3,1,0,0,0,51,52,3,10,5,0,52,53,5,2,0,0,53,5,1,0,0,0,54,57,3,8,4,0,55,
  	56,5,3,0,0,56,58,3,16,8,0,57,55,1,0,0,0,57,58,1,0,0,0,58,59,1,0,0,0,59,
  	60,5,4,0,0,60,61,3,20,10,0,61,62,5,2,0,0,62,7,1,0,0,0,63,65,7,0,0,0,64,
  	66,7,1,0,0,65,64,1,0,0,0,65,66,1,0,0,0,66,67,1,0,0,0,67,68,3,10,5,0,68,
  	9,1,0,0,0,69,71,5,17,0,0,70,72,3,14,7,0,71,70,1,0,0,0,71,72,1,0,0,0,72,
  	74,1,0,0,0,73,75,3,12,6,0,74,73,1,0,0,0,74,75,1,0,0,0,75,11,1,0,0,0,76,
  	77,5,8,0,0,77,82,3,30,15,0,78,79,5,9,0,0,79,81,3,30,15,0,80,78,1,0,0,
  	0,81,84,1,0,0,0,82,80,1,0,0,0,82,83,1,0,0,0,83,85,1,0,0,0,84,82,1,0,0,
  	0,85,86,5,10,0,0,86,13,1,0,0,0,87,88,5,11,0,0,88,93,3,30,15,0,89,90,5,
  	9,0,0,90,92,3,30,15,0,91,89,1,0,0,0,92,95,1,0,0,0,93,91,1,0,0,0,93,94,
  	1,0,0,0,94,96,1,0,0,0,95,93,1,0,0,0,96,97,5,12,0,0,97,15,1,0,0,0,98,108,
  	5,13,0,0,99,104,3,18,9,0,100,101,5,14,0,0,101,103,3,18,9,0,102,100,1,
  	0,0,0,103,106,1,0,0,0,104,102,1,0,0,0,104,105,1,0,0,0,105,108,1,0,0,0,
  	106,104,1,0,0,0,107,98,1,0,0,0,107,99,1,0,0,0,108,17,1,0,0,0,109,111,
  	5,15,0,0,110,109,1,0,0,0,110,111,1,0,0,0,111,112,1,0,0,0,112,113,3,10,
  	5,0,113,19,1,0,0,0,114,119,3,22,11,0,115,116,5,16,0,0,116,118,3,22,11,
  	0,117,115,1,0,0,0,118,121,1,0,0,0,119,117,1,0,0,0,119,120,1,0,0,0,120,
  	21,1,0,0,0,121,119,1,0,0,0,122,126,3,24,12,0,123,126,3,26,13,0,124,126,
  	3,28,14,0,125,122,1,0,0,0,125,123,1,0,0,0,125,124,1,0,0,0,126,23,1,0,
  	0,0,127,128,5,2,0,0,128,130,5,17,0,0,129,131,3,14,7,0,130,129,1,0,0,0,
  	130,131,1,0,0,0,131,25,1,0,0,0,132,133,7,1,0,0,133,134,3,10,5,0,134,27,
  	1,0,0,0,135,136,7,0,0,0,136,137,3,10,5,0,137,29,1,0,0,0,138,144,5,18,
  	0,0,139,144,5,17,0,0,140,144,5,19,0,0,141,144,5,20,0,0,142,144,3,10,5,
  	0,143,138,1,0,0,0,143,139,1,0,0,0,143,140,1,0,0,0,143,141,1,0,0,0,143,
  	142,1,0,0,0,144,31,1,0,0,0,16,34,36,42,57,65,71,74,82,93,104,107,110,
  	119,125,130,143
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  aslgrammarParserStaticData = std::move(staticData);
}

}

AslGrammarParser::AslGrammarParser(TokenStream *input) : AslGrammarParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

AslGrammarParser::AslGrammarParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  AslGrammarParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *aslgrammarParserStaticData->atn, aslgrammarParserStaticData->decisionToDFA, aslgrammarParserStaticData->sharedContextCache, options);
}

AslGrammarParser::~AslGrammarParser() {
  delete _interpreter;
}

const atn::ATN& AslGrammarParser::getATN() const {
  return *aslgrammarParserStaticData->atn;
}

std::string AslGrammarParser::getGrammarFileName() const {
  return "AslGrammar.g4";
}

const std::vector<std::string>& AslGrammarParser::getRuleNames() const {
  return aslgrammarParserStaticData->ruleNames;
}

const dfa::Vocabulary& AslGrammarParser::getVocabulary() const {
  return aslgrammarParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView AslGrammarParser::getSerializedATN() const {
  return aslgrammarParserStaticData->serializedATN;
}


//----------------- ProgContext ------------------------------------------------------------------

AslGrammarParser::ProgContext::ProgContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* AslGrammarParser::ProgContext::EOF() {
  return getToken(AslGrammarParser::EOF, 0);
}

std::vector<AslGrammarParser::InitialGoalContext *> AslGrammarParser::ProgContext::initialGoal() {
  return getRuleContexts<AslGrammarParser::InitialGoalContext>();
}

AslGrammarParser::InitialGoalContext* AslGrammarParser::ProgContext::initialGoal(size_t i) {
  return getRuleContext<AslGrammarParser::InitialGoalContext>(i);
}

std::vector<AslGrammarParser::InitialBeliefContext *> AslGrammarParser::ProgContext::initialBelief() {
  return getRuleContexts<AslGrammarParser::InitialBeliefContext>();
}

AslGrammarParser::InitialBeliefContext* AslGrammarParser::ProgContext::initialBelief(size_t i) {
  return getRuleContext<AslGrammarParser::InitialBeliefContext>(i);
}

std::vector<AslGrammarParser::PlanContext *> AslGrammarParser::ProgContext::plan() {
  return getRuleContexts<AslGrammarParser::PlanContext>();
}

AslGrammarParser::PlanContext* AslGrammarParser::ProgContext::plan(size_t i) {
  return getRuleContext<AslGrammarParser::PlanContext>(i);
}


size_t AslGrammarParser::ProgContext::getRuleIndex() const {
  return AslGrammarParser::RuleProg;
}

void AslGrammarParser::ProgContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProg(this);
}

void AslGrammarParser::ProgContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProg(this);
}


std::any AslGrammarParser::ProgContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitProg(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::ProgContext* AslGrammarParser::prog() {
  ProgContext *_localctx = _tracker.createInstance<ProgContext>(_ctx, getState());
  enterRule(_localctx, 0, AslGrammarParser::RuleProg);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(36);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == AslGrammarParser::T__0

    || _la == AslGrammarParser::ID) {
      setState(34);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case AslGrammarParser::T__0: {
          setState(32);
          initialGoal();
          break;
        }

        case AslGrammarParser::ID: {
          setState(33);
          initialBelief();
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(38);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(42);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == AslGrammarParser::T__4

    || _la == AslGrammarParser::T__5) {
      setState(39);
      plan();
      setState(44);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(45);
    match(AslGrammarParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- InitialGoalContext ------------------------------------------------------------------

AslGrammarParser::InitialGoalContext::InitialGoalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::InitialGoalContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::InitialGoalContext::getRuleIndex() const {
  return AslGrammarParser::RuleInitialGoal;
}

void AslGrammarParser::InitialGoalContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInitialGoal(this);
}

void AslGrammarParser::InitialGoalContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInitialGoal(this);
}


std::any AslGrammarParser::InitialGoalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitInitialGoal(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::InitialGoalContext* AslGrammarParser::initialGoal() {
  InitialGoalContext *_localctx = _tracker.createInstance<InitialGoalContext>(_ctx, getState());
  enterRule(_localctx, 2, AslGrammarParser::RuleInitialGoal);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(47);
    match(AslGrammarParser::T__0);
    setState(48);
    atom();
    setState(49);
    match(AslGrammarParser::T__1);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- InitialBeliefContext ------------------------------------------------------------------

AslGrammarParser::InitialBeliefContext::InitialBeliefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::InitialBeliefContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::InitialBeliefContext::getRuleIndex() const {
  return AslGrammarParser::RuleInitialBelief;
}

void AslGrammarParser::InitialBeliefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInitialBelief(this);
}

void AslGrammarParser::InitialBeliefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInitialBelief(this);
}


std::any AslGrammarParser::InitialBeliefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitInitialBelief(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::InitialBeliefContext* AslGrammarParser::initialBelief() {
  InitialBeliefContext *_localctx = _tracker.createInstance<InitialBeliefContext>(_ctx, getState());
  enterRule(_localctx, 4, AslGrammarParser::RuleInitialBelief);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(51);
    atom();
    setState(52);
    match(AslGrammarParser::T__1);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PlanContext ------------------------------------------------------------------

AslGrammarParser::PlanContext::PlanContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::TriggerContext* AslGrammarParser::PlanContext::trigger() {
  return getRuleContext<AslGrammarParser::TriggerContext>(0);
}

AslGrammarParser::BodyContext* AslGrammarParser::PlanContext::body() {
  return getRuleContext<AslGrammarParser::BodyContext>(0);
}

AslGrammarParser::ContextContext* AslGrammarParser::PlanContext::context() {
  return getRuleContext<AslGrammarParser::ContextContext>(0);
}


size_t AslGrammarParser::PlanContext::getRuleIndex() const {
  return AslGrammarParser::RulePlan;
}

void AslGrammarParser::PlanContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPlan(this);
}

void AslGrammarParser::PlanContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPlan(this);
}


std::any AslGrammarParser::PlanContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitPlan(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::PlanContext* AslGrammarParser::plan() {
  PlanContext *_localctx = _tracker.createInstance<PlanContext>(_ctx, getState());
  enterRule(_localctx, 6, AslGrammarParser::RulePlan);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(54);
    trigger();
    setState(57);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__2) {
      setState(55);
      match(AslGrammarParser::T__2);
      setState(56);
      context();
    }
    setState(59);
    match(AslGrammarParser::T__3);
    setState(60);
    body();
    setState(61);
    match(AslGrammarParser::T__1);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TriggerContext ------------------------------------------------------------------

AslGrammarParser::TriggerContext::TriggerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::TriggerContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::TriggerContext::getRuleIndex() const {
  return AslGrammarParser::RuleTrigger;
}

void AslGrammarParser::TriggerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTrigger(this);
}

void AslGrammarParser::TriggerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTrigger(this);
}


std::any AslGrammarParser::TriggerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitTrigger(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::TriggerContext* AslGrammarParser::trigger() {
  TriggerContext *_localctx = _tracker.createInstance<TriggerContext>(_ctx, getState());
  enterRule(_localctx, 8, AslGrammarParser::RuleTrigger);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(63);
    _la = _input->LA(1);
    if (!(_la == AslGrammarParser::T__4

    || _la == AslGrammarParser::T__5)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(65);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__0

    || _la == AslGrammarParser::T__6) {
      setState(64);
      _la = _input->LA(1);
      if (!(_la == AslGrammarParser::T__0

      || _la == AslGrammarParser::T__6)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
    }
    setState(67);
    atom();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AtomContext ------------------------------------------------------------------

AslGrammarParser::AtomContext::AtomContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* AslGrammarParser::AtomContext::ID() {
  return getToken(AslGrammarParser::ID, 0);
}

AslGrammarParser::ParamsContext* AslGrammarParser::AtomContext::params() {
  return getRuleContext<AslGrammarParser::ParamsContext>(0);
}

AslGrammarParser::AnnotsContext* AslGrammarParser::AtomContext::annots() {
  return getRuleContext<AslGrammarParser::AnnotsContext>(0);
}


size_t AslGrammarParser::AtomContext::getRuleIndex() const {
  return AslGrammarParser::RuleAtom;
}

void AslGrammarParser::AtomContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAtom(this);
}

void AslGrammarParser::AtomContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAtom(this);
}


std::any AslGrammarParser::AtomContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitAtom(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::AtomContext* AslGrammarParser::atom() {
  AtomContext *_localctx = _tracker.createInstance<AtomContext>(_ctx, getState());
  enterRule(_localctx, 10, AslGrammarParser::RuleAtom);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(69);
    match(AslGrammarParser::ID);
    setState(71);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__10) {
      setState(70);
      params();
    }
    setState(74);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__7) {
      setState(73);
      annots();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnnotsContext ------------------------------------------------------------------

AslGrammarParser::AnnotsContext::AnnotsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<AslGrammarParser::TermContext *> AslGrammarParser::AnnotsContext::term() {
  return getRuleContexts<AslGrammarParser::TermContext>();
}

AslGrammarParser::TermContext* AslGrammarParser::AnnotsContext::term(size_t i) {
  return getRuleContext<AslGrammarParser::TermContext>(i);
}


size_t AslGrammarParser::AnnotsContext::getRuleIndex() const {
  return AslGrammarParser::RuleAnnots;
}

void AslGrammarParser::AnnotsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnnots(this);
}

void AslGrammarParser::AnnotsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnnots(this);
}


std::any AslGrammarParser::AnnotsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitAnnots(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::AnnotsContext* AslGrammarParser::annots() {
  AnnotsContext *_localctx = _tracker.createInstance<AnnotsContext>(_ctx, getState());
  enterRule(_localctx, 12, AslGrammarParser::RuleAnnots);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(76);
    match(AslGrammarParser::T__7);
    setState(77);
    term();
    setState(82);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == AslGrammarParser::T__8) {
      setState(78);
      match(AslGrammarParser::T__8);
      setState(79);
      term();
      setState(84);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(85);
    match(AslGrammarParser::T__9);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParamsContext ------------------------------------------------------------------

AslGrammarParser::ParamsContext::ParamsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<AslGrammarParser::TermContext *> AslGrammarParser::ParamsContext::term() {
  return getRuleContexts<AslGrammarParser::TermContext>();
}

AslGrammarParser::TermContext* AslGrammarParser::ParamsContext::term(size_t i) {
  return getRuleContext<AslGrammarParser::TermContext>(i);
}


size_t AslGrammarParser::ParamsContext::getRuleIndex() const {
  return AslGrammarParser::RuleParams;
}

void AslGrammarParser::ParamsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParams(this);
}

void AslGrammarParser::ParamsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParams(this);
}


std::any AslGrammarParser::ParamsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitParams(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::ParamsContext* AslGrammarParser::params() {
  ParamsContext *_localctx = _tracker.createInstance<ParamsContext>(_ctx, getState());
  enterRule(_localctx, 14, AslGrammarParser::RuleParams);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(87);
    match(AslGrammarParser::T__10);
    setState(88);
    term();
    setState(93);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == AslGrammarParser::T__8) {
      setState(89);
      match(AslGrammarParser::T__8);
      setState(90);
      term();
      setState(95);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(96);
    match(AslGrammarParser::T__11);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ContextContext ------------------------------------------------------------------

AslGrammarParser::ContextContext::ContextContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<AslGrammarParser::LiteralContext *> AslGrammarParser::ContextContext::literal() {
  return getRuleContexts<AslGrammarParser::LiteralContext>();
}

AslGrammarParser::LiteralContext* AslGrammarParser::ContextContext::literal(size_t i) {
  return getRuleContext<AslGrammarParser::LiteralContext>(i);
}


size_t AslGrammarParser::ContextContext::getRuleIndex() const {
  return AslGrammarParser::RuleContext;
}

void AslGrammarParser::ContextContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterContext(this);
}

void AslGrammarParser::ContextContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitContext(this);
}


std::any AslGrammarParser::ContextContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitContext(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::ContextContext* AslGrammarParser::context() {
  ContextContext *_localctx = _tracker.createInstance<ContextContext>(_ctx, getState());
  enterRule(_localctx, 16, AslGrammarParser::RuleContext);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(107);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case AslGrammarParser::T__12: {
        enterOuterAlt(_localctx, 1);
        setState(98);
        match(AslGrammarParser::T__12);
        break;
      }

      case AslGrammarParser::T__14:
      case AslGrammarParser::ID: {
        enterOuterAlt(_localctx, 2);
        setState(99);
        literal();
        setState(104);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == AslGrammarParser::T__13) {
          setState(100);
          match(AslGrammarParser::T__13);
          setState(101);
          literal();
          setState(106);
          _errHandler->sync(this);
          _la = _input->LA(1);
        }
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LiteralContext ------------------------------------------------------------------

AslGrammarParser::LiteralContext::LiteralContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::LiteralContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::LiteralContext::getRuleIndex() const {
  return AslGrammarParser::RuleLiteral;
}

void AslGrammarParser::LiteralContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLiteral(this);
}

void AslGrammarParser::LiteralContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLiteral(this);
}


std::any AslGrammarParser::LiteralContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitLiteral(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::LiteralContext* AslGrammarParser::literal() {
  LiteralContext *_localctx = _tracker.createInstance<LiteralContext>(_ctx, getState());
  enterRule(_localctx, 18, AslGrammarParser::RuleLiteral);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(110);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__14) {
      setState(109);
      match(AslGrammarParser::T__14);
    }
    setState(112);
    atom();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BodyContext ------------------------------------------------------------------

AslGrammarParser::BodyContext::BodyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<AslGrammarParser::ElementContext *> AslGrammarParser::BodyContext::element() {
  return getRuleContexts<AslGrammarParser::ElementContext>();
}

AslGrammarParser::ElementContext* AslGrammarParser::BodyContext::element(size_t i) {
  return getRuleContext<AslGrammarParser::ElementContext>(i);
}


size_t AslGrammarParser::BodyContext::getRuleIndex() const {
  return AslGrammarParser::RuleBody;
}

void AslGrammarParser::BodyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBody(this);
}

void AslGrammarParser::BodyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBody(this);
}


std::any AslGrammarParser::BodyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitBody(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::BodyContext* AslGrammarParser::body() {
  BodyContext *_localctx = _tracker.createInstance<BodyContext>(_ctx, getState());
  enterRule(_localctx, 20, AslGrammarParser::RuleBody);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(114);
    element();
    setState(119);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == AslGrammarParser::T__15) {
      setState(115);
      match(AslGrammarParser::T__15);
      setState(116);
      element();
      setState(121);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ElementContext ------------------------------------------------------------------

AslGrammarParser::ElementContext::ElementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::ActionContext* AslGrammarParser::ElementContext::action() {
  return getRuleContext<AslGrammarParser::ActionContext>(0);
}

AslGrammarParser::GoalContext* AslGrammarParser::ElementContext::goal() {
  return getRuleContext<AslGrammarParser::GoalContext>(0);
}

AslGrammarParser::UpdateContext* AslGrammarParser::ElementContext::update() {
  return getRuleContext<AslGrammarParser::UpdateContext>(0);
}


size_t AslGrammarParser::ElementContext::getRuleIndex() const {
  return AslGrammarParser::RuleElement;
}

void AslGrammarParser::ElementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterElement(this);
}

void AslGrammarParser::ElementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitElement(this);
}


std::any AslGrammarParser::ElementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitElement(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::ElementContext* AslGrammarParser::element() {
  ElementContext *_localctx = _tracker.createInstance<ElementContext>(_ctx, getState());
  enterRule(_localctx, 22, AslGrammarParser::RuleElement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(125);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case AslGrammarParser::T__1: {
        enterOuterAlt(_localctx, 1);
        setState(122);
        action();
        break;
      }

      case AslGrammarParser::T__0:
      case AslGrammarParser::T__6: {
        enterOuterAlt(_localctx, 2);
        setState(123);
        goal();
        break;
      }

      case AslGrammarParser::T__4:
      case AslGrammarParser::T__5: {
        enterOuterAlt(_localctx, 3);
        setState(124);
        update();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ActionContext ------------------------------------------------------------------

AslGrammarParser::ActionContext::ActionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* AslGrammarParser::ActionContext::ID() {
  return getToken(AslGrammarParser::ID, 0);
}

AslGrammarParser::ParamsContext* AslGrammarParser::ActionContext::params() {
  return getRuleContext<AslGrammarParser::ParamsContext>(0);
}


size_t AslGrammarParser::ActionContext::getRuleIndex() const {
  return AslGrammarParser::RuleAction;
}

void AslGrammarParser::ActionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAction(this);
}

void AslGrammarParser::ActionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAction(this);
}


std::any AslGrammarParser::ActionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitAction(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::ActionContext* AslGrammarParser::action() {
  ActionContext *_localctx = _tracker.createInstance<ActionContext>(_ctx, getState());
  enterRule(_localctx, 24, AslGrammarParser::RuleAction);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(127);
    match(AslGrammarParser::T__1);
    setState(128);
    match(AslGrammarParser::ID);
    setState(130);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == AslGrammarParser::T__10) {
      setState(129);
      params();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GoalContext ------------------------------------------------------------------

AslGrammarParser::GoalContext::GoalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::GoalContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::GoalContext::getRuleIndex() const {
  return AslGrammarParser::RuleGoal;
}

void AslGrammarParser::GoalContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGoal(this);
}

void AslGrammarParser::GoalContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGoal(this);
}


std::any AslGrammarParser::GoalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitGoal(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::GoalContext* AslGrammarParser::goal() {
  GoalContext *_localctx = _tracker.createInstance<GoalContext>(_ctx, getState());
  enterRule(_localctx, 26, AslGrammarParser::RuleGoal);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(132);
    _la = _input->LA(1);
    if (!(_la == AslGrammarParser::T__0

    || _la == AslGrammarParser::T__6)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(133);
    atom();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- UpdateContext ------------------------------------------------------------------

AslGrammarParser::UpdateContext::UpdateContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

AslGrammarParser::AtomContext* AslGrammarParser::UpdateContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::UpdateContext::getRuleIndex() const {
  return AslGrammarParser::RuleUpdate;
}

void AslGrammarParser::UpdateContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUpdate(this);
}

void AslGrammarParser::UpdateContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUpdate(this);
}


std::any AslGrammarParser::UpdateContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitUpdate(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::UpdateContext* AslGrammarParser::update() {
  UpdateContext *_localctx = _tracker.createInstance<UpdateContext>(_ctx, getState());
  enterRule(_localctx, 28, AslGrammarParser::RuleUpdate);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(135);
    _la = _input->LA(1);
    if (!(_la == AslGrammarParser::T__4

    || _la == AslGrammarParser::T__5)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(136);
    atom();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TermContext ------------------------------------------------------------------

AslGrammarParser::TermContext::TermContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* AslGrammarParser::TermContext::VAR() {
  return getToken(AslGrammarParser::VAR, 0);
}

tree::TerminalNode* AslGrammarParser::TermContext::ID() {
  return getToken(AslGrammarParser::ID, 0);
}

tree::TerminalNode* AslGrammarParser::TermContext::NUMBER() {
  return getToken(AslGrammarParser::NUMBER, 0);
}

tree::TerminalNode* AslGrammarParser::TermContext::STRING() {
  return getToken(AslGrammarParser::STRING, 0);
}

AslGrammarParser::AtomContext* AslGrammarParser::TermContext::atom() {
  return getRuleContext<AslGrammarParser::AtomContext>(0);
}


size_t AslGrammarParser::TermContext::getRuleIndex() const {
  return AslGrammarParser::RuleTerm;
}

void AslGrammarParser::TermContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTerm(this);
}

void AslGrammarParser::TermContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<AslGrammarListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTerm(this);
}


std::any AslGrammarParser::TermContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<AslGrammarVisitor*>(visitor))
    return parserVisitor->visitTerm(this);
  else
    return visitor->visitChildren(this);
}

AslGrammarParser::TermContext* AslGrammarParser::term() {
  TermContext *_localctx = _tracker.createInstance<TermContext>(_ctx, getState());
  enterRule(_localctx, 30, AslGrammarParser::RuleTerm);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(143);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 15, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(138);
      match(AslGrammarParser::VAR);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(139);
      match(AslGrammarParser::ID);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(140);
      match(AslGrammarParser::NUMBER);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(141);
      match(AslGrammarParser::STRING);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(142);
      atom();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void AslGrammarParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  aslgrammarParserInitialize();
#else
  ::antlr4::internal::call_once(aslgrammarParserOnceFlag, aslgrammarParserInitialize);
#endif
}
