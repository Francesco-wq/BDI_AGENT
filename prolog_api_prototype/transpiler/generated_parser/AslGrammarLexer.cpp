
// Generated from ../AslGrammar.g4 by ANTLR 4.13.2


#include "AslGrammarLexer.h"


using namespace antlr4;



using namespace antlr4;

namespace {

struct AslGrammarLexerStaticData final {
  AslGrammarLexerStaticData(std::vector<std::string> ruleNames,
                          std::vector<std::string> channelNames,
                          std::vector<std::string> modeNames,
                          std::vector<std::string> literalNames,
                          std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), channelNames(std::move(channelNames)),
        modeNames(std::move(modeNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  AslGrammarLexerStaticData(const AslGrammarLexerStaticData&) = delete;
  AslGrammarLexerStaticData(AslGrammarLexerStaticData&&) = delete;
  AslGrammarLexerStaticData& operator=(const AslGrammarLexerStaticData&) = delete;
  AslGrammarLexerStaticData& operator=(AslGrammarLexerStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> channelNames;
  const std::vector<std::string> modeNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag aslgrammarlexerLexerOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<AslGrammarLexerStaticData> aslgrammarlexerLexerStaticData = nullptr;

void aslgrammarlexerLexerInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (aslgrammarlexerLexerStaticData != nullptr) {
    return;
  }
#else
  assert(aslgrammarlexerLexerStaticData == nullptr);
#endif
  auto staticData = std::make_unique<AslGrammarLexerStaticData>(
    std::vector<std::string>{
      "T__0", "T__1", "T__2", "T__3", "T__4", "T__5", "T__6", "T__7", "T__8", 
      "T__9", "T__10", "T__11", "T__12", "T__13", "T__14", "T__15", "ID", 
      "VAR", "NUMBER", "STRING", "WS"
    },
    std::vector<std::string>{
      "DEFAULT_TOKEN_CHANNEL", "HIDDEN"
    },
    std::vector<std::string>{
      "DEFAULT_MODE"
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
  	4,0,21,124,6,-1,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,
  	6,2,7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,
  	7,14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,1,0,
  	1,0,1,1,1,1,1,2,1,2,1,3,1,3,1,3,1,4,1,4,1,5,1,5,1,6,1,6,1,7,1,7,1,8,1,
  	8,1,9,1,9,1,10,1,10,1,11,1,11,1,12,1,12,1,12,1,12,1,12,1,13,1,13,1,14,
  	1,14,1,14,1,14,1,15,1,15,1,16,1,16,5,16,84,8,16,10,16,12,16,87,9,16,1,
  	17,1,17,5,17,91,8,17,10,17,12,17,94,9,17,1,18,4,18,97,8,18,11,18,12,18,
  	98,1,18,1,18,4,18,103,8,18,11,18,12,18,104,3,18,107,8,18,1,19,1,19,5,
  	19,111,8,19,10,19,12,19,114,9,19,1,19,1,19,1,20,4,20,119,8,20,11,20,12,
  	20,120,1,20,1,20,1,112,0,21,1,1,3,2,5,3,7,4,9,5,11,6,13,7,15,8,17,9,19,
  	10,21,11,23,12,25,13,27,14,29,15,31,16,33,17,35,18,37,19,39,20,41,21,
  	1,0,5,1,0,97,122,4,0,48,57,65,90,95,95,97,122,1,0,65,90,1,0,48,57,3,0,
  	9,10,13,13,32,32,130,0,1,1,0,0,0,0,3,1,0,0,0,0,5,1,0,0,0,0,7,1,0,0,0,
  	0,9,1,0,0,0,0,11,1,0,0,0,0,13,1,0,0,0,0,15,1,0,0,0,0,17,1,0,0,0,0,19,
  	1,0,0,0,0,21,1,0,0,0,0,23,1,0,0,0,0,25,1,0,0,0,0,27,1,0,0,0,0,29,1,0,
  	0,0,0,31,1,0,0,0,0,33,1,0,0,0,0,35,1,0,0,0,0,37,1,0,0,0,0,39,1,0,0,0,
  	0,41,1,0,0,0,1,43,1,0,0,0,3,45,1,0,0,0,5,47,1,0,0,0,7,49,1,0,0,0,9,52,
  	1,0,0,0,11,54,1,0,0,0,13,56,1,0,0,0,15,58,1,0,0,0,17,60,1,0,0,0,19,62,
  	1,0,0,0,21,64,1,0,0,0,23,66,1,0,0,0,25,68,1,0,0,0,27,73,1,0,0,0,29,75,
  	1,0,0,0,31,79,1,0,0,0,33,81,1,0,0,0,35,88,1,0,0,0,37,96,1,0,0,0,39,108,
  	1,0,0,0,41,118,1,0,0,0,43,44,5,33,0,0,44,2,1,0,0,0,45,46,5,46,0,0,46,
  	4,1,0,0,0,47,48,5,58,0,0,48,6,1,0,0,0,49,50,5,60,0,0,50,51,5,45,0,0,51,
  	8,1,0,0,0,52,53,5,43,0,0,53,10,1,0,0,0,54,55,5,45,0,0,55,12,1,0,0,0,56,
  	57,5,63,0,0,57,14,1,0,0,0,58,59,5,91,0,0,59,16,1,0,0,0,60,61,5,44,0,0,
  	61,18,1,0,0,0,62,63,5,93,0,0,63,20,1,0,0,0,64,65,5,40,0,0,65,22,1,0,0,
  	0,66,67,5,41,0,0,67,24,1,0,0,0,68,69,5,116,0,0,69,70,5,114,0,0,70,71,
  	5,117,0,0,71,72,5,101,0,0,72,26,1,0,0,0,73,74,5,38,0,0,74,28,1,0,0,0,
  	75,76,5,110,0,0,76,77,5,111,0,0,77,78,5,116,0,0,78,30,1,0,0,0,79,80,5,
  	59,0,0,80,32,1,0,0,0,81,85,7,0,0,0,82,84,7,1,0,0,83,82,1,0,0,0,84,87,
  	1,0,0,0,85,83,1,0,0,0,85,86,1,0,0,0,86,34,1,0,0,0,87,85,1,0,0,0,88,92,
  	7,2,0,0,89,91,7,1,0,0,90,89,1,0,0,0,91,94,1,0,0,0,92,90,1,0,0,0,92,93,
  	1,0,0,0,93,36,1,0,0,0,94,92,1,0,0,0,95,97,7,3,0,0,96,95,1,0,0,0,97,98,
  	1,0,0,0,98,96,1,0,0,0,98,99,1,0,0,0,99,106,1,0,0,0,100,102,5,46,0,0,101,
  	103,7,3,0,0,102,101,1,0,0,0,103,104,1,0,0,0,104,102,1,0,0,0,104,105,1,
  	0,0,0,105,107,1,0,0,0,106,100,1,0,0,0,106,107,1,0,0,0,107,38,1,0,0,0,
  	108,112,5,34,0,0,109,111,9,0,0,0,110,109,1,0,0,0,111,114,1,0,0,0,112,
  	113,1,0,0,0,112,110,1,0,0,0,113,115,1,0,0,0,114,112,1,0,0,0,115,116,5,
  	34,0,0,116,40,1,0,0,0,117,119,7,4,0,0,118,117,1,0,0,0,119,120,1,0,0,0,
  	120,118,1,0,0,0,120,121,1,0,0,0,121,122,1,0,0,0,122,123,6,20,0,0,123,
  	42,1,0,0,0,8,0,85,92,98,104,106,112,120,1,6,0,0
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  aslgrammarlexerLexerStaticData = std::move(staticData);
}

}

AslGrammarLexer::AslGrammarLexer(CharStream *input) : Lexer(input) {
  AslGrammarLexer::initialize();
  _interpreter = new atn::LexerATNSimulator(this, *aslgrammarlexerLexerStaticData->atn, aslgrammarlexerLexerStaticData->decisionToDFA, aslgrammarlexerLexerStaticData->sharedContextCache);
}

AslGrammarLexer::~AslGrammarLexer() {
  delete _interpreter;
}

std::string AslGrammarLexer::getGrammarFileName() const {
  return "AslGrammar.g4";
}

const std::vector<std::string>& AslGrammarLexer::getRuleNames() const {
  return aslgrammarlexerLexerStaticData->ruleNames;
}

const std::vector<std::string>& AslGrammarLexer::getChannelNames() const {
  return aslgrammarlexerLexerStaticData->channelNames;
}

const std::vector<std::string>& AslGrammarLexer::getModeNames() const {
  return aslgrammarlexerLexerStaticData->modeNames;
}

const dfa::Vocabulary& AslGrammarLexer::getVocabulary() const {
  return aslgrammarlexerLexerStaticData->vocabulary;
}

antlr4::atn::SerializedATNView AslGrammarLexer::getSerializedATN() const {
  return aslgrammarlexerLexerStaticData->serializedATN;
}

const atn::ATN& AslGrammarLexer::getATN() const {
  return *aslgrammarlexerLexerStaticData->atn;
}




void AslGrammarLexer::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  aslgrammarlexerLexerInitialize();
#else
  ::antlr4::internal::call_once(aslgrammarlexerLexerOnceFlag, aslgrammarlexerLexerInitialize);
#endif
}
