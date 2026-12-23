// src/f4staging/f4blk_141a30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// @f4 0x141a3c100
namespace f4m_141a3c100 {
namespace hkbInternal {

struct HksFile;

// A value recorded in the state's setvbuf result area. src: PC_PDB_2019 layout (16-byte slots).
struct VbufResult {
    int kind;
    int unused0;
    int number;
    int unused1;
};

struct lua_State {
    char unused[0x48];
    VbufResult* results;
    VbufResult* resultsEnd;
};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
int luaL_checkoption(lua_State* L, int idx, const char* def, const char* const* const lst);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_setVbuf(HksFile* file, char* buffer, int mode, size_t size);

}

extern const char* const DAT_14383b828[];   // setvbuf mode names
extern int DAT_142df4680[];                 // setvbuf mode values

void FUN_141a3ad10(hkbInternal::lua_State* L, int code);

// src: PC_PDB_2019 0x141a3c100
int FUN_141a3c100(hkbInternal::lua_State* L)
{
    hkbInternal::HksFile* file = *(hkbInternal::HksFile**)hkbInternal::luaL_checkudata(L, 1, "FILE*");
    const int option = hkbInternal::luaL_checkoption(L, 2, 0, DAT_14383b828);
    const int amount = hkbInternal::luaL_optinteger(L, 3, 512);
    if (!file)
        return hkbInternal::luaL_error(L, "file already closed");

    hkbInternal::VbufResult* it = L->results;
    hkbInternal::VbufResult* const end = L->resultsEnd;
    for (; it < end; ++it)
        it->kind = 0;
    L->results = end;

    const int status = hkbInternal::hksf_setVbuf(file, 0, DAT_142df4680[option], amount);
    hkbInternal::VbufResult* out = L->results;
    if (status) {
        out->kind = 0;
        ++out;
        L->results = out;
        FUN_141a3ad10(L, 0);
        return 3;
    }
    out->number = 1;
    out->kind = 1;
    ++out;
    L->results = out;
    return 1;
}
}   // namespace f4m_141a3c100

// @f4 0x141a3c210
namespace f4m_141a3c210 {
struct HksObject
{
    int m_type;
    uint8_t m_pad0[4];
    uint64_t m_value;
};

struct FileUserdata
{
    void* m_file;
};

struct lua_State
{
    uint8_t m_pad0[0x48];
    HksObject* m_top;
    HksObject* m_end;
};

struct Object2
{
    int m0;
};

extern "C" FileUserdata* FUN_141a0f8d0(lua_State*, int, const char*);
extern "C" HksObject FUN_141a0ac90(lua_State*, const char*, size_t, unsigned int);
extern "C" const char* FUN_141a033e0(lua_State*, const char*, ...);

int FUN_141a3c210(lua_State* L)
{
    FileUserdata* userdata = FUN_141a0f8d0(L, 1, "FILE*");

    void* endValue = L->m_end;
    if ((void*)L->m_top < (void*)L->m_end)
    {
        void* beginValue = L->m_top;
        void* finalValue = L->m_end;
        Object2* current = (Object2*)beginValue;
        do
        {
            current->m0 = 0;
            current = (Object2*)((uint8_t*)current + 0x10);
        } while ((void*)current < (void*)finalValue);
        endValue = finalValue;
    }
    L->m_top = (HksObject*)endValue;

    if (userdata->m_file == 0)
    {
        HksObject value = FUN_141a0ac90(L, "file (closed)", 13, 0x377b9582u);
        HksObject* top = L->m_top;
        *top++ = value;
        L->m_top = top;
        return 1;
    }

    FUN_141a033e0(L, "file (%p)", userdata);
    return 1;
}
}   // namespace f4m_141a3c210

// @f4 0x141a3c2c0
namespace f4m_141a3c2c0 {
namespace hkbInternal
{
    struct TValue
    {
        int tt;
        char pad04[0xc];
    };

    struct lua_State
    {
        char pad00[0x48];
        TValue* top;            // 0x48
    };

    struct HksFile;

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);

    const char* luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
    const char* luaL_optlstring(lua_State* L, int idx, const char* def, unsigned __int64* len);
    HksFile* hksf_popen(const char* name, const char* mode, lua_Alloc alloc, void* ud);
}

