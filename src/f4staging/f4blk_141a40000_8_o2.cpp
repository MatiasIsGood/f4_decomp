// src/f4staging/f4blk_141a40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a48430
namespace f4m_141a48430 {
void FUN_141a15c00(void*);

void* FUN_141a48430(void* apArg1)
{
    FUN_141a15c00(apArg1);
    return apArg1;
}
}   // namespace f4m_141a48430

// @f4 0x141a48490
namespace f4m_141a48490 {
// addr: 0x141a48490
// src: reasoned name -- constructor copying a pair of LuaObject members

void FUN_141a15c00(void* destination, const void* source);

struct LuaObject141a48490
{
    uint64_t data[5];

    LuaObject141a48490(const LuaObject141a48490& src) { FUN_141a15c00(this, &src); }
};

struct Pair141a48490
{
    LuaObject141a48490 first;
    LuaObject141a48490 second;
};

struct Object141a48490
{
    uint64_t unk00;
    uint64_t unk08;
    Pair141a48490 pair;

    Object141a48490(const Pair141a48490& other);
};

Object141a48490::Object141a48490(const Pair141a48490& other)
    : pair(other)
{
}
}   // namespace f4m_141a48490

// @f4 0x141a484f0
namespace f4m_141a484f0 {
namespace hkbInternal {

struct lua_State;

struct HksCompilerSettings {
    size_t getStripSize() const;
};

namespace hks {

typedef const char* (*ReaderFunction)(lua_State*, void*, unsigned __int64*);

class LookaheadReader {
public:
    lua_State* m_state;
    ReaderFunction m_reader;
    void* m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;

    static const char* reader(lua_State*, void*, unsigned __int64*);
};

struct CompilerFuncArg {
    const HksCompilerSettings* m_options;
    ReaderFunction m_reader;
    void* m_readerData;
    const char* m_chunkName;
};

class CompilerStateInterface {
public:
    virtual void signalError(const char*) = 0;
};

class CompilerReader {
public:
    unsigned __int64 m_data[6];

    CompilerReader(lua_State*, ReaderFunction, void*);
};

struct SimpleCompilerState : CompilerStateInterface {
    SimpleCompilerState(lua_State* s) : m_state(s), m_lexer(nullptr), m_lastLine(0) {}

    void signalError(const char*) override;

    lua_State* m_state;
    void* m_lexer;
    unsigned __int64 m_lastLine;
};

class CompilerLexer {
public:
    CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*);

    unsigned __int64 m_data[19];
};

class CompilerParseAcceptor {
};

struct CodeGenerator : CompilerParseAcceptor {
    CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&);

    unsigned __int64 m_data[4708];
};

struct Preprocessor : CompilerParseAcceptor {
    Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*);

    unsigned __int64 m_data[833];
};

struct Parser {
    Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*);

    unsigned __int64 m_data[7];
};

class CompilerFuncObject {
public:
    CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p);

    CompilerReader m_reader;
    SimpleCompilerState m_compilerState;
    CompilerLexer m_lexer;
    CodeGenerator m_generator;
    Preprocessor m_preprocessor;
    CompilerParseAcceptor* m_acceptor;
    Parser m_parser;
};

// src: PC_PDB_2019 0x141a484f0
CompilerFuncObject::CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p)
    : m_reader(s, LookaheadReader::reader, &lookahead),
      m_compilerState(s),
      m_lexer(s, m_reader, p->m_chunkName, &m_compilerState),
      m_generator(s, &m_compilerState, *p->m_options),
      m_preprocessor(s, &m_generator, p->m_options, &m_compilerState),
      m_acceptor(p->m_options->getStripSize() ? static_cast<CompilerParseAcceptor*>(&m_preprocessor) : static_cast<CompilerParseAcceptor*>(&m_generator)),
      m_parser(s, &m_lexer, m_acceptor, &m_compilerState) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a484f0

