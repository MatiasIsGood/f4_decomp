// src/f4staging/f4blk_141a30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a3e020
namespace f4m_141a3e020 {
extern char* (__cdecl* DAT_142c17fb8)(const char* s, int c);
extern const char DAT_142dfbb08[];
extern const char DAT_142c57a60[];

int FUN_141a05f50(void* buf, int size, const char* fmt, const char* prefix, const char* name);
void FUN_141a16f90(void* buf, char from, char to);

void FUN_141a3e020(void* buf, const char* name)
{
    const char* base = name;
    const char* dot = DAT_142c17fb8(name, 0x2d);
    if (dot != 0)
        base = dot + 1;

    FUN_141a05f50(buf, 0x100, DAT_142c57a60, DAT_142dfbb08, base);
    FUN_141a16f90(buf, '.', '_');
}
}   // namespace f4m_141a3e020

// @f4 0x141a3e090
namespace f4m_141a3e090 {
extern uint64_t FUN_141a3dd80(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a3deb0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a3e020(uint64_t);

uint64_t FUN_141a3e090(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  int value1;
  int64_t value2;
  uint8_t buffer208 [256];
  uint8_t buffer108 [256];

  FUN_141a3e020((uint64_t)(buffer108));
  value2 = FUN_141a3dd80((uint64_t)(argument4), (uint64_t)(buffer208), (uint64_t)(argument3), (uint64_t)(0));
  while( true ) {
    if (value2 == -1) {
      return 0;
    }
    value1 = (int)FUN_141a3deb0((uint64_t)(argument1), (uint64_t)(buffer208), (uint64_t)(buffer108));
    if (value1 != 0) break;
    value2 = FUN_141a3dd80((uint64_t)(argument4), (uint64_t)(buffer208), (uint64_t)(argument3), (uint64_t)(value2));
  }
  return 1;
}
}   // namespace f4m_141a3e090

// @f4 0x141a3e140
namespace f4m_141a3e140 {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void replace_with_slash(char* path, char from, char to);

namespace hks {

const char* FUN_141a3d970(lua_State* s, const char* name);
int FUN_141a3e090(lua_State* s, const char* name, const char* filename, const char* path);

// src: PC_PDB_2019 0x141a3e140
int c_loader(lua_State* s)
{
    const char* pname = luaL_checklstring(s, 1, 0);
    const char* cpath = FUN_141a3d970(s, "cpath");
    char filename[0x100];
    memcpy(filename, pname, strlen(pname) + 1);
    replace_with_slash(filename, '.', 0x5c);
    return FUN_141a3e090(s, pname, filename, cpath);
}

}}
}   // namespace f4m_141a3e140

// @f4 0x141a3e1e0
namespace f4m_141a3e1e0 {
void FUN_141a3e1e0(char* destination, char* source)
{
    char* dot = strchr(source, '.');
    size_t length;
    if (dot != 0) {
        length = dot - source;
    } else {
        length = strlen(source);
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}
}   // namespace f4m_141a3e1e0

// @f4 0x141a3e250
namespace f4m_141a3e250 {
namespace hkbInternal {
    struct lua_State;
}

void* FUN_141a3d970(hkbInternal::lua_State*, char*);  // hkbInternal::hks::getPathString (src: PDB 1.10.155)
int FUN_141a3e090(hkbInternal::lua_State*, const char*, uint8_t*, void*);  // hkbInternal::hks::general_c_loader (src: PDB 1.10.155)
void FUN_141a3e1e0(uint8_t*, const char*);  // hkbInternal::hks::all_in_one_name (src: PDB 1.10.155)

namespace hkbInternal { namespace hks {
    int all_in_one_loader(hkbInternal::lua_State*);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
}

// src: PDB 1.10.155 (function name, parameter names)
int hkbInternal::hks::all_in_one_loader(hkbInternal::lua_State* s)
{
    int value;
    const char* object;
    void* entry;
    uint8_t count[256];

    object = hkbInternal::luaL_checklstring(s, 1, NULL);
    entry = FUN_141a3d970(s, "cpath");
    FUN_141a3e1e0(count, object);
    value = FUN_141a3e090(s, object, count, entry);
    return value;
}
}   // namespace f4m_141a3e250

// @f4 0x141a3e2d0
#pragma push_macro("DAT_142c4bb83")
#pragma push_macro("DAT_142dfbb20")
namespace f4m_141a3e2d0 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

namespace hks {
struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};
}

struct lua_State {
    char m_header[0x18];
    char m_callStack[0x48 - 0x18];
    hks::ApiStack m_apistack;
};

const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
uint64_t hks_obj_objlen(lua_State* s, const HksObject* obj);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);
void FUN_141a03200(lua_State* s, int nargs, int nresults);
void FUN_141a032e0(lua_State* s, int n);

