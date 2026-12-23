// src/f4staging/f4blk_141a10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a15010
namespace f4m_141a15010 {
struct Object_141a170c0;

struct Ctx_141a15010 {
    uint8_t data[0x20];
};

void FUN_141a17040(Ctx_141a15010* ctx);
bool FUN_141a170c0(Object_141a170c0*, void*, void*);
bool FUN_141a15090(void* owner, Ctx_141a15010* ctx, uint32_t a, uint32_t b);
void FUN_141a170a0(Ctx_141a15010* ctx);

bool FUN_141a15010(void* owner, void* arg, uint32_t a, uint32_t b)
{
    Ctx_141a15010 ctx;
    FUN_141a17040(&ctx);

    bool result;
    if (!FUN_141a170c0(reinterpret_cast<Object_141a170c0*>(&ctx), owner, arg))
        result = false;
    else
        result = FUN_141a15090(owner, &ctx, a, b);

    FUN_141a170a0(&ctx);
    return result;
}
}   // namespace f4m_141a15010

// @f4 0x141a15090
namespace f4m_141a15090 {
int FUN_141a14db0(__int64, __int64, __int64);
void FUN_141a151b0(__int64, __int64, __int64, __int64, int, int, int);
void FUN_141a15b20(__int64, __int64);
void FUN_141a15b60(__int64, __int64);
void FUN_141a15c00(__int64, __int64);
unsigned char FUN_141a15c50(__int64);
void FUN_141a16480(__int64, __int64);
void FUN_141a4be20(__int64);

unsigned char FUN_141a15090(__int64 value, __int64 value2, int value3, int value4)
{
    struct Locals {
        __int64 first;
        int second;
        int third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        unsigned char item25;
        char item26;
        char item27;
        char item28;
        int item29;
    } locals;
    locals.first = value;
    __int64 value5 = (__int64)&locals;
    __int64 value6 = (__int64)&locals.fourth;
    locals.second = -10002;
    FUN_141a15b60(value6, value5);
    FUN_141a15c00((__int64)&locals.tenth, (__int64)&locals.fourth);
    FUN_141a15b20((__int64)&locals.item15, (__int64)locals.fourth);
    FUN_141a15b20((__int64)&locals.item20, (__int64)locals.fourth);
    __int64 value7 = locals.tenth;
    __int64 value8 = (__int64)&locals.item15;
    locals.item25 = 0;
    FUN_141a16480(value8, value7);
    FUN_141a4be20((__int64)&locals.tenth);
    if (locals.item25 != 0) {
        do {
            if ((unsigned int)FUN_141a14db0((__int64)locals.item20, (__int64)&locals.item20, (__int64)&locals.fourth) == 0) {
                FUN_141a151b0(value, value2, (__int64)&locals.item15, (__int64)&locals.item20, (unsigned int)value3, 0, (unsigned int)value4);
            }
            FUN_141a4be20((__int64)&locals.tenth);
        } while (locals.item25 != (unsigned char)0);
    }
    FUN_141a15c50((__int64)&locals.item20);
    FUN_141a15c50((__int64)&locals.item15);
    FUN_141a15c50((__int64)&locals.tenth);
    FUN_141a15c50((__int64)&locals.fourth);
    return 1;
}
}   // namespace f4m_141a15090

// @f4 0x141a15b20
namespace f4m_141a15b20 {
extern void FUN_141a16b00(void);

uint64_t * FUN_141a15b20(uint64_t *argument1)
{
  *argument1 = 0;
  argument1[3] = 0;
  FUN_141a16b00();
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  return argument1;
}
}   // namespace f4m_141a15b20

// @f4 0x141a15b60
namespace f4m_141a15b60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void FUN_141a16b00(Object*, void*);
void FUN_141a50eb0(void*, int, void*);

