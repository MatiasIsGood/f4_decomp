// src/f4staging/f4blk_141a30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a37040
namespace f4m_141a37040 {
namespace hkbInternal {

struct lua_State {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    struct Slot* top;
};

struct Slot {
    unsigned int type;
    unsigned int pad4;
    uint64_t value;
};

const char* luaL_checklstring(lua_State* L, int n, uint64_t* len);
const char* luaL_optlstring(lua_State* L, int n, const char* def, uint64_t* len);
int luaL_loadbuffer(lua_State* L, const char* buf, uint64_t size, const char* name);

namespace hks {

// src: PC_PDB_2019 0x141a37040
int base_loadstring(lua_State* L)
{
    uint64_t len = 0;
    const char* text = luaL_checklstring(L, 1, &len);
    const char* name = luaL_optlstring(L, 2, text, 0);
    if (luaL_loadbuffer(L, text, len, name) != 0)
    {
        Slot* p = L->top;
        p->type = 0;
        Slot* hi = p + 1;
        L->top = hi;
        uint64_t* w = (uint64_t*)hi;
        uint64_t a = w[-4];
        uint64_t d = w[-1];
        uint64_t c = w[-2];
        w[-2] = a;
        uint64_t b = w[-3];
        w[-1] = b;
        w[-4] = c;
        w[-3] = d;
        L->top = hi;
        return 2;
    }
    return 1;
}

}
}
}   // namespace f4m_141a37040

// @f4 0x141a370f0
namespace f4m_141a370f0 {
namespace hkbInternal {
typedef struct {
    unsigned __int64 value;
    unsigned __int64 type;
} HksObject;
typedef struct {
    char pad0[0x48];
    unsigned char* top;
    unsigned char* base;
    char pad1[0x18];
    HksObject globals;
} lua_State;

void hksi_lua_pushlstring(lua_State*, char const*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
void hksi_lua_pushvalue(lua_State*, int);
char const* hks_obj_tolstring(lua_State*, HksObject*, unsigned __int64*);
int luaL_argerror(lua_State*, int, char const*);
extern "C" void FUN_141a03200(lua_State*, int, int);
extern "C" {
extern char DAT_142df3f10[];
extern char DAT_142c57b00[];
extern char DAT_142ca0304[];
extern char DAT_142c55330[];
extern char DAT_142dfb358[];
extern void (*const DAT_142c17980)(char const*, ...);
}

namespace hks {
// src: PC_PDB_2019 0x141a370f0
int base_print(lua_State* s) {
    int index = 1;
    int count = (int)((s->top - s->base) >> 4);
    if (count >= index) {
        do {
            HksObject key = s->globals;
            hksi_lua_pushlstring(s, DAT_142df3f10, 8);
            HksObject current = *(HksObject*)(s->top - 0x10);
            HksObject value = hks_obj_getfield(s, key, current);
            unsigned char* top = s->top;
            *(HksObject*)(top - 0x10) = value;
            s->top = top;
            hksi_lua_pushvalue(s, index);
            FUN_141a03200(s, 1, 1);
            unsigned char* item = s->top - 0x10;
            if (item < s->base)
                goto argerror;
            char const* text = hks_obj_tolstring(s, (HksObject*)item, 0);
            if (!text)
                goto argerror;
            DAT_142c17980(DAT_142c57b00, text);
            if (index < count)
                DAT_142c17980(DAT_142ca0304);
            ++index;
        } while (index <= count);
    }
    DAT_142c17980(DAT_142c55330);
    return 0;
argerror:
    return luaL_argerror(s, index, DAT_142dfb358);
}
}
}
}   // namespace f4m_141a370f0

// @f4 0x141a37220
namespace f4m_141a37220 {
// Havok Script (hks) base library: newproxy, after Lua 5.1's lbaselib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TUSERDATA = 7
    };

    void* lua_newuserdata(lua_State* L, size_t sz);
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hks_obj_getmetatable(lua_State* L, const HksObject* o, HksObject* res);
    int hks_obj_setmetatable(lua_State* L, const HksObject* o, const HksObject* mt);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TBOOLEAN)
            return 0;
        return 1;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }

    __forceinline int hksi_lua_isuserdata(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return t == LUA_TUSERDATA || t == LUA_TLIGHTUSERDATA;
    }

    __forceinline int hksi_lua_getmetatable(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        HksObject* top = L->m_top;
        if (!hks_obj_getmetatable(L, o, top))
            return 0;
        L->m_top = top + 1;
        return 1;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= top)
            return;
        hks_obj_setmetatable(L, o, top - 1);
        L->m_top -= 1;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }
}

