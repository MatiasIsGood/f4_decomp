// src/f4staging/f4blk_141a20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a20030
namespace f4m_141a20030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_141a20030(Object* apArg1)
{
    apArg1->m10->vf1();
}
}   // namespace f4m_141a20030

// @f4 0x141a20050
namespace f4m_141a20050 {
// src: PC_PDB_2019 0x141a20050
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
  virtual void BeginStatement();
  virtual void EndStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void FUN_141a221a0(Parser* p);
int FUN_141a21f40(const Parser* p);
int FUN_141a21d00(Parser* p);
void FUN_141a22160(Parser* p, int tok);
void FUN_141a221e0(Parser* p);
void FUN_141a20050(Parser* self)
{
  FUN_141a221a0(self);
  int last = 0;
  while (!last) {
    if (FUN_141a21f40(self)) break;
    self->m_acceptor->BeginStatement();
    last = FUN_141a21d00(self);
    FUN_141a22160(self, 0x3b);
    self->m_acceptor->EndStatement();
  }
  FUN_141a221e0(self);
}
}   // namespace f4m_141a20050

// @f4 0x141a200c0
namespace f4m_141a200c0 {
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
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
};

void FUN_141a21c80(void*);

void FUN_141a200c0(Object* apArg1)
{
    apArg1->m20->vf133();
    FUN_141a21c80(apArg1);
    apArg1->m20->vf134();
}
}   // namespace f4m_141a200c0

// @f4 0x141a20100
namespace f4m_141a20100 {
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
    virtual void vf3(int);
    virtual void vf4();
};

void FUN_141a20050(void*);

void FUN_141a20100(Object* apArg1)
{
    apArg1->m20->vf3(0);
    FUN_141a20050(apArg1);
    apArg1->m20->vf4();
}
}   // namespace f4m_141a20100

// @f4 0x141a20140
namespace f4m_141a20140 {
struct Node_141a20140
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Context_141a20140
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Node_141a20140* node;
};

void FUN_141a1ec80(void* self);
void FUN_141a200c0(void* self);
void FUN_141a22000(void* self, int flags);
void FUN_141a20100(void* self);

void FUN_141a20140(Context_141a20140* self)
{
    self->node->unk28();
    FUN_141a1ec80(self->unk18);
    FUN_141a200c0(self);
    FUN_141a22000(self, 0x400012);
    self->node->unk30();
    FUN_141a20100(self);
    self->node->unk38();
}
}   // namespace f4m_141a20140

// @f4 0x141a201a0
namespace f4m_141a201a0 {
namespace hkbInternal { namespace hks {

struct CompilerToken { uint32_t type; };

class CompilerLexer
{
public:
    void readToken();
};

class CompilerParseAcceptor
{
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
};

class CompilerStateInterface;
class lua_State;

class Parser
{
public:
protected:
    void parseIf(unsigned int firstLine);
    void parseBlock();
    void parseIfTestThen();
    void checkExectedClosing(int a, int b, unsigned int line);
    void* m_pad; lua_State* m_state_;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
};

} }

hkbInternal::hks::CompilerToken* FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);

// src: PC_PDB_2019 0x141a201a0
void hkbInternal::hks::Parser::parseIf(unsigned int firstLine)
{
    m_acceptor->v8();
    parseIfTestThen();
    while (FUN_141a1ecf0(m_lexer)->type == 0x400005)
    {
        m_acceptor->v9();
        parseIfTestThen();
    }
    if (FUN_141a1ecf0(m_lexer)->type == 0x400004)
    {
        m_acceptor->v10();
        m_lexer->readToken();
        parseBlock();
        m_acceptor->v11();
    }
    else
    {
        m_acceptor->v12();
    }
    checkExectedClosing(0x40000a, 0x400006, firstLine);
}
}   // namespace f4m_141a201a0

// @f4 0x141a20260
namespace f4m_141a20260 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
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
    virtual void vf13(int);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};

void FUN_141a1ec80(void*);
void FUN_141a200c0(void*);
void FUN_141a20100(void*);
void FUN_141a22000(void*, int);
void FUN_141a22070(void*, int, int, int);

