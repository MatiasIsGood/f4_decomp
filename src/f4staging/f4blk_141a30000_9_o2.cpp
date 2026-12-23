// src/f4staging/f4blk_141a30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141a390c0
namespace f4m_141a390c0 {
namespace hkbInternal
{
struct lua_State;

// One script value slot: sixteen bytes.
struct TValue
{
    void* m_first;
    void* m_second;
};

int hks_debugprint(lua_State* L, int level);
}

// src: REASONED (no name in the shared symbol map; reports the value-stack size)
int FUN_141a390c0(hkbInternal::lua_State* L)
{
    hkbInternal::TValue* pEnd = *(hkbInternal::TValue**)((char*)L + 0x48);
    hkbInternal::TValue* pBegin = *(hkbInternal::TValue**)((char*)L + 0x50);
    return hkbInternal::hks_debugprint(L, (int)(pEnd - pBegin));
}
}   // namespace f4m_141a390c0

// @f4 0x141a390e0
namespace f4m_141a390e0 {
namespace hkbInternal { namespace hks {
// src: PC_PDB_2019 0x141a390e0
int debug_c_breakpoint() { __debugbreak(); return 0; }
} }
}   // namespace f4m_141a390e0

// @f4 0x141a390f0
namespace f4m_141a390f0 {
namespace hkbInternal
{
	struct HksObject { uint64_t raw[2]; };

	struct lua_State
	{
		uint8_t unk00[0x48];
		HksObject* m_top;   // 48
		HksObject* m_base;  // 50

		void FUN_141a0f870(int idx, int type);  // check argument type
		int FUN_141a390f0();
	};

	int hks_obj_setfenv(lua_State* s, const HksObject* obj, const HksObject* env);

	// src: reasoned - sets the environment table on top of the stack for the value below it, popping the table;
	// returns whether it was applied.
	int lua_State::FUN_141a390f0()
	{
		if (static_cast<int>(m_top - m_base) < 2)
			return 0;
		FUN_141a0f870(-1, 5);
		const HksObject* obj = m_top - 2;
		const int result = obj >= m_base ? hks_obj_setfenv(this, obj, m_top - 1) : 0;
		m_top--;
		return result != 0;
	}
}
}   // namespace f4m_141a390f0

// @f4 0x141a39170
namespace f4m_141a39170 {
namespace hkbInternal {

struct HksObject
{
    uint64_t value;     // 0x00
    uint64_t type;      // 0x08
};

struct lua_State
{
    char pad00[0x48];
    HksObject* top;     // 0x48
    HksObject* base;    // 0x50
};

const char* luaL_checklstring(lua_State* L, int narg, uint64_t* len);

}

void FUN_141a0f870(hkbInternal::lua_State* L, int narg, int type);
void FUN_141a035d0(hkbInternal::lua_State* L, const char* name);

// src: PC_PDB_2019 0x141a39170
int FUN_141a39170(hkbInternal::lua_State* s)
{
    FUN_141a0f870(s, 1, 6);
    const char* name = hkbInternal::luaL_checklstring(s, 2, 0);
    hkbInternal::HksObject* top = s->top;
    *top = *s->base;
    s->top = top + 1;
    FUN_141a035d0(s, name);
    return 0;
}
}   // namespace f4m_141a39170

// @f4 0x141a391d0
namespace f4m_141a391d0 {
extern void FUN_141a0b300(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141a391d0(int64_t argument1)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  if ((int)(((int64_t)value1 - (int64_t)*(uint32_t **)(argument1 + 0x50)) >> 4) < 1){
    return 0;
  }
  if (value1 + -4 < *(uint32_t **)(argument1 + 0x50)) {
    *value1 = 0;
  }
  else {
    FUN_141a0b300((uint64_t)(argument1), (uint64_t)(value1 + -4), (uint64_t)(value1));
  }
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return 1;
}
}   // namespace f4m_141a391d0

