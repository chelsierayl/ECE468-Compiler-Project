
 


// Generated from MicroC.g4 by ANTLR 4.13.2


#include "MicroCListener.h"

#include "MicroCParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct MicroCParserStaticData final {
  MicroCParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MicroCParserStaticData(const MicroCParserStaticData&) = delete;
  MicroCParserStaticData(MicroCParserStaticData&&) = delete;
  MicroCParserStaticData& operator=(const MicroCParserStaticData&) = delete;
  MicroCParserStaticData& operator=(MicroCParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag microcParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MicroCParserStaticData> microcParserStaticData = nullptr;

void microcParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (microcParserStaticData != nullptr) {
    return;
  }
#else
  assert(microcParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MicroCParserStaticData>(
    std::vector<std::string>{
      "program", "decls", "var_decls", "ident", "var_decl", "str_decl", 
      "base_type", "function", "functions", "proto", "param", "param2", 
      "calls", "expressions", "statements", "statement", "base_stmt", "read_stmt", 
      "print_stmt", "return_stmt", "assign_stmt", "if_stmt", "while_stmt", 
      "primary", "unaryminus_expr", "expr", "term", "cond", "cmpop", "mulop", 
      "addop"
    },
    std::vector<std::string>{
      "", "';'", "'string'", "'='", "'int'", "'float'", "'('", "')'", "'{'", 
      "'}'", "','", "'read'", "'print'", "'return'", "'if'", "'else'", "'while'", 
      "'-'", "'<'", "'<='", "'>='", "'=='", "'!='", "'>'", "'*'", "'/'", 
      "'+'"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
      "", "", "", "", "", "", "", "", "", "", "IDENTIFIER", "INT_LITERAL", 
      "FLOAT_LITERAL", "STR_LITERAL", "COMMENT", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,32,272,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,1,0,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
  	1,1,1,3,1,76,8,1,1,2,1,2,1,2,1,2,3,2,82,8,2,1,3,1,3,1,4,1,4,1,4,1,4,1,
  	5,1,5,1,5,1,5,1,5,1,5,1,6,1,6,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,
  	1,8,1,8,1,8,1,8,3,8,112,8,8,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,10,1,10,1,10,
  	1,10,1,10,1,10,1,10,1,10,1,10,3,10,130,8,10,1,11,1,11,1,11,1,11,1,11,
  	1,11,1,11,1,11,3,11,140,8,11,1,12,1,12,1,12,1,12,3,12,146,8,12,1,12,1,
  	12,1,13,1,13,1,13,1,13,1,13,3,13,155,8,13,1,14,1,14,1,14,1,14,3,14,161,
  	8,14,1,15,1,15,1,15,1,15,1,15,3,15,168,8,15,1,16,1,16,1,16,1,16,1,16,
  	3,16,175,8,16,1,17,1,17,1,17,1,17,1,17,1,18,1,18,1,18,1,18,1,18,1,19,
  	1,19,1,19,1,20,1,20,1,20,1,20,1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,
  	1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,1,21,3,21,214,
  	8,21,1,22,1,22,1,22,1,22,1,22,1,22,1,22,1,22,1,23,1,23,1,23,1,23,1,23,
  	1,23,1,23,1,23,1,23,3,23,233,8,23,1,24,1,24,1,24,1,25,1,25,1,25,1,25,
  	1,25,1,25,1,25,5,25,245,8,25,10,25,12,25,248,9,25,1,26,1,26,1,26,1,26,
  	1,26,1,26,1,26,5,26,257,8,26,10,26,12,26,260,9,26,1,27,1,27,1,27,1,27,
  	1,28,1,28,1,29,1,29,1,30,1,30,1,30,0,2,50,52,31,0,2,4,6,8,10,12,14,16,
  	18,20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,0,4,
  	1,0,4,5,1,0,18,23,1,0,24,25,2,0,17,17,26,26,265,0,62,1,0,0,0,2,75,1,0,
  	0,0,4,81,1,0,0,0,6,83,1,0,0,0,8,85,1,0,0,0,10,89,1,0,0,0,12,95,1,0,0,
  	0,14,97,1,0,0,0,16,111,1,0,0,0,18,113,1,0,0,0,20,129,1,0,0,0,22,139,1,
  	0,0,0,24,141,1,0,0,0,26,154,1,0,0,0,28,160,1,0,0,0,30,167,1,0,0,0,32,
  	174,1,0,0,0,34,176,1,0,0,0,36,181,1,0,0,0,38,186,1,0,0,0,40,189,1,0,0,
  	0,42,213,1,0,0,0,44,215,1,0,0,0,46,232,1,0,0,0,48,234,1,0,0,0,50,237,
  	1,0,0,0,52,249,1,0,0,0,54,261,1,0,0,0,56,265,1,0,0,0,58,267,1,0,0,0,60,
  	269,1,0,0,0,62,63,3,2,1,0,63,64,3,16,8,0,64,1,1,0,0,0,65,66,3,8,4,0,66,
  	67,3,2,1,0,67,76,1,0,0,0,68,69,3,10,5,0,69,70,3,2,1,0,70,76,1,0,0,0,71,
  	76,1,0,0,0,72,73,3,18,9,0,73,74,3,2,1,0,74,76,1,0,0,0,75,65,1,0,0,0,75,
  	68,1,0,0,0,75,71,1,0,0,0,75,72,1,0,0,0,76,3,1,0,0,0,77,78,3,8,4,0,78,
  	79,3,4,2,0,79,82,1,0,0,0,80,82,1,0,0,0,81,77,1,0,0,0,81,80,1,0,0,0,82,
  	5,1,0,0,0,83,84,5,27,0,0,84,7,1,0,0,0,85,86,3,12,6,0,86,87,3,6,3,0,87,
  	88,5,1,0,0,88,9,1,0,0,0,89,90,5,2,0,0,90,91,3,6,3,0,91,92,5,3,0,0,92,
  	93,5,30,0,0,93,94,5,1,0,0,94,11,1,0,0,0,95,96,7,0,0,0,96,13,1,0,0,0,97,
  	98,3,12,6,0,98,99,3,6,3,0,99,100,5,6,0,0,100,101,3,20,10,0,101,102,5,
  	7,0,0,102,103,5,8,0,0,103,104,3,4,2,0,104,105,3,28,14,0,105,106,5,9,0,
  	0,106,15,1,0,0,0,107,112,3,14,7,0,108,109,3,14,7,0,109,110,3,16,8,0,110,
  	112,1,0,0,0,111,107,1,0,0,0,111,108,1,0,0,0,112,17,1,0,0,0,113,114,3,
  	12,6,0,114,115,3,6,3,0,115,116,5,6,0,0,116,117,3,20,10,0,117,118,5,7,
  	0,0,118,119,5,1,0,0,119,19,1,0,0,0,120,130,1,0,0,0,121,122,3,12,6,0,122,
  	123,3,6,3,0,123,130,1,0,0,0,124,125,3,12,6,0,125,126,3,6,3,0,126,127,
  	5,10,0,0,127,128,3,22,11,0,128,130,1,0,0,0,129,120,1,0,0,0,129,121,1,
  	0,0,0,129,124,1,0,0,0,130,21,1,0,0,0,131,132,3,12,6,0,132,133,3,6,3,0,
  	133,140,1,0,0,0,134,135,3,12,6,0,135,136,3,6,3,0,136,137,5,10,0,0,137,
  	138,3,22,11,0,138,140,1,0,0,0,139,131,1,0,0,0,139,134,1,0,0,0,140,23,
  	1,0,0,0,141,142,3,6,3,0,142,145,5,6,0,0,143,146,1,0,0,0,144,146,3,26,
  	13,0,145,143,1,0,0,0,145,144,1,0,0,0,146,147,1,0,0,0,147,148,5,7,0,0,
  	148,25,1,0,0,0,149,155,3,50,25,0,150,151,3,50,25,0,151,152,5,10,0,0,152,
  	153,3,26,13,0,153,155,1,0,0,0,154,149,1,0,0,0,154,150,1,0,0,0,155,27,
  	1,0,0,0,156,157,3,30,15,0,157,158,3,28,14,0,158,161,1,0,0,0,159,161,1,
  	0,0,0,160,156,1,0,0,0,160,159,1,0,0,0,161,29,1,0,0,0,162,163,3,32,16,
  	0,163,164,5,1,0,0,164,168,1,0,0,0,165,168,3,42,21,0,166,168,3,44,22,0,
  	167,162,1,0,0,0,167,165,1,0,0,0,167,166,1,0,0,0,168,31,1,0,0,0,169,175,
  	3,40,20,0,170,175,3,34,17,0,171,175,3,36,18,0,172,175,3,38,19,0,173,175,
  	3,24,12,0,174,169,1,0,0,0,174,170,1,0,0,0,174,171,1,0,0,0,174,172,1,0,
  	0,0,174,173,1,0,0,0,175,33,1,0,0,0,176,177,5,11,0,0,177,178,5,6,0,0,178,
  	179,3,6,3,0,179,180,5,7,0,0,180,35,1,0,0,0,181,182,5,12,0,0,182,183,5,
  	6,0,0,183,184,3,50,25,0,184,185,5,7,0,0,185,37,1,0,0,0,186,187,5,13,0,
  	0,187,188,3,50,25,0,188,39,1,0,0,0,189,190,3,6,3,0,190,191,5,3,0,0,191,
  	192,3,50,25,0,192,41,1,0,0,0,193,194,5,14,0,0,194,195,5,6,0,0,195,196,
  	3,54,27,0,196,197,5,7,0,0,197,198,5,8,0,0,198,199,3,28,14,0,199,200,5,
  	9,0,0,200,214,1,0,0,0,201,202,5,14,0,0,202,203,5,6,0,0,203,204,3,54,27,
  	0,204,205,5,7,0,0,205,206,5,8,0,0,206,207,3,28,14,0,207,208,5,9,0,0,208,
  	209,5,15,0,0,209,210,5,8,0,0,210,211,3,28,14,0,211,212,5,9,0,0,212,214,
  	1,0,0,0,213,193,1,0,0,0,213,201,1,0,0,0,214,43,1,0,0,0,215,216,5,16,0,
  	0,216,217,5,6,0,0,217,218,3,54,27,0,218,219,5,7,0,0,219,220,5,8,0,0,220,
  	221,3,28,14,0,221,222,5,9,0,0,222,45,1,0,0,0,223,233,3,6,3,0,224,225,
  	5,6,0,0,225,226,3,50,25,0,226,227,5,7,0,0,227,233,1,0,0,0,228,233,3,48,
  	24,0,229,233,5,28,0,0,230,233,5,29,0,0,231,233,3,24,12,0,232,223,1,0,
  	0,0,232,224,1,0,0,0,232,228,1,0,0,0,232,229,1,0,0,0,232,230,1,0,0,0,232,
  	231,1,0,0,0,233,47,1,0,0,0,234,235,5,17,0,0,235,236,3,50,25,0,236,49,
  	1,0,0,0,237,238,6,25,-1,0,238,239,3,52,26,0,239,246,1,0,0,0,240,241,10,
  	1,0,0,241,242,3,60,30,0,242,243,3,52,26,0,243,245,1,0,0,0,244,240,1,0,
  	0,0,245,248,1,0,0,0,246,244,1,0,0,0,246,247,1,0,0,0,247,51,1,0,0,0,248,
  	246,1,0,0,0,249,250,6,26,-1,0,250,251,3,46,23,0,251,258,1,0,0,0,252,253,
  	10,1,0,0,253,254,3,58,29,0,254,255,3,46,23,0,255,257,1,0,0,0,256,252,
  	1,0,0,0,257,260,1,0,0,0,258,256,1,0,0,0,258,259,1,0,0,0,259,53,1,0,0,
  	0,260,258,1,0,0,0,261,262,3,50,25,0,262,263,3,56,28,0,263,264,3,50,25,
  	0,264,55,1,0,0,0,265,266,7,1,0,0,266,57,1,0,0,0,267,268,7,2,0,0,268,59,
  	1,0,0,0,269,270,7,3,0,0,270,61,1,0,0,0,14,75,81,111,129,139,145,154,160,
  	167,174,213,232,246,258
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  microcParserStaticData = std::move(staticData);
}

}

MicroCParser::MicroCParser(TokenStream *input) : MicroCParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MicroCParser::MicroCParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MicroCParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *microcParserStaticData->atn, microcParserStaticData->decisionToDFA, microcParserStaticData->sharedContextCache, options);
}

