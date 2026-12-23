// src/f4staging/f4blk_141a20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <stdlib.h>

// @f4 0x141a2f280
namespace f4m_141a2f280 {
namespace hkbInternal
{
struct hksInstruction;
union HksValue
{
    void* ptr;
};
struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
// Nested header and stack field names are inferred.
class GenericChunkHeader
{
    uintptr_t flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
class HksGlobal;
class CallStack
{
    struct ActivationRecord;
    // Guessed: only the size matters here.
    ActivationRecord* recordsBegin;
    ActivationRecord* recordsEnd;
    ActivationRecord* currentRecord;
    const hksInstruction* savedPc;
    const hksInstruction* hookPc;
    int depth;
};
struct ApiStack
{
    HksObject* top;

};
class InternString : public GenericChunkHeader
{
    uint64_t lengthAndFlags; // Guessed.
    unsigned hash; // Guessed.
public:
    char text[1]; // Variable-length, null-terminated string data.
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Field names inferred from the debug API.
struct lua_Debug
{
    int event;
    const char* name;
    const char* nameKind;
    const char* functionKind;
    const char* source;
    int currentLine;
    int upvalueCount;
    int parameterCount;
    int isVararg;
    int firstLine;
    int lastLine;
    char shortSource[512]; // Short source string written by hkss_stringCopy.
};

namespace hks
{
struct HashTable;
// Field names inferred from closure creation and debug queries.
struct cclosure : ChunkHeader
{
    int (*callback)(lua_State*);
    HashTable* environment;
    short upvalueCount;
    short flags;
    InternString* name;
};
}

extern "C" void FUN_141a2edc0(lua_State*, lua_Debug*);
void hkss_stringCopy(char*, size_t, const char*);

// src: PC_PDB_2019 0x141a2f280
int lua_getinfo_cfunction(lua_State* s, hks::cclosure* function, lua_Debug* record, const char* what)
{
    int pushLines = 0;
    int pushFunction = 0;
    for (; *what; ++what)
    {
        switch (*what)
        {
        case 'n':
            FUN_141a2edc0(s, record);
            if (function->name)
                record->name = function->name->text;
            if (!record->name)
                record->name = "(anonymous)";
            break;
        case 'S':
            record->source = "=[C]";
            record->functionKind = "C";
            record->firstLine = record->lastLine = -1;
            hkss_stringCopy(record->shortSource, sizeof(record->shortSource), "[C]");
            break;
        case 'l':
            record->currentLine = -1;
            break;
        case 'u':
            record->parameterCount = 0;
            record->upvalueCount = function->upvalueCount;
            record->isVararg = function->flags & 1;
            break;
        case 'f':
            pushFunction = 1;
            break;
        case 'L':
            pushLines = 1;
            break;
        default:
            return 0;
        }
    }
    if (pushFunction)
    {
        HksObject func;
        func.t = 10;
        func.v.ptr = function;
        HksObject* top = s->m_apistack.top;
        *top = func;
        s->m_apistack.top = top + 1;
    }
    if (pushLines)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }
    return 1;
}
}
}   // namespace f4m_141a2f280

// @f4 0x141a2f460
namespace f4m_141a2f460 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
  unsigned code;
};
namespace hks {
struct InternString {
  char header[20];
  char m_data[1];
};
struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const hksInstruction> instructions;
  char constantsAndChildren[32];
  DebugInfo *m_debug;
};
struct HksClosure {
  char gcHeader[16];
  Method *m_method;
};
struct CallStack {
  char records[48];
  void growApiStack(lua_State *, int);
};
void fillInShortSource(char *, size_t, const char *);
} // namespace hks
struct HksObject {
  unsigned t;
  union {
    hks::HksClosure *closure;
    int boolean;
  } v;
};
struct lua_State {
  char objectAndGlobal[24];
  hks::CallStack m_callStack;
  struct ApiStack {
    HksObject *top, *base, *alloc_top, *bottom;
  } m_apistack;
};
struct lua_Debug {
  int event;
  const char *name, *namewhat, *what, *source;
  int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
  char short_src[512];
  int callstack_level, is_tail_call;
};
extern void FUN_141a2edc0(lua_State *, lua_Debug *);
extern const hksInstruction *FUN_141a2ec10(lua_State *, lua_Debug *);
void hksi_lua_createtable(lua_State *, int, int);
void hks_obj_rawseti(lua_State *, const HksObject *, int, const HksObject *);