// @f4 0x141a39240
namespace f4m_141a39240 {
namespace hkbInternal {
struct HksObject {
    int t;
    union { void* object; float number; } v;
};
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat, *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};

int hksi_lua_type(lua_State*, int);
lua_State* hksi_lua_tothread(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, unsigned __int64*);
int hksi_lua_isnumber(lua_State*, int);
int hksi_lua_tointeger(lua_State*, int);
int lua_getstack(lua_State*, int, lua_Debug*);
int hksi_lua_isfunction(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, unsigned __int64, const char*, ...);
int lua_getinfo(lua_State*, const char*, lua_Debug*);
int luaL_error(lua_State*, const char*, ...);
int luaL_argerror(lua_State*, int, const char*);
void lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
void hksi_lua_setfield(lua_State*, int, const char*);

static inline void setTop(lua_State* s, int index) {
    if (index >= 0) {
        HksObject* end = s->m_apistack.base + index;
        for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
            slot->t = 0;
        s->m_apistack.top = end;
    } else {
        s->m_apistack.top += index + 1;
    }
}

static inline void moveResults(lua_State* from, lua_State* to, int count) {
    if (from == to) return;
    HksObject* source = from->m_apistack.top - count;
    HksObject* dest = to->m_apistack.top;
    for (ptrdiff_t i = count; i != 0; --i) *dest++ = *source++;
    to->m_apistack.top += count;
    from->m_apistack.top -= count;
}

static inline void pushNil(lua_State* s) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
}
static inline void setStringField(lua_State* s, const char* key, const char* value) {
    if (!value) pushNil(s);
    else hksi_lua_pushlstring(s, value, strlen(value));
    hksi_lua_setfield(s, -2, key);
}
static inline void setNumberField(lua_State* s, const char* key, float value) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 3;
    slot->v.number = value;
    s->m_apistack.top = slot + 1;
    hksi_lua_setfield(s, -2, key);
}
}

using namespace hkbInternal;

static inline lua_State* getThread(lua_State* s, int& index) {
    lua_State* thread = s;
    index = 1;
    if (hksi_lua_type(thread, index) == 8) {
        thread = hksi_lua_tothread(thread, 1);
        index = 2;
    }
    return thread;
}

int FUN_141a39240(lua_State* s) {
    int arg;
    lua_State* thread = getThread(s, arg);
    const char* options = luaL_optlstring(s, arg + 1, "nSluf", 0);
    setTop(s, arg);
    int previous = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    lua_Debug record;
    char query[16];
    if (hksi_lua_isnumber(s, arg)) {
        if (!lua_getstack(thread, hksi_lua_tointeger(s, arg), &record)) {
            pushNil(s);
            return 1;
        }
        hkss_stringPrint(query, sizeof(query), "%s", options);
    } else if (hksi_lua_isfunction(s, arg)) {
        hksi_lua_pushvalue(s, arg);
        moveResults(s, thread, 1);
        hkss_stringPrint(query, sizeof(query), ">%s", options);
    } else {
        return luaL_argerror(s, arg, "function or level expected");
    }

    for (const char* p = (query[0] == '>' ? query + 1 : query); *p; ++p) {
        switch (*p) {
        case 'L': case 'S': case 'f': case 'l': case 'n': case 'u': break;
        default: return luaL_argerror(s, arg + 2, "invalid option");
        }
    }
    if (!lua_getinfo(thread, query, &record))
        return luaL_error(s, "couldn't get debug info");
    int results = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base) - previous;
    moveResults(thread, s, results);
    lua_createtable(s, 0, 0);
    for (const char* p = query; *p; ++p) {
        switch (*p) {
        case 'n':
            setStringField(s, "name", record.name);
            setStringField(s, "namewhat", record.namewhat);
            break;
        case 'S':
            setStringField(s, "source", record.source);
            setStringField(s, "short_src", record.short_src);
            setNumberField(s, "linedefined", static_cast<float>(record.linedefined));
            setNumberField(s, "lastlinedefined", static_cast<float>(record.lastlinedefined));
            setStringField(s, "what", record.what);
            break;
        case 'l': setNumberField(s, "currentline", static_cast<float>(record.currentline)); break;
        case 'u': setNumberField(s, "nups", static_cast<float>(record.nups)); break;
        case 'L': {
            HksObject* slot = s->m_apistack.top;
            *slot = slot[-2];
            s->m_apistack.top = slot + 1;
            hksi_lua_setfield(s, -2, "activelines");
            break;
        }
        case 'f':
            hksi_lua_pushvalue(s, -1 - results);
            hksi_lua_setfield(s, -2, "func");
            break;
        }
    }
    return 1;
}
}   // namespace f4m_141a39240

