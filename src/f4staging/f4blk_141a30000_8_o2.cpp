// src/f4staging/f4blk_141a30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a38040
namespace f4m_141a38040 {
namespace hkbInternal {

struct HksClosure;

union HksValue {
    HksClosure* cClosure;
    void* ptr;
    uint64_t u64;
};

struct HksObject {
    int t;
    HksValue v;
};

struct HksClosure {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    HksObject m_upvalues[1];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);

inline void pushobject(lua_State* s, const HksObject* obj) {
    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

inline void pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    top++;
    s->m_apistack.top = top;
    top[-1].v.ptr = 0;
}

namespace hks {

// src: PC_PDB_2019 0x141a38040
int base_hpairs(lua_State* s) {
    hksL_checktable(s, 1);
    pushobject(s, &s->m_apistack.base[-1].v.cClosure->m_upvalues[0]);
    pushobject(s, &s->m_apistack.base[0]);
    pushnil(s);
    return 3;
}

}
}
}   // namespace f4m_141a38040

// @f4 0x141a380b0
namespace f4m_141a380b0 {
// src: PC_PDB_2019 0x141a380b0

namespace hkbInternal
{
    union HksValue
    {
        void*        p;
        double       n;
        int          i;
        unsigned int u;
    };

    struct HksObject
    {
        unsigned int t;     // +0x00
        HksValue     v;     // +0x08
    };

    struct ApiStack
    {
        HksObject* top;         // +0x00
        HksObject* base;        // +0x08
        HksObject* alloc_top;   // +0x10
        HksObject* bottom;      // +0x18
    };

    struct lua_State
    {
        char      m_unknown[0x48];
        ApiStack  m_apistack;   // +0x48
    };

    // 0x141a109f0
    void hksL_checktable(lua_State* s, int n);

    namespace hks
    {
        // Pushes the ipairs iterator, the table and 0, and reports three results.
        int base_ipairs(lua_State* s)      // 0x141a380b0
        {
            hkbInternal::hksL_checktable(s, 1);

            ApiStack&  st = s->m_apistack;
            const HksObject* fn = (const HksObject*)((const char*)st.base[-1].v.p + 0x30);

            HksObject* p = st.top;
            *p = *fn;
            st.top = p + 1;

            HksObject* t = st.top;
            t[0] = *st.base;
            t[1].v.i = 0;
            t[1].t = 3;
            st.top = t + 2;
            return 3;
        }
    }
}
}   // namespace f4m_141a380b0

// @f4 0x141a38120
namespace f4m_141a38120 {
// src: PC_PDB_2019 0x141a38120
namespace hkbInternal {
struct HksObject { unsigned long long a; unsigned long long b; };
struct HksGlobal { char pad[0x208]; HksObject m_names[64]; };
struct lua_State {
  char pad0[0x10]; HksGlobal* m_global; char pad1[0x30]; HksObject* m_top; HksObject* m_base;
};
int luaL_argerror(lua_State* s, int narg, const char* msg);
namespace hks {
int FUN_141a38120(lua_State* s)
{
  int type = *(unsigned int*)s->m_base & 0xf;
  if (type == -1)
    luaL_argerror(s, 1, "value expected");
  const HksObject* name = &s->m_global->m_names[type + 0x1b];
  HksObject* top = s->m_top;
  top->a = name->a;
  top->b = name->b;
  s->m_top = top + 1;
  return 1;
}
}
}
}   // namespace f4m_141a38120

// @f4 0x141a38190
namespace f4m_141a38190 {
extern "C" void FUN_141a0f5e0(void* s, int kind);

struct HksToken_141a38190
{
    int type;
    uint8_t pad08[4];
    int flags;
    uint8_t pad10[4];
};

struct HksStack_141a38190
{
    uint8_t pad00[0x48];
    HksToken_141a38190* top;
    HksToken_141a38190* end;
};

// src: PC_PDB_2019 0x141a38190
int base_istable(HksStack_141a38190* s)
{
    FUN_141a0f5e0(s, 1);

    HksToken_141a38190* current = s->end;
    HksToken_141a38190* base = s->top;

    int tokenType;
    if (current >= base) {
        tokenType = -1;
    } else {
        int kind = current->type & 0xf;
        int adjusted = kind - 9;
        tokenType = (unsigned int)adjusted > 1 ? kind : 6;
    }

    HksToken_141a38190* destination = base - 1;
    s->top = destination;

    if (tokenType == 5 || tokenType == 0xc) {
        destination->flags = 1;
        destination->type = 1;
        s->top = destination + 1;
        return 1;
    }

    destination->flags = 0;
    destination->type = 1;
    s->top = destination + 1;
    return 1;
}
}   // namespace f4m_141a38190

