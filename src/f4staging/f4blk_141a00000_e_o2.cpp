// src/f4staging/f4blk_141a00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x141a0e150
namespace f4m_141a0e150 {
// src: PC_PDB_2019 0x141a0e150

namespace hkbInternal
{
namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header[2];
};

struct HksGlobal
{
    // The script-global layout is engine-internal and not part of the shared include set; only
    // the prototype counter that StructUtil bounds-checks is modelled.
    unsigned __int64 m_internals[0x3c];
    unsigned short m_numProtos;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
namespace StructUtil
{
int canAddAnotherProto(lua_State* s)
{
    unsigned short numProtos = s->m_global->m_numProtos;
    ++numProtos;
    return numProtos < 0x400;
}
}
}
}
}   // namespace f4m_141a0e150

// @f4 0x141a0e180
namespace f4m_141a0e180 {
struct SubObject_141a0e180
{
    uint8_t unk00[0x58];                 
    uint64_t unk58;                      
};

struct Context_141a0e180
{
    uint8_t unk00[0x10];                 
    SubObject_141a0e180* sub;            
};

struct Element_141a0e180
{
    uint8_t unk00;                       
    uint8_t unk01;                       
    uint8_t unk02[0x16];                 
};

struct Param_141a0e180
{
    uint64_t index;                      
    uint32_t unk08;                      
    uint32_t unk0c;                      
    uint8_t unk10[0x08];                 
    Element_141a0e180 elements[1];       
};

struct Result_141a0e180
{
    uint8_t unk00[0x10];                 
    void* unk10;                         
    Param_141a0e180* unk18;              
    uint8_t unk20[0x08];                 
    void* unk28;                         
};

extern "C" {
extern uint8_t DAT_142dfb0b0;

void* FUN_141a0e270(Context_141a0e180* context, Param_141a0e180* param, uint32_t arg3, uint32_t arg4);
void FUN_141a0f9f0(Context_141a0e180* context, void* message);
void* FUN_141a1b560(Context_141a0e180* context, uint32_t arg3, uint32_t arg4);
void FUN_141a0a3d0(void* slot, void* value);
Result_141a0e180* FUN_141a1b390(Context_141a0e180* context, uint64_t size, uint32_t flags);
void FUN_141a0a3f0(void* slot);
}

void* FUN_141a0e180(Context_141a0e180* context, Param_141a0e180* param, uint32_t arg3, uint32_t arg4)
{
    if (arg3 == 0 && arg4 == 0)
        return FUN_141a0e270(context, param, arg3, arg4);

    if (param->unk0c == 0)
        FUN_141a0f9f0(context, &DAT_142dfb0b0);

    void* value = FUN_141a1b560(context, arg3, arg4);
    FUN_141a0a3d0(&context->sub->unk58, value);

    uint64_t index = param->index;
    uint32_t code = param->elements[index].unk01;
    uint64_t size = (uint64_t)code * 8 + 0x18;
    Result_141a0e180* result = FUN_141a1b390(context, size, 20);
    if (result != 0)
    {
        result->unk10 = 0;
        result->unk18 = param;
    }
    else
    {
        result = 0;
    }
    memset(&result->unk20, 0, size - 0x20);
    result->unk28 = value;
    FUN_141a0a3f0(&context->sub->unk58);
    return result;
}
}   // namespace f4m_141a0e180

// @f4 0x141a0e270
namespace f4m_141a0e270 {
struct Source_141a0e270 {
    uint64_t count;
    uint8_t unk08[0x11];
    uint8_t field19;
};

struct Result_141a0e270 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Source_141a0e270* source;
};

void* FUN_141a1b390(void* allocator, uint64_t size, uint32_t align);

Result_141a0e270* FUN_141a0e270(void* allocator, Source_141a0e270* source)
{
    uint64_t index = source->count;
    uint64_t extra = index * 3;
    uint8_t field = *(uint8_t*)((uint8_t*)source + extra * 8 + 0x19);
    uint64_t size = (uint64_t)field * 8 + 0x18;

    Result_141a0e270* result = (Result_141a0e270*)FUN_141a1b390(allocator, size, 0x14);
    if (result)
    {
        result->unk10 = 0;
        result->source = source;
    }
    else
    {
        result = 0;
    }

    memset((uint8_t*)result + 0x20, 0, size - 0x20);
    return result;
}
}   // namespace f4m_141a0e270