// src: PC_PDB_2019 0x141a37220
int FUN_141a37220(hkbInternal::lua_State* L)   // newproxy
{
    using namespace hkbInternal;
    if (hksi_lua_gettop(L) > 0)
    {
        hksi_lua_settop(L, 1);
        lua_newuserdata(L, 1);   // create proxy
        if (hksi_lua_isboolean(L, 1))
        {
            if (!hksi_lua_toboolean(L, 1))
                goto done;   // no metatable
            lua_createtable(L, 5, 5);   // a new metatable
            hksi_lua_setmetatable(L, 2);
        }
        else if (hksi_lua_isuserdata(L, 1) && hksi_lua_getmetatable(L, 1))
            hksi_lua_setmetatable(L, 2);
done:
        hksi_lua_remove(L, 1);
        return 1;
    }
    lua_newuserdata(L, 1);   // create proxy
    return 1;
}
}   // namespace f4m_141a37220

// @f4 0x141a37380
namespace f4m_141a37380 {
// src: PC_PDB_2019 0x141a37380 hkbInternal::hks::base_setfenv
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
struct lua_Debug { char data[0x250]; }; // src: reasoned (frame size)
void luaL_checkany(lua_State* s, int narg);
void FUN_141a0f870(lua_State* s, int narg, int t);          // luaL_checktype
float hks_obj_tonumber(lua_State* s, const HksObject* o);
int luaL_checkinteger(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);
int FUN_141a03570(lua_State* s, int level, lua_Debug* ar);  // lua_getstack (folded symbol)
int FUN_141a03550(lua_State* s, const char* what, lua_Debug* ar); // lua_getinfo (folded symbol)
int luaL_error(lua_State* s, const char* fmt, ...);
int hks_obj_setfenv(lua_State* s, const HksObject* o, const HksObject* env);
namespace hks {
#pragma float_control(except, off)
#pragma float_control(precise, off)
static inline int lua_type1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? (int)(o->t & 0xf) : -1;
}
static inline float lua_tonumber1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? hks_obj_tonumber(s, o) : 0.0f;
}
int FUN_141a37380(lua_State* s)
{
  luaL_checkany(s, 1);
  FUN_141a0f870(s, 2, 5);
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  if (lua_type1(s) == 3) {
    float f = lua_tonumber1(s);
    if (f == 0.0f) {
      HksObject* top = s->m_top;
      top->v = (unsigned long long)s;
      top->t = 8;
      s->m_top = top + 1;
      HksObject* p = s->m_top;
      *(p - 3) = *(p - 1);
      s->m_top = p - 1;
      if (s->m_top - 2 >= s->m_base) hks_obj_setfenv(s, s->m_top - 2, s->m_top - 1);
      s->m_top--;
      return 0;
    }
    int level = luaL_checkinteger(s, 1);
    luaL_argcheck(s, level >= 0, 1, "level must be non-negative");
    lua_Debug ar;
    if (FUN_141a03570(s, level, &ar) == 0)
      return luaL_error(s, "Invalid level %d", level);
    FUN_141a03550(s, "f", &ar);
    HksObject* t = s->m_top - 1;
    *s->m_base = *t;
    s->m_top = t;
  }
  if (s->m_base < s->m_top) hks_obj_setfenv(s, s->m_base, s->m_top - 1);
  s->m_top--;
  return 1;
}
}
}
}   // namespace f4m_141a37380

// @f4 0x141a37530
namespace f4m_141a37530 {
extern char DAT_142dfb1e4;
extern char DAT_142dfb200;

struct HksObject_141a37530 {
    uint32_t unk00;      
    uint32_t unk04;      
    void* unk08;         
};

struct LuaState_141a37530 {
    void* unk00;         
    void* unk08;         
    void* unk10;         
    void* unk18;         
    void* unk20;         
    void* unk28;         
    void* unk30;         
    void* unk38;         
    void* unk40;         
    HksObject_141a37530* top;    
    HksObject_141a37530* base;   
};

struct Debug_141a37530 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint64_t unke0;   
    uint64_t unke8;   
    uint64_t unkf0;   
    uint64_t unkf8;   
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
};