MicroCParser::~MicroCParser() {
  delete _interpreter;
}

const atn::ATN& MicroCParser::getATN() const {
  return *microcParserStaticData->atn;
}

std::string MicroCParser::getGrammarFileName() const {
  return "MicroC.g4";
}

const std::vector<std::string>& MicroCParser::getRuleNames() const {
  return microcParserStaticData->ruleNames;
}

const dfa::Vocabulary& MicroCParser::getVocabulary() const {
  return microcParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MicroCParser::getSerializedATN() const {
  return microcParserStaticData->serializedATN;
}


//----------------- ProgramContext ------------------------------------------------------------------

MicroCParser::ProgramContext::ProgramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::DeclsContext* MicroCParser::ProgramContext::decls() {
  return getRuleContext<MicroCParser::DeclsContext>(0);
}

MicroCParser::FunctionsContext* MicroCParser::ProgramContext::functions() {
  return getRuleContext<MicroCParser::FunctionsContext>(0);
}


size_t MicroCParser::ProgramContext::getRuleIndex() const {
  return MicroCParser::RuleProgram;
}

void MicroCParser::ProgramContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProgram(this);
}

void MicroCParser::ProgramContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProgram(this);
}

MicroCParser::ProgramContext* MicroCParser::program() {
  ProgramContext *_localctx = _tracker.createInstance<ProgramContext>(_ctx, getState());
  enterRule(_localctx, 0, MicroCParser::RuleProgram);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(62);
    decls();
    setState(63);
    functions();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DeclsContext ------------------------------------------------------------------

MicroCParser::DeclsContext::DeclsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Var_declContext* MicroCParser::DeclsContext::var_decl() {
  return getRuleContext<MicroCParser::Var_declContext>(0);
}

MicroCParser::DeclsContext* MicroCParser::DeclsContext::decls() {
  return getRuleContext<MicroCParser::DeclsContext>(0);
}

MicroCParser::Str_declContext* MicroCParser::DeclsContext::str_decl() {
  return getRuleContext<MicroCParser::Str_declContext>(0);
}

MicroCParser::ProtoContext* MicroCParser::DeclsContext::proto() {
  return getRuleContext<MicroCParser::ProtoContext>(0);
}


size_t MicroCParser::DeclsContext::getRuleIndex() const {
  return MicroCParser::RuleDecls;
}

void MicroCParser::DeclsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDecls(this);
}