void FUN_141a20260(Object* apArg1, int apArg2)
{
    apArg1->m20->vf13(apArg2);
    FUN_141a1ec80(apArg1->m18);
    apArg1->m20->vf15();
    FUN_141a200c0(apArg1);
    apArg1->m20->vf16();
    apArg1->m20->vf17();
    FUN_141a22000(apArg1, 0x400003);
    FUN_141a20100(apArg1);
    apArg1->m20->vf18();
    FUN_141a22070(apArg1, 0x400015, 0x400015 - 0xf, apArg2);
    apArg1->m20->vf14();
}
}   // namespace f4m_141a20260

// @f4 0x141a20300
namespace f4m_141a20300 {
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
};

void FUN_141a20100(void*);
void FUN_141a22000(void*, int);

void FUN_141a20300(Object* apArg1)
{
    apArg1->m20->vf21();
    FUN_141a22000(apArg1, 0x400003);
    apArg1->m20->vf22();
    FUN_141a20100(apArg1);
    apArg1->m20->vf23();
}
}   // namespace f4m_141a20300

// @f4 0x141a20360
namespace f4m_141a20360 {
// src: PC_PDB_2019 0x141a20360
namespace hkbInternal {
namespace hks {
struct InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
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
    virtual void s24(unsigned int line);
    virtual void v25();
    virtual void s26(void* it);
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
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine)
{
    m_acceptor->s24(firstLine);
    if (firstIteratorType) m_acceptor->s135(firstIterator, firstIteratorType);
    else m_acceptor->s26(firstIterator);
    checkExpectedToken(0x3d);
    m_acceptor->v27();
    parseSingleExpression();
    m_acceptor->v28();
    checkExpectedToken(0x2c);
    m_acceptor->v29();
    parseSingleExpression();
    m_acceptor->v30();
    CompilerLexer* lx = m_lexer;
    if (FUN_141a1ecf0(lx)->type == 0x2c) {
        lx->readToken();
        m_acceptor->v31();
        parseSingleExpression();
        m_acceptor->v32();
    } else {
        m_acceptor->v33();
    }
    parseForBody();
    m_acceptor->v25();
}
}
}
}   // namespace f4m_141a20360

// @f4 0x141a20480
namespace f4m_141a20480 {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class InternString;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    void parseForBody();
    void parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType);
    unsigned int parseExpressionList();
    void signalTokenExpectedError(int);
    void checkExpectedToken(int);
    void checkCurrentToken(int);
};
}
}

uint64_t FUN_141a1ecf0(uint8_t *);

// src: PC_PDB_2019 0x141a20480
void hkbInternal::hks::Parser::parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)firstIterator;
    uint8_t * a2 = (uint8_t *)firstIteratorType;
    int v1;
    int64_t *v2;
    uint8_t *this_00;
    uint64_t v3;
    uint32_t v4;
    int *v5;
    int64_t v6;
    uint8_t *v7;
    int64_t v8;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x110)))(*(int64_t **)(self + 0x20));
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x120)))(*(int64_t **)(self + 0x20));
    v2 = *(int64_t **)(self + 0x20);
    if (a2 != (uint8_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x440)))(v2,a1,a2);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x130)))(v2,a1);
    }
    this_00 = *(uint8_t **)(self + 0x18);
    v5 = (int *)FUN_141a1ecf0(this_00);
    v1 = *v5;
    while (v1 == 0x2c) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        v5 = (int *)FUN_141a1ecf0((uint8_t *)(*(uint64_t *)(self + 0x18)));
        if (*v5 != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v6 = FUN_141a1ecf0((uint8_t *)(*(uint64_t *)(self + 0x18)));
        v3 = *(uint64_t *)(v6 + 8);
        v7 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v7 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v6 = *v2;
            v8 = FUN_141a1ecf0((uint8_t *)(*(uint64_t *)(self + 0x18)));
            (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x440)))(v2,v3,*(uint64_t *)(v8 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x130)))(*(int64_t **)(self + 0x20),v3);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        v5 = (int *)FUN_141a1ecf0(this_00);
        v1 = *v5;
    }
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x128)))(*(int64_t **)(self + 0x20));
    ((hkbInternal::hks::Parser *)(self))->checkExpectedToken(0x40000b);
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x138)))(*(int64_t **)(self + 0x20));
    v6 = **(int64_t **)(self + 0x20);
    v4 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
    (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x140)))(*(uint64_t *)(self + 0x20),v4);
    ((hkbInternal::hks::Parser *)(self))->parseForBody();

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x118)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace f4m_141a20480