// @f4 0x141a0e2f0
namespace f4m_141a0e2f0 {
extern const char* const DAT_14383b5d0[15];

namespace hkbInternal
{
enum HksObjectType : int;

namespace hks
{
class InternString {
public:
    const char* Data() const {
        // The string characters follow the chunk header, length, and hash.
        return reinterpret_cast<const char*>(this) + 0x14;
    }
};

namespace StructUtil
{
// src: PC_PDB_2019 0x141a0e2f0
HksObjectType resolveType(InternString* name)
{
    size_t index = 0;
    const char* text = name->Data();
    for (; index < _countof(DAT_14383b5d0); ++index) {
        if (strcmp(DAT_14383b5d0[index], text) == 0)
            return static_cast<HksObjectType>(index - 2);
    }
    return static_cast<HksObjectType>(-1);
}
}
}
}
}   // namespace f4m_141a0e2f0

// @f4 0x141a0e340
namespace f4m_141a0e340 {
namespace hkbInternal {

struct lua_State;
enum HksObjectType { HKS_TYPE_STRUCT = 12 };

struct HksObject
{
    unsigned int t;
    union { void* p; unsigned char* b; } v;
};

namespace hks {

class StructProto;

void FUN_141a36b40(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, HksObjectType actualType, const StructProto* actualProto, const char* fmt, va_list args);

namespace StructUtil {

// src: PC_PDB_2019 0x141a0e340
void throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...);

}

}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

void StructUtil::throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    HksObjectType actualType = (HksObjectType)(actual->t & 0xf);
    const StructProto* actualProto;
    if (actualType == HKS_TYPE_STRUCT)
        actualProto = *(const StructProto**)(*(unsigned char**)&actual->v + 0x18);
    else
        actualProto = 0;
    FUN_141a36b40(s, expectedType, expectedProto, actualType, actualProto, fmt, args);
}
}   // namespace f4m_141a0e340

// @f4 0x141a0e390
namespace f4m_141a0e390 {
extern "C" __int64 FUN_141a0df00(__int64, uint32_t);
extern "C" int FUN_141a36b40(__int64, int, __int64, int, __int64, __int64, __int64);

__forceinline void Help_1(__int64 slot, __int64& proto1, __int64 state)
{
    uint32_t arg = *(uint16_t*)((char*)slot + 8);
    proto1 = FUN_141a0df00(state, arg);
}

static inline void Help_2(uint8_t& valueType, __int64& slot, __int64& proto1, __int64& state, uint32_t& slotType, __int64& proto2, __int64& fmt, va_list& args)
{
    if ((valueType & valueType) == 12)
    {
        Help_1(slot, proto1, state);
    }
    FUN_141a36b40(state, valueType, proto1, (int)slotType, proto2, fmt, (__int64)args);
}

static __forceinline void Help_3(va_list& args)
{
    va_end(args);
}

void FUN_141a0e390(__int64 state, __int64 slot, __int64 object, __int64 format, ...)
{
    __int64 fmt;
    fmt = format;
    va_list args;
    va_start(args, format);
    {
      uint32_t slotType = *(uint32_t*)object & 0xf;

      __int64 proto2;
      __int64 proto = 0;
      if (slotType == 12)
      {
          __int64 holder = *(__int64*)((char*)object + 8);
          proto2 = *(__int64*)((char*)holder + 0x18);
      }
      else
      {
          proto2 = proto;
      }
      auto t1 = (char*)slot;
      uint8_t valueType = *(uint8_t*)(t1 + 0xa);
      Help_2(valueType, slot, (proto), state, slotType, proto2, fmt, args);
    }
    Help_3(args);
}
}   // namespace f4m_141a0e390

// @f4 0x141a0e420
namespace f4m_141a0e420 {
// src: PC_PDB_2019 0x141a0e420

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;
struct HksGlobal;
struct UpValue;

namespace hks {

struct ApiStack {
    HksObject* m_top;     // +0x00
    HksObject* m_base;    // +0x08
    HksObject* m_end;     // +0x10
    HksObject* m_bottom;  // +0x18
    void push(const HksObject& o) { HksObject* t = m_top; *t = o; m_top = t + 1; }
};

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    void*             m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48 (32 bytes) -> +0x68
    UpValue*           pending;      // +0x68
    HksObject          globals;      // +0x70
};

struct luaL_Reg {
    const char* m_name;
    int (*m_func)(lua_State*);
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int n);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, uint32_t hash);
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value);

