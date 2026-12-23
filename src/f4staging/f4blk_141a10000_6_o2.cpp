// src/f4staging/f4blk_141a10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdio.h>
#include <share.h>
#include <windows.h>
#include <stdarg.h>

// @f4 0x141a16070
namespace f4m_141a16070 {
extern const char DAT_142df57f4[];  // "table"
extern const char DAT_142df57fc[];  // "insert"

namespace hkbInternal {
namespace LuaPlus {

struct LuaState;

struct LuaStackObject {
    LuaState* m_state;
    int m_stackIndex;
};

struct LuaObject {
    LuaState* m_state;
    unsigned char m_object[16];
    LuaObject* m_next;
    LuaObject* m_prev;

    void Insert(int index, const LuaObject& obj);
};

struct LuaFunction {
    LuaObject m_functionObj;
};

}  // namespace LuaPlus
}  // namespace hkbInternal

void FUN_141a15b60(void* pThis, const void* pSrc);
void FUN_141a15d70(void* pThis, void* pResult, const char* key);
void FUN_141a15c50(void* pThis);
void* FUN_141a15c00(void* pThis, const void* pSrc);
void FUN_141a439f0(void* pThis, void* a1, int index, void* a2);

// src: PC_PDB_2019 0x141a16070
void hkbInternal::LuaPlus::LuaObject::Insert(int index, const LuaObject& obj)
{
    LuaStackObject src;
    LuaObject v9;
    LuaFunction table_insert_func;
    LuaObject table_table;
    LuaObject table_insert;
    LuaObject v13;

    src.m_state = m_state;
    src.m_stackIndex = -10002;
    FUN_141a15b60(&v9, &src);
    FUN_141a15d70(&v9, &table_table, DAT_142df57f4);
    FUN_141a15c50(&v9);
    FUN_141a15d70(&table_table, &table_insert, DAT_142df57fc);
    FUN_141a15c00(&table_insert_func.m_functionObj, &table_insert);

    void* copiedObj = FUN_141a15c00(&v9, &obj);
    void* copiedThis = FUN_141a15c00(&v13, this);
    FUN_141a439f0(&table_insert_func, copiedThis, index, copiedObj);

    FUN_141a15c50(&table_insert_func.m_functionObj);
    FUN_141a15c50(&table_insert);
    FUN_141a15c50(&table_table);
}
}   // namespace f4m_141a16070

// @f4 0x141a16170
namespace f4m_141a16170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void* FUN_141a15b60(void*, void*);
void* FUN_141a15c00(void*, void*);
void* FUN_141a15c50(void*);
void* FUN_141a15d70(void*, void*, const char*);
void* FUN_141a43910(void*, void*, int);

void FUN_141a16170(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    void* value = apArg1->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    FUN_141a15b60(tmp2, &tmp);
    FUN_141a15d70(tmp2, tmp3, "table");
    FUN_141a15c50(tmp2);
    FUN_141a15d70(tmp3, tmp4, "remove");
    FUN_141a15c00(tmp5, tmp4);
    void* result6 = FUN_141a15c00(tmp2, apArg1);
    FUN_141a43910(tmp5, result6, apArg2);
    FUN_141a15c50(tmp5);
    FUN_141a15c50(tmp4);
    FUN_141a15c50(tmp3);
}
}   // namespace f4m_141a16170

// @f4 0x141a16250
namespace f4m_141a16250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void FUN_141a15b60(void*, void*);
void* FUN_141a15c00(void*, void*);
void FUN_141a15c50(void*);
void FUN_141a15d70(void*, void*, const char*);
void FUN_141a43840(void*, void*);

void FUN_141a16250(Object* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    void* value = apArg1->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    FUN_141a15b60(tmp2, &tmp);
    FUN_141a15d70(tmp2, tmp3, "table");
    FUN_141a15c50(tmp2);
    FUN_141a15d70(tmp3, tmp4, "sort");
    FUN_141a15c00(tmp5, tmp4);
    void* result6 = FUN_141a15c00(tmp2, apArg1);
    FUN_141a43840(tmp5, result6);
    FUN_141a15c50(tmp5);
    FUN_141a15c50(tmp4);
    FUN_141a15c50(tmp3);
}
}   // namespace f4m_141a16250