extern const char DAT_142c4bf28[];
hkbInternal::lua_Alloc FUN_141a03340(hkbInternal::lua_State* L, void** ud);
void FUN_141a3ad10(hkbInternal::lua_State* L, const char* name);
void FUN_141a3adc0(hkbInternal::lua_State* L, hkbInternal::HksFile* file, int isPipe);

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a3c2c0
        int io_popen(lua_State* s)
        {
            const char* name = luaL_checklstring(s, 1, 0);
            const char* mode = luaL_optlstring(s, 2, DAT_142c4bf28, 0);
            void* allocatorUD;
            lua_Alloc alloc = FUN_141a03340(s, &allocatorUD);
            HksFile* file = hksf_popen(name, mode, alloc, allocatorUD);
            if (!file)
            {
                TValue* top = s->top;
                top->tt = 0;
                s->top = top + 1;
                FUN_141a3ad10(s, name);
                return 3;
            }
            FUN_141a3adc0(s, file, 1);
            return 1;
        }
    }
}
}   // namespace f4m_141a3c2c0

// @f4 0x141a3c380
namespace f4m_141a3c380 {
// src: PC_PDB_2019 0x141a3c380
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float FUN_141a0f6e0(lua_State* L, int idx);
int FUN_141a3c380(lua_State* L) {
    float x = FUN_141a0f6e0(L, 1);
    TValue* t = L->top;
    t->type = 3;
    t->n = x * 57.29578f;
    L->top = t + 1;
    return 1;
}
}   // namespace f4m_141a3c380

// @f4 0x141a3c3d0
namespace f4m_141a3c3d0 {
struct PairBuilder_141a3c960;

struct LuaValue_141a3c3d0
{
    int type;              
    uint32_t unk04;        
    float number;          
    uint32_t unk0c;        
    int type2;             
    uint32_t unk14;        
    float number2;         
    uint32_t unk1c;        
};

struct LuaState_141a3c3d0
{
    uint64_t unk00;        
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    uint64_t unk40;        
    LuaValue_141a3c3d0* top; 
};
float FUN_141a0f6e0(PairBuilder_141a3c960*,int);
extern "C" double (*DAT_142c17bc8)(double value, int* exponent);

// src: PC_PDB_2019 0x141a3c3d0
int FUN_141a3c3d0(LuaState_141a3c3d0* state)
{
    int exponent;
    float s = FUN_141a0f6e0((PairBuilder_141a3c960*)state, 1);
    float mantissaFloat = (float)DAT_142c17bc8((double)s, &exponent);

    LuaValue_141a3c3d0* slot = state->top;
    slot->type = 3;
    slot->number = mantissaFloat;
    float exponentFloat = (float)exponent;
    (&slot->type2)[0] = 3;
    slot->number2 = exponentFloat;
    state->top = slot + 1;
    return 2;
}
}   // namespace f4m_141a3c3d0

// @f4 0x141a3c440
namespace f4m_141a3c440 {
struct PairBuilder_141a3c960;

struct EvalContext_141a3c440
{
    uint8_t unk00[0x48];             
    uint8_t* cursor;                 
};
float FUN_141a0f6e0(PairBuilder_141a3c960*,int);
int FUN_141a0f620(EvalContext_141a3c440* context, int mode);

extern "C" double (*DAT_142c17bd0)(double value, int exponent);

int FUN_141a3c440(EvalContext_141a3c440* context)
{
    float mantissa = FUN_141a0f6e0((PairBuilder_141a3c960*)context, 1);
    int exponent = FUN_141a0f620(context, 2);
    float stored = (float)DAT_142c17bd0((double)mantissa, exponent);

    uint8_t* cursor = context->cursor;
    *(int*)cursor = 3;
    cursor += 0x10;
    *(float*)(cursor - 8) = stored;
    context->cursor = cursor;
    return 1;
}
}   // namespace f4m_141a3c440

// @f4 0x141a3c4b0
namespace f4m_141a3c4b0 {
struct PairBuilder_141a3c960;

struct Record_141a3c4b0 {
    int type;                       
    uint32_t unk04;                 
    float value;                    
    uint32_t unk0c;                 
};

struct Context_141a3c4b0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    Record_141a3c4b0* writeCursor;  
    Record_141a3c4b0* base;         
};
float FUN_141a0f6e0(PairBuilder_141a3c960*,int);

