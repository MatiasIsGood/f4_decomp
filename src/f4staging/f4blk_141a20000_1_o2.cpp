// src/f4staging/f4blk_141a20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a210c0
namespace f4m_141a210c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75(void*);
};

void FUN_141a1ec80(void*);
Object2* FUN_141a1ecf0(void*);
int FUN_141a1ed10(void*, Object2*);
void FUN_141a20030(void*, const char*);
void FUN_141a21c80(void*);
void FUN_141a22070(void*, int, int, int);

void FUN_141a210c0(Object* apArg1)
{
    Object2* result = (Object2*)FUN_141a1ecf0(apArg1->m18);
    if (result->m0 != 0x28)
    {
        if (result->m0 != 0x400022)
        {
            FUN_141a20030(apArg1, "unexpected symbol");
            return;
        }
        apArg1->m20->vf75(result->m8);
        FUN_141a1ec80(apArg1->m18);
        return;
    }
    int result3 = FUN_141a1ed10(apArg1->m18, result);
    FUN_141a1ec80(apArg1->m18);
    apArg1->m20->vf73();
    FUN_141a21c80(apArg1);
    apArg1->m20->vf74();
    FUN_141a22070(apArg1, 0x28, 0x28 + 1, result3);
}
}   // namespace f4m_141a210c0

// @f4 0x141a21180
namespace f4m_141a21180 {
struct Vtbl_141a21180
{
    uint8_t unk00[0x260];
    void (*unk260)(void* self);
    void (*unk268)(void* self, void* arg);
};

struct Self_141a21180
{
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

void FUN_141a1ec80(void* p);
void* FUN_141a1ecf0(void* p);
void FUN_141a22030(Self_141a21180* self, int flags);

void FUN_141a21180(Self_141a21180* self)
{
    void* handle = self->unk20;
    (*(Vtbl_141a21180**)handle)->unk260(handle);

    FUN_141a1ec80(self->unk18);

    FUN_141a22030(self, 0x400022);

    void* handle2 = self->unk20;
    Vtbl_141a21180* vtbl = *(Vtbl_141a21180**)handle2;
    void* result = FUN_141a1ecf0(self->unk18);
    vtbl->unk268(handle2, *(void**)((uint8_t*)result + 8));

    FUN_141a1ec80(self->unk18);
}
}   // namespace f4m_141a21180

// @f4 0x141a211f0
namespace f4m_141a211f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
    Object2* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
};

extern "C" int FUN_141a1ed10(void*);
extern "C" void FUN_141a1ec80(void*);
extern "C" void FUN_141a21c80(void*);
extern "C" void FUN_141a22070(void*, int, int, int);

void FUN_141a211f0(Object* apArg1)
{
    Object* __restrict parser = apArg1;
    unsigned int lineNumber = FUN_141a1ed10((&parser->m18)[0]);
    FUN_141a1ec80(parser->m18);
    parser->m20->vf78();
    FUN_141a21c80(parser);
    parser->m20->vf79();
    FUN_141a22070(parser, 0x5b, 0x5d, lineNumber);
}
}   // namespace f4m_141a211f0

// @f4 0x141a21260
namespace f4m_141a21260 {
// src: PC_PDB_2019 0x141a21260
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; char pad[0x5c]; unsigned int m_prevLine; };
}
}
extern "C" hkbInternal::hks::Token* FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void s80();
    virtual void s81(unsigned int line);
    virtual void s82();
    virtual void s83();
    virtual void s84(void* name);
    virtual void s85();
    virtual void s86();
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFunctionArguments();
    void parseConstructor();
    unsigned int parseExpressionList();
    void checkExectedClosing(int a, int b, unsigned int line);
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseFunctionArguments()
{
    unsigned int line = m_lexer->getLineNumber();
    m_acceptor->s80();
    CompilerLexer* lx = m_lexer;
    Token* t = FUN_141a1ecf0(lx);
    int type = t->type;
    switch (type) {
    case 0x28:
        if (lx->getLineNumber() != lx->m_prevLine)
            signalError("ambiguous syntax (function call x new statement)");
        m_lexer->readToken();
        if (FUN_141a1ecf0(m_lexer)->type == 0x29) {
            m_acceptor->s82();
        } else {
            m_acceptor->s85();
            parseExpressionList();
            m_acceptor->s86();
        }
        checkExectedClosing(0x28, 0x29, line);
        break;
    case 0x7b:
        m_acceptor->s83();
        parseConstructor();
        break;
    case 0x400023:
        m_acceptor->s84(t->value);
        m_lexer->readToken();
        break;
    default:
        signalError("function arguments expected");
        break;
    }
    m_acceptor->s81(line);
}
}
}
}   // namespace f4m_141a21260