void MicroCParser::DeclsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDecls(this);
}

MicroCParser::DeclsContext* MicroCParser::decls() {
  DeclsContext *_localctx = _tracker.createInstance<DeclsContext>(_ctx, getState());
  enterRule(_localctx, 2, MicroCParser::RuleDecls);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(75);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(65);
      var_decl();
      setState(66);
      decls();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(68);
      str_decl();
      setState(69);
      decls();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);

      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(72);
      proto();
      setState(73);
      decls();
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

//----------------- Var_declsContext ------------------------------------------------------------------

MicroCParser::Var_declsContext::Var_declsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Var_declContext* MicroCParser::Var_declsContext::var_decl() {
  return getRuleContext<MicroCParser::Var_declContext>(0);
}

MicroCParser::Var_declsContext* MicroCParser::Var_declsContext::var_decls() {
  return getRuleContext<MicroCParser::Var_declsContext>(0);
}


size_t MicroCParser::Var_declsContext::getRuleIndex() const {
  return MicroCParser::RuleVar_decls;
}

void MicroCParser::Var_declsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVar_decls(this);
}

void MicroCParser::Var_declsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVar_decls(this);
}

MicroCParser::Var_declsContext* MicroCParser::var_decls() {
  Var_declsContext *_localctx = _tracker.createInstance<Var_declsContext>(_ctx, getState());
  enterRule(_localctx, 4, MicroCParser::RuleVar_decls);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(81);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MicroCParser::T__3:
      case MicroCParser::T__4: {
        enterOuterAlt(_localctx, 1);
        setState(77);
        var_decl();
        setState(78);
        var_decls();
        break;
      }

      case MicroCParser::T__8:
      case MicroCParser::T__10:
      case MicroCParser::T__11:
      case MicroCParser::T__12:
      case MicroCParser::T__13:
      case MicroCParser::T__15:
      case MicroCParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);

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

//----------------- IdentContext ------------------------------------------------------------------

MicroCParser::IdentContext::IdentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MicroCParser::IdentContext::IDENTIFIER() {
  return getToken(MicroCParser::IDENTIFIER, 0);
}


size_t MicroCParser::IdentContext::getRuleIndex() const {
  return MicroCParser::RuleIdent;
}

void MicroCParser::IdentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIdent(this);
}

void MicroCParser::IdentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIdent(this);
}

MicroCParser::IdentContext* MicroCParser::ident() {
  IdentContext *_localctx = _tracker.createInstance<IdentContext>(_ctx, getState());
  enterRule(_localctx, 6, MicroCParser::RuleIdent);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(83);
    match(MicroCParser::IDENTIFIER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Var_declContext ------------------------------------------------------------------

MicroCParser::Var_declContext::Var_declContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_typeContext* MicroCParser::Var_declContext::base_type() {
  return getRuleContext<MicroCParser::Base_typeContext>(0);
}

MicroCParser::IdentContext* MicroCParser::Var_declContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}


size_t MicroCParser::Var_declContext::getRuleIndex() const {
  return MicroCParser::RuleVar_decl;
}

void MicroCParser::Var_declContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVar_decl(this);
}