// @f4 0x141a16320
namespace f4m_141a16320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

void FUN_141a16b50(void*);

int FUN_141a16320(Object* apArg1)
{
    FUN_141a16b50(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return 0;
}
}   // namespace f4m_141a16320

// @f4 0x141a16350
namespace f4m_141a16350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

void FUN_141a16ba0(void*, void*, unsigned char);

bool FUN_141a16350(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    FUN_141a16ba0(apArg1, apArg2, apArg3);
    apArg1->m8 = 1;
    apArg1->m10 = (apArg3 != 0);
    return (apArg3 != 0);
}
}   // namespace f4m_141a16350

// @f4 0x141a16390
namespace f4m_141a16390 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace LuaPlus {

class LuaState;

class LuaObject
{
public:
    uint8_t unknown000[0x8];
    uint32_t value008;
    uint8_t unknown00c[0x4];
    float value010;
    void ChangeState(LuaState* state);
};

}
}

void FUN_141a16390(hkbInternal::LuaPlus::LuaObject* object, hkbInternal::LuaPlus::LuaState* state, int value)
{
    object->ChangeState(state);
    object->value010 = static_cast<float>(value);
    object->value008 = 3;
}
}   // namespace f4m_141a16390

// @f4 0x141a163d0
namespace f4m_141a163d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_141a16ba0(void*, void*, void*);

void FUN_141a163d0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a16ba0(apArg1, apArg2, apArg3);
    apArg1->m10 = apArg3;
    apArg1->m8 = 2;
}
}   // namespace f4m_141a163d0

// @f4 0x141a16410
namespace f4m_141a16410 {
// src: PC_PDB_2019 0x141a16410
// hkbInternal::LuaPlus::LuaObject::AssignNewTable

extern "C" void FUN_141a03300(void* L, int narray, int numhash);

namespace hkbInternal {
    struct HksObject {
        uint64_t a;
        uint64_t b;
    };

    namespace LuaPlus {
        class LuaState {
        public:
            char pad0[0x48];
            HksObject* m_top;
        };

        class LuaObject {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;

            void ChangeState(LuaState* state);
            void AssignNewTable(LuaState* state, int narray, int numhash);
        };

        void LuaObject::AssignNewTable(LuaState* state, int narray, int numhash)
        {
            ChangeState(state);
            LuaState* s = m_state;
            FUN_141a03300(s, narray, numhash);
            HksObject obj = *(s->m_top - 1);
            --s->m_top;
            m_object = obj;
        }
    }
}
}   // namespace f4m_141a16410

// @f4 0x141a16480
namespace f4m_141a16480 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_141a16ba0(void*);

void FUN_141a16480(Object* apArg1)
{
    FUN_141a16ba0(apArg1);
    apArg1->m8 = 0;
}
}   // namespace f4m_141a16480

// @f4 0x141a164b0
namespace f4m_141a164b0 {
struct Value_141a164b0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t type;       
    uint32_t unk0c;      
    float value;         
};

void FUN_141a16ba0(Value_141a164b0* object);

void FUN_141a164b0(Value_141a164b0* object, float value, float extra)
{
    float saved = extra;
    FUN_141a16ba0(object);
    object->type = 3;
    object->value = saved;
}
}   // namespace f4m_141a164b0

// @f4 0x141a164f0
namespace f4m_141a164f0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx)
    {
        const HksObject* p = L->m_apistack.top + idx;
        return (p < L->m_apistack.base) ? 0 : p;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Makes this object the string value (nil for a null pointer) in the given state.
// src: PC_PDB_2019 0x141a164f0
void hkbInternal::LuaPlus::LuaObject::AssignString(LuaState* state, const char* value)
{
    ChangeState(state);
    lua_State* L = GetCState();
    hks_pushstring(L, value);
    const HksObject o = L->m_apistack.top[-1];
    lua_pop(L, 1);
    m_object = o;
}
}   // namespace f4m_141a164f0

