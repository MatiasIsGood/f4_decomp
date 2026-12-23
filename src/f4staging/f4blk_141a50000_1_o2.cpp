// src/f4staging/f4blk_141a50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a51000
namespace f4m_141a51000 {
int FUN_141a51000(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 3 <= 1;
}
}   // namespace f4m_141a51000

// @f4 0x141a51020
namespace f4m_141a51020 {
struct Object
{
    uint8_t unknown000;
};

int FUN_141a51020(Object* object)
{
    return (object->unknown000 & 0xf) == 0xc;
}
}   // namespace f4m_141a51020

// @f4 0x141a51030
namespace f4m_141a51030 {
struct Object;

struct Object
{
    int m0; // +0x0
};


int FUN_141a51030(Object* apArg1)
{
    if ((apArg1->m0 & 0xf) != 5)
    {
        if ((apArg1->m0 & 0xf) != 0xc)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141a51030

// @f4 0x141a51050
namespace f4m_141a51050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int FUN_141a51050(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 8;
}
}   // namespace f4m_141a51050

// @f4 0x141a51060
namespace f4m_141a51060 {
struct Object;

struct Object
{
    int m0; // +0x0
};


int FUN_141a51060(Object* apArg1)
{
    if ((apArg1->m0 & 0xf) != 7)
    {
        if ((apArg1->m0 & 0xf) != 2)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141a51060

// @f4 0x141a51080
namespace f4m_141a51080 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};


bool FUN_141a51080(int apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    apArg2->m8 = (apArg1 != 0);
    return (apArg1 != 0);
}
}   // namespace f4m_141a51080

// @f4 0x141a510a0
namespace f4m_141a510a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float value;
};

void FUN_141a510a0(int number, HksObject* object);

}

void hkbInternal::FUN_141a510a0(int number, HksObject* object)
{
    object->unknown000 = 3;
    object->value = static_cast<float>(number);
}
}   // namespace f4m_141a510a0

// @f4 0x141a510c0
namespace f4m_141a510c0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


void FUN_141a510c0(void* apArg1, Object* apArg2)
{
    apArg2->m8 = apArg1;
    apArg2->m0 = 2;
}
}   // namespace f4m_141a510c0