void MicroCParser::Var_declContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVar_decl(this);
}

MicroCParser::Var_declContext* MicroCParser::var_decl() {
  Var_declContext *_localctx = _tracker.createInstance<Var_declContext>(_ctx, getState());
  enterRule(_localctx, 8, MicroCParser::RuleVar_decl);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(85);
    base_type();
    setState(86);
    ident();
    setState(87);
    match(MicroCParser::T__0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Str_declContext ------------------------------------------------------------------

MicroCParser::Str_declContext::Str_declContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::IdentContext* MicroCParser::Str_declContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

tree::TerminalNode* MicroCParser::Str_declContext::STR_LITERAL() {
  return getToken(MicroCParser::STR_LITERAL, 0);
}


size_t MicroCParser::Str_declContext::getRuleIndex() const {
  return MicroCParser::RuleStr_decl;
}

void MicroCParser::Str_declContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStr_decl(this);
}

void MicroCParser::Str_declContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStr_decl(this);
}

MicroCParser::Str_declContext* MicroCParser::str_decl() {
  Str_declContext *_localctx = _tracker.createInstance<Str_declContext>(_ctx, getState());
  enterRule(_localctx, 10, MicroCParser::RuleStr_decl);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(89);
    match(MicroCParser::T__1);
    setState(90);
    ident();
    setState(91);
    match(MicroCParser::T__2);
    setState(92);
    match(MicroCParser::STR_LITERAL);
    setState(93);
    match(MicroCParser::T__0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Base_typeContext ------------------------------------------------------------------

MicroCParser::Base_typeContext::Base_typeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MicroCParser::Base_typeContext::getRuleIndex() const {
  return MicroCParser::RuleBase_type;
}

void MicroCParser::Base_typeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBase_type(this);
}

void MicroCParser::Base_typeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBase_type(this);
}

MicroCParser::Base_typeContext* MicroCParser::base_type() {
  Base_typeContext *_localctx = _tracker.createInstance<Base_typeContext>(_ctx, getState());
  enterRule(_localctx, 12, MicroCParser::RuleBase_type);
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
    setState(95);
    _la = _input->LA(1);
    if (!(_la == MicroCParser::T__3

    || _la == MicroCParser::T__4)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FunctionContext ------------------------------------------------------------------

MicroCParser::FunctionContext::FunctionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_typeContext* MicroCParser::FunctionContext::base_type() {
  return getRuleContext<MicroCParser::Base_typeContext>(0);
}

MicroCParser::IdentContext* MicroCParser::FunctionContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::ParamContext* MicroCParser::FunctionContext::param() {
  return getRuleContext<MicroCParser::ParamContext>(0);
}

MicroCParser::Var_declsContext* MicroCParser::FunctionContext::var_decls() {
  return getRuleContext<MicroCParser::Var_declsContext>(0);
}

MicroCParser::StatementsContext* MicroCParser::FunctionContext::statements() {
  return getRuleContext<MicroCParser::StatementsContext>(0);
}


size_t MicroCParser::FunctionContext::getRuleIndex() const {
  return MicroCParser::RuleFunction;
}

void MicroCParser::FunctionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunction(this);
}

void MicroCParser::FunctionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunction(this);
}

MicroCParser::FunctionContext* MicroCParser::function() {
  FunctionContext *_localctx = _tracker.createInstance<FunctionContext>(_ctx, getState());
  enterRule(_localctx, 14, MicroCParser::RuleFunction);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(97);
    base_type();
    setState(98);
    ident();
    setState(99);
    match(MicroCParser::T__5);
    setState(100);
    param();
    setState(101);
    match(MicroCParser::T__6);
    setState(102);
    match(MicroCParser::T__7);
    setState(103);
    var_decls();
    setState(104);
    statements();
    setState(105);
    match(MicroCParser::T__8);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FunctionsContext ------------------------------------------------------------------

MicroCParser::FunctionsContext::FunctionsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::FunctionContext* MicroCParser::FunctionsContext::function() {
  return getRuleContext<MicroCParser::FunctionContext>(0);
}

MicroCParser::FunctionsContext* MicroCParser::FunctionsContext::functions() {
  return getRuleContext<MicroCParser::FunctionsContext>(0);
}


size_t MicroCParser::FunctionsContext::getRuleIndex() const {
  return MicroCParser::RuleFunctions;
}

void MicroCParser::FunctionsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunctions(this);
}

void MicroCParser::FunctionsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunctions(this);
}

MicroCParser::FunctionsContext* MicroCParser::functions() {
  FunctionsContext *_localctx = _tracker.createInstance<FunctionsContext>(_ctx, getState());
  enterRule(_localctx, 16, MicroCParser::RuleFunctions);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(111);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 2, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(107);
      function();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(108);
      function();
      setState(109);
      functions();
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

//----------------- ProtoContext ------------------------------------------------------------------

MicroCParser::ProtoContext::ProtoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_typeContext* MicroCParser::ProtoContext::base_type() {
  return getRuleContext<MicroCParser::Base_typeContext>(0);
}

MicroCParser::IdentContext* MicroCParser::ProtoContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::ParamContext* MicroCParser::ProtoContext::param() {
  return getRuleContext<MicroCParser::ParamContext>(0);
}


size_t MicroCParser::ProtoContext::getRuleIndex() const {
  return MicroCParser::RuleProto;
}

void MicroCParser::ProtoContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProto(this);
}

void MicroCParser::ProtoContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProto(this);
}