// src: PC_PDB_2019 0x141a2f460
int lua_getinfo_ifunction(lua_State *s, hks::HksClosure *function,
                          lua_Debug *record, const char *what) {
  hks::Method *method = function->m_method;
  int pushLines = 0, pushFunction = 0;
  for (; *what; ++what) {
    switch (*what) {
    case 'n':
      FUN_141a2edc0(s, record);
      if (method->m_debug) {
        if (method->m_debug->name)
          record->name = method->m_debug->name->m_data;
        if (!record->name)
          record->name = "(anonymous)";
      } else {
        record->name = "(*stripped)";
      }
      break;
    case 'l':
      record->currentline = -1;
      if (method && method->m_debug && method->m_debug->lineInfo.size &&
          record->callstack_level != -1) {
        hks::Method::DebugInfo *info = method->m_debug;
        const hksInstruction *pc = FUN_141a2ec10(s, record);
        if (pc)
          record->currentline =
              info->lineInfo.data[pc - method->instructions.data];
        else
          record->currentline = info->lineInfo.data[0];
      }
      break;
    case 'S':
      if (method->m_debug) {
        record->what = method->m_debug->line_defined == 0 ? "main" : "Lua";
        record->source = method->m_debug->source->m_data;
        hks::fillInShortSource(record->short_src, sizeof(record->short_src),
                               record->source);
        record->linedefined = method->m_debug->line_defined;
        record->lastlinedefined = method->m_debug->last_line_defined;
      } else {
        record->what = "(*stripped)";
        record->source = "(*stripped)";
        hks::fillInShortSource(record->short_src, sizeof(record->short_src),
                               record->source);
        record->linedefined = record->lastlinedefined = -1;
      }
      break;
    case 'u':
      record->nups = method->num_upvals;
      record->nparams = method->num_params;
      record->ishksfunc = 0;
      break;
    case 'f':
      pushFunction = 1;
      break;
    case 'L':
      pushLines = 1;
      break;
    default:
      return 0;
    }
  }
  if (pushFunction) {
    HksObject funcObject;
    funcObject.t = 9;
    funcObject.v.closure = function;
    HksObject *top = s->m_apistack.top;
    *top = funcObject;
    s->m_apistack.top = top + 1;
  }
  if (pushLines) {
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 3);
    hksi_lua_createtable(s, 1, 1);
    if (method && method->m_debug)
      for (size_t i = 0; i < method->m_debug->lineInfo.size; ++i) {
        HksObject *value = s->m_apistack.top;
        value->v.boolean = 1;
        value->t = 1;
        s->m_apistack.top = value + 1;
        hks_obj_rawseti(s, s->m_apistack.top - 2,
                        method->m_debug->lineInfo.data[i],
                        s->m_apistack.top - 1);
        --s->m_apistack.top;
      }
  }
  return 1;
}
} // namespace hkbInternal
}   // namespace f4m_141a2f460

// @f4 0x141a2f7c0
namespace f4m_141a2f7c0 {
namespace hkbInternal
{
namespace hks
{
// Header and allocator field names are inferred from their accessors.
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct MemoryManager
{
    void* (*allocator)(void*, void*, size_t, size_t);
    void* userData;
};

struct HksGlobal
{
    MemoryManager memory;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
enum { HKS_OPCODE_GETTABLE = 12, OpcodeCount = 92, TypeCount = 14 };

// The opcode table contains a name and per-opcode properties (field names inferred).
struct OpcodeInfo
{
    const char* name;
    unsigned uiUnknown08; // meaning unknown
    unsigned uiUnknown0C; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
    unsigned uiUnknown1C; // meaning unknown
    unsigned uiUnknown20; // meaning unknown
    unsigned uiUnknown24; // meaning unknown
    unsigned uiUnknown28; // meaning unknown
};

extern OpcodeInfo DAT_14383c178[];

class IProfiler
{
public:
    explicit IProfiler(const char* name) : m_name(name) {}
    virtual ~IProfiler();
    const char* m_name; // Profiler field names are inferred.
};

class FrequencyProfiler : public IProfiler
{
public:
    explicit FrequencyProfiler(const char* name) : IProfiler(name), frequency(0) {}
    virtual ~FrequencyProfiler();
    uint64_t frequency;
};

class GettableProfiler : public IProfiler
{
public:
    struct NodeC;
    struct NodeB
    {
        NodeC* children[TypeCount]; // Field names inferred from NodeB::inc and NodeB::destroy.
        uint64_t metatableHits[TypeCount]; // Counted per indexed type when a metatable is found.

