// src/f4staging/f4blk_141a50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a530b0
namespace f4m_141a530b0 {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

    // src: PC_PDB_2019 0x141a530b0
    // Pushes t[n] for the table at the given stack or pseudo index, without metamethods.
    void hksi_lua_rawgeti(lua_State* s, int index, int n)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject* top = s->m_apistack.top;
        hks_obj_rawgeti(s, t, n, top);
        s->m_apistack.top = top + 1;
    }
}
}   // namespace f4m_141a530b0

// @f4 0x141a53170
namespace f4m_141a53170 {
// src: PC_PDB_2019 0x141a53170

namespace hkbInternal {

struct HksObject_141a53170 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53170 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53170 m_upvalues[1];
};

struct HksGlobal_141a53170 {
    uint8_t pad00[0x1c8];
    HksObject_141a53170 m_registry;
};

struct ApiStack_141a53170 {
    HksObject_141a53170* top;
    HksObject_141a53170* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53170 {
    uint8_t pad00[0x10];
    HksGlobal_141a53170* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53170 m_apistack;
    void* pending;
    HksObject_141a53170 globals;
    HksObject_141a53170 m_cEnv;
};

extern "C" size_t FUN_141a0bea0(void* s, void* o);

size_t hksi_lua_rawlength(lua_State_141a53170* s, int index) {
    HksObject_141a53170* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
        } else {
            o = s->m_apistack.top + index;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53170* cl = reinterpret_cast<CClosure_141a53170*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53170* cl = reinterpret_cast<CClosure_141a53170*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0bea0(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a53170

// @f4 0x141a53220
namespace f4m_141a53220 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53220
void hksi_lua_rawset(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace f4m_141a53220

// @f4 0x141a532d0
namespace f4m_141a532d0 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset_array(lua_State* s, const HksObject* table, int arrayIndex, const HksObject* value);

// src: PC_PDB_2019 0x141a532d0
void hksi_lua_rawset_array(lua_State* s, int index, int arrayIndex)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset_array(s, t, arrayIndex, s->top - 1);
    s->top -= 1;
}

}
}   // namespace f4m_141a532d0

// @f4 0x141a53380
namespace f4m_141a53380 {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawset_array(lua_State* s, const HksObject* t, int n, const HksObject* v);

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_rawset_array_lud)
    // Stores a light userdata as t[n] in the array part of the table at the given stack or pseudo index, without
    // metamethods.
    void hksi_lua_rawset_array_lud(lua_State* s, int index, int n, void* p)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject value;
        value.t = 2;
        value.v.ptr = p;
        hks_obj_rawset_array(s, t, n, &value);
    }
}
}   // namespace f4m_141a53380

// @f4 0x141a53430
namespace f4m_141a53430 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawseti(lua_State* s, const HksObject* table, int n, const HksObject* value);

// src: PC_PDB_2019 0x141a53430
void hksi_lua_rawseti(lua_State* s, int index, int n)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawseti(s, t, n, s->top - 1);
    s->top -= 1;
}

}
}   // namespace f4m_141a53430