MicroCParser::ProtoContext* MicroCParser::proto() {
  ProtoContext *_localctx = _tracker.createInstance<ProtoContext>(_ctx, getState());
  enterRule(_localctx, 18, MicroCParser::RuleProto);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(113);
    base_type();
    setState(114);
    ident();
    setState(115);
    match(MicroCParser::T__5);
    setState(116);
    param();
    setState(117);
    match(MicroCParser::T__6);
    setState(118);
    match(MicroCParser::T__0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParamContext ------------------------------------------------------------------

MicroCParser::ParamContext::ParamContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_typeContext* MicroCParser::ParamContext::base_type() {
  return getRuleContext<MicroCParser::Base_typeContext>(0);
}

MicroCParser::IdentContext* MicroCParser::ParamContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::Param2Context* MicroCParser::ParamContext::param2() {
  return getRuleContext<MicroCParser::Param2Context>(0);
}


size_t MicroCParser::ParamContext::getRuleIndex() const {
  return MicroCParser::RuleParam;
}

void MicroCParser::ParamContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParam(this);
}

void MicroCParser::ParamContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParam(this);
}

MicroCParser::ParamContext* MicroCParser::param() {
  ParamContext *_localctx = _tracker.createInstance<ParamContext>(_ctx, getState());
  enterRule(_localctx, 20, MicroCParser::RuleParam);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(129);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);

      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(121);
      base_type();
      setState(122);
      ident();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(124);
      base_type();
      setState(125);
      ident();
      setState(126);
      match(MicroCParser::T__9);
      setState(127);
      param2();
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

//----------------- Param2Context ------------------------------------------------------------------

MicroCParser::Param2Context::Param2Context(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_typeContext* MicroCParser::Param2Context::base_type() {
  return getRuleContext<MicroCParser::Base_typeContext>(0);
}

MicroCParser::IdentContext* MicroCParser::Param2Context::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::Param2Context* MicroCParser::Param2Context::param2() {
  return getRuleContext<MicroCParser::Param2Context>(0);
}


size_t MicroCParser::Param2Context::getRuleIndex() const {
  return MicroCParser::RuleParam2;
}

void MicroCParser::Param2Context::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParam2(this);
}

void MicroCParser::Param2Context::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParam2(this);
}

MicroCParser::Param2Context* MicroCParser::param2() {
  Param2Context *_localctx = _tracker.createInstance<Param2Context>(_ctx, getState());
  enterRule(_localctx, 22, MicroCParser::RuleParam2);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(139);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 4, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(131);
      base_type();
      setState(132);
      ident();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(134);
      base_type();
      setState(135);
      ident();
      setState(136);
      match(MicroCParser::T__9);
      setState(137);
      param2();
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

//----------------- CallsContext ------------------------------------------------------------------

MicroCParser::CallsContext::CallsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::IdentContext* MicroCParser::CallsContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::ExpressionsContext* MicroCParser::CallsContext::expressions() {
  return getRuleContext<MicroCParser::ExpressionsContext>(0);
}


size_t MicroCParser::CallsContext::getRuleIndex() const {
  return MicroCParser::RuleCalls;
}

void MicroCParser::CallsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCalls(this);
}

void MicroCParser::CallsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCalls(this);
}

MicroCParser::CallsContext* MicroCParser::calls() {
  CallsContext *_localctx = _tracker.createInstance<CallsContext>(_ctx, getState());
  enterRule(_localctx, 24, MicroCParser::RuleCalls);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(141);
    ident();
    setState(142);
    match(MicroCParser::T__5);
    setState(145);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MicroCParser::T__6: {
        break;
      }

      case MicroCParser::T__5:
      case MicroCParser::T__16:
      case MicroCParser::IDENTIFIER:
      case MicroCParser::INT_LITERAL:
      case MicroCParser::FLOAT_LITERAL: {
        setState(144);
        expressions();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(147);
    match(MicroCParser::T__6);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressionsContext ------------------------------------------------------------------

MicroCParser::ExpressionsContext::ExpressionsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::ExprContext* MicroCParser::ExpressionsContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}

MicroCParser::ExpressionsContext* MicroCParser::ExpressionsContext::expressions() {
  return getRuleContext<MicroCParser::ExpressionsContext>(0);
}


size_t MicroCParser::ExpressionsContext::getRuleIndex() const {
  return MicroCParser::RuleExpressions;
}

void MicroCParser::ExpressionsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpressions(this);
}

void MicroCParser::ExpressionsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpressions(this);
}

MicroCParser::ExpressionsContext* MicroCParser::expressions() {
  ExpressionsContext *_localctx = _tracker.createInstance<ExpressionsContext>(_ctx, getState());
  enterRule(_localctx, 26, MicroCParser::RuleExpressions);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(154);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 6, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(149);
      expr(0);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(150);
      expr(0);
      setState(151);
      match(MicroCParser::T__9);
      setState(152);
      expressions();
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

//----------------- StatementsContext ------------------------------------------------------------------

MicroCParser::StatementsContext::StatementsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::StatementContext* MicroCParser::StatementsContext::statement() {
  return getRuleContext<MicroCParser::StatementContext>(0);
}

MicroCParser::StatementsContext* MicroCParser::StatementsContext::statements() {
  return getRuleContext<MicroCParser::StatementsContext>(0);
}


size_t MicroCParser::StatementsContext::getRuleIndex() const {
  return MicroCParser::RuleStatements;
}

void MicroCParser::StatementsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatements(this);
}

void MicroCParser::StatementsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatements(this);
}

MicroCParser::StatementsContext* MicroCParser::statements() {
  StatementsContext *_localctx = _tracker.createInstance<StatementsContext>(_ctx, getState());
  enterRule(_localctx, 28, MicroCParser::RuleStatements);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(160);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MicroCParser::T__10:
      case MicroCParser::T__11:
      case MicroCParser::T__12:
      case MicroCParser::T__13:
      case MicroCParser::T__15:
      case MicroCParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 1);
        setState(156);
        statement();
        setState(157);
        statements();
        break;
      }

      case MicroCParser::T__8: {
        enterOuterAlt(_localctx, 2);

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

//----------------- StatementContext ------------------------------------------------------------------

MicroCParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Base_stmtContext* MicroCParser::StatementContext::base_stmt() {
  return getRuleContext<MicroCParser::Base_stmtContext>(0);
}

MicroCParser::If_stmtContext* MicroCParser::StatementContext::if_stmt() {
  return getRuleContext<MicroCParser::If_stmtContext>(0);
}

MicroCParser::While_stmtContext* MicroCParser::StatementContext::while_stmt() {
  return getRuleContext<MicroCParser::While_stmtContext>(0);
}


size_t MicroCParser::StatementContext::getRuleIndex() const {
  return MicroCParser::RuleStatement;
}

void MicroCParser::StatementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatement(this);
}