// @f4 0x141a16580
namespace f4m_141a16580 {
// src: PC_PDB_2019 0x141a16580
// Moves the object onto the thread state's current value pair and republishes it.

extern "C" void FUN_141a16ba0(void* obj, void* state);
extern "C" int FUN_141a033b0(void* state);

struct LuaThreadEntry
{
    void* m00;
    void* m08;
};

struct LuaThreadState
{
    uint8_t pad00[0x48];
    LuaThreadEntry* m48;
};

struct LuaObjectFields
{
    LuaThreadState* pState;
    void* pFirst;
    void* pSecond;
};

void FUN_141a16580(LuaObjectFields* obj, void* state)
{
    FUN_141a16ba0(obj, state);
    LuaThreadState* lua = obj->pState;

    FUN_141a033b0(lua);

    LuaThreadEntry* entry = lua->m48;
    LuaThreadEntry prev = entry[-1];
    lua->m48 = lua->m48 - 1;
    obj->pFirst = prev.m00;
    obj->pSecond = prev.m08;
}
}   // namespace f4m_141a16580

// @f4 0x141a165d0
namespace f4m_141a165d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141a0b410(void*, void*, void*);
void FUN_141a15b20(void*, void*);

void* FUN_141a165d0(Object* apArg1, Object2* apArg2)
{
    FUN_141a15b20(apArg2, apArg1->m0);
    FUN_141a0b410(apArg1->m0, &apArg1->m8, &apArg2->m8);
    return apArg2;
}
}   // namespace f4m_141a165d0

// @f4 0x141a16610
namespace f4m_141a16610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

void FUN_141a0ba90(void*, void*);

void FUN_141a16610(Object* apArg1)
{
    FUN_141a0ba90(apArg1->m0, &apArg1->m8);
}
}   // namespace f4m_141a16610

// @f4 0x141a16630
namespace f4m_141a16630 {
struct Object_141a16630 {
    uint8_t unk00[0x28];                 
};

struct WorkArea_141a16630 {
    uint64_t key;                        
    uint8_t unk08[0x20];                 
    Object_141a16630 first;              
    Object_141a16630 second;             
    uint8_t flag;                        
};

struct Input_141a16630 {
    void* unk00;                         
};

void FUN_141a15c00(void* work, void* arg);
void FUN_141a15b20(void* buffer, void* value);
void FUN_141a16480(void* buffer, uint64_t key);
void FUN_141a4be20(void* work);
void FUN_141a15c50(void* object);

uint32_t FUN_141a16630(Input_141a16630* arg)
{
    uint32_t count = 0;
    WorkArea_141a16630 work;
    FUN_141a15c00(&work, arg);
    FUN_141a15b20(&work.first, arg->unk00);
    FUN_141a15b20(&work.second, arg->unk00);
    work.flag = 0;
    FUN_141a16480(&work.first, work.key);
    FUN_141a4be20(&work);
    while (work.flag != 0) {
        ++count;
        FUN_141a4be20(&work);
    }
    FUN_141a15c50(&work.second);
    FUN_141a15c50(&work.first);
    FUN_141a15c50(&work);
    return count;
}
}   // namespace f4m_141a16630

// @f4 0x141a16700
namespace f4m_141a16700 {
struct Container_141a16700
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16700
{
    Container_141a16700* container;  
};

struct Range_141a16700
{
    Container_141a16700* container;  
    uint32_t count;                  
};

void FUN_141a03300(Container_141a16700* container, int a, int b);
void FUN_141a15b60(void* target, Range_141a16700* range);
void FUN_141a44e50(Holder_141a16700* holder, void* arg, void* arg2);

void* FUN_141a16700(Holder_141a16700* holder, void* arg, void* arg2)
{
    Container_141a16700* container = holder->container;
    FUN_141a03300(container, 0, 0);

    Range_141a16700 range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    FUN_141a15b60(arg, &range);

    holder->container->end -= 0x10;
    FUN_141a44e50(holder, arg2, arg);
    return arg;
}
}   // namespace f4m_141a16700