// @f4 0x141a38220
namespace f4m_141a38220 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
	int type;
	char pad[0xc];
};

namespace hks {
struct CallStack {
	void growApiStack(hkbInternal::lua_State*, int);
};
}

struct lua_State {
	char pad0[0x18];
	hks::CallStack callStack;
	char pad1[0x2f];
	HksObject* top;
	const HksObject* base;
	HksObject* limit;
};

void hksL_checktable(lua_State*, int);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
int luaL_error(lua_State*, const char*, ...);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);

inline int objlen_at_base(lua_State* s)
{
	if (s->base >= s->top)
		return 0;
	return (int)hks_obj_objlen(s, s->base);
}

namespace hks {

// src: PC_PDB_2019 0x141a38220
int base_unpack(hkbInternal::lua_State* s)
{
	hksL_checktable(s, 1);
	int i = luaL_optinteger(s, 2, 1);
	int j = luaL_optinteger(s, 3, objlen_at_base(s));
	if (i > j)
		return 0;
	int n = j - i + 1;
	if (n > 0) {
		if (s->top + n > s->limit)
			s->callStack.growApiStack(s, n);
		while (i <= j) {
			HksObject* top = s->top;
			hks_obj_rawgeti(s, s->base, i, top);
			s->top = top + 1;
			++i;
		}
		return n;
	}
	return luaL_error(s, "too many results to unpack");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a38220

// @f4 0x141a38330
namespace f4m_141a38330 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

int FUN_141a03610(void*, void*);
void* FUN_141a0f5e0(void*, int);
__int64 FUN_141a0f9b0(void*, void*);
void* FUN_141a10060(void*, int, const char*, int);

__int64 FUN_141a38330(Object* apArg1)
{
    int value2;
    void* result;
    void* result2;
    int result3;
    result = FUN_141a0f5e0(apArg1, 1);
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        if ((apArg1->m50->m0 & 0xf) != 0)
        {
            if (!((apArg1->m50->m0 & 0xf) == 1 && apArg1->m50->m8 == 0))
            {
                value2 = 1;
                goto L_3b;
            }
        }
    }
    value2 = 0;
    L_3b: ;
    result2 = FUN_141a10060(apArg1, 0 + 2, "assertion failed", 0);
    if (value2 == 0)
    {
        result3 = FUN_141a03610(apArg1, result2);
        if (result3 == 0)
        {
            return FUN_141a0f9b0(apArg1, result2);
        }
    }
    return ((uint8_t*)apArg1->m48 - (uint8_t*)apArg1->m50) >> 4;
}
}   // namespace f4m_141a38330

// @f4 0x141a38580
namespace f4m_141a38580 {
extern uint64_t FUN_141a0f570(uint64_t, uint64_t, uint64_t);
extern void FUN_141a0f5e0(uint64_t, uint64_t);
extern void FUN_141a10c00(uint64_t, uint64_t);

uint64_t FUN_141a38580(int64_t argument1)
{
  int value1;
  uint32_t *value2;
  uint32_t *value3;

  FUN_141a0f5e0((uint64_t)(argument1), (uint64_t)(1));
  value3 = (uint32_t *)(*(int64_t *)(argument1 + 0x50) + 0x10);
  for (value2 = *(uint32_t **)(argument1 + 0x48); value2 < value3; value2 = value2 + 4) {
    *value2 = 0;
  }
  *(uint32_t **)(argument1 + 0x48) = value3;
  value1 = (int)FUN_141a0f570((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("__tostring"));
  if (value1 == 0) {
    FUN_141a10c00((uint64_t)(argument1), (uint64_t)(1));
  }
  return 1;
}
}   // namespace f4m_141a38580

// @f4 0x141a38600
namespace f4m_141a38600 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    void* m48;
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

int FUN_141a0b2a0(void*, void*, void*);
void FUN_141a0f5e0(void*, int);

int FUN_141a38600(Object* apArg1)
{
    FUN_141a0f5e0(apArg1, 1);
    FUN_141a0f5e0(apArg1, 2);
    int value3;
    void* value4;
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        value3 = 0;
        value4 = apArg1->m50;
    }
    else
    {
        value3 = 1;
        value4 = 0;
    }
    void* value5;
    int value6;
    if ((void*)&apArg1->m50->m10 < (void*)apArg1->m48)
    {
        value5 = &apArg1->m50->m10;
        value6 = 0;
    }
    else
    {
        value6 = 1;
        value5 = 0;
    }
    int value9;
    Object3* value10;
    if (value3 == 0 && value6 == 0)
    {
        void* value7 = apArg1->m48;
        int result3 = FUN_141a0b2a0(apArg1, value4, value5);
        value9 = result3;
        value10 = (Object3*)value7;
    }
    else
    {
        value9 = 0;
        value10 = (Object3*)apArg1->m48;
    }
    (&value10->m0)[0] = 1;
    value10->m8 = (value9 != 0);
    apArg1->m48 = &value10->m10;
    return 1;
}
}   // namespace f4m_141a38600