void MicroCParser::StatementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatement(this);
}

MicroCParser::StatementContext* MicroCParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 30, MicroCParser::RuleStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(167);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MicroCParser::T__10:
      case MicroCParser::T__11:
      case MicroCParser::T__12:
      case MicroCParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 1);
        setState(162);
        base_stmt();
        setState(163);
        match(MicroCParser::T__0);
        break;
      }

      case MicroCParser::T__13: {
        enterOuterAlt(_localctx, 2);
        setState(165);
        if_stmt();
        break;
      }

      case MicroCParser::T__15: {
        enterOuterAlt(_localctx, 3);
        setState(166);
        while_stmt();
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

//----------------- Base_stmtContext ------------------------------------------------------------------

MicroCParser::Base_stmtContext::Base_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::Assign_stmtContext* MicroCParser::Base_stmtContext::assign_stmt() {
  return getRuleContext<MicroCParser::Assign_stmtContext>(0);
}

MicroCParser::Read_stmtContext* MicroCParser::Base_stmtContext::read_stmt() {
  return getRuleContext<MicroCParser::Read_stmtContext>(0);
}

MicroCParser::Print_stmtContext* MicroCParser::Base_stmtContext::print_stmt() {
  return getRuleContext<MicroCParser::Print_stmtContext>(0);
}

MicroCParser::Return_stmtContext* MicroCParser::Base_stmtContext::return_stmt() {
  return getRuleContext<MicroCParser::Return_stmtContext>(0);
}

MicroCParser::CallsContext* MicroCParser::Base_stmtContext::calls() {
  return getRuleContext<MicroCParser::CallsContext>(0);
}


size_t MicroCParser::Base_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleBase_stmt;
}

void MicroCParser::Base_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBase_stmt(this);
}

void MicroCParser::Base_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBase_stmt(this);
}

MicroCParser::Base_stmtContext* MicroCParser::base_stmt() {
  Base_stmtContext *_localctx = _tracker.createInstance<Base_stmtContext>(_ctx, getState());
  enterRule(_localctx, 32, MicroCParser::RuleBase_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(174);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 9, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(169);
      assign_stmt();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(170);
      read_stmt();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(171);
      print_stmt();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(172);
      return_stmt();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(173);
      calls();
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

//----------------- Read_stmtContext ------------------------------------------------------------------

MicroCParser::Read_stmtContext::Read_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::IdentContext* MicroCParser::Read_stmtContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}


size_t MicroCParser::Read_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleRead_stmt;
}

void MicroCParser::Read_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRead_stmt(this);
}

void MicroCParser::Read_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRead_stmt(this);
}

MicroCParser::Read_stmtContext* MicroCParser::read_stmt() {
  Read_stmtContext *_localctx = _tracker.createInstance<Read_stmtContext>(_ctx, getState());
  enterRule(_localctx, 34, MicroCParser::RuleRead_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(176);
    match(MicroCParser::T__10);
    setState(177);
    match(MicroCParser::T__5);
    setState(178);
    ident();
    setState(179);
    match(MicroCParser::T__6);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Print_stmtContext ------------------------------------------------------------------

MicroCParser::Print_stmtContext::Print_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::ExprContext* MicroCParser::Print_stmtContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}


size_t MicroCParser::Print_stmtContext::getRuleIndex() const {
  return MicroCParser::RulePrint_stmt;
}

void MicroCParser::Print_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrint_stmt(this);
}

void MicroCParser::Print_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrint_stmt(this);
}

MicroCParser::Print_stmtContext* MicroCParser::print_stmt() {
  Print_stmtContext *_localctx = _tracker.createInstance<Print_stmtContext>(_ctx, getState());
  enterRule(_localctx, 36, MicroCParser::RulePrint_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(181);
    match(MicroCParser::T__11);
    setState(182);
    match(MicroCParser::T__5);
    setState(183);
    expr(0);
    setState(184);
    match(MicroCParser::T__6);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Return_stmtContext ------------------------------------------------------------------

MicroCParser::Return_stmtContext::Return_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::ExprContext* MicroCParser::Return_stmtContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}


size_t MicroCParser::Return_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleReturn_stmt;
}

void MicroCParser::Return_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReturn_stmt(this);
}

void MicroCParser::Return_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReturn_stmt(this);
}

MicroCParser::Return_stmtContext* MicroCParser::return_stmt() {
  Return_stmtContext *_localctx = _tracker.createInstance<Return_stmtContext>(_ctx, getState());
  enterRule(_localctx, 38, MicroCParser::RuleReturn_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(186);
    match(MicroCParser::T__12);
    setState(187);
    expr(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Assign_stmtContext ------------------------------------------------------------------

MicroCParser::Assign_stmtContext::Assign_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::IdentContext* MicroCParser::Assign_stmtContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::ExprContext* MicroCParser::Assign_stmtContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}


size_t MicroCParser::Assign_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleAssign_stmt;
}

void MicroCParser::Assign_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAssign_stmt(this);
}

void MicroCParser::Assign_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAssign_stmt(this);
}

MicroCParser::Assign_stmtContext* MicroCParser::assign_stmt() {
  Assign_stmtContext *_localctx = _tracker.createInstance<Assign_stmtContext>(_ctx, getState());
  enterRule(_localctx, 40, MicroCParser::RuleAssign_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(189);
    ident();
    setState(190);
    match(MicroCParser::T__2);
    setState(191);
    expr(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- If_stmtContext ------------------------------------------------------------------

MicroCParser::If_stmtContext::If_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::CondContext* MicroCParser::If_stmtContext::cond() {
  return getRuleContext<MicroCParser::CondContext>(0);
}

std::vector<MicroCParser::StatementsContext *> MicroCParser::If_stmtContext::statements() {
  return getRuleContexts<MicroCParser::StatementsContext>();
}

MicroCParser::StatementsContext* MicroCParser::If_stmtContext::statements(size_t i) {
  return getRuleContext<MicroCParser::StatementsContext>(i);
}


size_t MicroCParser::If_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleIf_stmt;
}

void MicroCParser::If_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIf_stmt(this);
}

void MicroCParser::If_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIf_stmt(this);
}