// @f4 0x141a20620
namespace f4m_141a20620 {
// src: PC_PDB_2019 0x141a20620
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; };
}
}
extern "C" void FUN_141a1ec80(hkbInternal::hks::CompilerLexer* lexer);
extern "C" hkbInternal::hks::Token* FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const char DAT_142df7ee0[];
extern "C" void FUN_141a20030(void*, const char*);
extern "C" void FUN_141a20480(void*, void*, void*);
extern "C" void FUN_141a20360(void*, void*, void*, unsigned int);
extern "C" void FUN_141a22070(void*, unsigned int, unsigned int, unsigned int);
extern "C" void FUN_141a22030(void*, int);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void s19();
    virtual void s20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void s24(unsigned int line); virtual void v25(); virtual void s26(void* it);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
    virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFor(unsigned int firstLine);
    void checkCurrentToken(int token);
    void parseForList(InternString* a, InternString* b);
    void checkExectedClosing(int a, int b, unsigned int line);
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
struct Wlx { CompilerLexer* p; };
void Parser::parseFor(unsigned int firstLine)
{
    unsigned int line = this->m_lexer->getLineNumber();
    this->m_acceptor->s19();
    this->m_lexer->readToken();
    checkCurrentToken(0x400022);
    InternString* it = (InternString*)FUN_141a1ecf0(this->m_lexer)->value;
    this->m_lexer->readToken();
    Wlx wlx = { this->m_lexer };
    InternString* ty = 0;
    if (FUN_141a1ecf0(wlx.p)->type == 0x3a) {
        wlx.p->readToken();
        checkCurrentToken(0x400022);
        ty = (InternString*)FUN_141a1ecf0(this->m_lexer)->value;
        FUN_141a1ec80(this->m_lexer);
    }
    int t = FUN_141a1ecf0(this->m_lexer)->type;
    switch (t) {
    case 0x2c:
        goto list_case;
    case 0x3d:
        FUN_141a20360(this, it, ty, line);
        goto done;
    case 0x40000b:
        goto list_case;
    default:
        FUN_141a20030(this, DAT_142df7ee0);
        goto done;
    }
list_case:
    FUN_141a20480(this, it, ty);
done:
    checkExectedClosing(0x400008, 0x400006, firstLine);
    this->m_acceptor->s20();
}
}
}
}   // namespace f4m_141a20620

// @f4 0x141a20760
namespace f4m_141a20760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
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
    virtual void vf41(int);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
};

void FUN_141a1ec80(void*);
void FUN_141a20050(void*);
void FUN_141a200c0(void*);
void FUN_141a22070(void*, int, int, int);

void FUN_141a20760(Object* apArg1, int apArg2)
{
    apArg1->m20->vf41(apArg2);
    FUN_141a1ec80(apArg1->m18);
    apArg1->m20->vf43();
    FUN_141a20050(apArg1);
    apArg1->m20->vf44();
    FUN_141a22070(apArg1, 0x400010, 0x400010 + 4, apArg2);
    apArg1->m20->vf45();
    FUN_141a200c0(apArg1);
    apArg1->m20->vf46();
    apArg1->m20->vf42();
}
}   // namespace f4m_141a20760