// @f4 0x141a534e0
namespace f4m_141a534e0 {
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
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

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

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a534e0
void hksi_lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace f4m_141a534e0

// @f4 0x141a53550
namespace f4m_141a53550 {
// src: PC_PDB_2019 0x141a53550

struct lua_State;
struct GCObject;
struct Table;

struct TValue {
    int tt;
    int pad;
    union {
        GCObject* gc;
        void* p;
        double n;
        int b;
    } value;
};

struct CClosure {
    uint64_t unk00[3];
    Table* env;          // +0x18
    uint64_t unk20[2];
    TValue upvalue[1];   // +0x30
};

struct CallInfo {
    uint64_t unk00[3];   // 24 bytes (0x18)
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
    uint64_t unk1d8[5];
    Table* gt_unused;    // +0x200 (actually mainthread or something at +0x200)
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    CallInfo* base_ci;   // +0x18
    uint64_t unk20;
    CallInfo* ci;        // +0x28
    uint64_t unk30[3];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

void FUN_141a52750(lua_State* L, const char* msg, int len);
void FUN_141a038d0(lua_State* L);
void FUN_141a0bb60(lua_State* L, void* p, TValue* top);

void FUN_141a53550(lua_State* L, int idx) {
    TValue* o;
    if (idx == -10001) {
        if ((int)(L->ci - L->base_ci) < 0) {
            FUN_141a52750(L, "no calling environment", 0x16);
            FUN_141a038d0(L);
        }
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        Table* env = func->env;
        o = &L->env;
        o->tt = 5;
        L->env.value.gc = reinterpret_cast<GCObject*>(env);
    } else if (idx > -10000) {
        if (idx > 0) {
            o = L->base + idx - 1;
        } else {
            o = L->top + idx;
        }
    } else if (idx == -10000) {
        o = &L->l_G->l_registry;
    } else if (idx == -10002) {
        o = &L->l_gt;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        o = &func->upvalue[(-10002 - idx) - 1];
    }

    TValue* top = L->top - 1;
    *o = *top;
    if (idx <= -10000) {
        if (idx == -10000) {
            FUN_141a0bb60(L, reinterpret_cast<void*>(L->l_G->gt_unused), top);
        } else if (idx == -10002) {
            FUN_141a0bb60(L, L, top);
        } else if (idx == -10001) {
            CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
            func->env = reinterpret_cast<Table*>(top->value.gc);
            FUN_141a0bb60(L, func, top);
        } else {
            FUN_141a0bb60(L, L->base[-1].value.gc, top);
        }
    }
    L->top = top;
}
}   // namespace f4m_141a53550

// @f4 0x141a536b0
namespace f4m_141a536b0 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HashTable;
class UpValue;
}

enum HksObjectType
{
    HKS_TTABLE = 5  // src: reasoned from the environment table tag
};

union HksValue
{
    hks::cclosure* cClosure;
    hks::HashTable* table;
};

struct HksObject
{
    HksObjectType type;
    HksValue value;
};

namespace hks
{
class ChunkHeader
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
};

struct cclosure : ChunkHeader
{
    int (*function)(lua_State*);
    HashTable* environment;
    const char* name;
    unsigned int upvalueCount;
    HksObject upvalues[1];
};

struct HksGlobal
{
    // src: registry position inferred from pseudo-index access
    uint64_t m_unknown000;
    uint64_t m_unknown008;
    uint64_t m_unknown010;
    uint64_t m_unknown018;
    uint64_t m_unknown020;
    uint64_t m_unknown028;
    uint64_t m_unknown030;
    uint64_t m_unknown038;
    uint64_t m_unknown040;
    uint64_t m_unknown048;
    uint64_t m_unknown050;
    uint64_t m_unknown058;
    uint64_t m_unknown060;
    uint64_t m_unknown068;
    uint64_t m_unknown070;
    uint64_t m_unknown078;
    uint64_t m_unknown080;
    uint64_t m_unknown088;
    uint64_t m_unknown090;
    uint64_t m_unknown098;
    uint64_t m_unknown0a0;
    uint64_t m_unknown0a8;
    uint64_t m_unknown0b0;
    uint64_t m_unknown0b8;
    uint64_t m_unknown0c0;
    uint64_t m_unknown0c8;
    uint64_t m_unknown0d0;
    uint64_t m_unknown0d8;
    uint64_t m_unknown0e0;
    uint64_t m_unknown0e8;
    uint64_t m_unknown0f0;
    uint64_t m_unknown0f8;
    uint64_t m_unknown100;
    uint64_t m_unknown108;
    uint64_t m_unknown110;
    uint64_t m_unknown118;
    uint64_t m_unknown120;
    uint64_t m_unknown128;
    uint64_t m_unknown130;
    uint64_t m_unknown138;
    uint64_t m_unknown140;
    uint64_t m_unknown148;
    uint64_t m_unknown150;
    uint64_t m_unknown158;
    uint64_t m_unknown160;
    uint64_t m_unknown168;
    uint64_t m_unknown170;
    uint64_t m_unknown178;
    uint64_t m_unknown180;
    uint64_t m_unknown188;
    uint64_t m_unknown190;
    uint64_t m_unknown198;
    uint64_t m_unknown1a0;
    uint64_t m_unknown1a8;
    uint64_t m_unknown1b0;
    uint64_t m_unknown1b8;
    uint64_t m_unknown1c0;
    HksObject registry;
};

class CallStack
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    uint64_t m_unknown18;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* stack;
};
}