        NodeB()
        {
            for (int i = 0; i < TypeCount; ++i)
            {
                children[i] = 0;
                metatableHits[i] = 0;
            }
        }
    };

    explicit GettableProfiler(const char* name) : IProfiler(name) {}
    virtual ~GettableProfiler();
    NodeB counts;
};

struct InstructionProfiler
{
    IProfiler* m_opcodes[OpcodeCount];
    void initialize(lua_State* s);
};

// src: PC_PDB_2019 0x141a2f7c0
void InstructionProfiler::initialize(lua_State* s)
{
    for (int i = 0; i < OpcodeCount; ++i)
    {
        MemoryManager& memory = s->m_global->memory;
        if (i != HKS_OPCODE_GETTABLE)
        {
            void* storage = memory.allocator(memory.userData, 0, 0, sizeof(FrequencyProfiler));
            m_opcodes[i] = new (storage) FrequencyProfiler(DAT_14383c178[i].name);
        }
        else
        {
            void* storage = memory.allocator(memory.userData, 0, 0, sizeof(GettableProfiler));
            m_opcodes[i] = new (storage) GettableProfiler(DAT_14383c178[i].name);
        }
    }
}
}
}
}   // namespace f4m_141a2f7c0

// @f4 0x141a2f8d0
namespace f4m_141a2f8d0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct HksGlobal
{
    void* (*m_alloc)(void* userData, void* ptr, size_t oldSize, size_t newSize);     // 0x00
    void* m_allocUserData;          // 0x08
};

struct IProfiler
{
    virtual ~IProfiler();
    virtual void destroy(lua_State* s);     // 0x08
};

struct InstructionProfiler
{
    void destroy(lua_State* s);

    IProfiler* m_opcodes[92];
};

}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;       // 0x10
};

// src: PC_PDB_2019 0x141a2f8d0
void hks::InstructionProfiler::destroy(lua_State* s)
{
    for (int i = 0; i < 92; i++) {
        m_opcodes[i]->destroy(s);
        if (i != 12)
            s->m_global->m_alloc(s->m_global->m_allocUserData, m_opcodes[i], 0x18, 0);
        else
            s->m_global->m_alloc(s->m_global->m_allocUserData, m_opcodes[i], 0xf0, 0);
        m_opcodes[i] = 0;
    }
}
}
}   // namespace f4m_141a2f8d0

// @f4 0x141a2f970
namespace f4m_141a2f970 {
extern char DAT_142df8c30[];
extern int FUN_141a323b0(const void* a, const void* b);

namespace hkbInternal
{
namespace hks
{

struct lua_State;

struct OpcodeProfiler
{
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...)) = 0;
};

class InstructionProfiler
{
public:
    // src: PC_PDB_2019 0x141a2f970
    void dump(lua_State* s, void (*log)(lua_State*, const char*, ...));

    OpcodeProfiler* m_opcodes[92];
};

void InstructionProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
{
    log(s, DAT_142df8c30);

    OpcodeProfiler* sorted[92];
    for (int i = 0; i < 92; ++i)
    {
        sorted[i] = m_opcodes[i];
    }

    qsort(sorted, 92, sizeof(OpcodeProfiler*), FUN_141a323b0);

    for (int i = 0; i < 92; ++i)
    {
        sorted[i]->dump(s, log);
    }
}

}
}
}   // namespace f4m_141a2f970