// @f4 0x141a21390
namespace f4m_141a21390 {
struct TokenStream_141a21390;

struct Token_141a21390 {
    int type;                          
};

struct Local_141a21390 {
    uint64_t unk00;                    
};

struct State_141a21390 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8(uint32_t count);
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8(int value);
};

struct Parser_141a21390 {
    uint8_t unk00[0x18];               
    TokenStream_141a21390* token;      
    State_141a21390* state;            
    uint32_t varCount;                 
};
void* FUN_141a1ecf0(void*);
void FUN_141a1ec80(void*);
void FUN_141a21760(Parser_141a21390* parser, Local_141a21390* local);
void FUN_141a20030(void*, const char*);
void FUN_141a22000(void*, int);
int FUN_141a20ae0(Parser_141a21390* parser);

void FUN_141a21390(Parser_141a21390* parser, uint32_t count)
{
    parser->state->unk3d0();
    if (reinterpret_cast<Token_141a21390*>(FUN_141a1ecf0(parser->token))->type == 0x2c) {
        FUN_141a1ec80(parser->token);
        parser->state->unk3e0();
        Local_141a21390 local;
        FUN_141a21760(parser, &local);
        if (parser->varCount + count > 0x80)
            FUN_141a20030(parser, "too many variables in an assignment");
        parser->state->unk3e8();
        FUN_141a21390(parser, count + 1);
    } else {
        parser->state->unk3f0();
        FUN_141a22000(parser, 0x3d);
        int value = FUN_141a20ae0(parser);
        parser->state->unk3f8(value);
    }
    parser->state->unk3d8(count);
}
}   // namespace f4m_141a21390

// @f4 0x141a21470
namespace f4m_141a21470 {
// src: PC_PDB_2019 0x141a21470
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void BeginStatementExpr();
  virtual int EndStatementExpr();
  virtual void FunctionCallStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void FUN_141a21760(Parser* p, int& isCall);
void FUN_141a21390(Parser* p, unsigned int n);
int FUN_141a21470(Parser* self)
{
  self->m_acceptor->BeginStatementExpr();
  bool isAssign;
  {
    int isCall = 0;
    FUN_141a21760(self, isCall);
    isAssign = (isCall == 0);
  }
  if (isAssign) {
    FUN_141a21390(self, 1);
    return self->m_acceptor->EndStatementExpr();
  }
  self->m_acceptor->FunctionCallStatement();
  return self->m_acceptor->EndStatementExpr();
}
}   // namespace f4m_141a21470

// @f4 0x141a214f0
namespace f4m_141a214f0 {
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual slots of the stand-in types; gaps named by their offset)
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    struct Method;
    class InternString;
    class CompilerStateInterface;
}}

// src: PDB 1.10.155 (static members, the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;

        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods operator=, parameter names, members at their offsets, the size, 0x20)
namespace hkbInternal { namespace hks
{
    class HksCharacterBuffer
    {
    public:
        HksCharacterBuffer(hkbInternal::lua_State* s, unsigned __int64 initSize);
        ~HksCharacterBuffer();
        void operator=(const hkbInternal::hks::HksCharacterBuffer&);