// @f4 0x141a48670
namespace f4m_141a48670 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1a8];
    unsigned char m1a8; // +0x1a8
};

void* FUN_141a06a10(void*, void*, void*, void*);
void* FUN_141a1e710(void*);
void* FUN_141a1e720(void*, void*, int, void*);

void* FUN_141a48670(Object* apArg1, Object2* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg3;
    void* result = FUN_141a1e720(apArg4, apArg2, apArg3, apArg4);
    void* result2 = FUN_141a1e710(apArg4);
    void* result3 = FUN_141a06a10(&apArg2->m10->m1a8, apArg2, result2, result);
    apArg1->m8 = result3;
    return apArg1;
}
}   // namespace f4m_141a48670

// @f4 0x141a48760
namespace f4m_141a48760 {
extern uint64_t FUN_141a07be0(uint64_t, uint64_t, uint64_t);

int64_t * FUN_141a48760(int64_t *argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;

  *argument1 = argument2;
  value1 = (uint32_t)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18);
  *(uint32_t *)(argument1 + 1) = value1;
  value2 = FUN_141a07be0((uint64_t)(argument2 + 0x18), (uint64_t)(argument2), (uint64_t)(value1));
  argument1[2] = value2;
  return argument1;
}
}   // namespace f4m_141a48760

// @f4 0x141a487c0
namespace f4m_141a487c0 {
namespace hkbInternal {
struct hksInstruction;
struct lua_State;
namespace hks {
class CallStack;
}
}
uint8_t * FUN_141a487c0(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace hkbInternal {
namespace hks {
class CallStack {
public:
    hkbInternal::hksInstruction const * getPC(hkbInternal::lua_State *, int) const;
};
}
}

uint8_t * FUN_141a487c0(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int v1;
    uint8_t *v2;

    v2 = (uint8_t *)0x0;
    if (*(int64_t *)(a1 + 8) == 0) {
        *(uint8_t **)self = a1;
        v1 = (int)((*(int64_t *)(a2 + 0x28) - *(int64_t *)(a2 + 0x18)) / 0x18);
        if (v1 >= 0) {
            v2 = ((uint8_t *)(((hkbInternal::hks::CallStack *)((uint8_t *)(a2 + 0x18)))->getPC((hkbInternal::lua_State *)(a2), v1)));
        }
        *(uint8_t **)(a1 + 8) = (v2 == (uint8_t *)0x0 ? (uint8_t *)0xffffffffffffffff : v2);
        return self;
    }
    *(uint64_t *)self = 0;
    return self;
}
}   // namespace f4m_141a487c0

// @f4 0x141a489d0
namespace f4m_141a489d0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

// Chunked vector with its first chunk stored inline (layout modelled from the
// constructor; field names are descriptive).
template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Chunk
    {
        Chunk() : m_begin(m_data), m_next(0), m_prev(0) {}

        T m_data[N];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    HksDynamicVector(lua_State* s)
        : m_state(s), m_firstChunk(), m_numChunks(0), m_bufferCurrentPlace(0), m_used(0), m_chunkSize(0)
    {
        m_headChunk = &m_firstChunk;
        m_currentChunk = &m_firstChunk;
        m_bufferCurrentPlace = m_currentChunk->m_begin;
        m_chunkSize = N;
    }

    lua_State* m_state;                 // 0x00
    Chunk m_firstChunk;                 // 0x08
    Chunk* m_headChunk;
    Chunk* m_currentChunk;
    size_t m_numChunks;
    T* m_bufferCurrentPlace;
    unsigned int m_used;
    unsigned int m_chunkSize;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            int m_type;
            int pad04;
            const void* m_proto;
            int m_flag;
            int pad14;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* s);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;          // 0x00
            int m_hasTypeConstraints;                               // 0xa8
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;     // 0xb0
        };
    };
};

// src: PC_PDB_2019 0x141a489d0
CodeGenerator::FunctionGenerationState::ExpListEntry::ExpListEntry(lua_State* s)
    : m_listTyping(s), m_hasTypeConstraints(0), m_typeConstraints(s)
{
}

}
}
}   // namespace f4m_141a489d0