int vm_intern_next(lua_State* s);
int vm_intern_inext(lua_State* s);

int luaopen_base(lua_State* s);

} // namespace hkbInternal

extern const hkbInternal::luaL_Reg DAT_142df54f0[];
extern const char DAT_142dfb444[];
extern int FUN_141a37fd0(hkbInternal::lua_State* s);
extern int FUN_141a380b0(hkbInternal::lua_State* s);
extern int FUN_141a38040(hkbInternal::lua_State* s);
extern int DAT_141a2ddb0(hkbInternal::lua_State* s);
extern int FUN_141a38870(hkbInternal::lua_State* s, int (*cfunc)(hkbInternal::lua_State*),
                          const char* name, int (*intern)(hkbInternal::lua_State*), const char* helper);
extern int FUN_141a0e600(hkbInternal::lua_State* s);

int hkbInternal::luaopen_base(hkbInternal::lua_State* s)
{
    s->m_apistack.push(s->globals);
    hkbInternal::hksL_register(s, 0, DAT_142df54f0, 1);

    FUN_141a38870(s, FUN_141a37fd0, "pairs", &hkbInternal::vm_intern_next, "pairs helper");
    FUN_141a38870(s, FUN_141a380b0, "ipairs", &hkbInternal::vm_intern_inext, "ipairs helper");
    FUN_141a38870(s, FUN_141a38040, "hpairs", DAT_141a2ddb0, "next helper");

    hkbInternal::HksObject gkey = hkbInternal::hks_obj_newlstringhashed(s, DAT_142dfb444, 2, 0x29090168u);
    s->m_apistack.push(gkey);
    s->m_apistack.push(s->globals);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal::HksObject vkey = hkbInternal::hks_obj_newlstringhashed(s, "_VERSION", 8, 0x6a79c2f4u);
    s->m_apistack.push(vkey);
    hkbInternal::HksObject vval = hkbInternal::hks_obj_newlstringhashed(s, "$release r$build", 16, 0xc0fdaf83u);
    s->m_apistack.push(vval);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    FUN_141a0e600(s);
    return 2;
}
}   // namespace f4m_141a0e420

// @f4 0x141a0e600
namespace f4m_141a0e600 {
extern unsigned char DAT_142df4230[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0e600(void* apArg1)
{
    FUN_141a10be0(apArg1, "coroutine", DAT_142df4230, 1);
    return 1;
}
}   // namespace f4m_141a0e600

// @f4 0x141a0e630
namespace f4m_141a0e630 {
extern unsigned char DAT_142df5270[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0e630(void* apArg1)
{
    FUN_141a10be0(apArg1, "table", DAT_142df5270, 1);
    return 1;
}
}   // namespace f4m_141a0e630

// @f4 0x141a0e660
namespace f4m_141a0e660 {
extern unsigned char DAT_142df49c0[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0e660(void* apArg1)
{
    FUN_141a10be0(apArg1, "struct", DAT_142df49c0, 1);
    return 1;
}
}   // namespace f4m_141a0e660

// @f4 0x141a0e690
namespace f4m_141a0e690 {
namespace hkbInternal
{
struct lua_State;
struct HksFile;
struct _iobuf;
struct luaL_Reg;
struct HashTable;

namespace hks
{
// src: reasoned names for the garbage collector's chunk links and flags
class ChunkHeader
{
public:
    ChunkHeader* next;
    unsigned int flags;
};

struct HksGlobal;
struct UpValue;
}

// src: reasoned names for a closure and its environment table
struct HksClosure : hks::ChunkHeader
{
    void* function;
    HashTable* environment;
};

// src: reasoned names for the tagged values on the Lua stack
enum HksType
{
    HKS_TTABLE = 5
};

struct HksObject
{
    HksType type;
    union
    {
        HashTable* table;
        HksClosure* closure;
    } value;
};

namespace hks
{
// src: reasoned names for the call records and stack boundaries
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        HksObject* top;
        const void* returnAddress;
    };