int FUN_141a0ac20(LuaState_141a37530* state, const HksObject_141a37530* object);
float FUN_141a0ace0(LuaState_141a37530* state, const HksObject_141a37530* object);
void FUN_141a0f440(LuaState_141a37530* state, int condition, int argument, const char* message);
int FUN_141a03570(LuaState_141a37530* state, int level, Debug_141a37530* debug);
int FUN_141a0f9b0(LuaState_141a37530* state, const char* format, ...);
int FUN_141a03550(LuaState_141a37530* state, const char* what, Debug_141a37530* debug);
void FUN_141a0b300(LuaState_141a37530* state, const HksObject_141a37530* source, HksObject_141a37530* target);

// src: PC_PDB_2019 0x141a37530
namespace hkbInternal { namespace hks {
int base_getfenv(LuaState_141a37530* state);
}}

int hkbInternal::hks::base_getfenv(LuaState_141a37530* state)
{
    Debug_141a37530 debug;
    int level = 0;

    int count = static_cast<int>(state->top - state->base);
    if (count > 0)
    {
        if (state->base >= state->top)
            goto noNumber;
        if (!FUN_141a0ac20(state, state->base))
            goto noNumber;

        if (state->base >= state->top)
            level = 0;
        else
            level = static_cast<int>(FUN_141a0ace0(state, state->base));

        HksObject_141a37530* start = state->top;
        HksObject_141a37530* finish = state->base;
        while (start < finish)
        {
            start->unk00 = 0;
            ++start;
        }
        state->top = finish;

        if (level == 0)
        {
            finish->unk08 = state;
            finish->unk00 = 8;
            state->top = finish + 1;
            goto pushResult;
        }

        FUN_141a0f440(state, level >= 0, 1, "level must be non-negative");
        if (!FUN_141a03570(state, level, &debug))
            return FUN_141a0f9b0(state, "invalid level %d", level);
        FUN_141a03550(state, &DAT_142dfb1e4, &debug);

        HksObject_141a37530* last = state->top - 1;
        if (last < state->base)
            goto pushResult;
        if ((last->unk00 & 0xf) != 0)
            goto pushResult;
        return FUN_141a0f9b0(state, &DAT_142dfb200, level);

    noNumber:
        {
            HksObject_141a37530* base = state->base;
            HksObject_141a37530* top = state->top;
            if (top > base && (base->unk00 & 0xf) == 9)
                goto pushResult;
            HksObject_141a37530* scan = top;
            while (scan < base)
            {
                scan->unk00 = 0;
                ++scan;
            }
            HksObject_141a37530* slot = base;
            slot->unk08 = state;
            slot->unk00 = 8;
            state->top = slot + 1;
            goto pushResult;
        }
    }
    else
    {
        if (!FUN_141a03570(state, 1, &debug))
            return FUN_141a0f9b0(state, "Invalid level");
        FUN_141a03550(state, &DAT_142dfb1e4, &debug);
    }

pushResult:
    {
        HksObject_141a37530* base = state->base;
        HksObject_141a37530* top = state->top;
        if (base >= top)
        {
            HksObject_141a37530* slot = top;
            slot->unk00 = 0;
            state->top = slot + 1;
        }
        else
        {
            FUN_141a0b300(state, base, top);
            state->top = top + 1;
        }
    }
    return 1;
}
}   // namespace f4m_141a37530

// @f4 0x141a37720
namespace f4m_141a37720 {
namespace hkbInternal {

enum HksObjectType
{
    TANY = 0xFFFFFFFE,
    TNONE = 0xFFFFFFFF,
    TNIL = 0x0,
    TBOOLEAN = 0x1,
    TLIGHTUSERDATA = 0x2,
    TNUMBER = 0x3,
    TSTRING = 0x4,
    TTABLE = 0x5,
    TFUNCTION = 0x6,
    TUSERDATA = 0x7,
    TTHREAD = 0x8,
    TIFUNCTION = 0x9,
    TCFUNCTION = 0xA,
    TUI64 = 0xB,
    TSTRUCT = 0xC,
    NUM_TYPE_OBJECTS = 0xE
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct StructInst;
struct UserData;
}

union HksValue
{
    hks::cclosure *cClosure;
    hks::HashTable *table;
    hks::InternString *str;
    hks::UserData *userData;
    hks::StructInst *tstruct;
    lua_State *thread;
    void *ptr;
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

struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

struct CallStack
{
    struct ActivationRecord
    {
        HksObject *m_base;
        const void *m_returnAddress;
        __int16 m_tailCallDepth;
        __int16 m_numVarargs;
        int m_numExpectedReturns;
    };