// @f4 0x141a2fa40
namespace f4m_141a2fa40 {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HashTable
{
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

struct StructInst
{
    void setMetaSlot(lua_State* s, const HksObject* meta);
};

struct HksGlobal
{
    char pad00[0x58];
    GarbageCollector m_collector;       // 0x58
    char pad_c4[0x1d0 - 0x58 - sizeof(GarbageCollector)];
    HashTable* m_typeMetaTable;         // 0x1d0
    char pad1d8[0x208 - 0x1d8];
    HksObject m_typeNames[1];           // 0x208
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

struct Table5 : GenericChunkHeader
{
    void* m_meta;                       // 0x10
};

struct Table7 : GenericChunkHeader
{
    void* pad10;
    void* m_meta;                       // 0x18
};

inline void* metaPointer(const HksObject* meta)
{
    unsigned int type = meta->t & 0xf;
    if (type == 0)
        return 0;
    uintptr_t p = (uintptr_t)meta->v.p;
    if (type == 12)
        p |= 1;
    return (void*)p;
}

void setMetaTable(lua_State* s, const HksObject* o, const HksObject* meta);

// src: PC_PDB_2019 0x141a2fa40
void setMetaTable(lua_State* s, const HksObject* o, const HksObject* meta)
{
    int type = o->t & 0xf;
    switch (type)
    {
    case 5:
        ((Table5*)o->v.p)->m_meta = metaPointer(meta);
        break;
    case 7:
        ((Table7*)o->v.p)->m_meta = metaPointer(meta);
        break;
    case 12:
        ((StructInst*)o->v.p)->setMetaSlot(s, meta);
        {
            GarbageCollector* structGc = &s->m_global->m_collector;
            if (structGc->isMarking())
                structGc->writeBarrier((const GenericChunkHeader*)o->v.p, meta);
        }
        return;
    default:
        s->m_global->m_typeMetaTable->tableInsert(s, &s->m_global->m_typeNames[type + 27], meta);
        return;
    }
    GarbageCollector* gc = &s->m_global->m_collector;
    if (gc->isMarking())
        gc->writeBarrier((const GenericChunkHeader*)o->v.p, meta);
}

}
}
}   // namespace f4m_141a2fa40

// @f4 0x141a2fb50
namespace f4m_141a2fb50 {
// src: PC_PDB_2019 0x141a2fb50
// hkbInternal::hks::non_function_call, ref: Lua 5.1.5 ldo.c:244 tryfuncTM (MIT)

namespace hkbInternal {

struct hksInstruction;
struct lua_State;

enum HksObjectType
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

namespace hks {

struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class InternString;
struct Metatable;
struct HksGlobal;

enum Metamethod
{
    M_MODE = 0,
    M_INDEX = 1,
    M_NEWINDEX = 2,
    M_ADD = 3,
    M_SUB = 4,
    M_MUL = 5,
    M_DIV = 6,
    M_MOD = 7,
    M_POW = 8,
    M_CONCAT = 9,
    M_LEN = 10,
    M_UNM = 11,
    M_LE = 12,
    M_EQ = 13,
    M_LT = 14,
    M_GC = 15,
    M_CALL = 16,
    M_VIZ = 17,
    M_SELF = 18
};

enum StaticStringIndex
{
    STATIC_STRING_START_TYPE = 0x1b
};

class GenericChunkHeader
{
public:
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

} // namespace hks

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

class CallStack
{
public:
    void growApiStack(lua_State* s, int amount);

    void* m_records;
    void* m_lastrecord;
    void* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class StaticStringCache
{
public:
    HksObject m_objects[41];

    HksObject getRegister(int idx)
    {
        return m_objects[idx];
    }
};

struct HksGlobal
{
    uint8_t m_pad0[0x1c8];
    HksObject m_registry;
    uint8_t m_pad1[0x30];
    StaticStringCache m_staticStringCache;
};

struct Metatable
{
    static Metatable* make(const HksObject* obj)
    {
        unsigned int t = obj->t & 0xf;
        if (t == TNIL)
            return 0;
        if (t == TSTRUCT)
            return reinterpret_cast<Metatable*>(reinterpret_cast<uintptr_t>(obj->v.ptr) | 1);
        return reinterpret_cast<Metatable*>(obj->v.ptr);
    }
};

struct HashTable : public ChunkHeader
{
    Metatable* m_meta;

    HksObject getByString(HksObject key) const;
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
};

class StructInst : public ChunkHeader
{
public:
    // PDB declares m_slotStorage[2]; trailing slot 2 holds the metatable at +0x20.
    HksValue m_slotStorage[3];

