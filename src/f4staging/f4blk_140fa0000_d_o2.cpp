// src/f4staging/f4blk_140fa0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fad0d0
namespace f4m_140fad0d0 {
struct Object_140fad0d0;
struct Object2_140fad0d0;
struct Object3_140fad0d0;

struct Object_140fad0d0
{
    uint8_t pad0[0x590];
    unsigned char m590; // +0x590
};

struct Object2_140fad0d0
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

struct Object3_140fad0d0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


extern "C" void* FUN_14000ac90(void*, void*);

// src: PC_PDB_2019 0x140fad0d0
void* FUN_140fad0d0(Object_140fad0d0* apArg1)
{
    Object2_140fad0d0* tmp = 0;
    FUN_14000ac90(&apArg1->m590, &tmp);
    Object2_140fad0d0* value6;
    if (tmp != 0)
    {
        Object3_140fad0d0* sub = (Object3_140fad0d0*)&tmp->m20;
        value6 = (tmp->m1a == 0x41 ? tmp : 0);
        long result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    else
    {
        value6 = 0;
    }
    return value6;
}
}   // namespace f4m_140fad0d0

// @f4 0x140fad130
namespace f4m_140fad130 {
// FUN_140fad130: qword field getter at far offset 0x5a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fad130(void* self) { return *(long long*)((char*)self + 0x5a0); }
}   // namespace f4m_140fad130