// @f4 0x141a397d0
namespace f4m_141a397d0 {
// Havok Script (hks) debug library: getlocal, after Lua 5.1's ldblib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    struct lua_Debug
    {
        uint64_t m_data[0x4a];   // 0x250 bytes
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TFUNCTION = 6,
        LUA_TTHREAD = 8,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    int luaL_checkinteger(lua_State* L, int narg);
    int lua_getstack(lua_State* L, int level, lua_Debug* ar);
    const char* lua_getlocal(lua_State* L, lua_Debug* ar, int n);
    int luaL_argerror(lua_State* L, int narg, const char* extramsg);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }

    __forceinline lua_State* hksi_lua_tothread(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TTHREAD)
            return 0;
        return (lua_State*)o->v;
    }

    __forceinline lua_State* getthread(lua_State* L, int* arg)
    {
        *arg = hksi_lua_type(L, 1) == LUA_TTHREAD;
        if (*arg)
            return hksi_lua_tothread(L, 1);
        return L;   // function will operate over current thread
    }

    __forceinline void hksi_lua_xmove1(lua_State* from, lua_State* to)
    {
        if (from == to)
            return;
        const HksObject* src = &from->m_top[-1];
        HksObject* dst = to->m_top;
        *dst = *src;
        to->m_top += 1;
        from->m_top -= 1;
    }

    // swap the two top values
    __forceinline void hksi_lua_insert2(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = c;
        L->m_top = top;
    }
}

extern const char DAT_142dfb5f0[];   // "level out of range"

// src: PC_PDB_2019 0x141a397d0
int FUN_141a397d0(hkbInternal::lua_State* L)   // db_getlocal
{
    using namespace hkbInternal;
    int arg;
    lua_State* L1 = getthread(L, &arg);
    lua_Debug ar;
    int level = luaL_checkinteger(L, arg + 1);
    int n = luaL_checkinteger(L, arg + 2);
    if (level < 0)
        return 0;
    if (!lua_getstack(L1, level, &ar))   // out of range?
        return luaL_argerror(L, arg + 1, DAT_142dfb5f0);
    const char* name = lua_getlocal(L1, &ar, n);
    if (!name)
        return 0;
    hksi_lua_xmove1(L1, L);
    hksi_lua_pushlstring(L, name, strlen(name));
    hksi_lua_insert2(L);
    return 2;
}
}   // namespace f4m_141a397d0

// @f4 0x141a39940
namespace f4m_141a39940 {
// src: PC_PDB_2019 0x141a39940
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; TValue* base; };
void FUN_141a0f5e0(lua_State* L, int idx);
int FUN_141a0b410(lua_State* L, const TValue* obj, TValue* out);
int FUN_141a39940(lua_State* L) {
    FUN_141a0f5e0(L, 1);
    TValue* base = L->base;
    TValue* top = L->top;
    if (base < top && FUN_141a0b410(L, base, top)) {
        L->top = top + 1;
        return 1;
    }
    TValue* t = L->top;
    t->type = 0;
    L->top = t + 1;
    return 1;
}
}   // namespace f4m_141a39940

// @f4 0x141a399c0
namespace f4m_141a399c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x30];
    Object3* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x1c8];
    void* m1c8; // +0x1c8
    void* m1d0; // +0x1d0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


