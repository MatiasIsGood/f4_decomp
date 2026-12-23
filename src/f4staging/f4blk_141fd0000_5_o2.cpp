// src/f4staging/f4blk_141fd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141fd5650
namespace f4m_141fd5650 {
struct ConvexCellsTree3D_141fd5650 {
    const void* vtable;          
    uint8_t unk08[0x28 - 0x08];  
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint8_t unk40;               
};

void FUN_141fdb5b0(ConvexCellsTree3D_141fd5650* tree);

extern const char DAT_142eabab8;

ConvexCellsTree3D_141fd5650* FUN_141fd5650(ConvexCellsTree3D_141fd5650* tree, uint8_t flag, uint8_t flag2)
{
    FUN_141fdb5b0(tree);
    tree->vtable = &DAT_142eabab8;
    tree->unk40 = flag2;
    tree->unk38 = 0;
    tree->unk30 = 0;
    tree->unk28 = 0;
    return tree;
}
}   // namespace f4m_141fd5650

// @f4 0x141fd56a0
namespace f4m_141fd56a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142eabab8[];
void FUN_141fdb4f0(void*, void*, void*, void*);

void* FUN_141fd56a0(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4)
{
    FUN_141fdb4f0(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142eabab8;
    apArg1->m40 = apArg4->m40;
    apArg1->m28 = apArg4->m28;
    apArg1->m2c = apArg4->m2c;
    apArg1->m30 = apArg4->m30;
    apArg1->m34 = apArg4->m34;
    apArg1->m38 = apArg4->m38;
    apArg1->m3c = apArg4->m3c;
    return apArg1;
}
}   // namespace f4m_141fd56a0

// @f4 0x141fd5700
namespace f4m_141fd5700 {
extern uint8_t DAT_142eabab8[];
extern void FUN_141fdb4f0(void);

uint64_t * FUN_141fd5700(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint8_t argument4)
{
  FUN_141fdb4f0();
  *(uint8_t *)(argument1 + 8) = argument4;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabab8);
  argument1[5] = 0;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_141fd5700

// @f4 0x141fd5750
namespace f4m_141fd5750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142eabab8[];
void FUN_141fdb350(void*, void*);

void* FUN_141fd5750(Object* apArg1, Object2* apArg2)
{
    FUN_141fdb350(apArg1, apArg2);
    apArg1->m0 = DAT_142eabab8;
    apArg1->m40 = apArg2->m40;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    return apArg1;
}
}   // namespace f4m_141fd5750

// @f4 0x141fd57b0
namespace f4m_141fd57b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};


extern unsigned char DAT_142eabab8[];
void FUN_141fdb880(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141fd57b0(Object* apArg1)
{
    apArg1->m0 = DAT_142eabab8;
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    FUN_141fdb880(apArg1);
}
}   // namespace f4m_141fd57b0