        hkbInternal::lua_State* const m_state;
        char* m_buffer;
        unsigned __int64 m_bufferSize;
        unsigned __int64 m_dataLen;
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods char*, operator=, parameter names, members at their offsets, the size, 0x30)
namespace hkbInternal { namespace hks
{
    class CompilerReader
    {
    public:
        enum StreamState;

        CompilerReader(hkbInternal::lua_State* s, const char* (* reader)(hkbInternal::lua_State*, void*, unsigned __int64*), void* udata);
        ~CompilerReader();
        void operator=(const hkbInternal::hks::CompilerReader&);

        hkbInternal::lua_State* const m_state;
        const char* (* const m_reader)(hkbInternal::lua_State*, void*, unsigned __int64*);
        void* const m_userData;
        unsigned __int64 m_bytesRemaining;
        const char* m_bufferPos;
        hkbInternal::hks::CompilerReader::StreamState m_streamState;
        char m_currentByte;
        char m_lastByte;
    };
}}

// src: PDB 1.10.155 (the constructors, parameter names, the members used, at their offsets, the size, 0x10, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerToken
    {
    public:
        CompilerToken(int id, unsigned __int64 literal);
        CompilerToken(int id, float number);
        CompilerToken(int tokId);
        CompilerToken(hkbInternal::lua_State* s, int tokenId, const hkbInternal::hks::HksCharacterBuffer& buffer);
        CompilerToken(char n);
        CompilerToken();

        int m_id;
        unsigned char unknown004[0x4];
        union
        {
            float m_number;
            hkbInternal::hks::InternString* m_string;
            unsigned __int64 m_literalInt;
        };
    };
}}