int FUN_141a399c0(Object* apArg1)
{
    Object2* value = apArg1->m10;
    Object3* value2 = apArg1->m48;
    apArg1->m48->m0 = apArg1->m10->m1c8;
    value2->m8 = value->m1d0;
    apArg1->m48 = (Object3*)&value2->m10;
    return 1;
}
}   // namespace f4m_141a399c0

// @f4 0x141a39a00
namespace f4m_141a39a00 {
struct Object2;
struct Object3;
struct TValue;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48;
    Object2* m50;
};

struct Object2
{
    int m0;
};

struct TValue
{
    void* value;
    void* type;
};

extern "C" {
const char* FUN_141a03580(void*, int, int);
int FUN_141a0f620(void*, int);
void* FUN_141a0f870(void*, int, int) throw();
void FUN_141a52750(void*, const char*, uint64_t);
}

int FUN_141a39a00(Object* apArg1)
{
    FUN_141a0f870(apArg1, 1, 5 + 1);
    int n = FUN_141a0f620(apArg1, 2);
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        if ((0xf & apArg1->m50->m0) == 0xa)
        {
            return 0;
        }
    }
    const char* name = FUN_141a03580(apArg1, 1, n);
    if (0 != name)
    {
        uint64_t length = strlen(name);
        FUN_141a52750(apArg1, name, length);
        Object3* top = (&apArg1->m48)[0];
        auto t1 = (uint8_t*)top;
        TValue* slot = (TValue*)(t1 - 0x20);
        TValue tmp = *(slot + 1);
        slot[1] = slot[0];
        slot[0] = tmp;
        (&apArg1->m48)[0] = top;
        return 2;
    }
    return 0;
}
}   // namespace f4m_141a39a00