    ActivationRecord *m_records;
    ActivationRecord *m_lastrecord;
    ActivationRecord *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int hks_obj_getmetatable(lua_State *s, const HksObject *obj, HksObject *ret);
HksObject hks_obj_getfield(lua_State *s, HksObject table, HksObject key);
void luaL_checkany(lua_State *s, int narg);
void hksi_lua_pushlstring(lua_State *s, const char *str, unsigned __int64 len);

namespace hks {

// src: PC_PDB_2019 0x141a37720
int base_getmetatable(lua_State *s)
{
    luaL_checkany(s, 1);
    HksObject *base = s->m_apistack.base;
    HksObject *top = s->m_apistack.top;
    if (base < top && hks_obj_getmetatable(s, base, top))
    {
        s->m_apistack.top = top + 1;
        HksObject metatable = s->m_apistack.top[-1];
        hksi_lua_pushlstring(s, "__metatable", 11);
        HksObject value = hks_obj_getfield(s, metatable, s->m_apistack.top[-1]);
        // Q14: __restrict on the popped top pointer keeps the pop/push arithmetic in rcx
        HksObject * __restrict popped = s->m_apistack.top;
        s->m_apistack.top = popped - 1;
        HksObject *dst = s->m_apistack.top;
        *dst = value;
        s->m_apistack.top = dst + 1;
        HksObject *slot = s->m_apistack.top - 1;
        if (slot < s->m_apistack.base)
            return 1;
        if ((slot->t & 0xF) == TNIL)
        {
            s->m_apistack.top = slot;
            return 1;
        }
        return 1;
    }
    HksObject *pushed = s->m_apistack.top;
    pushed->t = TNIL;
    s->m_apistack.top = pushed + 1;
    return 1;
}

}
}
}   // namespace f4m_141a37720

// @f4 0x141a37820
namespace f4m_141a37820 {
namespace hkbInternal {

struct HksObject { uint32_t type; uint32_t pad; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);
void luaL_argcheck(lua_State* L, int cond, int arg, const char* msg);
int luaL_error(lua_State* L, const char* fmt, ...);
int luaL_getmetafield(lua_State* L, int obj, const char* name);
void hksL_checktable(lua_State* L, int idx);

extern const char DAT_142dfb258[];
extern const char DAT_142dfb248[];
extern const char DAT_142dfb278[];

namespace hks {

static inline bool istable(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && ((o->type & 0xf) == 5 || (o->type & 0xf) == 0xc);
}
static inline bool isstruct(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0xc;
}
static inline bool isnil(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0;
}

// src: PC_PDB_2019 0x141a37820
int base_setmetatable(lua_State* L)
{
    hksL_checktable(L, 1);
    luaL_argcheck(L, istable(L, 2) || isstruct(L, 2) || isnil(L, 2), 2, DAT_142dfb258);
    if (luaL_getmetafield(L, 1, DAT_142dfb248))
        return luaL_error(L, DAT_142dfb278);
    HksObject* newtop = L->stack + 2;
    HksObject* t = L->top;
    while (t < newtop)
    {
        t->type = 0;
        t++;
    }
    L->top = newtop;
    if (L->stack < newtop)
    {
        hks_obj_setmetatable(L, L->stack, newtop - 1);
        L->top--;
    }
    return 1;
}

}
}
}   // namespace f4m_141a37820

// @f4 0x141a37910
namespace f4m_141a37910 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: base_collectgarbage
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* __restrict alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		unsigned int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}

namespace hkbInternal {
	int luaL_checkoption(hkbInternal::lua_State * s, int narg, char const * def, char const * const * const lst);
	int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
	int lua_gc(hkbInternal::lua_State * s, int what, int data);
}
extern char const * const DAT_142df4860[];
extern const int DAT_142df48d0[];
// ref: Lua 5.1.5 lbaselib.c luaB_collectgarbage (MIT), the base of Havok Script
namespace hkbInternal { namespace hks {
int base_collectgarbage(hkbInternal::lua_State* s)
{
	int o = hkbInternal::luaL_checkoption(s, 1, "collect", DAT_142df4860);
	int ex = hkbInternal::luaL_optinteger(s, 2, -1);
	int res = hkbInternal::lua_gc(s, DAT_142df48d0[o], ex);
	switch (DAT_142df48d0[o])
	{
	case 3:
	{
		HksObject* t = s->m_apistack.top;
		float v = (float)res + (float)hkbInternal::lua_gc(s, 4, 0) * 0.0009765625f;
		t = s->m_apistack.top;
		t->t = 3;
		t->v.number = v;
		s->m_apistack.top = t + 1;
		return 1;
	}
	case 0x5:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 1;
		t->v.boolean = res != 0;
		s->m_apistack.top = t + 1;
		return 1;
	}
	default:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 3;
		t->v.number = (float)res;
		s->m_apistack.top = t + 1;
		return 1;
	}
	}
}
}}
}   // namespace f4m_141a37910