// src: PDB 1.10.155 (base, the constructor, methods getCurrentToken, getLineNumber, readToken, parameter names, the members used, at their offsets, static members, the size, 0x98)
namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        enum TextModes;

        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        // CompilerLexer::getCurrentToken (src: PDB 1.10.155): the shared map has no name at this address.
        const hkbInternal::hks::CompilerToken& FUN_141a1ecf0() const;
        unsigned int getLineNumber() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::HksCharacterBuffer m_currentBuffer;
        hkbInternal::hks::CompilerReader m_reader;
        unsigned int m_lineNumber;
        unsigned int m_lastLineNumber;
        hkbInternal::hks::CompilerToken m_curToken;
        hkbInternal::hks::CompilerToken m_nextToken;
        const char* const m_sourceName;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        char m_localeDecPoint;
        hkbInternal::hks::CompilerLexer::TextModes m_textMode;
    };
}}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 147 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace hkbInternal { namespace hks
{
    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
        virtual void onParseStart() = 0;
        virtual void onParseEnd() = 0;
        virtual void onEnterBlock(const int) = 0;
        virtual void onLeaveBlock() = 0;
        virtual void onIfBranch() = 0;
        virtual void onIfThenStart() = 0;
        virtual void onIfThenEnd() = 0;
        virtual void onIfStart() = 0;
        virtual void onElseifStart() = 0;
        virtual void onElseStart() = 0;
        virtual void onElseEnd() = 0;
        virtual void onIfEnd() = 0;
        virtual void onWhileStart() = 0;
        virtual void onWhileEnd() = 0;
        virtual void onWhileConditionStart() = 0;
        virtual void onWhileConditionEnd() = 0;
        virtual void onWhileBodyStart() = 0;
        virtual void onWhileBodyEnd() = 0;
        virtual void onForStart() = 0;
        virtual void onForEnd() = 0;
        virtual void onForBody() = 0;
        virtual void onForBodyStart() = 0;
        virtual void onForBodyEnd() = 0;
        virtual void onForNumericStart(const unsigned int) = 0;
        virtual void onForNumericEnd() = 0;
        virtual void onForNumericIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForNumericInitValueStart() = 0;
        virtual void onForNumericInitValueEnd() = 0;
        virtual void onForNumericLimitValueStart() = 0;
        virtual void onForNumericLimitValueEnd() = 0;
        virtual void onForNumericStepValueStart() = 0;
        virtual void onForNumericStepValueEnd() = 0;
        virtual void onForNumericDefaultStep() = 0;
        virtual void onForListStart() = 0;
        virtual void onForListEnd() = 0;
        virtual void onForListIteratorsStart() = 0;
        virtual void onForListIteratorsEnd() = 0;
        virtual void onForListIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForListIterSourceStart() = 0;
        virtual void onForListIterSourceEnd(const unsigned int) = 0;
        virtual void onRepeatStart() = 0;
        virtual void onRepeatEnd() = 0;
        virtual void onRepeatBodyStart() = 0;
        virtual void onRepeatBodyEnd() = 0;
        virtual void onRepeatConditionalStart() = 0;
        virtual void onRepeatConditionalEnd() = 0;
        virtual void onFunctionStart() = 0;
        virtual void onFunctionEnd(const unsigned int) = 0;
        virtual void onFunctionFirstName(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNameField(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArglistStart() = 0;
        virtual void onFunctionArglistEnd() = 0;
        virtual void onFunctionParam(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamVararg() = 0;
        virtual void onFunctionArglistEmpty() = 0;
        virtual void onFunctionBodyStart() = 0;
        virtual void onFunctionBodyEnd() = 0;
        virtual void onFunctionCall() = 0;
        virtual void onLocalFunctionStart() = 0;
        virtual void onLocalFunctionName(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalFunctionEnd() = 0;
        virtual void onLocalDefStart() = 0;
        virtual void onLocalDefEnd() = 0;
        virtual void onLocalDefined(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefAssignmentStart() = 0;
        virtual void onLocalDefAssignmentEnd(const unsigned int) = 0;
        virtual void onLocalDefNoAssignment() = 0;
        virtual void onReturnEmpty() = 0;
        virtual void onReturnListStart() = 0;
        virtual void onReturnListEnd(const unsigned int) = 0;
        virtual void onBreak() = 0;
        virtual void onPrefixSubExpressionStart() = 0;
        virtual void onPrefixSubExpressionEnd() = 0;
        virtual void onPrefixIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onFieldSeparator() = 0;
        virtual void onField(hkbInternal::hks::InternString*) = 0;
        virtual void onIndexStart() = 0;
        virtual void onIndexEnd() = 0;
        virtual void onFunctionArgumentsStart() = 0;
        virtual void onFunctionArgumentsEnd(const unsigned int) = 0;
        virtual void onFunctionArgumentsEmpty() = 0;
        virtual void onFunctionArgumentsTable() = 0;
        virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArgumentsListStart() = 0;
        virtual void onFunctionArgumentsListEnd() = 0;
        virtual void onFunctionBodystatStart(const int, const unsigned int) = 0;
        virtual void onFunctionBodystatEnd() = 0;
        virtual void onFunctionNameParsed() = 0;
        virtual void onConstructorStart() = 0;
        virtual void onConstructorEnd() = 0;
        virtual void onConstructorNextField() = 0;
        virtual void onConstructorListFieldStart() = 0;
        virtual void onConstructorListFieldEnd() = 0;
        virtual void onRecordFieldStart() = 0;
        virtual void onRecordFieldEnd() = 0;
        virtual void onRecordFieldIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onRecordFieldAssignment() = 0;
        virtual void onExpressionStart() = 0;
        virtual void onExpressionEnd() = 0;
        virtual void onExpressionNumber(const float) = 0;
        virtual void onExpressionString(hkbInternal::hks::InternString*) = 0;
        virtual void onExpressionIntLiteral(const unsigned __int64, const int) = 0;
        virtual void onExpressionNil() = 0;
        virtual void onExpressionTrue() = 0;
        virtual void onExpressionFalse() = 0;
        virtual void onExpressionDots() = 0;
        virtual void onExpressionListNext() = 0;
        virtual void onSingleExpressionStart() = 0;
        virtual void onSingleExpressionEnd() = 0;
        virtual void onSubexpressionStart() = 0;
        virtual void onUnaryOperatorStart(const unsigned int) = 0;
        virtual void onUnaryOperatorEnd(const unsigned int) = 0;
        virtual void onInfixOperatorStart(const unsigned int) = 0;
        virtual void onInfixOperatorEnd(const unsigned int) = 0;
        virtual void onSubexpressionEnd() = 0;
        virtual void onExpressionIndexStart() = 0;
        virtual void onExpressionIndexEnd() = 0;
        virtual void onPrimaryExpressionStart() = 0;
        virtual void onPrimaryExpressionEnd() = 0;
        virtual void onSelfCall(hkbInternal::hks::InternString*) = 0;
        virtual void onAssignmentStart(const unsigned int) = 0;
        virtual void onAssignmentEnd(const unsigned int) = 0;
        virtual void onAssignmentNextStart() = 0;
        virtual void onAssignmentNextEnd() = 0;
        virtual void onAssignmentBodyStart() = 0;
        virtual void onAssignmentBodyEnd(const unsigned int) = 0;
        virtual void onStatementStart() = 0;
        virtual void onStatementEnd() = 0;
        virtual void onSimpleStatementStart() = 0;
        virtual void onSimpleStatementEnd() = 0;
        virtual void onSimpleStatementFuncall() = 0;
        virtual void onConditionalStart() = 0;
        virtual void onConditionalEnd() = 0;
        virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onForListIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefinedTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstruct(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructBacktable() = 0;
        virtual void onDefstructMetaslot(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructDefSlot(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructEnd() = 0;
        virtual void onMkStructStart(hkbInternal::hks::InternString*) = 0;
        virtual void onMkStructEnd() = 0;
        virtual hkbInternal::hks::Method* getCompiledFunction() = 0;
        virtual hkbInternal::hks::CompilerStateInterface* setStateInterface(hkbInternal::hks::CompilerStateInterface*) = 0;
    };
}}

// src: PDB 1.10.155 (bases, the destructor, the constructor, methods operator=, parseConstructor, parseFunctionBody, parsePrimaryExpression, parseSimpleExpression, parseStructConstructor, parameter names, the members used, at their offsets, static members, the size, 0x38, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

    protected:
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void parseStructConstructor();
        void parseSimpleExpression();
        void parsePrimaryExpression(int& isExpressionCall);
        void parseConstructor();

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}


namespace hkbInternal { namespace hks
{
    // src: PC_PDB_2019 0x141a214f0
    void Parser::parseSimpleExpression()
    {
        const CompilerToken& token = m_lexer->FUN_141a1ecf0();

        switch (token.m_id)
        {
        case 0x7b:
            return parseConstructor();
        case 0x400007:
            m_acceptor->onExpressionFalse();
            break;
        case 0x400009:
            m_lexer->readToken();
            return parseFunctionBody(0, m_lexer->getLineNumber());
        case 0x40000d:
            m_acceptor->onExpressionNil();
            break;
        case 0x400013:
            m_acceptor->onExpressionTrue();
            break;
        case 0x400017:
            return parseStructConstructor();
        case 0x40001a:
            m_acceptor->onExpressionDots();
            break;
        case 0x40001f:
            m_acceptor->onExpressionNumber(token.m_number);
            break;
        case 0x400020:
        case 0x400021:
            m_acceptor->onExpressionIntLiteral(token.m_literalInt, token.m_id);
            break;
        case 0x400023:
            m_acceptor->onExpressionString(token.m_string);
            break;
        default:
        {
            int isExpressionCallIgnored;
            parsePrimaryExpression(isExpressionCallIgnored);
            return;
        }
        }

        m_lexer->readToken();
    }
}}
}   // namespace f4m_141a214f0

// @f4 0x141a21690
namespace f4m_141a21690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
};

void FUN_141a21c80(void*);

void FUN_141a21690(Object* apArg1)
{
    apArg1->m20->vf93();
    FUN_141a21c80(apArg1);
    apArg1->m20->vf94();
}
}   // namespace f4m_141a21690

// @f4 0x141a216d0
namespace f4m_141a216d0 {
struct Interface_141a216d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void HandleMessage(void* message);
    virtual void unk308();
    virtual void unk318();
};

struct Message_141a216d0 {
    uint32_t type;
    void* data;
};

struct Context_141a216d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* other;
    Interface_141a216d0* interface;
    void* result;
};

void* FUN_141a1ecf0(void* other);
void FUN_141a1ec80(void* other);
void FUN_141a211f0(Context_141a216d0* context);
void FUN_141a22000(void*,int);
void FUN_141a21c80(Context_141a216d0* context);

void FUN_141a216d0(Context_141a216d0* context)
{
    context->interface->unk2f8();

    Message_141a216d0* message = (Message_141a216d0*)FUN_141a1ecf0(context->other);
    if (message->type == 0x400022) {
        context->interface->HandleMessage(message->data);
        FUN_141a1ec80(context->other);
    } else {
        FUN_141a211f0(context);
    }

    FUN_141a22000((void*)context, 0x3d);
    context->interface->unk308();
    FUN_141a21c80(context);
    context->interface->unk300();
}
}   // namespace f4m_141a216d0

// @f4 0x141a218c0
namespace f4m_141a218c0 {
// src: PC_PDB_2019 0x141a218c0

namespace hkbInternal {
namespace hks {

class CompilerToken {
public:
    int32_t m_type;
};

class CompilerLexer {
public:
    uint32_t getLineNumber() const;
    const CompilerToken& peekNextToken();
    void readToken();
};

class CompilerParseAcceptor {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void beginConstructor();      // +0x2d0 (90)
    virtual void endConstructor();        // +0x2d8 (91)
    virtual void beginConstructorField(); // +0x2e0 (92)
};

class Parser {
public:
    uint8_t unk00[0x18];
    CompilerLexer* m_lexer;            // +0x18
    CompilerParseAcceptor* m_acceptor; // +0x20

protected:
    void checkExpectedToken(int tok);
    void checkExectedClosing(int openTok, int closeTok, uint32_t line);
    void parseListField();
    void parseRecordField();
    void parseConstructor();
};

} // namespace hks
} // namespace hkbInternal

extern const hkbInternal::hks::CompilerToken& FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);

void hkbInternal::hks::Parser::parseConstructor()
{
    uint32_t line = m_lexer->getLineNumber();
    m_acceptor->beginConstructor();
    checkExpectedToken('{');
    if (FUN_141a1ecf0(m_lexer).m_type != '}') {
        do {
            m_acceptor->beginConstructorField();
            CompilerLexer* lexer = m_lexer;
            int tok = FUN_141a1ecf0(lexer).m_type;
            switch (tok) {
            case '[':
                parseRecordField();
                break;
            case 0x400022:
                if (lexer->peekNextToken().m_type == '=') {
                    parseRecordField();
                } else {
                    parseListField();
                }
                break;
            default:
                parseListField();
                break;
            }
            CompilerLexer* lexer2 = m_lexer;
            int sep = FUN_141a1ecf0(lexer2).m_type;
            if (sep != ',' && sep != ';') {
                break;
            }
            lexer2->readToken();
        } while (FUN_141a1ecf0(m_lexer).m_type != '}');
    }
    checkExectedClosing('{', '}', line);
    m_acceptor->endConstructor();
}
}   // namespace f4m_141a218c0