    ActivationRecord* base;
    ActivationRecord* limit;
    ActivationRecord* current;
    HksObject* stack;
    HksObject* stackLimit;
    HksObject* stackTop;

    // src: PC_PDB_2019 0x141a4f920
    int getLevel() const
    {
        return static_cast<int>(current - base);
    }
};

// src: reasoned names for the API stack pointers
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};
}

// src: PC_PDB_2019 0x141a0e690
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

int luaL_newmetatable(lua_State* s, const char* name);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, size_t length, unsigned int hash);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);
void hksL_register(lua_State* s, const char* name, const luaL_Reg* functions, int upvalues);
HksFile* hksf_wrapFileHandle(_iobuf* stream, lua_Alloc allocator, void* allocatorUD);
void hks_obj_rawseti(lua_State* s, const HksObject* table, int index, const HksObject* value);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* value);
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);
int hksi_lua_error(lua_State* s);
void hks_obj_gc_write_barrier(lua_State* s, hks::ChunkHeader* object, const HksObject* value);
void hksi_lua_setfield(lua_State* s, int tableIndex, const char* key);

namespace hks
{
void createFileHandle(lua_State* s, void* file, int handleType);
}

int luaopen_io(lua_State* s);
}

extern void FUN_141a03300(hkbInternal::lua_State* s, int arrayCapacity, int hashCapacity);
extern hkbInternal::lua_Alloc FUN_141a03340(hkbInternal::lua_State* s, void** allocatorUD);
extern const hkbInternal::luaL_Reg DAT_142df5310[];
extern const hkbInternal::luaL_Reg DAT_142df51b0[];
extern const char DAT_142df60f8[];

// src: PC_PDB_2019 0x141a0e690
int hkbInternal::luaopen_io(lua_State* s)
{
    luaL_newmetatable(s, "FILE*");

    HksObject indexName = hks_obj_newlstringhashed(s, "__index", 7, 0xf6fa1f49);
    HksObject* indexSlot = s->m_apistack.top;
    *indexSlot = indexName;
    s->m_apistack.top = indexSlot + 1;

    HksObject* top = s->m_apistack.top;
    *top = top[-2];
    s->m_apistack.top = ++top;
    hks_obj_settable(s, top - 3, top - 2, top - 1);
    s->m_apistack.top -= 2;
    hksL_register(s, NULL, DAT_142df5310, 1);
    --s->m_apistack.top;

    FUN_141a03300(s, 3, 0);
    void* allocatorUD;
    lua_Alloc allocator = FUN_141a03340(s, &allocatorUD);

    FILE* output = stdout;
    void* allocatorContext = allocatorUD;
    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(output), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 2, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stdin), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 1, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stderr), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 3, top - 1);
    --s->m_apistack.top;

    if (s->m_callStack.getLevel() < 0)
    {
        hksi_lua_pushlstring(s, "no calling environment", sizeof("no calling environment") - 1);
        hksi_lua_error(s);
    }

    HksObject* base = s->m_apistack.base;
    top = s->m_apistack.top;
    HksObject* environment = &s->m_cEnv;
    HksClosure* caller = base[-1].value.closure;
    HksObject* newEnvironment = top - 1;
    HashTable* callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    *environment = *newEnvironment;
    HksClosure* closure = s->m_apistack.base[-1].value.closure;
    closure->environment = newEnvironment->value.table;
    hks_obj_gc_write_barrier(s, closure, newEnvironment);
    s->m_apistack.top = newEnvironment;

    hksL_register(s, DAT_142df60f8, DAT_142df51b0, 1);

    caller = s->m_apistack.base[-1].value.closure;
    top = s->m_apistack.top;
    callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 2, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdout");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.value.table = callerEnvironment;
    s->m_cEnv.type = HKS_TTABLE;
    hks_obj_rawgeti(s, environment, 1, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdin");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 3, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stderr");

    return 1;
}
}   // namespace f4m_141a0e690