// @f4 0x141a37a20
namespace f4m_141a37a20 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};

struct lua_State {
    char m_header[0x48];
    ApiStack m_apistack;
};

}  // namespace hkbInternal

using namespace hkbInternal;

extern "C" { extern const char DAT_142c55320[]; }
int FUN_141a10000(lua_State* s, int aiArg, int aiDefault);
void FUN_141a104f0(lua_State* s, int aiLevel);
HksObject FUN_141a0ac90(lua_State* s, const char* apStr, unsigned long long auiLen, unsigned int auiHash);
void FUN_141a10580(lua_State* s, lua_State* s2, int aiLevel, int aiMax);
void FUN_141a032e0(lua_State* s, int aiNum);
int FUN_141a03320(lua_State* s);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a37a20
int base_error(lua_State* s);

} }

// src: PC_PDB_2019 0x141a37a20
int hkbInternal::hks::base_error(lua_State* s)
{
    int level = FUN_141a10000(s, 2, 1);
    HksObject* newTop = s->m_apistack.m_bottom + 1;
    for (HksObject* p = s->m_apistack.m_top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.m_top = newTop;
    if (level > 0 && s->m_apistack.m_bottom < newTop && (s->m_apistack.m_bottom->t & 0xf) - 3 <= 1) {
        FUN_141a104f0(s, level);
        HksObject* top = s->m_apistack.m_top;
        HksObject moved = top[-1];
        long long count = (int)(top - s->m_apistack.m_bottom);
        HksObject* p = top;
        if (count > 1) {
            long long i = count - 1;
            do { p[-1] = p[-2]; --p; } while (--i);
        }
        (top - count)[0] = moved;
        s->m_apistack.m_top = top;
        HksObject str = FUN_141a0ac90(s, &DAT_142c55320[0x10], 1, 0x6b36abba);
        HksObject* pushTop = s->m_apistack.m_top;
        *pushTop = str;
        s->m_apistack.m_top = pushTop + 1;
        FUN_141a10580(s, s, level - 1, 10);
        FUN_141a032e0(s, 4);
    }
    return FUN_141a03320(s);
}
}   // namespace f4m_141a37a20

// @f4 0x141a37b80
namespace f4m_141a37b80 {
namespace hkbInternal
{
	struct HksObject
	{
		int t;
		int pad04;
		union
		{
			void* v;
			int b;
		};
	};

	struct lua_State
	{
		unsigned char pad00[0x48];
		HksObject* m_top;
		HksObject* m_base;
	};

	void luaL_checkany(lua_State* s, int narg);

	// hksi_lua_pcall (the map names this address lua_pushvfstring; identical code was folded there).
	int FUN_141a033d0(lua_State* s, int nargs, int nresults, int errfunc);

	__forceinline int lua_gettop(lua_State* s)
	{
		return static_cast<int>(s->m_top - s->m_base);
	}

	__forceinline void lua_pushboolean(lua_State* s, int b)
	{
		HksObject* top = s->m_top;
		top->t = 1;
		top->b = (b != 0);
		s->m_top = top + 1;
	}

	// The inline form of lua_insert(s, 1).
	__forceinline void InsertAtBottom(lua_State* s)
	{
		HksObject* top = s->m_top;
		HksObject* p = top - 1;
		HksObject value = *p;
		__int64 n = lua_gettop(s);
		for (__int64 i = n; i > 1; --i)
		{
			HksObject* q = p - 1;
			*p = *q;
			p = q;
		}
		top[-n] = value;
		s->m_top = top;
	}