// @f4 0x141a219d0
namespace f4m_141a219d0 {
int FUN_141a219d0(void* unused, const int* value)
{
    int code = *value;
    switch (code)
    {
    case 0x23:
        return 2;
    case 0x2d:
        return 0;
    case 0x40000e:
        return 1;
    default:
        return 3;
    }
}
}   // namespace f4m_141a219d0

// @f4 0x141a21a00
namespace f4m_141a21a00 {
// src: PC_PDB_2019 0x141a21a00
int fn_141a21a00(void*, const int* tok) {
    switch (*tok) {
    case 0x2b:
        return 0;
    case 0x2d:
        return 1;
    case 0x2a:
        return 2;
    case 0x2f:
        return 3;
    case 0x25:
        return 4;
    case 0x5e:
        return 5;
    case 0x400019:
        return 6;
    case 0x40001e:
        return 7;
    case 0x40001b:
        return 8;
    case 0x3c:
        return 9;
    case 0x40001d:
        return 10;
    case 0x3e:
        return 11;
    case 0x40001c:
        return 12;
    case 0x400001:
        return 13;
    case 0x40000f:
        return 14;
    default:
        return 15;
    }
}
}   // namespace f4m_141a21a00

// @f4 0x141a21b40
namespace f4m_141a21b40 {
// src: PC_PDB_2019 0x141a21b40
namespace hkbInternal {
namespace hks {
class InternString;
class CompilerToken { public: int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
}
}
extern "C" hkbInternal::hks::CompilerToken* FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const unsigned char DAT_142df5698[];
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void sl0();
    virtual void sl1(unsigned int op);
    virtual void sl2(unsigned int op);
    virtual void sl3(unsigned int op);
    virtual void sl4(unsigned int op);
    virtual void sl5();
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    unsigned int parseSubexpression(int limit);
    void enterLevel();
    void leaveLevel();
    unsigned int resolveUnOperator(const CompilerToken& t) const;
    unsigned int resolveBinOperator(const CompilerToken& t) const;
    void parseSimpleExpression();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
unsigned int Parser::parseSubexpression(int limit)
{
    enterLevel();
    m_acceptor->sl0();
    unsigned int op = resolveUnOperator(*FUN_141a1ecf0(m_lexer));
    if (op != 3) {
        m_acceptor->sl1(op);
        m_lexer->readToken();
        parseSubexpression(8);
        m_acceptor->sl2(op);
    } else {
        parseSimpleExpression();
    }
    unsigned int bin = resolveBinOperator(*FUN_141a1ecf0(m_lexer));
    while (bin != 0xf && (int)DAT_142df5698[(unsigned __int64)bin * 2] > limit) {
        m_lexer->readToken();
        m_acceptor->sl3(bin);
        unsigned int next = parseSubexpression(DAT_142df5698[(unsigned __int64)bin * 2 + 1]);
        m_acceptor->sl4(bin);
        bin = next;
    }
    m_acceptor->sl5();
    leaveLevel();
    return bin;
}
}
}
}   // namespace f4m_141a21b40