// @f4 0x141a386b0
namespace f4m_141a386b0 {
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

void hksL_checktable(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

// src: PC_PDB_2019 0x141a386b0
int base_rawget(lua_State* s)
{
    hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    HksObject* newTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.top = newTop;
    hks_obj_rawget(s, s->m_apistack.base, newTop - 1, newTop - 1);
    return 1;
}

}
}
}   // namespace f4m_141a386b0

// @f4 0x141a38720
namespace f4m_141a38720 {
struct Node_141a38720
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
    uint8_t* unk48;
    uint8_t* unk50;
};

void FUN_141a109f0(Node_141a38720* node, int value);
void FUN_141a0f5e0(Node_141a38720* node, int value);
void FUN_141a0b9a0(Node_141a38720* node, uint8_t* a, uint8_t* b, uint8_t* c);

int FUN_141a38720(Node_141a38720* node)
{
    FUN_141a109f0(node, 1);
    FUN_141a0f5e0(node, 2);
    FUN_141a0f5e0(node, 3);

    uint8_t* end = node->unk50 + 0x30;
    uint8_t* cur = node->unk48;
    if (cur < end) {
        do {
            *(uint32_t*)cur = 0;
            cur += 0x10;
        } while (cur < end);
    }

    uint8_t* c = end - 0x10;
    uint8_t* b = end - 0x20;
    node->unk48 = end;
    uint8_t* a = end - 0x30;
    FUN_141a0b9a0(node, a, b, c);
    node->unk48 -= 0x20;
    return 0;
}
}   // namespace f4m_141a38720

// @f4 0x141a387a0
namespace f4m_141a387a0 {
extern const char DAT_142dfb3e8[];

extern "C" void FUN_141a0f5e0(void* s, int n);
extern "C" int FUN_141a0ac20(void* s, const void* obj);
extern "C" float FUN_141a0ace0(void* s, const void* obj);
extern "C" int FUN_141a0f9b0(void* s, const char* message);

namespace hkbInternal {
namespace hks {

struct HksStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    float number;
    uint8_t pad0c[4];
};

struct HksState
{
    uint8_t pad00[0x48];
    HksStackValue* top;
    HksStackValue* base;
};

// src: PC_PDB_2019 0x141a387a0
int base_select(void* s)
{
    HksState* state = (HksState*)s;
    int count = (int)(((uint8_t*)state->top - (uint8_t*)state->base) >> 4);

    FUN_141a0f5e0(s, 1);

    if (state->base < state->top && FUN_141a0ac20(s, state->base) != 0)
    {
        float value;
        if (state->base >= state->top)
            value = 0.0f;
        else
            value = FUN_141a0ace0(s, state->base);

        int index = (int)value;
        if (index < 0)
            index += count;

        if (index <= 0)
            return FUN_141a0f9b0(s, DAT_142dfb3e8);

        int remaining = count - index;
        return remaining > 0 ? remaining : 0;
    }

    HksStackValue* slot = state->top;
    int typeValue = count - 1;
    slot->type = 3;
    slot->number = (float)typeValue;
    state->top = slot + 1;
    return 1;
}

}
}
}   // namespace f4m_141a387a0

// @f4 0x141a38870
namespace f4m_141a38870 {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
struct HksObject;
struct lua_State;
}
namespace hkbInternal { void hks_obj_settable(hkbInternal::lua_State *, hkbInternal::HksObject const *, hkbInternal::HksObject const *, hkbInternal::HksObject const *); }
namespace hkbInternal { void hksi_lua_pushlstring(hkbInternal::lua_State *, char const *, unsigned __int64); }
void FUN_141a38870(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5);

void FUN_141a035c0(uint8_t *, vfunc_t *, int, char *, int, int);