    Metatable* getMetatable() const
    {
        return reinterpret_cast<Metatable*>(m_slotStorage[2].ptr);
    }
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);

} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks {

inline HksObjectType objType(HksObject o)
{
    return static_cast<HksObjectType>(o.t & 0xf);
}

inline HashTable* objTable(HksObject o)
{
    return o.v.table;
}

inline UserData* objUserData(HksObject o)
{
    return o.v.userData;
}

inline StructInst* objStruct(HksObject o)
{
    return o.v.tstruct;
}

inline Metatable* getmetatable(lua_State* s, const HksObject* obj)
{
    HksObjectType type = objType(*obj);
    switch (type)
    {
    case TTABLE:
        return objTable(*obj)->m_meta;
    case TUSERDATA:
        return objUserData(*obj)->m_meta;
    case TSTRUCT:
        return objStruct(*obj)->getMetatable();
    default:
    {
        HksObject mtObj;
        mtObj = s->m_global->m_registry.v.table->getByString(
            s->m_global->m_staticStringCache.getRegister(STATIC_STRING_START_TYPE + type));
        return Metatable::make(&mtObj);
    }
    }
}

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end)
{
    if (arg_end + 1 > s->m_apistack.alloc_top)
    {
        ptrdiff_t arg_end_off = arg_end - s->m_apistack.bottom;
        ptrdiff_t func_off = func - s->m_apistack.bottom;
        s->m_callStack.growApiStack(s, 1);
        arg_end = s->m_apistack.bottom + arg_end_off;
        func = s->m_apistack.bottom + func_off;
    }

    for (HksObject* p = arg_end - 1; p >= func; --p)
    {
        *(p + 1) = *p;
    }
    ++arg_end;

    Metatable* mt = getmetatable(s, func);
    if (mt)
    {
        HksObject tm = HKS_METATABLE_GET(s, mt, M_CALL);
        if (objType(tm) != TNIL)
            *func = tm;
    }

    return arg_end;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2fb50

// @f4 0x141a2fcd0
namespace f4m_141a2fcd0 {
struct Object_141a2fcd0 {
    uint64_t first;                    
    uint64_t second;                   
};

struct Stack_141a2fcd0 {
    uint8_t unk00[0x18];               
    void* array;                       
    uint8_t unk20[0x28];               
    Object_141a2fcd0* cursor;            
    uint8_t unk50[0x08];               
    Object_141a2fcd0* limit;             
};

void FUN_141a076a0(void* array, Stack_141a2fcd0* stack, uint32_t count);
void FUN_141a03690(Stack_141a2fcd0* stack, uint32_t count, uint32_t index);

Object_141a2fcd0* FUN_141a2fcd0(Object_141a2fcd0* result, Stack_141a2fcd0* stack,
                              const Object_141a2fcd0* __restrict a,
                              const Object_141a2fcd0* __restrict b,
                              const Object_141a2fcd0* __restrict c)
{
    uint64_t aFirst = a->first;
    uint64_t aSecond = a->second;
    uint64_t bFirst = b->first;
    uint64_t bSecond = b->second;
    uint64_t cFirst = c->first;
    uint64_t cSecond = c->second;

    if (stack->cursor + 3 > stack->limit)
        FUN_141a076a0(&stack->array, stack, 3);

    Object_141a2fcd0* cur = stack->cursor;
    cur[0].first = aFirst;
    cur[1].first = bFirst;
    cur[2].first = cFirst;
    cur[0].second = aSecond;
    cur[1].second = bSecond;
    cur[2].second = cSecond;
    stack->cursor = cur + 3;
    FUN_141a03690(stack, 2u, 2u - 1);

    Object_141a2fcd0* top = stack->cursor;
    uint64_t lastFirst = (top - 1)->first;
    uint64_t lastSecond = (top - 1)->second;
    stack->cursor -= 1;
    Object_141a2fcd0* __restrict out = result;
    out->first = lastFirst;
    out->second = lastSecond;
    return out;
}
}   // namespace f4m_141a2fcd0

// @f4 0x141a2fda0
namespace f4m_141a2fda0 {
// src: PC_PDB_2019 0x141a2fda0

struct HksObj
{
    unsigned __int64 mWord0;
    unsigned __int64 mWord1;
};

struct LuaState
{
    unsigned __int64 mPad[9];
    HksObj* mStack;
};

struct HksInstruction;

extern "C" char DAT_142df8b10[0x30];
extern "C" char DAT_142df8ae8[0x28];

inline bool hasValue(HksObj aValue) { return ((unsigned int)aValue.mWord0 & 0xf) != 0; }

extern "C" HksObj FUN_141a32180(LuaState* apState, const HksObj* apObject, unsigned int aMeta);
extern "C" const char* FUN_141a04190(LuaState* apState, unsigned int aType);
extern "C" int FUN_141a0f9f0(LuaState* apState, const char* apFormat, ...);
extern "C" void FUN_141a2e3a0(LuaState* apState, void* apBase, int aCount, const HksInstruction* apInstruction);

// src: PC_PDB_2019 0x141a2fda0
void FUN_141a2fda0(LuaState* apState, const HksObj* apLeft, const HksObj* apRight, unsigned int aMeta,
                   const char* apName, const HksInstruction* apInstruction)
{
    LuaState* L = apState;
    const HksObj* left = apLeft;
    const HksObj* right = apRight;
    unsigned int meta = aMeta;

    HksObj found;
    {
        found = FUN_141a32180(L, left, meta);
        if (!hasValue(found))
            found = FUN_141a32180(L, right, meta);
        if (!hasValue(found))
        {
            if ((unsigned int)(meta - 0xa) > 1)
            {
                const char* rightType = FUN_141a04190(L, (unsigned int)right->mWord0 & 0xf);
                const char* leftType = FUN_141a04190(L, (unsigned int)left->mWord0 & 0xf);
                FUN_141a0f9f0(L, DAT_142df8b10, apName, leftType, apName, rightType);
            }
            else
            {
                const char* leftType = FUN_141a04190(L, (unsigned int)left->mWord0 & 0xf);
                FUN_141a0f9f0(L, DAT_142df8ae8, apName, apName, leftType);
            }
        }
    }

    HksObj* stackBase = L->mStack;

    HksObj* dst = stackBase;
    HksObj leftObj = *left;
    HksObj rightObj = *right;
    dst[0] = found;
    dst[1] = leftObj;
    dst[2] = rightObj;
    unsigned int count = 2;
    L->mStack = stackBase + 3;
    FUN_141a2e3a0(L, (void*)(unsigned __int64)count, count - 1, apInstruction);
}
}   // namespace f4m_141a2fda0

// @f4 0x141a2fef0
namespace f4m_141a2fef0 {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		uint32_t t;      // 00
		uint32_t pad04;  // 04
		uint64_t v;      // 08
	};

	inline int hks_obj_type(HksObject o) { return o.t & 0xF; }

	const char* hksi_lua_typename(lua_State* s, int t);
	int hksi_luaL_error(lua_State* s, const char* fmt, ...);

	namespace hks
	{
		enum Metamethod {};

		HksObject getcomphandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event);
		HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);