extern "C" char DAT_142c4bb73[0x10];
#define DAT_142c4bb83 (&DAT_142c4bb73[0x10])
extern "C" char DAT_142dfbb10[0x10];
#define DAT_142dfbb20 (&DAT_142dfbb10[0x10])

__forceinline HksObject* StackSlot(lua_State* s, int idx)
{
    return s->m_apistack.m_top + idx;
}

// src: PC_PDB_2019 0x141a3e2d0
int FUN_141a3e2d0(lua_State* s)
{
    luaL_findtable(s, -10002, DAT_142dfbb20, 0);
    int n;
    if (s->m_apistack.m_bottom + 2 >= s->m_apistack.m_top)
        n = 0;
    else
        n = (int)hks_obj_objlen(s, s->m_apistack.m_bottom + 2);
    HksObject msg = hks_obj_newlstringhashed(s, DAT_142c4bb83, 0, 0x6b6f7265);
    HksObject* pushed = s->m_apistack.m_top;
    *pushed = msg;
    ++pushed;
    s->m_apistack.m_top = pushed;
    for (int i = 1; i <= n; ++i) {
        HksObject* top = s->m_apistack.m_top;
        hks_obj_rawgeti(s, s->m_apistack.m_bottom + 2, i, top);
        ++top;
        s->m_apistack.m_top = top;
        *top = s->m_apistack.m_bottom[0];
        ++top;
        s->m_apistack.m_top = top;
        FUN_141a03200(s, 1, 1);
        HksObject* top2 = s->m_apistack.m_top;
        HksObject* obj = top2 - 1;
        s->m_apistack.m_top = top2;
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 9) <= 1) {
            s->m_apistack.m_bottom[2] = *obj;
            s->m_apistack.m_top = obj;
            HksObject* limit = s->m_apistack.m_bottom + 3;
            while (obj < limit) {
                obj->t = 0;
                ++obj;
            }
            s->m_apistack.m_top = limit;
            return 1;
        }
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 3) <= 1)
            FUN_141a032e0(s, 2);
        else
            s->m_apistack.m_top = obj;
    }
    return 0;
}

}
}   // namespace f4m_141a3e2d0
#pragma pop_macro("DAT_142c4bb83")
#pragma pop_macro("DAT_142dfbb20")