// @f4 0x141a16790
namespace f4m_141a16790 {
struct Container_141a16700;
struct Range_141a16700;

struct Container_141a16790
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16790
{
    Container_141a16790* container;  
};

struct Snapshot_141a16790
{
    Container_141a16790* container;  
    uint32_t count;                  
};
void FUN_141a03300(Container_141a16700*,int,int);
void FUN_141a15b60(void*,Range_141a16700*);
void FUN_141a443a0(Holder_141a16790* holder, uint32_t count, void* dest);

void* FUN_141a16790(Holder_141a16790* holder, void* dest, uint32_t count)
{
    Container_141a16790* container = holder->container;
    FUN_141a03300((Container_141a16700*)container, 0, 0);

    Snapshot_141a16790 snapshot;
    int64_t diff = (int64_t)container->end - (int64_t)container->begin;
    snapshot.container = container;
    snapshot.count = (uint32_t)(diff >> 4);
    FUN_141a15b60(dest, (Range_141a16700*)&snapshot);

    holder->container->end -= 0x10;
    FUN_141a443a0(holder, count, dest);
    return dest;
}
}   // namespace f4m_141a16790

// @f4 0x141a16820
namespace f4m_141a16820 {
struct Container_141a16700;
struct Range_141a16700;

struct Container_141a16820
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16820
{
    Container_141a16820* container;  
};

struct Range_141a16820
{
    Container_141a16820* container;  
    uint32_t count;                  
};
void FUN_141a03300(Container_141a16700*,int,int);
void FUN_141a15b60(void*,Range_141a16700*);
void FUN_141a448b0(Holder_141a16820* holder, void* arg, void* arg2);

void* FUN_141a16820(Holder_141a16820* holder, void* arg, void* arg2)
{
    Container_141a16820* container = holder->container;
    FUN_141a03300((Container_141a16700*)container, 0, 0);

    Range_141a16820 range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    FUN_141a15b60(arg, (Range_141a16700*)&range);

    holder->container->end -= 0x10;
    FUN_141a448b0(holder, arg2, arg);
    return arg;
}
}   // namespace f4m_141a16820

// @f4 0x141a16a00
namespace f4m_141a16a00 {
struct ScriptStackSlot_141a16a00
{
    void* first;    
    void* second;   
};

struct ScriptBuilder_141a16a00
{
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    ScriptStackSlot_141a16a00* stack;   
};

struct BuildContext_141a16a00
{
    ScriptBuilder_141a16a00* builder;   
    void* unk08;    
    void* unk10;    
};

uint8_t* FUN_141a033c0(ScriptBuilder_141a16a00* builder, uint32_t length);
void FUN_141a519b0(ScriptBuilder_141a16a00* builder, int count);
void FUN_141a03460(ScriptBuilder_141a16a00* builder, void* payload, int count, const char* name, int flags);
void FUN_141a53780(ScriptBuilder_141a16a00* builder, int code, void* scope);

void FUN_141a16a00(BuildContext_141a16a00* context, void* scope, void* payload, int count,
                   const void* prefixData, uint32_t prefixLength, const void* suffixData, uint32_t suffixLength)
{
    ScriptBuilder_141a16a00* builder = context->builder;
    ScriptStackSlot_141a16a00* slot = builder->stack;

    slot->first = context->unk08;
    slot->second = context->unk10;
    builder->stack = slot + 1;

    if (suffixLength != 0)
    {
        uint8_t* buffer = FUN_141a033c0(builder, prefixLength + suffixLength);
        uint32_t copied = 0;
        if (prefixLength != 0)
        {
            memcpy(buffer, prefixData, prefixLength);
            copied = prefixLength;
        }
        memcpy(buffer + copied, suffixData, suffixLength);
        ++count;
    }

    if (count > 0)
        FUN_141a519b0(builder, -count);

    FUN_141a03460(builder, payload, count, "function", 0);
    FUN_141a53780(builder, -2, scope);
    builder->stack -= 1;
}
}   // namespace f4m_141a16a00

// @f4 0x141a16b00
namespace f4m_141a16b00 {
void FUN_141a16b00(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  *argument1 = argument2;
  value1 = *(int64_t *)(*(int64_t *)(argument2 + 0x10) + 0x588);
  if (value1 == 0) {
    *(int64_t **)(*(int64_t *)(argument2 + 0x10) + 0x588) = argument1;
    argument1[3] = 0;
    argument1[4] = 0;
    return;
  }
  argument1[3] = value1;
  *(int64_t **)(*(int64_t *)(argument2 + 0x10) + 0x588) = argument1;
  *(int64_t **)(argument1[3] + 0x20) = argument1;
  argument1[4] = 0;
  return;
}
}   // namespace f4m_141a16b00