// @f4 0x141a39ab0
namespace f4m_141a39ab0 {
namespace hkbInternal {

struct HksObject {
    union {
        struct {
            unsigned int t;
            unsigned int pad;
        };
        long long w;
    };
    long long v;
};

struct lua_Debug {
    char data[0x250];
};

struct lua_State {
    char m_pad0[0x48];
    HksObject* m_top;
    HksObject* m_base;
};

int luaL_checkinteger(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
int luaL_argerror(lua_State* s, int narg, const char* extramsg);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
int FUN_141a03570(lua_State* s, int level, lua_Debug* ar);
const char* FUN_141a03590(lua_State* s, lua_Debug* ar, int n);

namespace hks {

// src: PC_PDB_2019 0x141a39ab0
int debug_setlocal(lua_State* s)
{
    lua_Debug ar;
    size_t len = (size_t)-1;
    HksObject* first = s->m_base;
    int type;
    if (first >= s->m_top) {
        type = -1;
    } else {
        int t = first->t & 0xf;
        type = ((unsigned)(t - 9) > 1) ? t : 6;
    }
    int arg = (type == 8);
    lua_State* L1;
    if (arg) {
        L1 = 0;
        if (first < s->m_top && (first->t & 0xf) == 8)
            L1 = (lua_State*)first->v;
    } else {
        L1 = s;
    }
    int level = luaL_checkinteger(s, arg + 1);
    int nvar = luaL_checkinteger(s, arg + 2);
    luaL_checkany(s, arg + 3);
    if (level < 0)
        return 0;
    if (!FUN_141a03570(L1, level, &ar))
        luaL_argerror(s, arg + 1, "(level out of range)");
    if (s != L1) {
        HksObject* src = s->m_top;
        HksObject* dst = L1->m_top;
        dst->w = src[-1].w;
        dst->v = src[-1].v;
        L1->m_top += 1;
        s->m_top -= 1;
    }
    const char* name = FUN_141a03590(L1, &ar, nvar);
    if (!name) {
        L1->m_top -= 1;
        return 0;
    }
    do {
        ++len;
    } while (name[len]);
    hksi_lua_pushlstring(s, name, len);
    return 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a39ab0

// @f4 0x141a39c10
namespace f4m_141a39c10 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad4;
    int v;
    int padc;
};

struct lua_State {
    char pad0[0x48];
    HksObject* top;
    HksObject* base;
};

void luaL_checkany(lua_State* L, int narg);
void luaL_argcheck(lua_State* L, int cond, int numarg, const char* extramsg);
int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);

static __forceinline bool hks_is_nil(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    return o < L->top && (o->t & 0xf) == 0;
}

static __forceinline bool hks_is_table(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    if (o < L->top) {
        unsigned int t = o->t & 0xf;
        if (t == 5 || t == 0xc) {
            return true;
        }
    }
    return false;
}

static __forceinline bool hks_is_struct(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    return o < L->top && (o->t & 0xf) == 0xc;
}

namespace hks {

// src: PC_PDB_2019 0x141a39c10
int debug_setmetatable(lua_State* s)
{
    luaL_checkany(s, 1);
    luaL_argcheck(s, hks_is_nil(s, 2) || hks_is_table(s, 2) || hks_is_struct(s, 2), 2, "nil, table or struct expected");

    HksObject* newTop = s->base + 2;
    for (HksObject* p = s->top; p < newTop; ++p) {
        p->t = 0;
    }
    s->top = newTop;

    if (s->base < s->top) {
        hks_obj_setmetatable(s, s->base, s->top - 1);
        s->top--;
    }

    HksObject* top = s->top;
    top->v = 1;
    top->t = 1;
    s->top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a39c10

// @f4 0x141a39cf0
namespace f4m_141a39cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x48];
    Object4* m48;
    Object2* m50;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x2c];
    unsigned char m30;
};

struct Object3
{
    int m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0xc];
    unsigned char m10;
};

const char* FUN_141a035a0(void*, int, int);
void* FUN_141a0f5e0(void*, int);
int FUN_141a0f620(void*, int);
void* FUN_141a0f870(void*, int, int);
void* FUN_141a52750(void*, const char*, size_t);

int FUN_141a39cf0(Object* apArg1)
{
    FUN_141a0f870(apArg1, 1, 1 + 5);
    int result2 = FUN_141a0f620(apArg1, 2);
    FUN_141a0f5e0(apArg1, 3);
    void* value7 = &apArg1->m50->m30;
    if ((void*)apArg1->m48 < (void*)&apArg1->m50->m30)
    {
        void* value4 = apArg1->m48;
        void* value5 = &apArg1->m50->m30;
        Object3* cur = (Object3*)value4;
        do
        {
            cur->m0 = 0;
            cur = (Object3*)((uint8_t*)cur + 0x10);
        } while (((void*)(cur)) < (void*)value5);
        value7 = value5;
    }
    Object2* value8 = apArg1->m50;
    apArg1->m48 = (Object4*)value7;
    if ((void*)value8 < (void*)value7)
    {
        if ((value8->m0 & 0xf) == 0xa)
        {
            return 0;
        }
    }
    const char* result4 = FUN_141a035a0(apArg1, 1, result2);
    if (result4 == 0)
    {
        Object4* value10 = apArg1->m48;
        value10->m0 = 0;
        apArg1->m48 = (Object4*)((uint8_t*)value10 + 0x10);
    }
    else
    {
        FUN_141a52750(apArg1, result4, strlen(result4));
    }
    return 1;
}
}   // namespace f4m_141a39cf0

