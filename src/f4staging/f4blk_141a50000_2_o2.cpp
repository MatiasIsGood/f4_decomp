// src/f4staging/f4blk_141a50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a52020
namespace f4m_141a52020 {
namespace hkbInternal
{

struct HksObject
{
    uint32_t t;
    uint32_t pad04;
    void* v;
};

struct CClosure
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* m_env;
    uint64_t unk20;
    uint64_t unk28;
    HksObject m_upvalues[1];
};

namespace hks
{

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct HksGlobal
{
    uint64_t unk00[57];
    HksObject m_registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    uint64_t m_callStack[6];
    hks::ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isstring(lua_State* s, int index);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a52020
int hkbInternal::hksi_lua_isstring(hkbInternal::lua_State* s, int index)
{
    const HksObject* obj;
    if (index > -10000)
    {
        if (index > 0)
        {
            HksObject* candidate = s->m_apistack.base + index - 1;
            if (candidate < s->m_apistack.top)
            {
                obj = candidate;
                goto check_type;
            }
        }
        else if (index < 0)
        {
            HksObject* candidate = s->m_apistack.top + index;
            if (candidate >= s->m_apistack.base)
            {
                obj = candidate;
                goto check_type;
            }
        }
        return 0;
    }
    else if (index == -10000)
    {
        obj = &s->m_global->m_registry;
    }
    else if (index == -10002)
    {
        obj = &s->globals;
    }
    else if (index == -10001)
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        void* env = c->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        obj = &s->m_cEnv;
    }
    else
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        obj = &c->m_upvalues[-10003 - index];
    }

check_type:
    if (((obj->t & 0xF) - 3u) <= 1u)
        return 1;
    return 0;
}
}   // namespace f4m_141a52020

// @f4 0x141a52120
namespace f4m_141a52120 {
// src: PC_PDB_2019 0x141a52120

namespace hkbInternal {

struct HksObject_141a52120 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a52120 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a52120 m_upvalues[1];
};

struct HksGlobal_141a52120 {
    uint8_t pad00[0x1c8];
    HksObject_141a52120 m_registry;
};

struct ApiStack_141a52120 {
    HksObject_141a52120* top;
    HksObject_141a52120* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a52120 {
    uint8_t pad00[0x10];
    HksGlobal_141a52120* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a52120 m_apistack;
    void* pending;
    HksObject_141a52120 globals;
    HksObject_141a52120 m_cEnv;
};



int hksi_lua_istable(lua_State_141a52120* s, int index) {
    HksObject_141a52120* o;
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
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a52120* cl = reinterpret_cast<CClosure_141a52120*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a52120* cl = reinterpret_cast<CClosure_141a52120*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    int t = o->t & 0xF; return t == 5 || t == 0xC;
}

} // namespace hkbInternal
}   // namespace f4m_141a52120