// @f4 0x141a21c80
namespace f4m_141a21c80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
};

void FUN_141a21b40(void*, int);

void FUN_141a21c80(Object* apArg1)
{
    apArg1->m20->vf99();
    FUN_141a21b40(apArg1, 0);
    apArg1->m20->vf100();
}
}   // namespace f4m_141a21c80

// @f4 0x141a21cc0
namespace f4m_141a21cc0 {
// addr: 0x141a21cc0
// src: reasoned name

struct Task_141a21cc0 {
    char pad00[0x20];
    void* object;
};

struct Vtable_141a21cc0 {
    char pad00[0x368];
    void (*fn368)(void* self);
    void (*fn370)(void* self);
};

extern void FUN_141a21c80(void* self);

void FUN_141a21cc0(Task_141a21cc0* task)
{
    void* object = task->object;
    Vtable_141a21cc0* vt = *(Vtable_141a21cc0**)object;
    vt->fn368(object);
    FUN_141a21c80(task);
    object = task->object;
    vt = *(Vtable_141a21cc0**)object;
    vt->fn370(object);
}
}   // namespace f4m_141a21cc0

// @f4 0x141a21d00
namespace f4m_141a21d00 {
// src: PC_PDB_2019 0x141a21d00 hkbInternal::hks::Parser::parseStatement
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; void* m_acceptor;
  unsigned int m_numLevels; void* m_internedSource;
};
void FUN_141a1ec80(void* lexer);                 // CompilerLexer::readToken
unsigned int FUN_141a1ed10(const void* lexer);   // CompilerLexer::getLineNumber
CompilerToken* FUN_141a1ecf0(void* lexer);       // current token
void FUN_141a20100(Parser* p);                   // parseBlock
void FUN_141a201a0(Parser* p, unsigned int line); // parseIf
void FUN_141a20260(Parser* p, unsigned int line); // parseWhile
void FUN_141a20620(Parser* p, unsigned int line); // parseFor
void FUN_141a20760(Parser* p, unsigned int line); // parseRepeat
void FUN_141a20b60(Parser* p, unsigned int line); // parseFunction
void FUN_141a20be0(Parser* p);                   // parseLocalFunction
void FUN_141a20c80(Parser* p);                   // parseLocalDefinition
void FUN_141a20dd0(Parser* p);                   // parseReturn
void FUN_141a20e40(Parser* p);                   // parseBreak
void FUN_141a20ee0(Parser* p);                   // parseDefstruct
void FUN_141a21470(Parser* p);                   // parseSimpleStatement
void FUN_141a22070(Parser* p, int what, int who, unsigned int line); // checkExectedClosing