struct lua_State : hks::ChunkHeader  // src: PC_PDB_2019 0x141a536b0
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

enum LuaPseudoIndex
{
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX = -10001,
    LUA_GLOBALSINDEX = -10002,
    LUA_FIRSTUPVALUEINDEX = LUA_GLOBALSINDEX - 1
};

int hks_obj_setfenv(lua_State* s, const HksObject* object, const HksObject* environment);
int hksi_lua_setfenv(lua_State* s, int index);
}

// src: PC_PDB_2019 0x141a536b0
int hkbInternal::hksi_lua_setfenv(lua_State* s, int index)
{
    const HksObject* object;
    int result;
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            object = s->m_apistack.base + (static_cast<ptrdiff_t>(index) - 1);
            if (object >= s->m_apistack.top)
                goto invalidIndex;
            goto setEnvironment;
        }
        if (index < 0) {
            object = s->m_apistack.top + index;
            if (object >= s->m_apistack.base)
                goto setEnvironment;
        }

    invalidIndex:
        result = 0;
        goto popEnvironment;
    }

    if (index == LUA_REGISTRYINDEX) {
        object = &s->m_global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        object = &s->globals;
    } else if (index == LUA_ENVIRONINDEX) {
        HksObject* base = s->m_apistack.base;
        hks::HashTable* table = base[-1].value.cClosure->environment;
        s->m_cEnv.type = HKS_TTABLE;
        s->m_cEnv.value.table = table;
        object = &s->m_cEnv;
    } else {
        int upvalue = LUA_FIRSTUPVALUEINDEX - index;
        object = &s->m_apistack.base[-1].value.cClosure->upvalues[upvalue];
    }

setEnvironment:
    result = hks_obj_setfenv(s, object, s->m_apistack.top - 1);
popEnvironment:
    --s->m_apistack.top;
    return result;
}
}   // namespace f4m_141a536b0

// @f4 0x141a53780
namespace f4m_141a53780 {
// src: PC_PDB_2019 0x141a53780
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    void* v;
};

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int size);
    char data[0x30];
};
}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;    // +0x18
    HksObject* m_top;              // +0x48
    HksObject* m_base;             // +0x50
    HksObject* m_alloc_top;        // +0x58
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);
void hksi_lua_settable(lua_State* s, int index);

enum { LUA_REGISTRYINDEX = -10000 };

void hksi_lua_setfield(lua_State* s, int index, const char* k)
{
    if (s->m_top + 2 > s->m_alloc_top)
        s->m_callStack.growApiStack(s, 2);
    if (k == 0)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }
    else
        hksi_lua_pushlstring(s, k, strlen(k));
    HksObject* top = s->m_top;
    HksObject* p = top - 1;
    HksObject tmp = *p;
    *p = p[-1];
    p[-1] = tmp;
    s->m_top = top;
    hksi_lua_settable(s, index - (index > LUA_REGISTRYINDEX && index < 0));
}

}
}   // namespace f4m_141a53780

// @f4 0x141a53850
namespace f4m_141a53850 {
struct Frame_141a53850
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint8_t* unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint8_t* stackTop;       
    uint8_t* stackEnd;       
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t item70;         
    uint64_t item78;         
    uint32_t type80;         
    uint32_t unk84;          
    uint64_t value88;        
};