// @f4 0x141a16b50
namespace f4m_141a16b50 {
void FUN_141a16b50(int64_t *argument1)
{
  if (*argument1 != 0) {
    if (argument1[4] == 0) {
      *(int64_t *)(*(int64_t *)(*argument1 + 0x10) + 0x588) = argument1[3];
    }
    else {
      *(int64_t *)(argument1[4] + 0x18) = argument1[3];
    }
    if (argument1[3] != 0) {
      *(int64_t *)(argument1[3] + 0x20) = argument1[4];
    }
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_141a16b50

// @f4 0x141a16ba0
namespace f4m_141a16ba0 {
extern "C" void FUN_141a16b50(void*);
extern "C" void FUN_141a16b00(void*, void*);
void FUN_141a16ba0(void* self, void* state) {

    if (state == *(void**)self) return;
    FUN_141a16b50(self);
    FUN_141a16b00(self, state);
}
}   // namespace f4m_141a16ba0

// @f4 0x141a16be0
namespace f4m_141a16be0 {
// src: PC_PDB_2019 0x141a16be0
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
const char* FUN_141a0ad40(lua_State* L, HksObject* obj, unsigned long long* len);
extern void (*DAT_14383b850)(lua_State* L, const char* msg);
void FUN_141a16be0(lua_State* L)
{
  HksObject* err = L->top - 1;
  const char* msg;
  if (err < L->base)
    msg = 0;
  else
    msg = FUN_141a0ad40(L, err, 0);
  DAT_14383b850(L, msg);
}
}   // namespace f4m_141a16be0

// @f4 0x141a16c30
namespace f4m_141a16c30 {
namespace hkbInternal
{
	typedef void* (*HksReallocFunc)(void*, void*, unsigned __int64, unsigned __int64);

	struct HksFile
	{
		FILE* m_file;  // 00
	};

	HksFile* FUN_141a17620(HksReallocFunc frealloc, void* allocatorUD);  // allocates an HksFile

	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc frealloc, void* allocatorUD);

	// src: PC_PDB_2019 0x141a16c30
	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc frealloc, void* allocatorUD)
	{
		FILE* fp = _fsopen(filename, mode, _SH_DENYNO);
		if (fp) {
			HksFile* file = FUN_141a17620(frealloc, allocatorUD);
			file->m_file = fp;
			return file;
		}
		return 0;
	}
}
}   // namespace f4m_141a16c30

// @f4 0x141a16c90
namespace f4m_141a16c90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksFile {
    FILE* stream;
};

}

int FUN_141a16c90(hkbInternal::HksFile* file, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vfprintf(file->stream, format, args);
    va_end(args);
    return result;
}
}   // namespace f4m_141a16c90

// @f4 0x141a16cc0
namespace f4m_141a16cc0 {
// src: PC_PDB_2019 0x141a16cc0

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it writes to, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Formats one line of script output into the file's stream.
int hksf_vfprint(HksFile* file, const char* format, char* args)
{
    return vfprintf(file->m_file, format, args);
}

}  // namespace hkbInternal
}   // namespace f4m_141a16cc0

// @f4 0x141a16cd0
namespace f4m_141a16cd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
struct HksFile
{
    FILE* stream;
};

int FUN_141a16cd0(HksFile* file)
{
    if (file != NULL)
        return fflush(file->stream);
    return fflush(NULL);
}
}
}   // namespace f4m_141a16cd0

// @f4 0x141a16cf0
namespace f4m_141a16cf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksFile
    {
        void* unknown000;
    };
}

typedef void* (__cdecl* FileCallback)(void*, void*, uint64_t, uint64_t);

hkbInternal::HksFile* FUN_141a17620(FileCallback callback, void* context);

hkbInternal::HksFile* FUN_141a16cf0(char const* command, char const* mode, FileCallback callback, void* context)
{
    hkbInternal::HksFile* file = FUN_141a17620(callback, context);
    file->unknown000 = _popen(command, mode);
    return file;
}
}   // namespace f4m_141a16cf0