// @f4 0x141a0e9e0
namespace f4m_141a0e9e0 {
extern unsigned char DAT_142df42f0[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0e9e0(void* apArg1)
{
    FUN_141a10be0(apArg1, "os", DAT_142df42f0, 1);
    return 1;
}
}   // namespace f4m_141a0e9e0

// @f4 0x141a0ea10
namespace f4m_141a0ea10 {
// Havok Script (hks) string library: luaopen_string, as Lua 5.1's lstrlib.c, with hks's precompiled
// string.format pattern and its stack inlines.
namespace hkbInternal
{
    struct lua_State;
    typedef int (*lua_CFunction)(lua_State* L);

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    namespace hks
    {
        struct rg_state;
        rg_state* parse_pattern(lua_State* L, const char* pattern, size_t len, int flags, char* error);
    }

    void hksL_register(lua_State* L, const char* libname, const luaL_Reg* l, int nup);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);
    void hks_pushcclosure(lua_State* L, lua_CFunction fn, int n, const char* name, int treatAsStatic, int unk);
    void hks_obj_settable(lua_State* L, const HksObject* t, const HksObject* k, const HksObject* v);
    int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);
    void lua_createtable(lua_State* L, int narr, int nrec);
}

extern const hkbInternal::luaL_Reg DAT_142df4760[];   // strlib
extern const char* DAT_14383b848;                     // the pattern string.format scans its format strings with
int FUN_141a40010(hkbInternal::lua_State* L);         // str_format

namespace hkbInternal
{
    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    // t[k] = v for t at idx, k and v the two top values; pops k and v
    __forceinline void hksi_lua_settable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_settable(L, top + idx, top - 2, top - 1);
        L->m_top -= 2;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int objindex)
    {
        HksObject* const& top = L->m_top;
        const HksObject* obj = top + objindex;
        if (obj >= L->m_base)
        {
            hks_obj_setmetatable(L, obj, L->m_top - 1);
            L->m_top -= 1;
        }
    }

    __forceinline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    __forceinline void createmetatable(lua_State* L)
    {
        hksi_lua_pushlstring(L, "__index", sizeof("__index") - 1);
        lua_createtable(L, 0, 1);   // create metatable for strings
        hksi_lua_pushvalue(L, -2);   // a dummy string
        hksi_lua_pushvalue(L, -4);   // string library...
        hksi_lua_settable(L, -3);   // ...is the __index metamethod
        hksi_lua_setmetatable(L, -2);   // set the string metatable
        hksi_lua_pop(L, 1);   // pop dummy string
    }

    // src: PC_PDB_2019 0x141a0ea10
    int luaopen_string(lua_State* L)
    {
        hksL_register(L, "string", DAT_142df4760, 1);
        hksi_lua_pushlstring(L, "format", sizeof("format") - 1);
        hks::parse_pattern(L, DAT_14383b848, strlen(DAT_14383b848), 0, 0);   // precompiled format pattern, the upvalue
        hks_pushcclosure(L, FUN_141a40010, 1, "string.format", 1, 0);
        hksi_lua_settable(L, -3);   // string.format
        createmetatable(L);
        return 1;
    }
}
}   // namespace f4m_141a0ea10

// @f4 0x141a0eb60
namespace f4m_141a0eb60 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    union {
        float number;
        double real;
        void* pointer;
    } value;
};

struct luaL_Reg {
    const char* name;
    void* func;
};

namespace hks {
struct ChunkHeader { char data[16]; };
struct ApiStack { HksObject* top; };
}

struct lua_State {
    hks::ChunkHeader header;
    void* m_global;
    char m_callStack[48];
    hks::ApiStack m_apistack;
    char rest[128];
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int nup);
void hksi_lua_setfield(lua_State* s, int idx, const char* name);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

}

extern const hkbInternal::luaL_Reg DAT_142df4060[];
extern const char DAT_142df5778[];
extern const char DAT_142df5710[];
extern const char DAT_142dfb99c[];
extern const char DAT_142dfb9a0[];
extern const char DAT_142dfb9a8[];
extern double* DAT_142c17ce8;

// src: PC_PDB_2019 0x141a0eb60
namespace hkbInternal {
int luaopen_math(lua_State* s)
{
    hksL_register(s, DAT_142df5778, DAT_142df4060, 1);

    HksObject* t = s->m_apistack.top;
    t->value.number = 3.14159265358979323846f;
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, DAT_142dfb99c);