// @f4 0x141a510d0
namespace f4m_141a510d0 {
namespace hkbInternal {

// A script value: an 8-byte tagged slot in the object representation.
struct HksValue {
    void* m_data;
};

// A script object value: a type tag followed by its value.
struct HksObject {
    unsigned int t;
    HksValue v;
};

void hks_obj_newnil(HksObject* ret);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a510d0
// Initialize a script object to the nil value by clearing its type tag.
void hkbInternal::hks_obj_newnil(hkbInternal::HksObject* ret)
{
    ret->t = 0u;
}
}   // namespace f4m_141a510d0

// @f4 0x141a510e0
namespace f4m_141a510e0 {
namespace hkbInternal
{
// Tag of the value an object slot holds.
enum HksType
{
    HKS_OBJ_TYPE_NUMBER = 3
};

// The payload of one script value.
union HksValue
{
    void* p;
    double d;
    float n;
};

struct HksObject
{
    unsigned int t;   // 0x00
    HksValue v;       // 0x08
};

void hks_obj_newnumber(float n, HksObject* ret);
}

// src: PC_PDB_2019 0x141a510e0
void hkbInternal::hks_obj_newnumber(float n, hkbInternal::HksObject* ret)
{
    ret->v.n = n;
    ret->t = hkbInternal::HKS_OBJ_TYPE_NUMBER;
}
}   // namespace f4m_141a510e0

// @f4 0x141a510f0
namespace f4m_141a510f0 {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a510f0

namespace hkbInternal
{
union HksValue
{
    void* m_pointer;
    double m_number;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type; // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;       // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;   // 0x00
    hks::HksGlobal* m_global;    // 0x10
    hks::CallStack m_callStack;  // 0x18
    hks::ApiStack m_apistack;    // 0x48
};

void hks_obj_pop(lua_State* s, HksObject* ret)
{
    HksObject* top = s->m_apistack.m_top;
    HksObject value = top[-1];
    s->m_apistack.m_top = top - 1;
    *ret = value;
}
}
}   // namespace f4m_141a510f0

// @f4 0x141a51110
namespace f4m_141a51110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* FUN_141a51110(Object* apArg1, Object2* apArg2)
{
    Object3* value = apArg1->m48;
    apArg1->m48->m0 = apArg2->m0;
    value->m8 = apArg2->m8;
    apArg1->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a51110

// @f4 0x141a51130
namespace f4m_141a51130 {
// addr: 0x141a51130
// src: reasoned from tagged layout

union HksValue_141a51130 {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject_141a51130 {
    unsigned int t;
    HksValue_141a51130 v;
};

int FUN_141a51130(const HksObject_141a51130* obj)
{
    unsigned int type = obj->t & 0xF;
    return type != 0 && (type != 1 || obj->v.native != 0);
}
}   // namespace f4m_141a51130

// @f4 0x141a51150
namespace f4m_141a51150 {
// src: PC_PDB_2019 0x141a51150

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* s, const HksObject* obj);

int hks_obj_tointeger(lua_State* s, const HksObject* obj)
{
    return (int)hks_obj_tonumber(s, obj);
}
}
}   // namespace f4m_141a51150

// @f4 0x141a51170
namespace f4m_141a51170 {
struct State_141a51170 {
    uint32_t flags; 
    uint32_t unk04; 
    void* object;  
};

void* FUN_141a51170(State_141a51170* state)
{
    int kind = (int)(state->flags & 0xF);
    switch (kind)
    {
    case 2:
    case 7:
        if (kind == 7)
            return (uint8_t*)state->object + 0x20;
        if (kind != 2)
            break;
        return state->object;
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return state->object;
    default:
        break;
    }
    return 0;
}
}   // namespace f4m_141a51170

// @f4 0x141a511e0
namespace f4m_141a511e0 {
// Returns the pointer payload when the low four type bits of the header equal 8, else null. Name unknown.
struct FUN_141a511e0_Value
{
    unsigned int uiFlags;  // 00
    void* pPayload;        // 08
};

void* FUN_141a511e0(const FUN_141a511e0_Value* apValue)
{
    if ((apValue->uiFlags & 0xF) == 8)
    {
        return apValue->pPayload;
    }
    return nullptr;
}
}   // namespace f4m_141a511e0

// @f4 0x141a511f0
namespace f4m_141a511f0 {
// For type 7 returns the block inside the payload at offset 0x20, for type 2 the payload itself, else null. Name unknown.
struct FUN_141a511f0_Payload
{
    char cHeader[0x20];  // 00
    char cData[1];       // 20
};

struct FUN_141a511f0_Value
{
    unsigned int uiFlags;              // 00
    FUN_141a511f0_Payload* pPayload;   // 08
};

void* FUN_141a511f0(const FUN_141a511f0_Value* apValue)
{
    unsigned int uiType = apValue->uiFlags & 0xF;
    if (uiType == 7)
    {
        return apValue->pPayload->cData;
    }
    if (uiType == 2)
    {
        return apValue->pPayload;
    }
    return nullptr;
}
}   // namespace f4m_141a511f0

// @f4 0x141a51210
namespace f4m_141a51210 {
// Returns the type held in the low four bits of the header, reporting types 9 and 10 as type 6. Name unknown.
struct FUN_141a51210_Value
{
    unsigned int uiFlags;  // 00
};

unsigned int FUN_141a51210(const FUN_141a51210_Value* apValue)
{
    unsigned int uiType = apValue->uiFlags & 0xF;
    if (uiType == 9 || uiType == 10)
    {
        return 6;
    }
    return uiType;
}
}   // namespace f4m_141a51210

// @f4 0x141a51230
namespace f4m_141a51230 {
namespace hkbInternal {

struct HksObject_141a51230 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51230 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51230 m_upvalues[1];
};

struct HksGlobal_141a51230 {
    uint8_t pad00[0x1c8];
    HksObject_141a51230 m_registry;
};

struct ApiStack_141a51230 {
    HksObject_141a51230* top;
    HksObject_141a51230* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51230 {
    uint8_t pad00[0x10];
    HksGlobal_141a51230* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51230 m_apistack;
    void* pending;
    HksObject_141a51230 globals;
    HksObject_141a51230 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has the Havok struct type tag.
// src: PC_PDB_2019 0x141a51230
int hksi_hks_isstruct(lua_State_141a51230* s, int index) {
    HksObject_141a51230* o;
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
        CClosure_141a51230* cl = reinterpret_cast<CClosure_141a51230*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51230* cl = reinterpret_cast<CClosure_141a51230*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 12;
}

} // namespace hkbInternal
}   // namespace f4m_141a51230

// @f4 0x141a51320
namespace f4m_141a51320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* FUN_141a51320(Object* apArg1, Object2* apArg2)
{
    Object3* value = apArg1->m48;
    apArg1->m48->m0 = apArg2->m0;
    value->m8 = apArg2->m8;
    apArg1->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a51320

// @f4 0x141a51340
namespace f4m_141a51340 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* state, int count);
        };
    }

    struct StackValue
    {
        uint8_t data[16];
    };

    struct lua_State
    {
        uint8_t unknown000[0x18];
        hks::CallStack callStack;
        uint8_t unknown019[0x2F];
        StackValue* unknown048;
        uint8_t unknown050[8];
        StackValue* unknown058;
    };

    int FUN_141a51340(lua_State* state, int count)
    {
        if (count > 0 && state->unknown048 + count > state->unknown058)
            state->callStack.growApiStack(state, count);
        return 1;
    }
}
}   // namespace f4m_141a51340