// @f4 0x141a48a80
namespace f4m_141a48a80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_142df8ba8[];

Object* FUN_141a48a80(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142df8ba8;
    return apArg1;
}
}   // namespace f4m_141a48a80

// @f4 0x141a48aa0
namespace f4m_141a48aa0 {
namespace hkbInternal {
namespace hks {

class IProfiler {
public:
    IProfiler(const char* name) : m_opcodeName(name) {}
    virtual ~IProfiler() {}
    const char* m_opcodeName;
};

class GettableProfiler : public IProfiler {
public:
    struct NodeC {
        uint64_t m_freq[14];
    };
    struct NodeB {
        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
    GettableProfiler(const char* name);
    virtual ~GettableProfiler() {}
    NodeB m_operandTypeFreq;
};

GettableProfiler::GettableProfiler(const char* name)
    : IProfiler(name)
{
    NodeB* operands = &m_operandTypeFreq;
    for (int i = 0; i < 14; ++i) {
        operands->m_children[i] = nullptr;
        operands->m_mtFreq[i] = 0;
    }
}

}
}
}   // namespace f4m_141a48aa0

// @f4 0x141a48ae0
namespace f4m_141a48ae0 {
struct Params_141a48ae0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
    uint32_t unk14;   
    uint64_t unk18;   
    uint32_t unk20;   
    uint32_t unk24;   
    uint32_t unk28;   
};

Params_141a48ae0* FUN_141a48ae0(Params_141a48ae0* out, uint32_t a, uint32_t b, uint32_t c,
                                uint32_t d, uint32_t e, uint64_t f, uint32_t g,
                                uint32_t h, uint32_t i)
{
    out->unk00 = a;
    out->unk04 = b;
    out->unk0c = d;
    out->unk08 = c;
    out->unk10 = e;
    out->unk18 = f;
    out->unk20 = g;
    out->unk24 = h;
    out->unk28 = i;
    return out;
}
}   // namespace f4m_141a48ae0

// @f4 0x141a48b20
namespace f4m_141a48b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142df8b78[];

Object* FUN_141a48b20(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142df8b78;
    return apArg1;
}
}   // namespace f4m_141a48b20

// @f4 0x141a48b40
namespace f4m_141a48b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
};

void FUN_141a05f20(void*, int, void*, void*);

Object* FUN_141a48b40(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    FUN_141a05f20(&apArg1->m14, 0x1e, apArg4, apArg4);
    return apArg1;
}
}   // namespace f4m_141a48b40

// @f4 0x141a48b70
namespace f4m_141a48b70 {
struct Object_141a48b70
{
    uint8_t unk00[0x28];   
    uint8_t unk28[0x28];   
};

void FUN_141a15c00(void* dest, void* src);

Object_141a48b70* FUN_141a48b70(Object_141a48b70* dest, Object_141a48b70* src)
{
    FUN_141a15c00(dest, src);
    FUN_141a15c00(dest->unk28, src->unk28);
    return dest;
}
}   // namespace f4m_141a48b70

// @f4 0x141a48c50
namespace f4m_141a48c50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
};

void FUN_141a15b20(void*, void*);
void FUN_141a15c00(void*, void*);
void FUN_141a16480(void*, void*);
void FUN_141a4be20(void*);

void* FUN_141a48c50(Object2* apArg1, Object* apArg2)
{
    FUN_141a15c00(apArg1, apArg2);
    FUN_141a15b20(&apArg1->m28, apArg2->m0);
    FUN_141a15b20(&apArg1->m50, apArg2->m0);
    void* value = apArg1->m0;
    apArg1->m78 = 0;
    FUN_141a16480(&apArg1->m28, value);
    FUN_141a4be20(apArg1);
    return apArg1;
}
}   // namespace f4m_141a48c50