    t = s->m_apistack.top;
    t->value.number = static_cast<float>(*DAT_142c17ce8);
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, DAT_142dfb9a0);

    HksObject table = s->m_apistack.top[-1];
    hksi_lua_pushlstring(s, DAT_142df5710, 4);
    HksObject key = s->m_apistack.top[-1];
    HksObject fmod = hks_obj_getfield(s, table, key);
    HksObject* t2 = s->m_apistack.top;
    t2[-1] = fmod;
    s->m_apistack.top = t2;
    hksi_lua_setfield(s, -2, DAT_142dfb9a8);
    return 1;
}
}
}   // namespace f4m_141a0eb60

// @f4 0x141a0ec80
namespace f4m_141a0ec80 {
extern unsigned char DAT_142df43e0[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0ec80(void* apArg1)
{
    FUN_141a10be0(apArg1, "debug", DAT_142df43e0, 1);
    return 1;
}
}   // namespace f4m_141a0ec80

// @f4 0x141a0ecb0
namespace f4m_141a0ecb0 {
extern unsigned char DAT_142df45d0[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0ecb0(void* apArg1)
{
    FUN_141a10be0(apArg1, "profile", DAT_142df45d0, 1);
    return 1;
}
}   // namespace f4m_141a0ecb0

// @f4 0x141a0ece0
namespace f4m_141a0ece0 {
// src: PC_PDB_2019 0x141a0ece0 hkbInternal::luaopen_package
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State;
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char* name; lua_CFunction func; };
namespace hks {
struct ChunkHeader { char pad[0x10]; };
struct HksGlobal;
struct CallStack { char pad[0x30]; };
struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
}
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  void* pending;
  HksObject globals;
  HksObject m_cEnv;
};
void hksL_register(lua_State* s, const char* libname, const luaL_Reg* l, int nup);
void hks_pushcclosure(lua_State* s, lua_CFunction fn, int n, const char* name, int a, int b);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
void hks_obj_rawset(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
void hksi_lua_setfield(lua_State* s, int idx, const char* k);
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hash);
}
int FUN_141a03300(hkbInternal::lua_State* s, int narr, int nrec);
extern const hkbInternal::luaL_Reg DAT_142df44e0[];
extern const hkbInternal::luaL_Reg DAT_142df4510[];
extern const hkbInternal::luaL_Reg DAT_142df4540[];
namespace hkbInternal {
static inline void PushString(lua_State* s, const char* str, unsigned long long l, unsigned int h)
{
  HksObject o = hks_obj_newlstringhashed(s, str, l, h);
  HksObject* t = s->m_apistack.top;
  *t = o;
  s->m_apistack.top = t + 1;
}
int luaopen_package(lua_State* s)
{
  HksObject* t = s->m_apistack.top;
  *t = s->globals;
  s->m_apistack.top = t + 1;
  hksL_register(s, 0, DAT_142df44e0, 1);
  s->m_apistack.top -= 1;
  hksL_register(s, "package", DAT_142df4510, 1);
  FUN_141a03300(s, 4, 0);
  for (int i = 0; DAT_142df4540[i].func; i++) {
    hks_pushcclosure(s, DAT_142df4540[i].func, 0, DAT_142df4540[i].name, 1, 0);
    hks_obj_rawseti(s, s->m_apistack.top - 2, i + 1, s->m_apistack.top - 1);
    s->m_apistack.top -= 1;
  }
  hksi_lua_setfield(s, -2, "loaders");
  luaL_findtable(s, -10000, "_LOADED", 2);
  hksi_lua_setfield(s, -2, "loaded");
  PushString(s, "preload", 7, 0x4f73d2f3);
  FUN_141a03300(s, 0, 1);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "path", 4, 0x3658f3c4);
  PushString(s, ".\\?.lua;!\\?.lua;!\\init.lua;", 0x1b, 0x36f295cb);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "cpath", 5, 0xc7ffc163);
  PushString(s, ".\\?.dll;!\\?.dll;!\\loadall.dll;", 0x1e, 0x4bde614a);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  return 1;
}
}
}   // namespace f4m_141a0ece0

// @f4 0x141a0efd0
namespace f4m_141a0efd0 {
extern unsigned char DAT_142df4590[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0efd0(void* apArg1)
{
    FUN_141a10be0(apArg1, "havokscript", DAT_142df4590, 1);
    return 1;
}
}   // namespace f4m_141a0efd0