	namespace hks
	{
		int base_pcall(lua_State* s);
	}
}

// src: PC_PDB_2019 0x141a37b80
int hkbInternal::hks::base_pcall(lua_State* s)
{
	const int nargs = lua_gettop(s) - 1;
	luaL_checkany(s, 1);
	const int status = FUN_141a033d0(s, nargs, -1, 0);
	int ok = (status == 0);
	lua_pushboolean(s, ok);
	InsertAtBottom(s);
	return lua_gettop(s);
}
}   // namespace f4m_141a37b80

// @f4 0x141a37c50
namespace f4m_141a37c50 {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
    int boolean;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { kNilType = 0, kBooleanType = 1 };

void luaL_checkany(lua_State* s, int index);
int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

namespace hks
{
// src: PC_PDB_2019 0x141a37c50
int base_xpcall(lua_State* s)
{
    luaL_checkany(s, 2);
    HksObject* end = s->m_apistack.base + 2;
    for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
        slot->t = kNilType;
    s->m_apistack.top = end;

    int count = static_cast<int>(end - s->m_apistack.base);
    HksObject handler = end[-1];
    for (int i = 1; i < count; ++i)
        end[-i] = end[-i - 1];
    end[-count] = handler;
    s->m_apistack.top = end;

    int success = lua_pcall(s, 0, -1, 1) == 0;
    HksObject* top = s->m_apistack.top;
    top->t = kBooleanType;
    top->v.boolean = success != 0;
    s->m_apistack.top = ++top;
    *s->m_apistack.base = top[-1];
    s->m_apistack.top = --top;
    return static_cast<int>(top - s->m_apistack.base);
}
}
}
}   // namespace f4m_141a37c50

// @f4 0x141a37d60
namespace f4m_141a37d60 {
namespace hkbInternal {

struct HksObject {
	int type;
	char pad[0xc];
};

struct HksGlobal {
	char pad[0x1c8];
	HksObject registry;
};

struct lua_State {
	char pad0[0x10];
	HksGlobal* global;
	char pad1[0x30];
	HksObject* top;
	HksObject* stack;
};

struct ReaderData {
	int writeIndex;
	int readIndex;
};

void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
int luaL_error(lua_State*, const char*, ...);

inline int lua_type(lua_State* L, int idx)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return 6;
	int t = o->type & 0xf;
	return (unsigned)(t - 9) > 1 ? t : 6;
}

inline const char* lua_tolstring(lua_State* L, int idx, size_t* len)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return NULL;
	return hks_obj_tolstring(L, o, len);
}

} // namespace hkbInternal