// @f4 0x141a20800
namespace f4m_141a20800 {
typedef uint64_t code_t(...);

void FUN_141a1ec80(uint64_t);
int64_t FUN_141a1ecf0(int64_t a1);
void FUN_141a22030(int64_t a1,int a2);

uint64_t FUN_141a20800(int64_t a1)
{
  int32_t i1;
  int64_t *pl2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  int * __restrict pi6;
  uint64_t res;

  FUN_141a22030(a1,0x400022);
  l3 = **(int64_t **)(a1 + 0x20);
  pl2 = *(int64_t **)(a1 + 0x20);
  l5 = FUN_141a1ecf0(*(uint64_t *)(a1 + 0x18));
  (**(code_t **)(l3 + 0x188))(pl2,*(uint64_t *)(l5 + 8));
  FUN_141a1ec80(*(uint64_t *)(a1 + 0x18));
  u4 = *(uint64_t *)(a1 + 0x18);
  pi6 = (int *)FUN_141a1ecf0(u4);
  i1 = *pi6;
  while (i1 == 0x2e) {
    FUN_141a1ec80(u4);
    FUN_141a22030(a1,0x400022);
    pl2 = *(int64_t **)(a1 + 0x20);
    l3 = *pl2;
    l5 = FUN_141a1ecf0(*(uint64_t *)(a1 + 0x18));
    (**(code_t **)(l3 + 400))(pl2,*(uint64_t *)(l5 + 8));
    FUN_141a1ec80(*(uint64_t *)(a1 + 0x18));
    u4 = *(uint64_t *)(a1 + 0x18);
    pi6 = (int *)FUN_141a1ecf0(u4);
    i1 = *pi6;
  }
  u4 = *(uint64_t *)(a1 + 0x18);
  pi6 = (int *)FUN_141a1ecf0(u4);
  res = 0;
  if (*pi6 == 0x3a) {
    FUN_141a1ec80(u4);
    FUN_141a22030(a1,0x400022);
    pl2 = *(int64_t **)(0x20 + a1);
    l3 = *pl2;
    l5 = FUN_141a1ecf0(*(uint64_t *)(0x18 + a1));
    (**(code_t **)(l3 + 0x198))(pl2,*(uint64_t *)(l5 + 8));
    FUN_141a1ec80(*(uint64_t *)(0x18 + a1));
    res = 1;
  }
  return res;
}
}   // namespace f4m_141a20800

// @f4 0x141a20920
namespace f4m_141a20920 {
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    class CompilerLexer;
    class CompilerParseAcceptor;
    class CompilerStateInterface;
    class CompilerToken;
    class InternString;
    class HksCharacterBuffer;
    class CompilerReader;
    struct Method;
}}


namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;
    };
}}


namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    };
}}


namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    };
}}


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


namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        const hkbInternal::hks::CompilerToken& peekNextToken();
        
        const hkbInternal::hks::CompilerToken& FUN_141a1ecf0() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        unsigned char unknown008[0x90];
    };
}}


namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

        void signalError(const char* message);
    protected:
        void parseChunk();
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void checkExpectedToken(const int expected);
        void checkCurrentToken(const int expected);
        void checkExectedClosing(const int openToken, const int expectedClose, const unsigned int lineStarted);

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        unsigned int unknown02c;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}



// src: PC_PDB_2019 0x141a20920
void hkbInternal::hks::Parser::parseFunctionBody(const int needsSelf, const unsigned int lineNumber)
{
    m_acceptor->onFunctionBodystatStart(needsSelf, lineNumber);
    checkExpectedToken(0x28);
    if (m_lexer->FUN_141a1ecf0().m_id != 0x29)
    {
        m_acceptor->onFunctionArglistStart();
        while (true)
        {
            CompilerLexer* lexer = m_lexer;
            const CompilerToken& token = lexer->FUN_141a1ecf0();
            switch (token.m_id)
            {
            case 0x40001a:
                m_acceptor->onFunctionParamVararg();
                m_lexer->readToken();
                goto exitLoop;
            case 0x400022:
            {
                InternString* param = token.m_string;
                if (lexer->peekNextToken().m_id == 0x3a)
                {
                    m_lexer->readToken();
                    m_lexer->readToken();
                    checkCurrentToken(0x400022);
                    CompilerParseAcceptor* acceptor = m_acceptor;
                    acceptor->onFunctionParamTyped(param, m_lexer->FUN_141a1ecf0().m_string);
                }
                else
                {
                    m_acceptor->onFunctionParam(param);
                }
                m_lexer->readToken();
                break;
            }
            default:
                signalError("<name> or \"...\" expected");
                break;
            }

            CompilerLexer* tailLexer = m_lexer;
            if (tailLexer->FUN_141a1ecf0().m_id != 0x2c)
                break;
            tailLexer->readToken();
        }
    exitLoop:
        m_acceptor->onFunctionArglistEnd();
    }
    else
    {
        m_acceptor->onFunctionArglistEmpty();
    }

    checkExpectedToken(0x29);
    m_acceptor->onFunctionBodyStart();
    parseChunk();
    m_acceptor->onFunctionBodyEnd();
    checkExectedClosing(0x400009, 0x400006, lineNumber);
    m_acceptor->onFunctionBodystatEnd();
}
}   // namespace f4m_141a20920