int FUN_141a21d00(Parser* self)
{
  void* lexer = self->m_lexer;
  unsigned int line = FUN_141a1ed10(lexer);
  switch (FUN_141a1ecf0(lexer)->type) {
  case 0x40000a:  // if
    FUN_141a201a0(self, line);
    return 0;
  case 0x400015:  // while
    FUN_141a20260(self, line);
    return 0;
  case 0x400003:  // do
    FUN_141a1ec80(lexer);
    FUN_141a20100(self);
    FUN_141a22070(self, 0x400003, 0x400006, line);
    return 0;
  case 0x400008:  // for
    FUN_141a20620(self, line);
    return 0;
  case 0x400010:  // repeat
    FUN_141a20760(self, line);
    return 0;
  case 0x400009:  // function
    FUN_141a20b60(self, line);
    return 0;
  case 0x40000c:  // local
    FUN_141a1ec80(lexer);
    if (FUN_141a1ecf0(self->m_lexer)->type == 0x400009)
      FUN_141a20be0(self);
    else
      FUN_141a20c80(self);
    return 0;
  case 0x400011:  // return
    FUN_141a20dd0(self);
    return 1;
  case 0x400002:  // break
    FUN_141a1ec80(lexer);
    FUN_141a20e40(self);
    return 1;
  case 0x400016:  // defstruct
    FUN_141a1ec80(lexer);
    FUN_141a20ee0(self);
    return 0;
  default:
    FUN_141a21470(self);
    return 0;
  }
}
}   // namespace f4m_141a21d00

