// src/f4staging/f4blk_141fe0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141feb810
namespace f4m_141feb810 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void FUN_141f2e330(void*);
void FUN_141f2e4a0(void*);
void FUN_141f2e750(void*, void*, unsigned char);
void FUN_141fd8910(void*, int);
void FUN_141fedd10(void*, void*);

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

void FUN_141feb810(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* value5 = apArg1->m20->m20;
    if (apArg3 != 0)
    {
        void* value = value5;
        FUN_141f2e750(value5, apArg2, apArg3);
        FUN_141f2e330(value);
        FUN_141f2e4a0(value);
        value5 = value;
    }
    if (apArg1->m8 != 0)
    {
        FUN_141fd8910(apArg1->m8, 0);
        HkRemoveReference(apArg1->m8);
        apArg1->m8 = 0;
    }
    FUN_141fedd10(apArg2, apArg1->m20);
}
}   // namespace f4m_141feb810

// @f4 0x141feba80
namespace f4m_141feba80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141f036d0(uint64_t);
extern void FUN_141f2e330(uint64_t);
extern void FUN_141f2e4a0(uint64_t);
extern void FUN_141f2e750(uint64_t);
extern void FUN_141fedd10(uint64_t, uint64_t);

void FUN_141feba80(int64_t argument1,uint64_t argument2,char argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + 0x20);
  if (argument3 != '\0') {
    FUN_141f2e750((uint64_t)(value1));
    FUN_141f2e330((uint64_t)(value1));
    FUN_141f2e4a0((uint64_t)(value1));
  }
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    FUN_141f036d0((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x18) + 0x20)));
    value2 = *(uint64_t **)(argument1 + 0x10);
    if (value2 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
    }
    *(uint64_t *)(argument1 + 0x10) = 0;
  }
  FUN_141fedd10((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  return;
}
}   // namespace f4m_141feba80