// @f4 0x141a3e470
namespace f4m_141a3e470 {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    int boolean;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[16];
  struct GlobalState {
    char state[456];
    HksObject registry;
  } *global;
  char threadState[48];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
const char *hks_obj_tolstring(lua_State *, HksObject *, unsigned __int64 *);
void hksi_lua_setfield(lua_State *, int, const char *);
void FUN_141a03200(lua_State *, int, int);
int FUN_141a3e2d0(lua_State *);
inline void pushString(lua_State *s, const char *name) {
  if (!name) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, name, strlen(name));
}
namespace hks {
// src: PC_PDB_2019 0x141a3e470
int package_require(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  HksObject *end = s->base + 1;
  for (HksObject *p = s->top; p < end; ++p)
    p->t = 0;
  s->top = end;
  getField(s, s->global->registry, "_LOADED");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    --s->top;
    if (!FUN_141a3e2d0(s)) {
      HksObject *arg = &s->top[-1];
      const char *err = arg < s->base ? 0 : hks_obj_tolstring(s, arg, 0);
      return luaL_error(s, "unable to load module \"%s\":%s", name, err);
    }
    HksObject *value = s->top;
    value->v.boolean = 1;
    value->t = 1;
    s->top = value + 1;
    hksi_lua_setfield(s, 2, name);
    pushString(s, name);
    FUN_141a03200(s, 1, 1);
    HksObject *top = s->top;
    HksObject *last = top - 1;
    if (last >= s->base && !(last->t & 15)) {
      s->top = top - 1;
      {
        HksObject table = s->base[1];
        const char *key = name;
        if (!key) {
          HksObject *out = s->top;
          out->t = 0;
          s->top = out + 1;
        } else
          hksi_lua_pushlstring(s, key, strlen(key));
        HksObject value = hks_obj_getfield(s, table, s->top[-1]);
        HksObject *out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
      }
    } else {
      HksObject *out = s->top;
      *out++ = *last;
      s->top = out;
      hksi_lua_setfield(s, 2, name);
    }
  }
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3e470

// @f4 0x141a3e750
namespace f4m_141a3e750 {
struct StackSlot_141a3e750 {
    uint64_t tagAndPad; 
    uint64_t value;     
};

struct LuaContext_141a3e750 {
    uint8_t unk00[0x48]; 
    StackSlot_141a3e750* top; 
    StackSlot_141a3e750* base; 
};

extern const char DAT_142dfb1e4[];

int FUN_141a03570(LuaContext_141a3e750* context, int mode, void* scratch);
int FUN_141a03550(LuaContext_141a3e750* context, const char* name, void* scratch);
void FUN_141a0f9b0(LuaContext_141a3e750* context, const char* message);
void FUN_141a0b360(LuaContext_141a3e750* context, StackSlot_141a3e750* from, StackSlot_141a3e750* to);

void FUN_141a3e750(LuaContext_141a3e750* context)
{
    uint8_t scratch[0x250];
    StackSlot_141a3e750* slot;
    StackSlot_141a3e750* top;
    StackSlot_141a3e750* newTop;
    StackSlot_141a3e750* check;

    slot = context->top - 1;
    if (slot < context->base)
        goto callPath;
    if (((uint32_t)slot->tagAndPad & 0xf) == 0xa)
        goto errorPath;

callPath:
    if (!FUN_141a03570(context, 1, scratch))
        goto errorPath;
    if (FUN_141a03550(context, DAT_142dfb1e4, scratch))
        goto successPath;

errorPath:
    FUN_141a0f9b0(context, "'module' not called from a Lua function");

successPath:
    top = context->top;
    {
        uint64_t first = (top - 2)->tagAndPad;
        newTop = top + 1;
        top->tagAndPad = first;
        uint64_t second = (top - 2)->value;
        check = newTop - 2;
        top->value = second;
    }
    context->top = newTop;
    if (check >= context->base)
        FUN_141a0b360(context, check, newTop - 1);
    context->top -= 2;
}
}   // namespace f4m_141a3e750

// @f4 0x141a3e800
namespace f4m_141a3e800 {
extern char DAT_142dfbbb8[];

namespace hkbInternal
{
struct HksObject
{
    int type;
    unsigned __int64 value;
};

namespace hks
{
struct HksGlobal
{
    unsigned char unknown000[0x1c8];
    HksObject registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

struct lua_State
{
    unsigned char unknown000[0x10];
    hks::HksGlobal* m_global;
    unsigned char unknown018[0x30];
    hks::ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* state, int index, unsigned __int64* length);
void hksi_lua_pushlstring(lua_State* state, const char* text, unsigned __int64 length);
HksObject hks_obj_getfield(lua_State* state, HksObject table, HksObject key);
const char* luaL_findtable(lua_State* state, int index, const char* name, int hint);
int luaL_error(lua_State* state, const char* format, ...);
void hksi_lua_setfield(lua_State* state, int index, const char* name);
void hksi_lua_pushvalue(lua_State* state, int index);
void lua_call(lua_State* state, int nargs, int nresults);

void FUN_141a3e750(lua_State* state); // hkbInternal::hks::package_module_setfenv

namespace hks
{
// Q14: pushCopy and pushObject do the same push; one goes through the stack's address and one through the state, kept for the bytes.
static __forceinline void pushCopy(lua_State* state, const HksObject& object)
{
    hks::ApiStack* stack = &state->m_apistack;
    HksObject* top = stack->top;
    *top = object;
    stack->top = top + 1;
}

// The script API's settop, inlined.
static __forceinline void setTop(lua_State* state, int index)
{
    state->m_apistack.top = (index < 0 ? state->m_apistack.top + 1 : state->m_apistack.base) + index;
}

static __forceinline void popCount(lua_State* state, int count) { setTop(state, -count - 1); }

static __forceinline void pushObject(lua_State* state, const HksObject& object)
{
    HksObject* top = state->m_apistack.top;
    *top = object;
    state->m_apistack.top = top + 1;
}

static __forceinline void getTable(lua_State* state, const HksObject& table)
{
    const HksObject value = hks_obj_getfield(state, table, state->m_apistack.top[-1]);
    popCount(state, 1);
    pushObject(state, value);
}

static __forceinline void pushString(lua_State* state, const char* text)
{
    if (!text)
    {
        HksObject* top = state->m_apistack.top;
        top->type = 0;
        state->m_apistack.top = top + 1;
    }
    else
        hksi_lua_pushlstring(state, text, strlen(text));
}

static __forceinline void pushIndex(lua_State* state, int index)
{
    const HksObject* source = state->m_apistack.top + index;
    pushCopy(state, *source);
}

// src: PC_PDB_2019 0x141a3e800
int package_module(lua_State* state)
{
    const char* name = luaL_checklstring(state, 1, 0);
    HksObject registry = state->m_global->registry;
    int count = static_cast<int>(state->m_apistack.top - state->m_apistack.base);

    hksi_lua_pushlstring(state, "_LOADED", 7);
    getTable(state, registry);
    HksObject loaded = state->m_apistack.top[-1];
    pushString(state, name);
    getTable(state, loaded);
    HksObject* slot = state->m_apistack.top - 1;
    if (slot < state->m_apistack.base || ((slot->type & 0xf) != 5 && (slot->type & 0xf) != 12))
    {
        state->m_apistack.top = slot;
        if (luaL_findtable(state, -10002, name, 3))
            return luaL_error(state, "name conflict in global table for module \"%s\"", name);
        pushIndex(state, -1);
        hksi_lua_setfield(state, -3, name);
    }

    HksObject module = state->m_apistack.top[-1];
    hksi_lua_pushlstring(state, "_NAME", 5);
    getTable(state, module);
    HksObject* nameSlot = state->m_apistack.top - 1;
    int isNil = 0;
    if (nameSlot >= state->m_apistack.base)
        isNil = (nameSlot->type & 0xf) == 0;
    state->m_apistack.top = nameSlot;
    if (isNil)
    {
        pushObject(state, state->m_apistack.base[0]);
        hksi_lua_setfield(state, -2, "_NAME");
        pushIndex(state, -1);
        hksi_lua_setfield(state, -2, DAT_142dfbbb8);
        const char* dot = strrchr(name, '.');
        if (dot == 0)
            dot = name;
        else
            ++dot;
        hksi_lua_pushlstring(state, name, dot - name);
        hksi_lua_setfield(state, -2, "_PACKAGE");
    }

    pushIndex(state, -1);
    FUN_141a3e750(state);

    for (int i = 2; i <= count; ++i)
    {
        hksi_lua_pushvalue(state, i);
        pushObject(state, state->m_apistack.top[-2]);
        lua_call(state, 1, 0);
    }
    return 0;
}
}
}
}   // namespace f4m_141a3e800

// @f4 0x141a3eb40
namespace f4m_141a3eb40 {
// src: PC_PDB_2019 0x141a3eb40

namespace hkbInternal {
struct lua_State;

const char* luaL_checklstring(lua_State* L, int numArg, unsigned __int64* l);
} // namespace hkbInternal

extern "C" int FUN_141a3deb0(hkbInternal::lua_State* s, const char* path, const char* init);

namespace hkbInternal {
namespace hks {

int package_loadlib(lua_State* s) {
    const char* path = luaL_checklstring(s, 1, nullptr);
    const char* init = luaL_checklstring(s, 2, nullptr);
    return FUN_141a3deb0(s, path, init);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3eb40

// @f4 0x141a3eb90
namespace f4m_141a3eb90 {
extern unsigned char DAT_142df2658[];
void FUN_141a03300(__int64, int, int);
int FUN_141a0b410(__int64, __int64, __int64);
void FUN_141a0b500(__int64, __int64, __int64);
void FUN_141a0f870(__int64, int, int);
void FUN_141a53780(__int64, int, __int64);

int FUN_141a3eb90(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    __int64 value6;
    unsigned int value7;
    FUN_141a0f870(obj, 1, (unsigned int)(1 + 4));
    value = *(__int64*)((char*)obj + 0x50);
    value2 = *(__int64*)((char*)obj + 0x48);
    if ((unsigned __int64)value < (unsigned __int64)value2) {
        if ((unsigned int)FUN_141a0b410(obj, value, value2) != 0) {
            *(__int64*)((char*)obj + 0x48) = value2 + 16;
            goto done;
        }
    }
    FUN_141a03300(obj, 0, 0);
    ptr = *(__int64*)((char*)obj + 0x48);
    value3 = *(__int64*)((char*)ptr - 0x10);
    value4 = ptr + 16;
    *(__int64*)ptr = value3;
    *(__int64*)((char*)ptr + 8) = *(__int64*)((char*)ptr - 8);
    value5 = *(__int64*)((char*)obj + 0x50);
    *(__int64*)((char*)obj + 0x48) = value4;
    if ((unsigned __int64)value5 < (unsigned __int64)value4) {
        FUN_141a0b500(obj, value5, value4 + -16);
        *(__int64*)((char*)obj + 0x48) += (__int64)-16;
    }
    done:
    ptr2 = *(__int64*)((char*)obj + 0x48);
    *(__int64*)ptr2 = *(__int64*)((char*)obj + 0x70);
    value6 = *(__int64*)((char*)obj + 0x78);
    value7 = -2;
    *(__int64*)((char*)ptr2 + 8) = value6;
    *(__int64*)((char*)obj + 0x48) = ptr2 + 16;
    FUN_141a53780(obj, value7, (__int64)DAT_142df2658);
    return 0;
}
}   // namespace f4m_141a3eb90

// @f4 0x141a3ec60
namespace f4m_141a3ec60 {
void FUN_141a0f9b0(void*, const char*);

void FUN_141a3ec60(void* apArg1)
{
    FUN_141a0f9b0(apArg1, "profile.tick() has been deprecated. Please call hks_tick() from C instead.");
}
}   // namespace f4m_141a3ec60

// @f4 0x141a3ec80
namespace f4m_141a3ec80 {
void FUN_141a03490();

int FUN_141a3ec80()
{
    FUN_141a03490();
    return 0;
}
}   // namespace f4m_141a3ec80

// @f4 0x141a3eca0
namespace f4m_141a3eca0 {
struct LuaState {
    unsigned long long opaque;
};

extern void* FUN_141a0f680(LuaState* L, int one, int zero);
extern void FUN_141a03500(LuaState* L, void* result);

// src: PC_PDB_2019 0x141a3eca0
int FUN_141a3eca0(LuaState* L)
{
    void* result = FUN_141a0f680(L, 1, 0);
    FUN_141a03500(L, result);
    return 0;
}
}   // namespace f4m_141a3eca0

// @f4 0x141a3ecd0
namespace f4m_141a3ecd0 {
struct LuaState {
    unsigned long long opaque;
};

extern void* FUN_141a0f680(LuaState* L, int one, int zero);
extern void FUN_141a034f0(LuaState* L, void* result);

// src: PC_PDB_2019 0x141a3ecd0
int FUN_141a3ecd0(LuaState* L)
{
    void* result = FUN_141a0f680(L, 1, 0);
    FUN_141a034f0(L, result);
    return 0;
}
}   // namespace f4m_141a3ecd0

// @f4 0x141a3ed00
namespace f4m_141a3ed00 {
// src: PC_PDB_2019 0x141a3ed00
namespace hkbInternal {
namespace hks {

int profile_dummy(int)
{
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3ed00

// @f4 0x141a3ed10
namespace f4m_141a3ed10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void* FUN_141a1b3a0(void*, int, int);

Object* FUN_141a3ed10(Object* apArg1, void* apArg2)
{
    apArg1->m18 = apArg2;
    void* result = FUN_141a1b3a0(apArg2, 0x400, 0x15);
    apArg1->m8 = 0x400;
    apArg1->m10 = 0;
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace f4m_141a3ed10

// @f4 0x141a3ed60
namespace f4m_141a3ed60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a064d0(void*, void*, void*, int);

void FUN_141a3ed60(Object* apArg1)
{
    FUN_141a064d0(apArg1->m18->m10, apArg1->m0, apArg1->m8, 0x15);
}
}   // namespace f4m_141a3ed60

// @f4 0x141a3ed90
namespace f4m_141a3ed90 {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_BUFFER = 21 };   // type name from the callee symbol; enumerator named here, value from the call

// The memory manager of a Lua runtime.
class MemoryManager {
public:
    void release(void* p, unsigned __int64 size, AllocTypes type);
};

// The state shared by every thread of a Lua runtime; its memory manager comes first.
struct HksGlobal {
    MemoryManager m_memory;
};
}

struct lua_State {
    char unk000[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// A growable byte buffer allocated from a Lua state's memory.  src: PC_PDB_2019
class MemoryBuffer {
public:
    void grow();

    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_curr;
    lua_State* m_state;
};

// Doubles the buffer: copies the data into a block twice the size and releases the old one.
// src: PC_PDB_2019 0x141a3ed90
void MemoryBuffer::grow()
{
    unsigned __int64 newSize = m_size * 2;
    char* newData = static_cast<char*>(getMemoryNoHeader(m_state, newSize, HKS_MEMCAT_BUFFER));
    memcpy(newData, m_data, m_size);
    m_state->m_global->m_memory.release(m_data, m_size, HKS_MEMCAT_BUFFER);
    m_data = newData;
    m_size = newSize;
}

}
}
}   // namespace f4m_141a3ed90

// @f4 0x141a3ee10
namespace f4m_141a3ee10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_141a0f030(Object*, void (*)(), void*);
void FUN_141a109f0(Object*, int);
void FUN_141a4c920();
void FUN_141a52750(Object*, void*, void*);

int FUN_141a3ee10(Object* apArg1)
{
    Object5* value4;
    Object3* sub;
    void* value3;
    if ((void*)&apArg1->m50->m20 < (void*)apArg1->m48)
    {
        sub = (Object3*)&apArg1->m50->m20;
        if ((sub->m0 & 0xf) == 7)
        {
            value4 = (Object5*)&sub->m8->m20;
            goto L_3f;
        }
        if ((sub->m0 & 0xf) != 2)
        {
            goto L_3d;
        }
        value3 = sub->m8;
    }
    else
    {
        L_3d: ;
        value3 = 0;
    }
    value4 = (Object5*)value3;
    L_3f: ;
    apArg1->m48 = ((uint8_t*)apArg1->m48 - 0x10);
    FUN_141a109f0(apArg1, 1);
    FUN_141a0f030(apArg1, FUN_141a4c920, value4);
    FUN_141a52750(apArg1, value4->m0, value4->m10);
    return 1;
}
}   // namespace f4m_141a3ee10

// @f4 0x141a3eea0
namespace f4m_141a3eea0 {
// src: PC_PDB_2019 0x141a3eea0 hkbInternal::hks::serialize_persist
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void luaL_checkany(lua_State* s, int narg);
extern "C" void FUN_141a03460(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int flags);  // src: reasoned (push closure)
extern "C" int FUN_141a033d0(lua_State* s, int nargs, int nresults, int errfunc);                          // src: reasoned (pcall)
int FUN_141a03320(lua_State* s);                                                                // src: reasoned (error)
namespace hks {
class MemoryBuffer {
public:
  MemoryBuffer(lua_State* s);
  ~MemoryBuffer();
  char m_data[0x20];
};
int FUN_141a3ee10(lua_State* s);
int FUN_141a3eea0(lua_State* s)
{
  luaL_checkany(s, 2);
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  int status;
  {
    MemoryBuffer buf(s);
    FUN_141a03460(s, FUN_141a3ee10, 0, "persist_wrapper", 0);
    HksObject* top = s->m_top;
    HksObject saved = top[-1];
    long long n = (int)(top - s->m_base);
    for (long long i = 1; i < n; i++) top[-i] = top[-i - 1];
    top[-n] = saved;
    top->v = (unsigned long long)&buf;
    top->t = 2;
    s->m_top = top + 1;
    status = FUN_141a033d0(s, 3, 1, 0);
  }
  if (status)
    return FUN_141a03320(s);
  return 1;
}
}
}
}   // namespace f4m_141a3eea0

// @f4 0x141a3efd0
namespace f4m_141a3efd0 {
// src: PC_PDB_2019 0x141a3efd0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
void hks_unpersist(lua_State* s, const char* (*reader)(lua_State*, void*, unsigned long long*), void* ud);
extern const char* DAT_141a4c220(lua_State*, void*, unsigned long long*);
namespace hks {
int FUN_141a3efd0(lua_State* s)
{
  HksObject* arg = s->m_base + 1;
  HksObject* top = s->m_top;
  void* ud;
  if (arg < top) {
    unsigned int type = arg->t & 0xf;
    if (type == 7)
      ud = (char*)arg->v + 0x20;
    else if (type == 2)
      ud = (void*)arg->v;
    else
      ud = 0;
  } else
    ud = 0;
  s->m_top = top - 1;
  hksL_checktable(s, 1);
  hks_unpersist(s, DAT_141a4c220, ud);
  return 1;
}
}
}
}   // namespace f4m_141a3efd0