extern "C" {
void FUN_141a0f830(hkbInternal::lua_State*, int, const char*);
void FUN_141a03200(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a37d60
const char* base_load_reader(lua_State* L, const ReaderData* data, size_t* size)
{
	FUN_141a0f830(L, 2, "too many nested functions");

	HksObject* top = L->top;
	hks_obj_rawgeti(L, &L->global->registry, data->readIndex, top);
	L->top = top + 1;
	FUN_141a03200(L, 0, 1);

	int type = lua_type(L, -1);
	switch (type) {
	case 0:
		*size = 0;
		return NULL;
	case 4: {
		const char* str = lua_tolstring(L, -1, size);
		hks_obj_rawseti(L, &L->global->registry, data->writeIndex, L->top - 1);
		L->top -= 1;
		return str;
	}
	default:
		luaL_error(L, "reader function must return a string");
		return NULL;
	}
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a37d60

// @f4 0x141a37e70
namespace f4m_141a37e70 {
struct Slot_141a37e70
{
    uint32_t kind;
    uint32_t unk04;
    uint64_t payload;
};

struct Parser_141a37e70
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
    Slot_141a37e70* cursor;
    Slot_141a37e70* input;
};

struct Pair_141a37e70
{
    uint32_t first;
    uint32_t second;
};

extern "C" char DAT_142dfb350[];
extern "C" char DAT_142c4bb83[];

extern "C" void* FUN_141a10060(Parser_141a37e70* state, uint32_t mode, const char* name, uint32_t flags);
extern "C" void FUN_141a0f870(Parser_141a37e70* state, uint32_t first, uint32_t second);
extern "C" void FUN_141a52750(Parser_141a37e70* state, const char* text, uint32_t flags);
extern "C" uint32_t FUN_141a101d0(Parser_141a37e70* state, int32_t index);
extern "C" void FUN_141a37d60();
extern "C" uint32_t FUN_141a03350(Parser_141a37e70* state, void (*callback)(), Pair_141a37e70* pair, void* context);
extern "C" void FUN_141a10450(Parser_141a37e70* state, int32_t index, uint32_t value);

// src: PC_PDB_2019 0x141a37e70
uint32_t FUN_141a37e70(Parser_141a37e70* state)
{
    void* context = FUN_141a10060(state, 2, DAT_142dfb350, 0);
    FUN_141a0f870(state, 1, 6);
    FUN_141a52750(state, DAT_142c4bb83, 0);

    Pair_141a37e70 pair;
    pair.first = FUN_141a101d0(state, -10000);
    Slot_141a37e70* source = state->input;
    Slot_141a37e70* dest = state->cursor;
    *dest = *source;
    state->cursor = dest + 1;
    pair.second = FUN_141a101d0(state, -10000);

    uint32_t result = FUN_141a03350(state, FUN_141a37d60, &pair, context);
    FUN_141a10450(state, -10000, pair.first);
    FUN_141a10450(state, -10000, pair.second);

    if (result == 0)
        return result + 1;

    Slot_141a37e70* top = state->cursor;
    top->kind = 0;
    state->cursor = top + 1;
    Slot_141a37e70* p = top + 1;
    uint64_t a0 = *(uint64_t*)&p[-2].kind;
    uint64_t a1 = p[-2].payload;
    uint64_t b1 = p[-1].payload;
    uint64_t b0 = *(uint64_t*)&p[-1].kind;
    *(uint64_t*)&p[-1].kind = a0;
    *(uint64_t*)&p[-1].payload = a1;
    *(uint64_t*)&p[-2].kind = b0;
    *(uint64_t*)&p[-2].payload = b1;
    state->cursor = p;
    return 2;
}
}   // namespace f4m_141a37e70

// @f4 0x141a37fa0
namespace f4m_141a37fa0 {
void FUN_141a109f0(void*, int);
void FUN_141a2dd10(void*);

void FUN_141a37fa0(void* apArg1)
{
    FUN_141a109f0(apArg1, 1);
    FUN_141a2dd10(apArg1);
}
}   // namespace f4m_141a37fa0

// @f4 0x141a37fd0
namespace f4m_141a37fd0 {
// Havok Script base library: the pairs() helper for tables.
// src: PDB 1.10.155 (hkbInternal::hks::base_pairs)
//
// The shared headers do not define the Havok Script state yet, so this unit
// carries the small part of it the function touches (accepted, flagged).

namespace hkbInternal
{
    // A tagged Lua value. This build keeps the tag word first.
    struct TValue
    {
        int tt;
        int padding;
        void* value;
    };

    // A C closure; its upvalue array begins at offset 0x30.
    struct CClosure
    {
        unsigned char prefix[0x30];
        TValue upvalue[1];
    };

    struct lua_State
    {
        unsigned char prefix[0x48];
        TValue* top;   // 0x48
        TValue* base;  // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_REGISTRYINDEX = -10000,
        LUA_GLOBALSINDEX = -10002
    };

    // Validates that the argument at the given index is a table.
    void hksL_checktable(lua_State* L, int index);

    inline CClosure* clvalue(const TValue* object)
    {
        return static_cast<CClosure*>(object->value);
    }

    inline TValue* index2adr(lua_State* L, int idx)
    {
        if (idx > 0)
            return L->base + (idx - 1);
        if (idx > LUA_REGISTRYINDEX)
            return L->top + idx;
        idx = LUA_GLOBALSINDEX - idx;
        return &clvalue(L->base - 1)->upvalue[idx - 1];
    }

    inline void lua_pushvalue(lua_State* L, int idx)
    {
        TValue* source = index2adr(L, idx);
        TValue* top = L->top;
        *top = *source;
        L->top = top + 1;
    }

    inline void lua_pushnil(lua_State* L)
    {
        TValue* top = L->top;
        top->tt = LUA_TNIL;
        L->top = top + 1;
    }
}

int FUN_141a37fd0(hkbInternal::lua_State* L)
{
    hkbInternal::hksL_checktable(L, 1);
    hkbInternal::lua_pushvalue(L, hkbInternal::LUA_GLOBALSINDEX - 1);
    hkbInternal::lua_pushvalue(L, 1);
    hkbInternal::lua_pushnil(L);
    return 3;
}
}   // namespace f4m_141a37fd0