// @f4 0x141a51380
namespace f4m_141a51380 {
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

int hks_obj_equal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr_141a51380(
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

// src: PC_PDB_2019 0x141a51380
int hksi_lua_cmp_141a51380(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr_141a51380(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr_141a51380(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_equal(L, o1, o2);
}
}   // namespace f4m_141a51380

// @f4 0x141a51520
namespace f4m_141a51520 {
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

void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* result);

// src: PC_PDB_2019 0x141a51520
void hksi_lua_getfenv(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
        {
            t = s->base + index - 1;
            if (t >= s->top)
                goto pushNil;
        }
        else if (index >= 0)
            goto pushNil;
        else
        {
            t = s->top + index;
            if (t < s->base)
                goto pushNil;
        }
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
    {
        HksObject* top = s->top;
        hks_obj_getfenv(s, t, top);
        s->top = top + 1;
        return;
    }
pushNil:
    HksObject* old = s->top;
    HksObject* top = old + 1;
    old->t = 0;
    s->top = top;
}

}
}   // namespace f4m_141a51520

// @f4 0x141a51610
namespace f4m_141a51610 {
struct Value_141a51610
{
    uint32_t type;                       
    uint32_t unk04;                      
    uint64_t data;                       
};

struct Owner_141a51610
{
    uint8_t unk0000[0x18];               
    uint64_t value18;                    
    uint8_t unk0020[0x10];               
    Value_141a51610 values[1];           
};

struct OwnerRef_141a51610
{
    Owner_141a51610* owner;              
};

struct Unknown10_141a51610
{
    uint8_t unk0000[0x1c8];              
    Value_141a51610 value1c8;            
};

struct Object_141a51610
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    Unknown10_141a51610* unk10;          
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    Value_141a51610* cursor;             
    Value_141a51610* values;             
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    Value_141a51610 value70;             
    Value_141a51610 value80;             
};

static inline Owner_141a51610* ownerOf_141a51610(Value_141a51610* values)
{
    return ((OwnerRef_141a51610*)values - 1)->owner;
}

void FUN_141a52750(Object_141a51610* object, const char* text, size_t length);
Value_141a51610* FUN_141a0b680(Value_141a51610* result, Object_141a51610* object, Value_141a51610 first, Value_141a51610 second);

void FUN_141a51610(Object_141a51610* object, int index, const char* text)
{
    Value_141a51610* source;

    if (index > -10000)
    {
        if (index > 0)
            source = &(object->values - 1)[index];
        else
            source = &object->cursor[index];
    }
    else if (index == -10000)
    {
        source = &object->unk10->value1c8;
    }
    else if (index == -10002)
    {
        source = &object->value70;
    }
    else if (index == -10001)
    {
        Owner_141a51610* owner = ownerOf_141a51610(object->values);
        object->value80.data = owner->value18;
        source = &object->value80;
        source->type = 5;
    }
    else
    {
        Owner_141a51610* owner = ownerOf_141a51610(object->values);
        source = &owner->values[-10003 - index];
    }

    Value_141a51610 value = *source;

    if (!text)
    {
        Value_141a51610* slot = object->cursor;
        slot->type = 0;
        object->cursor = slot + 1;
    }
    else
    {
        FUN_141a52750(object, text, strlen(text));
    }

    Value_141a51610 second = object->cursor[-1];
    Value_141a51610 first = value;
    Value_141a51610 result;
    Value_141a51610* combined = FUN_141a0b680(&result, object, first, second);
    Value_141a51610 combinedValue = *combined;
    Value_141a51610* slot = object->cursor - 1;
    *slot = combinedValue;
    object->cursor = slot + 1;
}
}   // namespace f4m_141a51610