MicroCParser::If_stmtContext* MicroCParser::if_stmt() {
  If_stmtContext *_localctx = _tracker.createInstance<If_stmtContext>(_ctx, getState());
  enterRule(_localctx, 42, MicroCParser::RuleIf_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(213);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 10, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(193);
      match(MicroCParser::T__13);
      setState(194);
      match(MicroCParser::T__5);
      setState(195);
      cond();
      setState(196);
      match(MicroCParser::T__6);
      setState(197);
      match(MicroCParser::T__7);
      setState(198);
      statements();
      setState(199);
      match(MicroCParser::T__8);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(201);
      match(MicroCParser::T__13);
      setState(202);
      match(MicroCParser::T__5);
      setState(203);
      cond();
      setState(204);
      match(MicroCParser::T__6);
      setState(205);
      match(MicroCParser::T__7);
      setState(206);
      statements();
      setState(207);
      match(MicroCParser::T__8);
      setState(208);
      match(MicroCParser::T__14);
      setState(209);
      match(MicroCParser::T__7);
      setState(210);
      statements();
      setState(211);
      match(MicroCParser::T__8);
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

//----------------- While_stmtContext ------------------------------------------------------------------

MicroCParser::While_stmtContext::While_stmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::CondContext* MicroCParser::While_stmtContext::cond() {
  return getRuleContext<MicroCParser::CondContext>(0);
}

MicroCParser::StatementsContext* MicroCParser::While_stmtContext::statements() {
  return getRuleContext<MicroCParser::StatementsContext>(0);
}


size_t MicroCParser::While_stmtContext::getRuleIndex() const {
  return MicroCParser::RuleWhile_stmt;
}

void MicroCParser::While_stmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterWhile_stmt(this);
}

void MicroCParser::While_stmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitWhile_stmt(this);
}

MicroCParser::While_stmtContext* MicroCParser::while_stmt() {
  While_stmtContext *_localctx = _tracker.createInstance<While_stmtContext>(_ctx, getState());
  enterRule(_localctx, 44, MicroCParser::RuleWhile_stmt);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(215);
    match(MicroCParser::T__15);
    setState(216);
    match(MicroCParser::T__5);
    setState(217);
    cond();
    setState(218);
    match(MicroCParser::T__6);
    setState(219);
    match(MicroCParser::T__7);
    setState(220);
    statements();
    setState(221);
    match(MicroCParser::T__8);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PrimaryContext ------------------------------------------------------------------

MicroCParser::PrimaryContext::PrimaryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::IdentContext* MicroCParser::PrimaryContext::ident() {
  return getRuleContext<MicroCParser::IdentContext>(0);
}

MicroCParser::ExprContext* MicroCParser::PrimaryContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}

MicroCParser::Unaryminus_exprContext* MicroCParser::PrimaryContext::unaryminus_expr() {
  return getRuleContext<MicroCParser::Unaryminus_exprContext>(0);
}

tree::TerminalNode* MicroCParser::PrimaryContext::INT_LITERAL() {
  return getToken(MicroCParser::INT_LITERAL, 0);
}

tree::TerminalNode* MicroCParser::PrimaryContext::FLOAT_LITERAL() {
  return getToken(MicroCParser::FLOAT_LITERAL, 0);
}

MicroCParser::CallsContext* MicroCParser::PrimaryContext::calls() {
  return getRuleContext<MicroCParser::CallsContext>(0);
}


size_t MicroCParser::PrimaryContext::getRuleIndex() const {
  return MicroCParser::RulePrimary;
}

void MicroCParser::PrimaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrimary(this);
}

void MicroCParser::PrimaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrimary(this);
}

MicroCParser::PrimaryContext* MicroCParser::primary() {
  PrimaryContext *_localctx = _tracker.createInstance<PrimaryContext>(_ctx, getState());
  enterRule(_localctx, 46, MicroCParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(232);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(223);
      ident();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(224);
      match(MicroCParser::T__5);
      setState(225);
      expr(0);
      setState(226);
      match(MicroCParser::T__6);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(228);
      unaryminus_expr();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(229);
      match(MicroCParser::INT_LITERAL);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(230);
      match(MicroCParser::FLOAT_LITERAL);
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(231);
      calls();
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

//----------------- Unaryminus_exprContext ------------------------------------------------------------------

MicroCParser::Unaryminus_exprContext::Unaryminus_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::ExprContext* MicroCParser::Unaryminus_exprContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}


size_t MicroCParser::Unaryminus_exprContext::getRuleIndex() const {
  return MicroCParser::RuleUnaryminus_expr;
}

void MicroCParser::Unaryminus_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUnaryminus_expr(this);
}

void MicroCParser::Unaryminus_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUnaryminus_expr(this);
}

MicroCParser::Unaryminus_exprContext* MicroCParser::unaryminus_expr() {
  Unaryminus_exprContext *_localctx = _tracker.createInstance<Unaryminus_exprContext>(_ctx, getState());
  enterRule(_localctx, 48, MicroCParser::RuleUnaryminus_expr);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(234);
    match(MicroCParser::T__16);
    setState(235);
    expr(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExprContext ------------------------------------------------------------------

MicroCParser::ExprContext::ExprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::TermContext* MicroCParser::ExprContext::term() {
  return getRuleContext<MicroCParser::TermContext>(0);
}

MicroCParser::ExprContext* MicroCParser::ExprContext::expr() {
  return getRuleContext<MicroCParser::ExprContext>(0);
}

MicroCParser::AddopContext* MicroCParser::ExprContext::addop() {
  return getRuleContext<MicroCParser::AddopContext>(0);
}


size_t MicroCParser::ExprContext::getRuleIndex() const {
  return MicroCParser::RuleExpr;
}

void MicroCParser::ExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpr(this);
}

void MicroCParser::ExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpr(this);
}