void FUN_141a0b500(Frame_141a53850* frame, const void* source, void* destination);

int FUN_141a53850(Frame_141a53850* frame, int index)
{
    const uint8_t* item;

    if (index > -10000)
    {
        if (index > 0)
        {
            uint8_t* address = frame->stackEnd + (int64_t)index * 16 - 16;
            if (address < frame->stackTop)
                item = address;
            else
                return 1;
        }
        else if (index < 0)
        {
            uint8_t* address = frame->stackTop + (int64_t)index * 16;
            if (address >= frame->stackEnd)
                item = address;
            else
                return 1;
        }
        else
        {
            return 1;
        }
    }
    else if (index == -10000)
    {
        item = frame->unk10 + 0x1c8;
    }
    else if (index == -10002)
    {
        item = (const uint8_t*)&frame->item70;
    }
    else if (index == -10001)
    {
        uint8_t* end = frame->stackEnd;
        uint64_t value = *(uint64_t*)((uint8_t*)(*(void**)(end - 8)) + 0x18);
        item = (const uint8_t*)&frame->type80;
        frame->type80 = 5;
        frame->value88 = value;
    }
    else
    {
        int offset = -10003 - index;
        int64_t wideOffset = (int64_t)offset;
        uint8_t* end = frame->stackEnd;
        item = *(uint8_t**)(end - 8) + (wideOffset + 3) * 16;
    }

    FUN_141a0b500(frame, item, frame->stackTop - 16);
    frame->stackTop += -16;
    return 1;
}
}   // namespace f4m_141a53850