// @f4 0x141a20ae0
namespace f4m_141a20ae0 {
// src: PC_PDB_2019 0x141a20ae0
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
  virtual void OnComma();
};
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void FUN_141a1ec80(void* lexer);
void FUN_141a21c80(Parser* p);
CompilerToken* FUN_141a1ecf0(void* lexer);
unsigned int FUN_141a20ae0(Parser* self)
{
  unsigned int count = 1;
  FUN_141a21c80(self);
  void* lexer = self->m_lexer;
  while (FUN_141a1ecf0(lexer)->type == 0x2c) {
    FUN_141a1ec80(lexer);
    self->m_acceptor->OnComma();
    FUN_141a21c80(self);
    lexer = self->m_lexer;
    count++;
  }
  return count;
}
}   // namespace f4m_141a20ae0

// @f4 0x141a20b60
namespace f4m_141a20b60 {
struct Vtbl_141a20b60
{
    uint8_t unk00[0x178];
    void (*slot178)(void* self);
    void (*slot180)(void* self, int value);
    uint8_t unk188[0x140];
    void (*slot2c8)(void* self);
};

struct Sub_141a20b60
{
    Vtbl_141a20b60* vtbl;
};

struct Object_141a20b60
{
    uint8_t unk00[0x18];
    void* unk18;
    Sub_141a20b60* unk20;
};

void FUN_141a1ec80(void* obj);
int FUN_141a20800(Object_141a20b60* self);
void FUN_141a20920(Object_141a20b60* self, int a, int b);

void FUN_141a20b60(Object_141a20b60* self, int value)
{
    Sub_141a20b60* sub = self->unk20;
    sub->vtbl->slot178(sub);

    FUN_141a1ec80(self->unk18);
    int result = FUN_141a20800(self);

    Sub_141a20b60* sub2 = self->unk20;
    sub2->vtbl->slot2c8(sub2);

    FUN_141a20920(self, result, value);

    Sub_141a20b60* sub3 = self->unk20;
    sub3->vtbl->slot180(sub3, value);
}
}   // namespace f4m_141a20b60

// @f4 0x141a20be0
namespace f4m_141a20be0 {
namespace hkbInternal
{
namespace hks
{

struct CompilerLexer;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t unknown00[0x18];
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    uint8_t unknown28[0x10];

    void parseLocalFunction();
    void checkCurrentToken(int token);
    void parseFunctionBody(int flags, unsigned int line);
};

}
}