		// src: PC_PDB_2019 0x141a2fef0
		HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op)
		{
			HksObject tm;
			tm = getcomphandler(s, bv, cv, event);
			if (hks_obj_type(tm) == 0)
				hksi_luaL_error(s, "operator %s is not supported for %s %s %s", op, hksi_lua_typename(s, bv->t & 0xF), op, hksi_lua_typename(s, cv->t & 0xF));
			return tm;
		}
	}
}
}   // namespace f4m_141a2fef0

// @f4 0x141a2ffa0
namespace f4m_141a2ffa0 {
namespace hkbInternal
{
	struct HksValue
	{
		union
		{
			int i;
			double n;
			void* ptr;
			unsigned int native;
		};
	};

	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		HksValue v;
	};

	struct lua_State;

	namespace hks
	{
		enum Metamethod
		{
			METAMETHOD_INVALID = 0
		};
	}

	// src: reasoned
	static bool hasType(HksObject obj)
	{
		return (obj.t & 0xF) != 0;
	}
}

extern hkbInternal::HksObject DAT_145b0a498;

extern "C" hkbInternal::HksObject FUN_141a32180(hkbInternal::lua_State* s, hkbInternal::HksObject const* obj,
												hkbInternal::hks::Metamethod event);

namespace hkbInternal
{
	namespace hks
	{
		// src: PC_PDB_2019 0x141a2ffa0
		HksObject getcomphandler(lua_State* s, HksObject const* op1, HksObject const* op2, Metamethod event)
		{
			HksObject result;
			if (((op1->t ^ op2->t) & 0xF) != 0)
			{
				result = DAT_145b0a498;
				return result;
			}

			HksObject handler1 = FUN_141a32180(s, op1, event);
			if (hasType(handler1))
			{
				HksObject handler2 = FUN_141a32180(s, op2, event);
				if (hasType(handler2) && ((handler1.t ^ handler2.t) & 0xF) == 0
					&& handler1.v.native == handler2.v.native)
				{
					result = handler1;
					return result;
				}
			}
			result = DAT_145b0a498;
			return result;
		}
	}
}
}   // namespace f4m_141a2ffa0