void FUN_141a38870(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5)
{
    uint32_t *v1;
    uint64_t _Var2;

    if (a3 == (char *)0x0) {
        v1 = *(uint32_t **)(a1 + 0x48);
        *v1 = 0;
        *(uint32_t **)(a1 + 0x48) = v1 + 4;
    }
    else {
        _Var2 = strlen(a3);
        hkbInternal::hksi_lua_pushlstring((hkbInternal::lua_State *)(a1), (char const *)(a3), _Var2);
    }
    FUN_141a035c0(a1,a4,0,a5,1,0);
    FUN_141a035c0(a1,a2,1,a3,1,0);
    hkbInternal::hks_obj_settable((hkbInternal::lua_State *)(a1), (hkbInternal::HksObject const *)((uint8_t *)(a1 + 0x70)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x20)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x10)));
    *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + -0x20;
    return;
}
}   // namespace f4m_141a38870

// @f4 0x141a38950
namespace f4m_141a38950 {
// hkbInternal::hks::coroutine_create (lib-coroutine.cpp), ref: Lua 5.1.5 lbaselib.c luaB_cocreate (MIT), the base of Havok Script
namespace hkbInternal {
    struct lua_State;
    struct HksObject { unsigned int t; unsigned int pad; unsigned __int64 v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, const char * extramsg);
    lua_State* lua_newthread(lua_State * s);
}
namespace hkbInternal { namespace hks {

inline bool hkl_isfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) - 9u > 1u) return false;
    return true;
}

inline bool hkl_iscfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) == 10) return true;
    return false;
}

int coroutine_create(lua_State* s)
{
    luaL_argcheck(s,
        hkl_isfunction(s, 1) && !hkl_iscfunction(s, 1),
        1, "Lua function expected");
    lua_State* nl = lua_newthread(s);
    HksObject* t = s->m_apistack.top;
    *t = *s->m_apistack.base;
    HksObject* n = t + 1;
    s->m_apistack.top = n;
    if (s != nl) {
        *nl->m_apistack.top++ = *(n - 1);
        --s->m_apistack.top;
    }
    return 1;
}
}}
}   // namespace f4m_141a38950

// @f4 0x141a38a00
namespace f4m_141a38a00 {
namespace hkbInternal {

struct HksObject {
    long long a;
    long long b;
};

struct lua_State;

namespace hks {

struct CallStack {
    char m_pad[0x30];
    void growApiStack(lua_State* s, int n);
};

int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);

}  // namespace hks

struct lua_State {
    char m_header[0x18];
    hks::CallStack m_callStack;
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
    char m_pad[0xc0 - 0x68];
    int m_status;
};

int lua_resume(lua_State* L, int narg);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a38a00
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg)
{
    if (narg > 0 && co->m_top + (long long)narg > co->m_max)
        co->m_callStack.growApiStack(co, narg);

    if (co->m_status == 2) {
        hksi_lua_pushlstring(s, "cannot resume running coroutine", 31);
        return -1;
    }
    if (co->m_status == 4 || (co->m_status == 1 && (int)(co->m_top - co->m_bottom) == 0)) {
        hksi_lua_pushlstring(s, "cannot resume a dead coroutine", 30);
        return -1;
    }
    if (s != co) {
        HksObject* from = s->m_top - narg;
        HksObject* to = co->m_top;
        for (long long i = narg; i != 0; i--) {
            *to++ = *from++;
        }
        co->m_top += narg;
        s->m_top -= narg;
    }
    int status = lua_resume(co, narg);
    if ((status + 2) & ~2) {
        if (co != s) {
            HksObject* src = co->m_top;
            HksObject* dst = s->m_top;
            *dst = src[-1];
            s->m_top++;
            co->m_top--;
        }
        return -1;
    }
    int nres = (int)(co->m_top - co->m_bottom);
    if (narg > 0 && s->m_top + narg > s->m_max)
        s->m_callStack.growApiStack(s, narg);
    if (co != s) {
        HksObject* from = co->m_top - nres;
        HksObject* to = s->m_top;
        for (long long i = nres; i != 0; i--) {
            *to++ = *from++;
        }
        s->m_top += nres;
        co->m_top -= nres;
    }
    return nres;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a38a00

// @f4 0x141a38be0
namespace f4m_141a38be0 {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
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

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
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

enum { TBOOLEAN = 1, TTHREAD = 8 };

void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);   // src: PC_PDB_2019 0x141a0f440
// src: PC_PDB_2019 0x141a519b0 (body equal to the game out-of-line copy)
inline void hksi_lua_insert(lua_State* s, int idx)
{
    HksObject* top = s->m_apistack.top;
    const int n = idx > 0 ? static_cast<int>(top - s->m_apistack.base) - idx + 1 : -idx;
    const HksObject tmp = top[-1];
    for (int i = 1; i < n; ++i)
        top[-i] = top[-i - 1];
    *(top - n) = tmp;
    s->m_apistack.top = top;
}

namespace hks
{
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);       // src: PC_PDB_2019 0x141a38a00

// src: PC_PDB_2019 0x141a38be0
int coroutine_resume(lua_State* s)
{
    HksObject* base = s->m_apistack.base;
    lua_State* co;
    if (base < s->m_apistack.top && (base->t & 0xf) == TTHREAD)
        co = static_cast<lua_State*>(base->v.ptr);
    else
        co = 0;
    luaL_argcheck(s, co != 0, 1, "a thread expected");
    const int r = coroutine_resume_helper(s, co, static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1);
    if (r < 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TBOOLEAN;
        top->v.b = 0;
        s->m_apistack.top = top + 1;
        hksi_lua_insert(s, -2);
        return 2;
    }
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.b = 1;
    s->m_apistack.top = top + 1;
    hksi_lua_insert(s, -1 - r);
    return r + 1;
}
}
}
}   // namespace f4m_141a38be0