namespace hkbInternal
{
namespace hks
{

struct CompilerParseAcceptorVTable
{
    uint8_t pad00[0x1e0];
    void (*unk1e0)(CompilerParseAcceptor* acceptor);
    void (*unk1e8)(CompilerParseAcceptor* acceptor, void* value);
    void (*unk1f0)(CompilerParseAcceptor* acceptor);
};

struct CompilerParseAcceptor
{
    CompilerParseAcceptorVTable* vtable;
};

struct CompilerToken
{
    uint8_t pad00[8];
    void* value;
};

void FUN_141a1ec80(CompilerLexer* lexer);
unsigned int FUN_141a1ed10(const CompilerLexer* lexer);
CompilerToken* FUN_141a1ecf0(CompilerLexer* lexer);
void FUN_141a22030(Parser* parser, int token);
void FUN_141a20920(Parser* parser, int flags, unsigned int line);

// src: PC_PDB_2019 0x141a20be0
void Parser::parseLocalFunction()
{
    FUN_141a1ec80(m_lexer);
    FUN_141a22030(this, 0x400022);

    CompilerParseAcceptor* acceptor = m_acceptor;
    CompilerParseAcceptorVTable* vtable = acceptor->vtable;
    vtable->unk1e0(acceptor);

    CompilerParseAcceptor* acceptor2 = m_acceptor;
    CompilerParseAcceptorVTable* vtable2 = acceptor2->vtable;
    CompilerToken* token = FUN_141a1ecf0(m_lexer);
    vtable2->unk1e8(acceptor2, token->value);

    FUN_141a1ec80(m_lexer);
    unsigned int line = FUN_141a1ed10(m_lexer);
    FUN_141a20920(this, 0, line);

    CompilerParseAcceptor* acceptor3 = m_acceptor;
    CompilerParseAcceptorVTable* vtable3 = acceptor3->vtable;
    vtable3->unk1f0(acceptor3);
}

}
}
}   // namespace f4m_141a20be0

// @f4 0x141a20c80
namespace f4m_141a20c80 {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    unsigned int parseExpressionList();
    void parseLocalDefinition();
    void signalTokenExpectedError(int);
    void checkCurrentToken(int);
};
}
}

uint8_t * FUN_141a1ecf0(uint8_t *);

// src: PC_PDB_2019 0x141a20c80
void hkbInternal::hks::Parser::parseLocalDefinition()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t *v2;
    uint8_t *this_00;
    uint32_t v3;
    int *v4;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *v7;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x1f8)))(*(int64_t **)(self + 0x20));
    while(true) {
        v4 = (int *)FUN_141a1ecf0(*(uint8_t **)(self + 0x18));
        if (*v4 != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v5 = FUN_141a1ecf0(*(uint8_t **)(self + 0x18));
        v1 = *(uint64_t *)(v5 + 8);
        v6 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v6 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v5 = (uint8_t *)*v2;
            v7 = FUN_141a1ecf0(*(uint8_t **)(self + 0x18));
            (*(vfunc_t *)(*(vfunc_t **)(v5 + 0x450)))(v2,v1,*(uint64_t *)(v7 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x208)))(*(int64_t **)(self + 0x20),v1);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        v4 = (int *)FUN_141a1ecf0(this_00);
        if (*v4 != 0x2c) break;
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
    }
    v4 = (int *)FUN_141a1ecf0(this_00);
    if (*v4 == 0x3d) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x210)))(*(int64_t **)(self + 0x20));
        v3 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x218)))(*(int64_t **)(self + 0x20),v3);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x220)))(*(int64_t **)(self + 0x20));
    }

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x200)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace f4m_141a20c80

// @f4 0x141a20dd0
namespace f4m_141a20dd0 {
// src: PC_PDB_2019 0x141a20dd0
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
  virtual void ReturnEmpty();
  virtual void BeginReturn();
  virtual void EndReturn(int n);
};
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void FUN_141a1ec80(void* lexer);
int FUN_141a21f40(const Parser* p);
CompilerToken* FUN_141a1ecf0(void* lexer);
int FUN_141a20ae0(Parser* p);
void FUN_141a20dd0(Parser* self)
{
  FUN_141a1ec80(self->m_lexer);
  if (FUN_141a21f40(self) || FUN_141a1ecf0(self->m_lexer)->type == 0x3b) {
    self->m_acceptor->ReturnEmpty();
  } else {
    self->m_acceptor->BeginReturn();
    int n = FUN_141a20ae0(self);
    self->m_acceptor->EndReturn(n);
  }
}
}   // namespace f4m_141a20dd0

// @f4 0x141a20e40
namespace f4m_141a20e40 {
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
};


void FUN_141a20e40(Object* apArg1)
{
    apArg1->m20->vf72();
}
}   // namespace f4m_141a20e40