// @f4 0x141a16d40
namespace f4m_141a16d40 {
namespace hkbInternal {

typedef int (*function)();

// A script file the VM reads: the CRT stream, the allocator the VM installed for it, and the
// allocator's user data.
struct HksFile {
    FILE* m_file;              // +0x00
    function* m_allocator;     // +0x08
    void* m_allocatorUD;       // +0x10
};

// src: PC_PDB_2019 0x141a16d40
int hksf_feof(HksFile* file)
{
    return _pclose(file->m_file);
}

} // namespace hkbInternal
}   // namespace f4m_141a16d40

// @f4 0x141a16d50
namespace f4m_141a16d50 {
extern uint64_t FUN_141a17620(uint64_t, uint64_t);

void FUN_141a16d50(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)FUN_141a17620((uint64_t)(argument2), (uint64_t)(argument3));
  *value1 = argument1;
  return;
}
}   // namespace f4m_141a16d50

// @f4 0x141a16d80
namespace f4m_141a16d80 {
// src: PC_PDB_2019 0x141a16d80

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it reads from, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Reports whether the file's stream has hit its end.
int hksf_fgetc(HksFile* file)
{
    return feof(file->m_file);
}

}  // namespace hkbInternal
}   // namespace f4m_141a16d80

// @f4 0x141a16d90
namespace f4m_141a16d90 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16d90
void hksf_clearerr(HksFile* file)
{
    clearerr(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16d90

// @f4 0x141a16da0
namespace f4m_141a16da0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// Reads one character from the file.
// src: REASONED (the body is the CRT fgetc applied to the stream the handle holds)
int FUN_141a16da0(HksFile* file)
{
    return fgetc(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16da0

// @f4 0x141a16db0
namespace f4m_141a16db0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16db0
int hksf_fseek(HksFile* file, long offset, int whence)
{
    return fseek(file->fp, offset, whence);
}

} // namespace hkbInternal
}   // namespace f4m_141a16db0

// @f4 0x141a16dc0
namespace f4m_141a16dc0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The position the stream is at.
// src: REASONED (the body is the CRT ftell applied to the stream the handle holds)
long FUN_141a16dc0(HksFile* file)
{
    return ftell(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16dc0

// @f4 0x141a16dd0
namespace f4m_141a16dd0 {
int FUN_141a16dd0(int c, FILE** stream)
{
    return ungetc(c, *stream);
}
}   // namespace f4m_141a16dd0

// @f4 0x141a16de0
namespace f4m_141a16de0 {
// Reads a line into buf from the stream held by the given handle.
char* FUN_141a16de0(char* buf, int size, FILE** pfile)
{
    return fgets(buf, size, *pfile);
}
}   // namespace f4m_141a16de0

// @f4 0x141a16df0
namespace f4m_141a16df0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern char DAT_142c4c190[];

namespace hkbInternal {
struct HksFile {
    FILE* stream;
};
}

int FUN_141a16df0(hkbInternal::HksFile* file, float* d)
{
    return fscanf_s(file->stream, DAT_142c4c190, d);
}
}   // namespace f4m_141a16df0

// @f4 0x141a16e10
namespace f4m_141a16e10 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The stream's error flag.
// src: REASONED (the body is the CRT ferror applied to the stream the handle holds)
int FUN_141a16e10(HksFile* file)
{
    return ferror(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16e10

// @f4 0x141a16e20
namespace f4m_141a16e20 {
// src: PC_PDB_2019 0x141a16e20
// hkbInternal::hksf_setVbuf

namespace hkbInternal {

struct HksFile
{
    FILE* m_file;               // 0x00
    void* m_allocator;          // 0x08
    void* m_allocatorUD;        // 0x10
};

int hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size);

} // namespace hkbInternal

int hkbInternal::hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size)
{
    return setvbuf(file->m_file, buffer, mode, size);
}
}   // namespace f4m_141a16e20

// @f4 0x141a16e30
namespace f4m_141a16e30 {
// src: PC_PDB_2019 0x141a16e30
// hkbInternal::hksf_freopen

extern "C" __declspec(dllimport) int __cdecl freopen_s(void** pFile, const char* filename, const char* mode, void* stream);

namespace hkbInternal {

class HksFile
{
public:
    void* m_file;           // 0x00
    void* m_allocator;      // 0x08
    void* m_allocatorUD;    // 0x10
};

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file);

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file)
{
    freopen_s(&file->m_file, filename, mode, file->m_file);
    return file;
}

} // namespace hkbInternal
}   // namespace f4m_141a16e30

// @f4 0x141a16ea0
namespace f4m_141a16ea0 {
int FUN_141a17680(void* object);

struct FileObject_141a16ea0
{
    FILE* file;
};

int FUN_141a16ea0(FileObject_141a16ea0* object, uint8_t closeFile)
{
    int result = 0;
    if (closeFile)
        result = fclose(object->file);
    FUN_141a17680(object);
    return result;
}
}   // namespace f4m_141a16ea0

// @f4 0x141a16ee0
namespace f4m_141a16ee0 {
extern void (*DAT_142c17c80)(void);

void FUN_141a16ee0(void)
{
    DAT_142c17c80();
    return;
}
}   // namespace f4m_141a16ee0

// @f4 0x141a16ef0
namespace f4m_141a16ef0 {
extern void (*DAT_142c17940)(void);

void FUN_141a16ef0(void)
{
    DAT_142c17940();
    return;
}
}   // namespace f4m_141a16ef0

// @f4 0x141a16f00
namespace f4m_141a16f00 {
extern "C" __declspec(dllimport) long ftell(void* stream);
extern "C" __declspec(dllimport) int fseek(void* stream, long offset, int origin);

int64_t FUN_141a16f00(void** handle)
{
    int64_t position = ftell(*handle);
    fseek(*handle, 0, 2);
    int64_t size = ftell(*handle);
    fseek(*handle, static_cast<long>(position), 0);
    return size;
}
}   // namespace f4m_141a16f00

// @f4 0x141a16f60
namespace f4m_141a16f60 {
size_t FUN_141a16f60(void* buffer, size_t size, size_t count, FILE** stream)
{
    FILE* file = *stream;
    return fwrite(buffer, size, count, file);
}
}   // namespace f4m_141a16f60

// @f4 0x141a16f70
namespace f4m_141a16f70 {
namespace hkbInternal
{
// Open file the Havok file layer reads through.
struct HksFile
{
    FILE* m_file;            // 0x00
    void (*m_allocator)();   // 0x08
    void* m_allocatorUD;     // 0x10
};

unsigned __int64 hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n, HksFile* file);
}

// src: PC_PDB_2019 0x141a16f70
unsigned __int64 hkbInternal::hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n,
                                         hkbInternal::HksFile* file)
{
    return fread(buf, size, n, file->m_file);
}
}   // namespace f4m_141a16f70