// @f4 0x141a38cd0
namespace f4m_141a38cd0 {
struct Node200
{
    char pad[0x200];
    void* owner;
};

struct StackEntry
{
    int state;
    char pad[4];
    void* owner;
};

struct StackOwner
{
    char pad0[0x10];
    Node200* node;
    char pad1[0x30];
    StackEntry* current;
};

int FUN_141a38cd0(StackOwner* self)
{
    StackEntry* entry = self->current;
    entry->owner = self;
    entry->state = 8;
    Node200* node = self->node;
    int eq = 0;
    eq = (node->owner == self);
    StackEntry* next = entry + 1;
    self->current = next;
    if (eq)
    {
        entry = next - 1;
        entry->state = 0;
        self->current = entry + 1;
    }
    return 1;
}
}   // namespace f4m_141a38cd0

// @f4 0x141a38d20
namespace f4m_141a38d20 {
struct ThreadState_141a38d20
{
    uint8_t unk00[0x48];
    uint64_t unk48;      
    uint64_t unk50;      
    uint8_t unk58[0xc0 - 0x58];
    uint32_t state;      
};

const char* FUN_141a38d20(const void* self, ThreadState_141a38d20* thread)
{
    if (self == thread)
        return "running";

    switch (thread->state)
    {
    case 1:
    {
        int64_t diff = (int64_t)(thread->unk48 - thread->unk50);
        const char* dead = "dead";
        const char* suspended = "suspended";
        return (int)(diff >> 4) != 0 ? suspended : dead;
    }
    case 2:
        return "normal";
    case 3:
        return "suspended";
    case 4:
        return "dead";
    default:
        return 0;
    }
}
}   // namespace f4m_141a38d20

// @f4 0x141a38d90
namespace f4m_141a38d90 {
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

void FUN_141a0f870(lua_State* s, int narg, int t);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

const char* threadGetStatus(lua_State* s, lua_State* thread);

inline lua_State* tothread(lua_State* s, int idx)
{
    HksObject* o = s->m_apistack.base + (idx - 1);
    if (o >= s->m_apistack.top)
        return 0;
    return (o->t & 0xf) == 8 ? (lua_State*)o->value : 0;
}

// src: PC_PDB_2019 0x141a38d90
int coroutine_status(lua_State* s)
{
    FUN_141a0f870(s, 1, 8);
    lua_State* co = tothread(s, 1);
    HksObject* top = s->m_apistack.top;
    const char* status = threadGetStatus(s, co);
    if (!status)
    {
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
        return 1;
    }
    hksi_lua_pushlstring(s, status, strlen(status));
    return 1;
}

}
}
}   // namespace f4m_141a38d90

// @f4 0x141a38e20
namespace f4m_141a38e20 {
namespace hkbInternal {
    struct lua_State;

    struct TValue {
        uint32_t tt;
        union {
            void* ptr;
            lua_State* thread;
            struct Closure* closure;
        } v;
    };

    struct Closure {
        uint8_t pad[0x30];
        TValue upvalue;
    };