// @f4 0x141a521e0
namespace f4m_141a521e0 {
namespace hkbInternal {

struct HksObject_141a521e0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a521e0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a521e0 m_upvalues[1];
};

struct HksGlobal_141a521e0 {
    uint8_t pad00[0x1c8];
    HksObject_141a521e0 m_registry;
};

struct ApiStack_141a521e0 {
    HksObject_141a521e0* top;
    HksObject_141a521e0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a521e0 {
    uint8_t pad00[0x10];
    HksGlobal_141a521e0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a521e0 m_apistack;
    void* pending;
    HksObject_141a521e0 globals;
    HksObject_141a521e0 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 8.
// src: PC_PDB_2019 0x141a521e0
int hksi_lua_isthread(lua_State_141a521e0* s, int index) {
    HksObject_141a521e0* o;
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
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a521e0* cl = reinterpret_cast<CClosure_141a521e0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a521e0* cl = reinterpret_cast<CClosure_141a521e0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 8;
}

} // namespace hkbInternal
}   // namespace f4m_141a521e0

// @f4 0x141a522d0
namespace f4m_141a522d0 {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int FUN_141a522d0(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < (uint8_t*)s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = obj->t & 0xf;
    if (t == 7 || t == 2) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a522d0

// @f4 0x141a52390
namespace f4m_141a52390 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_lessthan(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr_141a52390(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a52390
int hksi_lua_cmp_141a52390(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr_141a52390(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr_141a52390(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_lessthan(L, o1, o2);
}
}   // namespace f4m_141a52390

// @f4 0x141a52530
namespace f4m_141a52530 {
// src: PC_PDB_2019 0x141a52530

namespace hkbInternal
{
    struct HksTable;
    struct HksClosure;
    struct HksGlobal;
    struct HksObject;

    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TBOOLEAN = 1,
        HKS_TLIGHTUSERDATA = 2,
        HKS_TNUMBER = 3,
        HKS_TSTRING = 4,
        HKS_TTABLE = 5,
        HKS_TFUNCTION = 6,
        HKS_TUSERDATA = 7,
        HKS_TTHREAD = 8,
        HKS_TPROTO = 9,
        HKS_TUPVAL = 10,
        HKS_TINTEGER = 11
    };

    enum
    {
        HKS_REGISTRYINDEX = -10000,
        HKS_ENVIRONINDEX = -10001,
        HKS_GLOBALSINDEX = -10002,
        HKS_UPVALUEINDEX = -10003
    };

    struct HksObject
    {
        HksObjectType type;
        unsigned int  flags;
        union
        {
            HksTable*   h_table;
            HksClosure* h_closure;
            void*       pointer;
        } value;
    };

    struct HksGlobal
    {
        unsigned char m_reserved_000[0x1C8];
        HksObject     registry;
    };

    struct HksClosure
    {
        unsigned char m_reserved_00[0x18];
        HksTable*     m_env;
        unsigned char m_reserved_20[0x10];
        HksObject     m_upvalues[1];
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* stack;
    };

    struct lua_State
    {
        unsigned char m_reserved_00[0x10];
        HksGlobal*    m_global;
        unsigned char m_reserved_18[0x30];
        ApiStack      m_apistack;
        unsigned char m_reserved_58[0x18];
        HksObject     globals;
        HksObject     m_cEnv;
    };

    void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);

    int hksi_lua_next(lua_State* s, int index)
    {
        HksObject* obj;

        if (index > HKS_REGISTRYINDEX)
        {
            if (index > 0)
                obj = s->m_apistack.stack + index - 1;
            else
                obj = &s->m_apistack.top[index];
        }
        else if (index == HKS_REGISTRYINDEX)
        {
            obj = &s->m_global->registry;
        }
        else if (index == HKS_GLOBALSINDEX)
        {
            obj = &s->globals;
        }
        else if (index == HKS_ENVIRONINDEX)
        {
            HksTable* env = s->m_apistack.stack[-1].value.h_closure->m_env;
            s->m_cEnv.type = HKS_TTABLE;
            s->m_cEnv.value.h_table = env;
            obj = &s->m_cEnv;
        }
        else
        {
            int n = HKS_UPVALUEINDEX - index;
            HksClosure* closure = s->m_apistack.stack[-1].value.h_closure;
            obj = &closure->m_upvalues[n];
        }

        HksObject* top = s->m_apistack.top;
        hks_obj_next(s, obj, top - 1, top);
        s->m_apistack.top = top + 1;
        if ((top[-1].type & 0x0F) == 0)
        {
            s->m_apistack.top -= 2;
            return 0;
        }
        return 1;
    }
}
}   // namespace f4m_141a52530

// @f4 0x141a52620
namespace f4m_141a52620 {
// src: PC_PDB_2019 0x141a52620

namespace hkbInternal {

struct HksObject_141a52620 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a52620 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a52620 m_upvalues[1];
};

struct HksGlobal_141a52620 {
    uint8_t pad00[0x1c8];
    HksObject_141a52620 m_registry;
};

struct ApiStack_141a52620 {
    HksObject_141a52620* top;
    HksObject_141a52620* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a52620 {
    uint8_t pad00[0x10];
    HksGlobal_141a52620* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a52620 m_apistack;
    void* pending;
    HksObject_141a52620 globals;
    HksObject_141a52620 m_cEnv;
};

extern "C" size_t FUN_141a0ba90(void* s, void* o);

size_t hksi_lua_objlen(lua_State_141a52620* s, int index) {
    HksObject_141a52620* o;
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
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a52620* cl = reinterpret_cast<CClosure_141a52620*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a52620* cl = reinterpret_cast<CClosure_141a52620*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0ba90(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a52620

// @f4 0x141a526e0
namespace f4m_141a526e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State
    {
        uint8_t unknown000[0x48];
        int64_t unknown048;
    };
}

void FUN_141a526e0(hkbInternal::lua_State* object, int count)
{
    object->unknown048 += (-(int64_t)count) * 16;
}
}   // namespace f4m_141a526e0

// @f4 0x141a526f0
namespace f4m_141a526f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* FUN_141a526f0(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a526f0

// @f4 0x141a52710
namespace f4m_141a52710 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* stackTop;
    };
}

void FUN_141a52710(hkbInternal::lua_State* s, int n)
{
    hkbInternal::StackValue* value = s->stackTop;
    value->type = 3;
    value->value = static_cast<float>(n);
    s->stackTop = value + 1;
}
}   // namespace f4m_141a52710

// @f4 0x141a52730
namespace f4m_141a52730 {
void FUN_141a52730(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a52730

// @f4 0x141a52750
namespace f4m_141a52750 {
namespace hkbInternal {

struct HksObj_141a52750 {
    uint32_t t;
    void* v;
};

struct lua_State_141a52750 {
    uint8_t pad00[0x48];
    HksObj_141a52750* top;
};

extern "C" {
HksObj_141a52750 __fastcall FUN_141a0ac90(lua_State_141a52750* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State_141a52750* s, const char* str, size_t len) {
    HksObj_141a52750 obj = FUN_141a0ac90(s, str, len, stringHash_inline(str, len));
    HksObj_141a52750* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a52750

// @f4 0x141a529d0
namespace f4m_141a529d0 {
namespace hkbInternal {

struct HksObj_141a529d0 {
    uint32_t t;
    void* v;
};

struct lua_State_141a529d0 {
    uint8_t pad00[0x48];
    HksObj_141a529d0* top;
};

extern "C" {
HksObj_141a529d0 __fastcall FUN_141a0ac90(lua_State_141a529d0* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a529d0
void lua_pushlstring_forceinlined(lua_State_141a529d0* s, const char* str, size_t len) {
    HksObj_141a529d0 obj = FUN_141a0ac90(s, str, len, stringHash_inline(str, len));
    HksObj_141a529d0* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a529d0

// @f4 0x141a52cf0
namespace f4m_141a52cf0 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        void* ptr;
        uint64_t raw;
    } v;
};

struct CClosure {
    uint8_t pad0[0x18];
    void* m_env;
    uint8_t pad1[0x10];
    HksObject m_upvalues[1];
};

namespace hks {

struct HksGlobal {
    uint8_t pad0[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* bottom;
    HksObject* end;
};

} // namespace hks

struct lua_State {
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad1[0x30];
    hks::ApiStack m_apistack;
    uint8_t pad2[0x08];
    HksObject globals;
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a52cf0
void hksi_lua_pushvalue(lua_State* s, int index) {
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.base + index - 1;
        } else {
            obj = s->m_apistack.top + index;
        }
    } else {
        if (index == -10000) {
            obj = &s->m_global->m_registry;
        } else if (index == -10002) {
            obj = &s->globals;
        } else if (index == -10001) {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            void* env = cl->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.ptr = env;
            obj = &s->m_cEnv;
        } else {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            obj = &cl->m_upvalues[-10003 - index];
        }
    }

    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a52cf0

// @f4 0x141a52da0
namespace f4m_141a52da0 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_rawequal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr_141a52da0(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a52da0
int hksi_lua_cmp_141a52da0(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr_141a52da0(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr_141a52da0(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_rawequal(L, o1, o2);
}
}   // namespace f4m_141a52da0

// @f4 0x141a52f40
namespace f4m_141a52f40 {
struct HksObject
{
    uint32_t value;
    uint32_t type;
    uint64_t data;
};

struct lua_State
{
    uint8_t pad00[0x10];
    void* m_global;
    uint8_t pad18[0x30];
    HksObject* data48;
    HksObject* data50;
    uint8_t pad58[0x18];
    uint32_t special;
    uint8_t pad5c[4];
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    uint64_t pad80;
    uint64_t pad88;
};

void FUN_141a0b8c0(lua_State* s, const HksObject* entry, const HksObject* end, const HksObject* aEnd2);

// src: PC_PDB_2019 0x141a52f40
void hksi_lua_rawget(lua_State* s, int index)
{
    const HksObject* entry;

    if (index > -10000)
    {
        if (index > 0)
            entry = (const HksObject*)((uint8_t*)s->data50 + ((int64_t)index * 16 - 16));
        else
            entry = (const HksObject*)((uint8_t*)s->data48 + ((int64_t)index * 16));
    }
    else if (index == -10000)
        entry = (const HksObject*)((uint8_t*)s->m_global + 0x1c8);
    else if (index == -10002)
        entry = (const HksObject*)((uint8_t*)s + 0x70);
    else if (index == -10001)
    {
        HksObject* source = s->data50;
        void* prior = *(void**)((uint8_t*)source - 8);
        uint64_t value = *(uint64_t*)((uint8_t*)prior + 0x18);
        *(uint32_t*)((uint8_t*)s + 0x80) = 5;
        *(uint64_t*)((uint8_t*)s + 0x88) = value;
        entry = (const HksObject*)((uint8_t*)s + 0x80);
    }
    else
    {
        int adjusted = -10003 - index;
        int64_t offset = (int64_t)adjusted + 3;
        HksObject* base = s->data50;
        void* origin = *(void**)((uint8_t*)base - 8);
        entry = (const HksObject*)((uint8_t*)origin + (offset * 16));
    }

    const HksObject* end = s->data48 - 1;
    const HksObject* top = s->data48 - 1;
    FUN_141a0b8c0(s, entry, end, top);
}
}   // namespace f4m_141a52f40