// @f4 0x141a16f80
namespace f4m_141a16f80 {
namespace hkbInternal {

// The filename patch is a no-op.
// src: PC_PDB_2019 0x141a16f80
int hksf_patchFilename(char* outbuffer, const char* filename)
{
    return 0;
}

}
}   // namespace f4m_141a16f80

// @f4 0x141a16f90
namespace f4m_141a16f90 {
void FUN_141a16f90(char *argument1,char argument2,char argument3)
{
  char value1;

  value1 = *argument1;
  while (value1 != '\0') {
    if (*argument1 == argument2) {
      *argument1 = argument3;
    }
    argument1 = argument1 + 1;
    value1 = *argument1;
  }
  return;
}
}   // namespace f4m_141a16f90

// @f4 0x141a16fb0
namespace f4m_141a16fb0 {
extern void (*DAT_142c17ca0)(void);

void FUN_141a16fb0(void)
{
    DAT_142c17ca0();
    return;
}
}   // namespace f4m_141a16fb0

// @f4 0x141a16fc0
namespace f4m_141a16fc0 {
extern void (*DAT_142c17ca8)(void);

void FUN_141a16fc0(void)
{
    DAT_142c17ca8();
    return;
}
}   // namespace f4m_141a16fc0

// @f4 0x141a16fd0
namespace f4m_141a16fd0 {
void FUN_141a17000(void* owner, void* args);

void FUN_141a16fd0(void* owner, ...)
{
    void* args = (char*)&owner + 8;
    FUN_141a17000(owner, args);
}
}   // namespace f4m_141a16fd0