// @f4 0x141a39dd0
namespace f4m_141a39dd0 {
namespace hkbInternal {

// Script value slot (16 bytes): type tag in the low nibble of the first word.
struct HksObject {
    uint32_t type;
    uint64_t value;
};

struct lua_State {
    char header[0x48];
    HksObject* top;
    HksObject* base;
};

int luaL_optinteger(lua_State* L, int narg, int def);
HksObject hks_obj_newlstringhashed(lua_State* L, const char* str, size_t len, uint32_t hash);
void hks_traceback(lua_State* L, lua_State* L1, int msg, int level);
void lua_concat(lua_State* L, int n);

extern const char DAT_142c55330[];

// src: PC_PDB_2019 0x141a39dd0
int debug_traceback(lua_State* s)
{
    lua_State* L1 = s;
    HksObject* first = s->base;
    int firstType = first < s->top ? (int)(first->type & 0xf) : -1;
    if (firstType == 8) {
        L1 = (s->base < s->top && (s->base->type & 0xf) == 8) ? (lua_State*)s->base->value : 0;
        HksObject* top = s->top;
        int n = -(int)(top - s->base);
        for (int i = n; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    if (s->base < s->top && (unsigned)((s->base->type & 0xf) - 9) <= 1) {
        HksObject* end = s->base + 1;
        HksObject* top = s->top;
        while (top < end) {
            top->type = 0;
            top++;
        }
        s->top = end;
        return 1;
    }
    int level = luaL_optinteger(s, 2, s == L1);
    HksObject* top = s->top;
    HksObject* base = s->base;
    if (base < top && (unsigned)((base->type & 0xf) - 3) <= 1) {
        HksObject* end = s->base + 1;
        while (top < end) {
            top->type = 0;
            top++;
        }
        s->top = end;
        HksObject str = hks_obj_newlstringhashed(s, DAT_142c55330, 1, 0x6b36abba);
        HksObject* slot = s->top;
        *slot = str;
        s->top = slot + 1;
        hks_traceback(s, L1, level, 10);
        lua_concat(s, 3);
    } else {
        hks_traceback(s, L1, level, 10);
    }
    return 1;
}

}
}   // namespace f4m_141a39dd0

// @f4 0x141a39f90
namespace f4m_141a39f90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
};

struct Object2
{
    uint64_t m8;
    uint64_t m14;
};

struct Object3
{
    uint64_t m0;
    uint64_t m8;
    uint8_t pad10[0x38];
    uint64_t m48;
    uint64_t m50;
};

struct Object4
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint32_t m8;
    uint64_t m10;
};

struct Object5
{
    uint64_t m0;
};

extern char DAT_142db89f4[];
extern char DAT_142df36e0[];

extern "C" void FUN_141a52750(void*, const char*, uint64_t);
extern "C" void FUN_141a0ad40(void*, void*, uint64_t*);
extern "C" void FUN_141a03dc0(void*, const char*, ...);

void FUN_141a39f90(Object3* a, Object* b, uint64_t* c)
{
    uint32_t type = *(uint32_t*)b & 0xf;
    if (type == 0)
    {
        FUN_141a52750(a, DAT_142df36e0, 3);
        ++*c;
        return;
    }
    if (type == 3)
    {
        uint32_t value = *(uint32_t*)((uint8_t*)b + 8);
        Object4* obj = *(Object4**)((uint8_t*)a + 0x48);
        obj->m8 = value;
        obj->m0 = 3;
        Object4* end = (Object4*)((uint8_t*)obj + 0x10);
        *(Object4**)((uint8_t*)a + 0x48) = end;
        Object4* begin = (Object4*)((uint8_t*)end - 0x10);
        if ((uint8_t*)begin >= *(uint8_t**)((uint8_t*)a + 0x50))
            FUN_141a0ad40(a, begin, 0);
        ++*c;
        return;
    }
    if (type == 4)
    {
        Object2* str = *(Object2**)((uint8_t*)b + 8);
        uint64_t len = *(uint64_t*)((uint8_t*)str + 8) & 0x3fffffffffffffff;
        if (len <= 8)
        {
            FUN_141a03dc0(a, "'%s'", (char*)b->m8 + 0x14);
            ++*c;
            return;
        }
        FUN_141a52750(a, DAT_142db89f4, 1);
        ++*c;
        FUN_141a52750(a, (char*)b->m8 + 0x14, 8);
        ++*c;
        FUN_141a52750(a, "...'", 4);
        ++*c;
        return;
    }
    if (type == 1)
    {
        if (*(uint32_t*)((uint8_t*)b + 8) != 0)
            FUN_141a52750(a, "true", 4);
        else
            FUN_141a52750(a, "false", 5);
        ++*c;
        return;
    }
    if (type == 2)
    {
        FUN_141a03dc0(a, "LightUserData: %x", *(void**)((uint8_t*)b + 8));
    }
}
}   // namespace f4m_141a39f90