void* FUN_141a15b60(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    FUN_141a16b00(apArg1, apArg2->m0);
    FUN_141a50eb0(apArg2->m0, apArg2->m8, &apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a15b60

// @f4 0x141a15bb0
namespace f4m_141a15bb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

void FUN_141a16b00(Object*, void*, int);
void FUN_141a50eb0(void*, int, void*);

Object* FUN_141a15bb0(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    FUN_141a16b00(apArg1, apArg2, apArg3);
    FUN_141a50eb0(apArg2, apArg3, &apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a15bb0

// @f4 0x141a15c00
namespace f4m_141a15c00 {
extern void FUN_141a16b00(uint64_t, uint64_t);

int64_t * FUN_141a15c00(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  *argument1 = 0;
  argument1[3] = 0;
  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    FUN_141a16b00((uint64_t)(argument1), (uint64_t)(*argument2));
  }
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  return argument1;
}
}   // namespace f4m_141a15c00

// @f4 0x141a15c50
namespace f4m_141a15c50 {
void FUN_141a16b50();

void FUN_141a15c50(void)
{
    FUN_141a16b50();
    return;
}
}   // namespace f4m_141a15c50

// @f4 0x141a15c60
namespace f4m_141a15c60 {
namespace hkbInternal {
struct HksObject {
    uint64_t a;
    uint64_t b;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject& operator=(const LuaObject& src);
    void AddToLinkedList(LuaState* state);
    void RemoveFromLinkedList();

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 0x141a15c60
LuaObject& LuaObject::operator=(const LuaObject& src)
{
    RemoveFromLinkedList();
    m_state = src.m_state;
    m_object = src.m_object;
    if (m_state)
        AddToLinkedList(m_state);
    return *this;
}
}}
}   // namespace f4m_141a15c60

// @f4 0x141a15cb0
namespace f4m_141a15cb0 {
void FUN_141a43fe0(void*, void*);

void* FUN_141a15cb0(void* apArg1, void* apArg2)
{
    FUN_141a43fe0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cb0

// @f4 0x141a15cd0
namespace f4m_141a15cd0 {
void FUN_141a43cb0(void*, void*);

void* FUN_141a15cd0(void* apArg1, void* apArg2)
{
    FUN_141a43cb0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cd0

// @f4 0x141a15cf0
namespace f4m_141a15cf0 {
void FUN_141a43e40(void*, void*);

void* FUN_141a15cf0(void* apArg1, void* apArg2)
{
    FUN_141a43e40(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cf0

// @f4 0x141a15d10
namespace f4m_141a15d10 {
void FUN_141a43f10(void*, void*);

void* FUN_141a15d10(void* apArg1, void* apArg2)
{
    FUN_141a43f10(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d10

// @f4 0x141a15d30
namespace f4m_141a15d30 {
void FUN_141a43c00(void*, void*);

void* FUN_141a15d30(void* apArg1, void* apArg2)
{
    FUN_141a43c00(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d30

// @f4 0x141a15d50
namespace f4m_141a15d50 {
void FUN_141a43d80(void*, void*);

void* FUN_141a15d50(void* apArg1, void* apArg2)
{
    FUN_141a43d80(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d50

// @f4 0x141a15d90
namespace f4m_141a15d90 {
void FUN_141a43c00(void*, void*);

void* FUN_141a15d90(void* apArg1, void* apArg2)
{
    FUN_141a43c00(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d90

// @f4 0x141a15db0
namespace f4m_141a15db0 {
void FUN_141a43d80(void*, void*);

void* FUN_141a15db0(void* apArg1, void* apArg2)
{
    FUN_141a43d80(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15db0

// @f4 0x141a15dd0
namespace f4m_141a15dd0 {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { void* pointer; float number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hks_obj_isnumber(lua_State*, const HksObject*);
float hks_obj_tonumber(lua_State*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);

static __forceinline bool IsTable(lua_State* state, int index) {
    HksObject* value = state->m_apistack.top + index;
    return value >= state->m_apistack.base && ((value->t & 15) == 5 || (value->t & 15) == 12);
}
static __forceinline void Remove(lua_State* state, int index) {
    HksObject* top = state->m_apistack.top;
    for (int i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->m_apistack.top = top - 1;
}

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    LuaObject Lookup(const char* path) const;
};

LuaObject LuaObject::Lookup(const char* path) const {
    lua_State* state = m_state->GetCState();
    lua_State::ApiStack& stack = state->m_apistack;
    HksObject* top = stack.top;
    *top = m_object;
    stack.top = top + 1;
    const char* end;
    do {
        end = strchr(path, '.');
        if (!end)
            end = path + strlen(path);
        hksi_lua_pushlstring(state, path, end - path);
        HksObject* key = stack.top - 1;
        if (key >= stack.base && hks_obj_isnumber(state, key)) {
            key = stack.top - 1;
            float number = key < stack.base ? 0.0f : hks_obj_tonumber(state, key);
            HksObject* slot = stack.top;
            slot->v.number = number;
            slot->t = 3;
            stack.top = slot + 1;
            HksObject* top = stack.top;
            HksObject* replacement = top - 1;
            top[-2] = *replacement;
            stack.top = replacement;
        }
        hks_obj_rawget(state, stack.top - 2, stack.top - 1, stack.top - 1);
        if (!IsTable(state, -1)) {
            Remove(state, -2);
            break;
        }
        Remove(state, -2);
        path = end + 1;
    } while (*end == '.');
    LuaObject result(m_state, -1);
    --stack.top;
    return result;
}
}
}
}   // namespace f4m_141a15dd0

// @f4 0x141a15f80
namespace f4m_141a15f80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LuaObject;

struct LuaObject
{
    void Insert(void* obj);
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
void* FUN_141a43b00(void*, void*, void*);

// src: PC_PDB_2019 0x141a15f80
void LuaObject::Insert(void* obj)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    unsigned char tmp6[48];
    void* value = this->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    FUN_141a15b60(tmp2, &tmp);
    FUN_141a15d70(tmp2, tmp3, "table");
    FUN_141a15c50(tmp2);
    FUN_141a15d70(tmp3, tmp4, "insert");
    FUN_141a15c00(tmp5, tmp4);
    void* result6 = FUN_141a15c00(tmp2, obj);
    void* result7 = FUN_141a15c00(tmp6, this);
    FUN_141a43b00(tmp5, result7, result6);
    FUN_141a15c50(tmp5);
    FUN_141a15c50(tmp4);
    FUN_141a15c50(tmp3);
}
}   // namespace f4m_141a15f80