// @f4 0x141a51740
namespace f4m_141a51740 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_getglobal@hkbInternal@@YAXPEAUlua_State@1@PEBD@Z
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
	void hksi_lua_getglobal(hkbInternal::lua_State * s, char const * k);
}
namespace hkbInternal {
	void hksi_lua_pushlstring(hkbInternal::lua_State * s, char const * str, unsigned __int64 l);
}
namespace hkbInternal {
	hkbInternal::HksObject hks_obj_getfield(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject key);
}
// ref: Lua 5.1.5 lapi.c lua_getglobal (MIT), the base of Havok Script
namespace hkbInternal {
void hksi_lua_getglobal(lua_State* s, const char* name)
{
    HksObject g = s->globals;
    if (!name)
    {
        hks::ApiStack& a = s->m_apistack; HksObject* t = a.top; t[0].t = 0; a.top = t + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, name, strlen(name));
    }
    hks::ApiStack& st = s->m_apistack;
    HksObject r = hks_obj_getfield(s, g, st.top[-1]);
    HksObject* top = st.top;
    top[-1] = r;
    st.top = top;
}
}
}   // namespace f4m_141a51740

// @f4 0x141a517d0
namespace f4m_141a517d0 {
struct HksObject {
    uint64_t a;
    uint64_t b;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint64_t reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    uint8_t base70;
};

int FUN_141a0b410(lua_State* L, const HksObject* obj, HksObject* out);

int FUN_141a517d0(lua_State* L, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(L->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)L->top) {
                goto fail;
            }
            goto common;
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)L->top + ((int64_t)index << 4));
            if ((uint8_t*)obj >= (uint8_t*)L->stack) {
                goto common;
            }
            goto fail;
        } else {
            goto fail;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(*(uint8_t**)((uint8_t*)L + 0x10) + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = (const HksObject*)&L->base70;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = L->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        *(uint32_t*)((uint8_t*)L + 0x80) = 5;
        *(uint64_t*)((uint8_t*)L + 0x88) = value;
        obj = (const HksObject*)((uint8_t*)L + 0x80);
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = L->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
common:
    HksObject* top = L->top;
    if (FUN_141a0b410(L, obj, top)) {
        L->top = top + 1;
        return 1;
    }
    return 0;
fail:
    return 0;
}
}   // namespace f4m_141a517d0

// @f4 0x141a518c0
namespace f4m_141a518c0 {
namespace hkbInternal
{
    struct HksObject
    {
        int32_t t;
        int32_t pad;
        void* v;
    };

    struct CClosure
    {
        int64_t unk00;
        int64_t unk08;
        int64_t unk10;
        void* m_env;
        int64_t unk20;
        int64_t unk28;
        HksObject m_upvalues[1];
    };