// @f4 0x141a20e60
namespace f4m_141a20e60 {
struct Self_141a21180;

struct Vtbl_141a20e60
{
    uint8_t unk00[0x480];
    void (*unk480)(void* self, void* arg);
    void (*unk488)(void* self);
};

struct Object_141a20e60
{
    Vtbl_141a20e60* vtbl;
};

struct Owner_141a20e60
{
    uint8_t unk00[0x18];
    void* unk18;
    Object_141a20e60* unk20;
};

void FUN_141a1ec80(void* p);
void FUN_141a22030(Self_141a21180*,int);
void* FUN_141a1ecf0(void* p);
void FUN_141a218c0(Owner_141a20e60* self);

void FUN_141a20e60(Owner_141a20e60* self)
{
    FUN_141a1ec80(self->unk18);
    FUN_141a22030((Self_141a21180*)self, 0x400022);

    Object_141a20e60* obj = self->unk20;
    Vtbl_141a20e60* vtbl = obj->vtbl;
    void* arg = *(void**)((uint8_t*)FUN_141a1ecf0(self->unk18) + 8);
    vtbl->unk480(obj, arg);

    FUN_141a1ec80(self->unk18);
    FUN_141a218c0(self);

    Object_141a20e60* obj2 = self->unk20;
    Vtbl_141a20e60* vtbl2 = obj2->vtbl;
    vtbl2->unk488(obj2);
}
}   // namespace f4m_141a20e60

// @f4 0x141a20ee0
namespace f4m_141a20ee0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CompilerTokens {
    enum TokenType {
        TK_END = 0x400006,
        TK_NAME = 0x400022
    };
};

struct BinOperatorEnum {};
struct UnOperatorEnum {};

class CompilerStateInterface;

struct InternString {
    uint8_t pad0[0x14];
    char m_data[1];
};

struct Token {
    int m_type;
    uint32_t pad4;
    InternString* m_string;
};

class CompilerLexer;

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::hks::Token* FUN_141a1ecf0(hkbInternal::hks::CompilerLexer* lexer);

namespace hkbInternal {
namespace hks {

class CompilerLexer {
public:
    void readToken();

    bool testNext(int token) {
        if (FUN_141a1ecf0(this)->m_type == token) {
            readToken();
            return true;
        }
        return false;
    }
};

class CompilerParseAcceptor {
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void beginDefstruct(InternString* name);
    virtual void acceptProxytable();
    virtual void acceptMeta(InternString* name);
    virtual void acceptStructField(InternString* name, InternString* typeName);
    virtual void endDefstruct();
};

class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum {
public:
    void signalError(const char* msg);

protected:
    void checkExpectedToken(int token);
    void checkCurrentToken(int token);
    void parseDefstruct();

    CompilerParseAcceptor* getAcceptor() { return m_acceptor; }
    CompilerLexer* getLexer() { return m_lexer; }

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};

} // namespace hks
} // namespace hkbInternal

// Parses a defstruct block, handling optional leading proxytable/meta directives and typed fields.
// src: PC_PDB_2019 0x141a20ee0
void hkbInternal::hks::Parser::parseDefstruct() {
    checkCurrentToken(TK_NAME);
    // Q14: getLexer() preserves the rdi/rbx register assignment at the opening acceptor call.
    getAcceptor()->beginDefstruct(FUN_141a1ecf0(getLexer())->m_string);
    m_lexer->readToken();

    int seenField = 0;
    while (FUN_141a1ecf0(m_lexer)->m_type != TK_END) {
        checkCurrentToken(TK_NAME);
        InternString* name = FUN_141a1ecf0(m_lexer)->m_string;
        m_lexer->readToken();

        if (strcmp(name->m_data, "proxytable") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            getAcceptor()->acceptProxytable();
        } else if (strcmp(name->m_data, "meta") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptMeta(FUN_141a1ecf0(m_lexer)->m_string);
            m_lexer->readToken();
        } else {
            seenField = 1;
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptStructField(name, FUN_141a1ecf0(m_lexer)->m_string);
            m_lexer->readToken();
        }

        m_lexer->testNext(';');
    }

    getAcceptor()->endDefstruct();
    m_lexer->readToken();
}
}   // namespace f4m_141a20ee0