int FUN_141a3c4b0(Context_141a3c4b0* context)
{
    int count = (int)(context->writeCursor - context->base);
    float best = FUN_141a0f6e0((PairBuilder_141a3c960*)context, 1);
    for (int i = 2; i <= count; ++i) {
        float candidate = FUN_141a0f6e0((PairBuilder_141a3c960*)context, i);
        if (candidate > best)
            best = candidate;
    }
    Record_141a3c4b0* record = context->writeCursor;
    record->value = best;
    record->type = 3;
    context->writeCursor = record + 1;
    return 1;
}
}   // namespace f4m_141a3c4b0

// @f4 0x141a3c540
namespace f4m_141a3c540 {
struct PairBuilder_141a3c960;

struct Object_141a3c540 {
    uint32_t type;              
    uint32_t unk04;             
    float value;                
    uint32_t unk0c;             
};

struct Container_141a3c540 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    Object_141a3c540* writePtr;  
    Object_141a3c540* base;      
};
float FUN_141a0f6e0(PairBuilder_141a3c960*,int);

int FUN_141a3c540(Container_141a3c540* container)
{
    int count = (int)(container->writePtr - container->base);
    float best = FUN_141a0f6e0((PairBuilder_141a3c960*)container, 1);
    for (int i = 2; i <= count; ++i) {
        float value = FUN_141a0f6e0((PairBuilder_141a3c960*)container, i);
        if (value >= best)
            continue;
        best = value;
    }
    Object_141a3c540* entry = container->writePtr;
    entry->value = best;
    entry->type = 3;
    container->writePtr = entry + 1;
    return 1;
}
}   // namespace f4m_141a3c540

// @f4 0x141a3c5d0
namespace f4m_141a3c5d0 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t unk04;
    float number;
    uint32_t unk0C;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CallStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* bottom;
    HksObject* base;
    HksObject* end;
};

} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int index);

namespace hks {

inline void pushnumber(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->number = n;
    s->m_apistack.top = top + 1;
}

// src: PC_PDB_2019 0x141a3c5d0
int math_modf(lua_State* s)
{
    float integral;
    float fraction = modff(luaL_checknumber(s, 1), &integral);
    pushnumber(s, integral);
    pushnumber(s, fraction);
    return 2;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3c5d0

// @f4 0x141a3c630
namespace f4m_141a3c630 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    union {
        float number;
        uint64_t raw;
    } v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
};

} // namespace hks

struct lua_State {
    uint8_t pad00[0x48];
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int narg);

namespace hks {

// src: PC_PDB_2019 0x141a3c630
int math_rad(lua_State* s) {
    float deg = luaL_checknumber(s, 1);
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = deg * 0.017453292519943295f;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3c630

// @f4 0x141a3c820
namespace f4m_141a3c820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

int FUN_141a0f620(void*, int);
extern "C" __declspec(dllimport) void* __stdcall srand(int);

// src: PC_PDB_2019 0x141a3c820
int math_randomseed(void* s)
{
    int result = FUN_141a0f620(s, 1);
    srand(result);
    return 0;
}
}   // namespace f4m_141a3c820

// @f4 0x141a3c8a0
namespace f4m_141a3c8a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int FUN_141a3c8a0(hkbInternal::lua_State* state)
{
    float value = hkbInternal::luaL_checknumber(state, 1);
    float result = acosf(value);
    hkbInternal::StackValue* stack = state->stack;
    int count = 1;
    stack->type = 3;
    stack->number = result;
    state->stack = stack + 1;
    return count;
}
}   // namespace f4m_141a3c8a0