    namespace hks
    {
        struct HksGlobal
        {
            int64_t pad[57];
            HksObject m_registry;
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
        int64_t header00;
        int64_t header08;
        hks::HksGlobal* m_global;
        int64_t callStack[6];
        hks::ApiStack m_apistack;
        void* pending;
        HksObject globals;
        HksObject m_cEnv;
    };

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);

    // src: PC_PDB_2019 0x141a518c0
    void hksi_lua_gettable(lua_State* s, int index)
    {
        const HksObject* table;
        if (index > -10000)
        {
            if (index > 0)
            {
                table = (s->m_apistack.base - 1) + index;
            }
            else
            {
                table = s->m_apistack.top + index;
            }
        }
        else if (index == -10000)
        {
            table = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            table = &s->globals;
        }
        else if (index == -10001)
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            void* env = func->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v = env;
            table = &s->m_cEnv;
        }
        else
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            table = &func->m_upvalues[-10003 - index];
        }

        HksObject result = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
        s->m_apistack.top[-1] = result;
    }
}
}   // namespace f4m_141a518c0

// @f4 0x141a519b0
namespace f4m_141a519b0 {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a519b0
void hksi_lua_insert(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    int distance;
    if (index > 0)
        distance = static_cast<int>(top - s->m_apistack.base) - index + 1;
    else
        distance = -index;

    HksObject* source = top - 1;
    HksObject value = *source;
    HksObject* dest = source;
    ptrdiff_t count = distance;
    if (count > 1) {
        ptrdiff_t remaining = count - 1;
        do {
            HksObject* from = dest - 1;
            *dest = *from;
            dest = from;
            --remaining;
        } while (remaining != 0);
    }
    *(top - count) = value;
    s->m_apistack.top = top;
}
}
}   // namespace f4m_141a519b0