MicroCParser::ExprContext* MicroCParser::expr() {
   return expr(0);
}

MicroCParser::ExprContext* MicroCParser::expr(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  MicroCParser::ExprContext *_localctx = _tracker.createInstance<ExprContext>(_ctx, parentState);
  MicroCParser::ExprContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 50;
  enterRecursionRule(_localctx, 50, MicroCParser::RuleExpr, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(238);
    term(0);
    _ctx->stop = _input->LT(-1);
    setState(246);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<ExprContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleExpr);
        setState(240);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(241);
        addop();
        setState(242);
        term(0); 
      }
      setState(248);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- TermContext ------------------------------------------------------------------

MicroCParser::TermContext::TermContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MicroCParser::PrimaryContext* MicroCParser::TermContext::primary() {
  return getRuleContext<MicroCParser::PrimaryContext>(0);
}

MicroCParser::TermContext* MicroCParser::TermContext::term() {
  return getRuleContext<MicroCParser::TermContext>(0);
}

MicroCParser::MulopContext* MicroCParser::TermContext::mulop() {
  return getRuleContext<MicroCParser::MulopContext>(0);
}


size_t MicroCParser::TermContext::getRuleIndex() const {
  return MicroCParser::RuleTerm;
}

void MicroCParser::TermContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTerm(this);
}

void MicroCParser::TermContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTerm(this);
}


MicroCParser::TermContext* MicroCParser::term() {
   return term(0);
}

MicroCParser::TermContext* MicroCParser::term(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  MicroCParser::TermContext *_localctx = _tracker.createInstance<TermContext>(_ctx, parentState);
  MicroCParser::TermContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 52;
  enterRecursionRule(_localctx, 52, MicroCParser::RuleTerm, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(250);
    primary();
    _ctx->stop = _input->LT(-1);
    setState(258);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<TermContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleTerm);
        setState(252);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(253);
        mulop();
        setState(254);
        primary(); 
      }
      setState(260);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- CondContext ------------------------------------------------------------------

MicroCParser::CondContext::CondContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<MicroCParser::ExprContext *> MicroCParser::CondContext::expr() {
  return getRuleContexts<MicroCParser::ExprContext>();
}

MicroCParser::ExprContext* MicroCParser::CondContext::expr(size_t i) {
  return getRuleContext<MicroCParser::ExprContext>(i);
}

MicroCParser::CmpopContext* MicroCParser::CondContext::cmpop() {
  return getRuleContext<MicroCParser::CmpopContext>(0);
}


size_t MicroCParser::CondContext::getRuleIndex() const {
  return MicroCParser::RuleCond;
}

void MicroCParser::CondContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCond(this);
}

void MicroCParser::CondContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCond(this);
}

MicroCParser::CondContext* MicroCParser::cond() {
  CondContext *_localctx = _tracker.createInstance<CondContext>(_ctx, getState());
  enterRule(_localctx, 54, MicroCParser::RuleCond);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(261);
    expr(0);
    setState(262);
    cmpop();
    setState(263);
    expr(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CmpopContext ------------------------------------------------------------------

MicroCParser::CmpopContext::CmpopContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MicroCParser::CmpopContext::getRuleIndex() const {
  return MicroCParser::RuleCmpop;
}

void MicroCParser::CmpopContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCmpop(this);
}

void MicroCParser::CmpopContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCmpop(this);
}

MicroCParser::CmpopContext* MicroCParser::cmpop() {
  CmpopContext *_localctx = _tracker.createInstance<CmpopContext>(_ctx, getState());
  enterRule(_localctx, 56, MicroCParser::RuleCmpop);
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
    setState(265);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 16515072) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MulopContext ------------------------------------------------------------------

MicroCParser::MulopContext::MulopContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MicroCParser::MulopContext::getRuleIndex() const {
  return MicroCParser::RuleMulop;
}

void MicroCParser::MulopContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMulop(this);
}

void MicroCParser::MulopContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMulop(this);
}

MicroCParser::MulopContext* MicroCParser::mulop() {
  MulopContext *_localctx = _tracker.createInstance<MulopContext>(_ctx, getState());
  enterRule(_localctx, 58, MicroCParser::RuleMulop);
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
    setState(267);
    _la = _input->LA(1);
    if (!(_la == MicroCParser::T__23

    || _la == MicroCParser::T__24)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AddopContext ------------------------------------------------------------------

MicroCParser::AddopContext::AddopContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MicroCParser::AddopContext::getRuleIndex() const {
  return MicroCParser::RuleAddop;
}

void MicroCParser::AddopContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAddop(this);
}

void MicroCParser::AddopContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<MicroCListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAddop(this);
}

MicroCParser::AddopContext* MicroCParser::addop() {
  AddopContext *_localctx = _tracker.createInstance<AddopContext>(_ctx, getState());
  enterRule(_localctx, 60, MicroCParser::RuleAddop);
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
    setState(269);
    _la = _input->LA(1);
    if (!(_la == MicroCParser::T__16

    || _la == MicroCParser::T__25)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

bool MicroCParser::sempred(RuleContext *context, size_t ruleIndex, size_t predicateIndex) {
  switch (ruleIndex) {
    case 25: return exprSempred(antlrcpp::downCast<ExprContext *>(context), predicateIndex);
    case 26: return termSempred(antlrcpp::downCast<TermContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool MicroCParser::exprSempred(ExprContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

bool MicroCParser::termSempred(TermContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 1: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

void MicroCParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  microcParserInitialize();
#else
  ::antlr4::internal::call_once(microcParserOnceFlag, microcParserInitialize);
#endif
}