// @f4 0x141a3c8e0
namespace f4m_141a3c8e0 {
// src: placeholder name FUN_141a3c8e0 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3c8e0(hkbInternal::lua_State *L)
{
	float result = asinf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3c8e0

// @f4 0x141a3c920
namespace f4m_141a3c920 {
// src: placeholder name FUN_141a3c920 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3c920(hkbInternal::lua_State *L)
{
	float result = atanf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3c920

// @f4 0x141a3c960
namespace f4m_141a3c960 {
extern "C" float atan2f(float y, float x);

struct PairEntry_141a3c960
{
    int tag;                     
    uint32_t unk04;              
    float value;                 
    uint32_t unk0c;              
};

struct PairBuilder_141a3c960
{
    uint8_t unk00[0x48];         
    PairEntry_141a3c960* cursor; 
};

float FUN_141a0f6e0(PairBuilder_141a3c960* builder, int index);

int FUN_141a3c960(PairBuilder_141a3c960* builder)
{
    float first = FUN_141a0f6e0(builder, 1);
    float second = FUN_141a0f6e0(builder, 2);
    float angle = atan2f(first, second);

    PairEntry_141a3c960* entry = builder->cursor;
    entry->tag = 3;
    entry->value = angle;
    builder->cursor = entry + 1;
    return 1;
}
}   // namespace f4m_141a3c960

// @f4 0x141a3ca30
namespace f4m_141a3ca30 {
// src: placeholder name FUN_141a3ca30 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3ca30(hkbInternal::lua_State *L)
{
	float result = cosf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3ca30

// @f4 0x141a3ca70
namespace f4m_141a3ca70 {
// src: placeholder name FUN_141a3ca70 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3ca70(hkbInternal::lua_State *L)
{
	float result = coshf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3ca70

// @f4 0x141a3cab0
namespace f4m_141a3cab0 {
// addr: 0x141a3cab0
// src: reasoned

extern "C" float FUN_141a0f6e0(void* context, int value);
extern "C" float FUN_142936e40(float x);

struct ExpEntry_141a3cab0
{
    int kind;
    int unk04;
    float result;
    uint32_t unk0c;
};

struct ExpState_141a3cab0
{
    uint8_t pad[0x48];
    ExpEntry_141a3cab0* entries;
};

int FUN_141a3cab0(ExpState_141a3cab0* state)
{
    float val = FUN_142936e40(FUN_141a0f6e0(state, 1));
    ExpEntry_141a3cab0* entry = state->entries;
    entry->kind = 3;
    entry->result = val;
    state->entries = entry + 1;
    return 1;
}
}   // namespace f4m_141a3cab0

// @f4 0x141a3cb60
namespace f4m_141a3cb60 {
// src: PC_PDB_2019 0x141a3cb60
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float FUN_141a0f6e0(lua_State* L, int n);
int FUN_141a3cb60(lua_State* L)
{
  float a = FUN_141a0f6e0(L, 1);
  float b = FUN_141a0f6e0(L, 2);
  float r = fmodf(a, b);
  HksObject* t = L->top;
  t->t = 3;
  t->v.f = r;
  L->top = t + 1;
  return 1;
}
}
}   // namespace f4m_141a3cb60

// @f4 0x141a3cbc0
namespace f4m_141a3cbc0 {
namespace hkbInternal {
struct HksObject { unsigned t; unsigned pad; float n; unsigned pad2; };
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* m_top;   // 48
};
float luaL_checknumber(lua_State* L, int narg);
inline void lua_pushnumber(lua_State* L, float n) {
    HksObject* top = L->m_top;
    top->t = 3;
    top->n = n;
    L->m_top = top + 1;
}
}

using namespace hkbInternal;

// unnamed: hks math library log (math_log)
int FUN_141a3cbc0(lua_State* L) {
    lua_pushnumber(L, logf(luaL_checknumber(L, 1)));
    return 1;
}
}   // namespace f4m_141a3cbc0

// @f4 0x141a3cc00
namespace f4m_141a3cc00 {
// src: placeholder name FUN_141a3cc00 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3cc00(hkbInternal::lua_State *L)
{
	float result = log10f(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cc00

// @f4 0x141a3cc40
namespace f4m_141a3cc40 {
// src: PC_PDB_2019 0x141a3cc40
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float FUN_141a0f6e0(lua_State* L, int n);
int FUN_141a3cc40(lua_State* L)
{
  float a = FUN_141a0f6e0(L, 1);
  float b = FUN_141a0f6e0(L, 2);
  float r = powf(a, b);
  HksObject* t = L->top;
  t->t = 3;
  t->v.f = r;
  L->top = t + 1;
  return 1;
}
}
}   // namespace f4m_141a3cc40

// @f4 0x141a3cca0
namespace f4m_141a3cca0 {
// src: placeholder name FUN_141a3cca0 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3cca0(hkbInternal::lua_State *L)
{
	float result = sinf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cca0

// @f4 0x141a3cce0
namespace f4m_141a3cce0 {
// src: placeholder name FUN_141a3cce0 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3cce0(hkbInternal::lua_State *L)
{
	float result = sinhf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cce0

// @f4 0x141a3cd70
namespace f4m_141a3cd70 {
// src: placeholder name FUN_141a3cd70 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3cd70(hkbInternal::lua_State *L)
{
	float result = tanf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cd70

// @f4 0x141a3cdb0
namespace f4m_141a3cdb0 {
// src: placeholder name FUN_141a3cdb0 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int FUN_141a3cdb0(hkbInternal::lua_State *L)
{
	float result = tanhf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cdb0

// @f4 0x141a3cdf0
namespace f4m_141a3cdf0 {
extern "C" __declspec(dllimport) int system(const char* command);

char* FUN_141a10060(void* context, int count, void* arg2, void* arg3);

struct CommandRecord_141a3cdf0
{
    uint32_t type;                   
    uint8_t unk04[4];                
    float value;                     
    uint8_t unk0c[4];                
};

struct ExecContext_141a3cdf0
{
    uint8_t unk00[0x48];             
    CommandRecord_141a3cdf0* cursor; 
};

int FUN_141a3cdf0(ExecContext_141a3cdf0* context)
{
    char* command = FUN_141a10060(context, 1, 0, 0);
    int result = system(command);

    CommandRecord_141a3cdf0* record = context->cursor;
    record->type = 3;
    record->value = (float)result;
    context->cursor = record + 1;

    return 1;
}
}   // namespace f4m_141a3cdf0

// @f4 0x141a3ce40
namespace f4m_141a3ce40 {
extern "C" __declspec(dllimport) int __cdecl _dupenv_s(char** buffer, size_t* numberOfElements, const char* varname);
extern "C" __declspec(dllimport) void __cdecl free(void* block);

namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a3ce40
int os_getenv(lua_State* s)
{
    char* result = 0;
    _dupenv_s(&result, 0, luaL_checklstring(s, 1, 0));
    if (!result)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
    }
    else
    {
        hksi_lua_pushlstring(s, result, strlen(result));
    }
    free(result);
    return 1;
}

}
}
}   // namespace f4m_141a3ce40

// @f4 0x141a3cec0
namespace f4m_141a3cec0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);
extern uint64_t FUN_141a0f620(uint64_t, uint64_t);

uint64_t FUN_141a3cec0(uint64_t argument1)
{
  int value1;

  value1 = (int)FUN_141a0f620((uint64_t)(argument1), (uint64_t)(1));
  Sleep((uint32_t)(value1 * 1000));
  return 0;
}
}   // namespace f4m_141a3cec0

// @f4 0x141a3cef0
namespace f4m_141a3cef0 {
// src: PC_PDB_2019 0x141a3cef0
namespace hkbInternal {
struct lua_State;
int FUN_141a0f9b0(lua_State* L, const char* fmt, ...);
void FUN_141a52750(lua_State* L, const char* s, unsigned long long len);
int FUN_141a3cef0(lua_State* L)
{
  char buf[0x12];
  if (tmpnam_s(buf, 0x12) != 0)
    return FUN_141a0f9b0(L, "unable to generate a unique filename");
  FUN_141a52750(L, buf, strlen(buf));
  return 1;
}
}
}   // namespace f4m_141a3cef0

// @f4 0x141a3cf60
namespace f4m_141a3cf60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal {
struct LuaValue
{
    uint32_t kind;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    LuaValue* value;
};
}

int FUN_141a3cf60(hkbInternal::lua_State* object)
{
    int seconds = clock() / 1000;
    hkbInternal::LuaValue* value = object->value;
    value->kind = 3;
    value->number = static_cast<float>(seconds);
    object->value = value + 1;
    return 1;
}
}   // namespace f4m_141a3cf60

// @f4 0x141a3cfc0
namespace f4m_141a3cfc0 {
uint64_t FUN_141a3cfc0(int64_t argument1)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  value1[2] = 0x447a0000;
  *value1 = 3;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return 1;
}
}   // namespace f4m_141a3cfc0

// @f4 0x141a3cff0
namespace f4m_141a3cff0 {
extern "C" int (__cdecl* DAT_142c17c10)();

struct Event_141a3cff0 {
    int type;                
    uint32_t unk04;          
    float time;              
    uint32_t unk0c;          
};

struct EventQueue_141a3cff0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    Event_141a3cff0* cursor; 
};

int FUN_141a3cff0(EventQueue_141a3cff0* queue)
{
    int now = DAT_142c17c10();
    Event_141a3cff0* event = queue->cursor;
    event->type = 3;
    event->time = (float)now;
    queue->cursor = event + 1;
    return 1;
}
}   // namespace f4m_141a3cff0