// @f4 0x141a53930
namespace f4m_141a53930 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53930
void hksi_lua_settable(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_settable(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace f4m_141a53930

// @f4 0x141a539e0
namespace f4m_141a539e0 {
struct HksObject
{
    unsigned int type;     // 0x00: 0 is nil
    unsigned int unk04;
    uint64_t value;        // 0x08
};

namespace hkbInternal
{

struct lua_State
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    HksObject* top;      // 0x48: first free slot of the stack
    HksObject* base;     // 0x50: first slot of the running function
};

// src: reasoned name (the same code as hkbInternal::lua_settop, named like its neighbours hksi_lua_settable and hksi_lua_setfield)
// Sets the top of the stack like lua_settop of Lua 5.1: new slots become nil, a negative index counts from the top.
void hksi_lua_settop(lua_State* state, int index)
{
    if (index >= 0)
    {
        HksObject* newTop = state->base + index;
        for (HksObject* slot = state->top; slot < newTop; ++slot)
            slot->type = 0;
        state->top = newTop;
    }
    else
        state->top += index + 1;
}

}
}   // namespace f4m_141a539e0

// @f4 0x141a53a50
namespace f4m_141a53a50 {
struct Object_141a53a50
{
    uint32_t flags;       
    uint32_t unk04;       
    uint32_t unk08;       
    uint32_t unk0c;       
};

struct Large_141a53a50
{
    uint8_t unk00[0x1c8];  
    Object_141a53a50 entry; 
};

struct Owner_141a53a50
{
    uint8_t unk00[0x18];   
    uint64_t unk18;        
};

struct Prefix_141a53a50
{
    Object_141a53a50* owner; 
};

struct Context_141a53a50
{
    uint8_t unk00[0x10];         
    Large_141a53a50* large;      
    uint8_t unk18[0x30];         
    Object_141a53a50* end;        
    Object_141a53a50* firstEntry; 
    uint8_t unk58[0x18];         
    Object_141a53a50 inlineEntry; 
    uint32_t field80;            
    uint32_t unk84;              
    uint64_t field88;            
};

static inline Object_141a53a50* getOwner_141a53a50(Object_141a53a50* firstEntry)
{
    return ((Prefix_141a53a50*)firstEntry)[-1].owner;
}

int FUN_141a53a50(Context_141a53a50* self, int index)
{
    Object_141a53a50* entry;

    if (index > -10000)
    {
        if (index > 0)
        {
            entry = self->firstEntry - 1;
            entry += index;
            if (entry >= self->end)
                return false;
        }
        else if (index < 0)
        {
            entry = self->end + index;
            if (entry < self->firstEntry)
                return false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if (index == -10000)
        {
            entry = &self->large->entry;
        }
        else if (index == -10002)
        {
            entry = &self->inlineEntry;
        }
        else if (index == -10001)
        {
            uint64_t value = ((Owner_141a53a50*)getOwner_141a53a50(self->firstEntry))->unk18;
            entry = (Object_141a53a50*)&self->field80;
            entry->flags = 5;
            self->field88 = value;
        }
        else
        {
            int64_t slot = -10003 - index;
            entry = &getOwner_141a53a50(self->firstEntry)[slot + 3];
        }
    }

    uint32_t kind = entry->flags & 0xf;
    if (kind == 0)
        return false;
    if (kind == 1)
    {
        if (entry->unk08 == 0)
            return false;
    }
    return true;
}
}   // namespace f4m_141a53a50

// @f4 0x141a53b20
namespace f4m_141a53b20 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_tointeger@hkbInternal@@YAHPEAUlua_State@1@H@Z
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
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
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
		int m_mask;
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
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_tointeger(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal {
	float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
}
// ref: Lua 5.1.5 lapi.c index2adr / lua_tointeger (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_tointeger(lua_State* s, int index)
{
    const HksObject* o;
    if (index > -10000)
    {
        if (0 < index)
        {
            const HksObject* p = s->m_apistack.base + ((__int64)index - 1);
            return p < s->m_apistack.top ? (int)hks_obj_tonumber(s, p) : 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
        {
            return 0;
        }
    }
    else if (index == -10000)
    {
        o = (const HksObject*)((char*)s->m_global + 0x1c8);
    }
    else if (index == -10002)
    {
        o = &s->globals;
    }
    else if (index == -10001)
    {
        void* env = *(void**)((char*)s->m_apistack.base[-1].v.ptr + 0x18);
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
        o = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        o = (const HksObject*)s->m_apistack.base[-1].v.ptr + ((__int64)n + 3);
    }
    return (int)hks_obj_tonumber(s, o);
}
}
}   // namespace f4m_141a53b20

// @f4 0x141a53c20
namespace f4m_141a53c20 {
// src: PC_PDB_2019 0x141a53c20

namespace hkbInternal {

struct HksObject_141a53c20 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53c20 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53c20 m_upvalues[1];
};

struct HksGlobal_141a53c20 {
    uint8_t pad00[0x1c8];
    HksObject_141a53c20 m_registry;
};

struct ApiStack_141a53c20 {
    HksObject_141a53c20* top;
    HksObject_141a53c20* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53c20 {
    uint8_t pad00[0x10];
    HksGlobal_141a53c20* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53c20 m_apistack;
    void* pending;
    HksObject_141a53c20 globals;
    HksObject_141a53c20 m_cEnv;
};

extern "C" const char* FUN_141a0ad40(void* s, void* o, size_t* len);

const char* hksi_lua_tolstring(lua_State_141a53c20* s, int index, size_t* len) {
    HksObject_141a53c20* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53c20* cl = reinterpret_cast<CClosure_141a53c20*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53c20* cl = reinterpret_cast<CClosure_141a53c20*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0ad40(s, o, len);
}

} // namespace hkbInternal
}   // namespace f4m_141a53c20

// @f4 0x141a53ce0
namespace f4m_141a53ce0 {
// src: PC_PDB_2019 0x141a53ce0

namespace hkbInternal {

struct HksObject_141a53ce0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53ce0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53ce0 m_upvalues[1];
};

struct HksGlobal_141a53ce0 {
    uint8_t pad00[0x1c8];
    HksObject_141a53ce0 m_registry;
};

struct ApiStack_141a53ce0 {
    HksObject_141a53ce0* top;
    HksObject_141a53ce0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53ce0 {
    uint8_t pad00[0x10];
    HksGlobal_141a53ce0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53ce0 m_apistack;
    void* pending;
    HksObject_141a53ce0 globals;
    HksObject_141a53ce0 m_cEnv;
};

extern "C" float FUN_141a0ace0(void* s, void* o);

float hksi_lua_tonumber(lua_State_141a53ce0* s, int index) {
    HksObject_141a53ce0* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0.0f;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53ce0* cl = reinterpret_cast<CClosure_141a53ce0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53ce0* cl = reinterpret_cast<CClosure_141a53ce0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0ace0(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a53ce0

// @f4 0x141a53da0
namespace f4m_141a53da0 {
namespace hkbInternal {

struct HksObject {
    int type;
    void* value;
};

struct Closure {
    char header[0x18];
    HksObject* env;
    char header2[0x10];
    HksObject upvalues[1];
};

struct HksGlobal {
    char header[0x1c8];
    HksObject registry;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
};

struct lua_State {
    char header[0x10];
    HksGlobal* m_global;
    char callStack[0x30];
    ApiStack m_apistack;
    char pad[0x18];
    HksObject globals;
    HksObject m_cEnv;
};

}

const void* FUN_141a51170(hkbInternal::HksObject* obj);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a53da0
const void* hksi_lua_topointer(lua_State* s, int index)
{
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.m_bottom - 1 + index;
            return obj < s->m_apistack.m_top ? FUN_141a51170(obj) : 0;
        }
        if (index >= 0)
            return 0;
        obj = s->m_apistack.m_top + index;
        if (obj < s->m_apistack.m_bottom)
            return 0;
    } else if (index == -10000) {
        return FUN_141a51170(&s->m_global->registry);
    } else if (index == -10002) {
        return FUN_141a51170(&s->globals);
    } else if (index == -10001) {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        HksObject* env = closure->env;
        s->m_cEnv.type = 5;
        s->m_cEnv.value = env;
        return FUN_141a51170(&s->m_cEnv);
    } else {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        obj = &closure->upvalues[-10003 - index];
    }
    return FUN_141a51170(obj);
}

}
}   // namespace f4m_141a53da0

// @f4 0x141a53e60
namespace f4m_141a53e60 {
// src: PC_PDB_2019 0x141a53e60

namespace hkbInternal {

struct HksObject_141a53e60 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53e60 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53e60 m_upvalues[1];
};

struct HksGlobal_141a53e60 {
    uint8_t pad00[0x1c8];
    HksObject_141a53e60 m_registry;
};

struct ApiStack_141a53e60 {
    HksObject_141a53e60* top;
    HksObject_141a53e60* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53e60 {
    uint8_t pad00[0x10];
    HksGlobal_141a53e60* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53e60 m_apistack;
    void* pending;
    HksObject_141a53e60 globals;
    HksObject_141a53e60 m_cEnv;
};

extern "C" const char* FUN_141a0ad40(void* s, void* o, size_t* len);

const char* hksi_lua_tostring(lua_State_141a53e60* s, int index) {
    HksObject_141a53e60* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53e60* cl = reinterpret_cast<CClosure_141a53e60*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53e60* cl = reinterpret_cast<CClosure_141a53e60*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0ad40(s, o, nullptr);
}

} // namespace hkbInternal
}   // namespace f4m_141a53e60

// @f4 0x141a53f30
namespace f4m_141a53f30 {
// src: PC_PDB_2019 0x141a53f30
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    union
    {
        void* ptr;
        lua_State* thread;
    } v;
};

namespace hks {
struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;          // +0x1c8
};
struct HksClosure
{
    char pad[0x18];
    void* m_env;                   // +0x18
    char pad20[0x10];
    HksObject m_upvals[1];         // +0x30
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;      // +0x10
    char pad18[0x30];
    HksObject* m_top;              // +0x48 (m_apistack.top)
    HksObject* m_base;             // +0x50 (m_apistack.base)
    char pad58[0x18];
    HksObject globals;             // +0x70
    HksObject m_cEnv;              // +0x80
};

enum { LUA_REGISTRYINDEX = -10000, LUA_ENVIRONINDEX = -10001, LUA_GLOBALSINDEX = -10002, TTABLE = 5, TTHREAD = 8 };

lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_base - 1 + index;
            if (o >= s->m_top)
                return 0;
        }
        else
        {
            if (index >= 0)
                return 0;
            o = s->m_top + index;
            if (o < s->m_base)
                return 0;
        }
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* pEnv = ((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_env;
        o = &s->m_cEnv;
        o->t = TTABLE;
        s->m_cEnv.v.ptr = pEnv;
    }
    else
        o = &((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_upvals[LUA_GLOBALSINDEX - 1 - index];
    if ((o->t & 0xf) != TTHREAD)
        return 0;
    return o->v.thread;
}

}
}   // namespace f4m_141a53f30

// @f4 0x141a53ff0
namespace f4m_141a53ff0 {
// hkbInternal::hksi_lua_touserdata(lua_State*, int)
// src: PC_PDB_2019 0x141a53ff0 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Returns the block of a full userdata or the pointer of a light userdata at a stack or pseudo index, else 0.

namespace hkbInternal
{
    // src: Havok Script (object type tags, low 4 bits of HksObject::t)
    enum HksObjectType
    {
        TLIGHTUSERDATA = 2,
        TTABLE = 5,
        TUSERDATA = 7
    };

    // src: Havok Script (pseudo indices, as in Lua 5.1)
    enum
    {
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

namespace hks
{
    // src: Havok Script (ChunkHeader, the GC header every collectable starts with)
    struct ChunkHeader
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
    };

    // src: Havok Script (UserData: header, then the user block at +0x20)
    struct UserData : ChunkHeader
    {
        void* m_env;               // 10
        size_t m_size;             // 18
        char m_data[8];            // 20
    };

    // src: Havok Script (cclosure, reduced)
    struct cclosure : ChunkHeader
    {
        void* m_function;          // 10
        void* m_env;               // 18
        void* m_name;              // 20
        int m_numUpvalues;         // 28
        HksObject m_upvalues[1];   // 30
    };

    // src: Havok Script (HksGlobal, reduced: the registry slot)
    struct HksGlobal
    {
        char m_memory[0x1c8];
        HksObject m_registry;      // 1c8
    };

    // src: Havok Script (CallStack)
    struct CallStack
    {
        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
        void* pending;             // 68
        HksObject globals;         // 70
        HksObject m_cEnv;          // 80
    };

    void* hksi_lua_touserdata(lua_State* s, int index)
    {
        const HksObject* o;
        if (index > LUA_REGISTRYINDEX)
        {
            if (index > 0)
            {
                o = s->m_apistack.base + index - 1;
                if (o >= s->m_apistack.top)
                    return 0;
            }
            else if (index < 0)
            {
                o = s->m_apistack.top + index;
                if (o < s->m_apistack.base)
                    return 0;
            }
            else
            {
                return 0;
            }
        }
        else if (index == LUA_REGISTRYINDEX)
        {
            o = &s->m_global->m_registry;
        }
        else if (index == LUA_GLOBALSINDEX)
        {
            o = &s->globals;
        }
        else if (index == LUA_ENVIRONINDEX)
        {
            void* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v)->m_env;
            s->m_cEnv.t = TTABLE;
            s->m_cEnv.v = pEnv;
            o = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v;
            o = &pFunc->m_upvalues[LUA_GLOBALSINDEX - 1 - index];
        }

        unsigned int type = o->t & 0xf;
        if (type == TUSERDATA)
            return ((hks::UserData*)o->v)->m_data;
        if (type == TLIGHTUSERDATA)
            return o->v;
        return 0;
    }
}
}   // namespace f4m_141a53ff0