// @f4 0x141a51a30
namespace f4m_141a51a30 {
namespace hkbInternal {

struct HksObject_141a51a30 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51a30 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51a30 m_upvalues[1];
};

struct HksGlobal_141a51a30 {
    uint8_t pad00[0x1c8];
    HksObject_141a51a30 m_registry;
};

struct ApiStack_141a51a30 {
    HksObject_141a51a30* top;
    HksObject_141a51a30* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51a30 {
    uint8_t pad00[0x10];
    HksGlobal_141a51a30* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51a30 m_apistack;
    void* pending;
    HksObject_141a51a30 globals;
    HksObject_141a51a30 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 1 (boolean).
// src: PC_PDB_2019 0x141a51a30
int hksi_lua_isboolean(lua_State_141a51a30* s, int index) {
    HksObject_141a51a30* o;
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
        CClosure_141a51a30* cl = reinterpret_cast<CClosure_141a51a30*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51a30* cl = reinterpret_cast<CClosure_141a51a30*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a51a30

// @f4 0x141a51b20
namespace f4m_141a51b20 {
namespace hkbInternal {

struct HksObject_141a51b20 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51b20 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51b20 m_upvalues[1];
};

struct HksGlobal_141a51b20 {
    uint8_t pad00[0x1c8];
    HksObject_141a51b20 m_registry;
};

struct ApiStack_141a51b20 {
    HksObject_141a51b20* top;
    HksObject_141a51b20* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51b20 {
    uint8_t pad00[0x10];
    HksGlobal_141a51b20* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51b20 m_apistack;
    void* pending;
    HksObject_141a51b20 globals;
    HksObject_141a51b20 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 10.
// src: PC_PDB_2019 0x141a51b20
int hksi_lua_iscfunction(lua_State_141a51b20* s, int index) {
    HksObject_141a51b20* o;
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
        CClosure_141a51b20* cl = reinterpret_cast<CClosure_141a51b20*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51b20* cl = reinterpret_cast<CClosure_141a51b20*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 10;
}

} // namespace hkbInternal
}   // namespace f4m_141a51b20

// @f4 0x141a51c10
namespace f4m_141a51c10 {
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

int FUN_141a51c10(lua_State* s, int index)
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
    uint32_t t = (obj->t & 0xf) - 9;
    return t <= 1;
}
}   // namespace f4m_141a51c10

// @f4 0x141a51d10
namespace f4m_141a51d10 {
namespace hkbInternal {

struct HksObject_141a51d10 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51d10 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51d10 m_upvalues[1];
};

struct HksGlobal_141a51d10 {
    uint8_t pad00[0x1c8];
    HksObject_141a51d10 m_registry;
};

struct ApiStack_141a51d10 {
    HksObject_141a51d10* top;
    HksObject_141a51d10* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51d10 {
    uint8_t pad00[0x10];
    HksGlobal_141a51d10* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51d10 m_apistack;
    void* pending;
    HksObject_141a51d10 globals;
    HksObject_141a51d10 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 9.
// src: PC_PDB_2019 0x141a51d10
int hksi_lua_isifunction(lua_State_141a51d10* s, int index) {
    HksObject_141a51d10* o;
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
        CClosure_141a51d10* cl = reinterpret_cast<CClosure_141a51d10*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51d10* cl = reinterpret_cast<CClosure_141a51d10*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 9;
}

} // namespace hkbInternal
}   // namespace f4m_141a51d10

// @f4 0x141a51e00
namespace f4m_141a51e00 {
// src: PC_PDB_2019 0x141a51e00

namespace hkbInternal {

struct HksObject_141a51e00 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51e00 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51e00 m_upvalues[1];
};

struct HksGlobal_141a51e00 {
    uint8_t pad00[0x1c8];
    HksObject_141a51e00 m_registry;
};

struct ApiStack_141a51e00 {
    HksObject_141a51e00* top;
    HksObject_141a51e00* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51e00 {
    uint8_t pad00[0x10];
    HksGlobal_141a51e00* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51e00 m_apistack;
    void* pending;
    HksObject_141a51e00 globals;
    HksObject_141a51e00 m_cEnv;
};



int hksi_lua_isnil(lua_State_141a51e00* s, int index) {
    HksObject_141a51e00* o;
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
        CClosure_141a51e00* cl = reinterpret_cast<CClosure_141a51e00*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51e00* cl = reinterpret_cast<CClosure_141a51e00*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (o->t & 0xF) == 0;
}

} // namespace hkbInternal
}   // namespace f4m_141a51e00

// @f4 0x141a51ee0
namespace f4m_141a51ee0 {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

enum {
    RegistryIndex = -10000,
    EnvironmentIndex = -10001
};

// src: PC_PDB_2019 0x141a51ee0
int hksi_lua_isnone(lua_State* s, int index) {
    int none;
    if (index > RegistryIndex) {
        if (index > 0) {
            none = s->m_apistack.base - 1 + index >= s->m_apistack.top;
        } else if (index < 0) {
            none = s->m_apistack.top + index < s->m_apistack.base;
        } else {
            none = 1;
        }
    } else {
        none = 0;
        if (index == EnvironmentIndex) {
            hks::Table* environment = s->m_apistack.base[-1].v.closure->m_environment;
            s->m_cEnv.t = HksObject::TTable;
            s->m_cEnv.v.table = environment;
        }
    }
    return none;
}
}
}   // namespace f4m_141a51ee0

// @f4 0x141a51f60
namespace f4m_141a51f60 {
// src: PC_PDB_2019 0x141a51f60

namespace hkbInternal {

struct HksObject_141a51f60 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51f60 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51f60 m_upvalues[1];
};

struct HksGlobal_141a51f60 {
    uint8_t pad00[0x1c8];
    HksObject_141a51f60 m_registry;
};

struct ApiStack_141a51f60 {
    HksObject_141a51f60* top;
    HksObject_141a51f60* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51f60 {
    uint8_t pad00[0x10];
    HksGlobal_141a51f60* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51f60 m_apistack;
    void* pending;
    HksObject_141a51f60 globals;
    HksObject_141a51f60 m_cEnv;
};

extern "C" int FUN_141a0ac20(void* s, void* o);

int hksi_lua_isnumber(lua_State_141a51f60* s, int index) {
    HksObject_141a51f60* o;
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
        CClosure_141a51f60* cl = reinterpret_cast<CClosure_141a51f60*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51f60* cl = reinterpret_cast<CClosure_141a51f60*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return FUN_141a0ac20(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a51f60