// @f4 0x141a21f40
namespace f4m_141a21f40 {
// int hkbInternal::hks::Parser::isFollowBlock() const
// src: PC_PDB_2019 0x141a21f40
struct Token_141a21f40
{
    int token;
};

struct Lexer_141a21f40
{
    const Token_141a21f40* FUN_141a1ecf0(); // the current token
};

struct Parser_141a21f40
{
    char pad[0x18];
    Lexer_141a21f40* m_lexer;
    int FUN_141a21f40() const;
};

int Parser_141a21f40::FUN_141a21f40() const
{
    switch (m_lexer->FUN_141a1ecf0()->token)
    {
    case 0x400004:
    case 0x400005:
    case 0x400006:
    case 0x400014:
    case 0x400024:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_141a21f40

// @f4 0x141a21f90
namespace f4m_141a21f90 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a1e8d0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a20030(uint64_t, uint64_t);

void FUN_141a21f90(uint64_t argument1,uint32_t argument2)
{
  uint32_t buffer118 [4];
  uint8_t buffer108 [128];
  uint8_t buffer88 [128];

  buffer118[0] = argument2;
  FUN_141a1e8d0((uint64_t)(buffer118), (uint64_t)(buffer108), (uint64_t)(0x80));
  FUN_141a05f50((uint64_t)(buffer88), (uint64_t)(0x80), (uint64_t)("%s expected"), (uint64_t)(buffer108));
  FUN_141a20030((uint64_t)(argument1), (uint64_t)(buffer88));
  return;
}
}   // namespace f4m_141a21f90