    struct lua_State {
        uint8_t pad[0x48];
        TValue* top;
        TValue* base;
    };
}

int FUN_141a38a00(hkbInternal::lua_State* s, hkbInternal::lua_State* co, ptrdiff_t narg);
void FUN_141a03320(hkbInternal::lua_State* s);

namespace hkbInternal {
    namespace hks {
        // src: PC_PDB_2019 0x141a38e20
        int wrap_resume(lua_State* s) {
            TValue* base = s->base;
            TValue& upval = base[-1].v.closure->upvalue;
            lua_State* co = ((upval.tt & 0xf) == 8) ? upval.v.thread : nullptr;
            int res = FUN_141a38a00(s, co, s->top - base);
            if (res < 0) {
                FUN_141a03320(s);
            }
            return res;
        }
    }
}
}   // namespace f4m_141a38e20

// @f4 0x141a38e80
namespace f4m_141a38e80 {
struct InterpreterContext_141a38e80
{
    uint64_t unk00;
};

extern const char DAT_142dfb4e8[];

extern "C" void FUN_141a38950(InterpreterContext_141a38e80* context);
extern "C" void FUN_141a38e20();
extern "C" void FUN_141a035c0(InterpreterContext_141a38e80* context, void (*callback)(), uint32_t count, const char* name, uint32_t unk20, uint32_t unk28);

int FUN_141a38e80(InterpreterContext_141a38e80* context)
{
    FUN_141a38950(context);
    FUN_141a035c0(context, FUN_141a38e20, 1, DAT_142dfb4e8, 1, 0);
    return 1;
}
}   // namespace f4m_141a38e80

// @f4 0x141a38ed0
namespace f4m_141a38ed0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StackValue
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stackTop;
    StackValue* stackBottom;
};

int FUN_141a03450(lua_State* state, int64_t count);

int FUN_141a38ed0(lua_State* state)
{
    return FUN_141a03450(state, state->stackTop - state->stackBottom);
}
}   // namespace f4m_141a38ed0

// @f4 0x141a38ef0
namespace f4m_141a38ef0 {
struct State_141a38ef0;

struct Slot_141a38ef0
{
    uint32_t tag;                                  
    uint32_t unk04;                                
    State_141a38ef0* coroutine;                    
};

struct State_141a38ef0
{
    uint8_t unk00[0x48];                           
    Slot_141a38ef0* end;                           
    Slot_141a38ef0* position;                      
};

const char* FUN_141a0f680(State_141a38ef0* state, int index, uint64_t* length);
void FUN_141a034d0(State_141a38ef0* state, const char* name);

int FUN_141a38ef0(State_141a38ef0* state)
{
    State_141a38ef0* coroutine = state;

    if (state->position < state->end && (state->position->tag & 0xf) == 8) {
        Slot_141a38ef0* position = state->position;
        Slot_141a38ef0* end = state->end;

        if (!(position >= end) && (position->tag & 0xf) == 8)
            coroutine = position->coroutine;
        else
            coroutine = 0;

        int offset = -(int)(end - position);
        for (; offset < 0; ++offset)
            end[offset] = end[offset + 1];

        state->end = end - 1;
    }

    const char* name = FUN_141a0f680(state, -1, 0);
    FUN_141a034d0(coroutine, name);
    return 0;
}
}   // namespace f4m_141a38ef0

// @f4 0x141a38fa0
namespace f4m_141a38fa0 {
namespace hkbInternal {
struct lua_State;
struct TValue {
    union {
        int tt;
        unsigned char type;
    };
    lua_State* thread;
};
struct lua_State {
    char header[0x48];
    TValue* top;
    TValue* base;
};
const char* hks_getname(lua_State* s);
void luaL_argcheck(lua_State* s, int cond, int arg, const char* msg);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned long long len);

namespace hks {
// src: PC_PDB_2019 0x141a38fa0
int coroutine_getname(lua_State* s)
{
    lua_State* co = s;
    if ((int)(s->top - s->base) > 0) {
        TValue* o = s->base;
        luaL_argcheck(s, o >= s->top ? 0 : (o->type & 0xf) == 8, 1, "coroutine expected");
        o = s->base;
        TValue* top = s->top;
        co = (o < top && (o->tt & 0xf) == 8) ? o->thread : 0;
        long long idx = -(int)(top - o);
        for (long long i = idx; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    const char* name = hks_getname(co);
    if (!name) {
        TValue* t = s->top;
        t->tt = 0;
        s->top = t + 1;
        return 1;
    }
    hksi_lua_pushlstring(s, name, strlen(name));
    return 1;
}
}
}
}   // namespace f4m_141a38fa0
