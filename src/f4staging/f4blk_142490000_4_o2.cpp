// src/f4staging/f4blk_142490000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1424941b0
namespace f4m_1424941b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

unsigned char FUN_141b10ba0(void*);

void FUN_1424941b0(Object* apArg1)
{
    FUN_141b10ba0(&apArg1->m30);
}
}   // namespace f4m_1424941b0

// @f4 0x1424941c0
namespace f4m_1424941c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_141b10c00(void*);

void FUN_1424941c0(Object* apArg1)
{
    FUN_141b10c00(&apArg1->m30);
}
}   // namespace f4m_1424941c0

// @f4 0x1424941d0
namespace f4m_1424941d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_141b10930(void*);

void FUN_1424941d0(Object* apArg1)
{
    FUN_141b10930(&apArg1->m30);
}
}   // namespace f4m_1424941d0

// @f4 0x1424941e0
namespace f4m_1424941e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    unsigned char m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};


unsigned char FUN_141b10ba0(void*);
void FUN_141b10bf0(void*);
void FUN_141b10c00(void*);
void FUN_141b111f0(Object2*);

void FUN_1424941e0(Object* apArg1)
{
    FUN_141b10bf0(&apArg1->m30);
    Object3* value10 = (Object3*)apArg1;
    if (apArg1->m28 != 0 && FUN_141b10ba0(&apArg1->m30) != 0)
    {
        Object3* value8 = (Object3*)apArg1->m18;
        Object2* value9 = (Object2*)&apArg1->m18;
        if (apArg1->m18 != 0)
        {
            Object2* sub = (Object2*)&apArg1->m18;
            Object3* value7 = (Object3*)apArg1->m18;
            if (sub->m10 != 0)
            {
                void* value2 = apArg1->m18;
                int value3 = sub->m10;
                Object3* cur = (Object3*)value2;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    if (cur->m0 != 0)
                    {
                        Object4* value6 = cur->m0;
                        if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                        {
                            value6->vf0(1);
                        }
                    }
                    cur = (Object3*)((uint8_t*)cur + 0x8);
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value7 = cur;
            }
            FUN_141b111f0(sub);
            sub->m10 = 0;
            value8 = value7;
            value9 = sub;
        }
        FUN_141b10c00(&apArg1->m30);
        value10 = value8;
    }
}
}   // namespace f4m_1424941e0

// @f4 0x142494290
namespace f4m_142494290 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);

struct GlobalMgr {
    uint8_t unk00[0x30];
    BSReadWriteLock lock30;
};

struct RefObj {
    uint8_t unk00[8];
    int32_t refCount;
};

struct Arr18;
struct AllocProxy {
    void* vtbl;
    Arr18* arr;
};

extern GlobalMgr* DAT_1458ceb18;
extern void* DAT_142c4a948;
extern int32_t FUN_141b10d80(uint32_t* pCount, AllocProxy* proxy, uint32_t oldCap, uint32_t elemSize);
extern void FUN_1424941e0(GlobalMgr* mgr);

struct Arr18 {
    RefObj** data;
    uint32_t cap;
    uint32_t unk0c;
    uint32_t count;

    void Add(RefObj* item) {
        AllocProxy proxy;
        proxy.vtbl = &DAT_142c4a948;
        proxy.arr = this;
        int32_t idx = FUN_141b10d80(&count, &proxy, cap, 8);
        if (idx != -1) {
            RefObj** slot = &data[(uint32_t)idx];
            if (slot) {
                *slot = item;
                if (item) {
                    _InterlockedIncrement((long*)&item->refCount);
                }
            }
        }
    }
};

struct Obj2494290 {
    uint8_t unk00[0x18];
    Arr18 arr18;
};

// src: PC_PDB_2019 0x142494290
void fn_142494290(Obj2494290* self, RefObj* item) {
    FUN_141b10930(&DAT_1458ceb18->lock30);
    self->arr18.Add(item);
    FUN_1424941e0(DAT_1458ceb18);
}
}   // namespace f4m_142494290

// @f4 0x142494320
namespace f4m_142494320 {
uint64_t FUN_142558110(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

extern unsigned char DAT_14302df60[];

uint64_t FUN_142494320(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df60);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x14) - 0x4) = value3;
    FUN_142558110((arg1 + 0x14));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0;
    FUN_141b10d00(arg1 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0;
    FUN_141b10d00(arg1 + 0x60);
    return arg1;
}
}   // namespace f4m_142494320

// @f4 0x142494ca0
namespace f4m_142494ca0 {
extern unsigned __int64 DAT_1458ceb18;
void FUN_141b10930(unsigned __int64);

unsigned __int64 FUN_142494ca0(unsigned __int64 auiArg0)
{
	FUN_141b10930(DAT_1458ceb18 + 0x30);
	return auiArg0;
}
}   // namespace f4m_142494ca0

// @f4 0x142494cd0
namespace f4m_142494cd0 {
extern void* DAT_1458ceb18;
void FUN_1424941e0(void*);

void FUN_142494cd0()
{
    FUN_1424941e0(DAT_1458ceb18);
}
}   // namespace f4m_142494cd0

// @f4 0x142494cf0
namespace f4m_142494cf0 {
uint64_t FUN_141b10930(uint64_t);

extern uint64_t DAT_1458ceb18;

void FUN_142494cf0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = DAT_1458ceb18;
    FUN_141b10930((value2 + 0x30));
    *reinterpret_cast<uint8_t*>(arg1) = 1;
    return;
}
}   // namespace f4m_142494cf0

// @f4 0x142494d20
namespace f4m_142494d20 {
uint64_t FUN_1424941e0(uint64_t);

extern uint64_t DAT_1458ceb18;

void FUN_142494d20(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_1458ceb18;
    FUN_1424941e0(value2);
    *reinterpret_cast<uint8_t*>(arg1) = 0;
    return;
}
}   // namespace f4m_142494d20

// @f4 0x142494df0
namespace f4m_142494df0 {
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshEdgeHandle;

// extra information of a navmesh edge
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_UNKNOWN_M1 = -1,
    EDGE_EXTRA_INFO_UNKNOWN_0 = 0
};

// tells the ray cast of BSPathing::CheckTangents whether it may cross an edge: only edges of type -1 or 0
bool FUN_142494df0(BSFastNavmeshEdgeLocation& location, BSFastNavmeshEdgeHandle& handle, EDGE_EXTRA_INFO_TYPE type)
{
    return type == EDGE_EXTRA_INFO_UNKNOWN_M1 || type == EDGE_EXTRA_INFO_UNKNOWN_0;
}
}   // namespace f4m_142494df0
